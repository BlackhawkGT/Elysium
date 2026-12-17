#include "ps1_libc.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "common_entity_dispatchers.h"
#include "common_unit_work.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "map_piece.h"
#include "packet_tags.h"
#include "player_record.h"
#include "random.h"
#include "scalar_types.h"
#include "sera_beam_charge.h"
#include "sera_light_trail_work.h"
#include "sera_particle_work.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "screen_fade_tasks.h"
#include "sera_ray_drawing.h"
#include <INLINE_C.H>
#include "entity_allocators.h"
#include "model_part_transform_views.h"

/* 0x800EEB3C */
void SeraLightTrail_Shrink(Model *self, SeraLightTrailWork *trail)
{
    --trail->count;
    if (trail->count < 0) {
        RemoveModel(self);
        return;
    }
    trail->drawMode = 0xe1000260;
    DrawSeraLightTrail(self, trail);
    trail->drawMode = 0xe1000220;
    DrawSeraLightTrail(self, trail);
}

/* 0x800EE988 */
void SeraLightTrail_FollowBodyPart(Model *self, SeraLightTrailWork *trail)
{
    struct {
        TrailVector point;
        TrailVector offset;
    } points;
    int head, i;
    void *owner = &g_actors[(signed char)self->spawn.settings.spawnSetting - ACTOR_FIRST_INDEX];
    ++trail->count;
    if (trail->count > 16)
        trail->count = 16;
    trail->head = (trail->head + 1) & 15;
    head = trail->head;
    if (self->position.components.x.value || self->position.components.z.value) {
        for (i = 0; i < trail->count; ++i) {
            trail->x[i] += self->position.components.x.parts.units;
            trail->z[i] += self->position.components.z.parts.units;
        }
        self->position.components.x.value = 0;
        self->position.components.z.value = 0;
    }
    points.offset.x = 0;
    points.offset.y = 0;
    points.offset.z = 0;
    TransformPointByModelPart(owner, (signed char)self->spawn.settings.spawnSetting2, &points.offset, &points.point);
    trail->x[head] = points.point.x;
    trail->y[head] = points.point.y;
    trail->z[head] = points.point.z;
    --(*(uint16_t *)&self->spawn.values.spawnValue2);
    if (!(*(uint16_t *)&self->spawn.values.spawnValue2))
        ++self->state;
    trail->drawMode = 0xe1000260;
    DrawSeraLightTrail(self, trail);
    trail->drawMode = 0xe1000220;
    DrawSeraLightTrail(self, trail);
}

/* 0x800EDD4C */
void SeraBeamCharge_GatherSparks(Model *self, SeraParticleWork *data)
{
    PaddedShortVector point;
    uint32_t i;
    uint32_t random;
    SceneObject *child;
    if (data->owner->subPhase == 0) {
        RemoveModel(self);
        return;
    }
    --data->timeLeft;
    if (data->timeLeft != 0) {
        if (self->variant == 0)
            SeraBeamCharge_DrawSparkRing(self, data);
        else
            SeraBeamCharge_DrawRadiatingRays(self, data);
        return;
    }
    if (self->variant == 0) {
        child = CreateStageObject();
        if (child != 0) {
            child->flags = 1;
            child->type = 0x2b;
            child->subtype = 0;
            child->variant = 0;
            child->spawnFlags |= 2;
            child->spawn.owner = data->owner;
        }
        if (data->owner->subPhase != 0)
            data->owner->subPhase = 2;
        point = SeraBeamCharge_GetPart7Point(self, data);
        self->position.components.x.value = point.x << 16;
        self->position.components.y.value = point.y << 16;
        self->position.components.z.value = point.z << 16;
        for (i = 0; i < 32; i++) {
            random = NEXT_RANDOM2();
            data->angles[i] = ((i << 7) + (random & 0x7f)) & ANGLE_MASK;
            random = NEXT_RANDOM2();
            data->radii[i] = (random & 0x7f) + 32;
            random = NEXT_RANDOM2();
            data->lengths[i] = (random & 0x7f) - 64;
        }
        data->timeLeft = 4;
        SeraBeamCharge_DrawLayeredGlow(self, data);
        ++self->state;
        return;
    }
    RemoveModel(self);
}

/* 0x800EDFD8 */
void SeraBeamCharge_FlickerUntilFired(Model *self, SeraParticleWork *data)
{
    uint8_t state = data->owner->subPhase;
    if (!state || state == 3)
        ++self->state;
    SeraBeamCharge_DrawFlickeringGlow(self, data);
}

/* 0x800EE028 */
void SeraBeamCharge_FadeOut(Model *self, SeraParticleWork *data)
{
    --data->timeLeft;
    if (data->timeLeft) {
        SeraBeamCharge_DrawFlickeringGlow(self, data);
        return;
    }
    RemoveModel(self);
}

/* The sparks' own data starts at rotation and runs past it. */
/* 0x800EF064 */
void UpdateSeraBeamFloorSparks(Model *self)
{
    g_seraBeamFloorSparksStates[self->state](self, (SeraParticleWork *)&self->rotation);
}

