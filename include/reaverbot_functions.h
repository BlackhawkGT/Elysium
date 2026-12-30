#ifndef MML2_REAVERBOT_FUNCTIONS_H
#define MML2_REAVERBOT_FUNCTIONS_H

#include "collision_shape.h"
#include "entity.h"
#include "fingerii.h"
#include "state_tables.h"

void Fingerii_CalbaniaPlains_TurnAwayFromWalls(Actor *self);
int Fingerii_CheckHitFlag(Actor *self, FingeriiRisingData *unusedStateData);
uint32_t Fingerii_CheckPlayerLeftZone(Actor *self, FingeriiRisingData *data);
int Fingerii_CountDownWatchTimer(Actor *self, FingeriiRisingData *data);
int Fingerii_GetDistanceToPlayer(Actor *self);
uint32_t Fingerii_RollRandomAction(Actor *self);
int GetCircleHeadingAroundPlayer(Actor *entity, uint16_t *flags, int inner, int outer);
void Jakko_RunDefeatSequence(Actor *self);
uint32_t Midosu_Variant1_BounceOffWalls(Actor *self);

int Juraid_GetHeadingForDirection(int collision);
int Juunid_TakeDamage(Model *self);
void Juunid_SwapToModelVariant0(Model *self);
void Juunid_UpdateScale(Model *self);
int Juunid_MoveWithCollision(Model *self);
void Mammoo_CalincaRuinsPits_ChooseHeadingOrLeap(Actor *self);
uint32_t Mammoo_CalincaRuinsPits_PickWaypointHeading(Actor *self, int arcHalfWidth);
int Mammoo_PickClosestTarget(Actor *self, int halfAngle, int maxDistance);
int Mammoo_GetFloorHeightAt(Actor *self, struct EntityPosition *point);
uint32_t Frongel_MandaRuins_FallAndBounce(Actor *self, uint32_t heading);
void Golbesh_CheckPlayerInRange(Actor *self);
SceneObject *Golbesh_FireStatusSpray(Actor *self, int extraPitch, int extraHeading, int alternate);
void Golbesh_SetGuardStance(Actor *self);
uint32_t Koni_MoveWithCollision(Actor *self);
uint32_t Snowlbit_MoveWithCollision(Actor *self);
uint32_t RushMammoo_GetGroundPitch(Actor *self, int searchFloor);
uint32_t RushMammoo_GetGroundRoll(Actor *self, int searchFloor);
void RushMammoo_SpawnBeam(Actor *self);
void RushMammoo_SpawnSmokePuffRing(Actor *self, short count);
void RushMammoo_SpawnFadingFlickerBurstAtPart(Actor *self);
void Snowlbit_SetHitSpheres(Actor *self);
uint8_t *Snowlbit_ShootAtPlayer(Actor *self);
int Sukaritt_FindHighestModelBelow(Actor *self);
void Sukaritt_RunMoveSequence(Actor *self);
uint32_t Tarble_FallAndBounce(Actor *self, uint32_t heading);
uint32_t Wolfon_Variant1_CheckFloorGap(Actor *self);
uint32_t Wolfon_Variant1_HopBackward(Actor *self);

#define GOLBESH_STARTED 0x80

#define KONI_HIT_WALL 0x1

#define SNOWLBIT_CONTACT_ABOVE_FLOOR 0x4

extern CollisionShape g_amistalCollisionShape;

extern CollisionShape g_balKaccheSaulKadaCollisionShape;

extern CollisionCylinder g_balKaccheSaulKadaExtraCollisionShapes[1];

extern CollisionShape g_fingeriiCollisionShape;

extern uint8_t g_fingeriiModelVariants[8];

extern CollisionShape g_fingeriiCalbaniaPlainsCollisionShape;

extern uint8_t g_fingeriiCalbaniaPlainsModelVariants[8];

extern CollisionShape g_golbeshCollisionShape;

extern CollisionCylinder g_golbeshExtraCollisionShapes[1];

extern uint8_t g_golbeshModelVariants[8];

extern int16_t g_koniWanderHeadings[8];

extern uint8_t g_koniWanderRanges[8];

extern CollisionShape g_mirumijeeCollisionShape;

extern CollisionCylinder g_mirumijeeExtraCollisionShapes[1];

extern CollisionShape g_norieibiCollisionShape;

extern int16_t g_smallAmistalCount;

extern ActorFunc g_snowlbitStates[];

extern CollisionShape g_sukarittCollisionShape;

extern CollisionCylinder g_sukarittExtraCollisionShapes[1];

extern CollisionShape g_wolfonCollisionShape;

extern CollisionShape g_wolfonSaulKadaCollisionShape;

/* Bits ChooseRelativeMoveDirection adds to the link word: how to move relative to the nearby entity. */
#define RELATIVE_MOVE_FLANK 0x04
#define RELATIVE_MOVE_SPEED_UP 0x08
#define RELATIVE_MOVE_SLOW_DOWN 0x10
int ChooseRelativeMoveDirection(Actor *mover, uint16_t *link);

extern int16_t g_fingeriiActiveAreas[4][4];

