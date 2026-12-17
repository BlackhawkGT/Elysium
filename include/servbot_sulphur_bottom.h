#ifndef MML2_SERVBOT_SULPHUR_BOTTOM_H
#define MML2_SERVBOT_SULPHUR_BOTTOM_H

#include "scalar_types.h"
#include "state_tables.h"

typedef struct ServbotSulphurBottomData {
    uint32_t hit;
    uint8_t playAnimation;
    uint8_t _05[0x1B];
} ServbotSulphurBottomData;

#define SERVBOT_SULPHUR_BOTTOM_DATA(e) ((ServbotSulphurBottomData *)&(e)->data)

extern ActorSceneFunc g_servbotSulphurBottomStates[3];

void Servbot_SulphurBottom_Init(Actor *self, struct EventScene *context);

#endif
