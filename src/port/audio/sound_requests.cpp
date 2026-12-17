#include "audio/sound_requests.h"

#include "audio/music.h"

#include <algorithm>
#include <utility>

namespace audio {

using Kind = SoundRequest::Kind;

SoundRequest& SoundRequests::write(Kind kind, int voice)
{
    SoundRequest& request = writing_.emplace_back();
    request.kind = kind;
    request.voice = uint8_t(voice);
    return request;
}

void SoundRequests::set_volume(int voice, uint16_t left, uint16_t right)
{
    write(Kind::kVolume, voice).volume = {left, right};
}

void SoundRequests::set_pitch(int voice, uint16_t pitch)
{
    write(Kind::kPitch, voice).pitch = pitch;
}

void SoundRequests::set_sample(int voice, const Sample* sample)
{
    write(Kind::kSample, voice).sample = sample;
}

void SoundRequests::set_envelope(int voice, const Envelope::Settings& settings)
{
    write(Kind::kEnvelope, voice).envelope = settings;
}

void SoundRequests::key_on(uint64_t voices)
{
    write(Kind::kKeyOn).voices = voices;
}

void SoundRequests::key_off(uint64_t voices)
{
    write(Kind::kKeyOff).voices = voices;
}

void SoundRequests::silence(uint64_t voices)
{
    write(Kind::kSilence).voices = voices;
}

void SoundRequests::set_muffling(int voice, float highest_pitch)
{
    write(Kind::kMuffling, voice).highest_pitch = highest_pitch;
}

void SoundRequests::set_reverb_voices(uint64_t voices)
{
    write(Kind::kReverbVoices).voices = voices;
}

void SoundRequests::set_limited_voices(uint64_t voices)
{
    write(Kind::kLimitedVoices).voices = voices;
}

void SoundRequests::set_detailed(bool detailed)
{
    write(Kind::kDetailed).on = detailed;
}

void SoundRequests::add_song_run(int voice, SongRun* run)
{
    write(Kind::kSongRun, voice).song_run = run;
}

void SoundRequests::set_song_run(int voice, uint64_t run)
{
    write(Kind::kGameSongRun, voice).run = run;
}

void SoundRequests::hold_songs(bool held)
{
    write(Kind::kHoldSongs).on = held;
}

void SoundRequests::put_song(int voice, uint64_t run, uint32_t position)
{
    write(Kind::kPutSong, voice).place = {run, position};
}

void SoundRequests::set_main_volume(uint16_t left, uint16_t right)
{
    write(Kind::kMainVolume).volume = {left, right};
}

void SoundRequests::set_reverb_volume(int16_t left, int16_t right)
{
    write(Kind::kReverbVolume).volume = {left, right};
}

void SoundRequests::set_reverb_enabled(bool enabled)
{
    write(Kind::kReverbEnabled).on = enabled;
}

void SoundRequests::clear_reverb()
{
    write(Kind::kClearReverb);
}

void SoundRequests::set_clip_volume(int16_t left, int16_t right)
{
    write(Kind::kClipVolume).volume = {left, right};
}

void SoundRequests::set_clip_mix(uint8_t volume, bool mono)
{
    write(Kind::kClipMix).clip_mix = {volume, mono};
}

void SoundRequests::play_clip(ClipSamples* clip)
{
    write(Kind::kPlayClip).clip = clip;
}

void SoundRequests::stop_clip()
{
    write(Kind::kStopClip);
}

void SoundRequests::start_tune(int channel, const music::Tune* tune, int voices)
{
    write(Kind::kStartTune, channel).start = {tune, voices};
}

void SoundRequests::change_tune(int channel, const music::Tune* tune)
{
    write(Kind::kChangeTune, channel).tune = tune;
}

void SoundRequests::stop_tune(int channel)
{
    write(Kind::kStopTune, channel);
}

void SoundRequests::set_tune_volume(int channel, int setting, int level)
{
    write(Kind::kTuneVolume, channel).tune_volume = {setting, level};
}

void SoundRequests::set_tune_layer(int channel, uint16_t tracks, int level)
{
    write(Kind::kTuneLayer, channel).layer = {tracks, level};
}

void SoundRequests::set_mono(bool mono)
{
    write(Kind::kMono).on = mono;
}

void SoundRequests::send()
{
    const uint64_t sent = sent_.load(std::memory_order_relaxed);
    if (!writing_.empty() && sent - taken_.load(std::memory_order_acquire) < kSends) {
        // The room of a send taken long ago is written again
        std::swap(writing_, sent_requests_[sent % kSends]);
        writing_.clear();
        sent_.store(sent + 1, std::memory_order_release);
    }
    std::erase_if(kept_, [this](const Kept& kept) { return taken(kept.mark); });
}

void SoundRequests::keep(std::shared_ptr<const void> thing)
{
    if (thing) {
        kept_.push_back({std::move(thing), mark()});
    }
}

// What is written now goes out with the next send
uint64_t SoundRequests::mark() const
{
    return sent_.load(std::memory_order_relaxed) + (writing_.empty() ? 0 : 1);
}

bool SoundRequests::taken(uint64_t mark) const
{
    return taken_.load(std::memory_order_acquire) >= mark;
}

void SoundRequests::take(Mixer& mixer, music::Music& music)
{
    const uint64_t sent = sent_.load(std::memory_order_acquire);
    for (uint64_t next = taken_.load(std::memory_order_relaxed); next < sent; ++next) {
        for (const SoundRequest& r : sent_requests_[next % kSends]) {
            switch (r.kind) {
            case Kind::kVolume:
                mixer.set_volume(r.voice, uint16_t(r.volume.left), uint16_t(r.volume.right));
                break;
            case Kind::kPitch:
                mixer.set_pitch(r.voice, r.pitch);
                break;
            case Kind::kSample:
                mixer.set_sample(r.voice, r.sample);
                break;
            case Kind::kEnvelope:
                mixer.set_envelope(r.voice, r.envelope);
                break;
            case Kind::kKeyOn:
                mixer.key_on(r.voices);
                break;
            case Kind::kKeyOff:
                mixer.key_off(r.voices);
                break;
            case Kind::kSilence:
                mixer.silence(r.voices);
                break;
            case Kind::kMuffling:
                mixer.set_muffling(r.voice, r.highest_pitch);
                break;
            case Kind::kReverbVoices:
                mixer.set_reverb_voices(r.voices);
                break;
            case Kind::kLimitedVoices:
                mixer.set_limited_voices(r.voices);
                break;
            case Kind::kDetailed:
                mixer.set_detailed(r.on);
                break;
            case Kind::kSongRun:
                mixer.add_song_run(r.voice, r.song_run);
                break;
            case Kind::kGameSongRun:
                mixer.set_song_run(r.voice, r.run);
                break;
            case Kind::kHoldSongs:
                mixer.hold_songs(r.on);
                break;
            case Kind::kPutSong:
                mixer.put_song(r.voice, r.place.run, r.place.position);
                break;
            case Kind::kMainVolume:
                mixer.set_main_volume(uint16_t(r.volume.left), uint16_t(r.volume.right));
                break;
            case Kind::kReverbVolume:
                mixer.set_reverb_volume(int16_t(r.volume.left), int16_t(r.volume.right));
                break;
            case Kind::kReverbEnabled:
                mixer.set_reverb_enabled(r.on);
                break;
            case Kind::kClearReverb:
                mixer.clear_reverb();
                break;
            case Kind::kClipVolume:
                mixer.set_clip_volume(int16_t(r.volume.left), int16_t(r.volume.right));
                break;
            case Kind::kClipMix:
                mixer.set_clip_mix(r.clip_mix.volume, r.clip_mix.mono);
                break;
            case Kind::kPlayClip:
                mixer.play_clip(r.clip);
                break;
            case Kind::kStopClip:
                mixer.stop_clip();
                break;
            case Kind::kStartTune:
                music.start(r.voice, *r.start.tune, r.start.voices);
                break;
            case Kind::kChangeTune:
                music.change(r.voice, *r.tune);
                break;
            case Kind::kStopTune:
                music.stop(r.voice);
                break;
            case Kind::kTuneVolume:
                music.set_volume(r.voice, r.tune_volume.setting, r.tune_volume.level);
                break;
            case Kind::kTuneLayer:
                music.set_layer(r.voice, r.layer.tracks, r.layer.level);
                break;
            case Kind::kMono:
                music.set_mono(r.on);
                break;
            }
        }
        taken_.store(next + 1, std::memory_order_release);
    }
}

}  // namespace audio
