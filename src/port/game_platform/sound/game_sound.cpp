// The cutscene voices, read, decoded and brought to 44100 Hz on a thread of their own, about a second ahead of the
// mixer
#include "game_platform/sound/game_sound.h"

#include "game_platform/files/game_data.h"
#include "audio/clip_reader.h"
#include "audio/sound_requests.h"
#include "audio/voice_clips.h"
#include "platform/data_folder.h"
#include "ps1_library/sound_library.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <condition_variable>
#include <cstdarg>
#include <cstdint>
#include <memory>
#include <mutex>
#include <optional>
#include <thread>
#include <vector>

namespace {
bool g_tracing = false;
std::string g_trace;

void note(const char* format, ...)
{
    if (!g_tracing) {
        return;
    }
    char text[64];
    va_list args;
    va_start(args, format);
    std::vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    g_trace += text;
}

audio::SoundRequests* g_requests = nullptr;
// Wakes the player's thread for a new clip, to quit, and when the mixer has played a clip down to under a second
audio::ThreadWake g_wake;

// A clip being read, the one playing or one the game moved the drive to before asking for it
struct Reading {
    voice_clips::Clip asked{};  // as the game's voice tables give it
    voice_clips::Clip clip{};   // on the voices' disc
    std::filesystem::path file;
    int voice_file = 0, voice_clip = 0;  // which clip it is, by the stage's voice table
    std::shared_ptr<audio::ClipSamples> samples = std::make_shared<audio::ClipSamples>(&g_wake);
    std::optional<xa::ClipReader> reader;  // only on the player's thread
};

struct Player {
    std::mutex lock;  // for what follows
    std::condition_variable read;  // the player read more
    std::thread thread;
    bool quit = false;
    std::shared_ptr<Reading> playing;
    std::shared_ptr<Reading> ready;  // read ahead for the drive's move
    uint64_t ends = 0;               // when the drive passes the playing clip's last sector, in the game's samples
};
Player g_player;
constexpr uint32_t kSectorsAtOnce = 64;

bool wants_reading(const std::shared_ptr<Reading>& reading)
{
    return reading && reading->samples->wants_more();
}

// The player's thread, which keeps the playing clip and the one read ahead a second ahead of the mixer, and reads
// the files without the lock held
void play_clips()
{
    std::vector<float> pairs;
    std::unique_lock lock(g_player.lock);
    while (!g_player.quit) {
        std::shared_ptr<Reading> reading = wants_reading(g_player.playing) ? g_player.playing
                                           : wants_reading(g_player.ready) ? g_player.ready
                                                                           : nullptr;
        if (!reading) {
            lock.unlock();
            g_wake.wait();
            lock.lock();
            continue;
        }
        lock.unlock();
        if (!reading->reader) {
            reading->reader.emplace(reading->file, reading->clip);
        }
        pairs.clear();
        reading->reader->read(kSectorsAtOnce, pairs);
        lock.lock();
        // What was read for a clip stopped meanwhile is dropped
        if (reading == g_player.playing || reading == g_player.ready) {
            reading->samples->add(pairs.data(), int(pairs.size() / 2));
            if (reading->reader->all_read()) {
                reading->samples->finish();
            }
        }
        g_player.read.notify_all();
    }
}

// The clip by its place on the US disc, as the game's voice tables give it, at the same clip's place on the voices'
// disc
std::shared_ptr<Reading> find(int file, uint32_t first_sector, uint32_t last_sector, int channel)
{
    const char* path = voice_clips::xa_file(file);
    if (!path) {
        return nullptr;
    }
    const DataFolder& disc = game_data::voice_disc();
    auto reading = std::make_shared<Reading>();
    reading->asked = {uint8_t(file), uint8_t(channel), first_sector, last_sector};
    reading->clip = reading->asked;
    reading->voice_file = file;
    reading->voice_clip = voice_clips::index_of(Region::Us, file, channel, first_sector, last_sector);
    if (disc.region() != Region::Us) {
        const voice_clips::Clip* found =
            reading->voice_clip >= 0 ? voice_clips::find(disc.region(), file, reading->voice_clip) : nullptr;
        if (!found) {
            SDL_Log("The voice clip at sector %u of %s isn't on the voices' disc", first_sector, path);
            return nullptr;
        }
        reading->clip = *found;
    }
    reading->file = disc.folder() / path;
    return reading;
}

bool same_clip(const Reading& reading, int file, uint32_t first_sector, uint32_t last_sector, int channel)
{
    const voice_clips::Clip& asked = reading.asked;
    return asked.file == file && asked.channel == channel && asked.first_sector == first_sector &&
           asked.last_sector == last_sector;
}

}  // namespace

