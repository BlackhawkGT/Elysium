#ifndef MML2_KLAYMOOR_H
#define MML2_KLAYMOOR_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct KlaymoorVariant4Data {
    int16_t frameCount;
    int16_t ringCount;
    signed char sparkSetting;
    uint8_t sparkKind;
    int16_t sparkPart;
    uint8_t _08[0x18];
} KlaymoorVariant4Data;

typedef struct KlaymoorData {
    HitRecord hit;
    int16_t timer;
    int16_t volleysLeft;
    int16_t aimHeading;
    int16_t aimPitch;
    int16_t aimLead;
    int16_t hitCooldown;
    signed char linkedModelIds[2];
    uint8_t _16[2];
    uint8_t status;
    uint8_t areaSignal;
    uint8_t wakeSignal;
    signed char shotsLeft;
    uint8_t frameCount;
    uint8_t _1D[2];
    uint8_t roundCount;
} KlaymoorData;

typedef struct KlaymoorPokteData {
    int16_t timer;
    uint8_t holdAnimationFrame;
    uint8_t _03[0x1d];
} KlaymoorPokteData;

#define KLAYMOOR_POKTE_DATA(e) ((KlaymoorPokteData *)&(e)->data)

#define KLAYMOOR_DATA(e) ((KlaymoorData *)&(e)->data)

#endif
