#include "common_unit_work.h"
#include "cutscene_battle_chain.h"
#include "cutscene_battle_effect.h"
#include "cutscene_battle_effect_rising_cloud_streak.h"
#include "drache_ships.h"
#include "effect_ellipse.h"
#include "effect_light.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"
#include "entity_variant_dispatch.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "main_resource_sound_dispatch.h"
#include "math_macros.h"
#include "model_part_group.h"
#include "models_misc.h"
#include "packet_tags.h"
#include "player.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "units.h"
#include "world_functions.h"
#include "zimmerman_glyde_gun.h"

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

/* 0x800EB2BC */
void CutsceneBattleEffect_SmokePuff(Unit *self)
{
    TrailState *trail;
    RotatedVector velocity;
    EntityRotation direction;
    int brightness;
    uint32_t frameUV;
    uint32_t *packet;

    trail = (TrailState *)&self->data;
    if (self->state == 0) {
        ENTITY_START_STATE(self, 1);
        ZeroWordRange(trail, &self->data.words[3]);
        trail->age = 0;
        trail->lifetime = (signed char)self->spawn.settings.spawnSetting2 << 3;
        direction.pitch = 0;
        direction.heading = self->extra.heading;
        direction.roll = 0;
        velocity = RotateVectorYXZ(
            &direction, 0, g_cutsceneBattleEffectSmokePuffStyles[(signed char)self->spawn.settings.spawnSetting].a,
            g_cutsceneBattleEffectSmokePuffStyles[(signed char)self->spawn.settings.spawnSetting].b);
        trail->vx = velocity.x >> 16;
        trail->vy = velocity.y >> 16;
        trail->vz = velocity.z >> 16;
        trail->size = g_cutsceneBattleEffectSmokePuffStyles[(signed char)self->spawn.settings.spawnSetting].startSize;
    } else {
        self->position.x += trail->vx;
        self->position.y += trail->vy;
        self->position.z += trail->vz;
        trail->size += g_cutsceneBattleEffectSmokePuffStyles[(signed char)self->spawn.settings.spawnSetting].sizeStep;
    }
    frameUV = trail->age / (signed char)self->spawn.settings.spawnSetting2;
    frameUV = (frameUV < 4 ? 0 : 0x3000) | (frameUV & 3) * 48;
    brightness = ((trail->lifetime - trail->age) << 7) / trail->lifetime;
    packet = g_nextEffectPacket;
    packet[1] = brightness | (brightness << 8 | brightness << 16) | 0x2E000000;
    packet[2] = ((uint16_t)self->position.y << 16) | (self->position.x & 0xffff);
    packet[4] = self->position.z;
    packet[3] = frameUV + 0x7C930000;
    packet[5] = frameUV + 0x4E002F;
    packet[7] = frameUV + 0x2F00;
    packet[9] = frameUV + 0x2F2F;
    packet[6] = trail->size | ((trail->age << 2) & 0xFFF) << 16;
    packet[8] = 0;
    packet += 10;
    g_nextEffectPacket = packet;
    if (++trail->age == trail->lifetime) {
        RemoveUnit(self);
    }
}

