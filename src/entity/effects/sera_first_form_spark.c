#include "angles.h"
#include "common_model_functions.h"
#include "common_model_work_views.h"
#include "effect_functions.h"
#include "effect_sprite.h"
#include "entity.h"
#include "event_scene_views.h"
#include "explosion_particles.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "packet_tags.h"
#include "parachute_cord_drawing.h"
#include "pickup_states.h"
#include "player.h"
#include "random.h"
#include "rotating_ice_blade_functions.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "sera_first_form_spark_work.h"
#include "sera_first_form_sparks.h"
#include "sera_laser_beam.h"
#include "sera_ray_drawing.h"
#include "sky_effects.h"
#include "state_tables.h"
#include "struct_copies.h"
#include <INLINE_C.H>

/* 0x800EF218 */
void SeraFirstFormSpark_Init(Model *self, uint8_t *sparks)
{
    uint8_t speedMask;
    uint8_t minSpeed;
    uint8_t lifetime;
    uint32_t i;
    int basePitch;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    speedMask = g_seraFirstFormSparkSettings[self->variant].speedMask;
    minSpeed = g_seraFirstFormSparkSettings[self->variant].minSpeed;
    self->step = g_seraFirstFormSparkSettings[self->variant].count;
    lifetime = g_seraFirstFormSparkSettings[self->variant].lifetime;
    self->subPhase = lifetime;
    self->phase = lifetime;
    for (i = 0; i < self->step; i++) {
        basePitch = *(short *)&self->spawn.settings.spawnSetting;
        sparks[i] = ((NEXT_RANDOM2() >> 4 & 0x1ff) + basePitch) >> 4;
        sparks[i + 32] = (*(short *)&self->spawn.settings.spawnSetting3 + (NEXT_RANDOM2() >> 8 & 0x1ff) - 2048) >> 4;
        sparks[i + 64] = minSpeed + (speedMask & (uint8_t)(NEXT_RANDOM2() >> 12));
    }
    DrawSeraFirstFormSparkTriangles(self, sparks);
    self->state++;
}

/* 0x800EF368 */
void SeraFirstFormSpark_DrawUntilDone(Model *self, uint8_t *sparks)
{
    if (self->phase) {
        --self->phase;
        DrawSeraFirstFormSparkTriangles(self, sparks);
        return;
    }
    RemoveModel(self);
}

/* The scale bytes hold this effect's timer and particle count. */
/* 0x800EF3D4 */
void SeraSceneSparks_ChooseSceneEffect(Model *self)
{
    SeraFirstFormSparkWork *work = SERA_FIRST_FORM_SPARK_WORK(self);
    self->flags &= ~ENTITY_VISIBLE;
    work->sparkCount = 0;
    work->timer = 0;
    switch (self->statsRow) {
        case 0:
            ENTITY_START_STATE(self, 1);
            return;
        case 1:
            ENTITY_START_STATE(self, 2);
            return;
        case 2:
            ENTITY_START_STATE(self, 3);
            return;
        case 3:
            ENTITY_START_STATE(self, 4);
            return;
        case 4:
            ENTITY_START_STATE(self, 5);
    }
}

/* 0x800EF3A8 */
void DrawSeraFirstFormSparkTriangles(Model *self, uint8_t *angles)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[32];
    uint32_t brightness;
    LongVector rotated;
    PaddedShortVector tip, foot;
    EntityRotation direction;
    unsigned short screen[4];
    short depth;
    short length;
    uint32_t *ot;
    uint32_t *packet;
    int i;
    int angleGap;
    tip.x = self->position.components.x.parts.units;
    tip.y = self->position.components.y.parts.units;
    tip.z = self->position.components.z.parts.units;
    TransformPlayerRenderVector(&tip.x, screen);
    gte_ldv2(&tip);
    brightness = (g_seraFirstFormSparkSettings[self->variant].brightness * (self->phase << 4)) >> 8;
    if (brightness > 0xff) {
        brightness = 0xff;
    }
    length = g_seraFirstFormSparkSettings[self->variant].length;
    packet = g_nextPacket;
    direction.roll = 0;
    for (i = 0; i < self->step; i++) {
        angleGap = (angles[i] - 192) & 0xff;
        if ((angleGap < 0 ? -angleGap : angleGap) > 2) {
            if (((angles[i] + 64) & 0xff) <= 128) {
                angles[i] -= 2;
            } else {
                angles[i] += 2;
            }
        } else {
            angles[i] = 192;
        }
        direction.pitch = angles[i] << 4;
        direction.heading = angles[i + 32] << 4;
        rotated = RotateVectorYXZ(&direction, 0, 0, (self->subPhase - self->phase + 1) * angles[i + 64] * 16 + length);
        tip.x = ((short)(rotated.x >> 16) << g_mapScaleShift) + self->position.components.x.parts.units;
        tip.y = self->position.components.y.parts.units + ((short)(rotated.y >> 16) << g_mapScaleShift);
        tip.z = self->position.components.z.parts.units + ((short)(rotated.z >> 16) << g_mapScaleShift);
        rotated = RotateVectorYXZ(&direction, 0, 0, (self->subPhase - self->phase + 1) * angles[i + 64] * 16);
        foot.x = ((short)(rotated.x >> 16) << g_mapScaleShift) + self->position.components.x.parts.units;
        foot.y = ((short)(rotated.y >> 16) << g_mapScaleShift) + self->position.components.y.parts.units;
        foot.z = self->position.components.z.parts.units + ((short)(rotated.z >> 16) << g_mapScaleShift);
        {
            uint32_t green = brightness << 8;
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            gte_ldv3(&tip, &foot, &foot);
            packet[4] = green | 0x52000000 | brightness;
            packet[6] = brightness;
            gte_rtpt_b();
            packet[1] = 0xe1000220;
            packet[2] = 0;
            packet[0] = PACKET_TAG(packet + 3, 2);
            gte_stsxy01(packet + 5, packet + 7);
            gte_stszotz(&depth);
            if (depth <= g_pointDrawDistance && depth >= 48) {
                ot = &g_orderingTable[depth];
                packet[3] = *ot | 0x4000000;
                *ot = PACKET_ADDRESS(packet);
                packet += 8;
            }
        }
    }
    g_nextPacket = packet;
}

extern void (*g_seraFirstFormSparkStates[])(Model *self, uint8_t *sparks);

/* 0x800EF1DC */
void UpdateSeraFirstFormSpark(Model *self)
{
    g_seraFirstFormSparkStates[self->state](self, COMMON_MODEL_WORK_DATA(self)->hitSparks.work);
}
