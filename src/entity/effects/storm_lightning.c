#include "ps1_libgte.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "map_piece.h"
#include "menu_data.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "storm_lightning_work.h"
#include "storm_lightning_states.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_allocators.h"
#include "screen_point.h"

/* 0x800EDF18 */
void UpdateStormLightning(Model *self)
{
    g_stormLightningStates[self->state](self, (StormLightningWork *)&self->position);
}

/* 0x800EE0DC */
void StormLightning_RunVariant(Model *self, StormLightningWork *data)
{
    g_stormLightningVariants[self->variant](self, data);
}

/* 0x800ED7A0 */
void StormLightning_DrawBolt(Model *self, StormLightningWork *data)
{
    uint32_t *packet;
    uint32_t *ot;
    int halfWidth;
    int length, widthScale, i, pointCount;
    struct {
        struct {
            int px, nx, py, ny;
        } normal;
        struct {
            short dx, dy;
        } delta;
        ScreenPoint screen[3];
        short depth;
    } work;
    short life;
    uint32_t color, link;
    uint32_t glowColor;
    work.depth = 0;
    self->step += 4;
    if (self->step > 16) {
        self->step = 16;
    }
    pointCount = self->step;
    i = self->phase;
    FIPointPiece(i, 0); /* frame interpolation */
    halfWidth = ProjectRenderVector(&data->pointStorage.points[i].x, 32, &work.depth);
    TransformPlayerRenderVector(&data->pointStorage.points[i].x, &work.screen[2].x);
    TransformPlayerRenderVector(&data->pointStorage.points[i + 1].x, &work.screen[1].x);
    work.delta.dx = work.screen[2].x - work.screen[1].x;
    work.delta.dy = work.screen[2].y - work.screen[1].y;
    length = SquareRoot0((uint32_t)(work.delta.dx * work.delta.dx) + (uint32_t)(work.delta.dy * work.delta.dy));
    if (length == 0) {
        length = 1;
    }
    widthScale = (halfWidth << 10) / length;
    work.normal.nx = (work.delta.dy * widthScale + 0x600) >> 10;
    work.normal.ny = (work.delta.dx * widthScale + 0x600) >> 10;
    for (i++; i < pointCount; i++) {
        work.normal.px = work.normal.nx;
        work.normal.py = work.normal.ny;
        CopyScreenPoint(&work.screen[1], &work.screen[2]); /* frame interpolation */
        FIPointPiece(i, 0); /* frame interpolation */
        halfWidth = ProjectRenderVector(&data->pointStorage.points[i].x, 32, &work.depth);
        TransformPlayerRenderVector(&data->pointStorage.points[i].x, &work.screen[2].x);
        work.delta.dx = work.screen[1].x - work.screen[2].x;
        work.delta.dy = work.screen[1].y - work.screen[2].y;
        length = SquareRoot0((uint32_t)(work.delta.dx * work.delta.dx) + (uint32_t)(work.delta.dy * work.delta.dy));
        if (length == 0) {
            length = 1;
        }
        widthScale = (halfWidth << 10) / length;
        work.normal.nx = (work.delta.dy * widthScale + 0x600) >> 10;
        work.normal.ny = (work.delta.dx * widthScale + 0x600) >> 10;
        life = data->pointStorage.points[i].life;
        color = (uint32_t)(int32_t)life << 16 | (uint32_t)(int32_t)life << 8 | (uint32_t)(int32_t)life;
        data->pointStorage.points[i].life = life - 16;
        if (data->pointStorage.points[i].life < 0) {
            data->pointStorage.points[i].life = 0;
            self->phase++;
        }
        if ((short)work.depth >= 96) {
            packet = g_nextPacket;
            ot = g_orderingTable + (short)work.depth;
            packet[0] = PACKET_TAG(packet + 10, 9);
            packet[1] = color | 0x2e000000;
            packet[2] = (uint32_t)(work.screen[1].y + work.normal.py) << 16 |
                        (((uint16_t)work.screen[1].x - (uint16_t)work.normal.px) & 0xffff);
            packet[4] = (uint32_t)(work.screen[1].y - work.normal.py) << 16 |
                        ((short)((uint16_t)work.screen[1].x + (uint16_t)work.normal.px) & 0xffff);
            packet[6] = (uint32_t)(work.screen[2].y + work.normal.ny) << 16 |
                        (((uint16_t)work.screen[2].x - (uint16_t)work.normal.nx) & 0xffff);
            packet[8] = (uint32_t)(work.screen[2].y - work.normal.ny) << 16 |
                        (((uint16_t)work.screen[2].x + (uint16_t)work.normal.nx) & 0xffff);
            if (i & 1) {
                packet[3] = 0x7d88c088;
                packet[5] = 0x2ec098;
                packet[7] = 0xdf88;
                packet[9] = 0xdf98;
            } else {
                packet[3] = 0x7d88a088;
                packet[5] = 0x2ea098;
                packet[7] = 0xbf88;
                packet[9] = 0xbf98;
            }
            HOOK_QUAD_MADE_FROM(packet, &work.screen[1], &work.screen[2]); /* frame interpolation */
            packet += 10;
            glowColor = (color >> 1) | 0x2e000000;
            link = *ot;
            packet[1] = glowColor;
            packet[0] = link | 0x9000000;
            packet[2] = (uint32_t)(work.screen[1].y + (work.normal.py * 2)) << 16 |
                        (((uint16_t)work.screen[1].x - ((uint16_t)work.normal.px * 2)) & 0xffff);
            packet[4] = (uint32_t)(work.screen[1].y - (work.normal.py * 2)) << 16 |
                        (((uint16_t)work.screen[1].x + ((uint16_t)work.normal.px * 2)) & 0xffff);
            packet[6] = (uint32_t)(work.screen[2].y + (work.normal.ny * 2)) << 16 |
                        (((uint16_t)work.screen[2].x - ((uint16_t)work.normal.nx * 2)) & 0xffff);
            packet[8] = (uint32_t)(work.screen[2].y - (work.normal.ny * 2)) << 16 |
                        (((uint16_t)work.screen[2].x + ((uint16_t)work.normal.nx * 2)) & 0xffff);
            if (i & 1) {
                packet[3] = 0x7d88c088;
                packet[5] = 0x2ec098;
                packet[7] = 0xdf88;
                packet[9] = 0xdf98;
            } else {
                packet[3] = 0x7d88a088;
                packet[5] = 0x2ea098;
                packet[7] = 0xbf88;
                packet[9] = 0xbf98;
            }
            HOOK_QUAD_MADE_FROM(packet, &work.screen[1], &work.screen[2]); /* frame interpolation */
            packet += 10;
            *ot = PACKET_ADDRESS(g_nextPacket);
            g_nextPacket = packet;
        }
    }
    if (self->phase >= 15) {
        RemoveModel(self);
    }
}

