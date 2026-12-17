#ifndef MML2_BOLA_CALLS_H
#define MML2_BOLA_CALLS_H

#include "scalar_types.h"
#include "state_tables.h"
#include "collision_shape.h"

struct Actor;
struct BolaData;
struct EntityPosition;

extern CollisionShape g_bolaGoalCollisionShape;

void Bola_SetPlayerRelativeGoal(struct Actor *self, struct EntityPosition *goal, int blockedDistance,
                                int clearDistance);

uint32_t BolaShared_MandaRuinsB_Variant1_FadeOutParts(struct Actor *self, struct BolaData *data);
uint32_t BolaShared_MandaRuinsB_Variant2_FadeOutParts(struct Actor *self, struct BolaData *data);
uint32_t BolaShared_MandaRuinsA_FadeOutParts(struct Actor *self, struct BolaData *data);

void Bola_StartMotion1AtRestHeight(struct Actor *self, struct BolaData *data);
uint32_t Bola_FadeInParts(struct Actor *self, struct BolaData *data);

uint8_t *BolaShared_FireShotAtPlayer(struct Actor *self, int turn, int variant);
uint8_t *BolaShared_FireShotAtPlayerNarrow(struct Actor *self, int turn, int variant);
uint8_t *BolaShared_FireShotAtPlayerFromOffset(struct Actor *self, int aimTurn, short *muzzle, int shotKind);

void Bola_MandaRuinsA_RunAppearSteps(struct Actor *self);
void Bola_MandaRuinsA_RunDefeatedSceneSteps(struct Actor *self);
extern ActorFunc g_bolaMandaRuinsAVariant1Variants[];
void Bola_MandaRuinsA_Variant1_RunVariant(struct Actor *self);
extern ActorFunc g_bolaMandaRuinsBVariant2SceneSteps[];
void Bola_MandaRuinsB_Variant2_RunSceneStep(struct Actor *self);

extern CollisionShape g_bolaVariantAnimation28CollisionShape;
extern CollisionShape g_bolaVariantAnimation7CollisionShape;
extern CollisionShape g_bolaVariantAnimation4CollisionShape;
void Bola_InitVariantAnimation28(struct Actor *self);
void Bola_InitVariantAnimation7(struct Actor *self);
void Bola_InitVariantAnimation4(struct Actor *self);

void BolaShared_RunDefeatUpdate(Actor *self);
void BolaShared_StartMotion1AndClearFallSpeed(Actor *self, struct BolaData *data);
void BolaShared_BeginFadeOutParts(Actor *self, struct BolaData *data);
uint32_t BolaShared_MandaRuinsC_FadeOutParts(Actor *self, struct BolaData *data);

#endif
