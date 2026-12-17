#ifndef MML2_MODELS_MISC_H
#define MML2_MODELS_MISC_H

#include "entity.h"
#include "scalar_types.h"
#include "hit_record.h"

typedef struct GlydeBombData {
    HitRecord hit;
    uint8_t status;
    uint8_t flags;
    int16_t fuse;
    uint8_t landed;
    uint8_t _0D[3];
} GlydeBombData;

typedef struct RotatingIceBladesData {
    struct Model *hub;
    uint8_t activeBlades;
    uint8_t _05[3];
    HitRecord hit;
} RotatingIceBladesData;

typedef struct SwingingDoorData {
    int16_t openAngle;
    int16_t closedHeading;
    uint8_t _04[0xc];
} SwingingDoorData;
#define GLYDE_BOMB_DATA(e) ((GlydeBombData *)&(e)->data)
/* GlydeBombData.flags bits. */
#define GLYDE_BOMB_BOUNCES 0x01
/* Thrown by the player: its sphere hurts enemies instead of the player. */
#define GLYDE_BOMB_THROWN 0x02
#define GLYDE_BOMB_NO_HIT_SPHERE 0x04
/* Held by the player: its explosion also hits the player. */
#define GLYDE_BOMB_CARRIED 0x08
#define ROTATING_ICE_BLADES_DATA(e) ((RotatingIceBladesData *)&(e)->data)
#define SWINGING_DOOR_DATA(e) ((SwingingDoorData *)&(e)->data)

typedef struct DroppedPickupData {
    uint16_t spinAngle;
    uint16_t height;
    uint16_t unusedStartupWord;
    uint8_t _06[2];
    uint16_t bobOffset;
    signed char colorIndex;
    signed char riseSpeed;
    uint16_t lifetime;
    uint16_t bobPhase;
} DroppedPickupData;

typedef struct MuttiData {
    HitRecord hit;
    uint8_t frame;
    uint8_t flags;
    uint8_t battlePhase;
    uint8_t hitCooldown;
    uint8_t mode;
    uint8_t fireTimer;
    uint8_t smokeModels[2];
} MuttiData;
/* MuttiData.flags bit, set for one update when it rams: a heavy hit sphere at its front and a screen shake. */
#define MUTTI_RAM_IMPACT 0x01

typedef struct CalincaTrainData {
    uint8_t signal;
    signed char timer;
    uint8_t flags;
    uint8_t _03[0xd];
} CalincaTrainData;

typedef struct MiitanData {
    HitRecord hit;
    int16_t baseHeight;
    union {
        int16_t timer;
        uint8_t timerLow;
    } extra;
    uint8_t childUnitIds[2];
    uint8_t flags;
    uint8_t bobPhase;
} MiitanData;

typedef struct SparkleCountData {
    int16_t timeLeft;
    uint16_t count;
    union {
        uint16_t nextSpark;
        uint32_t _04;
    } nextSparkData;
    uint8_t _08[8];
} SparkleCountData;

typedef struct TorpedoSmokeTrailWork {
    uint8_t nextPuff;
    uint8_t reservedCursor[7];
    int16_t x[8];
    int16_t y[8];
    int16_t z[8];
    signed char frame[8];
    uint8_t active[8];
    struct EntityBody *owner;
    uint8_t heading[8];
    uint8_t reservedTail[4];
} TorpedoSmokeTrailWork;

typedef struct FlyingSmokeData {
    struct EntityBody *owner;
    uint16_t rise;
    uint16_t puffTimer;
    uint16_t timer;
    uint8_t drift;
    uint8_t _0B[5];
} FlyingSmokeData;

#define CALINCA_TRAIN_DATA(e) ((CalincaTrainData *)&(e)->data)

typedef struct EffectModelData {
    union {
        int32_t rimblemenjiTarget;
        int16_t timer;
        uint16_t beamLength;
        struct {
            int16_t targetX;
            int16_t targetY;
        } rimblemenjiCore;
        struct {
            uint16_t timeLeft;
            uint16_t spin;
            int16_t size;
            uint16_t frame;
            uint16_t _08;
            uint16_t _0A;
        } shell;
        struct {
            uint8_t _00[4];
            uint8_t timer4;
        } timing;
        struct {
            uint8_t _00[4];
            uint32_t spawnSettings;
        } spawning;
        struct {
            uint8_t _00[8];
            signed char fadeLevel;
        } fade;
        struct {
            uint8_t _00[8];
            uint16_t pointZ;
            uint16_t pointRandom;
            uint8_t trailHead;
            uint8_t trailTail;
            uint16_t _0E;
        } trail;
    } extra;
} EffectModelData;

#define EFFECT_MODEL_DATA(e) ((EffectModelData *)&(e)->data)

typedef struct ModelHitData {
    HitRecord hit;
    uint8_t _08[8];
} ModelHitData;

#define MODEL_HIT_DATA(e) ((ModelHitData *)&(e)->data)

typedef struct CrateData {
    HitRecord hit;
    union {
        uint32_t spinWord;
        struct {
            uint16_t spin;
            uint16_t _0A;
        } halves;
    } spinWordData;
    uint8_t _0C[4];
} CrateData;

typedef struct DebrisChunkData {
    HitRecord hit;
    int16_t heading;
    uint8_t _0A[6];
} DebrisChunkData;

typedef struct RaceHourglassData {
    int16_t drop;
    int16_t size;
    uint32_t baseY;
    uint8_t _08[8];
} RaceHourglassData;

#define CRATE_DATA(e) ((CrateData *)&(e)->data)
/* Crate bits in travelHeadingData.collisionMode. */
#define CRATE_CHECK_COLLISION 0x10
#define CRATE_SOLID_BODY 0x20

