#include "game_globals.h"
#include "state_tables.h"

void Townsperson_WalkAndLookAround(Actor *self);
void Townsperson_RunIdleKind(Actor *self);
void Townsperson_TalkToPlayer(Actor *self);
void Townsperson_WatchPlayerWhileNear(Actor *self);
void Townsperson_WaitAfterBump(Actor *self);

/* 0x800EE228 in DAT/ST1AT.BIN */
ActorFunc g_townspersonBehaviorSteps[5] = {
    Townsperson_WalkAndLookAround,    Townsperson_RunIdleKind,   Townsperson_TalkToPlayer,
    Townsperson_WatchPlayerWhileNear, Townsperson_WaitAfterBump,
};

void Roll_NinoRoofScene_Init(Actor *self);
void Roll_NinoRoofScene_RunVariant(Actor *self);

/* 0x801072F0 in DAT/ST1802T.BIN */
ActorFunc g_rollNinoRoofSceneStates[] = {
    Roll_NinoRoofScene_Init,
    Roll_NinoRoofScene_RunVariant,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_townsperson_6_data[] = {
    {"DAT/ST00T.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST08T.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST09T.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST0AT.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST0BT.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST0CT.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST0DT.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST1703T.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST1704T.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST1706T.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST17T.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST1802T.BIN", (void *)&g_rollNinoRoofSceneStates, sizeof(g_rollNinoRoofSceneStates)},
    {"DAT/ST1804T.BIN", (void *)&g_rollNinoRoofSceneStates, sizeof(g_rollNinoRoofSceneStates)},
    {"DAT/ST18T.BIN", (void *)&g_rollNinoRoofSceneStates, sizeof(g_rollNinoRoofSceneStates)},
    {"DAT/ST1902T.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST19T.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST1A01T.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST1AT.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST1B01T.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST1BT.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST1F01T.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST1F02T.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST1FT.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST20T.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST2502T.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST25T.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST2901T.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST29T.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST2AT.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST2CT.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST3BT.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST3C01T.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST3CT.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST3DT.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST3ET.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST3FT.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST40T.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST47T.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {"DAT/ST4AT.BIN", (void *)&g_townspersonBehaviorSteps, sizeof(g_townspersonBehaviorSteps)},
    {0},
};