/* 0x800F0DC0 */
void CutsceneBattleEffect_FlickeringGlow(Unit *self)
{
    CutsceneBattleEffectData *data;
    data = CUTSCENE_BATTLE_EFFECT_DATA(self);
    if (self->state == 0) {
        ENTITY_START_STATE(self, 1);
        ZeroWordRange(data, &self->data.words[3]);
        if ((signed char)self->spawn.settings.spawnSetting != 0) {
            data->kind.follow.owner = GetEntityByHandle((signed char)self->spawn.settings.spawnSetting);
        }
        data->kind.follow.x = 0;
        data->kind.follow.y =
            (signed char)self->spawn.settings.spawnSetting3 != 0 ? (signed char)self->spawn.settings.spawnSetting3 : 2;
        data->kind.follow.colorCode =
            (((signed char)self->spawn.settings.spawnSetting2 << 20) & 0x0fff0000) | (uint16_t)self->extra.color;
    }
    if (self->flags & ENTITY_VISIBLE) {
        int bob;
        int glowSize;
        uint32_t textureU;
        PaddedShortVector position;
        uint32_t *packet;
        switch ((data->kind.follow.x + (signed char)self->spawn.settings.spawnSetting4) & 3) {
            case 1:
                bob = 3;
                glowSize = 16;
                textureU = 0xc0;
                break;
            case 0:
                bob = 0;
                glowSize = 24;
                textureU = 0xa0;
                break;
            case 2:
                bob = 0;
                glowSize = 24;
                textureU = 0xa0;
                break;
            default:
                bob = -3;
                glowSize = 16;
                textureU = 0xc0;
                break;
        }
        position.x = self->position.x << g_mapScaleShift;
        position.y = (self->position.y + bob) << g_mapScaleShift;
        position.z = self->position.z << g_mapScaleShift;
        position.pad = 0;
        PlaySoundAtShortPosition(SOUND_MISSILE_LAUNCH, &self->position.x);
        packet = g_nextEffectPacket;
        packet[2] = *(uint32_t *)&position.x;
        packet[1] = 0x2e808080;
        packet[4] = *(uint32_t *)&position.z;
        packet[3] = textureU | 0x7dd28000;
        packet[5] = (textureU + 0x1f) | 0x2e8000;
        packet[7] = textureU | 0x9f00;
        packet[9] = (textureU + 0x1f) | 0x9f00;
        packet[6] = data->kind.follow.colorCode;
        packet[8] = 0;
        packet += 10;
        packet[1] = 0xf0000040;
        packet[3] = 0x22000000;
        packet[2] = *(uint32_t *)&position.x;
        packet[4] = *(uint32_t *)&position.z | 0x20000;
        packet[5] = glowSize << 16;
        packet[0] = 0x4000;
        packet += 6;
        g_nextEffectPacket = packet;
    }
    data->kind.follow.x++;
    if (data->kind.follow.y > 0 && data->kind.follow.x == data->kind.follow.y) {
        RemoveUnit(self);
        return;
    }
    if ((signed char)self->spawn.settings.spawnSetting != 0) {
        EntityBody *owner = data->kind.follow.owner;
        MoveShortPositionAtHeading(&self->position.x, owner->rotation.heading, owner->velocity.x, owner->velocity.y,
                                   owner->velocity.z);
    }
}

/* 0x800EB064 */
void CutsceneBattleEffect_BeamShot(Unit *self)
{
    EntityBody *owner;
    LongVector rotatedPoint;
    StreakState *data;
    uint32_t i;
    short size;
    EffectSprite *packet;
    PaddedShortVector point;

    data = (StreakState *)&self->data;
    if (self->state == 0) {
        ENTITY_START_STATE(self, 1);
        ZeroWordRange(data, &self->data.words[3]);
        owner = GetEntityByHandle((signed char)self->spawn.settings.spawnSetting);
        rotatedPoint = RotateVectorYXZ(&owner->rotation, 0, 0, -512);
        data->velocity.x = rotatedPoint.x >> 16;
        data->velocity.y = rotatedPoint.y >> 16;
        data->velocity.z = rotatedPoint.z >> 16;
        rotatedPoint = RotateVectorYXZ(&owner->rotation, 0, 0, 16);
        data->spacing.x = rotatedPoint.x >> 16;
        data->spacing.y = rotatedPoint.y >> 16;
        data->spacing.z = rotatedPoint.z >> 16;
        data->age = 0;
    } else {
        self->position.x += data->velocity.x;
        self->position.y += data->velocity.y;
        self->position.z += data->velocity.z;
    }
    point = *(PaddedShortVector *)&self->position;
    packet = (EffectSprite *)g_nextEffectPacket;
    size = 32;
    for (i = 0; i < 8; i++) {
        packet->colorCode = 0x2e404040;
        packet->xy = ((point.y & 0xffff) << 16) | (point.x & 0xffff);
        packet->z = point.z;
        packet->uv0Clut = 0x7d902020;
        packet->uv1Tpage = 0x2f203f;
        packet->uv2 = 0x3f20;
        packet->uv3 = 0x3f3f;
        packet->sizeAngle = size;
        packet->x3y3 = 0;
        packet++;
        point.x += (data->spacing.x * size) >> 1;
        point.y += (data->spacing.y * size) >> 1;
        point.z += (data->spacing.z * size) >> 1;
        size -= 4;
    }
    g_nextEffectPacket = (uint32_t *)packet;
    if (++data->age == 32) {
        RemoveUnit(self);
    }
}

