#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "model_part_transform_views.h"
#include "packet_tags.h"
#include "random.h"
#include "sera_beam_charge.h"
#include "sera_light_trail_work.h"
#include "sine_cosine_table.h"

/* 0x8010124C */
SeraParticleFunc g_seraBeamChargeStates[5] = {
    SeraBeamCharge_Init,    SeraBeamCharge_GatherSparks, SeraBeamCharge_GrowGlow, SeraBeamCharge_FlickerUntilFired,
    SeraBeamCharge_FadeOut,
};

extern void (*g_seraLightTrailStates[])(Model *self, SeraLightTrailWork *trail);

/* 0x800EDB44 */
void UpdateSeraBeamCharge(Model *self)
{
    g_seraBeamChargeStates[self->state](self, &((SeraBeamChargeModel *)self)->charge.particles);
}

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
