#ifndef MML2_BIRDBOT_H
#define MML2_BIRDBOT_H

#include "scalar_types.h"
#include "hit_record.h"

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

typedef struct GlydesBaseEnemyData {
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
} GlydesBaseEnemyData;

#define GLYDES_BASE_ENEMY_DATA(e) ((GlydesBaseEnemyData *)&(e)->data)
/* GlydesBaseEnemyData.status bit. */
#define GLYDES_BASE_ENEMY_IGNORES_HITS 0x20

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

extern ReturnSpot g_glydesBaseEnemyReturnSpots[6];
int GlydesBaseEnemy_TakeDamage(struct Actor *self);

/* A Birdbot pilot to spawn: its spawn settings, the first of its stage flags and its spot. */
typedef struct PilotSetup {
    uint8_t spawnSetting, spawnSetting2;
    uint16_t stageFlag;
    short x, z;
} PilotSetup;

#endif
