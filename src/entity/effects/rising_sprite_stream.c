#include "effect_functions.h"
#include "entity_allocators.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "math_macros.h"
#include "rising_sprite_stream.h"

/* 0x800FA14C */
void RisingSpriteStream_Update(Unit *self, StreamUnitData *data)
{
    if (self->variant & 0x80)
        RiseAndFadeSprite(self, data);
    else
        RisingSpriteStream_EmitSprites(self, data);
}

/* 0x800FEF64 */
void RiseAndFadeSprite(Unit *self, StreamUnitData *data)
{
    uint16_t cluts[1];
    RisingSpritePacket *packet;
    int depth;

    cluts[0] = 0x7dd1;
    if (data->timer < 16) {
        data->brightness = data->timer * 8;
    }
    if (data->timer-- < 0) {
        RemoveUnit(self);
        return;
    }
    self->position.y += data->speed;
    packet = (RisingSpritePacket *)g_nextEffectPacket;
    depth = self->spawn.values.spawnValue;
    packet->colorCode = (data->brightness << 16) | (data->brightness << 8) | data->brightness | 0xf8000000;
    packet->mode = 0x22000000;
    packet->xy = (uint32_t)self->position.y << 16 | (uint16_t)self->position.x;
    packet->z = (uint16_t)self->position.z | 0x1010000;
    packet->depth = (uint32_t)depth << 16;
    packet->tag = (g_frameCounter & 0x3f) << 16 | 0x1010;
    packet->uv0Clut = (uint32_t)cluts[self->variant & 0x7f] << 16 | 0x2848;
    packet->uv1Tpage = 0x2f3757;
    packet++;
    g_nextEffectPacket = (uint32_t *)packet;
}

/* 0x800FA27C */
void RisingSpriteStream_EmitSprites(Unit *self, StreamUnitData *data)
{
    Model *newModel;
    int count;
    int speed;
    int i;
    Model *streamModel;
    PaddedShortVector position;
    count = 0;
    if (self->step == 0) {
        newModel = CreateStageModel();
        if (newModel != 0) {
            newModel->flags = 1;
            newModel->type = 0x11;
            newModel->variant = 0x31;
            newModel->spawnFlags |= (self->spawnFlags & 3) | 4;
            data->streamModel = newModel;
            self->step++;
        }
        if ((signed char)self->spawn.settings.spawnSetting4 != 0) {
            speed = (signed char)self->spawn.settings.spawnSetting3 * 8;
            if (data->speed >= 0)
                speed /= data->speed;
            else
                speed /= -data->speed;
            count = speed / (signed char)self->spawn.settings.spawnSetting4;
        }
        for (i = 0; i < count; i++) {
            position = *(PaddedShortVector *)&self->position;
            position.y += i * (data->speed * (signed char)self->spawn.settings.spawnSetting4);
            SpawnRisingSprite(self, position, self->spawn.values.spawnValue,
                              (signed char)self->spawn.settings.spawnSetting3);
        }
    }
    streamModel = data->streamModel;
    if (streamModel != 0) {
        newModel = streamModel;
        newModel->spawn.values.spawnValue = (uint16_t)self->spawn.values.spawnValue;
        newModel->spawn.settings.spawnSetting3 = self->spawn.settings.spawnSetting3;
        newModel->spawn.settings.spawnSetting4 = 1;
        newModel->position.components.x.value = (uint32_t)self->position.x << 16;
        newModel->position.components.y.value = (uint32_t)self->position.y << 16;
        newModel->position.components.z.value = (uint32_t)self->position.z << 16;
    }
    if (data->timer == 0) {
        SpawnRisingSprite(self, *(PaddedShortVector *)&self->position, self->spawn.values.spawnValue,
                          (signed char)self->spawn.settings.spawnSetting3);
        data->timer = (signed char)self->spawn.settings.spawnSetting4;
    } else {
        data->timer--;
    }
}

/* 0x800FA070 */
void RisingSpriteStream_Init(Unit *self, StreamUnitData *data)
{
    if ((self->variant & 0x80) != 0) {
        data->speed = 208;
        data->brightness = 128;
        data->timer = ((signed char)self->spawn.settings.spawnSetting3 << 3) / ABS(data->speed);
    } else {
        data->speed = 208;
        data->timer = (signed char)self->spawn.settings.spawnSetting4;
        data->streamModel = 0;
    }
    self->state = 1;
    RisingSpriteStream_Update(self, data);
}

extern StreamUnitFunc g_risingSpriteStreamStates[];

/* 0x800FA034 */
void UpdateRisingSpriteStream(Unit *self)
{
    g_risingSpriteStreamStates[self->state](self, STREAM_UNIT_DATA(self));
}