/* 0x800EEBC0 */
void DrawSeraLightTrail(Model *self, SeraLightTrailWork *trail)
{
    int matrix[8];
    VECTOR viewPosition;
    SVECTOR point, spot;
    ScreenPoint center;
    ScreenPoint left;
    ScreenPoint right;
    uint32_t idx;
    int remaining;
    int heading;
    int width;
    int halfWidth;
    int age;
    int16_t depth;
    uint32_t *packet;
    uint32_t color0;
    uint32_t *depthList;
    uint32_t color1;
    matrix[0] = 4096;
    matrix[1] = 0;
    matrix[2] = 4096;
    matrix[3] = 0;
    matrix[4] = 4096;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    idx = trail->head;
    point.x = trail->x[idx];
    point.y = trail->y[idx];
    point.z = trail->z[idx];
    gte_ldv0(&point);
    gte_rt();
    gte_stlvnl(&viewPosition);
    if (viewPosition.z > (int)(g_pointDrawDistance * 4))
        return;
    if (viewPosition.z < 48)
        return;
    gte_rtps();
    gte_stsxy(&center);
    if (!IN_WIDE_RANGE(center.x, 352, 1024)) /* widescreen */
        return;
    if ((uint16_t)(center.y + 136) > 1024)
        return;
    gte_SetRotMatrix(matrix);
    gte_SetTransMatrix(matrix);
    spot.x = viewPosition.x;
    spot.y = viewPosition.y;
    spot.z = viewPosition.z;
    gte_ldv0(&spot);
    gte_rtps();
    width = (uint16_t)trail->width << 4;
    spot.x = width + viewPosition.x;
    gte_stsxy(&center);
    gte_ldv0(&spot);
    gte_rtps();
    gte_stsxy(&left);
    halfWidth = (left.x - center.x < 0 ? center.x - left.x : left.x - center.x) << g_mapScaleShift;
    left.x = center.x - halfWidth;
    right.x = center.x + halfWidth;
    right.y = center.y;
    left.y = center.y;
    color0 = trail->colorStep * trail->count | 0x3a000000;
    packet = g_nextPacket;
    color1 = color0 - trail->colorStep;
    remaining = trail->count;
    while (remaining > 1) {
        idx = idx - 1 & 0xf;
        packet[1] = trail->drawMode;
        packet[2] = 0;
        packet[0] = PACKET_TAG(packet + 3, 2);
        packet[4] = packet[8] = packet[0xf] = packet[0x13] = 0x3a000000;
        packet[0xd] = color0;
        packet[6] = color0;
        packet[0x11] = color1;
        packet[10] = color1;
        memcpy(&packet[5], &left, sizeof(left));
        memcpy(&packet[0x10], &right, sizeof(right));
        CopyScreenPoint(&packet[0xe], &center); /* frame interpolation */
        CopyScreenPoint(&packet[7], &center); /* frame interpolation */
        gte_SetRotMatrix(&g_viewMatrix);
        gte_SetTransMatrix(&g_viewMatrix);
        heading = (uint16_t)trail->heading;
        age = trail->count - remaining;
        if ((signed char)self->spawn.settings.spawnSetting2 >= 9)
            age *= 4;
        spot.x = (age * SERA_COS(heading) >> 8) + trail->x[idx];
        spot.y = trail->y[idx] - age * trail->riseSpeed;
        spot.z = (age * SERA_SIN(heading) >> 8) + trail->z[idx];
        gte_ldv0(&spot);
        gte_rt();
        gte_stlvnl(&viewPosition);
        if (viewPosition.z > (int)(g_pointDrawDistance * 4))
            break;
        if (viewPosition.z < 48)
            break;
        gte_rtps();
        gte_stsxy(&center);
        if (!IN_WIDE_RANGE(center.x, 352, 1024)) /* widescreen */
            break;
        if ((uint16_t)(center.y + 136) > 1024)
            break;
        gte_SetRotMatrix(matrix);
        gte_SetTransMatrix(matrix);
        spot.x = viewPosition.x;
        spot.y = viewPosition.y;
        spot.z = viewPosition.z;
        gte_ldv0(&spot);
        gte_rtps();
        spot.x = width + viewPosition.x;
        gte_stsxy(&center);
        gte_ldv0(&spot);
        gte_rtps();
        depth = viewPosition.z >> 2;
        gte_stsxy(&left);
        halfWidth = (left.x - center.x < 0 ? center.x - left.x : left.x - center.x) << g_mapScaleShift;
        left.x = center.x - halfWidth;
        left.y = center.y;
        right.x = center.x + halfWidth;
        right.y = center.y;
        memcpy(&packet[9], &left, sizeof(left));
        memcpy(&packet[0x14], &right, sizeof(right));
        CopyScreenPoint(&packet[0x12], &center); /* frame interpolation */
        CopyScreenPoint(&packet[0xb], &center); /* frame interpolation */
        packet[3] = PACKET_TAG(packet + 0xc, 8);
        HOOK_QUAD_MADE_FROM(packet + 3, &packet[7], &packet[0xb]); /* frame interpolation */
        HOOK_QUAD_MADE_FROM(packet + 0xc, &packet[0xe], &packet[0x12]); /* frame interpolation */
        if (depth < 1)
            depth = 1;
        depthList = &g_orderingTable[depth];
        packet[0xc] = *depthList | 0x8000000;
        *depthList = PACKET_ADDRESS(packet);
        packet += 0x15;
        remaining--;
        width += (uint16_t)trail->width;
        color0 -= trail->colorStep;
        color1 -= trail->colorStep;
    }
    g_nextPacket = packet;
}
