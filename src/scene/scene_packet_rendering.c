#include "frame_counter.h"
#include "angles.h"
#include "compact_scene_work.h"
#include "effect_sprite.h"
#include "effect_light.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "packet_tags.h"
#include "player.h"
#include "position_spot.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_packet_rendering.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "gpu_primitives.h"
#include "draw_env.h"
#include "libgpu.h"
#include "entity_allocators.h"

/* 0x800ECCF0 */
void LeaveFlutterSceneEffectsTrailEveryOtherFrame(Unit *self)
{
    Unit *trail;
    unsigned variant;
    ((SceneSpriteKeyframeWork *)&self->data)->size = self->spawn.values.spawnValue;
    variant = self->variant;
    AdvanceSceneKeyframe(self, g_arcAndBounceKeyframes + variant * 16, &g_arcAndBounceKeyframeSettings[variant]);
    if (!(g_frameCounter & 1)) {
        trail = CreateStageUnit();
        if (trail) {
            trail->flags = 1;
            trail->type = 0x12;
            trail->subtype = 1;
            trail->variant = 3;
            *(PositionSpot *)&trail->position = *(PositionSpot *)&self->position;
        }
    }
    trail = CreateStageUnit();
    if (trail) {
        trail->flags = 1;
        trail->type = 0x12;
        trail->subtype = 1;
        trail->variant = 4;
        *(PositionSpot *)&trail->position = *(PositionSpot *)&self->position;
    }
}

/* 0x800ECEFC */
void AdvanceSceneKeyframe(Unit *unit, SpriteKeyframe *keyframes, void *params)
{
    SceneSpriteKeyframeWork *work = (SceneSpriteKeyframeWork *)&unit->data;
    SpriteKeyframe *keyframe = keyframes + work->frame;
    work->size += keyframe->sizeStep;
    work->angle += keyframe->angleStep;
    BuildAuxTexturedQuadPacket(unit, (unsigned int *)keyframe, params);
    --work->framesLeft;
    if (!work->framesLeft) {
        if (keyframe->next == 0xFF) {
            ENTITY_START_STATE(unit, 2);
            return;
        }
        if (keyframe->next == 0x80) {
            work->frame = 0;
            work->framesLeft = keyframes->frames;
            return;
        }
        ++work->frame;
        work->framesLeft = keyframes[work->frame].frames;
    }
}

/* 0x800F5C78 */
void QueueFlashSprite(Unit *self, CounterUnitData *data)
{
    uint32_t *packet = g_nextEffectPacket;
    unsigned brightness = (short)data->timer;
    ((EffectLight *)packet)->color = brightness * 4116 | 0xF0000000;
    ((EffectLight *)packet)->outerColor = 0x22000000;
    *(uint32_t *)&((EffectLight *)packet)->x = *(uint32_t *)&self->position.x;
    {
        int32_t z = (uint16_t)self->position.z | 0x20000;
        *(uint32_t *)&((EffectLight *)packet)->z = z;
        *(uint32_t *)&((EffectLight *)packet)->innerSize = 0x300000;
        ((EffectLight *)packet)->arcShape = 0x60004000;
    }
    packet += sizeof(EffectLight) / sizeof(*packet);
    g_nextEffectPacket = packet;
}

/* 0x800ECDF8 */
void DrawScreenTint(uint32_t color)
{
    uint32_t *packet;

    if (!color) {
        return;
    }
    if (DrawScreenTintUI(color, ((g_screenMode >> 1) + 1) * 0x140, (((g_screenMode + 1) >> 1) + 1) * 0xf0)) /* native UI */
        return; /* native UI */
    packet = g_nextPacket;
    PRIM_RGBC((TILE *)packet) = color | 0x62000000;
    ((TILE *)packet)->tag = 0x04000000;
    ((TILE *)packet)->y0 = 0;
    ((TILE *)packet)->x0 = 0;
    PRIM_WH((TILE *)packet) = ((g_screenMode >> 1) + 1) * 320 | (((((g_screenMode + 1) >> 1) + 1) * 240) << 16);
    addPrims(&g_currentDrawBuffer->orderingTable[3], packet, packet);
    packet += GPU_PACKET_WORDS(TILE);
    setDrawTPage(packet, 0, 1, 0x20);
    g_nextPacket = packet + GPU_PACKET_WORDS(DR_TPAGE);
    addPrims(&g_currentDrawBuffer->orderingTable[3], packet, packet);
}
