#ifndef MML2_CHARACTER_FUNCTIONS_H
#define MML2_CHARACTER_FUNCTIONS_H

#include "collision_shape.h"
#include "face_animation.h"
#include "handler_tables.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"

struct Actor;
struct CollisionShape;
struct BirdbotData;
struct EventScene;
struct TownspersonData;
struct ServbotData;

int Birdbot_CheckTargetInRange(struct Actor *self, struct EntityPosition *target, int *angleOut, int *distanceOut);
void Birdbot_GetTargetPosition(struct Actor *self, struct EntityPosition *target);
void Birdbot_ReactToAreaSignal(struct Actor *self, struct BirdbotData *data, int playerAngle, int playerDistance);
unsigned int Birdbot_WaitForAnimationEnd(struct Actor *self);
void BirdbotPilot_BlinkPartsDuringCue(struct Actor *self, struct BirdbotData *data, int startTime, int endTime);
void BirdbotPilot_GlydesBaseA_BlinkPartsDuringCue(struct Actor *self, struct BirdbotData *data, int startTime, int endTime);
void Birdbot_ShowFirstBlinkPart(struct Actor *self, struct BirdbotData *data);
void Birdbot_GlydesBaseA_BlinkTwiceAndAnimateOnSignal(struct Actor *self);
void Bluecher_SceneAnimation12To14(struct Actor *self);
void Servbot_Thrower_Init(struct Actor *self);
void Servbot_BounceThenDisappear(struct Actor *self);
void Roll_TurnHeadToward(struct Actor *self, int *target, int hasTarget);
void BirdbotPilot_ShowSecondBlinkPart(struct Actor *self, struct BirdbotData *data);
void Teisel_SceneAnimation9To11(struct Actor *self);

void Servbot_Animate(struct Actor *self);
void Servbot_CheckFacingNearby(struct Actor *self, struct ServbotData *data);
void Servbot_PickRandomTurn(struct Actor *self);
void Townsperson_TurnHeadTowardPoint(struct Actor *self, struct TownspersonData *data, short *point);
void Townsperson_TiltTowardTargetHeight(struct Actor *self, struct TownspersonData *data, short *target);

void Birdbot_GlydesBaseA_Run(struct Actor *self);
uint32_t Birdbot_NinoRoofScene_CollideWithMap(struct Actor *self);
void CheckFacingNearbyTarget(struct Actor *self, struct TownspersonData *data);
void PickRandomRouteTurn(struct Actor *self);

extern struct CollisionShape g_townspersonKitoWalkCollisionShape;
extern ActorFunc g_johnnyDefensePlatformStates[3];
extern int32_t g_servbotEyeFrames[16];
extern CollisionShape g_servbotCalincaTundraCollisionShape;

extern CollisionShape g_appoAndDahEvent1ECollisionShape;

extern CollisionShape g_birdbotCalincaTundraCollisionShape;
extern CollisionCylinder g_birdbotCalincaTundraExtraShapes[1];

extern CollisionShape g_servbotShooterCollisionShape;
extern CollisionCylinder g_servbotShooterExtraCollisionShapes[1];
extern FaceCue g_teiselEndingEyeCues[2];
extern FaceCue g_teiselEndingTalkMouthCues[5];
extern CollisionShape g_dataAndGlydeCollisionShape;
extern signed char g_servbotFallWaitTimes[16];
extern CollisionShape g_townspersonYosyonkeCollisionShape;
extern CollisionCylinder g_townspersonYosyonkeExtraCollisionShapes[1];

extern ActorFunc g_birdbotVariant3States[3];

extern FaceAnimation g_glydeFlyingShipDockEyeAnimations[2];
extern FaceAnimation g_glydeFlyingShipDockMouthAnimations[3];

extern CollisionShape g_birdbotNinoRoofVariant1CollisionShape;
extern CollisionCylinder g_birdbotNinoRoofVariant1ExtraCollisionShapes[1];
extern ActorFunc g_rollNinoRoofStates[3];
extern CollisionShape g_bluecherAfterGeetzBattleCollisionShape;
extern FaceAnimation g_bluecherInitWithDualMotionEyeAnimations[2];
extern FaceAnimation g_bluecherInitWithDualMotionMouthAnimations[1];
extern CollisionShape g_birdbotBesideParentCollisionShape;
extern CollisionCylinder g_birdbotBesideParentExtraCollisionShapes[1];
extern CollisionShape g_birdbotVariant3CollisionShape;
extern ActorFunc g_townspersonNinoHangarStates[];
extern Handler g_rollStates[2];
extern uint8_t g_servbotIdleLookModes[8];
extern uint16_t g_servbotIdleLookTimes[8];
extern uint16_t g_servbotIdleHeadTurns[4];
extern ActorFunc g_birdbotVariant1States[5];
extern int32_t g_servbotCrySounds[4];
extern ActorFunc g_servbotCalincaTundraVariant1States[3];
extern ActorFunc g_townspersonWalkPhases[5];

uint32_t Birdbot_FlyUntilWallHit(struct Actor *self, uint32_t heading);

void Data_Ending_RunStep(struct Actor *self, void *scene);
extern FaceAnimation g_dataEndingEyeAnimations[3];

int Servbot_Kimotoma_ApplyDamage(struct Actor *self);
void Servbot_Kimotoma_ReplaceWithNewActor(struct Actor *self);
void PlayDataIdleSound(struct Actor *self);

unsigned int AppoAndDah_ApplyDamage(struct Actor *self);
unsigned int AppoAndDah_FrontOfBase_MoveWithCollision(struct Actor *self);
unsigned int BirdbotPilot_MoveWithCollision(struct Actor *self);
void Birdbot_DieAndSpawnPilot(struct Actor *self);
int Birdbot_TakeDamage(struct Actor *self);

void Servbot_Shooter_LobShotsAtPlayer(Actor *self);

extern ActorFunc g_kimotomaHostageStates[2];
void Birdbot_Variant3_TurnAround(struct Actor *self);
void Birdbot_Variant3_HoldLinkedEntity(struct Actor *self);
void Servbot_CalincaTundra_Variant1_RunStep(Actor *self);
void Townsperson_InitMotion(Actor *self);
uint32_t Roll_CalincaTundra_TakeHit(struct Actor *self);
uint32_t Roll_MoveWithCollision(struct Actor *self, uint16_t *collisionOut, uint16_t *wallAngleOut);
void Yuna_PickMotionTracks(struct Actor *self, FaceCue *primaryKeys, FaceCue *secondaryKeys);

#endif
