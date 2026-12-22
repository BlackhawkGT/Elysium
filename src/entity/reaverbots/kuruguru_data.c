#include "collision_shape.h"
#include "kuruguru_helpers.h"
#include "kuruguru_steps.h"
#include "scalar_types.h"
#include "state_tables.h"

void Kuruguru_Init(Actor *self);
void Kuruguru_RunStep(Actor *self);
void Kuruguru_RunCarriedSteps(Actor *self);
void Kuruguru_Stop(Actor *self);
void Kuruguru_WaitForPlayer(Actor *self);
void Kuruguru_Wander(Actor *self);
void Kuruguru_TurnAround(Actor *self);
void Kuruguru_HopBack(Actor *self);
void Kuruguru_ChasePlayer(Actor *self);
void Kuruguru_WindUpCharge(Actor *self);
void Kuruguru_Charge(Actor *self);
void Kuruguru_StayRolledUp(Actor *self);
void Kuruguru_HopAndRollUp(Actor *self);
void Kuruguru_HopAndUnroll(Actor *self);
void Kuruguru_Fall(Actor *self);
void Kuruguru_Flinch(Actor *self);
void Kuruguru_KnockedBack(Actor *self);
void Kuruguru_SlideBack(Actor *self);

/* 0x800FB5D0 in DAT/ST36T.BIN */
ActorFunc g_kuruguruStates[] = {
    Kuruguru_Init,
    Kuruguru_RunStep,
    Kuruguru_RunCarriedSteps,
    Kuruguru_ExplodeAndDropPickups,
};

/* 0x800FB5E0 in DAT/ST36T.BIN */
ActorFunc g_kuruguruSteps[] = {
    Kuruguru_Stop,         Kuruguru_WaitForPlayer, Kuruguru_Wander, Kuruguru_TurnAround,   Kuruguru_HopBack,
    Kuruguru_ChasePlayer,  Kuruguru_WindUpCharge,  Kuruguru_Charge, Kuruguru_StayRolledUp, Kuruguru_HopAndRollUp,
    Kuruguru_HopAndUnroll, Kuruguru_Fall,          Kuruguru_Flinch, Kuruguru_KnockedBack,  Kuruguru_SlideBack,
};

void Kuruguru_Held(Actor *self);
void Kuruguru_RollOntoFeet(Actor *self);

/* 0x80107A58 in DAT/ST12T.BIN */
ActorFunc g_kuruguruCarriedSteps[] = {
    Kuruguru_Held,
    Kuruguru_TumbleAfterThrow,
    Kuruguru_RollOntoFeet,
};

/* 0x80107A64 in DAT/ST12T.BIN */
int16_t g_unusedKuruguruThrowData[16] = {
    40, -90, 0, 0, -60, -64, 60, 0, 90, -100, 0, 0, -100, -20, 60, 0,
};

/* 0x801079E0 in DAT/ST12T.BIN */
CollisionCylinder g_kuruguruExtraCollisionShapes[1] = {
    { 0, 0, 0, 80, -80, 80 },
};

/* 0x800F8AD4 */
uint8_t g_unusedKuruguruBytes[32] = {
    64, 48, 96, 48, 96, 48, 64, 48, 64, 48, 96, 48, 96, 48, 64, 48,
    0,  32, 0,  32, 96, 32, 64, 32, 32, 48, 32, 48, 32, 0,  32, 0,
};
