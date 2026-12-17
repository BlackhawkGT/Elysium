// mml2-import: copies the game's files from your own PS1 disc image into the data folder, once per disc.
// The game imports the same way from its launcher and its options page; this tool is for scripts.
//
//   mml2-import DISC_IMAGE [--data FOLDER] [--replace]
//   mml2-import --identify DISC_IMAGE
//   mml2-import --make-menu-resources FOLDER [--data FOLDER]
//   mml2-import --write-disc-table DISC_IMAGE FILE
//   mml2-import --write-voice-table us|jp FILE [--data FOLDER]
//   mml2-import --render-music FILE OUT.wav [--tune N] [--loops N] [--fade S] [--seconds S] [--data FOLDER]
//   mml2-import --render-voice FILE_NUMBER CLIP OUT.wav [--data FOLDER]
#include "audio/clip_reader.h"
#include "audio/music.h"
#include "audio/sound_bank.h"
#include "audio/mixer.h"
#include "audio/voice_clips.h"
#include "audio/xa_decoder.h"
#include "platform/disc_import.h"
#include "platform/disc_container.h"
#include "ui/menu_resources.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <numbers>
#include <string>

// The game's own note pitch, for the music
extern "C" int32_t CalculateSoundNotePitch(int32_t note);

namespace {

int usage()
{
    std::printf(
        "Copies the game's files from your own Mega Man Legends 2 PS1 disc into the data folder.\n"
        "\n"
        "  mml2-import DISC_IMAGE [--data FOLDER] [--replace]\n"
        "  mml2-import --identify DISC_IMAGE\n"
        "  mml2-import --make-menu-resources FOLDER [--data FOLDER]\n"
        "  mml2-import --write-disc-table DISC_IMAGE FILE\n"
        "  mml2-import --write-voice-table us|jp FILE [--data FOLDER]\n"
        "  mml2-import --render-music FILE OUT.wav [--tune N] [--loops N] [--fade S] [--seconds S] [--data FOLDER]\n"
        "  mml2-import --render-voice FILE_NUMBER CLIP OUT.wav [--data FOLDER]\n"
        "\n"
        "DISC_IMAGE is a .cue sheet or a .bin with 2352-byte sectors (a plain 2048-byte .iso loses the voices).\n"
        "--data FOLDER       where to put the data (default: the data folder next to this program)\n"
        "--replace           import again even if this disc's data is already there\n"
        "--make-menu-resources FOLDER\n"
        "                    copy the launcher menu's pictures (at the game's size) and sounds from the imported\n"
        "                    data into FOLDER\n"
        "                    (for the separate resources repository)\n"
        "--write-disc-table DISC_IMAGE FILE\n"
        "                    for adding a disc to the port: write the table of its files (place on the disc, size,\n"
        "                    SHA-256) that the program keeps for the import, as C++ source\n"
        "--write-voice-table us|jp FILE\n"
        "                    for adding a disc to the port: write where each cutscene voice clip is in the imported\n"
        "                    data's XA files, as C++ source\n"
        "--render-music FILE OUT.wav\n"
        "                    play a tune of the imported data into a WAV file, for listening: FILE is a file with\n"
        "                    music, like DAT/ST0F00.BIN; --tune picks one when it has several (from 0), --loops how\n"
        "                    many times its loop plays (default 2), --fade how many seconds it then plays on while it\n"
        "                    fades out (default 0: it stops, and the last notes ring for 2 seconds), --seconds the\n"
        "                    longest it plays (default 180)\n"
        "--render-voice FILE_NUMBER CLIP OUT.wav\n"
        "                    play a cutscene voice clip into a WAV file as the game plays it, by the game's voice file\n"
        "                    number (0 is XA/COM_18.XA) and the clip's place in it (from 0), and say how long it is\n");
    return 2;
}

bool save_stereo_wav(const std::filesystem::path& path, const std::vector<int16_t>& left_right)
{
    std::ofstream out(path, std::ios::binary);
    auto u16 = [&](uint32_t v) { out.put(char(v)).put(char(v >> 8)); };
    auto u32 = [&](uint32_t v) { u16(v); u16(v >> 16); };
    const uint32_t bytes = uint32_t(left_right.size() * 2);
    out.write("RIFF", 4);
    u32(36 + bytes);
    out.write("WAVEfmt ", 8);
    u32(16);
    u16(1);  // plain 16-bit samples
    u16(2);
    u32(audio::kSampleRate);
    u32(audio::kSampleRate * 4);
    u16(4);
    u16(16);
    out.write("data", 4);
    u32(bytes);
    for (int16_t sample : left_right) {
        u16(uint16_t(sample));
    }
    return bool(out);
}

// Plays the music of one of the game's files (its music chunk, with the sound bank that follows it) into a WAV file,
// with the game's reverb
int render_music(const std::filesystem::path& data_root, const std::string& file, int tune_number, int loops,
                 double fade_seconds, double seconds, const std::filesystem::path& wav)
{
    DataFolder data;
    std::string error;
    std::vector<uint8_t> bytes;
    std::vector<disc_container::Chunk> chunks;
    if (!data.open(data_root, Region::Us, error) && !data.open(data_root, Region::Japan, error)) {
        std::printf("%s\n", error.c_str());
        return 1;
    }
    if (!data.read_file(file, bytes) || !disc_container::read_chunks(bytes, chunks, error)) {
        std::printf("Can't read %s from the data folder. %s\n", file.c_str(), error.c_str());
        return 1;
    }
    const disc_container::Chunk *tunes_chunk = nullptr, *bank_chunk = nullptr;
    for (const disc_container::Chunk& c : chunks) {
        if (!tunes_chunk && disc_container::is_music_type(c.type)) {
            tunes_chunk = &c;
        } else if (tunes_chunk && !bank_chunk &&
                   (c.type == disc_container::kSoundBank5 || c.type == disc_container::kSoundBank14)) {
            bank_chunk = &c;
        }
    }
    sound_bank::Bank bank;
    if (!tunes_chunk || !bank_chunk || !sound_bank::read(*bank_chunk, bank, error)) {
        std::printf("%s has no music with a sound bank after it. %s\n", file.c_str(), error.c_str());
        return 1;
    }
    const std::vector<std::span<const uint8_t>> tunes = music::tunes(tunes_chunk->data);
    if (tune_number < 0 || size_t(tune_number) >= tunes.size()) {
        std::printf("%s has %zu tunes (numbered from 0)\n", file.c_str(), tunes.size());
        return 1;
    }
    audio::Mixer mixer;
    audio::SampleStore store;
    // The bank's samples lie at the offset in its header, and its tones' places count from the same start
    uint32_t offset;
    std::memcpy(&offset, bank_chunk->header.data() + 0x10, 4);
    store.store(offset, bank.samples.data(), bank.samples.size());
    mixer.set_main_volume(0x3FFF, 0x3FFF);
    // The reverb at the depth the game sets for its music, its second setting (g_reverbPresets[1], US 0x800694B8)
    mixer.set_reverb_volume(16512, 16512);
    mixer.set_reverb_enabled(true);
    music::Tune tune;
    if (!tune.read(tunes[size_t(tune_number)], false, bank, store, 0, error)) {
        std::printf("%s\n", error.c_str());
        return 1;
    }
    music::Music playing(mixer, CalculateSoundNotePitch);
    // As many voices as the music player's sets of voices hold
    playing.start(0, tune, 32);
    const music::Player& player = playing.player(0);
    // Until it ends or has played its loop as often as asked. Then 2 seconds for the last notes to ring out, or with a
    // fade, on into the next pass while the level falls to silence.
    constexpr int kBlock = 64;
    std::vector<int16_t> sound;
    int16_t block[2 * kBlock];
    int64_t frames_left = int64_t(seconds * audio::kSampleRate);
    int64_t tail = 2 * audio::kSampleRate;
    const int64_t fade_frames = int64_t(fade_seconds * audio::kSampleRate);
    int64_t faded = -1;  // frames of the fade played, -1 until it starts
    while (frames_left > 0 && tail > 0 && faded < fade_frames) {
        if (faded < 0 && player.playing() && player.loops_played() >= loops) {
            if (fade_frames > 0) {
                faded = 0;
            } else {
                playing.stop(0);
            }
        }
        const int frames = playing.advance(faded < 0 ? kBlock : int(std::min<int64_t>(kBlock, fade_frames - faded)));
        mixer.set_music_reverb_voices(playing.reverb_voices());
        mixer.render(block, frames);
        if (faded >= 0) {
            // Along half a cosine wave, which falls smoothly at both ends
            for (int i = 0; i < 2 * frames; ++i) {
                const double progress = double(faded + i / 2) / double(fade_frames);
                const double gain = 0.5 + 0.5 * std::cos(std::numbers::pi * progress);
                block[i] = int16_t(std::lround(block[i] * gain));
            }
            faded += frames;
        }
        sound.insert(sound.end(), block, block + 2 * frames);
        frames_left -= frames;
        tail -= player.playing() || faded >= 0 ? 0 : frames;
    }
    if (!save_stereo_wav(wav, sound)) {
        std::printf("Can't write %s\n", wav.string().c_str());
        return 1;
    }
    std::printf("%s: tune %d of %zu, %.1f seconds, in %s\n", file.c_str(), tune_number, tunes.size(),
                double(sound.size() / 2) / audio::kSampleRate, wav.string().c_str());
    return 0;
}

// Plays one cutscene voice clip into a WAV file through the mixer, as the game plays it
int render_voice(const std::filesystem::path& data_root, int file_number, int clip_index,
                 const std::filesystem::path& wav)
{
    DataFolder data;
    std::string error;
    if (!data.open(data_root, Region::Us, error) && !data.open(data_root, Region::Japan, error)) {
        std::printf("%s\n", error.c_str());
        return 1;
    }
    const voice_clips::Clip* clip = voice_clips::find(data.region(), file_number, clip_index);
    const char* name = voice_clips::xa_file(file_number);
    if (!clip || !name) {
        std::printf("Voice file %d has no clip %d\n", file_number, clip_index);
        return 1;
    }
    xa::ClipReader reader(data.folder() / name, *clip);
    std::vector<float> pairs;
    while (!reader.all_read()) {
        reader.read(64, pairs);
    }
    audio::Mixer mixer;
    mixer.set_main_volume(0x3FFF, 0x3FFF);
    mixer.set_clip_volume(0x7FFF, 0x7FFF);
    audio::ClipSamples clip_samples;
    mixer.play_clip(&clip_samples);
    // A second at a time ahead, as the clip player keeps it
    constexpr int kBlock = 64;
    std::vector<int16_t> sound;
    int16_t block[2 * kBlock];
    const size_t total = pairs.size() / 2;
    size_t added = 0;
    for (;;) {
        if (added < total && clip_samples.queued() < size_t(audio::kSampleRate)) {
            const size_t count = std::min(size_t(audio::kSampleRate), total - added);
            clip_samples.add(pairs.data() + 2 * added, int(count));
            added += count;
            if (added == total) {
                clip_samples.finish();
            }
        }
        if (added == total && clip_samples.queued() == 0) {
            break;
        }
        mixer.render(block, kBlock);
        sound.insert(sound.end(), block, block + 2 * kBlock);
    }
    if (!save_stereo_wav(wav, sound)) {
        std::printf("Can't write %s\n", wav.string().c_str());
        return 1;
    }
    std::printf("%s clip %d: %zu frames at %d Hz (%.3f s), in %s\n", name, clip_index, sound.size() / 2,
                audio::kSampleRate, double(sound.size() / 2) / audio::kSampleRate, wav.string().c_str());
    return 0;
}

// The C++ table of a disc's files, as src/port/platform/us_disc_files.cpp and japanese_disc_files.cpp hold them
int write_disc_table(const std::filesystem::path& image, const std::filesystem::path& file)
{
    disc_import::DiscInfo info;
    std::vector<DataFolder::File> files;
    std::string error;
    if (!disc_import::identify(image, info, error) || !disc_import::describe_disc(image, files, error)) {
        std::printf("%s\n", error.c_str());
        return 1;
    }
    if (!info.known) {
        std::printf("This is not Mega Man Legends 2.\n");
        return 1;
    }
    const std::string disc = info.region == Region::Japan    ? "kJapaneseDisc"
                             : info.region == Region::Europe ? "kEuropeanDisc"
                                                             : "kUsDisc";
    const std::string name = disc + "Files", count = disc + "FileCount";
    std::ofstream out(file, std::ios::binary | std::ios::trunc);  // the same line endings on every system
    out << "// The files of " << info.title << " (program file " << info.boot_file << ") as the import stores them.\n"
        << "// Each has its path, whether it holds cutscene voices, its first sector on the disc, sectors, size and "
        << "SHA-256.\n// Only fingerprints and places, no game data. Made by mml2-import --write-disc-table.\n"
        << "#include \"platform/retail_disc_files.h\"\n\nconst RetailDiscFile " << name << "[] = {\n";
    for (const DataFolder::File& f : files) {
        out << "    {\"" << f.path << "\", " << (f.kind == DataFolder::Kind::XaAudio ? "true" : "false") << ", "
            << f.disc_sector << ", " << f.sectors << ", " << f.bytes << ", \"" << f.sha256 << "\"},\n";
    }
    out << "};\nconst size_t " << count << " = sizeof(" << name << ") / sizeof(" << name << "[0]);\n";
    if (!out.flush()) {
        std::printf("Could not write %s\n", file.string().c_str());
        return 1;
    }
    std::printf("%zu files of %s written to %s\n", files.size(), info.title.c_str(), file.string().c_str());
    return 0;
}

// The C++ table of a disc's voice clips, as src/port/audio/us_voice_clips.cpp and japanese_voice_clips.cpp hold them
int write_voice_table(const std::filesystem::path& data_root, Region region, const std::filesystem::path& file)
{
    DataFolder data;
    std::vector<voice_clips::Clip> clips;
    std::string error;
    if (!data.open(data_root, region, error) || !voice_clips::scan(data, clips, error)) {
        std::printf("%s\n", error.c_str());
        return 1;
    }
    const std::string disc = region == Region::Japan ? "kJapaneseVoiceClip" : "kUsVoiceClip";
    const std::string name = disc + "s", count = disc + "Count";
    std::ofstream out(file, std::ios::binary | std::ios::trunc);
    out << "// Where the cutscene voice clips are on the " << (region == Region::Japan ? "Japanese" : "US")
        << " disc, in the order the game counts them.\n// Each has the game's voice file number, the XA channel, and "
        << "the first and last sector in the XA file.\n// Only places, no sound. Made by mml2-import "
        << "--write-voice-table.\n"
        << "#include \"audio/voice_clips.h\"\n\nconst voice_clips::Clip " << name << "[] = {\n";
    for (const voice_clips::Clip& clip : clips) {
        out << "    {" << int(clip.file) << ", " << int(clip.channel) << ", " << clip.first_sector << ", "
            << clip.last_sector << "},\n";
    }
    out << "};\nconst size_t " << count << " = sizeof(" << name << ") / sizeof(" << name << "[0]);\n";
    if (!out.flush()) {
        std::printf("Could not write %s\n", file.string().c_str());
        return 1;
    }
    std::printf("%zu voice clips written to %s\n", clips.size(), file.string().c_str());
    return 0;
}

}  // namespace

