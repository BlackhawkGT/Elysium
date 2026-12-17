#include "character_functions.h"

void SetRouteTarget(Actor *self);
void WalkToRouteTarget(Actor *self);
void Townsperson_TakeRandomRouteBranch(Actor *self);
void Townsperson_SteerAwayFromWalls(Actor *self);
void Townsperson_WaitAndWatchPlayer(Actor *self);

/* 0x800EE23C in DAT/ST1AT.BIN */
ActorFunc g_townspersonWalkPhases[5] = {
    SetRouteTarget,
    WalkToRouteTarget,
    Townsperson_TakeRandomRouteBranch,
    Townsperson_SteerAwayFromWalls,
    Townsperson_WaitAndWatchPlayer,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_townsperson_9_data[] = {
    {"DAT/ST00T.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST08T.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST09T.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST0AT.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST0BT.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST0CT.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST0DT.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST1703T.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST1704T.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST1706T.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST17T.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST1902T.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST19T.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST1A01T.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST1AT.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST1B01T.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST1BT.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST1F01T.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST1F02T.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST1FT.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST20T.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST24T.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST2502T.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST25T.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST2901T.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST29T.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST2AT.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST2CT.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST3BT.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST3C01T.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST3CT.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST3DT.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST3ET.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST3FT.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST40T.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST47T.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {"DAT/ST4AT.BIN", (void *)&g_townspersonWalkPhases, sizeof(g_townspersonWalkPhases)},
    {0},
};
