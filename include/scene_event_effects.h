#ifndef MML2_SCENE_EVENT_EFFECTS_H
#define MML2_SCENE_EVENT_EFFECTS_H

#include "event_scene.h"
#include "position_spot.h"
#include "scalar_types.h"

void DrawScrollingTileLayer(EventScene *scene);
void Stage53Event62_SpawnModelBurst(short *position);
void Stage53_SpawnRisingSmoke(short *position, uint8_t variant, uint16_t secondValue);
void SaulKada_SpawnFallingDebris(PositionSpot *position, uint8_t variant, int settingsIndex);

#endif
