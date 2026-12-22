#include "common_entity_dispatchers.h"
#include "dropship_parachute.h"
#include "entity.h"
#include "entity_animation_functions.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "parachute_cord.h"
#include "parachute_cord_drawing.h"
#include "player.h"
#include "scalar_types.h"
#include "small_actors.h"
#include "struct_copies.h"
#include <INLINE_C.H>

/* 0x800E8A94 */
void UpdateDropshipParachute(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    g_dropshipParachuteStates[self->state](self, DROPSHIP_PARACHUTE_DATA(self));
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, (signed char)self->animationPose);
            return;
        }
        StepPrimaryAnimation(self);
    }
}

/* 0x800E8B5C */
void DropshipParachute_Init(Actor *self, DropshipParachuteData *data)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    if ((signed char)self->spawn.settings.spawnSetting != 0) {
        self->scale.x = 256;
        self->scale.y = 256;
        self->scale.z = 256;
        data->height = 768;
    } else {
        data->height = 1536;
    }
    self->position.components.x.value = data->parent->position.components.x.value;
    self->position.components.y.value = data->parent->position.components.y.value - (short)data->height * 0x10000;
    self->position.components.z.value = data->parent->position.components.z.value;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->animationPose = 0;
    ENTITY_SET_STATE(self, 1);
}

/* 0x800E8C24 */
void DropshipParachute_FollowParent(Actor *self, DropshipParachuteData *data)
{
    self->position.components.x.value = data->parent->position.components.x.value;
    self->position.components.y.value = data->parent->position.components.y.value - (short)data->height * 0x10000;
    self->position.components.z.value = data->parent->position.components.z.value;
}

extern ParachuteCordAction g_parachuteCordStates[];

/* 0x800EB6FC */
void UpdateParachuteCord(Unit *self)
{
    g_parachuteCordStates[self->state](self, PARACHUTE_CORD_DATA(self));
}

/* 0x800EB738 */
void ParachuteCord_DrawEachFrame(Unit *self, ParachuteCordData *cord)
{
    DrawParachuteCord(self, cord);
}

/* 0x800EB758 */
void DrawParachuteCord(Unit *self, ParachuteCordData *cord)
{
    uint32_t *orderingTableLink;
    uint32_t *packet;
    uint32_t value;
    /* The GTE writes a full word; only its signed low half is tested. */
    int depth;
    SVECTOR start;
    SVECTOR end;
    start.x = cord->dropship->position.components.x.parts.units;
    start.y = cord->dropship->position.components.y.parts.units;
    start.z = cord->dropship->position.components.z.parts.units;
    end.x = cord->parachute->position.components.x.parts.units;
    end.y = cord->parachute->position.components.y.parts.units;
    end.z = cord->parachute->position.components.z.parts.units;
    packet = g_nextPacket;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    gte_ldv3((uint32_t *)&start, (uint32_t *)&end, (uint32_t *)&end);
    packet[4] = 0x52ffffff;
    packet[6] = 0xffffff;
    gte_rtpt_b();
    packet[1] = 0xe1000220;
    packet[2] = 0;
    *packet = PACKET_TAG(packet + 3, 2);
    gte_stsxy01((uint16_t *)(packet + 5), (uint16_t *)(packet + 7));
    gte_stszotz(&depth);
    value = (short)depth;
    if ((int32_t)value <= (int)g_pointDrawDistance && (short)depth >= 48) {
        orderingTableLink = g_orderingTable + value;
        packet[3] = g_orderingTable[value] | 0x4000000;
        *orderingTableLink = PACKET_ADDRESS(packet);
        packet += 8;
        g_nextPacket = packet;
    }
}
