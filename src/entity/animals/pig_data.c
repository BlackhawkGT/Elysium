#include "pig_update.h"
#include "game_globals.h"
#include "state_tables.h"
#include "collision_shape.h"
#include "scalar_types.h"

void Pig_Init(Actor *self);
void Pig_RunStepUntilLifted(Actor *self);
void Pig_RunCarriedStep(Actor *self);
void Pig_SquealAndRemove(Actor *self);
void RemoveActorState(Actor *self);
void Pig_ChooseAction(Actor *self);
void Pig_IdleAndOink(Actor *self);
void Pig_Wander(Actor *self);
void Pig_FleeFromPlayer(Actor *self);
void Pig_NoticePlayerAndTurnAway(Actor *self);
void Pig_JumpFromHit(Actor *self);
void Pig_KnockedFlying(Actor *self);
void Pig_WalkToPartner(Actor *self);
void Pig_Carried(Actor *self);
void Pig_SlideAfterThrow(Actor *self);

/* 0x800F05D4 in DAT/ST1BT.BIN */
ActorFunc g_pigStates[5] = {
    Pig_Init, Pig_RunStepUntilLifted, Pig_RunCarriedStep, Pig_SquealAndRemove, RemoveActorState,
};

/* 0x800F05E8 in DAT/ST1BT.BIN */
ActorFunc g_pigRoamSteps[8] = {
    Pig_ChooseAction, Pig_IdleAndOink,   Pig_Wander,        Pig_FleeFromPlayer, Pig_NoticePlayerAndTurnAway,
    Pig_JumpFromHit,  Pig_KnockedFlying, Pig_WalkToPartner,
};

/* 0x800F0618 in DAT/ST1BT.BIN */
ActorFunc g_pigCarriedSteps[2] = {
    Pig_Carried,
    Pig_SlideAfterThrow,
};

void Pig_Variant1_InitPosed(Actor *self);
void Pig_Variant1_InitFacingPlayer(Actor *self);

/* 0x800F2460 in DAT/ST20T.BIN */
Handler g_pigVariant1Actors[] = {
    Pig_Variant1_InitPosed,
    Pig_Variant1_InitFacingPlayer,
};

/* 0x800F059C in DAT/ST1B01T.BIN */
CollisionShape g_pigCollisionShape = { -42, 42, -56, 0, -42, 42 };

/* 0x800F05A8 in DAT/ST1B01T.BIN */
CollisionCylinder g_pigExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};

/* 0x800F2454 */
CollisionShape g_pigVariant1CollisionShape = { -24, 24, -48, 0, -32, 32 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_animals_pig_data[] = {
    {"DAT/ST1B01T.BIN", (void *)&g_pigCarriedSteps, sizeof(g_pigCarriedSteps)},
    {"DAT/ST1B01T.BIN", (void *)&g_pigCollisionShape, sizeof(g_pigCollisionShape)},
    {"DAT/ST1B01T.BIN", (void *)&g_pigExtraCollisionShapes, sizeof(g_pigExtraCollisionShapes)},
    {"DAT/ST1B01T.BIN", (void *)&g_pigRoamSteps, sizeof(g_pigRoamSteps)},
    {"DAT/ST1B01T.BIN", (void *)&g_pigStates, sizeof(g_pigStates)},
    {"DAT/ST1BT.BIN", (void *)&g_pigCarriedSteps, sizeof(g_pigCarriedSteps)},
    {"DAT/ST1BT.BIN", (void *)&g_pigCollisionShape, sizeof(g_pigCollisionShape)},
    {"DAT/ST1BT.BIN", (void *)&g_pigExtraCollisionShapes, sizeof(g_pigExtraCollisionShapes)},
    {"DAT/ST1BT.BIN", (void *)&g_pigRoamSteps, sizeof(g_pigRoamSteps)},
    {"DAT/ST1BT.BIN", (void *)&g_pigStates, sizeof(g_pigStates)},
    {"DAT/ST20T.BIN", (void *)&g_pigCarriedSteps, sizeof(g_pigCarriedSteps)},
    {"DAT/ST20T.BIN", (void *)&g_pigCollisionShape, sizeof(g_pigCollisionShape)},
    {"DAT/ST20T.BIN", (void *)&g_pigExtraCollisionShapes, sizeof(g_pigExtraCollisionShapes)},
    {"DAT/ST20T.BIN", (void *)&g_pigRoamSteps, sizeof(g_pigRoamSteps)},
    {"DAT/ST20T.BIN", (void *)&g_pigStates, sizeof(g_pigStates)},
    {"DAT/ST20T.BIN", (void *)&g_pigVariant1Actors, sizeof(g_pigVariant1Actors)},
    {"DAT/ST20T.BIN", (void *)&g_pigVariant1CollisionShape, sizeof(g_pigVariant1CollisionShape)},
    {"DAT/ST21T.BIN", (void *)&g_pigCarriedSteps, sizeof(g_pigCarriedSteps)},
    {"DAT/ST21T.BIN", (void *)&g_pigCollisionShape, sizeof(g_pigCollisionShape)},
    {"DAT/ST21T.BIN", (void *)&g_pigExtraCollisionShapes, sizeof(g_pigExtraCollisionShapes)},
    {"DAT/ST21T.BIN", (void *)&g_pigRoamSteps, sizeof(g_pigRoamSteps)},
    {"DAT/ST21T.BIN", (void *)&g_pigStates, sizeof(g_pigStates)},
    {"DAT/ST22T.BIN", (void *)&g_pigCarriedSteps, sizeof(g_pigCarriedSteps)},
    {"DAT/ST22T.BIN", (void *)&g_pigCollisionShape, sizeof(g_pigCollisionShape)},
    {"DAT/ST22T.BIN", (void *)&g_pigExtraCollisionShapes, sizeof(g_pigExtraCollisionShapes)},
    {"DAT/ST22T.BIN", (void *)&g_pigRoamSteps, sizeof(g_pigRoamSteps)},
    {"DAT/ST22T.BIN", (void *)&g_pigStates, sizeof(g_pigStates)},
    {0},
};
