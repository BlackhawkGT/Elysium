#include "angles.h"
#include "animation_playback.h"
#include "camera.h"
#include "colors.h"
#include "common_entity_dispatchers.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "electric_ball.h"
#include "entity.h"
#include "entity_allocators.h"
#include "event_scene_views.h"
#include "fading_flicker_burst.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "flares_and_glows.h"
#include "flat_triangle_drawing.h"
#include "flicker_sprite.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "libgte.h"
#include "object_effect_records.h"
#include "packet_tags.h"
#include "player.h"
#include "pulse_glow_work.h"
#include "random.h"
#include "scalar_types.h"
#include "screen_fade_tasks.h"
#include "sine_cosine_table.h"
#include "ps1_libc.h"
#include "ps1_libgte.h"
#include "struct_copies.h"
#include "traveling_pulse_glow.h"
#include "world_functions.h"
#include "world_map_marker_data.h"

/* 0x800F942C */
void FadingFlickerBurst_Init(Unit *self)
{
    self->state = 1;
    self->flags &= ~ENTITY_VISIBLE;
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

/* 0x800EEA58 */
void DrawLensFlareSprites(Unit *self)
{
    ScreenPoint angleFromView;
    ScreenPoint screenPoint;
    FlareLayoutEntry *flare;
    LensFlarePacket *packet;
    ColorPair *colors;
    uint32_t flicker;
    uint32_t brightness;
    unsigned int i;
    packet = (LensFlarePacket *)g_nextEffectPacket;
    flare = &g_lensFlareLayouts[self->variant * 16];
    angleFromView.x = ShortestAngleDelta12(g_cameraState.rotation.angles.yaw, (uint16_t)self->spawn.values.spawnValue);
    angleFromView.y =
        -ShortestAngleDelta12(g_cameraState.rotation.angles.pitch, (uint16_t)self->spawn.values.spawnValue2);
    if ((uint16_t)(angleFromView.x + 1024) <= 2048 && (uint16_t)(angleFromView.y + 1024) <= 2048) {
        i = 0;
        do {
            colors = &g_lensFlareColors[self->variant][flare->colorIndex];
            screenPoint.x = angleFromView.x - ((angleFromView.x * flare->spacing) >> 12) + 160;
            if (LENS_FLARE_ON_SCREEN(screenPoint.x, flare->sizeData.packedSize >> 16)) { /* widescreen */
                screenPoint.y = angleFromView.y - ((angleFromView.y * flare->spacing) >> 12) + 120;
                if ((uint16_t)(screenPoint.y + (flare->sizeData.packedSize >> 16)) <=
                    (uint16_t)((flare->sizeData.packedSize >> 16) * 2 + 240)) {
                    flicker = LENS_FLARE_RANDOM(screenPoint.x, flare->sizeData.packedSize >> 16) & 0x1f; /* widescreen */
                    brightness = ((colors->a & 0xff) << (g_frameCounter & 1)) + flicker;
                    brightness |= (colors->a & 0xff000000) | (brightness << 16) | (brightness << 8);
                    packet->colorCode = brightness;
                    brightness = ((colors->b & 0xff) << (g_frameCounter & 1)) + flicker;
                    brightness |= (colors->b & 0xff000000) | (brightness << 16) | (brightness << 8);
                    packet->color2 = brightness;
                    memcpy(&packet->screenPosition, &screenPoint, sizeof(screenPoint));
                    packet->size = 3;
                    packet->texture = flare->sizeData.packedSize;
                    packet->drawMode = (g_frameCounter & 0x3f) << 0x12 | 0x4000;
                    FIEffectPlace(packet, i, 0); /* frame interpolation */
                    HookFixedOnScreen(packet); /* frame interpolation */
                    ++packet;
                }
            }
            ++i;
            ++flare;
        } while (i < 16);
        g_nextEffectPacket = (uint32_t *)packet;
    }
}

/* 0x800EEFD8 */
void UpdateGrowingPulseGlow(Unit *self)
{
    PulseGlowWork *data;
    uint32_t scale;
    uint32_t brightness;
    PackedPoint screen;
    uint8_t unused[8]; /* Dead code - this stack space is never used. */
    uint32_t *packet;

    g_growingPulseGlowData = (PulseGlowWork *)&self->data;
    data = g_growingPulseGlowData;
    if (g_eventScene.cue >= 2) {
        ENTITY_START_STATE(self, 2);
        return;
    }
    if (data->size < 128) {
        data->size += 4;
    } else {
        data->size = 128;
    }
    g_growingPulseGlowData->age++;
    if (self->spawn.spawnerPosition != 0) {
        g_workPoint.point.x = self->spawn.spawnerPosition->x.parts.units + self->position.x;
        g_workPoint.point.y = self->spawn.spawnerPosition->y.parts.units + self->position.y;
        g_workPoint.point.z = self->spawn.spawnerPosition->z.parts.units + self->position.z;
    } else {
        g_workPoint.point.x = self->position.x;
        g_workPoint.point.y = self->position.y;
        g_workPoint.point.z = self->position.z;
    }
    TransformPlayerRenderVector(&g_workPoint.point.x, &screen);
    scale = g_growingPulseGlowData->size;
    if (screen.packed.xy != 0x80008000) {
        brightness =
            ((((SinCosPair *)rcossin_tbl)[(g_growingPulseGlowData->age << 9) & ANGLE_MASK].s >> 7) + 128) & 0xff;
        packet = g_nextEffectPacket;
        GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x22000000;
        GPU_PACKET_FIELD(packet, EffectPacket, c) =
            (brightness + 0x20) | 0xf4000000 | (brightness << 8) | (brightness << 16);
        CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen.packed.xy); /* frame interpolation */
        GPU_PACKET_FIELD(packet, EffectPacket, z) = 0x20003;
        GPU_PACKET_FIELD(packet, EffectPacket, tex) = scale << 16;
        GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
        packet += 6;
        g_nextEffectPacket = packet;
    }
}

