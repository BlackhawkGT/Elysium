#ifndef MML2_UNITS_H
#define MML2_UNITS_H

#include "scalar_types.h"
#include "hit_record.h"

struct EntityBody;
struct Unit;

typedef struct BeamUnitData {
    struct EntityBody *endpoints[2];
} BeamUnitData;
#define BEAM_UNIT_DATA(e) ((BeamUnitData *)&(e)->data)

typedef struct ColorWaveUnitData {
    union {
        uint32_t colorCode;
        int16_t wave;
    } colorCodeData;
    int16_t size;
    uint8_t _06[0xa];
} ColorWaveUnitData;
#define COLOR_WAVE_UNIT_DATA(e) ((ColorWaveUnitData *)&(e)->data)

typedef struct FlutterSceneEffectData {
    HitRecord hit;
    uint16_t framesLeft;
    uint16_t size;
    uint8_t keyframeState[4];
} FlutterSceneEffectData;

typedef struct CounterUnitData {
    uint16_t timer;
    union {
        uint16_t value;
        struct {
            uint8_t frame;
            uint8_t step;
        } bytes;
    } valueData;
    int16_t angle;
    uint8_t _06[0xa];
} CounterUnitData;
#define COUNTER_UNIT_DATA(e) ((CounterUnitData *)&(e)->data)

typedef void (*CounterUnitFunc)(struct Unit *self, CounterUnitData *data);

typedef struct StreamUnitData {
    int16_t timer;
    signed char speed;
    uint8_t brightness;
    struct Model *streamModel;
    uint8_t _08[8];
} StreamUnitData;
#define STREAM_UNIT_DATA(e) ((StreamUnitData *)&(e)->data)

typedef void (*StreamUnitFunc)(struct Unit *self, StreamUnitData *data);

typedef struct CutsceneBattleEffectData {
    union {
        struct {
            int16_t age;
            int16_t lifetime;
#if POINTERS_ARE_8_BYTES
            uint8_t addressRoom[4]; /* the rest of follow.owner */
#endif
            int16_t heading;
            int16_t height;
            int16_t speed;
            int16_t rise;
        } fade;
        struct {
            struct EntityBody *owner;
            int16_t x;
            int16_t y;
            uint32_t colorCode;
            uint32_t sizeAngle;
        } follow;
        struct {
            uint8_t frameBase;
#if POINTERS_ARE_8_BYTES
            uint8_t _01[9];
#else
            uint8_t _01[5];
#endif
            signed char frame;
            signed char frameCount;
            uint8_t _08[4];
            uint16_t pointY;
            uint16_t pointZ;
        } frames;
    } kind;
} CutsceneBattleEffectData;
#define CUTSCENE_BATTLE_EFFECT_DATA(e) ((CutsceneBattleEffectData *)&(e)->data)

typedef struct RingAndPuffEffectData {
    uint8_t rotationX;
    uint8_t rotationY;
    uint8_t rotationZ;
    uint8_t spinSpeed;
    uint8_t lifetime;
    uint8_t growing;
    uint8_t size;
    uint8_t sizeStep;
    uint8_t red;
    uint8_t green;
    uint8_t blue;
    uint8_t innerScale;
    uint8_t blend;
    uint8_t orderYXZ;
    uint8_t currentSize;
    uint8_t age;
} RingAndPuffEffectData;

#define FLUTTER_SCENE_EFFECT_DATA(e) ((FlutterSceneEffectData *)&(e)->data)

typedef struct GlowDiskUnitData {
    int16_t timer;
    uint8_t _02[0xe];
} GlowDiskUnitData;
#define GLOW_DISK_UNIT_DATA(e) ((GlowDiskUnitData *)&(e)->data)

typedef struct FlashRaysUnitData {
    int32_t radius;
    int16_t timer;
    uint8_t _06[0xa];
} FlashRaysUnitData;
#define FLASH_RAYS_UNIT_DATA(e) ((FlashRaysUnitData *)&(e)->data)

typedef struct ScatterUnitData {
    int16_t age;
    int16_t halfWidth;
    int16_t height;
    int16_t spinY;
    int16_t spinZ;
    int16_t driftX;
    int16_t driftY;
    int16_t driftZ;
} ScatterUnitData;
#define SCATTER_UNIT_DATA(e) ((ScatterUnitData *)&(e)->data)

/* The spin angles are read as an SVECTOR; the velocity is added to the position >> 4. */
typedef struct MotionUnitData {
    int16_t spinX;
    int16_t spinY;
    uint8_t _04[4];
    int16_t velocityX;
    int16_t velocityY;
    int16_t velocityZ;
    uint8_t _0E[2];
} MotionUnitData;
#define MOTION_UNIT_DATA(e) ((MotionUnitData *)&(e)->data)

/* Unit kind 3 of the Yosyonke candle flame (a fading spark line). */
typedef struct SparkLineUnitData {
    signed char tailX; /* tail offset from the position */
    signed char tailY;
    signed char tailZ;
    uint8_t lifetime; /* frames */
    uint8_t red;      /* starting color, faded by the remaining frames */
    uint8_t green;
    uint8_t blue;
    uint8_t _07[9];
} SparkLineUnitData;
#define SPARK_LINE_UNIT_DATA(e) ((SparkLineUnitData *)&(e)->data)

/* The Manda Ruins swaying ribbon keeps the sway of its last 16 frames; its step is where the next one goes. */
typedef struct SwayingRibbonData {
    signed char sway[16];
} SwayingRibbonData;
#define SWAYING_RIBBON_DATA(e) ((SwayingRibbonData *)&(e)->data)

/* Sera's teleport beams, unit kind 2 of the Elysium light. */
typedef struct SeraTeleportLightData {
    int timer;   /* frames since the state began */
    int length;  /* grows by 0x40 up to 0x2C0 */
    int heading; /* X angle of the beams */
    uint8_t _0C[4];
} SeraTeleportLightData;
#define SERA_TELEPORT_LIGHT_DATA(e) ((SeraTeleportLightData *)&(e)->data)

typedef struct EnergyBallBurstData {
    int16_t timer;
    int16_t angle;
    uint16_t red;
    uint16_t green;
    uint16_t blue;
} EnergyBallBurstData;
#define ENERGY_BALL_BURST_DATA(e) ((EnergyBallBurstData *)&(e)->data)

typedef void (*EnergyBallBurstFunc)(struct Unit *self, EnergyBallBurstData *data);

void DrawTundraQuadPair(struct Unit *self, EnergyBallBurstData *data);
void DrawColoredFadeQuads(struct Unit *self, EnergyBallBurstData *data);

#endif
