#ifndef MML2_ENGURBOT_GLYDE_CAR_H
#define MML2_ENGURBOT_GLYDE_CAR_H

#include "entity.h"
#include "hit_record.h"
#include "scalar_types.h"

typedef struct GemeinschaftGlydeCarParts {
    Model *smoke[5];
    SmallEntity *hitOwners[7];
    HitRecord hits[8];
    uint8_t _70[8];
    int16_t partLife[8];
    int16_t gunSwing;
    int16_t gunSwingSpeed;
    int16_t burstTimer;
    int16_t attackTimer;
    int16_t sideBurnFrames[2];
    int16_t wreckFrames;
    int16_t dialogueDelay;
    signed char burstCount;
    signed char lobSetting;
    uint8_t _9A[0x16];
} GemeinschaftGlydeCarParts;

/* EmitPartEffects keeps each side gun's smoke model at smoke[4 + side], so side 1's lands on hitOwners[0]. */
typedef struct GemeinschaftGlydeCarSmokeSlots {
    Model *smoke[6];
} GemeinschaftGlydeCarSmokeSlots;

typedef struct GemeinschaftGlydeCarData {
    GemeinschaftGlydeCarParts *parts;
    Model *beam;
    Unit *muzzleGlow;
    int16_t turretHeading;
    int16_t gunHeading;
    int16_t gunAim;
    int16_t gunHeadings[2];
    int16_t leftGunPitch;
    int16_t rightGunPitch;
    int16_t coreEffectTimer;
    union {
        uint16_t status;
        struct {
            uint8_t statusLow;
            uint8_t statusHigh;
        } bytes;
    } statusData;
    uint8_t areaSignal;
    signed char hitCooldown;
} GemeinschaftGlydeCarData;

#define GEMEINSCHAFT_GLYDE_CAR_DATA(e) ((GemeinschaftGlydeCarData *)&(e)->data)

/* Voice and dialogue state kept in the actor's pitchSpeed and turnSpeed bytes. */
typedef struct GemeinschaftGlydeCarVoice {
    int16_t hurtCooldown;
    uint8_t partLossFlags;
    uint8_t dialogueFlags;
} GemeinschaftGlydeCarVoice;

#define GEMEINSCHAFT_GLYDE_CAR_VOICE(e) ((GemeinschaftGlydeCarVoice *)&(e)->pitchSpeed)

typedef struct EngurbotData {
    HitRecord hit;
    uint8_t _08[8];
    int16_t hitsToStagger;
    int16_t timer;
    int16_t swayAngle;
    int16_t bobAngle;
    int16_t spinSpeed;
    union {
        uint16_t status;
        uint8_t statusLow;
    } statusData;
    uint8_t spawnCounter;
    uint8_t spawned;
    uint8_t animationFrame;
    uint8_t _1F;
} EngurbotData;

#define ENGURBOT_DATA(e) ((EngurbotData *)&(e)->data)
#define ENGURBOT_STAGGERED 0x0002
/* Set when the animation after a Horokko drop starts; when it ends, the drop step finishes. */
#define ENGURBOT_HOROKKO_DROPPED 0x0020

#define GEMEINSCHAFT_GLYDE_CAR_CANNON_ACTIVE 0x20

#endif
