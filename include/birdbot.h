#ifndef MML2_BIRDBOT_H
#define MML2_BIRDBOT_H

#include "collision_shape.h"
#include "entity.h"
#include "event_scene.h"
#include "handler_tables.h"
#include "hit_record.h"
#include "scalar_types.h"
#include "state_tables.h"

typedef struct BirdbotData {
    union {
        HitRecord hit;
        struct {
            int16_t *nextTurn;
            int16_t *turns; /* heading steps, ending in 0, where the hops start again */
        } route;
        struct {
            uint8_t pad[6];
            uint16_t startFrame;
        } animation;
    } hitData;
    union {
        uint8_t partToggle;
        uint8_t sceneAnimationFrame;
    } partToggleData;
    uint8_t sceneTimer;
    uint8_t _0A[6];
    union {
        int16_t heading;
        uint16_t nearbyLink;
    } headingData;
    uint8_t moveFlags;
    uint8_t timer;
    uint8_t nextAction;
    uint8_t contact;
    signed char areaSignal;
    uint8_t turnSteps;
    union {
        struct {
            uint8_t hitReaction;
            uint8_t pilotSetting;
        } reaction;
        uint16_t homeHeading;
        int16_t startDelay;
        int16_t sceneTrailPhase;
    } hitReactionData;
    union {
        int16_t floorHeight;
        struct {
            uint8_t pilotHitReaction;
            uint8_t sceneTrailTicks;
        } pilot;
    } floorHeightData;
    union {
        struct Model *heldModel;
        struct {
            uint8_t damageTaken;
            uint8_t partSet;
            uint8_t swayAngle;
        } damage;
    } heldModelData;
} BirdbotData;

#define BIRDBOT_CONTACT_BOUNCE 0x02
#define BIRDBOT_CONTACT_BUMPED 0x10
#define BIRDBOT_DATA(e) ((BirdbotData *)&(e)->data)
#define BIRDBOT_KNOCKED_OVER 0x04
#define BIRDBOT_STAYS_OFF_SCREEN 0x40
#define BIRDBOT_NO_LOCK_ON 0x80

/* The dashing Birdbots' view of BirdbotData. They turn away from the point where their last hit landed. */
typedef struct BirdbotDashData {
    uint8_t _00[8];
    int16_t hitPoint[4];
    uint8_t _10[offsetof(BirdbotData, moveFlags) - 0x10];
    uint8_t moveFlags;
    uint8_t timer;
    uint8_t _14[4];
    uint8_t hitReaction;
    uint8_t _19[7];
} BirdbotDashData;

typedef struct BirdbotVariant3Data {
    uint32_t hit;
    uint8_t _04[0xc];
    struct Model *heldEntity;
#if POINTERS_ARE_8_BYTES
    uint8_t addressRoom[4]; /* BirdbotData's turn list moves its later members 8 bytes on */
#endif
    uint8_t status;
    uint8_t timer;
    int16_t goal;
    int16_t homeHeading;
    signed char hitsLeft;
    signed char turnsLeft;
    uint8_t _1C[4];
} BirdbotVariant3Data;

#define BIRDBOT_VARIANT3_DATA(e) ((BirdbotVariant3Data *)&(e)->data)
/* BirdbotVariant3Data.status bit. */
#define BIRDBOT_VARIANT3_IGNORES_HITS 0x20

typedef struct BirdbotBobbingData {
    int16_t height;
    int16_t count;
    uint16_t angle;
} BirdbotBobbingData;

#define BIRDBOT_BOBBING_DATA(e) ((BirdbotBobbingData *)&(e)->data)

#define BIRDBOT_CONTACT_WALL 0x01
#define BIRDBOT_INVULNERABLE 0x20

typedef struct ReturnSpot {
    uint16_t x;
    uint16_t z;
    uint16_t heading;
} ReturnSpot;

extern ReturnSpot g_birdbotVariant3ReturnSpots[6];
int Birdbot_Variant3_TakeDamage(struct Actor *self);