/* 0x800F00F4 */
void CutsceneBattleEffect_FallingDebris(Unit *self)
{
    CutsceneBattleEffectData *data;
    int brightness;
    EffectSprite *packet;
    data = CUTSCENE_BATTLE_EFFECT_DATA(self);
    if (self->state == 0) {
        ENTITY_START_STATE(self, 1);
        ZeroWordRange(data, &self->data.words[3]);
        data->kind.fade.age = 0;
        data->kind.fade.lifetime = (signed char)self->spawn.settings.spawnSetting4;
        data->kind.follow.x = (short)(signed char)self->spawn.settings.spawnSetting << 4;
        data->kind.frames.frame = 0;
        data->kind.frames.frameCount = (g_trigComponentPairs[self->spawn.settings.spawnSetting & 0x7f].c & 3) + 4;
        data->kind.fade.speed = (short)(signed char)self->spawn.settings.spawnSetting3 << 5;
        data->kind.fade.rise = (short)(signed char)self->spawn.settings.spawnSetting2 << 5;
        data->kind.follow.sizeAngle = (self->extra.color & 0xff00) << 12 | *(uint8_t *)&self->extra.color;
    }
    if (data->kind.fade.age == data->kind.fade.lifetime) {
        RemoveUnit(self);
        return;
    }
    if (self->step == 0) {
        brightness = 96;
        MoveShortPositionAtHeading(&self->position.x, 224, 0, data->kind.fade.speed >> 5, data->kind.fade.rise >> 3);
        if (++data->kind.frames.frame == data->kind.frames.frameCount) {
            self->step++;
        }
    } else {
        MoveShortPositionAtHeading(&self->position.x, data->kind.follow.x, 0, data->kind.fade.speed,
                                   data->kind.fade.rise);
        brightness = ((data->kind.fade.lifetime - data->kind.fade.age) * 96) / data->kind.fade.lifetime;
        data->kind.fade.age++;
    }
    brightness |= brightness << 8 | brightness << 16;
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        packet = (EffectSprite *)g_nextEffectPacket;
        packet->colorCode = brightness | 0x2e000000;
        packet->xy = (((uint32_t)self->position.x << g_mapScaleShift) & 0xffff) |
                     ((uint32_t)self->position.y << g_mapScaleShift << 16);
        packet->z = (self->position.z << g_mapScaleShift) & 0xffff;
        packet->uv0Clut = 0x7c850000;
        packet->uv1Tpage = 0x39002f;
        packet->uv2 = 0x2f00;
        packet->uv3 = 0x2f2f;
        packet->sizeAngle = data->kind.follow.sizeAngle;
        packet->x3y3 = 0;
        packet++;
        g_nextEffectPacket = (uint32_t *)packet;
    }
}

