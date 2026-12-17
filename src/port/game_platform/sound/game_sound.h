#pragma once
// The cutscene voices from the data folder's XA files, through the clip player and the mixer
#include <cstdint>
#include <string>

class DataFolder;

namespace audio {
class SoundRequests;
}

namespace game_sound {

// Called once before the game starts. The voices come from game_data's voices' disc.
void connect(audio::SoundRequests& requests);
// Stops reading the voices, before the mixer goes away
void disconnect();
// Waits until the clip player has a second of the clip ready, or all of it
void wait_for_voice_reader();
// A voice clip by its place on the US disc, as the game's voice tables give it (voice file, first and last sector, XA
// channel). It plays from the voices' disc at the same clip's place there.
void start_clip(int file, uint32_t first_sector, uint32_t last_sector, int channel);
// The game moved the drive to a clip before asking for it, so its start is read ahead
void prepare_clip(int file, uint32_t first_sector, uint32_t last_sector, int channel);
void stop_clip();
// False once the clip's length has gone by in the game's time, or when none plays
bool clip_playing();
// The CD drive's volume for the clip in its 128ths (DsMix), with mono each side getting half of both
void set_clip_mix(int volume, bool mono);
// Notes a voice clip the game asks for in the trace
void note_clip(int value);
// Notes in the trace a voice of the mixer that starts ('k'), with where its sample is
void note_voice(char what, int voice, uint32_t sample);
// Adds a note of the objects' own voices to the trace ('o' a request's object and the channels it starts, 'e' a
// voice it starts beside them, 'z' a sounding voice that gave way, 'v' the voices playing)
void note_text(const char* text);
// The voice clip that plays, with its voice file's number and its place in that file, and how far it has played in
// seconds; false when none plays
bool voice_clip_played(int& file, int& clip, double& seconds);
// For Elysium --trace. While on, the voice clips the game asks for are noted, and take_trace hands over what was noted
// since it was last called.
void trace(bool on);
std::string take_trace();

}  // namespace game_sound
