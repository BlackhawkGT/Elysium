#ifndef MML2_SCENE_OBJECTS_H
#define MML2_SCENE_OBJECTS_H

#include "entity.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "hit_record.h"

typedef struct SeraCirclingOrbData {
    uint16_t lifetime;
    uint16_t attack;
    int16_t glow;
    uint8_t _06[2];
    EntityRotation angles; /* pitch toward the target, heading around the orbit */
    uint8_t _0E[2];
    HitRecord hit;
    EntityBody *owner;
    uint8_t _1C[4];
} SeraCirclingOrbData;
typedef struct ShotHitData {
    HitRecord hit;
    int16_t timer;
    uint8_t _0A[0xa];
    signed char frame;
    uint8_t loopSound;
    uint8_t _16[0xa];
} ShotHitData;
typedef struct ExplodingShotData {
    uint16_t timer;
    uint16_t attack;
    int16_t fuse;
    uint8_t _06[2];
    int16_t shrink;
    uint8_t _0A[2];
    EntityRotation aim;
    uint8_t _12[2];
    HitRecord hit;
    EntityBody *owner;
} ExplodingShotData;
typedef struct BlitzkriegMissileData {
    union {
        HitRecord hit;
        struct {
            Actor *parent;
            HitRecord hit;
        } linked;
    } hitData;
    union {
        struct Model *linkedModel;
        int16_t timer;
    } linkedModelData;
    EntityRotation linkedRotation;
    int16_t linkedRotationPadding;
    uint16_t homingAge;
    uint16_t linkedSpawnValue;
    uint8_t reservedTail[4];
} BlitzkriegMissileData;
extern BlitzkriegMissileData *g_blitzkriegMissileLinkedData;
extern BlitzkriegMissileData *g_blitzkriegMissileData;

typedef struct WojigaironShotData {
    HitRecord hit;
    uint8_t _08[8];
    uint16_t unusedRandomWord;
    uint8_t unusedRandomByte;
    uint8_t textureScroll;
    uint8_t _14[4];
    int16_t _18;
    uint8_t _1A;
    uint8_t _1B;
    int16_t _1C;
    uint16_t timer;
} WojigaironShotData;

typedef struct DrillBonLaunchedArmData {
    HitRecord hit;
    struct EntityBody *owner;
    struct SceneObject *sidePieces[2];
    int16_t timer;
    uint8_t _16[2];
    int16_t speed;
    uint8_t flags;
    uint8_t unusedStartupByte;
    uint8_t hitFlags;
    signed char hitCooldown;
    uint8_t _1E[2];
} DrillBonLaunchedArmData;

typedef struct LobbedBombData {
    HitRecord hit;
    uint8_t _08[4];
    int16_t counter;
    int16_t muteExplosionSound;
    uint8_t _10[6];
    int16_t blinkTimer;
    int16_t quadSize;
    uint8_t unusedStartupByte;
    signed char shade;
    uint8_t _1C[4];
} LobbedBombData;

#define LOBBED_BOMB_DATA(e) ((LobbedBombData *)&(e)->data)

typedef struct MatrixBatteryShellData {
    HitRecord hit;
    uint16_t targetX;
    uint16_t targetZ;
#if POINTERS_ARE_8_BYTES
    uint8_t addressRoom[4]; /* for the parent address in SnowlbitShotData */
#endif
    uint16_t size;
    uint8_t frames;
    uint8_t _0F;
    uint8_t warningPlayed;
    uint8_t _11[0x0F];
} MatrixBatteryShellData;

typedef struct GasCloudData {
    HitRecord hit;
    int16_t age;
    uint8_t _0A[22];
} GasCloudData;

typedef struct GeetzWingShotData {
    HitRecord hit;
    int32_t lifetime;
    uint32_t attack;
    uint8_t _10[0x10];
} GeetzWingShotData;

typedef struct RushMammooBeamData {
    HitRecord hit;
    union {
        int16_t timer;
        uint8_t timerLow;
    } extra;
    uint16_t scale;
    union {
        uint32_t angles;
        struct {
            int16_t pitch;
            int16_t heading;
        } motion;
    } anglesData;
    uint8_t _10[2];
    int16_t unusedTurnWord;
    uint8_t pattern;
    uint8_t flags;
    uint8_t _16[0xa];
} RushMammooBeamData;