/* 0x800F06E4 */
void CutsceneBattleEffect_CloudStreak(Unit *self)
{
    uint32_t side;
    ChainSpacing *style;
    ChainPoint point;
    CutsceneBattleEffectData *data;
    EffectSprite *packet;
    int brightness;
    int remaining;
    uint32_t segment;
    uint32_t shade;
    int frameUV;
    int spacing;
    short age;

    data = CUTSCENE_BATTLE_EFFECT_DATA(self);
    if (self->state == 0) {
        ENTITY_START_STATE(self, 1);
        ZeroWordRange(data, &self->data.words[3]);
        data->kind.fade.age = 0;
        data->kind.fade.lifetime = (signed char)self->spawn.settings.spawnSetting2 << 2;
    }
    style = &g_cutsceneBattleEffectCloudStreakStyles[(signed char)self->spawn.settings.spawnSetting];
    MoveShortPositionAtHeading(&self->position.x, self->extra.heading, 0, 0, style->speed);
    age = data->kind.fade.age;
    packet = (EffectSprite *)g_nextEffectPacket;
    if (age < 16) {
        brightness = 16;
        if ((signed char)self->spawn.settings.spawnSetting3 != 0) {
            brightness = age * 2;
        }
    } else {
        remaining = data->kind.fade.lifetime - age;
        brightness = 16;
        if (remaining < brightness) {
            brightness = remaining;
        }
    }
    for (side = 0; side < 2; side++) {
        point.x = self->position.x;
        point.y = self->position.y;
        point.z = self->position.z;
        if (side == 0) {
            segment = 0;
            spacing = style->spacing;
        } else {
            spacing = style->spacing - style->spacingStep;
            segment = 1;
            MoveShortPositionAtHeading(&point.x, self->extra.heading, 0, 0, spacing * 8);
        }
        for (; segment < 8; segment++) {
            shade = (brightness * (8 - segment)) >> 3;
            shade |= (shade << 8) | (shade << 16);
            frameUV = g_cutsceneBattleEffectCloudStreakFrameUVs[(segment + (data->kind.fade.age >> 2)) & 3];
            packet->colorCode = shade | 0x2e000000;
            packet->xy = ((uint32_t)(uint16_t)point.y << 16) | (uint16_t)point.x;
            packet->z = point.z;
            packet->uv0Clut = frameUV + 0x7c910030;
            packet->uv1Tpage = frameUV + 0x2e005f;
            packet->uv2 = frameUV + 0x2f30;
            packet->uv3 = frameUV + 0x2f5f;
            packet->sizeAngle = spacing;
            packet->x3y3 = 0;
            packet++;
            spacing -= style->spacingStep - (self->spawn.settings.spawnSetting4 & 0xf);
            MoveShortPositionAtHeading(&point.x, self->extra.heading, 0, 0, side == 0 ? -(spacing * 8) : spacing * 8);
        }
    }
    g_nextEffectPacket = (uint32_t *)packet;
    if (++data->kind.fade.age == data->kind.fade.lifetime) {
        RemoveUnit(self);
    }
}

