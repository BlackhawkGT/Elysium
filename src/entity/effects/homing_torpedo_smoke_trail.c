#include "torpedo_smoke_trail.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "player.h"
#include "player_position_words.h"
#include "player_views.h"
#include "scalar_types.h"
#include "sera.h"
#include "stage_data.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "packet_tags.h"
#include "effect_functions.h"
#include "entity_dispatch.h"

/* 0x800FB0F4 */
void HomingTorpedoSmokeTrail_StartEmitting(Model *self)
{
    self->step = 1;
}

/* 0x800FB20C */
void HomingTorpedoSmokeTrail_RemoveWhenDone(Model *self)
{
    TorpedoSmokeTrailWork *data;
    unsigned i, anyActive;
    data = TORPEDO_SMOKE_TRAIL(self);
    anyActive = 0;
    for (i = 0; i < 8; ++i)
        anyActive |= data->active[i] & 1;
    if (!anyActive)
        RemoveModel(self);
}

/* 0x800FB100 */
void HomingTorpedoSmokeTrail_EmitPuffs(Model *self)
{
    TrailOwner *ownerData = (TrailOwner *)&self->data;
    TorpedoSmokeTrailWork *data = TORPEDO_SMOKE_TRAIL(self);
    EntityBody *owner = ownerData->owner;
    int i;
    int16_t point[3];
    if (!(owner->flags & ENTITY_VISIBLE)) {
        self->step = 2;
        return;
    }
    i = data->nextPuff++;
    if (i >= 7)
        data->nextPuff = 0;
    if (!(data->active[i] & 1)) {
        data->active[i] |= 1;
        data->frame[i] = 8;
        point[0] = owner->position.components.x.parts.units;
        point[1] = owner->position.components.y.parts.units;
        point[2] = owner->position.components.z.parts.units;
        MoveShortPositionAtHeading(point, owner->rotation.heading, 0, 0, 1792);
        ownerData->heading[i] = (uint8_t)((uint16_t)owner->rotation.heading >> 4);
        data->x[i] = point[0];
        data->y[i] = point[1];
        data->z[i] = point[2];
    }
}

/* 0x800FAE94 */
void HomingTorpedoSmokeTrail_Init(Model *self)
{
    TorpedoSmokeTrailWork *data;
    data = TORPEDO_SMOKE_TRAIL(self);
    self->previousPosition.x.value = 0;
    self->previousPosition.y.value = 0;
    self->previousPosition.z.value = 0;
    self->state = 1;
    self->flags &= ~ENTITY_VISIBLE;
    ZeroWordRange(((TrailOwner *)&self->data)->heading, (TrailOwner *)&self->data + 1);
    ZeroWordRange(data, &data->active[4]);
}

/* 0x800FAEF8 */
void HomingTorpedoSmokeTrail_DrawPuffs(Model *self)
{
    TorpedoSmokeTrailWork *data;
    TrailOwner *ownerData;
    EffectSprite *packet;
    uint32_t texU;
    uint32_t texV;
    int frame;
    int i;
    short point[3];

    data = TORPEDO_SMOKE_TRAIL(self);
    ownerData = (TrailOwner *)&self->data;
    i = 0;
    do {
        if ((data->active[i] & 1) != 0) {
            frame = --data->frame[i];
            texU = g_homingTorpedoSmokeTrailFrameColumns[frame];
            texV = g_homingTorpedoSmokeTrailFrameRows[frame];
            point[0] = data->x[i];
            point[1] = data->y[i];
            point[2] = data->z[i];
            /* The original indexes frame[] by the frame number here, not by i. */
            MoveShortPositionAtHeading(point, ownerData->heading[i] << 4, 0, -48, -((data->frame[frame] + 12) * 32));
            packet = (*(EffectSprite **)&g_nextEffectPacket)++;
            FIEffectPlace(packet, i, frame == 7); /* frame interpolation */
            data->x[i] = point[0];
            data->y[i] = point[1];
            data->z[i] = point[2];
            packet->colorCode = 0x2ea0a0a0;
            packet->xy = (uint16_t)data->x[i] | (uint32_t)data->y[i] << 16;
            packet->z = data->z[i];
            packet->uv0Clut = 0x7c910000 | texV << 8 | texU;
            packet->uv1Tpage = 0x2e0000 | texV << 8 | (texU + 0x2f);
            packet->uv2 = (texV + 0x2f) << 8 | texU;
            packet->uv3 = (texV + 0x2f) << 8 | (texU + 0x2f);
            packet->sizeAngle = 50;
            packet->x3y3 = 0;
            if (data->frame[i] == 0) {
                data->active[i] &= 0xfe;
            }
        }
        i++;
    } while (i < 8);
    g_homingTorpedoSmokeTrailSteps[self->step](self);
}

extern ModelFunc g_homingTorpedoSmokeTrailStates[];

/* 0x800FAE58 */
void UpdateHomingTorpedoSmokeTrail(Model *self)
{
    ENTITY_HANDLER(self, g_homingTorpedoSmokeTrailStates, state)(self);
}
