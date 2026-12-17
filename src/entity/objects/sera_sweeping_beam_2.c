#include "callbacks.h"
#include "callbacks_entity.h"
#include "controller.h"
#include "controller_views.h"
#include "drache_ships.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "items.h"
#include "map_piece.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "object_removed_at_floor.h"
#include "packet_tags.h"
#include "player_hit_views.h"
#include "player_record.h"
#include "player_views.h"
#include "render_data.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_objects.h"
#include "sera_sweeping_beam.h"
#include "sera_strip_drawing.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "sera_beam_functions.h"
#include "sera_beam_colors.h"
#include "electric_ball.h"

/* 0x800F5818 */
void DrawSeraSweepingBeamStripHead(SceneObject *self)
{
    short visible = 0;
    EffectPosition savedPosition;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    int length;
    uint32_t color;
    signed char i;
    StripData *head;
    EffectPacket *packet;
    color = g_seraSweepingBeamHeadColors[self->variant * 2];
    head = STRIP_DATA(self);
    savedPosition.x = self->position.components.x.value;
    savedPosition.y = self->position.components.y.value;
    savedPosition.z = self->position.components.z.value;
    length = -self->spawn.spawnSettings;
    head->headX = self->position.components.x.parts.units;
    head->headY = self->position.components.y.parts.units;
    head->headZ = self->position.components.z.parts.units;
    for (i = 0; i < 2; i++) {
        if (ProjectRenderVector(&head->headX, 8, &visible) != 0) {
            packet = (EffectPacket *)g_nextEffectPacket;
            packet->c = g_seraSweepingBeamHeadColors[self->variant * 2 + 1] | 0xf0000000;
            packet->mode = (color & 0xffffff) | 0x22000000;
            packet->xy = (uint16_t)self->position.components.x.parts.units |
                         ((uint32_t)self->position.components.y.parts.units << 16);
            packet->z = (uint16_t)self->position.components.z.parts.units;
            packet->tex = (signed char)head->widthData.bytes.width << 16;
            packet->tag = 0x4000;
            FIEffectPlace(packet, i, 0); /* frame interpolation */
            g_nextEffectPacket = (uint32_t *)(packet + 1);
        }
        head->headX = self->position.components.x.parts.units;
        head->headY = self->position.components.y.parts.units;
        head->headZ = self->position.components.z.parts.units;
        MoveEntityByRotation((struct EntityBody *)self, 0, 0, length << 4);
    }
    *(EffectPosition *)&self->position.coordinates = savedPosition;
    head->length = length;
}