/* A Birdbot pilot to spawn: its spawn settings, the first of its stage flags and its spot. */
typedef struct PilotSetup {
    uint8_t spawnSetting, spawnSetting2;
    uint16_t stageFlag;
    short x, z;
} PilotSetup;

void Birdbot_Setup(Actor *self);
void Birdbot_Animate(Actor *self);
extern CollisionShape g_birdbotCollisionShape;

extern uint16_t g_birdbotPilotBlinkParts[];

void Birdbot_StartAttackForRange(Actor *self, int inRange);
void BirdbotPilot_TogglePartPair(Actor *self, BirdbotData *data);
void ToggleBirdbotPartPair(Actor *self, BirdbotData *data);
int PlaceNextToParentModel(Actor *self, unsigned int reach, int angle);

extern CollisionShape g_birdbotDefensePlatformCCollisionShape;
extern uint8_t g_birdbotDefensePlatformCModels[8];
extern uint8_t g_birdbotDefensePlatformCAnimations[8];
void Birdbot_DefensePlatformC_RunVariant(Actor *self);

extern ActorFunc g_birdbotFlyingShipDockSceneStates[2];
extern uint8_t g_birdbotFlyingShipDockSceneModels[8];
extern uint8_t g_birdbotFlyingShipDockSceneAnimations[8];
extern CollisionShape g_birdbotFlyingShipDockSceneCollisionShape;
void Birdbot_ShowSecondBlinkPart(Actor *self, BirdbotData *data);
void Birdbot_FlyingShipDockScene_Run(Actor *self);

extern uint8_t g_birdbotGlydesBaseBModels[4];
extern uint8_t g_birdbotGlydesBaseBAnimations[4];
extern CollisionShape g_birdbotGlydesBaseBCollisionShape;
extern ActorFunc g_birdbotGlydesBaseBStates[2];
void Birdbot_GlydesBaseB_Run(Actor *self);

void SpawnUnitsAtModelPart(Actor *self);

extern uint8_t g_birdbotCryDelays[64];
extern uint8_t g_birdbotVariant1CryDelays[64];
void BirdbotPilot_FallAfterThrow(Actor *self);

extern uint8_t g_birdbotCalincaTundraCryDelays[64];

extern Handler g_birdbotNinoRoofSceneVariant0Cues[4];

extern ActorFunc g_birdbotPilotSteps[];
uint32_t BirdbotPilot_CheckHit(Actor *self);

extern CollisionShape g_birdbotNinoRoofSceneVariant2CollisionShape;
extern uint8_t g_birdbotNinoRoofSceneVariant2Models[8];
extern uint8_t g_birdbotNinoRoofSceneVariant2Animations[8];
void Birdbot_NinoRoofScene_Variant2_Run(Actor *self);

extern ActorFunc g_birdbotNinoRoofVariant1Steps[7];
int Birdbot_NinoRoof_TakeDamage(Actor *self);
void Birdbot_NinoRoof_DieAndSpawnPilot(Actor *self);
uint32_t Birdbot_NinoRoof_MoveWithCollision(Actor *self);
void Birdbot_NinoRoofScene_Variant3_Run(Actor *self);
void Birdbot_Stage1802_NinoRoofScene_Variant3_Run(Actor *self);

extern CollisionShape g_birdbotVariant0CollisionShape;
extern CollisionCylinder g_birdbotExtraShapes[1];

extern CollisionShape g_birdbotTrainScenesCollisionShape;
extern ActorDataSceneFunc g_birdbotTrainScenesActions[3];
extern ActorDataSceneFunc g_birdbotTrainScenesStates[2];

void Birdbot_TrainScenes_RunAction(Actor *self, void *data, EventScene *scene);

extern ActorFunc g_birdbotVariant0States[];
extern ActorFunc g_birdbotVariant3Steps[];
extern ActorFunc g_birdbotNinoRoofVariant1States[];

void Birdbot_NinoRoof_InitVariant1(Actor *self);
void Birdbot_NinoRoof_Variant1_RunStep(Actor *self);
void Birdbot_CalincaTundra_RunStep(Actor *self);

#endif