/* 0x800F0E60 */
void CutsceneBattleEffect_ChargeGlow(Unit *self)
{
    LongVector rotatedPoint;
    CutsceneBattleEffectData *data;
    PartPosition *partPosition;
    EntityBody *owner;
    uint32_t *packet;
    uint32_t spriteCount, i, color, mode;
    data = CUTSCENE_BATTLE_EFFECT_DATA(self);
    if (self->state == 0) {
        int localX, localY, localZ;
        ENTITY_START_STATE(self, 1);
        ZeroWordRange(data, &self->data.words[3]);
        owner = GetEntityByHandle(*(signed char *)&self->spawn.settings.spawnSetting);
        localX = 512 - (NEXT_RANDOM2() & 0x3ff);
        localY = 512 - (NEXT_RANDOM2() & 0x3ff);
        localZ = (NEXT_RANDOM2() & 0x3ff) - 1152;
        rotatedPoint = RotateVectorYXZ(&owner->rotation, localX, localY, localZ);
        data->kind.follow.x = rotatedPoint.x >> 16;
        data->kind.follow.y = rotatedPoint.y >> 16;
        data->kind.fade.speed = rotatedPoint.z >> 16;
        data->kind.fade.age = 0;
    }
    owner = GetEntityByHandle(*(signed char *)&self->spawn.settings.spawnSetting);
    rotatedPoint = RotateVectorYXZ(&owner->rotation, 0, 0, -1568);
    partPosition = &((ModelPartGroup *)GetModelPartGroup(owner, 0))->positions[0];
    self->position.x = (rotatedPoint.x >> 16) + partPosition->x;
    self->position.y = (rotatedPoint.y >> 16) + partPosition->y;
    self->position.z = (rotatedPoint.z >> 16) + partPosition->z;
    if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
        color = (data->kind.fade.age << 6) / 20 + 8;
        mode = (data->kind.fade.age * 24) / 20;
        spriteCount = 6;
    } else {
        self->position.x += (data->kind.follow.x * (8 - data->kind.fade.age)) / 8;
        self->position.y += (data->kind.follow.y * (8 - data->kind.fade.age)) / 8;
        self->position.z += (data->kind.fade.speed * (8 - data->kind.fade.age)) / 8;
        mode = 2;
        spriteCount = 1;
        color = ((4 - data->kind.fade.age) * 16) / 4 + 0x20;
    }
    color = (color << 8 | color << 16) | color;
    packet = g_nextEffectPacket;
    for (i = 0; i < spriteCount; i++) {
        packet[1] = color | 0x2e000000;
        packet[2] = ((uint16_t)self->position.y << 16) | (self->position.x & 0xffff);
        packet[4] = self->position.z;
        packet[3] = 0x7d902020;
        packet[5] = 0x2f203f;
        packet[7] = 0x3f20;
        packet[9] = 0x3f3f;
        packet[6] = mode;
        packet[8] = 0;
        packet += 10;
        if (mode > 3)
            mode -= 3;
    }
    g_nextEffectPacket = packet;
    ++data->kind.fade.age;
    if (data->kind.fade.age == ((signed char)self->spawn.settings.spawnSetting2 == 0 ? 20 : 8))
        RemoveUnit(self);
}

/* 0x800F0C90 */
void CutsceneBattleEffect_GunShot(Unit *self)
{
    CutsceneBattleEffectData *data;
    uint8_t *packet;
    LongVector rotationOutput;
    EntityBody *owner;
    data = CUTSCENE_BATTLE_EFFECT_DATA(self);
    if (self->state == 0) {
        ENTITY_START_STATE(self, 1);
        ZeroWordRange(data, &self->data.words[3]);
        owner = GetEntityByHandle((signed char)self->spawn.settings.spawnSetting);
        rotationOutput = RotateVectorYXZ(&owner->rotation, 0, 0, -1024);
        data->kind.follow.x = rotationOutput.x >> 16;
        data->kind.follow.y = rotationOutput.y >> 16;
        data->kind.fade.speed = rotationOutput.z >> 16;
        data->kind.fade.age = 0;
    } else {
        self->position.x += data->kind.follow.x;
        self->position.y += data->kind.follow.y;
        self->position.z += data->kind.fade.speed;
    }
    packet = (uint8_t *)g_nextEffectPacket;
    ((EffectSprite *)packet)->colorCode = 0x2ec04040;
    ((EffectSprite *)packet)->xy = ((uint32_t)(uint16_t)self->position.y << 16) | ((uint32_t)self->position.x & 0xffff);
    ((EffectSprite *)packet)->z = self->position.z;
    ((EffectSprite *)packet)->uv0Clut = 0x7c112000;
    ((EffectSprite *)packet)->uv1Tpage = 0x2f201f;
    ((EffectSprite *)packet)->uv2 = 0x3f00;
    ((EffectSprite *)packet)->uv3 = 0x3f1f;
    ((EffectSprite *)packet)->sizeAngle = (((uint32_t)data->kind.fade.age << 23) & 0x0fff0000) | 0x60;
    ((EffectSprite *)packet)->x3y3 = 0;
    packet += 0x28;
    ((EffectLight *)packet)->color = 0xf0802020;
    ((EffectLight *)packet)->outerColor = 0x22000000;
    *(int *)&((EffectLight *)packet)->x = (uint16_t)self->position.x | ((uint32_t)self->position.y << 16);
    *(int *)&((EffectLight *)packet)->z = (uint16_t)self->position.z | 0x20000;
    *(int *)&((EffectLight *)packet)->innerSize = 0x500000;
    ((EffectLight *)packet)->arcShape = 0x4000;
    *(uint8_t **)&g_nextEffectPacket = packet + 0x18;
    if (++data->kind.fade.age == 16) {
        RemoveUnit(self);
    }
}

