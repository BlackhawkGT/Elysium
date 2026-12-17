#include "object_functions.h"
#include "state_tables.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_mimic_4_data[] = {
    {"DAT/ST0FT.BIN", (void *)&g_abandonedMineMimicStates, sizeof(g_abandonedMineMimicStates)},
    {"DAT/ST0FT.BIN", (void *)&g_abandonedMineMimicSteps, sizeof(g_abandonedMineMimicSteps)},
    {"DAT/ST14T.BIN", (void *)&g_mimicStates, sizeof(g_mimicStates)},
    {"DAT/ST14T.BIN", (void *)&g_mimicSteps, sizeof(g_mimicSteps)},
    {"DAT/ST2DT.BIN", (void *)&g_mimicStates, sizeof(g_mimicStates)},
    {"DAT/ST2DT.BIN", (void *)&g_mimicSteps, sizeof(g_mimicSteps)},
    {"DAT/ST2ET.BIN", (void *)&g_mimicStates, sizeof(g_mimicStates)},
    {"DAT/ST2ET.BIN", (void *)&g_mimicSteps, sizeof(g_mimicSteps)},
    {"DAT/ST34T.BIN", (void *)&g_mimicStates, sizeof(g_mimicStates)},
    {"DAT/ST34T.BIN", (void *)&g_mimicSteps, sizeof(g_mimicSteps)},
    {"DAT/ST42T.BIN", (void *)&g_mimicStates, sizeof(g_mimicStates)},
    {"DAT/ST42T.BIN", (void *)&g_mimicSteps, sizeof(g_mimicSteps)},
    {"DAT/ST4DT.BIN", (void *)&g_mimicStates, sizeof(g_mimicStates)},
    {"DAT/ST4DT.BIN", (void *)&g_mimicSteps, sizeof(g_mimicSteps)},
    {"DAT/ST4ET.BIN", (void *)&g_mimicStates, sizeof(g_mimicStates)},
    {"DAT/ST4ET.BIN", (void *)&g_mimicSteps, sizeof(g_mimicSteps)},
    {"DAT/ST50T.BIN", (void *)&g_mimicStates, sizeof(g_mimicStates)},
    {"DAT/ST50T.BIN", (void *)&g_mimicSteps, sizeof(g_mimicSteps)},
    {0},
};
