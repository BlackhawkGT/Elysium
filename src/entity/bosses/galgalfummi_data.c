#include "boss_master_tables.h"
#include "entity_helpers.h"
#include "state_tables.h"
#include "galgalfummi_step_calls.h"
#include "scalar_types.h"
#include "struct_copies.h"

void Geetz_SulphurBottom_Variant3_Init(Actor *self);
void Geetz_SulphurBottom_Variant3_FlyOffOnCue2(Actor *self);

void Galgalfummi_Init(Actor *self);
void Galgalfummi_Fight(Actor *self);
void Galgalfummi_SetDefeatedFlagAndRemove(Actor *self);

/* 0x80106900 in DAT/ST14T.BIN, 0x800F4348 in DAT/ST43T.BIN */
ActorFunc g_galgalfummiStates[] = {
    Galgalfummi_Init,
    Galgalfummi_Fight,
    Galgalfummi_SetDefeatedFlagAndRemove,
};

void Galgalfummi_InitExploding(Actor *self);
void Galgalfummi_AnimateAndSpawnModels(Actor *self);

/* 0x80106988 */
ActorFunc g_galgalfummiVariant2States[] = {
    Galgalfummi_InitExploding,
    Galgalfummi_AnimateAndSpawnModels,
    RemoveActorState,
};

void Galgalfummi_InitDropping(Actor *self);
void Galgalfummi_DropAndShakeCamera(Actor *self);
void Galgalfummi_RemoveActorState();

/* 0x801069A0 */
ActorFunc g_galgalfummiVariant1States[] = {
    Galgalfummi_InitDropping,
    Galgalfummi_DropAndShakeCamera,
    Galgalfummi_RemoveActorState,
};

void Galgalfummi_ChooseNextMove(Actor *self);
void Galgalfummi_TurnHeadingUp(Actor *self);
void Galgalfummi_TurnHeadingDown(Actor *self);
void Galgalfummi_JumpToSpot(Actor *self);
void Galgalfummi_SpinJumpAndSlam(Actor *self);
void Galgalfummi_SpitObjects(Actor *self);
void Galgalfummi_BreatheGas(Actor *self);
void Galgalfummi_TongueAttack(Actor *self);
void Galgalfummi_TongueGrabToHeal(Actor *self);
void Galgalfummi_FlinchAndRecover(Actor *self);
void Galgalfummi_ExplodeAndDie(Actor *self);

/* 0x8010690C in DAT/ST14T.BIN */
ActorFunc g_galgalfummiFightSteps[] = {
    Galgalfummi_ChooseNextMove,   Galgalfummi_TurnHeadingUp,    Galgalfummi_TurnHeadingDown, Galgalfummi_JumpToSpot,
    Galgalfummi_SpinJumpAndSlam,  Galgalfummi_SpitObjects,      Galgalfummi_BreatheGas,      Galgalfummi_TongueAttack,
    Galgalfummi_TongueGrabToHeal, Galgalfummi_FlinchAndRecover, Galgalfummi_ExplodeAndDie,
};

/* 0x80106938 in DAT/ST14T.BIN */
int16_t g_galgalfummiSpotHeadings[4][4] = {
    { 0, -2048, -1024, -1536 },
    { 0, 0, -512, -1024 },
    { 1024, 1536, 0, -2048 },
    { 512, 1024, 0, 0 },
};

/* 0x80106958 in DAT/ST14T.BIN */
EntityPosition g_galgalfummiJumpSpots[4] = {
    { { -33554432 }, { -18874368 }, { -67108864 } },
    { { -33554432 }, { -25165824 }, { 67108864 } },
    { { 100663296 }, { -31457280 }, { -67108864 } },
    { { 100663296 }, { -31457280 }, { 67108864 } },
};

/* 0x80106994 */
CollisionShape g_galgalfummiExplodingCollisionShape = {
    -256, 256, -384, 0, -256, 256,
};

/* 0x801069AC */
CollisionShape g_galgalfummiDroppingCollisionShape = {
    -256, 256, -384, 0, -256, 256,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_galgalfummi_data[] = {
    {"DAT/ST14T.BIN", (void *)&g_galgalfummiDroppingCollisionShape, sizeof(g_galgalfummiDroppingCollisionShape)},
    {"DAT/ST14T.BIN", (void *)&g_galgalfummiExplodingCollisionShape, sizeof(g_galgalfummiExplodingCollisionShape)},
    {"DAT/ST14T.BIN", (void *)&g_galgalfummiFightSteps, sizeof(g_galgalfummiFightSteps)},
    {"DAT/ST14T.BIN", (void *)&g_galgalfummiJumpSpots, sizeof(g_galgalfummiJumpSpots)},
    {"DAT/ST14T.BIN", (void *)&g_galgalfummiSpotHeadings, sizeof(g_galgalfummiSpotHeadings)},
    {"DAT/ST14T.BIN", (void *)&g_galgalfummiStates, sizeof(g_galgalfummiStates)},
    {"DAT/ST14T.BIN", (void *)&g_galgalfummiVariant1States, sizeof(g_galgalfummiVariant1States)},
    {"DAT/ST14T.BIN", (void *)&g_galgalfummiVariant2States, sizeof(g_galgalfummiVariant2States)},
    {"DAT/ST43T.BIN", (void *)&g_galgalfummiFightSteps, sizeof(g_galgalfummiFightSteps)},
    {"DAT/ST43T.BIN", (void *)&g_galgalfummiJumpSpots, sizeof(g_galgalfummiJumpSpots)},
    {"DAT/ST43T.BIN", (void *)&g_galgalfummiSpotHeadings, sizeof(g_galgalfummiSpotHeadings)},
    {"DAT/ST43T.BIN", (void *)&g_galgalfummiStates, sizeof(g_galgalfummiStates)},
    {0},
};
