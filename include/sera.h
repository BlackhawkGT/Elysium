#ifndef MML2_SERA_H
#define MML2_SERA_H

#include "scalar_types.h"
#include "event_scene.h"
#include "hit_record.h"

typedef struct SceneBobAndFadeData {
    uint8_t bobAngle;
    uint8_t _01[3];
    int32_t restY;
    uint8_t _08[0xa];
#if POINTERS_ARE_8_BYTES
    uint8_t faceRoom[0x10];
#endif
    int16_t fadeTimer;
    uint8_t _14[0xc];
} SceneBobAndFadeData;

typedef struct SeraFirstFormData {
    HitRecord hit;
    int16_t timer;
    union {
        int16_t shotTimer;
        uint8_t shotTimerLow;
    } shotTimerData;
    union {
        uint16_t hitSpheres;
        uint8_t hitSpheresLow;
    } hitSpheresData;
    int16_t dropY;
#if POINTERS_ARE_8_BYTES
    uint8_t faceRoom[0x10];
#endif
    union {
        int16_t riseSpeed;
        struct {
            uint8_t _10;
            uint8_t sceneAnimationFrame;
        } animation;
    } riseSpeedData;
    signed char attacksLeft;
    uint8_t lifeStage;
    uint16_t ringCount;
    int16_t sparkStep;
    int16_t lightTrailStep;
    uint8_t _1A;
    signed char sceneStarted;
    uint8_t unit;
    uint8_t _1D[3];
} SeraFirstFormData;

typedef struct SeraSecondFormData {
    HitRecord hit;
    int16_t timer;
    int16_t shotTimer;
    int16_t attackCooldown;
    int16_t unusedStartupWord;
    union {
        uint16_t hitSpheres;
        uint8_t hitSpheresLow;
    } hitSpheresData;
    uint16_t pendingDamage;
    uint8_t *afterimages[3];
} SeraSecondFormData;

typedef struct SeraSceneData {
    FaceMotion face;
    uint8_t flags;
    uint8_t animationFrame;
    uint8_t _12[2];
    union {
        int32_t startY;
        struct {
            uint16_t fraction;
            int16_t units;
        } parts;
        struct {
            uint8_t xOffset;
            uint8_t yOffset;
            uint8_t zOffset;
            signed char shadowSize;
        } shadow;
    } startYData;
    int16_t shadowWidth;
    int16_t shadowDepth;
    uint8_t _1C[4];
} SeraSceneData;

#endif