extern int16_t g_fingeriiRiseHeights[2];

extern ActorFunc g_frongelMandaRuinsStates[];

extern ActorFunc g_frongelVariant1States[];

extern uint8_t g_ganburiLimbHitPatternStarts[16];

extern uint8_t g_ganburiLimbHitPatterns[4][8];

extern CollisionShape g_giwanCollisionShape;

extern uint8_t g_giwanModelVariants[4];

extern ActorFunc g_juraidStates[];

extern int16_t g_mirocVanishSpotsX[4];

extern int16_t g_mirocVanishSpotsZ[4];

extern CollisionShape g_pohCollisionShape;

extern ActorFunc g_smallNorieibiStates[];

#define KONI_OFF_LEDGE 0x2

int Fingerii_IsPlayerInBox(Actor *self, FingeriiRisingData *data, short *box);

void Giwan_ClearVelocity(Actor *self);

int Giwan_MoveWithCollision(Actor *self);

void Giwan_SetChildUnitsMode(Actor *self, uint8_t mode);

uint32_t Golbesh_MoveAndCheckLedge(Actor *self);

void Golbesh_SetFiringStance(Actor *self);

uint32_t BalKacche_MoveWithCollision(Actor *self);
void BalKacche_SpawnMothSporeCloudGroup(Actor *self);
int Golbesh_CheckOutOfRange(Actor *self);
void Golbesh_PickAnimation(Actor *self);
void SpawnExplosionClusterAtEntity(Actor *self);

uint32_t Golbesh_RaiseGuardIfShotAt(Actor *self);

void Juraid_SetHitSpheres(Actor *self);

void Juraid_SpawnDustAlongPart(Actor *self);

void Juraid_BrakeBeforeSpin(Actor *self);

void Koni_ChooseMoveByDistance(Actor *self);

void Koni_ReactToDrillBonAndHoverGustaff(Actor *self);

int Mammoo_Variant0_StickToFloor(Actor *self, int collisionGroups);

void MovePohInZigzag(Actor *self);

uint32_t Norieibi_Variant1_StoreWallHits(Actor *self);

void Otomarn_FallAfterDrop(Model *self);

void Otomarn_FlyWhenThrown(Model *self);

uint32_t Poh_FollowFloorWithCellCheck(Actor *self);

uint32_t Sharukurusu_MoveWithCollision(Actor *self);

void Snowlbit_FlyAfterThrow(Actor *self);

uint32_t Golbesh_MoveInArcAndBounce(Actor *self, uint32_t heading);

struct Actor;
struct FingeriiRisingData;
struct HangekalData;
struct MapPiece;

void Fingerii_TurnToDirectionAndMove(struct Actor *self, struct FingeriiRisingData *data);
unsigned int Frongel_Variant1_MoveWithCollision(struct Actor *self);
unsigned int Frongel_Variant1_ReadCollisionFlags(struct Actor *self);
void Golbesh_BounceAfterThrow(struct Actor *self);
void Horokko_SpawnAttachedFlame(struct Actor *self, int part, int size);
void Golbesh_RunDefeatStep(struct Actor *self);
unsigned int Golbesh_TakeDamage(struct Actor *self);
void Hangekal_MoveWithWallBounce(struct Actor *self, struct HangekalData *data);
void Hangekal_CheckPlayerNear(struct Actor *self, struct HangekalData *unusedStateData);
void Juraid_RemoveChildUnits(struct Actor *self);
void Koni_FlyAfterThrow(struct Actor *self);
int Kuruguru_MoveWithCollision(struct Actor *self);
unsigned int Midosu_BounceOffWalls(struct Actor *self);
void MoveGanburiLimbDecelerating(struct Model *limb);
unsigned int Miroc_MoveWithCollision(struct Actor *self);
void NinoGunCrewman_MoveAndBounce(struct Actor *self);
void SetGanburiLimbDeceleration(struct Model *self, int x, int y, int z, int duration);

