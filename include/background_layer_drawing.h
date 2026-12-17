#ifndef MML2_BACKGROUND_LAYER_DRAWING_H
#define MML2_BACKGROUND_LAYER_DRAWING_H

#include "background_layer_sources.h"
#include "camera.h"
#include "game_globals.h"
#include "game_functions.h"
#include "angles.h"
#include "point_projection.h"
#include "position_math_functions.h"

#define BACKGROUND_LAYER_UPDATED 1
#define BACKGROUND_LAYER_DRAWN 2
#define BACKGROUND_LAYER_OWN_SCROLL 1
#define BACKGROUND_LAYER_CURVED 2
#define BACKGROUND_LAYER_NO_DRIFT 4

void DrawFlatBackgroundLayer(BackgroundLayer *layer);
void DrawCurvedBackgroundLayer(BackgroundLayer *layer);
void WrapBackgroundLayerScroll(BackgroundLayer *layer);

typedef struct BackgroundBillboardInput {
    uint32_t a;
    uint32_t b;
} BackgroundBillboardInput;

typedef struct BackgroundScreenPoint {
    short x;
    short y;
} BackgroundScreenPoint;

typedef struct BackgroundBillboardWork {
    BackgroundBillboardInput input;
    BackgroundScreenPoint output;
} BackgroundBillboardWork;

#endif
