#ifndef MML2_BACKGROUND_LAYER_SOURCES_H
#define MML2_BACKGROUND_LAYER_SOURCES_H

#include "background_layer_data.h"
#include "background_layers.h"

extern uint32_t g_backgroundFrameCount;
extern int32_t g_backgroundDrift;
extern BackgroundLayerSettings **g_backgroundLayerSources;
void SetupBackgroundLayers(BackgroundLayerSettings **layers);

#endif