/* 0x800EFC64 */
void DrawFadingScreenOverlay(Unit *self)
{
    uint32_t *packet;
    uint32_t *firstPacket;
    uint32_t color;
    int shade;
    g_screenOverlayData = &self->data;
    if (self->variant == 0) {
        color = self->spawn.spawnSettings & 0xffffff;
    } else {
        if ((signed char)self->spawn.settings.spawnSetting2 != 0) {
            if (self->spawn.settings.spawnSetting2 >= self->spawn.settings.spawnSetting) {
                ENTITY_START_STATE(self, 2);
                return;
            }
            self->spawn.settings.spawnSetting -= self->spawn.settings.spawnSetting2;
        }
        shade = (signed char)self->spawn.settings.spawnSetting;
        color = shade << 16 | shade << 8 | shade;
    }
    packet = g_nextPacket;
    setDrawTPage(packet, 1, 1, (signed char)self->spawn.settings.spawnSetting4 * 32 | 0x1e);
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet += 2;
    packet[1] = color | 0x62000000;
    packet[2] = GPU_XY(0, 0);
    packet[3] = GPU_WH(320, 240);
    packet[0] = g_currentDrawBuffer->orderingTable[1] | 0x3000000;
    firstPacket = g_nextPacket;
    packet += 4;
    g_nextPacket = packet;
    g_currentDrawBuffer->orderingTable[1] = PACKET_ADDRESS(firstPacket);
}

/* 0x800EF200 */
void UpdateSparkingGlow(Unit *self)
{
    uint32_t *packet;
    int size;
    MapPoint screenPoint;
    short depth;
    g_sparkingGlowData = (PulseGlowWork *)&self->data;
    if ((self->variant & 1) != 0) {
        if (g_sparkingGlowData->size <= 2) {
            ENTITY_START_STATE(self, 2);
            return;
        }
        g_sparkingGlowData->size -= 2;
        if (g_sparkingGlowData->size > 64) {
            if ((self->variant & 0x80) != 0) {
                if ((g_frameCounter & 0xf) == 0)
                    SpawnSpinningStarFlash(self);
            } else {
                if ((g_frameCounter & 7) == 0)
                    SpawnSpinningStarFlash(self);
            }
        }
    } else {
        if ((self->variant & 0x80) != 0) {
            if ((g_frameCounter & 7) == 0)
                SpawnSpinningStarFlash(self);
        } else {
            if ((g_frameCounter & 3) == 0)
                SpawnSpinningStarFlash(self);
        }
    }
    g_sparkingGlowData->age++;
    if (self->spawn.spawnerPartPosition != 0) {
        g_workPoint.point.x = (short)(self->spawn.spawnerPartPosition->x >> g_mapScaleShift) + self->position.x;
        g_workPoint.point.y = (short)(self->spawn.spawnerPartPosition->y >> g_mapScaleShift) + self->position.y;
        g_workPoint.point.z = (short)(self->spawn.spawnerPartPosition->z >> g_mapScaleShift) + self->position.z;
    } else {
        g_workPoint.point.x = self->position.x;
        g_workPoint.point.y = self->position.y;
        g_workPoint.point.z = self->position.z;
    }
    TransformPlayerRenderVector(&g_workPoint.point.x, &screenPoint);
    size = ProjectRenderVector(&g_workPoint.point.x, g_sparkingGlowData->size, &depth);
    if (size != 0 && ((MapPointWord *)&screenPoint)->word != 0x80008000) {
        uint32_t brightness = (rcossin_tbl[(g_sparkingGlowData->age << 8) & 0x1f00] >> 8) + 0xa0 & 0xff;
        packet = g_nextEffectPacket;
        packet[3] = 0x22000000;
        packet[1] = brightness | 0xf4000000 | (brightness << 8) | (brightness << 16);
        CopyScreenPoint(&packet[2], &screenPoint); /* frame interpolation */
        packet[4] = 0x20003;
        packet[5] = size << 16;
        packet[0] = 0x4000;
        g_nextEffectPacket = packet + 6;
        if (g_sparkingGlowData->lastCue != g_eventScene.cue) {
            ENTITY_START_STATE(self, 2);
        }
    }
}

