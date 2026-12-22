#include "rising_sprite_stream.h"
#include "short_entity_states.h"

void RisingSpriteStream_Init(Unit *self, StreamUnitData *data);

/* 0x80101314 in DAT/ST0FT.BIN */
StreamUnitFunc g_risingSpriteStreamStates[] = {
    RisingSpriteStream_Init,
    RisingSpriteStream_Update,
    RemoveUnitAndLinkedModel,
};
