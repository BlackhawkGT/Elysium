#include "callbacks.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "map_piece.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "sulphur_bottom_cannon_shell_states.h"
#include "effect_sprite.h"

/* 0x800EFB14 */
void UpdateSulphurBottomCannonShell(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    g_sulphurBottomCannonShellVariants[(uint32_t)self->variant](self);
}

/* 0x800EFD5C */
void SulphurBottomCannonShell_Variant1(SceneObject *self)
{
    int attached;
    int *age;
    age = (int *)&self->data;
    if (self->state == 0) {
        self->engineFlags |= ENGINE_DRAW_MODEL;
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveObject(self);
            return;
        }
        ENTITY_START_STATE(self, 1);
        ZeroWordRange(age, &self->data.words[7]);
        self->velocity.z = -2048;
        self->scale.z = 384;
        self->scale.y = 384;
        self->scale.x = 384;
    }
    SulphurBottomCannonShell_DrawRing(self, 16);
    self->velocity.x += self->acceleration.x;
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    MoveEntityLocal((EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    (*age)++;
}

/* 0x800EFB90 */
void SulphurBottomCannonShell_Variant0(SceneObject *self)
{
    int *age;
    uint32_t *packet;
    uint32_t color;
    uint32_t width;
    short zOffset;
    age = (int *)&self->data;
    switch (self->state) {
        case 0:
            self->engineFlags |= ENGINE_DRAW_MODEL;
            if (AttachEntityModelDefault(self) == 0) {
                RemoveObject(self);
                return;
            }
            ENTITY_START_STATE(self, 1);
            ZeroWordRange(age, &self->data.words[7]);
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            break;
        case 1:
            ENTITY_START_STATE(self, 2);
            self->velocity.z = -3072;
            self->acceleration.z = -16;
            break;
        case 2:
            /* This state uses the common drawing and movement below. */
            break;
    }
    if (*age == 2 || *age == 3) {
        if (*age == 2) {
            color = 0xf00080ff;
            width = 0x800000;
            zOffset = 256;
        } else {
            color = 0xf0004080;
            width = 0x400000;
            zOffset = 64;
        }
        /* The packet cursor lives in the PS1's small fast memory. */
        packet = g_nextEffectPacket;
        packet[1] = color;
        packet[3] = 0x22000000;
        packet[2] = *(uint16_t *)&self->position.components.x.parts.units |
                    (uint32_t)self->position.components.y.parts.units << 16;
        packet[4] = (uint16_t)(self->position.components.z.parts.units + zOffset) | 0x20000;
        packet[5] = width;
        packet[0] = 0x4000;
        packet += 6;
        g_nextEffectPacket = packet;
    }
    if (*age > 2) {
        SulphurBottomCannonShell_DrawRing(self, 48);
    }
    self->velocity.x += self->acceleration.x;
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    MoveEntityLocal((EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    (*age)++;
}

SceneObjectFunc g_sulphurBottomCannonShellVariants[2] = {
    SulphurBottomCannonShell_Variant0,
    SulphurBottomCannonShell_Variant1,
};

/* 0x800EFE4C */
void SulphurBottomCannonShell_DrawRing(SceneObject *shell, short height)
{
    PaddedShortVector point;
    uint32_t i;
    uint32_t shade;
    uint32_t size;
    EffectSprite *packet;

    point.x = shell->position.coordinates.x.parts.units;
    point.y = shell->position.coordinates.y.parts.units;
    point.z = shell->position.coordinates.z.parts.units + height;
    packet = (EffectSprite *)g_nextEffectPacket;
    for (i = 0; i < 16; i++) {
        shade = ((16 - i) * 128) >> 4;
        shade |= (shade << 7) & 0xff00;
        size = (16 - i) * 16;
        packet->colorCode = shade | 0x2e000000;
        packet->xy = (point.y << 16) | (point.x & 0xffff);
        packet->z = point.z;
        packet->uv0Clut = 0x7d502020;
        packet->uv1Tpage = 0x2f203f;
        packet->uv2 = 0x3f20;
        packet->uv3 = 0x3f3f;
        packet->sizeAngle = size >> 4;
        packet->x3y3 = 0;
        packet++;
        point.z -= size >> 5;
    }
    g_nextEffectPacket = (uint32_t *)packet;
}
