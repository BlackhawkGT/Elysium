#include "collision_shape.h"
#include "entity.h"
#include "face_animation.h"
#include "game_functions.h"
#include "game_globals.h"
#include "golbesh_controllers.h"
#include "golbesh_steps.h"
#include "model_variant_data.h"
#include "state_tables.h"
#include "scalar_types.h"

void Golbesh_WaitForPlayer(Actor *self);
void Golbesh_ChooseMoveBySight(Actor *self);
void Golbesh_ChooseMoveByDistance(Actor *self);
void Golbesh_StepBack(Actor *self);
void Golbesh_RunAttackPhase(Actor *self);
void Golbesh_RaiseGuard(Actor *self);
void Golbesh_GuardWhileShotAt(Actor *self);
void Golbesh_LowerGuard(Actor *self);
void Golbesh_TurnTowardPlayer(Actor *self);
void Golbesh_LookForPlayer(Actor *self);
void Golbesh_FlinchFromHit(Actor *self);
void Golbesh_KnockedBackward(Actor *self);
void Golbesh_KnockedForward(Actor *self);
void Golbesh_LoseGuardArmor(Actor *self);
void Golbesh_FallOffLedge(Actor *self);
void Golbesh_KnockedBackwardWhenDefeated(Actor *self);
void Golbesh_KnockedForwardWhenDefeated(Actor *self);
void Golbesh_FlashAndExplode(Actor *self);

/* 0x800F8A48 in DAT/ST55T.BIN */
/* 0x800FE1E8 in DAT/ST2DT.BIN */
ActorFunc g_golbeshSteps[] = {
    Golbesh_WaitForPlayer,        Golbesh_ChooseMoveBySight,
    Golbesh_ChooseMoveByDistance, Golbesh_StepBack,
    Golbesh_RunAttackPhase,       Golbesh_RaiseGuard,
    Golbesh_GuardWhileShotAt,     Golbesh_LowerGuard,
    Golbesh_TurnTowardPlayer,     Golbesh_LookForPlayer,
    Golbesh_FlinchFromHit,        Golbesh_KnockedBackward,
    Golbesh_KnockedForward,       Golbesh_LandAndRecoverFromHit,
    Golbesh_LoseGuardArmor,       Golbesh_FallOffLedge,
};

/* 0x800F8AA4 in DAT/ST55T.BIN */
/* 0x800FE244 in DAT/ST2DT.BIN */
ActorFunc g_golbeshDefeatSteps[] = {
    Golbesh_KnockedBackwardWhenDefeated,
    Golbesh_KnockedForwardWhenDefeated,
    Golbesh_LandAfterDefeatHit,
    Golbesh_FlashAndExplode,
};

void EndingBird_FlyInArc(Actor *self);
void Golbesh_Init(Actor *self);
void Golbesh_RunStep(Actor *self);
void Golbesh_RunLiftedStep(Actor *self);
void Golbesh_RunDefeatStep(struct Actor *self);

void Golbesh_Carried(Actor *self);
void Golbesh_BounceAfterThrow(struct Actor *self);

/* 0x80107718 in DAT/ST12T.BIN */
ActorFunc g_golbeshLiftedSteps[] = {
    Golbesh_Carried,
    Golbesh_BounceAfterThrow,
};

/* 0x800F8A30 in DAT/ST55T.BIN */
/* 0x801076AC in DAT/ST12T.BIN */
ActorFunc g_golbeshStates[] = {
    Golbesh_Init,
    Golbesh_RunStep,
    Golbesh_RunLiftedStep,
    Golbesh_RunDefeatStep,
};

void Golbesh_TakeFiringStance(Actor *self);
void Golbesh_FireAtPlayer(Actor *self);
void Golbesh_SweepFire(Actor *self);
void Golbesh_LeaveFiringStance(Actor *self);

