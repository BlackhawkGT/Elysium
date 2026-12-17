/* How distant sounds fade and grow muffled with the Sound detail setting on Detailed, every distance coming from
   the game's own limit. */
#include <math.h>

#include "audio_levels.h"
#include "audio_sequence_engine.h"
#include "audio_spatial.h"
#include "main_commands.h"

int g_soundDetailed = 0;
int g_soundRangeScale = 1;
int g_soundRequests = 24;

void UseSoundDetail(int detailed)
{
    g_soundDetailed = detailed;
    g_soundRangeScale = detailed ? 2 : 1;
    /* AllocateAudioCommand (0x800200B4) takes 24 a frame on the PS1 */
    g_soundRequests = detailed ? MAIN_COMMAND_COUNT : 24;
    MixerUseSoundDetail();
}

/* The highest pitch still clear at half the game's limit, in Hz. It halves with every further half of the limit. */
#define CLEAR_PITCH_AT_HALF_LIMIT 16000.0

/* The game's straight fade up to half its limit. A curve that falls as 1 over the distance touches that line there,
   so it takes over, and past the game's limit it also eases to silence at the new one. */
int SoundLevelAtDistance(int level, int distance)
{
    const int limit = AUDIO_DISTANCE_LIMIT / g_soundRangeScale;
    int curve;
    if (!g_soundDetailed || distance <= limit / 2) {
        return AudioLevelProduct(level, limit - distance) / limit;
    }
    curve = AudioLevelProduct(level, limit / 4) / distance;
    if (distance <= limit) {
        return curve;
    }
    return AudioLevelProduct(curve, AUDIO_DISTANCE_LIMIT - distance) / (AUDIO_DISTANCE_LIMIT - limit);
}

int SoundPastGameLimit(int distance)
{
    return distance > AUDIO_DISTANCE_LIMIT / g_soundRangeScale;
}

void MuffleSoundVoice(int voice, int distance)
{
    const int half = AUDIO_DISTANCE_LIMIT / g_soundRangeScale / 2;
    if (voice < AUDIO_FIRST_LOOPING_VOICE || distance < 0) {
        return;
    }
    if (!g_soundDetailed || distance <= half) {
        MixerMuffleVoice(voice, 0);
    } else {
        MixerMuffleVoice(voice, (float)(CLEAR_PITCH_AT_HALF_LIMIT * pow(0.5, (double)(distance - half) / half)));
    }
}
