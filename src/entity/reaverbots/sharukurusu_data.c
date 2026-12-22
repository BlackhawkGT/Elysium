#include "collision_shape.h"
#include "entity_helpers.h"
#include "game_functions.h"
#include "scalar_types.h"
#include "sharukurusu_states.h"
#include "state_tables.h"

void Sharukurusu_Init(Actor *self);
void Sharukurusu_RunStep(Actor *self);

/* 0x80103920 in DAT/ST2ET.BIN */
ActorFunc g_sharukurusuStates[] = {
    Sharukurusu_Init,
    Sharukurusu_RunStep,
    RemoveActorState,
};

void Sharukurusu_ReappearNearPlayer(Actor *self);
void Sharukurusu_StalkPlayer(Actor *self);
void Sharukurusu_ChargeAtPlayer(Actor *self);
void Sharukurusu_TurnTowardPlayer(Actor *self);
void Sharukurusu_JumpThenChooseMove(Actor *self);
void Sharukurusu_SkidToStop(Actor *self);
void Sharukurusu_ClawAttack(Actor *self);
void Sharukurusu_RunOffAndFade(Actor *self);
void Sharukurusu_KnockedBack(Actor *self);
void Sharukurusu_Die(Actor *self);
void Sharukurusu_Variant1_Init(Actor *self);
void Sharukurusu_Variant1_RunStep(Actor *self);
void Sharukurusu_Variant1_FadeInAfterDelay(Actor *self);

/* 0x80100998 in DAT/ST27T.BIN */
ActorFunc g_sharukurusuSteps[] = {
    Sharukurusu_ReappearNearPlayer, Sharukurusu_StalkPlayer, Sharukurusu_ChargeAtPlayer, Sharukurusu_TurnTowardPlayer,
    Sharukurusu_JumpThenChooseMove, Sharukurusu_SkidToStop,  Sharukurusu_ClawAttack,     Sharukurusu_RunOffAndFade,
    Sharukurusu_KnockedBack,        Sharukurusu_Die,
};

/* 0x801009D8 */
ActorFunc g_sharukurusuVariant1States[] = {
    Sharukurusu_Variant1_Init,
    Sharukurusu_Variant1_RunStep,
    DoNothing,
};

/* 0x801009E4 */
ActorFunc g_sharukurusuVariant1Steps[] = {
    Sharukurusu_Variant1_FadeInAfterDelay,
};

/* 0x80100994 in DAT/ST27T.BIN */
uint8_t g_sharukurusuModelVariants[4] = {
    0,
    2,
    2,
    0,
};

/* 0x801009D4 in DAT/ST27T.BIN */
uint16_t g_sharukurusuCloseRangeApproachAngles[2] = {
    512,
    65024,
};

/* 0x8010096C in DAT/ST27T.BIN */
CollisionShape g_sharukurusuCollisionShape = { -78, 78, -156, 0, -78, 78 };

/* 0x80100978 in DAT/ST27T.BIN - unused bytes */
uint32_t g_sharukurusuCollisionShapePadding[3] = { 0, 0, 0 };
