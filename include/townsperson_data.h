#ifndef MML2_TOWNSPERSON_DATA_H
#define MML2_TOWNSPERSON_DATA_H

#include "scalar_types.h"
#include "model_variant_data.h"
#include "collision_shape.h"

typedef struct TownspersonMotion {
    int16_t walkSpeed;
    int16_t runSpeed;
    uint16_t turnSpeed;
    int16_t height;
} TownspersonMotion;

extern int16_t g_kimotomaHostageIdleTimes[16];
extern uint16_t g_kimotomaHostageHelpCries[4];
extern uint16_t g_kimotomaHostageLateHelpCries[4];
extern uint16_t g_kimotomaHostageCryIntervals[16];
extern ModelShadow g_townspersonElysiumModels[1];
extern uint16_t g_townspersonWatchTimes[16];
extern uint8_t g_townspersonLookModes[8];
extern uint16_t g_townspersonIdleTimes[8];
extern uint16_t g_townspersonIdleTurns[4];
extern uint8_t *g_routeTurnChoices[8];
extern CollisionShape g_townspersonElysiumCollisionShapes[1];

#endif
