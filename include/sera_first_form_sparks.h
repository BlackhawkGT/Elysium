#ifndef MML2_SERA_FIRST_FORM_SPARKS_H
#define MML2_SERA_FIRST_FORM_SPARKS_H

#include "entity.h"

typedef struct SeraFirstFormSparkSetting {
    uint8_t speedMask;
    uint8_t minSpeed;
    uint8_t count;
    uint8_t lifetime;
    uint16_t brightness;
    int16_t length;
} SeraFirstFormSparkSetting;

extern SeraFirstFormSparkSetting g_seraFirstFormSparkSettings[3];

void DrawSeraFirstFormSparkTriangles(Model *self, uint8_t *angles);

#endif
