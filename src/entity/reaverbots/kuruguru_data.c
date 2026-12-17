#include "kuruguru_steps.h"
#include "state_tables.h"
#include "kuruguru_helpers.h"
#include "collision_shape.h"
#include "scalar_types.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_kuruguru_data[] = {
    {"DAT/ST12T.BIN", (void *)&g_kuruguruCarriedSteps, sizeof(g_kuruguruCarriedSteps)},
    {"DAT/ST12T.BIN", (void *)&g_kuruguruExtraCollisionShapes, sizeof(g_kuruguruExtraCollisionShapes)},
    {"DAT/ST12T.BIN", (void *)&g_kuruguruStates, sizeof(g_kuruguruStates)},
    {"DAT/ST12T.BIN", (void *)&g_kuruguruSteps, sizeof(g_kuruguruSteps)},
    {"DAT/ST12T.BIN", (void *)&g_unusedKuruguruBytes, sizeof(g_unusedKuruguruBytes)},
    {"DAT/ST12T.BIN", (void *)&g_unusedKuruguruThrowData, sizeof(g_unusedKuruguruThrowData)},
    {"DAT/ST13T.BIN", (void *)&g_kuruguruCarriedSteps, sizeof(g_kuruguruCarriedSteps)},
    {"DAT/ST13T.BIN", (void *)&g_kuruguruExtraCollisionShapes, sizeof(g_kuruguruExtraCollisionShapes)},
    {"DAT/ST13T.BIN", (void *)&g_kuruguruStates, sizeof(g_kuruguruStates)},
    {"DAT/ST13T.BIN", (void *)&g_kuruguruSteps, sizeof(g_kuruguruSteps)},
    {"DAT/ST13T.BIN", (void *)&g_unusedKuruguruBytes, sizeof(g_unusedKuruguruBytes)},
    {"DAT/ST13T.BIN", (void *)&g_unusedKuruguruThrowData, sizeof(g_unusedKuruguruThrowData)},
    {"DAT/ST3501T.BIN", (void *)&g_kuruguruCarriedSteps, sizeof(g_kuruguruCarriedSteps)},
    {"DAT/ST3501T.BIN", (void *)&g_kuruguruExtraCollisionShapes, sizeof(g_kuruguruExtraCollisionShapes)},
    {"DAT/ST3501T.BIN", (void *)&g_kuruguruStates, sizeof(g_kuruguruStates)},
    {"DAT/ST3501T.BIN", (void *)&g_kuruguruSteps, sizeof(g_kuruguruSteps)},
    {"DAT/ST3501T.BIN", (void *)&g_unusedKuruguruBytes, sizeof(g_unusedKuruguruBytes)},
    {"DAT/ST3501T.BIN", (void *)&g_unusedKuruguruThrowData, sizeof(g_unusedKuruguruThrowData)},
    {"DAT/ST35T.BIN", (void *)&g_kuruguruCarriedSteps, sizeof(g_kuruguruCarriedSteps)},
    {"DAT/ST35T.BIN", (void *)&g_kuruguruExtraCollisionShapes, sizeof(g_kuruguruExtraCollisionShapes)},
    {"DAT/ST35T.BIN", (void *)&g_kuruguruStates, sizeof(g_kuruguruStates)},
    {"DAT/ST35T.BIN", (void *)&g_kuruguruSteps, sizeof(g_kuruguruSteps)},
    {"DAT/ST35T.BIN", (void *)&g_unusedKuruguruBytes, sizeof(g_unusedKuruguruBytes)},
    {"DAT/ST35T.BIN", (void *)&g_unusedKuruguruThrowData, sizeof(g_unusedKuruguruThrowData)},
    {"DAT/ST36T.BIN", (void *)&g_kuruguruCarriedSteps, sizeof(g_kuruguruCarriedSteps)},
    {"DAT/ST36T.BIN", (void *)&g_kuruguruExtraCollisionShapes, sizeof(g_kuruguruExtraCollisionShapes)},
    {"DAT/ST36T.BIN", (void *)&g_kuruguruStates, sizeof(g_kuruguruStates)},
    {"DAT/ST36T.BIN", (void *)&g_kuruguruSteps, sizeof(g_kuruguruSteps)},
    {"DAT/ST36T.BIN", (void *)&g_unusedKuruguruBytes, sizeof(g_unusedKuruguruBytes)},
    {"DAT/ST36T.BIN", (void *)&g_unusedKuruguruThrowData, sizeof(g_unusedKuruguruThrowData)},
    {"DAT/ST37T.BIN", (void *)&g_kuruguruCarriedSteps, sizeof(g_kuruguruCarriedSteps)},
    {"DAT/ST37T.BIN", (void *)&g_kuruguruExtraCollisionShapes, sizeof(g_kuruguruExtraCollisionShapes)},
    {"DAT/ST37T.BIN", (void *)&g_kuruguruStates, sizeof(g_kuruguruStates)},
    {"DAT/ST37T.BIN", (void *)&g_kuruguruSteps, sizeof(g_kuruguruSteps)},
    {"DAT/ST37T.BIN", (void *)&g_unusedKuruguruBytes, sizeof(g_unusedKuruguruBytes)},
    {"DAT/ST37T.BIN", (void *)&g_unusedKuruguruThrowData, sizeof(g_unusedKuruguruThrowData)},
    {"DAT/ST41T.BIN", (void *)&g_kuruguruCarriedSteps, sizeof(g_kuruguruCarriedSteps)},
    {"DAT/ST41T.BIN", (void *)&g_kuruguruExtraCollisionShapes, sizeof(g_kuruguruExtraCollisionShapes)},
    {"DAT/ST41T.BIN", (void *)&g_kuruguruStates, sizeof(g_kuruguruStates)},
    {"DAT/ST41T.BIN", (void *)&g_kuruguruSteps, sizeof(g_kuruguruSteps)},
    {"DAT/ST41T.BIN", (void *)&g_unusedKuruguruBytes, sizeof(g_unusedKuruguruBytes)},
    {"DAT/ST41T.BIN", (void *)&g_unusedKuruguruThrowData, sizeof(g_unusedKuruguruThrowData)},
    {"DAT/ST42T.BIN", (void *)&g_kuruguruCarriedSteps, sizeof(g_kuruguruCarriedSteps)},
    {"DAT/ST42T.BIN", (void *)&g_kuruguruExtraCollisionShapes, sizeof(g_kuruguruExtraCollisionShapes)},
    {"DAT/ST42T.BIN", (void *)&g_kuruguruStates, sizeof(g_kuruguruStates)},
    {"DAT/ST42T.BIN", (void *)&g_kuruguruSteps, sizeof(g_kuruguruSteps)},
    {"DAT/ST42T.BIN", (void *)&g_unusedKuruguruBytes, sizeof(g_unusedKuruguruBytes)},
    {"DAT/ST42T.BIN", (void *)&g_unusedKuruguruThrowData, sizeof(g_unusedKuruguruThrowData)},
    {"DAT/ST4DT.BIN", (void *)&g_kuruguruCarriedSteps, sizeof(g_kuruguruCarriedSteps)},
    {"DAT/ST4DT.BIN", (void *)&g_kuruguruExtraCollisionShapes, sizeof(g_kuruguruExtraCollisionShapes)},
    {"DAT/ST4DT.BIN", (void *)&g_kuruguruStates, sizeof(g_kuruguruStates)},
    {"DAT/ST4DT.BIN", (void *)&g_kuruguruSteps, sizeof(g_kuruguruSteps)},
    {"DAT/ST4DT.BIN", (void *)&g_unusedKuruguruBytes, sizeof(g_unusedKuruguruBytes)},
    {"DAT/ST4DT.BIN", (void *)&g_unusedKuruguruThrowData, sizeof(g_unusedKuruguruThrowData)},
    {"DAT/ST50T.BIN", (void *)&g_kuruguruCarriedSteps, sizeof(g_kuruguruCarriedSteps)},
    {"DAT/ST50T.BIN", (void *)&g_kuruguruExtraCollisionShapes, sizeof(g_kuruguruExtraCollisionShapes)},
    {"DAT/ST50T.BIN", (void *)&g_kuruguruStates, sizeof(g_kuruguruStates)},
    {"DAT/ST50T.BIN", (void *)&g_kuruguruSteps, sizeof(g_kuruguruSteps)},
    {"DAT/ST50T.BIN", (void *)&g_unusedKuruguruBytes, sizeof(g_unusedKuruguruBytes)},
    {"DAT/ST50T.BIN", (void *)&g_unusedKuruguruThrowData, sizeof(g_unusedKuruguruThrowData)},
    {"DAT/ST55T.BIN", (void *)&g_kuruguruCarriedSteps, sizeof(g_kuruguruCarriedSteps)},
    {"DAT/ST55T.BIN", (void *)&g_kuruguruExtraCollisionShapes, sizeof(g_kuruguruExtraCollisionShapes)},
    {"DAT/ST55T.BIN", (void *)&g_kuruguruStates, sizeof(g_kuruguruStates)},
    {"DAT/ST55T.BIN", (void *)&g_kuruguruSteps, sizeof(g_kuruguruSteps)},
    {"DAT/ST55T.BIN", (void *)&g_unusedKuruguruBytes, sizeof(g_unusedKuruguruBytes)},
    {"DAT/ST55T.BIN", (void *)&g_unusedKuruguruThrowData, sizeof(g_unusedKuruguruThrowData)},
    {0},
};
