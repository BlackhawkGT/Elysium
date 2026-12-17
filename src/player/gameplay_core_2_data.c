#include "game_player_animation.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800E0930 */
SavedPlayerState g_savedPlayerState = { 0, 0, 0, 0, 0, 0, 0, 0, 0, { { 0 }, { 0 } } };

/* 0x800E0942 */
uint16_t g_demoSavedControllerType = 0;

/* 0x800E0944 */
uint8_t g_playbackSavedButtonLayout = 0;

/* 0x800E0945 */
uint8_t g_playbackSavedAnalogButtonLayout = 0;

#if MML2_REGION_JP
uint16_t g_playbackSavedPadding = 0;
#else
uint8_t g_playbackSavedInvertLook = 0;
uint8_t g_playbackSavedSpecialAutoLockOn = 0;
uint8_t g_playbackSavedMainAutoLockOn = 0;
uint8_t g_playbackSavedPadding = 0;
uint16_t g_playbackSavedPadding2 = 0;
#endif

/* 0x80069308 in the main program */
uint32_t g_subScreenFileSectorOffset = 85;

/* 0x8006930C */
/* Size of the part of SUBSCN.BIN that starts at that sector. Nothing reads it. */
uint32_t g_subScreenFileSizeBytes = 0xE000;

/* The tables a load of their file puts back */
const FileTable g_fileTables_player_gameplay_core_2_data[] = {
    {"COMMON/GAME.BIN", (void *)&g_demoSavedControllerType, sizeof(g_demoSavedControllerType)},
    {"COMMON/GAME.BIN", (void *)&g_playbackSavedAnalogButtonLayout, sizeof(g_playbackSavedAnalogButtonLayout)},
    {"COMMON/GAME.BIN", (void *)&g_playbackSavedButtonLayout, sizeof(g_playbackSavedButtonLayout)},
    {"COMMON/GAME.BIN", (void *)&g_playbackSavedInvertLook, sizeof(g_playbackSavedInvertLook)},
    {"COMMON/GAME.BIN", (void *)&g_playbackSavedMainAutoLockOn, sizeof(g_playbackSavedMainAutoLockOn)},
    {"COMMON/GAME.BIN", (void *)&g_playbackSavedPadding, sizeof(g_playbackSavedPadding)},
    {"COMMON/GAME.BIN", (void *)&g_playbackSavedPadding2, sizeof(g_playbackSavedPadding2)},
    {"COMMON/GAME.BIN", (void *)&g_playbackSavedSpecialAutoLockOn, sizeof(g_playbackSavedSpecialAutoLockOn)},
    {"COMMON/GAME.BIN", (void *)&g_savedPlayerState, sizeof(g_savedPlayerState)},
    {0},
};
