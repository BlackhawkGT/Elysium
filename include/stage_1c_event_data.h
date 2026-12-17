#ifndef MML2_STAGE_1C_EVENT_DATA_H
#define MML2_STAGE_1C_EVENT_DATA_H

#include "entity.h"
#include "scalar_types.h"

typedef struct Stage1CEventData {
    int32_t actorTime;
    signed char actorPart;
    uint8_t actorCue;
    union {
        struct {
            uint8_t eyeKey;
            uint8_t mouthKey;
        } eye;
        uint8_t keys[2]; /* the eye key, then the mouth key */
        uint16_t trackKeys;
    } eyeKeyData;
    Unit *cutsceneLightEffect;
} Stage1CEventData;

#endif
