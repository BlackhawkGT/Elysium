#include "rimblemenji_tables.h"
#include "state_tables.h"
#include "collision_shape.h"
#include "scalar_types.h"
#include "actor_state_dispatch.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_rimblemenji_data[] = {
    {"DAT/ST2FT.BIN", (void *)&g_rimblemenjiCollisionShape, sizeof(g_rimblemenjiCollisionShape)},
    {"DAT/ST2FT.BIN", (void *)&g_rimblemenjiSprayAngles, sizeof(g_rimblemenjiSprayAngles)},
    {"DAT/ST2FT.BIN", (void *)&g_rimblemenjiStates, sizeof(g_rimblemenjiStates)},
    {"DAT/ST2FT.BIN", (void *)&g_rimblemenjiSteps, sizeof(g_rimblemenjiSteps)},
    {"DAT/ST58T.BIN", (void *)&g_rimblemenjiCollisionShape, sizeof(g_rimblemenjiCollisionShape)},
    {"DAT/ST58T.BIN", (void *)&g_rimblemenjiSprayAngles, sizeof(g_rimblemenjiSprayAngles)},
    {"DAT/ST58T.BIN", (void *)&g_rimblemenjiStates, sizeof(g_rimblemenjiStates)},
    {"DAT/ST58T.BIN", (void *)&g_rimblemenjiSteps, sizeof(g_rimblemenjiSteps)},
    {0},
};