int main(int argc, char** argv)
{
    std::filesystem::path image;
    disc_import::Options options;
    options.data_root = default_data_root();
    bool identify_only = false;
    std::filesystem::path menu_folder, table_file, wav_file;
    std::string music_file, voice_region;
    int tune_number = 0, loops = 2, voice_file = -1, voice_clip = -1;
    double seconds = 180, fade_seconds = 0;
    for (int i = 1; i < argc; ++i) {
        if (!std::strcmp(argv[i], "--data") && i + 1 < argc) {
            options.data_root = argv[++i];
        } else if (!std::strcmp(argv[i], "--make-menu-resources") && i + 1 < argc) {
            menu_folder = argv[++i];
        } else if (!std::strcmp(argv[i], "--write-disc-table") && i + 2 < argc) {
            image = argv[++i];
            table_file = argv[++i];
        } else if (!std::strcmp(argv[i], "--write-voice-table") && i + 2 < argc) {
            voice_region = argv[++i];
            table_file = argv[++i];
        } else if (!std::strcmp(argv[i], "--render-music") && i + 2 < argc) {
            music_file = argv[++i];
            wav_file = argv[++i];
        } else if (!std::strcmp(argv[i], "--render-voice") && i + 3 < argc) {
            voice_file = std::atoi(argv[++i]);
            voice_clip = std::atoi(argv[++i]);
            wav_file = argv[++i];
        } else if (!std::strcmp(argv[i], "--tune") && i + 1 < argc) {
            tune_number = std::atoi(argv[++i]);
        } else if (!std::strcmp(argv[i], "--loops") && i + 1 < argc) {
            loops = std::atoi(argv[++i]);
        } else if (!std::strcmp(argv[i], "--fade") && i + 1 < argc) {
            fade_seconds = std::atof(argv[++i]);
        } else if (!std::strcmp(argv[i], "--seconds") && i + 1 < argc) {
            seconds = std::atof(argv[++i]);
        } else if (!std::strcmp(argv[i], "--replace")) {
            options.replace_existing = true;
        } else if (!std::strcmp(argv[i], "--identify")) {
            identify_only = true;
        } else if (argv[i][0] == '-') {
            return usage();
        } else {
            image = argv[i];
        }
    }
    if (!voice_region.empty()) {
        if (voice_region != "us" && voice_region != "jp") {
            return usage();
        }
        return write_voice_table(options.data_root, voice_region == "jp" ? Region::Japan : Region::Us, table_file);
    }
    if (voice_file >= 0) {
        return render_voice(options.data_root, voice_file, voice_clip, wav_file);
    }
    if (!music_file.empty()) {
        if (loops < 1 || fade_seconds < 0) {
            return usage();
        }
        return render_music(options.data_root, music_file, tune_number, loops, fade_seconds, seconds, wav_file);
    }
    if (!menu_folder.empty()) {
        DataFolder data;
        MenuResources resources;
        std::string error;
        bool ok = (data.open(options.data_root, Region::Us, error) ||
                   data.open(options.data_root, Region::Japan, error)) &&
                  extract_menu_resources(data, resources, error);
        if (ok) {
            ok = save_menu_resources(resources, menu_folder, error);
        }
        if (ok) {
            std::printf("The menu's pictures and sounds are in %s\n", menu_folder.string().c_str());
        } else {
            std::printf("%s\n", error.c_str());
        }
        return ok ? 0 : 1;
    }
    if (image.empty()) {
        return usage();
    }
    if (!table_file.empty()) {
        return write_disc_table(image, table_file);
    }

    if (identify_only) {
        disc_import::DiscInfo info;
        std::string error;
        if (!disc_import::identify(image, info, error)) {
            std::printf("%s\n", error.c_str());
            return 1;
        }
        const char* verdict = !info.known ? "Not a disc this program can use."
                              : info.region == Region::Europe
                                  ? "The European disc: recognized, but the port can't use it until it has been "
                                    "compared with the US disc."
                              : !info.supported ? "Recognized, but not one of the discs the port imports."
                              : info.retail     ? "The original disc, ready to import."
                                                : "Its program file is not the same as on the original disc.";
        std::printf("%s\nprogram file: %s\n%s\n", info.title.c_str(), info.boot_file.c_str(), verdict);
        return info.supported && info.retail ? 0 : 1;
    }

    int last_percent = -1;
    options.on_progress = [&](const disc_import::Progress& p) {
        int percent = p.total_bytes ? int(p.done_bytes * 100 / p.total_bytes) : 100;
        if (percent != last_percent) {
            last_percent = percent;
            std::printf("\r%3d%%  %-40s", percent, p.current_file.c_str());
            std::fflush(stdout);
        }
    };
    disc_import::Result result = disc_import::import_disc(image, options);
    std::printf("\r%-60s\r%s\n", "", result.message.c_str());
    return result.outcome == disc_import::Outcome::Failed ? 1 : 0;
}
