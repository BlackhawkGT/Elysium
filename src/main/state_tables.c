#include "audio_state.h"
#include "main_tables.h"

/* 0x8001AFD8 */
int IsCurrentStreamStopped(void)
{
    return (g_discVoicePlaybackFlags & 1) ^ 1;
}

/* 0x80020C7C */
int AreAudioChannelFadesDone(uint32_t flags)
{
    return (~g_audioFadeStatus & flags) == 0;
}

/* 0x8001C124 */
char *GetDiscFileName(unsigned int bank, unsigned int index)
{
    return g_placeholderDiscFileName;
}

/* 0x8001C0FC */
DiscFileRecord *GetDiscFileRecord(unsigned int bank, unsigned int index)
{
    DiscFileRecord *records = g_discFileTables[bank];

    return records + index;
}

/* 0x8001EE60 */
int FindSoundBankByTag(int tag)
{
    unsigned int index;

    for (index = 0; index < 5; index++) {
        if (g_soundBanks[index].tag == tag) {
            return index;
        }
    }
    return -1;
}

/* 0x8001D83C */
void SetAudioModeFlags(uint32_t flags)
{
    g_audioState.playbackFlags = flags;
    if (flags & AUDIO_HAS_BATTLE_MUSIC) {
        g_audioState.battleMusicSound = flags >> 8;
    }
}
