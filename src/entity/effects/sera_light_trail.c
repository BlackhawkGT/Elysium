#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "model_part_transform_views.h"
#include "packet_tags.h"
#include "random.h"
#include "sera_light_trail_work.h"
#include "sera_ray_drawing.h"
#include "sine_cosine_table.h"
#include <INLINE_C.H>

extern void (*g_seraLightTrailStates[])(Model *self, SeraLightTrailWork *trail);

/* 0x800EE7F0 */
void UpdateSeraLightTrail(Model *self)
{
    g_seraLightTrailStates[self->state](self, (SeraLightTrailWork *)&self->rotation);
}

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

/* 0x800EE82C */
void SeraLightTrail_Init(Model *self, SeraLightTrailWork *trail)
{
    uint32_t random;
    uint8_t headingSetting;
    uint8_t *owner;
    short partPosition[3];
    short localPoint[3];
    owner = (uint8_t *)&g_actors[(signed char)self->spawn.settings.spawnSetting - ACTOR_FIRST_INDEX];
    trail->head = 0;
    trail->count = 0;
    random = NEXT_RANDOM2();
    trail->riseSpeed = (random & 0xf) + 32;
    headingSetting = self->spawn.settings.spawnSetting4;
    random = g_randomSeed = NEXT_RANDOM_SEED2(random);
    trail->heading = ((int)((uint32_t)headingSetting << 24) >> 18) + (random & 0x3f) - 32;
    self->spawn.values.spawnValue2 = (signed char)self->spawn.settings.spawnSetting3 << 4;
    localPoint[0] = 0;
    localPoint[1] = 0;
    localPoint[2] = 0;
    TransformPointByModelPart(owner, (signed char)self->spawn.settings.spawnSetting2, localPoint, partPosition);
    trail->x[0] = partPosition[0];
    trail->y[0] = partPosition[1];
    trail->z[0] = partPosition[2];
    trail->colorStep = 0x60606;
    trail->width = 1;
    self->state++;
    trail->drawMode = 0xe1000260;
    DrawSeraLightTrail(self, trail);
    trail->drawMode = 0xe1000220;
    DrawSeraLightTrail(self, trail);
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