#define BAL_KACCHE_SAUL_KADA_DROP 0x20
#define BAL_KACCHE_SAUL_KADA_HANGING 0x8
extern CollisionShape g_frongelCollisionShape;
extern CollisionCylinder g_frongelExtraCollisionShapes[1];
extern uint16_t g_ganburiAliveFlags[10];
extern CollisionShape g_ganburiCollisionShape;
extern int16_t g_ganburiUnitPositions[6];
extern uint16_t g_ganburiLimbStrikeFrames[16];
extern signed char g_giwanOpenDirectionSteps[7][4];
extern ActorFunc g_golbeshSteps[];
#define HARIN_HIT_WALL_X 0x1
#define HARIN_HIT_WALL_Z 0x2
#define HARIN_HIT_FLOOR 0x4
#define HARIN_HIT_CEILING 0x8
#define HARIN_REFLECTED 0x10
extern CollisionShape g_horokkoCollisionShape;
extern CollisionCylinder g_horokkoExtraCollisionShapes[1];
extern uint8_t g_horokkoModelVariants[8];
extern uint8_t g_horokkoStartModes[];
extern CollisionShape g_jakkoMandaRuinsCollisionShape;
extern CollisionCylinder g_jakkoMandaRuinsExtraCollisionShapes[1];
extern uint8_t g_jakkoModelVariants[4];
extern CollisionShape g_jakkoCollisionShape;
extern CollisionCylinder g_jakkoExtraCollisionShapes[1];
extern uint8_t g_jakkoModels[4];
extern signed char g_juraidSpinAngles[8];
extern int16_t g_juraidUnitPositions[];
#define KONI_LIFTED 0x04
#define KONI_PICK_FLEE_HEADING 0x20
#define KONI_STOPPED_FLEEING 0x40
extern uint16_t g_koniWanderAngles[16];
#define KURUGURU_HIT_FLOOR_OR_CEILING 0x10
#define KURUGURU_NO_HIT_SPHERE 0x1
extern CollisionShape g_mammooPitsCollisionShape;
extern uint8_t g_mammooPitsModelVariant;
extern uint32_t g_mammooPitsStartSpotIndex;
extern int16_t g_mammooPitsStartSpots[10];
extern int16_t g_mammooPitsX[4];
extern int16_t g_mammooPitsZ[4];
#define MIDOSU_GAUGE_COLOR 0x66ff00
extern CollisionShape g_midosuOnFloorCollisionShape;
extern void (*g_midosuStates[])(struct Actor *);
extern CollisionShape g_midosuUnderwaterCollisionShape;
extern CollisionShape g_midosuVariant2CollisionShape;
extern int16_t *g_mirocRoutes[4];
#define ROLL_IGNORES_EXAMINE 0x1
#define SHARUKURUSU_AIRBORNE 0x4
#define SHARUKURUSU_CONTACT_LANDED 0x4
extern CollisionShape g_snowlbitCollisionShape;
extern CollisionCylinder g_snowlbitExtraCollisionShapes[1];
extern CollisionShape g_tarbleCollisionShape;
extern CollisionCylinder g_tarbleExtraCollisionShapes[1];

extern signed char g_hangekalWaitTimes[16];
extern signed char g_hangekalRunTimes[16];
extern signed char g_hangekalVariant1RunTimes[16];
extern void (*g_jakkoMandaRuinsStates[])(Actor *);
extern uint8_t g_jumpingHorokkoModelVariants[8];
extern CollisionShape g_jumpingHorokkoCollisionShape;
extern CollisionCylinder g_jumpingHorokkoExtraCollisionShapes[1];
extern uint8_t g_jumpingHorokkoStartModes[];
extern uint8_t g_jumpingHorokkoStartSteps[];
extern ActorFunc g_mandomantalStates[];
extern ActorFunc g_mirumijeeStates[];
extern void (*g_nakelStates[])(Actor *);
extern CollisionShape g_pohVariant2CollisionShape;
extern uint16_t g_sharukurusuCloseRangeApproachAngles[2];
#define NAKEL_SPINNING 0x02
#define SHARUKURUSU_HARMLESS 0x20

extern uint8_t g_engurbotHorokkoVariants[4];
extern CollisionShape g_ganburiLimbCollisionShape;
extern ActorFunc g_golbeshStates[];
extern signed char g_hangekalWanderTimes[16];
extern ActorFunc g_koniSteps[];
extern CollisionShape g_rushMammooCollisionShape[1];
extern ActorFunc g_rushMammooFightSteps[];
extern void (*g_sharukurusuSteps[])(Actor *);
#define KONI_DEFEATED 0x08
#define KONI_POUNCING 0x10
#define KONI_THROWN 0x80
#define MANDOMANTAL_CONTACT_WALL_X 0x01
#define MANDOMANTAL_CONTACT_WALL_Z 0x02
#define MANDOMANTAL_HIT_FLOOR_OR_CEILING 0x04
#define MANDOMANTAL_IGNORES_HITS 0x02
#define MANDOMANTAL_ATTACKING 0x20
/* Set when it gets stuck on a wall: it heads for another route point and ignores walls for 48 frames. */
#define MANDOMANTAL_AVOIDING_WALL 0x04
#define MANDOMANTAL_NO_LOCK_ON 0x80
#define NAKEL_EXPOSED 0x01
#define NORIEIBI_CONTACT_WALL_X 0x01
#define NORIEIBI_CONTACT_WALL_Z 0x02
#define RUSH_MAMMOO_LIFE_LOW 0x00002000
#define SHARUKURUSU_IGNORES_HITS 0x40

signed char MatchListedMapPieceSide_DarkEngurbot(void *self, struct MapPiece *mapPiece);

extern char *g_darkEngurbotLavaSmokeMapPieceLists[4];

void Jakko_Die(Actor *self);
uint32_t Jakko_MoveWithCollision(Actor *self);

void GanburiLimb_RunStep(struct Model *self);

void BonneDrache_SaulKada_HoverAbovePlayer(struct Model *self);
unsigned char Sharukurusu_CheckPlayerBehind(struct Actor *self);

extern CollisionShape g_mirocCollisionShapes[2];
extern CollisionCylinder g_mirocExtraCollisionShapes[2];

#endif
