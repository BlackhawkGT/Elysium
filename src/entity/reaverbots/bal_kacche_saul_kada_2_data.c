#include "state_tables.h"

#include "game_functions.h"
#include "entity.h"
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