#define RUSH_MAMMOO_BEAM_DATA(e) ((RushMammooBeamData *)&(e)->data)

typedef struct RimblemenjiGelGlobData {
    HitRecord hit;
    int32_t timer;
    int32_t flags;
    uint8_t _10[0x10];
} RimblemenjiGelGlobData;

typedef struct StripData {
    int16_t headX;
    int16_t headY;
    int16_t headZ;
    int16_t _06;
    int32_t length;
    union {
        struct {
            uint8_t width;
            uint8_t _0D[0x13];
        } bytes;
        struct EntityBody *owner;
    } widthData;
} StripData;

#define RIMBLEMENJI_GEL_GLOB_DATA(e) ((RimblemenjiGelGlobData *)&(e)->data)

#define STRIP_DATA(e) ((StripData *)&(e)->data)

typedef struct BallShotData {
    uint8_t _00[4];
    HitRecord hit;
    int16_t size;
    int16_t timer;
    uint8_t _10;
    uint8_t frame;
    uint8_t _12[0xe];
} BallShotData;

typedef struct EnergyShotData {
    HitRecord hit;
    uint8_t _08[8];
    int16_t timer;
    uint8_t _12[2];
    int16_t spin;
    uint8_t _16[0xa];
} EnergyShotData;

typedef struct HomingShotData {
    uint16_t timer;
    uint16_t attack;
    EntityRotation angles;
    uint8_t _0A[2];
    HitRecord hit;
    EntityBody *owner;
    uint8_t _18[8];
} HomingShotData;

typedef struct SeraDashOrbData {
    uint16_t glow;
    uint16_t unusedStartupWord;
    HitRecord hit;
    EntityBody *owner;
    uint8_t _10[0x10];
} SeraDashOrbData;

typedef struct ExpandingBlastData {
    uint32_t hit;
    uint16_t hitX;
    uint16_t hitZ;
    uint8_t _08[8];
    union {
        uint32_t spawnSettings;
        EntityBody *owner;
    } spawnSettingsData;
    struct Unit *glow;
    uint16_t size;
    int16_t timer;
    uint8_t _1C[4];
} ExpandingBlastData;

#define EXPANDING_BLAST_DATA(e) ((ExpandingBlastData *)&(e)->data)

typedef struct KlaymoorProjectileData {
    struct Actor *parent;
    int16_t timer;
    int16_t turnLevel;
    HitRecord hit;
    int16_t bobHeight;
    uint8_t mode;
    uint8_t radius;
    int16_t goalX;
    int16_t goalZ;
    uint8_t signal;
    uint8_t waitSignal;
    uint8_t unusedTail[6];
} KlaymoorProjectileData;

#define KLAYMOOR_PROJECTILE_DATA(e) ((KlaymoorProjectileData *)&(e)->data)

/* Scene object 0x04 is the Fingerii's energy ball, a glowing ball with a trail. */
typedef struct FingeriiEnergyBallData {
    uint32_t tpageAndClut;
    int16_t fade; /* 0x20 at the start; the glow color scales with 0x20 - fade */
    uint8_t flags;
    signed char trailCount;
    uint32_t hit;
    int16_t hitX;
    int16_t hitZ;
    struct {
        signed char x, y, z; /* the ball's move that frame, negated */
        uint8_t frame;
    } trail[4]; /* newest first */
} FingeriiEnergyBallData;

#define FINGERII_ENERGY_BALL_DATA(e) ((FingeriiEnergyBallData *)&(e)->data)

/* FingeriiEnergyBallData.flags bits. */
#define FINGERII_ENERGY_BALL_NO_HIT_SPHERE 0x01
/* It touched something this frame and bursts into a ring. */
#define FINGERII_ENERGY_BALL_TOUCHED 0x02
/* It is inside a wall this frame and starts to fade. */
#define FINGERII_ENERGY_BALL_HIT_WALL 0x04
/* The update removes it right after this step. */
#define FINGERII_ENERGY_BALL_DONE 0x80

