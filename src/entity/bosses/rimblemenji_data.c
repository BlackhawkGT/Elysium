#include "actor_state_dispatch.h"
#include "collision_shape.h"
#include "rimblemenji_tables.h"
#include "scalar_types.h"
#include "state_tables.h"

void Rimblemenji_Init(Actor *self);
void Rimblemenji_RunBossSteps(Actor *self);
void Rimblemenji_SetDefeatedFlagAndRemove(Actor *self);
void Rimblemenji_RunWanderSteps(Actor *self);
void Rimblemenji_RunStretchAndAdvance(Actor *self);
void Rimblemenji_RunShrinkAwayAndExplode(Actor *self);

/* 0x801038D4 in DAT/ST2FT.BIN, 0x800F0984 in DAT/ST58T.BIN */
ActorFunc g_rimblemenjiStates[] = {
    Rimblemenji_Init,           Rimblemenji_RunBossSteps,         Rimblemenji_SetDefeatedFlagAndRemove,
    Rimblemenji_RunWanderSteps, Rimblemenji_RunStretchAndAdvance, Rimblemenji_RunShrinkAwayAndExplode,
};

void Rimblemenji_FacePlayerAndChooseMove(Actor *self);
void Rimblemenji_ChasePlayer(Actor *self);
void Rimblemenji_CenterAndSpreadFlat(Actor *self);
void Rimblemenji_CenterLeapAndSpread(Actor *self);
void Rimblemenji_StretchUpAndThrow(Actor *self);
void Rimblemenji_EnterSecondForm(Actor *self);
void Rimblemenji_SpreadOutAndTiltCore(Actor *self);
void Rimblemenji_QuiverAndDie(Actor *self);

/* 0x801038EC in DAT/ST2FT.BIN */
ActorFunc g_rimblemenjiSteps[] = {
    Rimblemenji_FacePlayerAndChooseMove, Rimblemenji_ChasePlayer,       Rimblemenji_CenterAndSpreadFlat,
    Rimblemenji_CenterLeapAndSpread,     Rimblemenji_StretchUpAndThrow, Rimblemenji_EnterSecondForm,
    Rimblemenji_SpreadOutAndTiltCore,    Rimblemenji_QuiverAndDie,
};

/* 0x80103918 in DAT/ST2FT.BIN */
CollisionShape g_rimblemenjiCollisionShape = { -256, 256, 0, 0, -256, 256 };

/* 0x80103924 in DAT/ST2FT.BIN */
uint16_t g_rimblemenjiSprayAngles[16] = {
    256, 192, 128, 64, 0, 65472, 65408, 65344, 65280, 65344, 65408, 65472, 0, 64, 128, 192,
};

void Rimblemenji_WanderUntilHit(Actor *self);
void Rimblemenji_FleeFromPlayer(Actor *self);
void Rimblemenji_ExplodeAndFlatten(Actor *self);

/* 0x8010390C in DAT/ST2FT.BIN */
ActorFunc g_rimblemenjiWanderSteps[] = {
    Rimblemenji_WanderUntilHit,
    Rimblemenji_FleeFromPlayer,
    Rimblemenji_ExplodeAndFlatten,
};
