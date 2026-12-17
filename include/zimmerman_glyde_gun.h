#ifndef MML2_ZIMMERMAN_GLYDE_GUN_H
#define MML2_ZIMMERMAN_GLYDE_GUN_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct ZimmermanData {
    HitRecord hit;
    uint8_t _08[8];
    int16_t moveHeading;
    uint8_t pilotIndices[2];
    uint8_t status;
    uint8_t crate;
    uint8_t contact;
    uint8_t turnTimer;
    int16_t homeX;
    int16_t homeZ;
    uint8_t damageTaken;
    uint8_t areaSignal;
    uint8_t soundTimer;
    uint8_t _1F;
} ZimmermanData;
#define ZIMMERMAN_DATA(e) ((ZimmermanData *)&(e)->data)

/* ZimmermanData.status */
#define ZIMMERMAN_HOLDING_PILOTS 0x1

typedef struct GlydeMachineGunData {
    HitRecord hit;
    int16_t hitHeading;
    uint8_t _0A[6];
    union {
        int16_t timer;
        uint8_t timerLow;
    } extra;
    int16_t lastHitHeading;
    uint8_t status;
    uint8_t _15;
    int16_t gunTurn;
    int16_t gunPitch;
    int16_t targetTurn;
    int16_t targetPitch;
    int16_t burstLeft;
} GlydeMachineGunData;

typedef struct PokteQuizTrioData {
    HitRecord hit;
    signed char talkStarted;
    uint8_t _09[7];
    signed char headTilt;
    signed char headTurn;
    signed char goalTilt;
    signed char goalTurn;
    int16_t talkPoseStep;
    uint8_t _16[2];
    int16_t lookX;
    int16_t lookZ;
    uint8_t behavior;
    uint8_t lookMode;
    signed char lookHoldTimer;
    uint8_t collisionFlags; /* set from this frame's collisions, cleared after the state runs */
} PokteQuizTrioData;

#define GLYDE_MACHINE_GUN_DATA(e) ((GlydeMachineGunData *)&(e)->data)
/* GlydeMachineGunData.status bits. */
#define GLYDE_MACHINE_GUN_NO_HIT_SPHERE 0x01
#define GLYDE_MACHINE_GUN_IGNORES_HITS 0x02
/* Set when a random turn reaches the gun's limit; the burst then holds fire. */
#define GLYDE_MACHINE_GUN_HOLD_FIRE 0x20
#define GLYDE_MACHINE_GUN_NO_LOCK_ON 0x80

#endif
