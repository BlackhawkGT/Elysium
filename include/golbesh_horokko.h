#ifndef MML2_GOLBESH_HOROKKO_H
#define MML2_GOLBESH_HOROKKO_H

#include "entity.h"
#include "scalar_types.h"
#include "hit_record.h"

typedef struct GolbeshData {
    HitRecord hit;
    int16_t hitHeading;
    uint8_t _0A[6];
    HitRecord secondHit;
    uint8_t sightCheck;
    uint8_t mode;
    uint8_t canTurn;
    uint8_t _1B;
    int16_t targetHeading;
    signed char loopsLeft;
    uint8_t bounce;
} GolbeshData;
typedef struct HorokkoData {
    HitRecord hit;
    int16_t hitHeading;
    uint8_t _0A[6];
    union {
        int16_t timer;
        uint8_t timerLow;
    } extra;
    int16_t turnSpeed;
    uint8_t mode;
    uint8_t contact;
    uint8_t status;
    signed char hitsLeft;
    union {
        int16_t turnDirection;
        uint8_t turnDirectionLow;
        uint16_t nearbyLink;
    } turnDirectionData;
    uint8_t waitTimer;
    union {
        uint8_t attackSignal;
        signed char farTimer;
    } attackSignalData;
    signed char areaSignal;
    uint8_t _1D[3];
} HorokkoData;
#define GOLBESH_DATA(e) ((GolbeshData *)&(e)->data)
#define HOROKKO_DATA(e) ((HorokkoData *)&(e)->data)

/* HorokkoData.status bits. */
#define HOROKKO_NO_HIT_SPHERE 0x01
#define HOROKKO_IGNORES_HITS 0x02
#define HOROKKO_IGNORES_WALLS 0x04
#define HOROKKO_NO_FALL 0x08
#define HOROKKO_HURTS_ON_TOUCH 0x10
#define HOROKKO_ATTACKING 0x20
#define HOROKKO_BOUNCES 0x40
#define HOROKKO_NO_LOCK_ON 0x80

uint32_t JumpingHorokko_ReadCollisionFlags(Actor *self);
uint32_t JumpingHorokko_MoveWithCollisionAndBody(Actor *self);
int JumpingHorokko_ApplyHitDamage(Actor *self);
uint32_t JumpingHorokko_FallAndBounce(Actor *self, uint32_t heading);

#endif