/* 0x800F8A88 in DAT/ST55T.BIN */
/* 0x80107704 in DAT/ST12T.BIN */
ActorFunc g_golbeshAttackPhases[4] = {
    Golbesh_TakeFiringStance,
    Golbesh_FireAtPlayer,
    Golbesh_SweepFire,
    Golbesh_LeaveFiringStance,
};

/* 0x80107714 in DAT/ST12T.BIN */
int16_t g_unusedGolbeshHalfwords[2] = { -8192, 8192 };

/* 0x800F0388 - the step for mode 4, after the four in g_horokkoModeSteps */
uint8_t g_jumpingHorokkoMode4StepTutorial[4] = {
    13,
    0,
    0,
    0,
};

/* 0x800FDFC4 - the step for mode 4, after the four in g_horokkoModeSteps */
uint8_t g_jumpingHorokkoMode4StepElysium[4] = {
    13,
    0,
    0,
    0,
};

/* 0x800FE374 - the step for mode 4, after the four in g_horokkoModeSteps */
uint8_t g_jumpingHorokkoMode4StepCalincaRuinsA[4] = {
    13,
    0,
    0,
    0,
};

/* 0x80100A5C in DAT/ST0FT.BIN */
uint8_t g_abandonedMineHorokkoModeSteps[4] = {
    4,
    10,
    12,
    4,
};

/* 0x80100A60 - the step for mode 4, after the four in g_horokkoModeSteps */
uint8_t g_jumpingHorokkoMode4StepAbandonedMine[4] = {
    13,
    0,
    0,
    0,
};

/* 0x80100ED0 - the step for mode 4, after the four in g_horokkoModeSteps */
uint8_t g_jumpingHorokkoMode4StepDefenseAreaA[4] = {
    13,
    0,
    0,
    0,
};

/* 0x801034A8 - the step for mode 4, after the four in g_horokkoModeSteps */
uint8_t g_jumpingHorokkoMode4StepCalincaRuinsB[4] = {
    13,
    0,
    0,
    0,
};

/* 0x801041B0 - the step for mode 4, after the four in g_horokkoModeSteps */
uint8_t g_jumpingHorokkoMode4StepDefenseAreaB[4] = {
    13,
    0,
    0,
    0,
};

