#ifndef MML2_FLUTTER_FIRE_MODEL_H
#define MML2_FLUTTER_FIRE_MODEL_H

#include "entity.h"
#include "hit_record.h"
#include "scalar_types.h"

/* The fire keeps this record in place of its model's matrix. */
typedef struct FlutterFireData {
    HitRecord hit;
    int32_t strength;
    int32_t fullStrength;
    uint8_t frame;
    uint8_t frameTime;
    uint16_t frameCount;
    Model *douseSmoke;
    Model *smoke;
    uint16_t douseSmokeTime;
    int16_t swayTimer;
    uint16_t spreadTimer;
    uint8_t soundTimer;
    uint8_t _97;
    uint32_t reservedRenderTail[9];
} FlutterFireData;

#define FLUTTER_FIRE_DATA(e) ((FlutterFireData *)&(e)->matrix)

/* The fixed spot the embers arc toward. */
extern const PaddedShortVector g_flutterFireEmberTarget;

int FlutterFire_TakeDamage(Model *self);
void FlutterFire_DrawSprite(Model *self);
void FlutterFire_AddHitSphere(Model *self);
void FlutterFire_AddFrontHitSphere(Model *self);
void AddFlutterFirePlayerProximity(Model *self);

#endif
