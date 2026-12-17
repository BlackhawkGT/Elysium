#ifndef MML2_NINO_ROOF_TABLES_H
#define MML2_NINO_ROOF_TABLES_H

#include "scalar_types.h"
#include "entity.h"

typedef struct NinoRoofCounterData {
    EntityHeader *owner;
    int32_t value;
} NinoRoofCounterData;

extern int16_t g_ninoRoofCounterSteps[4];
extern uint16_t g_ninoRoofCounterLabelQuads[3][8];
extern uint16_t g_ninoRoofCounterDigitXs[4];

#endif
