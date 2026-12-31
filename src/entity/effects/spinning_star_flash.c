#include "draw_env.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_helpers.h"
#include "entity_views.h"
#include "event_scene_views.h"
#include "flares_and_glows.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "packet_tags.h"
#include "player.h"
#include "pulse_glow_work.h"
#include "random.h"
#include "screen_fade_tasks.h"
#include "spinning_star_flash_work.h"
#include "struct_copies.h"

/* 0x800EF560 */
void StartWithRandomDrift(Unit *flash)
{
    unsigned seed;

    g_starFlashData = (StarFlashData *)&flash->data;
    ZeroWordRange(g_starFlashData->words, &flash->data.words[3]);
    flash->flags &= ~ENTITY_VISIBLE;
    g_starFlashData->fields.size = flash->extra.size;
    g_starFlashData->fields.sceneCue = g_eventScene.cue;
    seed = NEXT_RANDOM2();
    if (seed & 1) {
        g_starFlashData->fields.spinSpeed = ((seed >> 1) & 3) + 6;
    } else {
        g_starFlashData->fields.spinSpeed = -(((seed >> 1) & 3) + 6);
    }
    g_starFlashData->fields.spinAngle = UNIT_PHASE_PAIR(flash);
    g_starFlashData->fields.unusedRandomByte = ((g_randomSeed >> 3) & 0x3f) + 64;
    flash->state = 1;
    UpdateSpinningStarFlash(flash);
}

/* The heading offset of the vertex being placed, kept in fast memory. */
#define headingVector (*(ResidualVector *)FAST_MEMORY(0x1F800128))

/* 0x800ECFB0 */
void UpdateSpinningStarFlash(Unit *self)
{
    ScreenPoint screen;
    ScreenPoint point;
    uint32_t size;
    short depth;
    uint32_t *packet;
    uint32_t color;
    uint32_t gray;
    uint32_t quarter;

    g_starFlashData = (StarFlashData *)&self->data;
    g_starFlashData->fields.frameCount++;
    if (g_starFlashData->fields.frameCount >= 32) {
        ENTITY_START_STATE(self, 2);
        return;
    }
    g_starFlashData->fields.spinAngle += g_starFlashData->fields.spinSpeed;
    if (self->spawn.spawnerPartPosition != 0) {
        g_workPoint.parts.x = (self->spawn.spawnerPartPosition->x >> g_mapScaleShift) + self->position.x;
        g_workPoint.parts.y = (self->spawn.spawnerPartPosition->y >> g_mapScaleShift) + self->position.y;
        g_workPoint.parts.z = (self->spawn.spawnerPartPosition->z >> g_mapScaleShift) + self->position.z;
    } else {
        g_workPoint.parts.x = self->position.x;
        g_workPoint.parts.y = self->position.y;
        g_workPoint.parts.z = self->position.z;
    }
    TransformPlayerRenderVector(&g_workPoint.parts.x, &screen.x);
    size = ProjectRenderVector(&g_workPoint.parts.x, g_starFlashData->fields.size, &depth);
    if (size == 0 || *(uint32_t *)&screen == 0x80008000) {
        return;
    }
    BeginFIStarFlash(self, &g_workPoint.parts.x); /* frame interpolation */
    packet = g_nextPacket;
    color = (rcossin_tbl[(g_starFlashData->fields.frameCount << 7) & 0x1f80] >> 5) & 0xff;
    color -= color >> 2;
    setDrawTPage(packet, 1, 1, 0x3e);
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet += 2;
    quarter = size >> 2;
    headingVector = MakeHeadingVectorXZ((short)g_starFlashData->fields.spinAngle, quarter);
    point.x = screen.x + headingVector.x;
    point.y = screen.y + headingVector.z;
    packet[2] = *(uint32_t *)&point;
    headingVector = MakeHeadingVectorXZ((short)(g_starFlashData->fields.spinAngle + 64), quarter);
    point.x = screen.x + headingVector.x;
    point.y = screen.y + headingVector.z;
    packet[4] = *(uint32_t *)&point;
    headingVector = MakeHeadingVectorXZ((short)g_starFlashData->fields.spinAngle, size);
    point.x = screen.x + headingVector.x;
    point.y = screen.y + headingVector.z;
    packet[6] = *(uint32_t *)&point;
    headingVector = MakeHeadingVectorXZ((short)(g_starFlashData->fields.spinAngle + 64), size);
    point.x = screen.x + headingVector.x;
    point.y = screen.y + headingVector.z;
    packet[8] = *(uint32_t *)&point;
    PRIM_RGBC((POLY_G4 *)packet) = 0x3a000000 | color | (color << 8) | (color << 16);
    packet[0] = PACKET_TAG(packet + 9, 8);
    gray = color | (color << 8) | (color << 16);
    packet[3] = gray;
    packet[5] = 0;
    packet[7] = 0;
    packet += 9;
    headingVector = MakeHeadingVectorXZ((short)g_starFlashData->fields.spinAngle, size >> 3);
    point.x = screen.x + headingVector.x;
    point.y = screen.y + headingVector.z;
    packet[2] = *(uint32_t *)&point;
    headingVector = MakeHeadingVectorXZ((short)(g_starFlashData->fields.spinAngle + 64), size >> 3);
    point.x = screen.x + headingVector.x;
    point.y = screen.y + headingVector.z;
    packet[4] = *(uint32_t *)&point;
    headingVector = MakeHeadingVectorXZ((short)g_starFlashData->fields.spinAngle, quarter);
    point.x = screen.x + headingVector.x;
    point.y = screen.y + headingVector.z;
    packet[6] = *(uint32_t *)&point;
    headingVector = MakeHeadingVectorXZ((short)(g_starFlashData->fields.spinAngle + 64), quarter);
    point.x = screen.x + headingVector.x;
    point.y = screen.y + headingVector.z;
    packet[1] = 0x3a000000;
    packet[3] = 0;
    packet[5] = gray;
    packet[7] = gray;
    packet[8] = *(uint32_t *)&point;
    packet[0] = g_currentDrawBuffer->orderingTable[3] | 0x8000000;
    g_currentDrawBuffer->orderingTable[3] = PACKET_ADDRESS(g_nextPacket);
    packet += 9;
    g_nextPacket = packet;
    EndFIStarFlash(); /* frame interpolation */
    if (g_starFlashData->fields.sceneCue != g_eventScene.cue) {
        ENTITY_START_STATE(self, 2);
    }
}

/* 0x800EF480 */
void SpawnSpinningStarFlash(Unit *source)
{
    Unit *unit;
    uint32_t seed;
    uint16_t size;
    unit = CreateStageUnit();
    if (unit != 0) {
        unit->flags = 1;
        unit->type = 0x19;
        unit->subtype = 4;
        unit->spawnFlags |= SPAWN_LATE_UPDATE;
        unit->spawn.owner = source->spawn.owner;
        unit->position.x = source->position.x;
        unit->position.y = source->position.y;
        unit->position.z = source->position.z;
        size = g_sparkingGlowData->size;
        seed = NEXT_RANDOM2();
        unit->extra.size = size + 32 + (seed & 0x1f);
        if ((source->variant & 0x80) != 0) {
            ENTITY_START_PHASE(unit, ((seed >> 5) & 0x3ff) + 2048);
            return;
        }
        ENTITY_START_PHASE(unit, (seed >> 5) & 0xfff);
    }
}
