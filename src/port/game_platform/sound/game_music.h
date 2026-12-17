#pragma once
// The game's music below StartMusic (game_music.cpp)

#ifdef __cplusplus
namespace audio {
class SoundRequests;
class SampleStore;
}

namespace game_music {

void connect(audio::SoundRequests* requests, audio::SampleStore* store);
// The game handed samples over, so the tunes' next notes play what now lies at their tones' places
void samples_stored();

}  // namespace game_music

extern "C" {
#endif

/* Moves the music's time on by a frame of the game, `refreshes` screen refreshes long */
void AdvanceMusic(int refreshes);

#ifdef __cplusplus
}
#endif