extern UnitFunc g_fadingFlickerBurstStates[];

/* 0x800F93F0 */
void UpdateFadingFlickerBurst(Unit *self)
{
    g_fadingFlickerBurstStates[self->state](self);
}

/* 0x800F9780 */
void AddFlickerSprite(Unit *self)
{
    uint32_t flicker;
    uint32_t *packet;
    uint32_t color;
    int size;

    flicker = g_frameCounter & 3;
    packet = g_nextEffectPacket;
    color = 0x202060;
    color += (flicker << 18) | (flicker << 10) | (flicker << 2);
    EFFECT_PACKET_FIELD(packet, c) = color | 0xf0000000;
    FIEffectColorsJumped(packet, 1); /* frame interpolation */
    EFFECT_PACKET_FIELD(packet, mode) = 0x2204040c;
    EFFECT_PACKET_FIELD(packet, xy) = *(uint32_t *)&self->position;
    EFFECT_PACKET_FIELD(packet, z) = (uint16_t)self->position.z | 0x10000;
    size = FADING_FLICKER_BURST_DATA(self)->size;
    EFFECT_PACKET_FIELD(packet, tex) = (uint32_t)(size >> 3) | (uint32_t)size << 16;
    EFFECT_PACKET_FIELD(packet, tag) = 0x4000;
    g_nextEffectPacket = packet + sizeof(EffectPacket) / sizeof(*packet);
}

void UpdateTravelingPulseGlow(Unit *self);

/* 0x800EECAC */
void StartAtRandomPosition(Unit *self)
{
    uint32_t roll;
    uint32_t seed;
    g_travelingPulseGlowData = TRAVELING_PULSE_GLOW_DATA(self);
    ZeroWordRange(g_travelingPulseGlowData, &self->data.words[3]);
    self->flags &= ~ENTITY_VISIBLE;
    seed = NEXT_RANDOM_SEED2(g_randomSeed);
    g_randomSeed = seed;
    g_travelingPulseGlowData->distance = (((uint16_t)seed & 0x1f) + 768) * 16;
    roll = seed >> 5;
    TRAVELING_GLOW_STOP_DISTANCE(self) = (short)((roll & 0x1f) << 4) + 836;
    self->state = 1;
    UpdateTravelingPulseGlow(self);
}

/* 0x800EFDD8 */
void DrawAnimatedQuadFrame(Unit *self)
{
    EffectSprite *packet;
    uint8_t frameLeft;
    uint8_t frameRight;
    frameLeft = self->spawn.settings.spawnSetting << 5;
    frameRight = (self->spawn.settings.spawnSetting + 1) << 5;
    g_workPoint.parts.x = self->position.x << g_mapScaleShift;
    g_workPoint.parts.y = self->position.y << g_mapScaleShift;
    g_workPoint.parts.z = self->position.z << g_mapScaleShift;
    packet = (EffectSprite *)g_nextEffectPacket;
    packet->colorCode = 0x2e808080;
    packet->xy = (uint16_t)g_workPoint.parts.x | (g_workPoint.parts.y << 16);
    packet->z = g_workPoint.parts.z;
    packet->uv0Clut = frameLeft | 0x3c48e000;
    packet->uv1Tpage = frameRight | 0x28e000;
    packet->uv2 = frameLeft | 0xff00;
    packet->uv3 = frameRight | 0xff00;
    packet->sizeAngle = self->extra.size;
    packet->x3y3 = 0;
    g_nextEffectPacket = (uint32_t *)(packet + 1);
    if (--*(signed char *)&self->spawn.settings.spawnSetting2 == 0) {
        self->spawn.settings.spawnSetting2 = 2;
        if (++*(signed char *)&self->spawn.settings.spawnSetting == 5) {
            ENTITY_START_STATE(self, 2);
        }
    }
}

/* The glow's position after the rotation, kept in fast memory. */
#define glowPoint (*(SVECTOR *)FAST_MEMORY(0x1F800128))

