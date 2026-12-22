#include "bal_kacche_saul_kada_states.h"
#include "entity.h"
#include "entity_helpers.h"
#include "game_functions.h"
#include "scalar_types.h"
#include "state_tables.h"

void BalKacche_SaulKada_Init(Actor *self);
void BalKacche_SaulKada_RunStep(Actor *self);

/* 0x80100B08 in DAT/ST27T.BIN */
ActorFunc g_balKaccheSaulKadaStates[] = {
    BalKacche_SaulKada_Init,
    BalKacche_SaulKada_RunStep,
    RemoveActorState,
};

/* 0x80100AFC in DAT/ST27T.BIN */
CollisionCylinder g_balKaccheSaulKadaExtraCollisionShapes[1] = {
    { 0, 0, 0, 80, -80, 80 },
};

void BalKacche_SaulKada_HoldWhileLifted(Actor *self);
void BalKacche_SaulKada_FlyUntilImpact(Actor *self);

/* 0x80100B24 in DAT/ST27T.BIN */
ActorFunc g_balKaccheSaulKadaCarriedPhases[] = {
    BalKacche_SaulKada_HoldWhileLifted,
    BalKacche_SaulKada_FlyUntilImpact,
};

void BalKacche_SaulKada_HangThenDrop(Actor *self);
void BalKacche_SaulKada_CircleAndShoot(Actor *self);
void BalKacche_SaulKada_TurnIntoFlyingForm(Actor *self);
void BalKacche_SaulKada_Carried(Actor *self);

/* 0x80100B14 in DAT/ST27T.BIN */
ActorFunc g_balKaccheSaulKadaSteps[4] = {
    BalKacche_SaulKada_HangThenDrop,
    BalKacche_SaulKada_CircleAndShoot,
    BalKacche_SaulKada_TurnIntoFlyingForm,
    BalKacche_SaulKada_Carried,
};
