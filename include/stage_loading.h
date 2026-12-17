#ifndef MML2_STAGE_LOADING_H
#define MML2_STAGE_LOADING_H

#include "map_render_settings.h"
#include "area_zone.h"
#include "scalar_types.h"
#include "texture_value_animation.h"

extern AreaZoneBounds *g_areaZones;

void LoadMapRenderHeader(void *tileUvs, void *fogLevels, MapRenderSettings *settings);
void DrawMinimapOutdoor(void);
void DrawMapCalinca(void);
void DrawMinimapMandaIsland(void);
void BuildMapRenderStreams(TextureValueAnimation *streams, uint8_t *data);
void ResetStageAreaEvents(void);
void DisableAutoNav(void);

#endif
