#ifndef MML2_MAP_RENDER_SETTINGS_H
#define MML2_MAP_RENDER_SETTINGS_H

#include "scalar_types.h"

typedef struct MapRenderSettings {
    uint8_t fogColor[3];
    uint8_t scaleShift;
    uint16_t fogNear;
    uint8_t visibilityHeightScale;
    uint8_t flags;
    uint16_t drawDistances[3];
    uint16_t nearDraw;
    uint16_t pointDrawDistances[3];
    uint16_t _16;
    uint16_t lightDistance;
    uint8_t lightSpeedX;
    uint8_t lightSpeedZ;
    uint16_t nearTiles;
    uint16_t highDetail;
    uint16_t mediumDetail;
    uint16_t splitDistance;
} MapRenderSettings;

#endif
