#pragma once
// The PS1's sound library as the game calls it (sound_library.cpp), answered by the mixer

#include <cstddef>
#include <cstdint>

namespace audio {
class SoundRequests;
class SampleStore;
class Mixer;
}

namespace sound_library {

// The mixer is only asked what it still holds
void connect(audio::SoundRequests* requests, audio::SampleStore* store, const audio::Mixer* mixer);
// Also lets go of the samples and the song's runs the mixer is done with
void send();
// The voices' volume setting, 0 to 127, on top of the game's own CD volume
void set_voices_setting(int volume);
// Runs the library's stream before each pass of the game's disc requests, making the callbacks of the transfers since
// the last pass and sending the next runs once the voices have played theirs
void update_stream();
// A run of the staff roll's song the game reads into one of its stream buffers, which the voices name by its address
void keep_song_part(uintptr_t buffer, const uint8_t* bytes, size_t size);
// After the game's time left out a stretch the sound played on through, the song's voices go back to where the
// game's time has them
void put_song_in_game_time();
// Moves every voice the game reads back on by this many screen refreshes
void advance(int refreshes);
// The game's time in samples, 44100 a second
uint64_t samples();

}  // namespace sound_library
