#include "game_functions.h"
#include "giwan_controller_steps.h"
#include "giwan_phase_dispatch.h"
#include "giwan_update.h"
#include "juraid.h"
#include "state_tables.h"
#include "reaverbot_functions.h"
#include "giwan_attack.h"

#include "callback_adapters.h"
#include "game_globals.h"
#include "entity.h"
#include "collision_shape.h"
#include "face_animation.h"
#include "hit_record.h"
#include "scalar_types.h"
void Juraid_CircleUntilPlayerNear(Actor *self);
void Juraid_SkidTowardPlayer(Actor *self);
void Juraid_LeapForward(Actor *self);
void Giwan_Init(Actor *self);
void Giwan_StartSteps(Actor *self);
void Giwan_RunStep(Actor *self);
void Giwan_CollapseAndExplode(Actor *self);
void Giwan_ResetTrackAngle(Actor *self);
void Giwan_SwingTrackAngle(Actor *self);
void Giwan_TrackPlayerAngle(Actor *self);

/* 0x800F545C in DAT/ST21T.BIN */
ActorFunc g_juraidPatrolPhases[] = {
    Juraid_CircleUntilPlayerNear,
    Juraid_SkidTowardPlayer,
    Juraid_LeapForward,
};

/* 0x80100A70 in DAT/ST0FT.BIN */
ActorFunc g_giwanStates[] = {
    Giwan_Init, Giwan_StartSteps, Giwan_RunStep, Giwan_CollapseAndExplode, DoNothing,
};

/* 0x80100B08 in DAT/ST0FT.BIN */
ActorFunc g_giwanTrackingModes[] = {
    Giwan_ResetTrackAngle,
    Giwan_SwingTrackAngle,
    Giwan_TrackPlayerAngle,
};

void Snowlbit_Held(Actor *self);
void Snowlbit_JumpOutOfHands(Actor *self);

void Giwan_TurnToOpenDirection(Actor *self);
void Giwan_WakeAndTurnToOpenDirection(Actor *self);
void Giwan_TurnTowardPlayer(Actor *self);

/* 0x80100AB4 in DAT/ST0FT.BIN */
ActorFunc g_giwanTurnPhases[] = {
    Giwan_TurnToOpenDirection,
    Giwan_WakeAndTurnToOpenDirection,
    Giwan_TurnTowardPlayer,
};

void Giwan_ScalePartsAndPause(Actor *self);
void Giwan_StrikeWithAnimation6(Actor *self);
void Giwan_StrikeWithAnimation7(Actor *self);
void Giwan_StrikeWithAnimation17(Actor *self);
void Giwan_PauseFourFrames(Actor *self);

/* 0x80100ADC in DAT/ST0FT.BIN */
ActorFunc g_giwanTurnTowardPlayerPhases[] = {
    Giwan_ScalePartsAndPause,    Giwan_PickTurnTowardPlayer, Giwan_StrikeWithAnimation6, Giwan_StrikeWithAnimation7,
    Giwan_StrikeWithAnimation17, Giwan_PauseFourFrames,      Giwan_ReactToHit,
};

void Giwan_WalkForward(Actor *self);
void Giwan_ChasePlayer(Actor *self);
void Giwan_Turn(Actor *self);
void Giwan_CallOrRecallUnits(Actor *self);
void Giwan_AttackOrTurnFromWall(Actor *self);
void Giwan_Attack(Actor *self);
void Giwan_RecoilFromFrontHit(Actor *self);

/* 0x80100A88 in DAT/ST0FT.BIN */
ActorFunc g_giwanActionSteps[] = {
    Giwan_WalkForward, Giwan_ChasePlayer,        Giwan_Turn, Giwan_CallOrRecallUnits, Giwan_AttackOrTurnFromWall,
    Giwan_Attack,      Giwan_RecoilFromFrontHit,
};

/* 0x80100A84 in DAT/ST0FT.BIN */
uint8_t g_giwanModelVariants[4] = { 0 };

/* 0x80100B14 in DAT/ST0FT.BIN */
int16_t g_giwanStrikeLines[3][6] = {
    { -200, 200, -128, 128, -200, 200 },
    { -128, 128, -64, 64, -128, 128 },
    { -192, 192, -128, 128, -192, 192 },
};

/* 0x80101A78 in DAT/ST0FT.BIN */
DirectionalHitRecord g_giwanFrontHitRecord = { { 0, 0, 0 }, 0, 0, { 0, 0, 0, 0 } };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_giwan_data[] = {
    {"DAT/ST0FT.BIN", (void *)&g_giwanActionSteps, sizeof(g_giwanActionSteps)},
    {"DAT/ST0FT.BIN", (void *)&g_giwanFrontHitRecord, sizeof(g_giwanFrontHitRecord)},
    {"DAT/ST0FT.BIN", (void *)&g_giwanModelVariants, sizeof(g_giwanModelVariants)},
    {"DAT/ST0FT.BIN", (void *)&g_giwanStates, sizeof(g_giwanStates)},
    {"DAT/ST0FT.BIN", (void *)&g_giwanStrikeLines, sizeof(g_giwanStrikeLines)},
    {"DAT/ST0FT.BIN", (void *)&g_giwanTrackingModes, sizeof(g_giwanTrackingModes)},
    {"DAT/ST0FT.BIN", (void *)&g_giwanTurnPhases, sizeof(g_giwanTurnPhases)},
    {"DAT/ST0FT.BIN", (void *)&g_giwanTurnTowardPlayerPhases, sizeof(g_giwanTurnTowardPlayerPhases)},
    {"DAT/ST21T.BIN", (void *)&g_juraidPatrolPhases, sizeof(g_juraidPatrolPhases)},
    {"DAT/ST40T.BIN", (void *)&g_juraidPatrolPhases, sizeof(g_juraidPatrolPhases)},
    {"DAT/ST48T.BIN", (void *)&g_juraidPatrolPhases, sizeof(g_juraidPatrolPhases)},
    {"DAT/ST51T.BIN", (void *)&g_giwanActionSteps, sizeof(g_giwanActionSteps)},
    {"DAT/ST51T.BIN", (void *)&g_giwanFrontHitRecord, sizeof(g_giwanFrontHitRecord)},
    {"DAT/ST51T.BIN", (void *)&g_giwanModelVariants, sizeof(g_giwanModelVariants)},
    {"DAT/ST51T.BIN", (void *)&g_giwanStates, sizeof(g_giwanStates)},
    {"DAT/ST51T.BIN", (void *)&g_giwanStrikeLines, sizeof(g_giwanStrikeLines)},
    {"DAT/ST51T.BIN", (void *)&g_giwanTrackingModes, sizeof(g_giwanTrackingModes)},
    {"DAT/ST51T.BIN", (void *)&g_giwanTurnPhases, sizeof(g_giwanTurnPhases)},
    {"DAT/ST51T.BIN", (void *)&g_giwanTurnTowardPlayerPhases, sizeof(g_giwanTurnTowardPlayerPhases)},
    {0},
};
