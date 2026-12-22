#include "object_functions.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x80100E84 in DAT/ST0FT.BIN */
uint8_t g_mimicModel[4] = {
    1,
    0,
    0,
    0,
};

void Mimic_UpdateAndRunState(Actor *self);
void Mimic_AbandonedMine_UpdateAndRunState(Actor *self);
void Mimic_DieAndDropPickups(Actor *self);
void Mimic_ClearCollisionLinks(Actor *self);
void Mimic_WaitForExamine(Actor *self);
void Mimic_AbandonedMine_WaitForExamine(Actor *self);
void Mimic_FollowSceneCommands(Actor *self);
void Mimic_PlayAnimation2WithSound(Actor *self);
void Mimic_ShootAtPlayer(Actor *self);
void Mimic_ThrowPickups(Actor *self);
void Mimic_ShootBurst(Actor *self);
void Mimic_WalkByMotionCues(Actor *self);
void Mimic_PlayAnimationByVariant(Actor *self);
void Mimic_WaitThirtyFrames(Actor *self);

/* 0x80100E70 in DAT/ST0FT.BIN */
ActorFunc g_mimicStates[] = {
    Mimic_InitWithAreaSignal, Mimic_UpdateAndRunState, 0, Mimic_DieAndDropPickups, Mimic_ClearCollisionLinks,
};

ActorFunc g_abandonedMineMimicStates[] = {
    Mimic_InitWithAreaSignal, Mimic_AbandonedMine_UpdateAndRunState, 0, Mimic_DieAndDropPickups, Mimic_ClearCollisionLinks,
};

/* 0x80100E88 in DAT/ST0FT.BIN */
ActorFunc g_mimicSteps[] = {
    Mimic_WaitForExamine,   Mimic_FollowSceneCommands,    Mimic_PlayAnimation2WithSound,
    Mimic_ShootAtPlayer,    Mimic_ThrowPickups,           Mimic_ShootBurst,
    Mimic_WalkByMotionCues, Mimic_PlayAnimationByVariant, Mimic_PlayAnimationByVariant,
    Mimic_WaitThirtyFrames,
};

ActorFunc g_abandonedMineMimicSteps[] = {
    Mimic_AbandonedMine_WaitForExamine,   Mimic_FollowSceneCommands,    Mimic_PlayAnimation2WithSound,
    Mimic_ShootAtPlayer,    Mimic_ThrowPickups,           Mimic_ShootBurst,
    Mimic_WalkByMotionCues, Mimic_PlayAnimationByVariant, Mimic_PlayAnimationByVariant,
    Mimic_WaitThirtyFrames,
};