#include "random.h"
#include "struct_copies.h"

/* 0x800ED2C0 */
void StormLightning_Init(Model *self, StormLightningWork *data)
{
    int count;
    if (self->variant) {
        int16_t initialLife = 128;
        count = 15;
        do {
            data->pointStorage.points[count].life = initialLife;
        } while (--count >= 0);
        data->pointStorage.points[0].x = self->position.components.x.parts.units;
        data->pointStorage.points[0].y = self->position.components.y.parts.units;
        data->pointStorage.points[0].z = self->position.components.z.parts.units;
        for (count = 0; count < 15; ++count) {
            data->pointStorage.points[count + 1].x =
                (uint16_t)NEXT_RANDOM2() % 100 + data->pointStorage.points[count].x - 50;
            data->pointStorage.points[count + 1].y =
                (uint16_t)NEXT_RANDOM2() % 100 + data->pointStorage.points[count].y + 100;
            data->pointStorage.points[count + 1].z = NEXT_RANDOM2() % 100 + data->pointStorage.points[count].z - 50;
        }
    }
    self->state = 1;
    self->step = 0;
    self->phase = 0;
    data->age = 0;
}

/* 0x800ED5DC */
void StormLightning_SpawnBoltsAndFlash(Model *self, StormLightningWork *data)
{
    Model *childModel;
    Unit *childUnit;
    int i;
    if (data->age++ >= 30) {
        data->age = (uint16_t)NEXT_RANDOM2() % 30;
        childModel = CreateStageModel();
        if (childModel) {
            childModel->flags = 1;
            childModel->type = self->type;
            childModel->variant = 2;
            childModel->spawnFlags |= SPAWN_LATE_UPDATE;
            *(EffectPosition *)&childModel->position = *(EffectPosition *)&self->position;
            childModel->position.components.x.parts.units += (uint16_t)NEXT_RANDOM2() % 2048 - 1024;
            childModel->position.components.z.parts.units += (uint16_t)NEXT_RANDOM2() % 1024 - 512;
            *(uint32_t *)&childModel->spawn.spawnSettings = 0;
            childModel->position.components.y.parts.units -= 2048;
        }
        for (i = *(signed char *)&self->spawn.settings.spawnSetting;
             i < (*(signed char *)&self->spawn.settings.spawnSetting2); ++i) {
            childUnit = CreateCommonUnit();
            if (childUnit) {
                childUnit->flags = 1;
                childUnit->type = 2;
                childUnit->variant = 0;
                childUnit->spawnFlags |= SPAWN_LATE_UPDATE;
                childUnit->spawn.settings.spawnSetting = (uint8_t)i;
            }
        }
    }
}

/* 0x800ED484 */
void StormLightning_SpawnBolts(Model *self, StormLightningWork *data)
{
    Model *child;
    if (data->age++ >= 30) {
        data->age = (uint16_t)NEXT_RANDOM2() % 30;
        child = CreateStageModel();
        if (child) {
            child->flags = 1;
            child->type = self->type;
            child->variant = 2;
            child->spawnFlags |= SPAWN_LATE_UPDATE;
            *(EffectPosition *)&child->position = *(EffectPosition *)&self->position;
            child->position.components.x.parts.units += (uint16_t)NEXT_RANDOM2() % 2048 - 1024;
            child->position.components.z.parts.units += (uint16_t)NEXT_RANDOM2() % 2048 - 1024;
            *(uint32_t *)&child->spawn.spawnSettings = 0;
            child->position.components.y.parts.units -= 4096;
        }
    }
}
