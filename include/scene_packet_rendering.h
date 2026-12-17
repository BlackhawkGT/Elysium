#ifndef MML2_SCENE_PACKET_RENDERING_H
#define MML2_SCENE_PACKET_RENDERING_H

#include "entity.h"
#include "scalar_types.h"
#include "units.h"

void BuildAuxTexturedQuadPacket(Unit *unit, uint32_t *texture, uint16_t *textureSettings);
void QueueFlashSprite(Unit *self, CounterUnitData *data);

#endif