typedef struct BolaShotData {
    HitRecord hit;
    union {
        uint32_t savedVelocityX;
        struct {
            uint16_t _08;
            int16_t heading;
        } headingData;
        EntityFacing savedFacing;
    } savedVelocityXData;
    uint8_t _10[0x10];
} BolaShotData;

typedef struct GalgalfummiBubbleData {
    HitRecord hit;
    uint32_t flags;
    int16_t timer;
    int16_t frame;
    int32_t distance;
    int16_t heading;
    int16_t pitch;
    int16_t speed;
    uint8_t spin;
    uint8_t _1B[5];
} GalgalfummiBubbleData;

typedef struct BazookaRocketData {
    HitRecord hit;
    uint8_t lifetime;
    uint8_t frame;
    uint8_t _0A[0x16];
} BazookaRocketData;

#define BAZOOKA_ROCKET_DATA(e) ((BazookaRocketData *)&(e)->data)

#define BOLA_SHOT_DATA(e) ((BolaShotData *)&(e)->data)

#define DRILL_BON_LAUNCHED_ARM_DATA(e) ((DrillBonLaunchedArmData *)&(e)->data)

typedef struct HoverGustaffLockOnData {
    struct EntityBody *owner;
    HitRecord hit;
    uint8_t _0C[4];
    int16_t goalHeading;
    int16_t goalPitch;
    uint16_t timer;
    uint8_t _16;
    uint8_t frame;
    uint8_t _18[8];
} HoverGustaffLockOnData;

#define ENERGY_SHOT_DATA(e) ((EnergyShotData *)&(e)->data)

#define HOVER_GUSTAFF_LOCK_ON_DATA(e) ((HoverGustaffLockOnData *)&(e)->data)

#define MATRIX_BATTERY_SHELL_DATA(e) ((MatrixBatteryShellData *)&(e)->data)

typedef struct RollingBombData {
    struct EntityBody *owner;
    HitRecord hit;
    uint16_t soundTimer;
    uint8_t _0E[0x12];
} RollingBombData;

#define ROLLING_BOMB_DATA(e) ((RollingBombData *)&(e)->data)

typedef struct SeraChildRingData {
    int16_t count;
    uint16_t unused;
    HitRecord collision;
    EntityBody *owner;
    struct SceneObject *children[24];
} SeraChildRingData;

typedef struct SegmentTrailData {
    uint8_t _00[0x10];
    union {
        int32_t distance;
        struct {
            uint8_t _00[3];
            uint8_t scroll;
        } scrolling;
    } distanceData;
    uint8_t _14[4];
    int16_t quadSize;
    uint8_t count;
    uint8_t trailScroll;
    int16_t trailLength;
    uint8_t _1E[2];
} SegmentTrailData;

#define SEGMENT_TRAIL_DATA(e) ((SegmentTrailData *)&(e)->data)

typedef struct HomingOrbData {
    HitRecord hit;
    int32_t distance;
    int16_t timer;
    int16_t frame;
#if POINTERS_ARE_8_BYTES
    uint8_t addressRoom[4]; /* for the owner address in HoverGustaffLockOnData */
#endif
    int16_t heading;
    int16_t pitch;
    uint16_t speed;
    int16_t wave;
    uint16_t fade;
    uint8_t spin;
    signed char waveStep;
    signed char brightness;
    uint8_t flags;
    uint8_t _1E[2];
} HomingOrbData;
/* HomingOrbData.flags bit: the orb turns toward the player (Wojigairon's orb, once its timer is below 370). */
#define HOMING_ORB_STEERING 0x01
#define HOMING_ORB_DATA(e) ((HomingOrbData *)&(e)->data)

typedef struct FlameData {
    HitRecord hit;
    uint8_t _08[4];
    int16_t lifetime;
    int16_t fade;
    int16_t size;
    int16_t frame;
    uint8_t frameStep;
    uint8_t _15[0xb];
} FlameData;
#define FLAME_DATA(e) ((FlameData *)&(e)->data)

#define SHOT_HIT_DATA(e) ((ShotHitData *)&(e)->data)

#endif
