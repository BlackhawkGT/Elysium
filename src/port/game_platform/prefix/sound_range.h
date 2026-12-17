#pragma once
/* How far sounds reach, how they fade and grow muffled with distance, and how many sound requests the game takes a
   frame, by the Sound detail setting */

#ifdef __cplusplus
extern "C" {
#endif
/* 1 with the Sound detail setting on Detailed */
extern int g_soundDetailed;
/* How many times the game's distance sounds reach, 2 with Detailed */
extern int g_soundRangeScale;
/* The sound requests the game takes a frame, the PS1's 24 or with Detailed all the queue holds */
extern int g_soundRequests;
/* Detailed when `detailed` is 1, Original when 0 */
void UseSoundDetail(int detailed);
int SoundLevelAtDistance(int level, int distance);
int SoundPastGameLimit(int distance);
/* Muffles what plays on a voice for a sound this far away. The channels below 16 are the music, which stays clear. */
void MuffleSoundVoice(int voice, int distance);
/* The mixer's side of UseSoundDetail and MuffleSoundVoice */
void MixerUseSoundDetail(void);
/* 0 leaves the voice clear */
void MixerMuffleVoice(int voice, float highestPitch);
#ifdef __cplusplus
}
#endif
