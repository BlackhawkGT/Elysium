#ifndef MML2_BACKGROUND_LAYERS_H
#define MML2_BACKGROUND_LAYERS_H

#include "entity.h"

typedef struct ScrollPosition {
    EntityCoord x;
    EntityCoord y;
} ScrollPosition;

typedef struct BackgroundLayer {
    uint8_t flags;
    uint8_t style;
    uint8_t _02[2];
    ScrollPosition cur;
    ScrollPosition prev;
    int16_t heading;
    int16_t height;
    int16_t speed[2];
    int16_t columns;
    int16_t rows;
    uint16_t texturePage;
    uint16_t tpage;
    union {
        uint32_t color;
        struct {
            uint8_t _24[3];
            uint8_t layer;
        } values;
    } colorData;
    uint8_t semiTransparent;
    uint8_t blendMode;
    uint8_t _2A[2];
    uint32_t *tiles;
} BackgroundLayer;

#define BACKGROUND_LAYER_COUNT 11

extern BackgroundLayer g_backgroundLayers[BACKGROUND_LAYER_COUNT];

typedef struct BackgroundGradientState {
    uint8_t show;
    uint8_t _01[3];
    uint32_t *gradient;
} BackgroundGradientState;

extern BackgroundGradientState g_backgroundGradientState;

#define g_showBackgroundGradient (g_backgroundGradientState.show)
#define g_backgroundGradient (g_backgroundGradientState.gradient)

void SetBackgroundGradient(uint32_t *gradient);

#endif