/* 0x80106730 in DAT/ST28T.BIN - the step for mode 4, after the four in g_horokkoModeSteps */
uint8_t g_jumpingHorokkoMode4StepSaulKadaRuinsC[4] = {
    13,
    0,
    0,
    0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_golbesh_data[] = {
    {"DAT/ST0FT.BIN", (void *)&g_abandonedMineHorokkoModeSteps, sizeof(g_abandonedMineHorokkoModeSteps)},
    {"DAT/ST0FT.BIN", (void *)&g_jumpingHorokkoMode4StepAbandonedMine, sizeof(g_jumpingHorokkoMode4StepAbandonedMine)},
    {"DAT/ST12T.BIN", (void *)&g_golbeshAttackPhases, sizeof(g_golbeshAttackPhases)},
    {"DAT/ST12T.BIN", (void *)&g_golbeshDefeatSteps, sizeof(g_golbeshDefeatSteps)},
    {"DAT/ST12T.BIN", (void *)&g_golbeshLiftedSteps, sizeof(g_golbeshLiftedSteps)},
    {"DAT/ST12T.BIN", (void *)&g_golbeshStates, sizeof(g_golbeshStates)},
    {"DAT/ST12T.BIN", (void *)&g_golbeshSteps, sizeof(g_golbeshSteps)},
    {"DAT/ST12T.BIN", (void *)&g_unusedGolbeshHalfwords, sizeof(g_unusedGolbeshHalfwords)},
    {"DAT/ST13T.BIN", (void *)&g_golbeshAttackPhases, sizeof(g_golbeshAttackPhases)},
    {"DAT/ST13T.BIN", (void *)&g_golbeshDefeatSteps, sizeof(g_golbeshDefeatSteps)},
    {"DAT/ST13T.BIN", (void *)&g_golbeshLiftedSteps, sizeof(g_golbeshLiftedSteps)},
    {"DAT/ST13T.BIN", (void *)&g_golbeshStates, sizeof(g_golbeshStates)},
    {"DAT/ST13T.BIN", (void *)&g_golbeshSteps, sizeof(g_golbeshSteps)},
    {"DAT/ST13T.BIN", (void *)&g_unusedGolbeshHalfwords, sizeof(g_unusedGolbeshHalfwords)},
    {"DAT/ST14T.BIN", (void *)&g_golbeshAttackPhases, sizeof(g_golbeshAttackPhases)},
    {"DAT/ST14T.BIN", (void *)&g_golbeshDefeatSteps, sizeof(g_golbeshDefeatSteps)},
    {"DAT/ST14T.BIN", (void *)&g_golbeshLiftedSteps, sizeof(g_golbeshLiftedSteps)},
    {"DAT/ST14T.BIN", (void *)&g_golbeshStates, sizeof(g_golbeshStates)},
    {"DAT/ST14T.BIN", (void *)&g_golbeshSteps, sizeof(g_golbeshSteps)},
    {"DAT/ST14T.BIN", (void *)&g_unusedGolbeshHalfwords, sizeof(g_unusedGolbeshHalfwords)},
    {"DAT/ST26T.BIN", (void *)&g_golbeshAttackPhases, sizeof(g_golbeshAttackPhases)},
    {"DAT/ST26T.BIN", (void *)&g_golbeshDefeatSteps, sizeof(g_golbeshDefeatSteps)},
    {"DAT/ST26T.BIN", (void *)&g_golbeshLiftedSteps, sizeof(g_golbeshLiftedSteps)},
    {"DAT/ST26T.BIN", (void *)&g_golbeshStates, sizeof(g_golbeshStates)},
    {"DAT/ST26T.BIN", (void *)&g_golbeshSteps, sizeof(g_golbeshSteps)},
    {"DAT/ST26T.BIN", (void *)&g_unusedGolbeshHalfwords, sizeof(g_unusedGolbeshHalfwords)},
    {"DAT/ST28T.BIN", (void *)&g_abandonedMineHorokkoModeSteps, sizeof(g_abandonedMineHorokkoModeSteps)},
    {"DAT/ST28T.BIN", (void *)&g_jumpingHorokkoMode4StepSaulKadaRuinsC, sizeof(g_jumpingHorokkoMode4StepSaulKadaRuinsC)},
    {"DAT/ST2DT.BIN", (void *)&g_abandonedMineHorokkoModeSteps, sizeof(g_abandonedMineHorokkoModeSteps)},
    {"DAT/ST2DT.BIN", (void *)&g_golbeshAttackPhases, sizeof(g_golbeshAttackPhases)},
    {"DAT/ST2DT.BIN", (void *)&g_golbeshDefeatSteps, sizeof(g_golbeshDefeatSteps)},
    {"DAT/ST2DT.BIN", (void *)&g_golbeshLiftedSteps, sizeof(g_golbeshLiftedSteps)},
    {"DAT/ST2DT.BIN", (void *)&g_golbeshStates, sizeof(g_golbeshStates)},
    {"DAT/ST2DT.BIN", (void *)&g_golbeshSteps, sizeof(g_golbeshSteps)},
    {"DAT/ST2DT.BIN", (void *)&g_jumpingHorokkoMode4StepCalincaRuinsA, sizeof(g_jumpingHorokkoMode4StepCalincaRuinsA)},
    {"DAT/ST2DT.BIN", (void *)&g_unusedGolbeshHalfwords, sizeof(g_unusedGolbeshHalfwords)},
    {"DAT/ST2ET.BIN", (void *)&g_abandonedMineHorokkoModeSteps, sizeof(g_abandonedMineHorokkoModeSteps)},
    {"DAT/ST2ET.BIN", (void *)&g_golbeshAttackPhases, sizeof(g_golbeshAttackPhases)},
    {"DAT/ST2ET.BIN", (void *)&g_golbeshDefeatSteps, sizeof(g_golbeshDefeatSteps)},
    {"DAT/ST2ET.BIN", (void *)&g_golbeshLiftedSteps, sizeof(g_golbeshLiftedSteps)},
    {"DAT/ST2ET.BIN", (void *)&g_golbeshStates, sizeof(g_golbeshStates)},
    {"DAT/ST2ET.BIN", (void *)&g_golbeshSteps, sizeof(g_golbeshSteps)},
    {"DAT/ST2ET.BIN", (void *)&g_jumpingHorokkoMode4StepCalincaRuinsB, sizeof(g_jumpingHorokkoMode4StepCalincaRuinsB)},
    {"DAT/ST2ET.BIN", (void *)&g_unusedGolbeshHalfwords, sizeof(g_unusedGolbeshHalfwords)},
    {"DAT/ST34T.BIN", (void *)&g_golbeshAttackPhases, sizeof(g_golbeshAttackPhases)},
    {"DAT/ST34T.BIN", (void *)&g_golbeshDefeatSteps, sizeof(g_golbeshDefeatSteps)},
    {"DAT/ST34T.BIN", (void *)&g_golbeshLiftedSteps, sizeof(g_golbeshLiftedSteps)},
    {"DAT/ST34T.BIN", (void *)&g_golbeshStates, sizeof(g_golbeshStates)},
    {"DAT/ST34T.BIN", (void *)&g_golbeshSteps, sizeof(g_golbeshSteps)},
    {"DAT/ST34T.BIN", (void *)&g_unusedGolbeshHalfwords, sizeof(g_unusedGolbeshHalfwords)},
    {"DAT/ST36T.BIN", (void *)&g_golbeshAttackPhases, sizeof(g_golbeshAttackPhases)},
    {"DAT/ST36T.BIN", (void *)&g_golbeshDefeatSteps, sizeof(g_golbeshDefeatSteps)},
    {"DAT/ST36T.BIN", (void *)&g_golbeshLiftedSteps, sizeof(g_golbeshLiftedSteps)},
    {"DAT/ST36T.BIN", (void *)&g_golbeshStates, sizeof(g_golbeshStates)},
    {"DAT/ST36T.BIN", (void *)&g_golbeshSteps, sizeof(g_golbeshSteps)},
    {"DAT/ST36T.BIN", (void *)&g_unusedGolbeshHalfwords, sizeof(g_unusedGolbeshHalfwords)},
    {"DAT/ST38T.BIN", (void *)&g_golbeshAttackPhases, sizeof(g_golbeshAttackPhases)},
    {"DAT/ST38T.BIN", (void *)&g_golbeshDefeatSteps, sizeof(g_golbeshDefeatSteps)},
    {"DAT/ST38T.BIN", (void *)&g_golbeshLiftedSteps, sizeof(g_golbeshLiftedSteps)},
    {"DAT/ST38T.BIN", (void *)&g_golbeshStates, sizeof(g_golbeshStates)},
    {"DAT/ST38T.BIN", (void *)&g_golbeshSteps, sizeof(g_golbeshSteps)},
    {"DAT/ST38T.BIN", (void *)&g_unusedGolbeshHalfwords, sizeof(g_unusedGolbeshHalfwords)},
    {"DAT/ST40T.BIN", (void *)&g_abandonedMineHorokkoModeSteps, sizeof(g_abandonedMineHorokkoModeSteps)},
    {"DAT/ST40T.BIN", (void *)&g_jumpingHorokkoMode4StepElysium, sizeof(g_jumpingHorokkoMode4StepElysium)},
    {"DAT/ST41T.BIN", (void *)&g_abandonedMineHorokkoModeSteps, sizeof(g_abandonedMineHorokkoModeSteps)},
    {"DAT/ST41T.BIN", (void *)&g_jumpingHorokkoMode4StepDefenseAreaA, sizeof(g_jumpingHorokkoMode4StepDefenseAreaA)},
    {"DAT/ST42T.BIN", (void *)&g_abandonedMineHorokkoModeSteps, sizeof(g_abandonedMineHorokkoModeSteps)},
    {"DAT/ST42T.BIN", (void *)&g_jumpingHorokkoMode4StepDefenseAreaB, sizeof(g_jumpingHorokkoMode4StepDefenseAreaB)},
    {"DAT/ST4AT.BIN", (void *)&g_abandonedMineHorokkoModeSteps, sizeof(g_abandonedMineHorokkoModeSteps)},
    {"DAT/ST4AT.BIN", (void *)&g_jumpingHorokkoMode4StepTutorial, sizeof(g_jumpingHorokkoMode4StepTutorial)},
    {"DAT/ST4DT.BIN", (void *)&g_golbeshAttackPhases, sizeof(g_golbeshAttackPhases)},
    {"DAT/ST4DT.BIN", (void *)&g_golbeshDefeatSteps, sizeof(g_golbeshDefeatSteps)},
    {"DAT/ST4DT.BIN", (void *)&g_golbeshLiftedSteps, sizeof(g_golbeshLiftedSteps)},
    {"DAT/ST4DT.BIN", (void *)&g_golbeshStates, sizeof(g_golbeshStates)},
    {"DAT/ST4DT.BIN", (void *)&g_golbeshSteps, sizeof(g_golbeshSteps)},
    {"DAT/ST4DT.BIN", (void *)&g_unusedGolbeshHalfwords, sizeof(g_unusedGolbeshHalfwords)},
    {"DAT/ST4ET.BIN", (void *)&g_golbeshAttackPhases, sizeof(g_golbeshAttackPhases)},
    {"DAT/ST4ET.BIN", (void *)&g_golbeshDefeatSteps, sizeof(g_golbeshDefeatSteps)},
    {"DAT/ST4ET.BIN", (void *)&g_golbeshLiftedSteps, sizeof(g_golbeshLiftedSteps)},
    {"DAT/ST4ET.BIN", (void *)&g_golbeshStates, sizeof(g_golbeshStates)},
    {"DAT/ST4ET.BIN", (void *)&g_golbeshSteps, sizeof(g_golbeshSteps)},
    {"DAT/ST4ET.BIN", (void *)&g_unusedGolbeshHalfwords, sizeof(g_unusedGolbeshHalfwords)},
    {"DAT/ST50T.BIN", (void *)&g_golbeshAttackPhases, sizeof(g_golbeshAttackPhases)},
    {"DAT/ST50T.BIN", (void *)&g_golbeshDefeatSteps, sizeof(g_golbeshDefeatSteps)},
    {"DAT/ST50T.BIN", (void *)&g_golbeshLiftedSteps, sizeof(g_golbeshLiftedSteps)},
    {"DAT/ST50T.BIN", (void *)&g_golbeshStates, sizeof(g_golbeshStates)},
    {"DAT/ST50T.BIN", (void *)&g_golbeshSteps, sizeof(g_golbeshSteps)},
    {"DAT/ST50T.BIN", (void *)&g_unusedGolbeshHalfwords, sizeof(g_unusedGolbeshHalfwords)},
    {"DAT/ST55T.BIN", (void *)&g_golbeshAttackPhases, sizeof(g_golbeshAttackPhases)},
    {"DAT/ST55T.BIN", (void *)&g_golbeshDefeatSteps, sizeof(g_golbeshDefeatSteps)},
    {"DAT/ST55T.BIN", (void *)&g_golbeshLiftedSteps, sizeof(g_golbeshLiftedSteps)},
    {"DAT/ST55T.BIN", (void *)&g_golbeshStates, sizeof(g_golbeshStates)},
    {"DAT/ST55T.BIN", (void *)&g_golbeshSteps, sizeof(g_golbeshSteps)},
    {"DAT/ST55T.BIN", (void *)&g_unusedGolbeshHalfwords, sizeof(g_unusedGolbeshHalfwords)},
    {0},
};
