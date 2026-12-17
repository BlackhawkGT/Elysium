#ifndef MML2_WOJIGAIRON_FIRE_BREATH_H
#define MML2_WOJIGAIRON_FIRE_BREATH_H
#include "entity.h"
#include "libgte.h"
#include "hit_record.h"
typedef struct WojigaironFireBreathData {
    int16_t length, growSpeed, shrinkSpeed, nearHeight, farHeight;
    int16_t spread, age, startHeading;
} WojigaironFireBreathData;
typedef struct WojigaironBreathSegment {
    int16_t x, y, z;
    union {
        int16_t heading;
        int16_t collisionHeight;
    } heightData;
} WojigaironBreathSegment;
typedef struct WojigaironFireBreathWork {
    HitRecord hit;
    WojigaironBreathSegment segments[3];
    ShortVector origin;
    int16_t shrinking;
    WojigaironFireBreathData settings;
} WojigaironFireBreathWork;
#define WOJIGAIRON_FIRE_BREATH(self) ((WojigaironFireBreathWork *)&(self)->model)

/* What the breath drawing keeps in fast memory, from 0x1F8000C0. */
typedef struct WojigaironBreathDrawWork {
    SVECTOR breathPoints[4]; /* 0x1F8000C0 */
    uint8_t _20[0x30];
    uint32_t screenCorners[4]; /* 0x1F800110 */
    uint8_t _60[0x54];
    int cornerDepth; /* 0x1F800174 */
} WojigaironBreathDrawWork;

#define g_wojigaironBreathDrawWork ((WojigaironBreathDrawWork *)FAST_MEMORY(0x1F8000C0))

void WojigaironFireBreath_Init(Model *self);
void WojigaironFireBreath_UpdateHitSphereTowardPlayer(Model *self);
#endif
