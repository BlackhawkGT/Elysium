#include "game_flag_load.h"
#include "game_functions.h"
#include "game_task_loop.h"
#include "game_bin_flags.h"
#include "flag_names.h"
#include "stage_event_reset.h"


/* 0x800C0E78 */
void ToggleSceneCommandPauseFlag(void)
{
    g_sceneCommandFlags ^= 0x80;
}

/* 0x800C0F28 */
void ClearInitialSceneCommandState(void)
{
    if (g_sceneCommandFlags == 0x40) {
        g_sceneCommandFlags = 0;
    }
}

/* 0x800C0490 */
void SetGameFlag(unsigned int flag)
{
    unsigned int index = flag >> 3;

    g_gameFlags[index] |= 1 << (flag & 7);
}

/* 0x800C04BC */
void ClearGameFlag(unsigned int flag)
{
    unsigned int index = flag >> 3;

    g_gameFlags[index] &= ~(1 << (flag & 7));
}

/* 0x800C01BC */
void LoadGameFlags(int restore)
{
    if (restore == 0) {
        ClearGameFlagGroup(0);
    } else {
        Copy32ByteUnits(g_saveBuffer.gameFlags, &g_gameFlagStorage, 9);
        ClearGameFlag(FLAG_PAUSE_AND_RESET_DISABLED);
    }
}
