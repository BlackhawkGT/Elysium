#include "callback_adapters.h"
#include "entity.h"
#include "entity_helpers.h"
#include "game_functions.h"
#include "quailbon.h"
#include "quailbon_target_cells.h"
#include "scalar_types.h"
#include "state_tables.h"

void Quailbon_Init(Actor *self);
void Quailbon_RunStep(Actor *self);
void Mirumijee_Despawn(Actor *self);
void Quailbon_PlayIdleAnimation(Actor *self, QuailbonData *data);
void Quailbon_PlayTurnAnimation(Actor *self, QuailbonData *data);
void Quailbon_PlayMoveAnimation(Actor *self, QuailbonData *data);
void Quailbon_AttackWithArms(Actor *self, QuailbonData *data);
void Quailbon_LaunchRollingBomb(Actor *self, QuailbonData *data);

/* 0x800FA09C */
ActorFunc g_quailbonStates[] = {
    Quailbon_Init,
    Quailbon_RunStep,
    Quailbon_ExplodeAndReleaseBirdbot,
    Mirumijee_Despawn,
};

/* 0x800FA0AC */
void (*g_quailbonActions[])(Actor *self, QuailbonData *data) = {
    DoNothing,
    Quailbon_PlayIdleAnimation,
    Quailbon_PlayTurnAnimation,
    Quailbon_PlayMoveAnimation,
    Quailbon_AttackWithArms,
    Quailbon_LaunchRollingBomb,
};

void Quailbon_WaitAndPickNextCell(Actor *self);
void Quailbon_MoveAcrossGrid(Actor *self);
void Quailbon_TurnAndPrepareToFire(Actor *self);
void Quailbon_TurnBeforeFastMove(Actor *self);
void Quailbon_FastMoveAcrossGrid(Actor *self);
void Quailbon_PauseAfterFastMove(Actor *self);
void Quailbon_RecoilFromHit(Actor *self);
void Quailbon_PickUpAndTossTarget(Actor *self);
void Quailbon_MoveToPatrolCell(Actor *self);
void Quailbon_DashAcrossGrid(Actor *self);
void Quailbon_RealignToGrid(Actor *self);
void Quailbon_WaitForBombLaunch(Actor *self);
void Quailbon_FireArmGuns(Actor *self);

/* 0x800FA0C4 */
ActorFunc g_quailbonSteps[13] = {
    Quailbon_WaitAndPickNextCell, Quailbon_MoveAcrossGrid,      Quailbon_TurnAndPrepareToFire,
    Quailbon_TurnBeforeFastMove,  Quailbon_FastMoveAcrossGrid,  Quailbon_PauseAfterFastMove,
    Quailbon_RecoilFromHit,       Quailbon_PickUpAndTossTarget, Quailbon_MoveToPatrolCell,
    Quailbon_DashAcrossGrid,      Quailbon_RealignToGrid,       Quailbon_WaitForBombLaunch,
    Quailbon_FireArmGuns,
};

/* 0x800FA0F8 */
signed char g_quailbonCellDirections[4][2] = {
    { 0, -1 },
    { -1, 0 },
    { 0, 1 },
    { 1, 0 },
};

/* 0x800FAAC0 */
int32_t g_quailbonTargetCellX = 0;

/* 0x800FAAC4 */
int32_t g_quailbonTargetCellZ = 0;

/* 0x800FAAC8 */
int16_t g_quailbonPathDepth = 0;

/* 0x800FA07C */
QuailbonTargetCell g_quailbonTargetCells[16] = {
    { 0, 4 }, { 1, 4 }, { 2, 6 }, { 2, 5 }, { 0, 4 }, { 1, 4 }, { 2, 6 }, { 2, 5 },
    { 3, 2 }, { 2, 0 }, { 2, 1 }, { 6, 2 }, { 4, 2 }, { 3, 0 }, { 3, 1 }, { 6, 2 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_quailbon_data[] = {
    {"DAT/ST31T.BIN", &g_quailbonPathDepth, sizeof(g_quailbonPathDepth)},
    {"DAT/ST31T.BIN", &g_quailbonTargetCellX, sizeof(g_quailbonTargetCellX)},
    {"DAT/ST31T.BIN", &g_quailbonTargetCellZ, sizeof(g_quailbonTargetCellZ)},
    {0},
};
