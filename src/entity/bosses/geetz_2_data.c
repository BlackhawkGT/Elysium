#include "entity_helpers.h"
#include "geetz_battle_state_calls.h"
#include "state_tables.h"
#include "tron_story.h"
#include "actor_state_dispatch.h"

void Geetz_SulphurBottom_Variant3_RemoveActor(struct Actor *self);
void GeetzBattle_MakeAttackPass(Actor *self);
void GeetzBattle_BankAndTurnToTarget(Actor *self);
void GeetzBattle_TauntThenClimbAndDive(Actor *self);
void GeetzBattle_LandOnGround(Actor *self);
void GeetzBattle_FightOnGround(Actor *self);
void GeetzBattle_ExplodeAndEndBattle(Actor *self);

/* 0x800F9400 */
ActorFunc g_geetzBattleFlightSteps[] = {
    GeetzBattle_MakeAttackPass, GeetzBattle_BankAndTurnToTarget, GeetzBattle_TauntThenClimbAndDive,
    GeetzBattle_LandOnGround,   GeetzBattle_FightOnGround,       GeetzBattle_ExplodeAndEndBattle,
};

void GeetzBattle_Init(Actor *self);
void GeetzBattle_RunFlightSteps(Actor *self);

/* 0x800F93F4 */
ActorFunc g_geetzSulphurBottomVariant1States[] = {
    GeetzBattle_Init,
    GeetzBattle_RunFlightSteps,
    RemoveActorState,
};

void Geetz_SulphurBottom_Variant2_Init(Actor *self);
void Geetz_SulphurBottom_Variant2_FlyAndShootOnCues(Actor *self);
void Geetz_RemoveActorState();

/* 0x800F950C */
ActorFunc g_geetzSulphurBottomVariant2States[] = {
    Geetz_SulphurBottom_Variant2_Init,
    Geetz_SulphurBottom_Variant2_FlyAndShootOnCues,
    Geetz_RemoveActorState,
};

void Geetz_SulphurBottom_Variant3_Init(Actor *self);
void Geetz_SulphurBottom_Variant3_FlyOffOnCue2(Actor *self);

/* 0x800F9518 */
ActorFunc g_geetzSulphurBottomVariant3States[] = {
    Geetz_SulphurBottom_Variant3_Init,
    Geetz_SulphurBottom_Variant3_FlyOffOnCue2,
    Geetz_SulphurBottom_Variant3_RemoveActor,
};
