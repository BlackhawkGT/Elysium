#include "game_functions.h"
#include "game_globals.h"
#include "explosion_blast.h"
#include "handler_tables.h"
#include "state_tables.h"

/* 0x801013CC in DAT/ST5CT.BIN */
BlastScriptStep g_explosionBlastScript0[4] = {
    /* 0 */ { 0, 1, 1 },
    /* 1 */ { 1, 0, 2 },
    /* 2 */ { 2, 0, 0 },
    /* 3 */ { -1, 0, 0 },
};

/* 0x801013DC in DAT/ST5CT.BIN */
BlastScriptStep g_explosionBlastScript1[4] = {
    /* 0 */ { 3, 1, 1 },
    /* 1 */ { 4, 0, 2 },
    /* 2 */ { 5, 0, 0 },
    /* 3 */ { -1, 0, 0 },
};

/* 0x801013EC in DAT/ST5CT.BIN */
BlastScriptStep g_explosionBlastScript2[13] = {
    /* 0 */ { 6, 2, 0 },
    /* 1 */ { 7, 0, 2 },
    /* 2 */ { 8, 2, 2 },
    /* 3 */ { 6, 0, 0 },
    /* 4 */ { 7, 2, 2 },
    /* 5 */ { 8, 0, 2 },
    /* 6 */ { 6, 2, 0 },
    /* 7 */ { 7, 0, 2 },
    /* 8 */ { 8, 2, 2 },
    /* 9 */ { 6, 0, 0 },
    /* 10 */ { 7, 2, 2 },
    /* 11 */ { 8, 0, 2 },
    /* 12 */ { -1, 0, 0 },
};

/* 0x80101420 in DAT/ST5CT.BIN */
BlastScriptStep g_explosionBlastScript3[10] = {
    /* 0 */ { 11, 1, 0 },
    /* 1 */ { 12, 0, 1 },
    /* 2 */ { 13, 1, 2 },
    /* 3 */ { 11, 0, 0 },
    /* 4 */ { 12, 1, 1 },
    /* 5 */ { 13, 0, 2 },
    /* 6 */ { 11, 1, 0 },
    /* 7 */ { 12, 0, 1 },
    /* 8 */ { 13, 1, 2 },
    /* 9 */ { -1, 0, 0 },
};

/* 0x80101448 in DAT/ST5CT.BIN */
BlastScriptStep g_explosionBlastScript4[7] = {
    /* 0 */ { 15, 1, 0 },
    /* 1 */ { 16, 0, 1 },
    /* 2 */ { 17, 1, 2 },
    /* 3 */ { 15, 1, 0 },
    /* 4 */ { 16, 0, 1 },
    /* 5 */ { 17, 1, 2 },
    /* 6 */ { -1, 0, 0 },
};

/* 0x80101464 in DAT/ST5CT.BIN */
/* 0x8010123C in DAT/ST0FT.BIN */
BlastScriptStep *g_explosionBlastScripts[5] = {
    g_explosionBlastScript0, g_explosionBlastScript1, g_explosionBlastScript2,
    g_explosionBlastScript3, g_explosionBlastScript4,
};

void ExplosionBlast_Init(SceneObject *self);
void ExplosionBlast_Update(SceneObject *self);

