#include "callbacks.h"
#include "callbacks_entity.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_helpers.h"
#include "entity_state_dispatch.h"
#include "fireball_render.h"
#include "fixed_point.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "map_piece.h"
#include "player.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "sera_missile_blast.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"

extern SceneObjectFunc g_seraMissileBlastStates[];

extern uint32_t g_pulseColors[6];

/* 0x800F15C0 */
void UpdateSeraMissileBlast(SceneObject *self)
{
    ENTITY_HANDLER(self, g_seraMissileBlastStates, state)(self);
}

/* 0x800F15FC */
void SeraMissileBlast_Init(SceneObject *self)
{
    ExpandingBlastData *data = EXPANDING_BLAST_DATA(self);
    Unit *glow;
    data->size = 128;
    DrawPulsingColumn(self, 128);
    glow = CreateStageUnit();
    if (glow != 0) {
        glow->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
        *(uint16_t *)&glow->type = 2;
        glow->spawnFlags |= 1;
        *(uint16_t *)&glow->variant = 0;
        glow->spawn.spawnSettings = 0xcf00c00;
        glow->subPhase = data->size >> 4;
        glow->position.x = self->position.components.x.parts.units;
        glow->position.y = self->position.components.y.parts.units;
        glow->position.z = self->position.components.z.parts.units;
    }
    {
        EntityBody *owner = self->spawn.owner;
        self->collisionShape = &g_seraMissileBlastCollisionShape;
        data->glow = glow;
        data->spawnSettingsData.owner = owner;
    }
    self->step = 0;
    self->state++;
}

/* 0x800F16D0 */
void SeraMissileBlast_ExpandAndPushPlayer(SceneObject *self)
{
    Player *player = &g_player;
    ExpandingBlastData *data = EXPANDING_BLAST_DATA(self);
    SmallEntity *particle;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    PaddedShortVector center;

    switch (self->step) {
        case 0:
            data->size += 128;
            if (data->size > 768) {
                data->timer = 192;
                self->step++;
            } else if (data->spawnSettingsData.owner->life < 0) {
                self->step += 2;
            }
            break;
        case 1:
            data->timer--;
            if (data->timer == 0) {
                data->timer = 64;
                self->step++;
            } else if (data->spawnSettingsData.owner->life < 0) {
                self->step++;
            }
            break;
        case 2:
            data->size -= 16;
            if (data->size == 0) {
                data->glow->subPhase = 0;
                RemoveObject(self);
                return;
            }
            break;
    }
    DrawPulsingColumn(self, data->size);
    data->glow->subPhase = data->size >> 4;
    if (g_seraMissileBlastParticleFrames[g_frameCounter & 0x1f] != 0) {
        particle = CreateSmallEntity();
        if (particle != 0) {
            particle->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
            particle->type = 6;
            particle->spawn.owner = (void *)&data->size;
            particle->position.x = self->position.components.x.parts.units;
            particle->position.y = self->position.components.y.parts.units;
            particle->position.z = self->position.components.z.parts.units;
        }
    }
    /* Dead code - filled but never read. */
    center.x = self->position.components.x.parts.units;
    center.y = self->position.components.y.parts.units;
    center.z = self->position.components.z.parts.units;
    data->hit = 0;
    data->hitX = self->position.components.x.parts.units;
    data->hitZ = self->position.components.z.parts.units;
    if (GetDistanceXZ(&player->position.coordinates, &self->position.coordinates) < data->size * 4) {
        player->beingPulled = 1;
        player->pullCenter.x = self->position.components.x.parts.units;
        player->pullCenter.y = self->position.components.y.parts.units;
        player->pullCenter.z = self->position.components.z.parts.units;
        player->pullStrength = 512;
        player->pullRadius = data->size << 2;
    }
}

/* 0x800F1940 */
void DrawPulsingColumn(SceneObject *self, int height)
{
    uint32_t previousY;
    uint32_t y;
    uint32_t i;
    uint32_t fade;

    y = (uint32_t)height / 7;
    AddColoredSprite(self, 0, y, 0xf0ffffff, GetPulsingColor(0, 32) | 0x42000000);
    for (i = 0; i < 4; i++) {
        previousY = y;
        y = (uint32_t)height * (i + 2) / 7;
        fade = i << 2;
        AddColoredSprite(self, previousY, y, GetPulsingColor(i, 32 - fade) | 0xf0000000,
                         GetPulsingColor(i + 1, 28 - fade) | 0x42000000);
    }
    previousY = y;
    y = (uint32_t)height + 64;
    AddColoredSprite(self, previousY, y, GetPulsingColor(4, 16) | 0xf0000000, 0x42000000);
}

/* 0x800F1AAC */
void AddColoredSprite(SceneObject *self, unsigned x, unsigned y, unsigned color, unsigned command)
{
    uint32_t *packet = g_nextEffectPacket;
    unsigned z;
    packet[1] = color;
    packet[3] = command;
    packet[2] = (unsigned)(uint16_t)self->position.components.x.parts.units |
                ((unsigned)self->position.components.y.parts.units << 16);
    z = (uint16_t)self->position.components.z.parts.units;
    packet[4] = 0x1010000 | z;
    packet[0] = 0x4000;
    packet[5] = x | (y << 16);
    g_nextEffectPacket = packet + 6;
}

/* 0x800F1B08 */
uint32_t GetPulsingColor(uint32_t phase, int brightness)
{
    uint32_t blend;
    int from;
    int to;
    uint32_t step;
    uint32_t colorIndex;
    uint32_t red;
    uint32_t green;
    uint32_t blue;
    step = g_frameCounter >> 4;
    blend = (g_frameCounter * 2) & 0x1f;
    colorIndex = step + phase;
    from = (colorIndex & 1) * 3;
    to = ((colorIndex + 1) & 1) * 3;
    red = (g_pulseColors[from] + ((g_pulseColors[to] - g_pulseColors[from]) * blend >> 5)) * brightness;
    green = (g_pulseColors[from + 1] + ((g_pulseColors[to + 1] - g_pulseColors[from + 1]) * blend >> 5)) * brightness;
    blue = (g_pulseColors[from + 2] + ((g_pulseColors[to + 2] - g_pulseColors[from + 2]) * blend >> 5)) * brightness;
    return ((red >> 4) & 0xff) | ((green << 4) & 0xff00) | (((blue >> 4) & 0xff) << 16);
}
