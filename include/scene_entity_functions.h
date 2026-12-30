#ifndef MML2_SCENE_ENTITY_FUNCTIONS_H
#define MML2_SCENE_ENTITY_FUNCTIONS_H

#include "scalar_types.h"
#include "struct_copies.h"
#include "callbacks.h"
#include "face_animation.h"
#include "callbacks_entity.h"
#include "collision_shape.h"
#include "state_tables.h"
#include "sera_teleport_sparkles.h"

struct Actor;
struct Model;
struct SceneObject;
struct SeraChildRingData;
struct SeraDashSparkWork;
struct SeraParticleWork;
struct WorldPoint;
struct HomingShotData;
struct TownspersonData;

void AnimateAppoAndDahParts(struct Actor *self);
void AppoAndDah_Variant2_CycleFaceParts(struct Actor *self);
void AppoAndDah_Variant3_CycleFaceParts(struct Actor *self);
void AppoAndDah_Variant4_CycleFaceParts(struct Actor *self);
void AppoAndDah_ResetFace(struct Actor *self);
void Gatz_SulphurBottomScene_SpawnYuna(struct Actor *self);
void Gatz_SulphurBottomScene_SpawnSidePointUnits(struct Actor *self);
uint32_t Servbot_MoveWithCollision(struct Actor *self);

uint32_t Johnny_DefensePlatform_Bounce(struct Actor *self, uint32_t heading);
int MatrixBatteryShell_MoveWithCollision(struct SceneObject *self);
struct Unit *MatrixBatteryShell_SpawnSmokePuffAhead(struct SceneObject *self);

int Data_MoveTowardTarget(struct Actor *self, EntityPosition *target, int faceTarget);

void NinoRuinsFish_SetScaleFromVariant(struct Actor *self);

void Tron_AdvanceMotionScript(FaceCue *primaryKeys, FaceCue *secondaryKeys);

void Glyde_StepMotionScript(FaceCue *primaryScript, FaceCue *secondaryScript);

void BreakableFloor_AddHitCapsules(struct Model *self);

void SaulKadaRuinsDoorKey_WaitForPickup(struct Model *self);
void SpawnSaulKadaRuinsDoorKeyAtHolderPart(void *holder);

void Barrell_AdvanceMotionScript(FaceCue *primaryCues, FaceCue *secondaryCues);
void GeetzHumanForm_AdvanceMotionScript(FaceCue *primaryKeys, FaceCue *secondaryKeys);
void LockedUpReporter_ShowPartForMode(struct Actor *self, int mode);

int IsTouchedEntityPlayer(struct Actor *self);
void Servbot_ChooseInitialState(struct Actor *self);
void Townsperson_NinoHangar_LookByMode(struct Actor *self);
int Townsperson_StepHeadTurnTowardGoal(struct Actor *self, struct TownspersonData *data);
int Townsperson_StepHeadTiltTowardGoal(struct Actor *self, struct TownspersonData *data);

void Yuna_SpawnCutsceneBattleEffect(uint16_t startX, uint16_t startZ, uint16_t endX, uint16_t endZ, int setting,
                                    int setting2);
void Sera_AfterForbiddenIsland_AdvanceMotionScript(FaceCue *primaryKeys, FaceCue *secondaryKeys);

uint32_t AppoAndDah_FallAndBounce(struct Actor *self, uint32_t heading);
void Fireball_DrawAnimatedSprite(struct SceneObject *self);

uint32_t Shu_MoveWithCollision(struct Actor *self);

extern ModelFunc g_stalactiteSteps[2];
extern ModelFunc g_stalactiteVariant1Steps[1];
extern uint32_t g_stalactiteHitRadii[2];
extern ActorFunc g_servbotCommonSteps[];
extern ActorFunc g_dataFlutterFireSteps[];
extern uint32_t g_dataFlutterFireEyeFrames[6];
extern CollisionShape g_hoverGustaffMissileCollisionShape;

void SeraDashSparks_DrawSparkSpiral(struct Model *self, struct SeraDashSparkWork *data);
struct PartPosition SeraDashSparks_GetParentPart8Position(void *unused, struct SeraDashSparkWork *data);

