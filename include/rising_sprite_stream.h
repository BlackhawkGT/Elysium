#ifndef MML2_RISING_SPRITE_STREAM_H
#define MML2_RISING_SPRITE_STREAM_H

#include "entity.h"
#include "units.h"

typedef struct RisingSpritePacket {
    uint32_t tag;
    uint32_t colorCode;
    uint32_t xy;
    uint32_t mode;
    uint32_t z;
    uint32_t depth;
    uint32_t uv0Clut;
    uint32_t uv1Tpage;
} RisingSpritePacket;

void RisingSpriteStream_Update(Unit *self, StreamUnitData *data);
void RiseAndFadeSprite(Unit *self, StreamUnitData *data);
void RisingSpriteStream_EmitSprites(Unit *self, StreamUnitData *data);

#endif
