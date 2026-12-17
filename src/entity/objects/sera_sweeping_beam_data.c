#include "sera_sweeping_beam.h"
#include "state_tables.h"
#include "game_globals.h"
#include "game_functions.h"
#include "object_state_dispatch.h"
#include "scalar_types.h"

/* 0x8010148C */
SeraSweepingBeamState g_seraSweepingBeamStates[] = {
    SeraSweepingBeam_SpawnChildRing,
    SeraSweepingBeam_SweepBeamTowardPlayer,
    SeraSweepingBeam_TestBeamAgainstEntities,
};

void SeraSweepingBeam_CalincaTundra_Init(SceneObject *self);
void SeraSweepingBeam_DebugRotateAndDraw(SceneObject *self);
void SeraSweepingBeam_FadeOutAndRemove(SceneObject *self);

/* 0x800FD860 in DAT/ST0E01T.BIN */
SceneObjectFunc g_seraSweepingBeamCalincaTundraStates[3] = {
    SeraSweepingBeam_CalincaTundra_Init,
    SeraSweepingBeam_DebugRotateAndDraw,
    SeraSweepingBeam_FadeOutAndRemove,
};

/* 0x800FD86C in DAT/ST0E01T.BIN */
uint32_t g_unusedSeraSweepingBeamWords[3] = { 0, 0, 0 };

/* 0x800FD880 */
uint32_t g_seraSweepingBeamStripColors[2] = {
    0xff4000,
    0xff0000,
};

#if MML2_REGION_JP
/* 0x800FD888 */
uint8_t g_seraSweepingBeamWidths[4] = {
    16,
    109,
    112,
    92,
};
#else
/* 0x800FD888 */
uint8_t g_seraSweepingBeamWidths[4] = {
    16,
    0,
    66,
    48,
};
#endif

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_sera_sweeping_beam_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_seraSweepingBeamCalincaTundraStates, sizeof(g_seraSweepingBeamCalincaTundraStates)},
    {"DAT/ST0E01T.BIN", (void *)&g_seraSweepingBeamStripColors, sizeof(g_seraSweepingBeamStripColors)},
    {"DAT/ST0E01T.BIN", (void *)&g_seraSweepingBeamWidths, sizeof(g_seraSweepingBeamWidths)},
    {"DAT/ST0E01T.BIN", (void *)&g_unusedSeraSweepingBeamWords, sizeof(g_unusedSeraSweepingBeamWords)},
    {"DAT/ST0E02T.BIN", (void *)&g_seraSweepingBeamCalincaTundraStates, sizeof(g_seraSweepingBeamCalincaTundraStates)},
    {"DAT/ST0E02T.BIN", (void *)&g_seraSweepingBeamStripColors, sizeof(g_seraSweepingBeamStripColors)},
    {"DAT/ST0E02T.BIN", (void *)&g_seraSweepingBeamWidths, sizeof(g_seraSweepingBeamWidths)},
    {"DAT/ST0E02T.BIN", (void *)&g_unusedSeraSweepingBeamWords, sizeof(g_unusedSeraSweepingBeamWords)},
    {"DAT/ST0ET.BIN", (void *)&g_seraSweepingBeamCalincaTundraStates, sizeof(g_seraSweepingBeamCalincaTundraStates)},
    {"DAT/ST0ET.BIN", (void *)&g_seraSweepingBeamStripColors, sizeof(g_seraSweepingBeamStripColors)},
    {"DAT/ST0ET.BIN", (void *)&g_seraSweepingBeamWidths, sizeof(g_seraSweepingBeamWidths)},
    {"DAT/ST0ET.BIN", (void *)&g_unusedSeraSweepingBeamWords, sizeof(g_unusedSeraSweepingBeamWords)},
    {"DAT/ST5CT.BIN", (void *)&g_seraSweepingBeamStates, sizeof(g_seraSweepingBeamStates)},
    {0},
};
