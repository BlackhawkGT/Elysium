#ifndef MML2_MACHINE_FUNCTIONS_H
#define MML2_MACHINE_FUNCTIONS_H

#include "pose.h"
#include "birdbot.h"

#include "collision_shape.h"
#include "entity.h"
#include "game_macros.h"
#include "gun_turret_points.h"
#include "struct_copies.h"
#include "drache_ships.h"
#include "state_tables.h"
#include "scene_actors.h"
#include "zimmerman_glyde_gun.h"

int DecayTurnSpeed(Model *self, short amount);
void GlydeDrache_AimAndFire(Model *self, GlydeDracheData *state);
void GlydeDrache_FlyAwayWhenSignaled(Model *self);
int TurnTowardTargetSmoothly(Model *self, const EntityPosition *target, int limit, int step);
void Zimmerman_PickClosestWaypoint(Actor *self, ZimmermanData *data);
void AttachPlayerToKimotomaTruck(Model *self, int seatX, int seatY, int seatZ);
void KimotomaTruck_SpawnDustAtSpot(Model *truck, int spotIndex, int unused);
int ApproachVerticalSpeed(Model *self, int target);
void CalincaTrain_CalincaTundra_RunStep(Model *self);
int GetClearGridDistance(Actor *self, short heading, int x, int z);
uint32_t Zimmerman_IsCrateUnavailable(Model *self);
uint32_t Quailbon_TurnAimToward(Actor *self, uint32_t heading);
void ResetBonneDracheMotion(Model *self);
uint32_t ServbotMole_StickToFloor(Actor *self, uint32_t mode);
void SpawnAnimatedSpriteAtRandomGroundSpot(Actor *self);
uint32_t Zimmerman_TurnAwayIfAgainstWall(Actor *self);
uint32_t Zimmerman_FlyTowardPoint(Actor *self, EntityPosition *point, int speed);
int Zimmerman_MoveTowardPoint(Actor *self, EntityPosition *point, int speed);
uint32_t Zimmerman_WalkToPoint(struct Actor *self, EntityPosition *point, int speed);

typedef struct GlydeMissileWave {
    uint8_t shots;
    uint8_t shotInterval;
    uint16_t waitFlags;
} GlydeMissileWave;

#define QUAILBON_CARRYING 0x10
extern int16_t g_calincaTrainPauseTimes[6];
extern int16_t g_calincaTrainStopTimes[6];
extern CollisionShape g_glydeDracheAceRuminoaCityCollisionShape[2];
extern CollisionShape g_glydeDracheNinoRoofCollisionShape[2];
extern CollisionShape g_glydeMissileLauncherCollisionShape;
extern GlydeMissileWave g_glydeMissileLauncherWaves[12];
extern CollisionShape g_glydeTankCollisionShape[2];
extern CollisionShape g_glydeTochkaCollisionShape;
extern CollisionCylinder g_glydeTochkaExtraCollisionShapes[1];
extern CollisionShape g_icefieldDropshipCollisionShape;
extern CollisionShape g_kalmareCollisionShape;
extern CollisionCylinder g_kalmareExtraCollisionShapes[1];
extern Handler g_kalmareSteps[];
extern Model *g_quailbonTargets[4];

typedef struct PartPoint {
    short x, y, z, part;
} PartPoint;

