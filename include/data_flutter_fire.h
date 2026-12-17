#ifndef MML2_DATA_FLUTTER_FIRE_H
#define MML2_DATA_FLUTTER_FIRE_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct DataFlutterFireData {
    HitRecord hit;
    struct Unit *stageUnit;
    union {
        struct {
            uint8_t flags;
            uint8_t _0D;
        } bytes;
        uint16_t flagsWord;
    } flagData;
    uint16_t waitTimer;
    uint8_t path;
    uint8_t point;
    uint16_t idleSoundTimer;
    uint8_t _14[0x0C];
} DataFlutterFireData;

extern DataFlutterFireData *g_dataFlutterFireData;

#endif
