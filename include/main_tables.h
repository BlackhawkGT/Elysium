#ifndef MML2_MAIN_TABLES_H
#define MML2_MAIN_TABLES_H

#include "audio_state.h"
#include "scalar_types.h"

typedef union DiscAudioJobsReady {
    uint32_t word;
    struct {
        uint8_t soundJobs[2];
        uint8_t musicJobs[2];
    } ready;
    struct {
        uint8_t _00[2];
        uint8_t _02;
        uint8_t _03;
    } bytes;
} DiscAudioJobsReady;

typedef struct DiscFileRecord {
    uint32_t sector;
    uint32_t sizeBytes;
    uint32_t firstWord; /* the file's first 4 bytes; the first sector read is checked against them */
} DiscFileRecord;

extern uint32_t g_discVoicePlaybackFlags;
extern DiscAudioJobsReady g_discAudioJobsReady; /* 0x80079048 */
extern AudioState g_audioState;
extern SoundBankRecord g_soundBanks[5];
extern DiscFileRecord *g_discFileTables[];
extern char g_placeholderDiscFileName[];

int IsCurrentStreamStopped(void);
int AreAudioChannelFadesDone(uint32_t flags);
int GetFreeMusicJobSlot(void);
int IsCurrentStreamPlaying(void);
char *GetDiscFileName(unsigned int bank, unsigned int index);
DiscFileRecord *GetDiscFileRecord(unsigned int bank, unsigned int index);
int FindSoundBankByTag(int tag);
void SetAudioModeFlags(uint32_t flags);

#include "game_globals.h"

#endif
