#ifndef MML2_MODELS_PROPS_H
#define MML2_MODELS_PROPS_H

#include "entity.h"
#include "scalar_types.h"
#include "hit_record.h"

typedef struct GlydeMissileData {
    HitRecord hit;
    uint8_t _08;
    uint8_t status;
    int16_t flightTime;
    int16_t timer;
    uint8_t target;
    uint8_t trail;
} GlydeMissileData;

typedef struct PropData {
    HitRecord hit;
    union {
        struct {
            uint8_t liftFlags;
            uint8_t dockFlags;
        } lift;
        int16_t propFlags;
    } liftFlagsData;
    union {
        int16_t riderHeight;
        int16_t timer;
    } riderHeightData;
    union {
        struct {
            uint8_t unit;
            uint8_t activated;
        } unit;
        int16_t heading;
    } unitData;
    union {
        int16_t kickHeading;
        int16_t soundTimer;
    } kickHeadingData;
} PropData;

typedef struct RubbleChunkData {
    HitRecord hit;
    uint8_t status;
    uint8_t flags;
    int16_t heading;
    int16_t timer;
    uint8_t stopped;
    uint8_t size;
} RubbleChunkData;
/* RubbleChunkData.status bit, set each frame it is carried: no shadow for that frame. */
#define RUBBLE_CHUNK_CARRIED 0x01

typedef struct RuinsKeyData {
    union {
        HitRecord collision;
        /* The key in Variant1's scene */
        struct {
            Model *sceneHolder; /* The entity whose part 3 it hangs from until cue time 0x50 */
            uint16_t sceneTimer;
            uint16_t unused;
        } scene;
    } activity;
    EntityHeader *holder;
    int16_t timer;
    uint8_t _0E[2];
} RuinsKeyData;

typedef struct SpinningPlatformData {
    HitRecord hit;
    union {
        struct {
            uint8_t flags;
            uint8_t signal;
            uint8_t linkedModel;
            uint8_t unusedMoveByte;
        } bytes;
        struct {
            int16_t distance;
            int16_t lift;
        } distance;
    } flagData;
    union {
        struct {
            uint8_t mode;
            uint8_t speed;
            uint8_t rider;
        } bytes;
        struct {
            int16_t targetX;
            int16_t targetZ;
        } target;
    } modeData;
} SpinningPlatformData;

typedef struct ToyDuckData {
    HitRecord hit;
    int16_t nextHeading;
    int16_t heading;
    uint8_t status;
    signed char flags;
    signed char stopped;
    signed char hitCooldown;
} ToyDuckData;
#define SPINNING_PLATFORM_DATA(e) ((SpinningPlatformData *)&(e)->data)
/* SpinningPlatformData.flagData.bytes.flags bits: what the last map move ran into. */
#define SPINNING_PLATFORM_CONTACT_WALL 0x01
#define SPINNING_PLATFORM_CONTACT_OFF_MAP 0x08
#define SPINNING_PLATFORM_CONTACT_FLOOR 0x10
#define SPINNING_PLATFORM_CONTACT_CEILING 0x20
#define PROP_DATA(e) ((PropData *)&(e)->data)
#define RUBBLE_CHUNK_DATA(e) ((RubbleChunkData *)&(e)->data)
#define RUINS_KEY_DATA(e) ((RuinsKeyData *)&(e)->data)
#define TOY_DUCK_DATA(e) ((ToyDuckData *)&(e)->data)
#define TOY_DUCK_BOUNCES 0x40

typedef struct OtomarnData {
    SmallEntity *spawner;
    int16_t heading;
    int16_t turnHeading;
    HitRecord hit;
} OtomarnData;

#define OTOMARN_DATA(e) ((OtomarnData *)&(e)->data)

typedef struct OtomarnMotionData {
    uint32_t u0;
#if POINTERS_ARE_8_BYTES
    uint8_t addressRoom[4]; /* for the spawner address in OtomarnData */
#endif
    uint16_t heading, turnHeading;
} OtomarnMotionData;

typedef struct FlutterFlameFrame {
    uint32_t color;
    uint8_t u0;
    uint8_t v0;
    uint8_t u1;
    uint8_t v1;
    uint8_t unused;
    uint8_t nextFrame;
    uint8_t sizeStep;
    uint8_t phaseStep;
} FlutterFlameFrame;

typedef struct GanburiLimbData {
    struct Actor *body;
    signed char strikeTimer;
    uint8_t strikeFrames;
    uint8_t phaseTimer;
    signed char glowBrightness;
    HitRecord hit;
} GanburiLimbData;

#define GANBURI_LIMB_DATA(e) ((GanburiLimbData *)&(e)->data)

#endif
