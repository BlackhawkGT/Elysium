#ifndef MML2_BOSS_FUNCTIONS_H
#define MML2_BOSS_FUNCTIONS_H

#include "scalar_types.h"
#include "state_tables.h"
#include "drill_bon.h"
#include "collision_shape.h"

struct Actor;
struct EventScene;
struct SceneObject;
struct KlaymoorWaveData;
struct Model;
struct GlydeMissileData;
struct BolaData;
struct BolaSceneData;
struct SeraFirstFormData;
struct BlitzkriegCue;
struct Unit;

extern void (*g_bolaMandaRuinsBVariant1States[2])(struct Actor *);

void Blitzkrieg_SetupSharedMotion(struct Actor *self, uint32_t direction);
void JagdKrabbe_PlaySoundOutsideMessage(struct Actor *self, int sound);
int JagdKrabbe_TurnTowardAngle(struct Actor *self, int targetAngle, int maxSpeed, int accelShift);
void JagdKrabbe_SetHitShapes(struct Actor *self);
void JagdKrabbe_SpawnSlamBlast(void *self, struct ShortVector *position);

uint32_t Bola_TrainScenes_FadeInParts(struct Actor *self, struct BolaSceneData *data);
uint32_t BolaShared_NinoRuins_FadeOutParts(struct Actor *self, short *fadeLevel);
uint32_t BolaShared_MandaRuinsA_FadeInParts(struct Actor *self, struct BolaData *data);
void Bola_StartMotion1AndStopFalling(struct Actor *self, struct BolaData *data);
uint32_t Bola_MandaRuinsB_Variant1_FadeInParts(struct Actor *self, struct BolaData *data);
uint32_t Bola_FadeOutParts(struct Actor *self, struct BolaData *data);
uint32_t Bola_Pokte_FadeInParts(struct Actor *self, struct BolaData *data);
void Bola_NinoRuins_StartMotion1(struct Actor *self, short *fade);
void HoverGustaff_AimAtPlayer(struct Actor *self, int pitchStep, int turnStep);
int IsPlayerNearJanfodenHome(struct Actor *self);
void SpawnDustPuffRingAtEntity(struct Actor *self, int angle, uint8_t variant);
void SpawnDustPuffRingScaled(struct Actor *self, int angle, uint8_t variant);
void GemeinschaftGlydeCar_AimAtPlayerSide(struct Actor *self, uint8_t side);
void GemeinschaftGlydeCar_FireMissile(struct Actor *self, signed char side);
void GemeinschaftGlydeCar_CalincaTundra_TakeDamage(struct Actor *self);
void GemeinschaftGlydeCar_CalincaTundra_AimPart6AtPlayer(struct Actor *self);
void GemeinschaftGlydeCar_CalincaTundra_LobShot(struct Actor *self, signed char gun);
void GemeinschaftGlydeCar_CalincaTundra_FireSideMissileBursts(struct Actor *self);
void GemeinschaftGlydeCar_CalincaTundra_ChargeAndSweepBeam(struct Actor *self);
void GemeinschaftGlydeCar_EmitCoreEffects(struct Actor *self);
void GemeinschaftGlydeCar_EmitPartEffects(struct Actor *self, uint8_t partNumber, signed char side);
void GemeinschaftGlydeCar_EmitPart7Effects(struct Actor *self);
void Gemeinschaft_CalincaTundra_SpawnServbot(struct Actor *gemeinschaft, char servbotVariant);
void QueueTexturedQuadAtPoint(struct Unit *unit);

int SeraFirstForm_TakeDamage(struct Actor *self, struct SeraFirstFormData *hit);

void Blitzkrieg_ApplyMotionCues(struct Actor *self, struct BlitzkriegCue *cues);
void Blitzkrieg_SpawnShockwave(struct Actor *self, int variant, short *relativePosition);

void GlydeMissile_NinoRoof_SpawnChild(struct Model *self, struct GlydeMissileData *data);

void KlaymoorProjectile_BobUpAndDown(struct SceneObject *self);

extern CollisionShape g_wojigaironWindowsCollisionShape;
extern uint8_t g_wojigaironShotStatsRows[4];
extern int16_t g_seraRandomUnitSpots[52];

extern uint16_t g_geetzBattleMessages[];
extern signed char g_hoverGustaffShotSpreads[4];

extern signed char g_zimmermanTurnSpeeds[16];
extern uint8_t g_zimmermanTurnTimes[16];

void KlaymoorProjectile_DrawLineSegments(struct SceneObject *self, struct KlaymoorWaveData *record);

extern uint16_t g_glydeCarUnusedValueA;
extern uint16_t g_glydeCarUnusedValueB;

extern CollisionShape g_drillBonCollisionShape;
extern CollisionCylinder g_drillBonExtraCollisionShapes[2];

extern uint8_t g_drillBonVariant3EffectParts[3];
extern signed char g_bolaMandaRuinsBVariant1FadeDelays[16];
void SeraSecondFormScene_SpawnSparks(struct Actor *self, struct EventScene *scene);

extern DrillBonRoamArea g_drillBonRoamArea;

extern CollisionShape g_jagdKrabbeVariant2CollisionShape;
extern signed char g_seraFirstFormPartFadeDelays[12];

extern CollisionShape g_hoverGustaffCollisionShape;
extern signed char g_seraFirstFormCutscenePartFadeDelays[12];

extern CollisionShape g_bolaBossCollisionShape;

extern ActorFunc g_drillBonStates[3];
extern ActorFunc g_jagdKrabbeStates[2];

#define HOVER_GUSTAFF_FLINCHING 0x20

extern CollisionShape g_reporterStage03CollisionShape;
extern CollisionShape g_seraFirstFormCollisionShape;
extern ActorFunc g_janfodenStates[4];

#define JANFODEN_NO_HIT_CAPSULE 0x1

extern CollisionShape g_janfodenCollisionShape;
extern int16_t g_janfodenUnitSpots[6];

extern ActorFunc g_klaymoorNinoRuinsStates[4];

#define KLAYMOOR_NO_HIT_SPHERE 1

#endif