/* 0x800EC6B8 */
void UpdateTravelingPulseGlow(Unit *self)
{
    uint32_t brightness;
    int angle;
    uint32_t *packet;

    g_travelingPulseGlowData = TRAVELING_PULSE_GLOW_DATA(self);
    if (TRAVELING_PULSE_GLOW_DATA(self)->distance > TRAVELING_GLOW_STOP_DISTANCE(self)) {
        TRAVELING_PULSE_GLOW_DATA(self)->distance -= 836;
    } else {
        ENTITY_START_STATE(self, 2);
        return;
    }
    g_travelingPulseGlowData->pulsePhase++;
    g_workPoint.point.x = (signed char)self->spawn.settings.spawnSetting << 4;
    g_workPoint.point.y = (signed char)self->spawn.settings.spawnSetting2 << 4;
    g_workPoint.point.z = 0;
    RotMatrixYXZ_gte(&g_workPoint.point, &g_modelViewMatrix);
    g_workVector.x = 256;
    g_workVector.y = 256;
    g_workVector.z = 256;
    ScaleMatrix(&g_modelViewMatrix, &g_workVector);
    g_workPoint.point.x = 0;
    g_workPoint.point.y = 0;
    g_workPoint.point.z = -g_travelingPulseGlowData->distance;
    ApplyMatrixSV(&g_modelViewMatrix, &g_workPoint.point, &glowPoint);
    glowPoint.x += self->position.x;
    glowPoint.y += self->position.y;
    glowPoint.z += self->position.z;
    glowPoint.x <<= g_mapScaleShift;
    glowPoint.y <<= g_mapScaleShift;
    glowPoint.z <<= g_mapScaleShift;
    angle = (g_travelingPulseGlowData->pulsePhase << 8) & ANGLE_MASK;
    brightness = ((rcossin_tbl[angle * 2] >> 7) + 64) & 0xff;
    packet = g_nextEffectPacket;
    packet[3] = 0x22000000;
    packet[2] = *(uint32_t *)&glowPoint;
    packet[4] = *(uint16_t *)&glowPoint.z | 0x20000;
    packet[1] = ((brightness * 2) & 0xff) | 0xf0000000 | brightness << 8 | brightness << 16;
    packet[5] = (uint16_t)(signed char)self->spawn.settings.spawnSetting3 << 17;
    packet[0] = 0x4000;
    packet += 6;
    g_nextEffectPacket = packet;
}

/* 0x800F9444 */
void DrawFadingFlickerBurst(Unit *self)
{
    ElectricBallScreenPoint screenPoint;
    short depth;
    int size;
    short k;
    uint32_t *head;
    uint32_t *packet;
    uint32_t innerLength;
    uint32_t outerLength;
    uint32_t length;
    uint32_t outerDistance;
    uint32_t innerDistance;
    FadingFlickerBurstWork *data = (FadingFlickerBurstWork *)&self->data;

    data->size -= data->decay;
    if (data->size <= 0) {
        data->size = 0;
        ENTITY_START_STATE(self, 2);
        return;
    }
    AddFlickerSprite(self);
    TransformPlayerRenderVector(&self->position.x, &screenPoint.x);
    size = ProjectRenderVector(&self->position.x, 512, &depth);
    if (size != 0 && depth >= 48 && *(uint32_t *)&screenPoint != 0x80008000) {
        head = g_orderingTable + depth;
        k = 0;
        packet = g_nextPacket;
        do {
            NEXT_RANDOM2();
            innerLength = g_randomSeed & 0x1ff;
            outerLength = (g_randomSeed >> 9 & 0x7ff) + 512;
            g_workPoint.parts = MakeHeadingVectorXZ(g_randomSeed >> 20, 512);
            length = (uint32_t)(size * data->size) >> 9;
            GPU_PACKET_FIELD(packet, LINE_G2, tag) = 0x4000000;
            GPU_PACKET_FIELD(packet, LINE_G2, r0) = 0x52000000;
            GPU_PACKET_FIELD(packet, LINE_G2, r1) = COLOR_NEUTRAL;
            outerDistance = length * outerLength >> 10;
            innerDistance = length * innerLength >> 10;
            setXY2((LINE_G2 *)packet, ((int)(outerDistance * g_workPoint.parts.x) >> 9) + screenPoint.x,
                   ((int)(outerDistance * g_workPoint.parts.z) >> 9) + screenPoint.y,
                   ((int)(innerDistance * g_workPoint.parts.x) >> 9) + screenPoint.x,
                   ((int)(innerDistance * g_workPoint.parts.z) >> 9) + screenPoint.y);
            addPrims(head, packet, packet);
            HookCornersMadeFrom(packet, 3, &screenPoint); /* frame interpolation */
            packet += GPU_PACKET_WORDS(LINE_G2);
        } while (++k < 16);
        setDrawTPage(packet, 0, 1, 0x20);
        addPrims(head, packet, packet);
        g_nextPacket = packet + GPU_PACKET_WORDS(DR_TPAGE);
    }
}
