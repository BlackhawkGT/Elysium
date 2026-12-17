#include "collision_shape.h"
#include "engurbot_spawn_steps.h"
#include "engurbot_callbacks.h"
#include "entity.h"
#include "entity_helpers.h"
#include "face_animation.h"
#include "game_functions.h"
#include "game_globals.h"
#include "state_tables.h"
#include "scalar_types.h"

void Engurbot_Init(Actor *self);
void Engurbot_RunStep(Actor *self);

/* 0x80104240 in DAT/ST42T.BIN */
/* 0x80100F60 in DAT/ST41T.BIN */
ActorFunc g_engurbotStates[] = {
    Engurbot_Init,
    Engurbot_RunStep,
    RemoveActorState,
};

void Engurbot_TurnAndSpawnHorokkos(Actor *self);
void Engurbot_ExplodeAndDropPickups(Actor *self);
void Engurbot_RecoverFromStagger(Actor *self);

/* 0x8010424C in DAT/ST42T.BIN */
/* 0x80100F6C in DAT/ST41T.BIN */
ActorFunc g_engurbotSpawnSteps[] = {
    Engurbot_TurnAndSpawnHorokkos,
    Engurbot_ExplodeAndDropPickups,
    Engurbot_RecoverFromStagger,
};

void DarkEngurbot_Init(Actor *self);
void DarkEngurbot_RunStep(Actor *self);

/* 0x801067F0 */
ActorFunc g_darkEngurbotStates[] = {
    DarkEngurbot_Init,
    DarkEngurbot_RunStep,
    RemoveActorState,
};

/* 0x80106830 */
char g_engurbotNoLavaSmokeMapPieces[4] = { 0 };

/* 0x80106834 */
char g_engurbotLavaSmokeMapPieces1[24] = {
    22,   0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x1d, 0x1e, 0x1f,
    0x20, 0x21, 0x22, 0x23, 0x28, 0x30, 0x3a, 0x3b, 0x40, 0x41, 0x42, 0,
};

/* 0x8010684C */
char g_engurbotLavaSmokeMapPieces2[16] = {
    14, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9, 0xa, 0xb, 0xc, 0xd, 0xe, 0x11, 0x12, 0,
};

/* 0x8010685C */
char g_engurbotLavaSmokeMapPieces3[12] = {
    8, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1f, 0, 0, 0,
};

/* 0x80106868 */
char *g_engurbotLavaSmokeMapPieceLists[4] = {
    g_engurbotNoLavaSmokeMapPieces,
    g_engurbotLavaSmokeMapPieces1,
    g_engurbotLavaSmokeMapPieces2,
    g_engurbotLavaSmokeMapPieces3,
};

/* 0x80100F78 in DAT/ST41T.BIN */
uint8_t g_engurbotHorokkoVariants[4] = {
    0,
    5,
    0,
    0,
};

/* 0x80106820 */
uint8_t g_engurbotPickups[16] = {
    0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_engurbot_data[] = {
    {"DAT/ST28T.BIN", (void *)&g_darkEngurbotStates, sizeof(g_darkEngurbotStates)},
    {"DAT/ST28T.BIN", (void *)&g_engurbotLavaSmokeMapPieceLists, sizeof(g_engurbotLavaSmokeMapPieceLists)},
    {"DAT/ST28T.BIN", (void *)&g_engurbotLavaSmokeMapPieces1, sizeof(g_engurbotLavaSmokeMapPieces1)},
    {"DAT/ST28T.BIN", (void *)&g_engurbotLavaSmokeMapPieces2, sizeof(g_engurbotLavaSmokeMapPieces2)},
    {"DAT/ST28T.BIN", (void *)&g_engurbotLavaSmokeMapPieces3, sizeof(g_engurbotLavaSmokeMapPieces3)},
    {"DAT/ST28T.BIN", (void *)&g_engurbotNoLavaSmokeMapPieces, sizeof(g_engurbotNoLavaSmokeMapPieces)},
    {"DAT/ST28T.BIN", (void *)&g_engurbotPickups, sizeof(g_engurbotPickups)},
    {"DAT/ST41T.BIN", (void *)&g_engurbotHorokkoVariants, sizeof(g_engurbotHorokkoVariants)},
    {"DAT/ST41T.BIN", (void *)&g_engurbotSpawnSteps, sizeof(g_engurbotSpawnSteps)},
    {"DAT/ST41T.BIN", (void *)&g_engurbotStates, sizeof(g_engurbotStates)},
    {"DAT/ST42T.BIN", (void *)&g_engurbotHorokkoVariants, sizeof(g_engurbotHorokkoVariants)},
    {"DAT/ST42T.BIN", (void *)&g_engurbotSpawnSteps, sizeof(g_engurbotSpawnSteps)},
    {"DAT/ST42T.BIN", (void *)&g_engurbotStates, sizeof(g_engurbotStates)},
    {0},
};