#define DEBRIS_CHUNK_DATA(e) ((DebrisChunkData *)&(e)->data)

#define MUTTI_DATA(e) ((MuttiData *)&(e)->data)

#define RACE_HOURGLASS_DATA(e) ((RaceHourglassData *)&(e)->data)

#define TORPEDO_SMOKE_TRAIL(e) ((TorpedoSmokeTrailWork *)&(e)->matrix)

typedef struct AppleData {
    HitRecord hit;
    uint8_t flags;
    uint8_t _09[7];
} AppleData;

#define FLYING_SMOKE_DATA(e) ((FlyingSmokeData *)&(e)->data)

typedef struct GemeinschaftEnergyBallData {
    HitRecord hit;
    uint32_t colorCode;
    int16_t size;
    int16_t ringAngle;
} GemeinschaftEnergyBallData;

#define GEMEINSCHAFT_ENERGY_BALL_DATA(e) ((GemeinschaftEnergyBallData *)&(e)->data)

typedef struct SlidingStonePillarData {
    HitRecord hit;
    int16_t tilt;
    int16_t lift;
    uint8_t started;
    signed char timer;
    uint8_t _0E[2];
} SlidingStonePillarData;

#define SLIDING_STONE_PILLAR_DATA(e) ((SlidingStonePillarData *)&(e)->data)

typedef struct RisingSmokePuff {
    int16_t x;
    int16_t y;
    int16_t z;
    int16_t t;
} RisingSmokePuff;

typedef struct RisingSmokeWork {
    RisingSmokePuff points[14];
    signed char sway[14][2];
} RisingSmokeWork;

typedef struct SmallAmistalData {
    uint32_t hit;
    uint16_t hitX;
    uint16_t hitZ;
    int16_t timer;
    int16_t height;
    uint8_t _0C[4];
} SmallAmistalData;

typedef struct TwoHitData {
    HitRecord hit;
    HitRecord secondHit;
} TwoHitData;

#define MIITAN_DATA(e) ((MiitanData *)&(e)->data)
/* Not yet in view or range of the player; it cannot be locked on until then. */
#define MIITAN_UNSEEN 0x80
/* Set by a hit; it then turns to the player and gives chase. */
#define MIITAN_WAS_HIT 0x01

typedef struct FlameJetData {
    HitRecord hit;
    int16_t timer;
    int16_t fade;
    int16_t size;
    int16_t textureU;
} FlameJetData;

typedef struct SpinningBladeTrapData {
    uint32_t hit;
    uint16_t hitX;
    uint16_t hitZ;
    uint16_t startX;
    uint16_t startZ;
    int16_t endX;
    int16_t endZ;
} SpinningBladeTrapData;

#define FLAME_JET_DATA(e) ((FlameJetData *)&(e)->data)

#define SPINNING_BLADE_TRAP_DATA(e) ((SpinningBladeTrapData *)&(e)->data)

typedef struct BreakableFloorData {
    uint32_t hit;
    union {
        uint32_t hitXZ;
        struct {
            uint16_t hitX;
            int16_t hitZ;
        } coordinates;
    } hitXZData;
    uint32_t signal;
    uint32_t unusedBreakWord;
} BreakableFloorData;

typedef struct MissileLauncherData {
    struct GlydeMissileWave *wave;
    int16_t waveTimer;
    uint8_t shotsLeft;
    uint8_t nextVariant;
    uint8_t unusedTail[8];
} MissileLauncherData;

#define BREAKABLE_FLOOR_DATA(e) ((BreakableFloorData *)&(e)->data)
#define APPLE_DATA(e) ((AppleData *)&(e)->data)
#define APPLE_THROWN 0x10

typedef struct StalactiteData {
    HitRecord hit;
    int16_t timer;
    int16_t heading;
    uint8_t shakesLeft;
    signed char damageTaken;
    uint8_t flags;
    uint8_t _0F;
} StalactiteData;

#define STALACTITE_DATA(e) ((StalactiteData *)&(e)->data)

typedef struct SkovorodData {
    HitRecord hit;
    uint8_t timer;
    uint8_t hitCooldown;
    uint8_t mode;
    uint8_t defeated;
    uint8_t spawnedModels[4];
} SkovorodData;

#define SKOVOROD_DATA(e) ((SkovorodData *)&(e)->data)

typedef struct RocketExhaustData {
    Actor *owner;
    uint16_t scaleY;
    uint16_t puffTimer;
    int16_t partMask;
    uint8_t setting;
    uint8_t _0B[5];
} RocketExhaustData;

typedef struct RocketExhaustPuff {
    int16_t x, y, z, t;
} RocketExhaustPuff;

typedef struct RocketExhaustWork {
    RocketExhaustPuff points[18];
    signed char brightness[18];
    int16_t initialScaleY;
    uint8_t flags;
    uint8_t nextFade;
} RocketExhaustWork;

#define ROCKET_EXHAUST_DATA(e) ((RocketExhaustData *)&(e)->data)
#define ROCKET_EXHAUST_WORK(e) ((RocketExhaustWork *)&(e)->position)

typedef struct GroundShockwaveData {
    union {
        uint32_t hit;
        int16_t timeLeft;
    } hitData;
    union {
#if !POINTERS_ARE_8_BYTES
        uint8_t *texture;
#endif
        struct {
            int16_t x;
            int16_t z;
        } position;
    } textureData;
    uint8_t _08[8];
} GroundShockwaveData;

#define GROUND_SHOCKWAVE_DATA(e) ((GroundShockwaveData *)&(e)->data)

typedef struct SlidingDoorData {
    int16_t targetX;
    int16_t targetZ;
    uint8_t _04[0xC];
} SlidingDoorData;

#define SLIDING_DOOR_DATA(e) ((SlidingDoorData *)&(e)->data)

#endif
