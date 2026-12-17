#include "game_globals.h"
#include "state_tables.h"

void Blitzkrieg_StartBurrowFight(Actor *self);
void Blitzkrieg_BurrowIntoGround(Actor *self);
void Blitzkrieg_ChasePlayerUnderground(Actor *self);
void Blitzkrieg_SurfaceAndAttack(Actor *self);
void Blitzkrieg_ApproachPlayerPlatform(Actor *self);
void Blitzkrieg_CirclePlayerPlatform(Actor *self);
void Blitzkrieg_MoveToLeapSpot(Actor *self);
void Blitzkrieg_LeapOntoSurface(Actor *self);
void Blitzkrieg_LeapAndDive(Actor *self);
void Blitzkrieg_LeapAndFireMissile(Actor *self);
void Blitzkrieg_TurnTowardPlayerOnSurface(Actor *self);
void Blitzkrieg_BurrowFromSurface(Actor *self);
void Blitzkrieg_ChargeUnderground(Actor *self);
void Blitzkrieg_ExplodeAndFadeToWhite(Actor *self);

/* 0x80100CFC in DAT/ST3C01T.BIN */
ActorFunc g_blitzkriegBurrowSteps[] = {
    Blitzkrieg_StartBurrowFight,   Blitzkrieg_BurrowIntoGround,          Blitzkrieg_ChasePlayerUnderground,
    Blitzkrieg_SurfaceAndAttack,   Blitzkrieg_ApproachPlayerPlatform,    Blitzkrieg_CirclePlayerPlatform,
    Blitzkrieg_MoveToLeapSpot,     Blitzkrieg_LeapOntoSurface,           Blitzkrieg_LeapAndDive,
    Blitzkrieg_LeapAndFireMissile, Blitzkrieg_TurnTowardPlayerOnSurface, Blitzkrieg_BurrowFromSurface,
    Blitzkrieg_ChargeUnderground,  Blitzkrieg_ExplodeAndFadeToWhite,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_blitzkrieg_3_data[] = {
    {"DAT/ST3C01T.BIN", (void *)&g_blitzkriegBurrowSteps, sizeof(g_blitzkriegBurrowSteps)},
    {"DAT/ST3CT.BIN", (void *)&g_blitzkriegBurrowSteps, sizeof(g_blitzkriegBurrowSteps)},
    {0},
};