/* 0x800EA83C */
void CutsceneBattleEffect_RisingCloudStreak(Unit *self)
{
    uint32_t segment;
    int brightness;
    uint32_t side;
    ShortVector point;
    CutsceneBattleEffectData *data;
    BattleEffectStyle *style;
    uint8_t *packet;
    int spacing;
    int sideStep;
    uint32_t shade;
    uint32_t frameUV;
    int growth;
    int remaining;

    data = CUTSCENE_BATTLE_EFFECT_DATA(self);
    if (self->state == 0) {
        ENTITY_START_STATE(self, 1);
        ZeroWordRange(data, &self->data.words[3]);
        data->kind.fade.age = 0;
        data->kind.fade.lifetime = (short)((signed char)self->spawn.settings.spawnSetting2 << 2);
    }
    style = &g_cutsceneBattleEffectRisingCloudStreakStyles[(signed char)self->spawn.settings.spawnSetting];
    MoveShortPositionAtHeading(&self->position.x, self->extra.heading, 0, style->speed, style->speed);
    packet = (uint8_t *)g_nextEffectPacket;
    if (data->kind.fade.age < 16) {
        brightness = 16;
        if ((signed char)self->spawn.settings.spawnSetting3 != 0) {
            brightness = data->kind.fade.age * 2;
        }
    } else {
        remaining = data->kind.fade.lifetime - data->kind.fade.age;
        brightness = 16;
        if (remaining < brightness) {
            brightness = remaining;
        }
    }
    for (side = 0; side < 2; side++) {
        point.x = self->position.x;
        point.y = self->position.y;
        point.z = self->position.z;
        if (side == 0) {
            segment = 0;
            sideStep = style->segmentStep;
            spacing = style->size;
        } else {
            sideStep = style->segmentStep - style->segmentStepChange;
            spacing = style->size - style->sizeStep;
            segment = 1;
            MoveShortPositionAtHeading(&point.x, self->extra.heading, 0, -sideStep, sideStep);
        }
        for (; segment < 8; segment++) {
            shade = brightness * (8 - segment) >> 3;
            shade |= (shade << 8) | (shade << 16);
            frameUV = g_cutsceneBattleEffectRisingCloudStreakFrameUVs[(segment + (data->kind.fade.age >> 2)) & 3];
            ((EffectSprite *)packet)->colorCode = shade | 0x2e000000;
            ((EffectSprite *)packet)->xy = ((uint32_t)(uint16_t)point.y << 16) | (uint16_t)point.x;
            ((EffectSprite *)packet)->z = point.z;
            ((EffectSprite *)packet)->uv0Clut = frameUV + 0x7c910030;
            ((EffectSprite *)packet)->uv1Tpage = frameUV + 0x2e005f;
            ((EffectSprite *)packet)->uv2 = frameUV + 0x2f30;
            ((EffectSprite *)packet)->uv3 = frameUV + 0x2f5f;
            ((EffectSprite *)packet)->sizeAngle = spacing;
            ((EffectSprite *)packet)->x3y3 = 0;
            packet += 0x28;
            growth = self->spawn.settings.spawnSetting4 & 0xf;
            spacing -= style->sizeStep - growth;
            sideStep -= style->segmentStepChange - growth * 8;
            if (side == 0) {
                MoveShortPositionAtHeading(&point.x, self->extra.heading, 0, -sideStep, -sideStep);
            } else {
                MoveShortPositionAtHeading(&point.x, self->extra.heading, 0, sideStep, sideStep);
            }
        }
    }
    *(uint8_t **)&g_nextEffectPacket = packet;
    if (++data->kind.fade.age == data->kind.fade.lifetime) {
        RemoveUnit(self);
    }
}