void Apple_FallAndBounce(struct Model *self);
int Servbot_Common_ApplyDamage(struct Actor *self);

extern FaceCue g_tronSceneRandomIdleEyeCues[3];
extern FaceCue g_tronSceneRandomIdleMouthCues[11];
extern uint8_t g_rocketExhaustSettings[5][4];
extern ModelFunc g_glydeBombStates[5];
extern PaddedShortVector g_johnnyDefensePlatformHandHoldPoint;
extern CollisionShape g_seraSweepingBeamSpawnChildRingCollisionShape;

uint32_t Data_FlutterFire_TakeDamage(struct Actor *self);
void Data_FlutterFire_SetHitSphere(struct Actor *self);

struct JohnnyDefensePlatformData;

void Fireball_SpawnBurstSprite(const uint16_t *position);
uint32_t AppoAndDah_MoveWithCollision(struct Actor *self);
int FindAppoAndDahNearestActor(struct Actor *self, int *nearestIndex, int *nearestDistance, int *nearestHeading);
void AttachSeraSweepingBeamToModelPart(struct SceneObject *self, struct SeraChildRingData *data);
void SpawnFourStalactitePieces(struct Model *self);

uint32_t Johnny_DefensePlatform_CheckPlayerInFront(struct Actor *self);
int Johnny_DefensePlatform_IsTargetCrateUnavailable(struct Actor *self, struct JohnnyDefensePlatformData *data);
int Johnny_DefensePlatform_HeadToFixedPoint(struct Actor *self, struct JohnnyDefensePlatformData *data);
uint32_t Johnny_DefensePlatform_HeadToPlayerModel(struct Actor *self, struct JohnnyDefensePlatformData *data);
void Johnny_DefensePlatform_PlaceObjectBetweenParts(struct Actor *self, struct Model *object,
                                                    const PaddedShortVector *localPoint, short turn);
uint32_t Johnny_DefensePlatform_StartPathToNearestPoint(struct Actor *self, struct JohnnyDefensePlatformData *data);

extern CollisionShape g_servbotCommonCollisionShape;
extern CollisionCylinder g_servbotCommonExtraCollisionShapes[1];
extern uint8_t g_mimicWakeSteps[];
extern uint8_t g_abandonedMineMimicWakeSteps[];
extern ActorFunc g_dataPathMoves[3];
extern CollisionShape g_snowlbitShotCollisionShape;
extern uint32_t g_cutsceneBattleEffectEngineExhaustFrameUVs[4];

extern uint16_t g_glydeBaseItemFlags[3];
extern ModelFunc g_spinningBladeTrapStates[2];

void ThrowPickup(EntityPosition *position, uint32_t *velocity, int row, int kind);

int RaiseStageProp(struct Model *self);

extern CollisionShape g_rotatingIceBladesCollisionShapes[36];
extern uint8_t g_rotatingIceBladesModels[8];
extern uint8_t g_rotatingIceBladesShardModels[8];
extern CollisionShape g_shellCasingCollisionShape;
extern signed char g_slidingDoubleDoorFixedWidthSines[8];
extern uint8_t g_risingPuffTextureU[8];

void MothSporeCloud_DrawCyclingSprites(struct Model *self);

void WojigaironHomingOrb_TurnTowardGoal(struct SceneObject *self, const EntityPosition *unused);
void QueueTintedQuadAtObject(struct SceneObject *self);
PaddedShortVector GetElectricBallPartsMidpoint(void *unused, struct SeraParticleWork *data);

extern CollisionShape g_seraHomingShotCollisionShape;
EntityPosition SeraHomingShot_ExtendPartPoints(void *self, struct HomingShotData *data);

void DamagedShipSmoke_UpdateAttachedTrail(struct Model *self, uint32_t *position);
void DamagedShipSmoke_FlyAndLeaveTrail(struct Model *self, PaddedShortVector *position);

void DrawSeraTeleportSparkles(void *unusedSelf, SparkleSet *sparks);

extern CollisionShape g_homingMissileShotCollisionShape;

struct Effect;
struct PlayerWeaponData;
extern uint32_t (*g_megaBusterShotStates[3])();

extern CollisionShape g_ktoxAirshipStage3ACollisionShape;

#endif
