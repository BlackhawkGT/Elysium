#include "ps1_libc.h"
#include "effect_ellipse.h"
#include "game_globals.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "packet_tags.h"
#include "cutscene_battle_effect.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "player.h"
#include "effect_sprite.h"
#include "game_macros.h"
#include "math_macros.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "units.h"
#include "entity_allocators.h"

/* 0x800E97D8 */
void CutsceneBattleEffect_SpawnExplosionTrail(Unit *self)
{
    ExplosionTrailData *trail;
    Unit *unit;
    EntityPosition point;
    trail = (ExplosionTrailData *)&self->data;
    if (self->state == 0) {
        ENTITY_START_STATE(self, 1);
        ZeroWordRange(trail, &self->data.words[3]);
        trail->x = (uint32_t)self->position.x << 16;
        trail->z = (uint32_t)self->position.y << 16;
        trail->dx = ((self->position.z - self->position.x) * 16) / (signed char)self->spawn.settings.spawnSetting;
        trail->dz = ((self->extra.endZ - self->position.y) * 16) / (signed char)self->spawn.settings.spawnSetting;
        trail->count = 0;
        trail->model = self->spawn.values.spawnValue2;
    } else {
        trail->x += (uint32_t)trail->dx << 12;
        trail->z += (uint32_t)trail->dz << 12;
    }
    if ((self->flags & ENTITY_VISIBLE) != 0 && (trail->count & 1) == 0) {
        unit = CreateStageUnit();
        if (unit != 0) {
            unit->flags = 3;
            unit->type = 7;
            unit->spawnFlags |= SPAWN_LATE_UPDATE;
            unit->variant = 0;
            point.x.value = trail->x;
            point.y.value = 0;
            point.z.value = trail->z;
            unit->position.x = trail->x >> 16;
            unit->position.y = FindFloorHeightAt(&point, 0, 0, 0xffff);
            unit->position.z = trail->z >> 16;
            unit->spawn.values.spawnValue = trail->model;
        }
    }
    if (++trail->count == (short)(signed char)self->spawn.settings.spawnSetting2) {
        RemoveUnit(self);
    }
}

/* 0x800F16C8 */
void CutsceneBattleEffect_ExpandingFlash(Unit *self)
{
    EllipseCenter center;
    EllipsePoint previousPoint;
    EllipsePoint point;
    uint32_t *ot;
    uint32_t *packet;
    uint32_t color;
    uint32_t radiusX;
    uint32_t radiusY;
    int i;
    if (self->state == 0) {
        TransformPlayerRenderVector(&self->position.x, &self->position.x);
        self->state++;
    }
    if (self->step == 8) {
        RemoveUnit(self);
        return;
    }
    radiusX = self->step * 32 + 176;
    color = ((8 - self->step) * 0xff) >> 3;
    radiusY = (radiusX * 3) >> 2;
    color |= (color << 7 & 0xff00) | (color << 14 & 0xff0000);
    ot = &g_currentDrawBuffer->orderingTable[2];
    packet = g_nextPacket;
    setlen(packet, 1);
    packet[1] = GPU_DRAW_MODE(0x3e, 1, 1);
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet += 2;
    center.x = self->position.x;
    center.y = self->position.y;
    previousPoint.x = center.x;
    previousPoint.y = radiusY + center.y;
    for (i = 0; i < 64; i++) {
        point.x = ((g_sinTable64[(i + 1) & 0x3f] * radiusX) >> 12) + center.x;
        point.y = ((g_cosTable64[(i + 1) & 0x3f] * radiusY) >> 12) + center.y;
        memcpy(packet + 2, &previousPoint, sizeof(EllipsePoint));
        memcpy(packet + 4, &center, sizeof(EllipsePoint));
        memcpy(packet + 6, &point, sizeof(EllipsePoint));
        packet[1] = 0x32000000;
        packet[3] = color;
        packet[5] = 0;
        packet[0] = PACKET_TAG(packet + 7, 6);
        packet += 7;
        previousPoint = point;
    }
    packet -= 7;
    packet[0] = PACKET_TAG(PACKET_AT((*ot) & 0xffffff), 6);
    *ot = PACKET_ADDRESS(g_nextPacket);
    packet += 7;
    g_nextPacket = packet;
    self->step++;
}

/* 0x800F0A90 */
void CutsceneBattleEffect_DriftingPuffs(Unit *self)
{
    int count;
    int frame;
    CutsceneBattleEffectData *data;
    int k;
    PaddedShortVector point;
    EffectSprite *packet;
    int distance;
    int textureU;
    int textureV;
    int brightness;
    int size;
    /* First the rise, then the size, each times the frames left. */
    int scaled;
    int forward;

    data = CUTSCENE_BATTLE_EFFECT_DATA(self);
    if (self->state == 0) {
        ENTITY_START_STATE(self, 1);
        ZeroWordRange(data, &self->data.words[3]);
        data->kind.fade.age = 0;
        data->kind.fade.lifetime = (signed char)self->spawn.settings.spawnSetting4;
        data->kind.fade.heading = (signed char)self->spawn.settings.spawnSetting << 4;
    }
    if (self->flags & ENTITY_VISIBLE) {
        k = 0;
        count = 0;
        packet = (EffectSprite *)g_nextEffectPacket;
        for (; k < 4; k++) {
            frame = data->kind.fade.age + k * 4;
            if (frame < data->kind.fade.lifetime) {
                distance = (data->kind.fade.lifetime - frame) * 32;
                scaled = distance * (signed char)self->spawn.settings.spawnSetting3;
                forward = distance * (signed char)self->spawn.settings.spawnSetting2;
                point.x = self->position.x;
                point.y = self->position.y;
                point.z = self->position.z;
                MoveShortPositionAtHeading(&point.x, data->kind.fade.heading, 0, scaled, forward);
                point.x <<= g_mapScaleShift;
                point.y <<= g_mapScaleShift;
                point.z <<= g_mapScaleShift;
                if (frame < 3) {
                    textureU = (frame & 3) * 0x30;
                    textureV = (frame >> 2 & 1) * 0x30;
                } else if (frame & 1) {
                    textureU = 0x90;
                    textureV = 0;
                } else {
                    textureU = 0;
                    textureV = 0x30;
                }
                brightness = (data->kind.fade.lifetime - ABS(data->kind.fade.lifetime - frame * 2)) * 32 /
                                 data->kind.fade.lifetime +
                             16;
                scaled = self->extra.size;
                scaled *= data->kind.fade.lifetime - frame;
                size = scaled / data->kind.fade.lifetime + 32;
                brightness = (brightness | ((brightness << 8) | (brightness << 16))) & 0xffffff;
                packet->colorCode = brightness | 0x2e000000;
                packet->xy = *(uint32_t *)&point.x;
                packet->z = point.z;
                packet->uv0Clut = 0x7c910000 | textureV << 8 | textureU;
                packet->uv1Tpage = 0x2e0000 | textureV << 8 | (textureU + 0x2f);
                packet->uv2 = ((textureV + 0x2f) << 8) | textureU;
                packet->uv3 = ((textureV + 0x2f) << 8) | (textureU + 0x2f);
                packet->sizeAngle = (((data->kind.fade.age << 6) & 0xfff) << 16) | size;
                packet->x3y3 = 0;
                FIEffectPlace(packet, k, 0); /* frame interpolation */
                packet++;
                count++;
            }
        }
        if (count == 0) {
            RemoveUnit(self);
            return;
        }
        g_nextEffectPacket = (uint32_t *)packet;
        data->kind.fade.age++;
    }
}
