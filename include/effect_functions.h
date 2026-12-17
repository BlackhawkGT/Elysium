#ifndef MML2_EFFECT_FUNCTIONS_H
#define MML2_EFFECT_FUNCTIONS_H

#include "collision_shape.h"
#include "handler_tables.h"
#include "scalar_types.h"
#include "sera_particle_work.h"
#include "state_tables.h"

struct SceneObject;
struct EntityPosition;
struct Model;
struct PlayerStatusSparkWork;
struct ReflectorSpark;
struct ExplosionWork;
struct DroppedPickupData;
struct FlutterFlameParticle;
struct Unit;
struct PaddedShortVector;
struct EntityRotation;
struct SeraFallingBombData;
struct SeraParticleWork;
struct ShiningLaserWork;
struct SeraMissileGlowWork;
struct SeraCirclingOrbData;
struct ShortVector;
struct WorldPoint;
struct ResidualVector;
struct Unit;

typedef void (*ModelWorkFunc)(struct Model *, void *);
typedef uint32_t (*StraightBulletFunc)(struct SceneObject *, uint32_t *);

extern ModelFunc *g_blitzkriegShockwaveStatesByKind[3];
extern StraightBulletFunc g_straightBulletStates[2];

extern CollisionShape g_drillBonLaunchedArmCollisionShape;
extern CollisionCylinder g_drillBonLaunchedArmExtraCollisionShapes[1];
extern CollisionShape g_straightBulletCollisionShape;
extern CollisionShape g_explosivePodCollisionShape;
extern SmallEntityFunc g_crumbleDustVariants[];
extern SmallEntityFunc g_crumbleDustExplosionClusterSpawners[];
extern SceneObjectFunc g_matrixBatteryShellStates[];
extern SceneObjectFunc g_bazookaRocketStates[];
extern ModelFunc g_risingSmokeStates[];
extern SceneObjectFunc g_rushMammooBeamSteps[];

extern SeraParticleFunc g_seraBeamFloorSparksStates[];
extern SceneObjectFunc g_drillBonLaunchedArmSaulKadaRuinsLiftedSteps[];

/* The code that reads this is linked into several files, and each of them defines its own table under this name. */
extern SceneObjectFunc *g_stageObjectKindStates[];
extern SceneObjectFunc *g_kimotomaFStageObjectKindStates[];
extern void (*g_seraFallingBombStates[])(Actor *self, struct SeraFallingBombData *data);

struct ResidualVector GetOwnerPosition(void *unused, struct SeraMissileGlowWork *data);

void ChasePlayerWhenInView(struct SceneObject *self, struct EntityPosition *target, int unused);
void BolaShot_SpinThenBounceOff(struct SceneObject *self);
void SpawnDrillBonBombTether(struct SceneObject *spawner);
void ReplaceObjectWithStageUnit(struct SceneObject *self, unsigned type);
void ReplaceObjectWithCommonUnit(struct SceneObject *self, uint8_t kind);
void CrumbleDust_Variant0(SmallEntity *self);
void SpawnExplosionClusterPair(SmallEntity *spawner);
void SpawnBrokenMapPieceAndDrawGrid(SmallEntity *self);
void BazookaRocket_FlyAndHit(struct SceneObject *self);
void *CreateEffect(void);
void HarinShot_QueueOpaqueQuad(struct SceneObject *self);
void QueueSpriteAtObject(struct SceneObject *self);
int16_t RushMammooBeam_IsPlayerInRange(struct SceneObject *self);
void RushMammooBeam_AddHitSphere(struct SceneObject *self);
void RushMammooBeam_AddHitSphereAtPlayer(struct SceneObject *self);
void RushMammooBeam_QueueGraySprite(struct SceneObject *self);
void RushMammooBeam_SpawnExplosion(const struct ShortVector *position, int16_t size);
/* Callers pass a target pointer that is never read. */
void TurnTowardStoredAngles(struct SceneObject *self, struct EntityPosition *target);
void UpdateDamagingParticles(struct SceneObject *self);

int MoveAndReportWallFloorHits(struct SceneObject *self);
void MatrixBatteryShell_DrawFlameLayers(struct SceneObject *self);
void MatrixBatteryShell_AddFlameSprite(struct SceneObject *self, uint32_t width, int height, uint32_t color,
                                       uint32_t command);
void SeraCirclingOrb_PlaceAroundParent(struct SceneObject *self, struct SeraCirclingOrbData *data);
void SeraCirclingOrb_AimAtPointNearPlayer(struct SceneObject *self, struct SeraCirclingOrbData *data, int turnSpeed);
void SeraBeamCharge_DrawSparkRing(struct Model *self, struct SeraParticleWork *data);
void SeraBeamCharge_DrawFlickeringGlow(struct Model *self, struct SeraParticleWork *data);
void DrawSeraBeamFloorSparks(struct Model *self, struct SeraParticleWork *data);
void SeraBeamCharge_DrawLayeredGlow(struct Model *self, struct SeraParticleWork *data);
void SeraBeamCharge_DrawRadiatingRays(struct Model *self, struct SeraParticleWork *data);
void FlutterFireFlames_DrawSprite(struct Model *self, struct FlutterFlameParticle *flame);
void SpawnRisingSprite(struct Unit *parent, struct PaddedShortVector position, int parentSpawnValue, int streamLength);

void DrawExplosion(struct Model *self, struct ExplosionWork *data, uint32_t size);
void DrawShiningLaserBeam(struct Unit *unit, struct ShiningLaserWork *data);
void DrawShiningLaserBeamGeometry(void *self, struct ShiningLaserWork *data);
void DrawShiningLaserBeamGlow(const void *self, struct ShiningLaserWork *glow);
void DrawRotatedCommonUnit(struct Unit *unit, uint16_t *data);
void DrawReflectorArmBounceSpark(struct Model *self, struct ReflectorSpark *sparks);
uint32_t LerpPackedColor(uint32_t fromColor, uint32_t toColor, uint32_t t);
int PullPickupTowardPlayer(struct Model *pickup, struct DroppedPickupData *data);
void PlayerStatusSparks_DrawSparks(void *unusedSelf, struct PlayerStatusSparkWork *unusedData);

int GetCommonModelDifficultyValue(void);

#endif