/* 0x801074B0 */
SceneObjectFunc g_explosionBlastStates[] = {
    ExplosionBlast_Init,
    ExplosionBlast_Update,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_explosion_blast_data[] = {
    {"DAT/ST0FT.BIN", (void *)&g_explosionBlastScript0, sizeof(g_explosionBlastScript0)},
    {"DAT/ST0FT.BIN", (void *)&g_explosionBlastScript1, sizeof(g_explosionBlastScript1)},
    {"DAT/ST0FT.BIN", (void *)&g_explosionBlastScript2, sizeof(g_explosionBlastScript2)},
    {"DAT/ST0FT.BIN", (void *)&g_explosionBlastScript3, sizeof(g_explosionBlastScript3)},
    {"DAT/ST0FT.BIN", (void *)&g_explosionBlastScript4, sizeof(g_explosionBlastScript4)},
    {"DAT/ST0FT.BIN", (void *)&g_explosionBlastScripts, sizeof(g_explosionBlastScripts)},
    {"DAT/ST12T.BIN", (void *)&g_explosionBlastScript0, sizeof(g_explosionBlastScript0)},
    {"DAT/ST12T.BIN", (void *)&g_explosionBlastScript1, sizeof(g_explosionBlastScript1)},
    {"DAT/ST12T.BIN", (void *)&g_explosionBlastScript2, sizeof(g_explosionBlastScript2)},
    {"DAT/ST12T.BIN", (void *)&g_explosionBlastScript3, sizeof(g_explosionBlastScript3)},
    {"DAT/ST12T.BIN", (void *)&g_explosionBlastScript4, sizeof(g_explosionBlastScript4)},
    {"DAT/ST12T.BIN", (void *)&g_explosionBlastScripts, sizeof(g_explosionBlastScripts)},
    {"DAT/ST14T.BIN", (void *)&g_explosionBlastScript0, sizeof(g_explosionBlastScript0)},
    {"DAT/ST14T.BIN", (void *)&g_explosionBlastScript1, sizeof(g_explosionBlastScript1)},
    {"DAT/ST14T.BIN", (void *)&g_explosionBlastScript2, sizeof(g_explosionBlastScript2)},
    {"DAT/ST14T.BIN", (void *)&g_explosionBlastScript3, sizeof(g_explosionBlastScript3)},
    {"DAT/ST14T.BIN", (void *)&g_explosionBlastScript4, sizeof(g_explosionBlastScript4)},
    {"DAT/ST14T.BIN", (void *)&g_explosionBlastScripts, sizeof(g_explosionBlastScripts)},
    {"DAT/ST1703T.BIN", (void *)&g_explosionBlastScript0, sizeof(g_explosionBlastScript0)},
    {"DAT/ST1703T.BIN", (void *)&g_explosionBlastScript1, sizeof(g_explosionBlastScript1)},
    {"DAT/ST1703T.BIN", (void *)&g_explosionBlastScript2, sizeof(g_explosionBlastScript2)},
    {"DAT/ST1703T.BIN", (void *)&g_explosionBlastScript3, sizeof(g_explosionBlastScript3)},
    {"DAT/ST1703T.BIN", (void *)&g_explosionBlastScript4, sizeof(g_explosionBlastScript4)},
    {"DAT/ST1703T.BIN", (void *)&g_explosionBlastScripts, sizeof(g_explosionBlastScripts)},
    {"DAT/ST1703T.BIN", (void *)&g_explosionBlastStates, sizeof(g_explosionBlastStates)},
    {"DAT/ST1704T.BIN", (void *)&g_explosionBlastScript0, sizeof(g_explosionBlastScript0)},
    {"DAT/ST1704T.BIN", (void *)&g_explosionBlastScript1, sizeof(g_explosionBlastScript1)},
    {"DAT/ST1704T.BIN", (void *)&g_explosionBlastScript2, sizeof(g_explosionBlastScript2)},
    {"DAT/ST1704T.BIN", (void *)&g_explosionBlastScript3, sizeof(g_explosionBlastScript3)},
    {"DAT/ST1704T.BIN", (void *)&g_explosionBlastScript4, sizeof(g_explosionBlastScript4)},
    {"DAT/ST1704T.BIN", (void *)&g_explosionBlastScripts, sizeof(g_explosionBlastScripts)},
    {"DAT/ST1704T.BIN", (void *)&g_explosionBlastStates, sizeof(g_explosionBlastStates)},
    {"DAT/ST1706T.BIN", (void *)&g_explosionBlastScript0, sizeof(g_explosionBlastScript0)},
    {"DAT/ST1706T.BIN", (void *)&g_explosionBlastScript1, sizeof(g_explosionBlastScript1)},
    {"DAT/ST1706T.BIN", (void *)&g_explosionBlastScript2, sizeof(g_explosionBlastScript2)},
    {"DAT/ST1706T.BIN", (void *)&g_explosionBlastScript3, sizeof(g_explosionBlastScript3)},
    {"DAT/ST1706T.BIN", (void *)&g_explosionBlastScript4, sizeof(g_explosionBlastScript4)},
    {"DAT/ST1706T.BIN", (void *)&g_explosionBlastScripts, sizeof(g_explosionBlastScripts)},
    {"DAT/ST1706T.BIN", (void *)&g_explosionBlastStates, sizeof(g_explosionBlastStates)},
    {"DAT/ST17T.BIN", (void *)&g_explosionBlastScript0, sizeof(g_explosionBlastScript0)},
    {"DAT/ST17T.BIN", (void *)&g_explosionBlastScript1, sizeof(g_explosionBlastScript1)},
    {"DAT/ST17T.BIN", (void *)&g_explosionBlastScript2, sizeof(g_explosionBlastScript2)},
    {"DAT/ST17T.BIN", (void *)&g_explosionBlastScript3, sizeof(g_explosionBlastScript3)},
    {"DAT/ST17T.BIN", (void *)&g_explosionBlastScript4, sizeof(g_explosionBlastScript4)},
    {"DAT/ST17T.BIN", (void *)&g_explosionBlastScripts, sizeof(g_explosionBlastScripts)},
    {"DAT/ST17T.BIN", (void *)&g_explosionBlastStates, sizeof(g_explosionBlastStates)},
    {"DAT/ST2502T.BIN", (void *)&g_explosionBlastScript0, sizeof(g_explosionBlastScript0)},
    {"DAT/ST2502T.BIN", (void *)&g_explosionBlastScript1, sizeof(g_explosionBlastScript1)},
    {"DAT/ST2502T.BIN", (void *)&g_explosionBlastScript2, sizeof(g_explosionBlastScript2)},
    {"DAT/ST2502T.BIN", (void *)&g_explosionBlastScript3, sizeof(g_explosionBlastScript3)},
    {"DAT/ST2502T.BIN", (void *)&g_explosionBlastScript4, sizeof(g_explosionBlastScript4)},
    {"DAT/ST2502T.BIN", (void *)&g_explosionBlastScripts, sizeof(g_explosionBlastScripts)},
    {"DAT/ST25T.BIN", (void *)&g_explosionBlastScript0, sizeof(g_explosionBlastScript0)},
    {"DAT/ST25T.BIN", (void *)&g_explosionBlastScript1, sizeof(g_explosionBlastScript1)},
    {"DAT/ST25T.BIN", (void *)&g_explosionBlastScript2, sizeof(g_explosionBlastScript2)},
    {"DAT/ST25T.BIN", (void *)&g_explosionBlastScript3, sizeof(g_explosionBlastScript3)},
    {"DAT/ST25T.BIN", (void *)&g_explosionBlastScript4, sizeof(g_explosionBlastScript4)},
    {"DAT/ST25T.BIN", (void *)&g_explosionBlastScripts, sizeof(g_explosionBlastScripts)},
    {"DAT/ST2BT.BIN", (void *)&g_explosionBlastScript0, sizeof(g_explosionBlastScript0)},
    {"DAT/ST2BT.BIN", (void *)&g_explosionBlastScript1, sizeof(g_explosionBlastScript1)},
    {"DAT/ST2BT.BIN", (void *)&g_explosionBlastScript2, sizeof(g_explosionBlastScript2)},
    {"DAT/ST2BT.BIN", (void *)&g_explosionBlastScript3, sizeof(g_explosionBlastScript3)},
    {"DAT/ST2BT.BIN", (void *)&g_explosionBlastScript4, sizeof(g_explosionBlastScript4)},
    {"DAT/ST2BT.BIN", (void *)&g_explosionBlastScripts, sizeof(g_explosionBlastScripts)},
    {"DAT/ST3BT.BIN", (void *)&g_explosionBlastScript0, sizeof(g_explosionBlastScript0)},
    {"DAT/ST3BT.BIN", (void *)&g_explosionBlastScript1, sizeof(g_explosionBlastScript1)},
    {"DAT/ST3BT.BIN", (void *)&g_explosionBlastScript2, sizeof(g_explosionBlastScript2)},
    {"DAT/ST3BT.BIN", (void *)&g_explosionBlastScript3, sizeof(g_explosionBlastScript3)},
    {"DAT/ST3BT.BIN", (void *)&g_explosionBlastScript4, sizeof(g_explosionBlastScript4)},
    {"DAT/ST3BT.BIN", (void *)&g_explosionBlastScripts, sizeof(g_explosionBlastScripts)},
    {"DAT/ST41T.BIN", (void *)&g_explosionBlastScript0, sizeof(g_explosionBlastScript0)},
    {"DAT/ST41T.BIN", (void *)&g_explosionBlastScript1, sizeof(g_explosionBlastScript1)},
    {"DAT/ST41T.BIN", (void *)&g_explosionBlastScript2, sizeof(g_explosionBlastScript2)},
    {"DAT/ST41T.BIN", (void *)&g_explosionBlastScript3, sizeof(g_explosionBlastScript3)},
    {"DAT/ST41T.BIN", (void *)&g_explosionBlastScript4, sizeof(g_explosionBlastScript4)},
    {"DAT/ST41T.BIN", (void *)&g_explosionBlastScripts, sizeof(g_explosionBlastScripts)},
    {"DAT/ST42T.BIN", (void *)&g_explosionBlastScript0, sizeof(g_explosionBlastScript0)},
    {"DAT/ST42T.BIN", (void *)&g_explosionBlastScript1, sizeof(g_explosionBlastScript1)},
    {"DAT/ST42T.BIN", (void *)&g_explosionBlastScript2, sizeof(g_explosionBlastScript2)},
    {"DAT/ST42T.BIN", (void *)&g_explosionBlastScript3, sizeof(g_explosionBlastScript3)},
    {"DAT/ST42T.BIN", (void *)&g_explosionBlastScript4, sizeof(g_explosionBlastScript4)},
    {"DAT/ST42T.BIN", (void *)&g_explosionBlastScripts, sizeof(g_explosionBlastScripts)},
    {"DAT/ST43T.BIN", (void *)&g_explosionBlastScript0, sizeof(g_explosionBlastScript0)},
    {"DAT/ST43T.BIN", (void *)&g_explosionBlastScript1, sizeof(g_explosionBlastScript1)},
    {"DAT/ST43T.BIN", (void *)&g_explosionBlastScript2, sizeof(g_explosionBlastScript2)},
    {"DAT/ST43T.BIN", (void *)&g_explosionBlastScript3, sizeof(g_explosionBlastScript3)},
    {"DAT/ST43T.BIN", (void *)&g_explosionBlastScript4, sizeof(g_explosionBlastScript4)},
    {"DAT/ST43T.BIN", (void *)&g_explosionBlastScripts, sizeof(g_explosionBlastScripts)},
    {"DAT/ST4BT.BIN", (void *)&g_explosionBlastScript0, sizeof(g_explosionBlastScript0)},
    {"DAT/ST4BT.BIN", (void *)&g_explosionBlastScript1, sizeof(g_explosionBlastScript1)},
    {"DAT/ST4BT.BIN", (void *)&g_explosionBlastScript2, sizeof(g_explosionBlastScript2)},
    {"DAT/ST4BT.BIN", (void *)&g_explosionBlastScript3, sizeof(g_explosionBlastScript3)},
    {"DAT/ST4BT.BIN", (void *)&g_explosionBlastScript4, sizeof(g_explosionBlastScript4)},
    {"DAT/ST4BT.BIN", (void *)&g_explosionBlastScripts, sizeof(g_explosionBlastScripts)},
    {"DAT/ST4CT.BIN", (void *)&g_explosionBlastScript0, sizeof(g_explosionBlastScript0)},
    {"DAT/ST4CT.BIN", (void *)&g_explosionBlastScript1, sizeof(g_explosionBlastScript1)},
    {"DAT/ST4CT.BIN", (void *)&g_explosionBlastScript2, sizeof(g_explosionBlastScript2)},
    {"DAT/ST4CT.BIN", (void *)&g_explosionBlastScript3, sizeof(g_explosionBlastScript3)},
    {"DAT/ST4CT.BIN", (void *)&g_explosionBlastScript4, sizeof(g_explosionBlastScript4)},
    {"DAT/ST4CT.BIN", (void *)&g_explosionBlastScripts, sizeof(g_explosionBlastScripts)},
    {"DAT/ST51T.BIN", (void *)&g_explosionBlastScript0, sizeof(g_explosionBlastScript0)},
    {"DAT/ST51T.BIN", (void *)&g_explosionBlastScript1, sizeof(g_explosionBlastScript1)},
    {"DAT/ST51T.BIN", (void *)&g_explosionBlastScript2, sizeof(g_explosionBlastScript2)},
    {"DAT/ST51T.BIN", (void *)&g_explosionBlastScript3, sizeof(g_explosionBlastScript3)},
    {"DAT/ST51T.BIN", (void *)&g_explosionBlastScript4, sizeof(g_explosionBlastScript4)},
    {"DAT/ST51T.BIN", (void *)&g_explosionBlastScripts, sizeof(g_explosionBlastScripts)},
    {"DAT/ST5CT.BIN", (void *)&g_explosionBlastScript0, sizeof(g_explosionBlastScript0)},
    {"DAT/ST5CT.BIN", (void *)&g_explosionBlastScript1, sizeof(g_explosionBlastScript1)},
    {"DAT/ST5CT.BIN", (void *)&g_explosionBlastScript2, sizeof(g_explosionBlastScript2)},
    {"DAT/ST5CT.BIN", (void *)&g_explosionBlastScript3, sizeof(g_explosionBlastScript3)},
    {"DAT/ST5CT.BIN", (void *)&g_explosionBlastScript4, sizeof(g_explosionBlastScript4)},
    {"DAT/ST5CT.BIN", (void *)&g_explosionBlastScripts, sizeof(g_explosionBlastScripts)},
    {0},
};