/* 0x800EA224 */
void CutsceneBattleEffect_EngineExhaust(Unit *self)
{
    CutsceneBattleEffectData *data;
    EffectSprite *packet;
    int side;
    int segment;
    int k;
    int copies;
    int shrink;
    int width;
    uint32_t color;
    uint32_t fadeStep;
    uint32_t frameUV;
    ChainPoint point;
    ChainPoint spacing;

    data = CUTSCENE_BATTLE_EFFECT_DATA(self);
    if (self->state == 0) {
        ENTITY_START_STATE(self, 1);
        ZeroWordRange(data, &self->data.words[3]);
        data->kind.follow.owner = GetEntityByHandle((signed char)self->spawn.settings.spawnSetting);
    }
    if ((signed char)data->kind.follow.owner->flags == 0) {
        RemoveUnit(self);
        return;
    }
    if ((signed char)self->spawn.settings.spawnSetting2 != 0) {
        self->position.x = data->kind.follow.owner->position.components.x.parts.units;
        self->position.y = data->kind.follow.owner->position.components.y.parts.units;
        self->position.z = data->kind.follow.owner->position.components.z.parts.units;
        self->extra.heading = data->kind.follow.owner->rotation.heading;
    }
    packet = (EffectSprite *)g_nextEffectPacket;
    for (side = 0; side < 2; side++) {
        point.x = self->position.x;
        point.y = self->position.y;
        point.z = self->position.z;
        MoveShortPositionAtHeading(&point.x, self->extra.heading, side == 0 ? 5440 : -5440, 0,
                                   ((g_frameCounter & 3) << 5) + 9728);
        for (segment = 0; segment < 8; segment++) {
            color = 0x3f - segment * 8;
            color |= (color << 8) | (color << 16);
            spacing.z = 0;
            spacing.y = 0;
            spacing.x = 0;
            if (segment == 0) {
                shrink = 24;
                width = (g_cosTable64[(g_frameCounter * 16) & 0x30] >> 10) + 256;
                MoveShortPositionAtHeading(&spacing.x, self->extra.heading, 0, 0, width * 2);
                copies = 4;
                fadeStep = 2;
            } else {
                shrink = 8;
                width = 160 - (segment - 1) * 16 + (g_cosTable64[(g_frameCounter * 16) & 0x30] >> 10);
                MoveShortPositionAtHeading(&spacing.x, self->extra.heading, 0, 0, width * 4);
                copies = 2;
                fadeStep = 4;
            }
            fadeStep |= (fadeStep << 8) | (fadeStep << 16);
            for (k = 0; k < copies; k++) {
                frameUV = g_cutsceneBattleEffectEngineExhaustFrameUVs[(g_frameCounter - (segment + k)) & 3];
                packet->colorCode = color | 0x2e000000;
                packet->xy = ((uint32_t)(uint16_t)point.y << 16) | (uint16_t)point.x;
                packet->z = point.z;
                packet->uv0Clut = frameUV + 0x3c38a000;
                packet->uv1Tpage = frameUV + 0x2ea01f;
                packet->uv2 = frameUV + 0xbf00;
                packet->uv3 = frameUV + 0xbf1f;
                packet->sizeAngle = width;
                packet->x3y3 = 0;
                packet++;
                color -= fadeStep;
                width -= shrink;
                point.x += spacing.x;
                point.y += spacing.y;
                point.z += spacing.z;
            }
        }
    }
    g_nextEffectPacket = (uint32_t *)packet;
}

extern UnitFunc g_cutsceneBattleEffectVariants[];

/* 0x800EF900 */
void UpdateCutsceneBattleEffect(Unit *self)
{
    ENTITY_HANDLER(self, g_cutsceneBattleEffectVariants, variant)(self);
}