extern CollisionShape g_bonneDracheSaulKadaCollisionShape;
extern uint8_t g_bonneDracheSaulKadaFirstSteps[3][4];
extern int16_t g_calincaTrainLapEndPauseTimes[6];
extern CollisionShape g_glydeDracheAceCollisionShape[2];
extern int16_t g_glydeDracheAceCruisePitches[8];
extern uint8_t g_glydeDracheAceFiringTimes[16];
extern uint8_t g_glydeDracheAceStraightTimes[16];
extern EntityPosition g_glydeDracheDestination;
extern uint8_t g_glydeMissileLauncherMissileVariants[16];
extern uint8_t g_leopordoSightDelays[24];
extern PartPoint g_zimmermanHoldPoints[];
extern ActorFunc g_zimmermanStates[];
extern CollisionShape g_zimmermanVariant1DownedCollisionShape;
#define GLYDE_TANK_IGNORES_AREA_ZONES 0x10
int DecayPitchTurnSpeed(Model *self, short amount);
void GlydeDracheAce_DropBombBurstNearPlayer(Model *self, GlydeDracheData *state);
int GlydeDrache_NinoRoof_TurnTowardTarget(Model *self, const EntityPosition *target, int limit, int step);
int GlydeDrache_TurnTowardTarget(Model *self, const EntityPosition *target, int limit, int step);
int GlydeDracheAce_TurnTowardTarget(Model *self, const EntityPosition *target, int limit, int step);
int GlydeDrache_TurnTowardAngle(Model *self, uint32_t angle, int limit, int acceleration);
void Leopordo_ChooseStateByDistance(Actor *self);
int TurnBonneDracheTowardPoint(Model *self, EntityPosition *point, int maxTurnSpeed, int turnAcceleration);
void GlydeDrache_NinoRoof_LeaveArea(Model *self);
int GlydeDrache_KeepRangeFromTarget(Model *self, GlydeDracheData *data, const EntityPosition *target);
int OscillateBonneDracheSpeed(Model *object, int speed, int limit);
int BonneDrache_OscillateAroundHoverHeight(Model *self, int speed);
int TurnPitchTowardSmoothly(Model *self, uint32_t angle, int limit, int acceleration);
void Zimmerman_PlaceObjectBetweenParts(Actor *self, EntityBody *carried, const PartPoint *point);
struct Actor;
struct MachineGunCannonData;
struct MatrixBatteryData;
struct Model;
struct QuailbonData;
void ApplyBonneDracheTurnSpeed(struct Model *self, int maxTurnSpeed);
void BonneDrache_ChooseNextState(struct Model *self);
uint8_t *BonneDrache_FireStraightBulletAtPlayer(struct Model *self, int side, int maxAim);
int BonneDrache_OscillateNearPlayerHeight(struct Model *self, int speed);
void BonneDrache_SaulKada_HoverAtHeight(struct Model *self);
void BonneDrache_SpawnAttachedRisingSmoke(struct Model *parent);
void BonneDrache_SaulKada_TurnTowardPlayer(struct Model *self, uint32_t maxTurnSpeed, int turnAcceleration);
int BonneDrache_TurnTowardPlayer(struct Model *self, int maxTurnSpeed, int turnAcceleration, int tolerance);
int BonneDrache_KeepDistanceFromPlayer(struct Model *self, int speed);
uint32_t Leopordo_SpotPlayerInFront(struct Actor *self, int distanceToPlayer);
struct Actor *GlydeDrache_SpawnBirdbotPilotBehind(struct Model *self, uint8_t variant);
int GlydeDrache_TurnTowardPoint(struct Model *self, const EntityPosition *target, int limit, int acceleration);
uint8_t *GlydeTank_SpawnObjectFromPart(Actor *self, EntityBody *target, int pitchBias, int targetVisible);
void GunTurret_SpawnEffectAtOffset(struct Actor *self, short *spot, int effectVariant);
void Leopordo_UpdateShooting(struct Actor *self);
int MatrixBattery_AccelerateTurn(struct Actor *self, struct MatrixBatteryData *data, uint32_t targetHeading);
int MatrixBattery_DecelerateTurn(struct Actor *self, struct MatrixBatteryData *data);
void OscillateVerticalSpeed(struct Model *self);
void PokteQuizTrio_SetHeadPitchTowardPoint(struct Actor *self, PokteQuizTrioData *data, ShortVector *point);
void Quailbon_AccelerateAndMove(struct Actor *self, uint32_t unusedA, uint32_t unusedB, int targetSpeed);
void Quailbon_DecideAttackRange(struct Actor *self, struct QuailbonData *data);
uint32_t Quailbon_HeadTowardCell(struct Actor *self, int cellX, int cellZ);
unsigned int Quailbon_TargetPlayer(struct Actor *self);
void SpawnGunTurretPartEffect(struct Actor *self, int effectVariant, PaddedShortVector *partSpot);
extern int16_t g_bonneDracheAimAngles[8];
extern CollisionShape g_bonneDracheCollisionShape;
extern uint8_t g_bonneDracheFlybyBurstLengths[16];
extern void (*g_bonneDracheSaulKadaStates[])(struct Model *);
#define BONNE_TANK_TURRET_AT_LIMIT 0x1
extern uint8_t g_leopordoTurnSpeeds[16];
extern CollisionShape g_flutterTalkScenesCollisionShape;
extern int16_t g_ninoProtectedStructureHitCapsules[7][8];
extern void (*g_ninoProtectedStructureStates[])(struct Model *);
extern int16_t g_gunTurretRiseEffectSpots[4][4];
extern void (*g_ninoDefenseGunStates[])(struct Actor *);
extern int16_t g_parabolaGunBlastX[8];
#define QUAILBON_NO_LOCK_ON 0x80
extern int16_t g_skovorodExplosionSpread[16];
#define GUN_TURRET_DATA(e) ((GunTurretData *)&(e)->data)
extern uint8_t g_bonneDracheBurstLengths[16];
extern uint8_t g_bonneDracheBurstPauses[16];
extern uint8_t g_glydeDracheDropDelays[16];
extern Handler g_pokteQuizTrioMayorsHomeStates[3];
extern void (*g_glydeTochkaStates[])(Actor *);
extern void (*g_machineGunCannonStates[])(Actor *self, struct MachineGunCannonData *data);
extern uint32_t g_servbotMoleVoices[8];
extern CollisionShape g_zimmermanCollisionShape;
extern PilotSetup g_zimmermanPilotSetups[];
extern CollisionShape g_bonneDracheSulphurBottomSceneCollisionShape;
extern ActorFunc g_glydeTankStates[];
extern void (*g_leopordoStates[])(Actor *);
extern ActorFunc g_matrixBatteryStates[];
extern ActorFunc g_quailbonStates[];
extern void (*g_quailbonActions[])(Actor *self, struct QuailbonData *data);
extern PaddedShortVector g_matrixBatterySmokePoints[3];
#define TANK_TOP_SPEED_CLIMBING 0x08
#define TANK_TOP_SPEED_DESCENDING 0x10
#define QUAILBON_HOLD_ANIMATION 0x08
#define QUAILBON_NO_BODY_HIT 0x01
void SulphurBottomShip_SpawnSmokePuffRandomly(Actor *self);
int MatrixBattery_FireShell(Actor *self, EntityPosition *muzzle, ShortVector *velocity, int kind);
#define MATRIX_BATTERY_GAUGE_COLOR 0x80FF20
uint32_t Quailbon_CheckAdjacentCells(Actor *self);
void Leopordo_TurnToPlayerAfterDelay(struct Actor *self);
uint32_t Leopordo_CanSeePlayer(struct Actor *self, int distanceToPlayer);
void NinoDefenseGun_TurnAimToward(void *self, int targetAngle, int maxStep);
void SetGlydeTochkaScale(struct Actor *self);
uint32_t Quailbon_IsAlignedToGrid(struct Actor *self);
void Quailbon_MoveToPatrolCell(struct Actor *self);
uint8_t *GlydeDrache_SpawnBirdbot(Model *self, int variant, int angle, uint32_t stageFlag);
void GlydesAirship_SpawnImpactAndShake(Actor *self, short *spot);
uint8_t *FireLeopordoShotAtPlayer(Actor *self, short pitchBias);
SceneObject *Leopordo_LobShotAtPlayer(Actor *self, int mode);
uint8_t *GlydeDrache_FireStraightBulletAtPlayer(Model *self, int side, int maxAim);

#include "game_globals.h"
#endif
