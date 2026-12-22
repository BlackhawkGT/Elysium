#include "glyde_tank_movement.h"
#include "glyde_tank_player_target.h"
#include "glydes_base_tank.h"
#include "scalar_types.h"
#include "state_tables.h"

void GlydeTank_GlydesBase_WaitRandomTime(Actor *self);
void GlydeTank_GlydesBase_ChaseTarget(Actor *self);
void GlydeTank_GlydesBase_ApproachTarget(Actor *self);
void GlydeTank_GlydesBase_RetreatFromTarget(Actor *self);
void GlydeTank_GlydesBase_ReverseToHomeCell(Actor *self);
void GlydeTank_GlydesBase_Flinch(Actor *self);
void GlydeTank_State1_Step6(Actor *self);
void GlydeTank_StopWhileRidden(Actor *self);
void GlydeTank_GlydesBase_State1_Step7(Actor *self);

/* 0x80102418 in DAT/ST3001T.BIN */
ActorFunc g_glydesBaseTankSteps[] = {
    GlydeTank_GlydesBase_WaitRandomTime,
    GlydeTank_GlydesBase_ChaseTarget,
    GlydeTank_GlydesBase_ApproachTarget,
    GlydeTank_GlydesBase_RetreatFromTarget,
    GlydeTank_GlydesBase_ReverseToHomeCell,
    GlydeTank_GlydesBase_TurnQuarterFromTarget,
    GlydeTank_GlydesBase_Flinch,
    GlydeTank_GlydesBase_State1_Step7,
};

void GlydeTank_Init(Actor *self);
void GlydeTank_GlydesBase_Fight(Actor *self);
void ClearCollisionLinksAndRemove(Actor *self);
void GlydeTank_Fight(Actor *self);

/* 0x80102408 in DAT/ST3001T.BIN */
ActorFunc g_glydeTankGlydesBaseStates[] = {
    GlydeTank_Init,
    GlydeTank_GlydesBase_Fight,
    GlydeTank_TryDefeatAndSetGameFlag,
    ClearCollisionLinksAndRemove,
};

/* 0x80103474 in DAT/ST1F01T.BIN */
ActorFunc g_glydeTankStates[] = {
    GlydeTank_Init,
    GlydeTank_Fight,
    GlydeTank_Defeated,
    ClearCollisionLinksAndRemove,
};

/* 0x801023A4 */
uint8_t g_glydeTankWaitTimes[16] = {
    60, 45, 60, 75, 60, 45, 60, 75, 45, 60, 30, 60, 75, 60, 30, 60,
};

/* 0x801034A4 in DAT/ST1F01T.BIN */
uint8_t g_glydeTankQuadrantCells[][2] = {
    { 26, 24 },
    { 38, 20 },
    { 26, 38 },
    { 40, 2 },
};

/* 0x801023C4 */
uint8_t g_glydesBaseTankAimTimes[16] = {
    16, 24, 16, 32, 16, 24, 16, 32, 16, 24, 16, 32, 16, 24, 16, 32,
};

/* 0x801023D4 */
int16_t g_unusedGlydesBaseTankHalfwords[6] = { 2304, -1792, 768, 256, 2816, 1280 };

/* 0x80103430 */
uint8_t g_glydeTankTurnRates[16] = {
    16, 24, 16, 32, 16, 24, 16, 32, 16, 24, 16, 32, 16, 24, 16, 32,
};

/* 0x80103440 */
int16_t g_unusedGlydeTankHalfwords[6] = { 2304, -1792, 768, 256, 2816, 1280 };

/* 0x8010345C in DAT/ST1F01T.BIN */
CollisionShape g_glydeTankCollisionShape[2] = {
    { -192, 192, -128, -16, -192, 192 },
    { -64, 64, -64, 64, -64, 64 },
};