namespace game_sound {

void connect(audio::SoundRequests& requests)
{
    g_requests = &requests;
    g_player.quit = false;
    g_player.thread = std::thread(play_clips);
}

void wait_for_voice_reader()
{
    g_wake.wake();
    std::unique_lock lock(g_player.lock);
    g_player.read.wait(lock, [] { return g_player.quit || !wants_reading(g_player.playing); });
}

void disconnect()
{
    {
        std::lock_guard lock(g_player.lock);
        g_player.quit = true;
    }
    g_wake.wake();
    if (g_player.thread.joinable()) {
        g_player.thread.join();
    }
}

void prepare_clip(int file, uint32_t first_sector, uint32_t last_sector, int channel)
{
    if (!g_requests) {
        return;
    }
    {
        std::lock_guard lock(g_player.lock);
        if (g_player.ready && same_clip(*g_player.ready, file, first_sector, last_sector, channel)) {
            return;
        }
        g_player.ready = find(file, first_sector, last_sector, channel);
    }
    g_wake.wake();
}

void start_clip(int file, uint32_t first_sector, uint32_t last_sector, int channel)
{
    stop_clip();
    if (!g_requests) {
        return;
    }
    {
        std::lock_guard lock(g_player.lock);
        std::shared_ptr<Reading> reading;
        if (g_player.ready && same_clip(*g_player.ready, file, first_sector, last_sector, channel)) {
            reading = std::move(g_player.ready);
        } else {
            reading = find(file, first_sector, last_sector, channel);
        }
        if (!reading) {
            return;
        }
        SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "Voice clip %s, sectors %u to %u", reading->file.string().c_str(),
                     reading->clip.first_sector, reading->clip.last_sector);
        g_player.playing = std::move(reading);
        g_player.ends = sound_library::samples() +
                        uint64_t(g_player.playing->clip.last_sector + 1 - g_player.playing->clip.first_sector) *
                            audio::kSampleRate / xa::kSectorsPerSecond;
        g_requests->play_clip(g_player.playing->samples.get());
    }
    g_wake.wake();
}

void stop_clip()
{
    std::lock_guard lock(g_player.lock);
    if (g_requests) {
        g_requests->stop_clip();
        if (g_player.playing) {
            // The mixer lets go of it once it takes the stop
            g_requests->keep(std::move(g_player.playing->samples));
        }
    }
    g_player.playing.reset();
}

bool clip_playing()
{
    std::lock_guard lock(g_player.lock);
    return g_player.playing && sound_library::samples() < g_player.ends;
}

void set_clip_mix(int volume, bool mono)
{
    if (g_requests) {
        g_requests->set_clip_mix(uint8_t(volume), mono);
    }
}

void note_clip(int value)
{
    note("c%x;", value);
}

void note_voice(char what, int voice, uint32_t sample)
{
    note("%c%d:%x;", what, voice, sample);
}

void note_text(const char* text)
{
    note("%s", text);
}

void trace(bool on)
{
    g_tracing = on;
}

std::string take_trace()
{
    std::string text;
    text.swap(g_trace);
    return text;
}

bool voice_clip_played(int& file, int& clip, double& seconds)
{
    std::lock_guard lock(g_player.lock);
    if (!g_player.playing) {
        return false;
    }
    file = g_player.playing->voice_file;
    clip = g_player.playing->voice_clip;
    seconds = g_player.playing->samples->played();
    return true;
}

}  // namespace game_sound
