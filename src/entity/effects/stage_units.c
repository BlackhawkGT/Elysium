#include "angles.h"
#include "animation_playback.h"
#include "attached_flame_work.h"
#include "attached_glow_states.h"
#include "camera.h"
#include "camera_orbit.h"
#include "common_unit_work.h"
#include "effect_functions.h"
#include "effect_light.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "elysium_light_effect.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"
#include "entity_variant_dispatch.h"
#include "entity_views.h"
#include "event_scene.h"
#include "explosion_flash.h"
#include "fading_spark_line.h"
#include "falling_debris.h"
#include "fingerii_charge_arcs.h"
#include "fingerii_energy_ring.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "gpu_primitives.h"
#include "hit_record.h"
#include "libgpu.h"
#include "libgte.h"
#include "main_draw_commands.h"
#include "map_drawing.h"
#include "map_tile_work.h"
#include "math_macros.h"
#include "model_part_transform_views.h"
#include "packet_tags.h"
#include "player.h"
#include "player_record.h"
#include "position_math_functions.h"
#include "quad_drawing.h"
#include "random.h"
#include "render_functions.h"
#include "rising_sprite_stream.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "scene_packed_projection.h"
#include "scene_packet_rendering.h"
#include "shoebafun_sparkle.h"
#include "sine_cosine_table.h"
#include "sky_effects.h"
#include "snowstorm_overlay.h"
#include "ps1_libc.h"
#include "ps1_libgpu.h"
#include "ps1_libgte.h"
#include "sound_names.h"
#include "stage_sparks.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "timed_unit_drawing.h"
#include "units.h"
#include <INLINE_C.H>

extern signed char g_mandaRuinsRibbonSwaySteps[];

/* Fast memory used while drawing the ribbon. */
#define previousScreen (*(PaddedShortVector *)FAST_MEMORY(0x1F800120))
#define segmentScreen (*(PaddedShortVector *)FAST_MEMORY(0x1F800128))
#define segmentPoint (*(SVECTOR *)FAST_MEMORY(0x1F800130))
#define rotatedCenter (*(VECTOR *)FAST_MEMORY(0x1F800160))

typedef struct SnowstormOverlayData {
    SnowstormOverlayWave *wave;
} SnowstormOverlayData;

#define TS(a) rcossin_tbl[((a) & ANGLE_MASK) * 2]

/* 0x800F6E30 */
void AttachedGlow_FadeOut(Unit *self)
{
    switch (self->step) {
        case 0:
            ATTACHED_GLOW_DATA(self)->brightness = 12;
            break;
        case 1:
            ATTACHED_GLOW_DATA(self)->brightness = 11 - (ATTACHED_GLOW_DATA(self)->timer >> 3);
            ATTACHED_GLOW_DATA(self)->timer++;
            if (ATTACHED_GLOW_DATA(self)->brightness < 0) {
                self->state = 2;
                return;
            }
            break;
    }
    DrawAttachedGlowPair(self);
}

/* 0x800FA1D0 */
void SpawnRisingSprite(Unit *parent, PaddedShortVector position, int parentSpawnValue, int streamLength)
{
    Unit *unit;
    unit = CreateStageUnit();
    if (unit != 0) {
        unit->flags = 1;
        unit->type = 0x13;
        unit->variant = parent->variant | 0x80;
        unit->spawnFlags |= parent->spawnFlags & 3 | 4;
        unit->spawn.values.spawnValue = parentSpawnValue + 0x5c;
        unit->spawn.settings.spawnSetting3 = streamLength;
        unit->spawn.settings.spawnSetting4 = 0;
        *(PaddedShortVector *)&unit->position = position;
    }
}

/* 0x800FACC0 */
void UpdateAttachedFlame(Unit *self)
{
    AttachedFlameWork *data;
    EntityBody *owner;
    EffectSprite *packet;
    PaddedShortVector position;
    PaddedShortVector localPoint;
    LongVector rotated;
    int pool;
    int mode;
    int textureLeft;
    int textureRight;
    data = (AttachedFlameWork *)self->data.bytes;
    if (self->state == 0) {
        self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
        ZeroWordRange(data, &data->textureU);
        data->owner = GetEntityByHandle((signed char)self->spawn.settings.spawnSetting);
        pool = GetEntityPool((signed char)self->spawn.settings.spawnSetting);
        mode = self->variant;
        if (pool != 0x20)
            mode |= 2;
        data->mode = mode;
        self->state = 1;
        *(PaddedShortVector *)&data->localPoint = *(PaddedShortVector *)&self->position;
    }
    owner = data->owner;
    if ((owner->flags & ENTITY_ACTIVE) == 0 || (signed char)self->spawn.settings.spawnSetting == 0) {
        RemoveUnit(self);
        return;
    }
    switch (data->mode) {
        case 0:
            position =
                *(PaddedShortVector *)GetModelPartPosition(owner, (signed char)self->spawn.settings.spawnSetting2);
            break;
        case 1:
            localPoint = *(PaddedShortVector *)&data->localPoint;
            TransformPointByModelPart(owner, (signed char)self->spawn.settings.spawnSetting2, &localPoint, &position);
            break;
        case 2:
            position.x = owner->position.components.x.parts.units;
            position.y = owner->position.components.y.parts.units;
            position.z = owner->position.components.z.parts.units;
            break;
        case 3:
            rotated = RotateVectorYXZ(&owner->rotation, data->localPoint.x * 16, data->localPoint.y * 16,
                                      data->localPoint.z * 16);
            position.x = (rotated.x >> 16) + owner->position.components.x.parts.units;
            position.y = (rotated.y >> 16) + owner->position.components.y.parts.units;
            position.z = (rotated.z >> 16) + owner->position.components.z.parts.units;
            break;
    }
    packet = (EffectSprite *)g_nextEffectPacket;
    textureLeft = data->textureU;
    textureRight = textureLeft + 0x1f;
    packet->colorCode = 0x2e808080;
    packet->xy = ((uint32_t)(uint16_t)position.y << 16) | (position.x & 0xffff);
    packet->z = position.z & 0xffff;
    packet->uv0Clut = textureLeft | 0x7cd24000;
    packet->uv1Tpage = textureRight | 0x2f4000;
    packet->uv2 = textureLeft | 0x5f00;
    packet->uv3 = textureRight | 0x5f00;
    packet->sizeAngle = self->spawn.values.spawnValue2;
    packet->x3y3 = 0;
    g_nextEffectPacket += sizeof(EffectSprite) / sizeof(uint32_t);
    data->textureU = (data->textureU + 0x20) & 0xff;
}

/* 0x800F9BF0 */
void SaulKadaRuinsBFlame_Init(Unit *self)
{
    SAUL_KADA_RUINS_B_FLAME_DATA(self)->textureU = 0;
    self->state = 1;
    self->spawnFlags |= SPAWN_LATE_UPDATE;
    self->step = 0;
}

/* 0x800FF558 */
void SpawnDrillBonBombTether(SceneObject *spawner)
{
    Unit *unit;
    DrillBonLaunchedArmData *settings = DRILL_BON_LAUNCHED_ARM_DATA(spawner);
    unit = CreateStageUnit();
    if (unit) {
        unit->flags = 1;
        unit->type = 0x15;
        BEAM_UNIT_DATA(unit)->endpoints[0] = (EntityBody *)settings->sidePieces[0];
        BEAM_UNIT_DATA(unit)->endpoints[1] = (EntityBody *)settings->sidePieces[1];
    }
}

/* 0x800F9C10 */
void SaulKadaRuinsBFlame_Animate(Unit *self)
{
    ShortVector center;
    EffectSprite *packet;
    uint32_t leftU;
    uint32_t rightU;
    uint8_t *scroll = &SAUL_KADA_RUINS_B_FLAME_DATA(self)->textureU;
    *scroll += 32;
    leftU = *scroll;
    rightU = 0x1f + leftU;
    center.x = self->position.x;
    center.y = self->position.y;
    center.z = self->position.z;
    packet = (EffectSprite *)g_nextEffectPacket;
    g_nextEffectPacket += sizeof(EffectSprite) / sizeof(uint32_t);
    packet->colorCode = 0x2e606060;
    packet->xy = ((uint32_t)(uint16_t)center.y << 16) | (uint16_t)center.x;
    packet->z = (uint16_t)center.z;
    packet->uv0Clut = leftU | 0x7cd24000;
    packet->uv1Tpage = rightU | 0x2f4000;
    packet->uv2 = leftU | 0x5f00;
    packet->uv3 = rightU | 0x5f00;
    packet->sizeAngle = 48;
    packet->x3y3 = 0;
}

/* 0x800FA070 */
void RisingSpriteStream_Init(Unit *self, StreamUnitData *data)
{
    if ((self->variant & 0x80) != 0) {
        data->speed = 208;
        data->brightness = 128;
        data->timer = ((signed char)self->spawn.settings.spawnSetting3 << 3) / ABS(data->speed);
    } else {
        data->speed = 208;
        data->timer = (signed char)self->spawn.settings.spawnSetting4;
        data->streamModel = 0;
    }
    self->state = 1;
    RisingSpriteStream_Update(self, data);
}

/* 0x800F4334 */
void ElysiumLightEffect_DrawFadingSparkLine(Unit *self)
{
    int depths[2];
    uint32_t remaining;
    uint32_t *packet;
    FadingSparkLineWork *work = &g_fadingSparkLineWork;

    work->color.word = 0;
    remaining = SPARK_LINE_UNIT_DATA(self)->lifetime - self->state;
    work->color.rgb[0] = SPARK_LINE_UNIT_DATA(self)->red * remaining / SPARK_LINE_UNIT_DATA(self)->lifetime;
    work->color.rgb[1] = SPARK_LINE_UNIT_DATA(self)->green * remaining / SPARK_LINE_UNIT_DATA(self)->lifetime;
    work->color.rgb[2] = SPARK_LINE_UNIT_DATA(self)->blue * remaining / SPARK_LINE_UNIT_DATA(self)->lifetime;
    work->head.x = self->position.x << g_mapScaleShift;
    work->head.y = self->position.y << g_mapScaleShift;
    work->head.z = self->position.z << g_mapScaleShift;
    work->tail.x = (self->position.x + SPARK_LINE_UNIT_DATA(self)->tailX) << g_mapScaleShift;
    work->tail.y = (self->position.y + SPARK_LINE_UNIT_DATA(self)->tailY) << g_mapScaleShift;
    work->tail.z = (self->position.z + SPARK_LINE_UNIT_DATA(self)->tailZ) << g_mapScaleShift;
    self->position.x += (signed char)self->spawn.settings.spawnSetting;
    self->position.y += (signed char)self->spawn.settings.spawnSetting2;
    self->position.z += (signed char)self->spawn.settings.spawnSetting3;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    gte_ldv0(&work->head);
    gte_rtps();
    gte_stszotz(&depths[0]);
    gte_stsxy(&work->screenHead);
    gte_ldv0(&work->tail);
    gte_rtps();
    gte_stszotz(&depths[1]);
    gte_stsxy(&work->screenTail);
    work->depth = (depths[0] + depths[1]) >> 1;
    if (work->depth > 0 && work->depth <= g_drawDistance) {
        packet = g_nextPacket;
        setDrawTPage(packet, 1, 1, 0x3e);
        GPU_PACKET_FIELD(packet, DR_TPAGE, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_TPAGE), 1);
        packet += GPU_PACKET_WORDS(DR_TPAGE);
        CopyScreenPoint(&GPU_PACKET_FIELD(packet, LINE_G2, x0), &work->screenHead); /* frame interpolation */
        CopyScreenPoint(&GPU_PACKET_FIELD(packet, LINE_G2, x1), &work->screenTail); /* frame interpolation */
        GPU_PACKET_FIELD(packet, LINE_G2, r0) = work->color.word | 0x52000000;
        GPU_PACKET_FIELD(packet, LINE_G2, r1) = 0;
        GPU_PACKET_FIELD(packet, LINE_G2, tag) = g_orderingTable[work->depth] | 0x4000000;
        packet += GPU_PACKET_WORDS(LINE_G2);
        g_orderingTable[work->depth] = PACKET_LINK(g_nextPacket);
        g_nextPacket = packet;
    }
    if (self->state == SPARK_LINE_UNIT_DATA(self)->lifetime) {
        RemoveUnit(self);
    } else {
        self->state++;
    }
}

/* 0x800F4688 */
uint32_t ElysiumLightEffect_DrawQuads(Unit *self)
{
    ElysiumLightWork *work = &g_elysiumLightWork;
    uint32_t visibleFaces;
    uint32_t face;
    int depths[4];

    switch ((signed char)self->spawn.settings.spawnSetting) {
        case 0:
            work->corners[0].x = self->position.x + 192;
            work->corners[0].y = self->position.y - 384;
            work->corners[0].z = self->position.z + 32;
            work->corners[2].x = self->position.x - 192;
            work->corners[2].y = self->position.y - 384;
            work->corners[2].z = self->position.z + 32;
            work->corners[4].x = self->position.x - 192;
            work->corners[4].y = self->position.y;
            work->corners[4].z = self->position.z + 32;
            work->corners[6].x = self->position.x + 192;
            work->corners[6].y = self->position.y;
            work->corners[6].z = self->position.z + 32;
            break;
        case 1:
            work->corners[0].x = self->position.x + 32;
            work->corners[0].y = self->position.y - 384;
            work->corners[0].z = self->position.z - 192;
            work->corners[2].x = self->position.x + 32;
            work->corners[2].y = self->position.y - 384;
            work->corners[2].z = self->position.z + 192;
            work->corners[4].x = self->position.x + 32;
            work->corners[4].y = self->position.y;
            work->corners[4].z = self->position.z + 192;
            work->corners[6].x = self->position.x + 32;
            work->corners[6].y = self->position.y;
            work->corners[6].z = self->position.z - 192;
            break;
        case 2:
            work->corners[0].x = self->position.x - 192;
            work->corners[0].y = self->position.y - 384;
            work->corners[0].z = self->position.z - 32;
            work->corners[2].x = self->position.x + 192;
            work->corners[2].y = self->position.y - 384;
            work->corners[2].z = self->position.z - 32;
            work->corners[4].x = self->position.x + 192;
            work->corners[4].y = self->position.y;
            work->corners[4].z = self->position.z - 32;
            work->corners[6].x = self->position.x - 192;
            work->corners[6].y = self->position.y;
            work->corners[6].z = self->position.z - 32;
            break;
        default:
            work->corners[0].x = self->position.x - 32;
            work->corners[0].y = self->position.y - 384;
            work->corners[0].z = self->position.z + 192;
            work->corners[2].x = self->position.x - 32;
            work->corners[2].y = self->position.y - 384;
            work->corners[2].z = self->position.z - 192;
            work->corners[4].x = self->position.x - 32;
            work->corners[4].y = self->position.y;
            work->corners[4].z = self->position.z - 192;
            work->corners[6].x = self->position.x - 32;
            work->corners[6].y = self->position.y;
            work->corners[6].z = self->position.z + 192;
            break;
    }
    work->corners[1].x = (work->corners[0].x + work->corners[2].x) >> 1;
    work->corners[1].y = (work->corners[0].y + work->corners[2].y) >> 1;
    work->corners[1].z = (work->corners[0].z + work->corners[2].z) >> 1;
    work->corners[3].x = (work->corners[2].x + work->corners[4].x) >> 1;
    work->corners[3].y = (work->corners[2].y + work->corners[4].y) >> 1;
    work->corners[3].z = (work->corners[2].z + work->corners[4].z) >> 1;
    work->corners[5].x = (work->corners[4].x + work->corners[6].x) >> 1;
    work->corners[5].y = (work->corners[4].y + work->corners[6].y) >> 1;
    work->corners[5].z = (work->corners[4].z + work->corners[6].z) >> 1;
    work->corners[7].x = (work->corners[6].x + work->corners[0].x) >> 1;
    work->corners[7].y = (work->corners[6].y + work->corners[0].y) >> 1;
    work->corners[7].z = (work->corners[6].z + work->corners[0].z) >> 1;
    work->corners[8].x = (work->corners[0].x + work->corners[4].x) >> 1;
    work->corners[8].y = (work->corners[0].y + work->corners[4].y) >> 1;
    work->corners[8].z = (work->corners[0].z + work->corners[4].z) >> 1;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    face = 0;
    visibleFaces = 0;
    for (; face < 4; face++) {
        work->face = *(uint32_t *)g_elysiumLightEffectFaces[face];
        gte_ldv3(&work->corners[faceCornerIndices[0]], &work->corners[faceCornerIndices[1]],
                 &work->corners[faceCornerIndices[2]]);
        gte_rtpt();
        gte_stflg(&g_polygonFirstHalfFacing);
        gte_nclip();
        if (g_polygonFirstHalfFacing & GTE_OVERFLOW_FLAGS) {
            continue;
        }
        gte_stopz(&g_polygonFirstHalfFacing);
        gte_ldv0(&work->corners[faceCornerIndices[3]]);
        FIPointPiece(face, 0); /* frame interpolation */
        gte_stsxy3(&work->screenCorners[faceCornerIndices[0]], &work->screenCorners[faceCornerIndices[1]],
                   &work->screenCorners[faceCornerIndices[2]]);
        gte_rtps();
        gte_stflg(&g_polygonSecondHalfFacing);
        gte_nclip();
        if (g_polygonSecondHalfFacing & GTE_OVERFLOW_FLAGS) {
            continue;
        }
        gte_stopz(&g_polygonSecondHalfFacing);
        if (g_polygonFirstHalfFacing > 0 || g_polygonSecondHalfFacing < 0) {
            gte_stsxy(&work->screenCorners[faceCornerIndices[3]]);
            gte_stsz4(&depths[0], &depths[1], &depths[2], &depths[3]);
            depths[0] = depths[0] < depths[1] ? depths[1] : depths[0];
            if (depths[0] < depths[2]) {
                depths[0] = depths[2];
            }
            if (depths[0] < depths[3]) {
                depths[0] = depths[3];
            }
            depths[0] >>= 2;
            if (depths[0] < g_drawDistance && depths[0] > 0) {
                gte_avsz4();
                gte_stotz(&depths[1]);
                visibleFaces |= 1 << face;
                work->faceDepths[face] = (depths[0] + depths[1]) >> 1;
            }
        }
    }
    return visibleFaces;
}

/* 0x800F35EC */
void ElysiumLightEffect_DrawPulsingLight(Unit *self)
{
    TileDrawWorkWords *work = (TileDrawWorkWords *)g_mapTileWork;
    int speedShift;
    uint8_t shades[8];
    uint32_t visibleFaces;
    uint32_t primitiveCode;
    int drawMode;
    uint8_t shade;
    uint32_t i;
    uint32_t *packet;

    visibleFaces = ElysiumLightEffect_DrawQuads(self);
    if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
        speedShift = 7;
        if ((signed char)self->spawn.settings.spawnSetting4 != 0) {
            speedShift = 8;
        }
        for (i = 0; i < 4; i++) {
            shades[i * 2] =
                80 - (((SinCosPair *)rcossin_tbl)[((g_frameCounter << speedShift) + i * 1024) & 0xfff].s >> 6);
            shades[i * 2 + 1] =
                64 - (((SinCosPair *)rcossin_tbl)[((g_frameCounter << speedShift) + (i * 2 + 1) * 512) & 0xfff].s >> 7);
        }
        shade = 48 - ((rcossin_tbl + 1)[((g_frameCounter << 4) & 0xfff) * 2] >> 8);
        work->colorBytes.colors[8].green = work->colorBytes.colors[8].blue = work->colorBytes.colors[8].red = shade;
        drawMode = 0x3e;
    } else {
        for (i = 0; i < 4; i++) {
            shades[i * 2] = 80 - (((SinCosPair *)rcossin_tbl)[(i * 1024) & 0xfff].s >> 6);
            shades[i * 2 + 1] = 64 - (((SinCosPair *)rcossin_tbl)[(i * 1024 + 512) & 0xfff].s >> 7);
        }
        shade = 48 - ((rcossin_tbl + 1)[0] >> 8);
        drawMode = 0x1e;
        work->colorBytes.colors[8].green = work->colorBytes.colors[8].blue = work->colorBytes.colors[8].red = shade;
    }
    for (i = 0; i < 8; i++) {
        work->tile.col[i] = shades[i & 7] | (shades[(i + 2) & 7] << 8) | (shades[(i + 4) & 7] << 16);
    }
    primitiveCode = 0x38000000;
    if ((signed char)self->spawn.settings.spawnSetting3 == 0) {
        primitiveCode = 0x3a000000;
    }
    for (i = 0; i < 4; i++) {
        if (visibleFaces & (1 << i)) {
            packet = g_nextPacket;
            SetDrawMode((DR_MODE *)packet, 1, 1, drawMode, 0);
            packet[0] = PACKET_TAG(packet + 3, 2);
            packet += 3;
            work->tile.splitCorners.word = *(uint32_t *)g_elysiumLightEffectFaces[i];
            CopyScreenPoint(&packet[2], work->tile.pt + g_tileSplitCornerIndex(0)); /* frame interpolation */
            CopyScreenPoint(&packet[4], work->tile.pt + g_tileSplitCornerIndex(1)); /* frame interpolation */
            CopyScreenPoint(&packet[6], work->tile.pt + g_tileSplitCornerIndex(2)); /* frame interpolation */
            CopyScreenPoint(&packet[8], work->tile.pt + g_tileSplitCornerIndex(3)); /* frame interpolation */
            packet[1] = *(work->tile.col + g_tileSplitCornerIndex(0)) | primitiveCode;
            packet[3] = *(work->tile.col + g_tileSplitCornerIndex(1));
            packet[5] = *(work->tile.col + g_tileSplitCornerIndex(2));
            packet[7] = *(work->tile.col + g_tileSplitCornerIndex(3));
            packet[0] = g_orderingTable[work->tile.zz[i]] | 0x8000000;
            g_orderingTable[work->tile.zz[i]] = PACKET_ADDRESS(g_nextPacket);
            packet += 9;
            g_nextPacket = packet;
        }
    }
}

/* 0x800FCEB8 */
void MandaRuinsUnit_DrawSwayingRibbon(Unit *self)
{
    int stepLength;
    int waveIndex;
    int rootX;
    int rootY;
    int rootZ;
    int segmentsLeft;
    int halfWidth;
    uint32_t color;
    uint32_t previousColor;
    uint32_t *packet;
    uint32_t segmentXY;
    uint32_t previousXY;
    SVECTOR angles;
    SVECTOR localPoint;
    short depth;
    uint32_t *ot;

    switch (self->state) {
        case 0:
            ZeroWordRange(&self->data, &self->data.words[3]);
            self->state = 1;
            self->step = 0;
            self->phase = 3;
            self->subPhase = 0;
            self->spawn.settings.spawnSetting3 = 0;
            self->spawn.settings.spawnSetting4 = rand() & 0x1f;
            /* fall through */
        case 1:
            if (++self->phase >= 16) {
                self->phase = 16;
                self->extra.timer = 16;
                self->state = 2;
            }
            break;
        case 2:
            if (--self->extra.timer == 0) {
                self->state = 3;
            }
            break;
        case 3:
            self->phase--;
            self->subPhase++;
            if (self->phase < 3) {
                RemoveUnit(self);
                return;
            }
            break;
    }
    segmentsLeft = self->subPhase;
    angles.x = segmentsLeft * -32;
    angles.y = (signed char)self->spawn.settings.spawnSetting << 5;
    angles.z = 0;
    localPoint.x = 0;
    localPoint.y = 0;
    localPoint.z = segmentsLeft * -2 * segmentsLeft;
    stepLength = segmentsLeft * -4 - 4;
    rootX = self->position.x;
    rootY = self->position.y;
    rootZ = self->position.z;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    gte_ldv0(&self->position);
    gte_rt();
    gte_stlvnl(&rotatedCenter);
    if (rotatedCenter.z + 338 < g_drawDistance * 4 && rotatedCenter.z >= 192) {
        waveIndex = self->step;
        ((uint32_t *)&g_modelViewMatrix)[0] = 4096;
        ((uint32_t *)&g_modelViewMatrix)[1] = 0;
        ((uint32_t *)&g_modelViewMatrix)[2] = 4096;
        ((uint32_t *)&g_modelViewMatrix)[3] = 0;
        ((uint32_t *)&g_modelViewMatrix)[4] = 4096;
        ((uint32_t *)&g_modelViewMatrix)[5] = 0;
        ((uint32_t *)&g_modelViewMatrix)[6] = 0;
        color = 0x1c1808;
        previousColor = 0;
        ((uint32_t *)&g_modelViewMatrix)[7] = 0;
        RotMatrixYXZ_gte(&angles, &g_modelViewMatrix);
        ApplyMatrixSV(&g_modelViewMatrix, &localPoint, &segmentPoint);
        segmentPoint.x += rootX;
        segmentPoint.y += rootY;
        segmentPoint.z += rootZ;
        gte_SetRotMatrix(&g_viewMatrix);
        gte_SetTransMatrix(&g_viewMatrix);
        gte_ldv0(&segmentPoint);
        gte_rtps();
        gte_stsxy(&previousScreen);
        angles.x -= 32;
        angles.y += SWAYING_RIBBON_DATA(self)->sway[waveIndex];
        localPoint.z += stepLength;
        waveIndex = (waveIndex + 1) & 0xf;
        stepLength -= 4;
        segmentsLeft = self->phase - 1;
        packet = g_nextPacket;
        if (segmentsLeft != 0) {
            do {
                ((uint32_t *)&g_modelViewMatrix)[0] = 4096;
                ((uint32_t *)&g_modelViewMatrix)[1] = 0;
                ((uint32_t *)&g_modelViewMatrix)[2] = 4096;
                ((uint32_t *)&g_modelViewMatrix)[3] = 0;
                ((uint32_t *)&g_modelViewMatrix)[4] = 4096;
                ((uint32_t *)&g_modelViewMatrix)[5] = 0;
                ((uint32_t *)&g_modelViewMatrix)[6] = 0;
                ((uint32_t *)&g_modelViewMatrix)[7] = 0;
                RotMatrixYXZ_gte(&angles, &g_modelViewMatrix);
                ApplyMatrixSV(&g_modelViewMatrix, &localPoint, &segmentPoint);
                segmentPoint.x += rootX;
                segmentPoint.y += rootY;
                segmentPoint.z += rootZ;
                gte_SetRotMatrix(&g_viewMatrix);
                gte_SetTransMatrix(&g_viewMatrix);
                gte_ldv0(&segmentPoint);
                gte_rtps();
                gte_stsxy(&segmentScreen);
                halfWidth =
                    ProjectRenderVector(&segmentPoint.x, (signed char)self->spawn.settings.spawnSetting2, &depth);
                if (halfWidth != 0) {
                    packet[0] = 0x8000000;
                    packet[1] = 0x3a000000;
                    packet[3] = color;
                    packet[5] = 0;
                    packet[7] = previousColor;
                    ((short *)packet)[4] = segmentScreen.x - halfWidth;
                    ((short *)packet)[5] = segmentScreen.y;
                    CopyScreenPoint(&segmentXY, &segmentScreen); /* frame interpolation */
                    CopyScreenPoint(&packet[4], &segmentXY); /* frame interpolation */
                    ((short *)packet)[12] = previousScreen.x - halfWidth;
                    ((short *)packet)[13] = previousScreen.y;
                    CopyScreenPoint(&previousXY, &previousScreen); /* frame interpolation */
                    CopyScreenPoint(&packet[8], &previousXY); /* frame interpolation */
                    ot = g_orderingTable;
                    HOOK_QUAD_MADE_FROM(packet, &segmentXY, &previousXY); /* frame interpolation */
                    addPrim(ot + depth, packet);
                    packet += 9;
                    packet[0] = 0x8000000;
                    packet[1] = color | 0x3a000000;
                    packet[3] = 0;
                    packet[5] = previousColor;
                    packet[7] = 0;
                    CopyScreenPoint(&packet[2], &segmentXY); /* frame interpolation */
                    ((short *)packet)[8] = halfWidth + segmentScreen.x;
                    ((short *)packet)[9] = segmentScreen.y;
                    CopyScreenPoint(&packet[6], &previousXY); /* frame interpolation */
                    ((short *)packet)[16] = halfWidth + previousScreen.x;
                    ((short *)packet)[17] = previousScreen.y;
                    HOOK_QUAD_MADE_FROM(packet, &segmentXY, &previousXY); /* frame interpolation */
                    addPrim(ot + depth, packet);
                    packet += 9;
                    setDrawTPage(packet, 0, 1, 0x20);
                    addPrim(g_orderingTable + depth, packet);
                    packet += 2;
                }
                CopyScreenPoint(&previousScreen, &segmentScreen); /* frame interpolation */
                angles.x -= 32;
                angles.y += SWAYING_RIBBON_DATA(self)->sway[waveIndex];
                waveIndex = (waveIndex + 1) & 0xf;
                localPoint.z += stepLength;
                stepLength -= 4;
                previousColor = color;
                if (segmentsLeft > (self->phase >> 1)) {
                    color = (self->phase - 1 - segmentsLeft) * 0x1c1808;
                } else {
                    color = (segmentsLeft - 1) * 0x1c1808;
                }
                segmentsLeft--;
            } while (segmentsLeft != 0);
        }
        g_nextPacket = packet;
        SWAYING_RIBBON_DATA(self)->sway[self->step] =
            (g_sinTable64[(signed char)self->spawn.settings.spawnSetting3] * 3) >> 8;
        self->step = (self->step + 1) & 0xf;
        self->spawn.settings.spawnSetting3 =
            (self->spawn.settings.spawnSetting3 +
             g_mandaRuinsRibbonSwaySteps[(signed char)self->spawn.settings.spawnSetting4]) &
            0x3f;
        self->spawn.settings.spawnSetting4 = (self->spawn.settings.spawnSetting4 + 1) & 0x1f;
    }
}

/* 0x800F3A34 */
void SeraTeleportLight(Unit *self)
{
    EntityRotation angles;
    uint32_t brightness;
    int length;
    int i;
    uint32_t *packet;
    Unit *spark;
    uint32_t angle;
    QuadDrawing *quad = &quadDrawing;
    SeraTeleportLightData *data = SERA_TELEPORT_LIGHT_DATA(self);

    switch (self->state) {
        case 0:
            data->timer = 0;
            data->length = 64;
            data->heading = -1100;
            brightness = 32;
            ENTITY_START_STATE(self, 1);
            break;
        case 1:
            brightness = 32;
            if ((data->length += 64) == 704) {
                ENTITY_START_STATE(self, 2);
            }
            break;
        case 2:
            if (self->step == 0) {
                data->timer = 0;
                self->step++;
            }
            brightness = 32;
            if ((signed char)self->spawn.settings.spawnSetting != 0) {
                ENTITY_START_STATE(self, 3);
            }
            break;
        default:
            if (self->step == 0) {
                data->timer = 0;
                self->step++;
            }
            brightness = 32 - data->timer;
            if (data->timer == 32) {
                RemoveUnit(self);
                return;
            }
            break;
    }
    quad->corners->y = (quad->corners + 1)->y = (quad->corners + 2)->y = (quad->corners + 3)->y = self->position.y;
    length = data->length * 16;
    angles.pitch = data->heading;
    angles.heading = 0;
    angles.roll = 0;
    quad->colors[0].value = 0;
    quad->colors[0].channels.r = brightness * 32 >> 5;
    quad->colors[0].channels.g = brightness * 3 * 32 >> 5;
    quad->colors[0].channels.b = brightness * 5 * 32 >> 5;
    quad->colors[1].value = quad->colors[7].value = 0;
    quad->colors[1].channels.r = (quad->colors + 7)->channels.r = (uint32_t)quad->colors[0].channels.r * 28 >> 5;
    quad->colors[1].channels.g = (quad->colors + 7)->channels.g = (uint32_t)quad->colors[0].channels.g * 28 >> 5;
    quad->colors[1].channels.b = (quad->colors + 7)->channels.b = (uint32_t)quad->colors[0].channels.b * 28 >> 5;
    quad->colors[2].value = quad->colors[6].value = 0;
    quad->colors[2].channels.r = (quad->colors + 6)->channels.r = (uint32_t)quad->colors[0].channels.r * 24 >> 5;
    quad->colors[2].channels.g = (quad->colors + 6)->channels.g = (uint32_t)quad->colors[0].channels.g * 24 >> 5;
    quad->colors[2].channels.b = (quad->colors + 6)->channels.b = (uint32_t)quad->colors[0].channels.b * 24 >> 5;
    quad->colors[3].value = quad->colors[5].value = 0;
    quad->colors[3].channels.r = (quad->colors + 5)->channels.r = (uint32_t)quad->colors[0].channels.r * 20 >> 5;
    quad->colors[3].channels.g = (quad->colors + 5)->channels.g = (uint32_t)quad->colors[0].channels.g * 20 >> 5;
    quad->colors[3].channels.b = (quad->colors + 5)->channels.b = (uint32_t)quad->colors[0].channels.b * 20 >> 5;
    quad->colors[4].value = 0;
    quad->colors[4].channels.r = (uint32_t)quad->colors[0].channels.r * 16 >> 5;
    quad->colors[4].channels.g = (uint32_t)quad->colors[0].channels.g * 16 >> 5;
    quad->colors[4].channels.b = (uint32_t)quad->colors[0].channels.b * 16 >> 5;
    BeginFITeleportLight(self, angles.pitch, length, &quad->colors[0].value); /* frame interpolation */
    for (i = 0; i < 32; i++) {
        if (i == 0) {
            quad->corners[0].x = (rcossin_tbl[((g_frameCounter << 7) & ANGLE_MASK) * 2] * 320 >> 12) + self->position.x;
            quad->corners[0].z =
                (-(rcossin_tbl + 1)[((g_frameCounter << 7) & ANGLE_MASK) * 2] * 320 >> 12) + self->position.z;
            angles.heading = ((-g_frameCounter << 7) + ANGLE_180) & ANGLE_MASK;
            quad->corners[1] = quad->corners[0];
            MoveShortPositionByRotation(&quad->corners[1].x, &angles, 0, 0, -length);
            quad->corners[2].x =
                (rcossin_tbl[(((g_frameCounter + 1) << 7) & ANGLE_MASK) * 2] * 320 >> 12) + self->position.x;
            quad->corners[2].z =
                (-(rcossin_tbl + 1)[(((g_frameCounter + 1) << 7) & ANGLE_MASK) * 2] * 320 >> 12) + self->position.z;
            angles.heading = ((-(g_frameCounter + 1) << 7) + ANGLE_180) & ANGLE_MASK;
            quad->corners[3] = quad->corners[2];
            MoveShortPositionByRotation(&quad->corners[3].x, &angles, 0, 0, -length);
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            gte_ldv3c(&quad->corners[0]);
            gte_rtpt();
        } else {
            quad->corners[2].x =
                (rcossin_tbl[(((g_frameCounter + i + 1) << 7) & ANGLE_MASK) * 2] * 320 >> 12) + self->position.x;
            quad->corners[2].z =
                (-(rcossin_tbl + 1)[(((g_frameCounter + i + 1) << 7) & ANGLE_MASK) * 2] * 320 >> 12) + self->position.z;
            angles.heading = ((-(g_frameCounter + i + 1) << 7) + ANGLE_180) & ANGLE_MASK;
            quad->corners[3] = quad->corners[2];
            MoveShortPositionByRotation(&quad->corners[3].x, &angles, 0, 0, -length);
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            gte_ldv0(&quad->corners[2]);
            gte_rtps();
        }
        gte_ldv0(&quad->corners[3]);
        gte_stsxy3(&quad->screenCorners[0], &quad->screenCorners[1], &quad->screenCorners[2]);
        gte_rtps();
        gte_stsxy(&quad->screenCorners[3]);
        gte_avsz4();
        gte_stotz(&quad->depth);
        if (quad->depth >= 1 && quad->depth <= g_drawDistance) {
            packet = g_nextPacket;
            setDrawTPage(packet, 1, 1, 0x3e);
            packet[0] = PACKET_TAG(packet + 2, 1);
            packet += 2;
            CopyScreenPoint(&packet[2], &quad->screenCorners[0]); /* frame interpolation */
            CopyScreenPoint(&packet[4], &quad->screenCorners[1]); /* frame interpolation */
            CopyScreenPoint(&packet[6], &quad->screenCorners[2]); /* frame interpolation */
            CopyScreenPoint(&packet[8], &quad->screenCorners[3]); /* frame interpolation */
            packet[1] = (quad->colors + (i & 7))->value | 0x3a000000;
            packet[3] = 0;
            packet[5] = (quad->colors + ((i + 1) & 7))->value;
            packet[7] = 0;
            packet[0] = g_orderingTable[quad->depth] | 0x8000000;
            g_orderingTable[quad->depth] = PACKET_ADDRESS(g_nextPacket);
            packet += 9;
            g_nextPacket = packet;
        }
    }
    EndFITeleportLight(); /* frame interpolation */
    if (self->state < 3) {
        spark = CreateStageUnit();
        if (spark != 0) {
            spark->flags = 3;
            spark->type = 0x1e;
            spark->variant = 3;
            spark->spawnFlags |= 6;
            angle = NEXT_RANDOM2() & ANGLE_MASK;
            spark->position.x = (rcossin_tbl[angle * 2] >> 4) + self->position.x;
            spark->position.y = self->position.y;
            spark->position.z = ((rcossin_tbl + 1)[angle * 2] >> 4) + self->position.z;
            spark->extra.stopDistance = 0;
            spark->spawn.settings.spawnSetting = 0;
            spark->spawn.settings.spawnSetting2 = -((NEXT_RANDOM2() & 3) + 8);
            spark->spawn.settings.spawnSetting3 = 0;
            spark->spawn.settings.spawnSetting4 = 0;
            SPARK_LINE_UNIT_DATA(spark)->tailX = 0;
            SPARK_LINE_UNIT_DATA(spark)->tailY = 24 - (NEXT_RANDOM2() & 0xf);
            SPARK_LINE_UNIT_DATA(spark)->tailZ = 0;
            SPARK_LINE_UNIT_DATA(spark)->lifetime = 56 - (NEXT_RANDOM2() & 0xf);
            SPARK_LINE_UNIT_DATA(spark)->red = 192;
            SPARK_LINE_UNIT_DATA(spark)->green = 192;
            SPARK_LINE_UNIT_DATA(spark)->blue = 0;
        }
    }
    data->timer++;
}

/* 0x800F57B4 */
void DrawColoredFadeQuads(Unit *self, EnergyBallBurstData *data)
{
    uint32_t *packet;
    uint32_t brightness;
    uint32_t size;
    uint32_t red, green, blue;
    uint32_t value;

    packet = g_nextEffectPacket;
    size = (uint16_t)self->spawn.values.spawnValue * (12 - data->timer) >> 4;
    brightness = data->timer * 32;
    red = data->red * brightness >> 8;
    green = data->green * brightness >> 8;
    blue = data->blue * brightness >> 8;
    value = (green << 8) | 0xf0000000;
    value = red | value | blue << 16;
    packet[3] = packet[9] = packet[15] = 0x22000000;
    packet[1] = packet[7] = value;
    memcpy(&value, &self->position, sizeof(value));
    packet[2] = packet[8] = packet[14] = value;
    packet[4] = packet[10] = packet[16] = 0x20000 | (uint16_t)self->position.z;
    packet[5] = ((size - 16) << 16) | size;
    packet[11] = ((size + 16) << 16) | size;
    packet[0] = packet[6] = packet[12] = 0x4000;
    packet[17] = (size - 16) << 16;
    red = data->red * brightness >> 8;
    green = data->green * brightness >> 8;
    blue = data->blue * brightness >> 8;
    value = (green << 8) | 0xf0000000;
    value = red | value | blue << 16;
    packet[13] = value;
    packet += 18;
    g_nextEffectPacket = packet;
}

/* 0x800F7868 */
void UpdateFingeriiChargeArcs(Unit *self)
{
    int segmentLength;
    int j;
    int i;
    int k;
    int reach;
    int width;
    int fade;
    int direction;
    int boltLength;
    Unit *spark;
    uint8_t state;
    uint32_t *firstPacket;
    uint32_t *packet;
    FingeriiArcDrawing *work = &g_fingeriiArcDrawing;

    work->baseColor.word = 0x6080c0;
    if (self->step == 0) {
        switch (self->state) {
            case 0:
                self->spawn.settings.spawnSetting4 = 3;
                self->phase = 16;
                self->subPhase = 8;
                for (j = 0; j < 3; j++) {
                    spark = CreateStageUnit();
                    if (spark != 0) {
                        spark->flags = 3;
                        spark->type = 0xd;
                        spark->spawnFlags |= 6;
                        spark->subtype = 0;
                        spark->variant = 0;
                        spark->statsRow = 0;
                        *(uint32_t *)&spark->spawn.spawnSettings = 0;
                        FINGERII_ENERGY_RING_DATA(spark)->rotationX = NEXT_RANDOM2();
                        FINGERII_ENERGY_RING_DATA(spark)->rotationY = NEXT_RANDOM2();
                        FINGERII_ENERGY_RING_DATA(spark)->rotationZ = NEXT_RANDOM2();
                        FINGERII_ENERGY_RING_DATA(spark)->spinSpeed = 16;
                        FINGERII_ENERGY_RING_DATA(spark)->lifetime = 8;
                        FINGERII_ENERGY_RING_DATA(spark)->growing = 80;
                        FINGERII_ENERGY_RING_DATA(spark)->size = 8;
                        FINGERII_ENERGY_RING_DATA(spark)->sizeStep = 36;
                        FINGERII_ENERGY_RING_DATA(spark)->red = work->baseColor.rgb.r >> 1;
                        FINGERII_ENERGY_RING_DATA(spark)->green = work->baseColor.rgb.g >> 1;
                        FINGERII_ENERGY_RING_DATA(spark)->blue = work->baseColor.rgb.b >> 1;
                        FINGERII_ENERGY_RING_DATA(spark)->innerScale = 24;
                        FINGERII_ENERGY_RING_DATA(spark)->blend = 12;
                        FINGERII_ENERGY_RING_DATA(spark)->orderYXZ = 0;
                        *(PaddedShortVector *)&spark->position = *(PaddedShortVector *)&self->position;
                    }
                }
                HIT_RECORD_DATA(self)->x = self->position.x;
                HIT_RECORD_DATA(self)->z = self->position.z;
                work->workVector.x = self->position.x << 16;
                work->workVector.y = self->position.y << 16;
                work->workVector.z = self->position.z << 16;
                PlaySoundAt(SOUND_FINGERII_CHARGE, (EntityPosition *)&work->workVector);
                break;
            case 1:
                self->subPhase = 7;
                break;
            case 2:
                break;
            case 3:
                self->subPhase = 8;
                break;
        }
        self->step = 1;
    }
    if (self->flags & ENTITY_VISIBLE) {
        gte_SetRotMatrix(&g_viewMatrix);
        gte_SetTransMatrix(&g_viewMatrix);
        gte_ldv0(&self->position);
        gte_rt();
        gte_stlvnl(&work->points.view.viewCenter);
        work->points.view.viewCenter.z >>= 2;
        if (work->points.view.viewCenter.z < g_drawDistance) {
            work->glowColor.word = 0;
            work->glowColor.rgb.r = (g_sinTable64[self->phase & 0x3f] >> 6) + 96;
            work->glowColor.rgb.g = (g_cosTable64[(self->phase >> 1) & 0x3f] >> 6) + 96;
            work->glowColor.rgb.b = (g_sinTable64[self->phase >> 2] >> 6) + 96;
            BeginFIChargeArcs(self, (signed char)self->spawn.settings.spawnSetting4 * 16, self->phase, work->glowColor.word); /* frame interpolation */
            if (self->state == 1 || self->state == 2) {
                boltLength = (signed char)self->spawn.settings.spawnSetting4 * 16;
                segmentLength = boltLength / 7;
                for (j = 0; j < 3; j++) {
                    AddFIChargeArcBolt(g_randomSeed); /* frame interpolation */
                    work->firstColor.word = work->secondColor.word = work->baseColor.word;
                    work->secondColor.rgb.r -= 8;
                    work->secondColor.rgb.g -= 8;
                    work->secondColor.rgb.b -= 8;
                    direction = (j + self->phase) & 7;
                    work->boltAngles.x = 512 - (NEXT_RANDOM2() & 0x3ff) + ((direction < 4) ? 512 : 2560);
                    work->boltAngles.y = ((direction & 3) << 10) + 768 - (NEXT_RANDOM2() & 0x1ff);
                    work->boltAngles.z = 128 - (NEXT_RANDOM2() & 0xff);
                    work->matrix.words[0] = 4096;
                    work->matrix.words[1] = 0;
                    work->matrix.words[2] = 4096;
                    work->matrix.words[3] = 0;
                    work->matrix.words[4] = 4096;
                    work->matrix.matrix.translation[0] = 0;
                    work->matrix.matrix.translation[1] = 0;
                    work->matrix.matrix.translation[2] = 0;
                    RotMatrixYXZ_gte(&work->boltAngles, &work->matrix.matrix);
                    gte_SetRotMatrix(&work->matrix.matrix);
                    gte_SetTransMatrix(&work->matrix.matrix);
                    width = 2;
                    work->points.vertices[0].x = -width;
                    work->points.vertices[0].y = 0;
                    work->points.vertices[0].z = 32;
                    work->points.vertices[1].x = 0;
                    work->points.vertices[1].y = -width;
                    work->points.vertices[1].z = 32;
                    work->points.vertices[2].x = 0;
                    work->points.vertices[2].y = width;
                    work->points.vertices[2].z = 32;
                    work->points.vertices[3].x = width;
                    work->points.vertices[3].y = 0;
                    work->points.vertices[3].z = 32;
                    work->points.vertices[4].x = 0;
                    work->points.vertices[4].y = 0;
                    work->points.vertices[4].z = 32;
                    for (k = 0; k < 5; k++) {
                        gte_ldv0(&work->points.vertices[k]);
                        gte_rt();
                        gte_stlvnl(&work->workVector);
                        work->points.vertices[k].x = (work->workVector.x + self->position.x) << g_mapScaleShift;
                        work->points.vertices[k].y = (work->workVector.y + self->position.y) << g_mapScaleShift;
                        work->points.vertices[k].z = (work->workVector.z + self->position.z) << g_mapScaleShift;
                    }
                    gte_SetRotMatrix(&g_viewMatrix);
                    gte_SetTransMatrix(&g_viewMatrix);
                    gte_ldv3(&work->points.vertices[0], &work->points.vertices[1], &work->points.vertices[2]);
                    gte_rtpt();
                    gte_ldv0(&work->points.vertices[3]);
                    gte_stsxy3(&work->screenPoints[0], &work->screenPoints[1], &work->screenPoints[2]);
                    gte_rtps();
                    gte_stsxy(&work->screenPoints[3]);
                    gte_avsz4();
                    gte_stotz(&work->previousDepth);
                    gte_ldv0(&work->points.vertices[4]);
                    gte_rtps();
                    gte_stsxy(&work->screenPoints[4]);
                    for (i = 0; i < 6; i++) {
                        NEXT_RANDOM2();
                        work->segmentAngles.x = ((128 - (g_randomSeed & 0xff)) >> (i >> 1)) + work->boltAngles.x;
                        NEXT_RANDOM2();
                        work->segmentAngles.y = ((64 - (g_randomSeed & 0x7f)) >> (i >> 1)) + work->boltAngles.y;
                        NEXT_RANDOM2();
                        work->segmentAngles.z = ((32 - (g_randomSeed & 0x3f)) >> (i >> 1)) + work->boltAngles.z;
                        work->matrix.words[0] = 4096;
                        work->matrix.words[1] = 0;
                        work->matrix.words[2] = 4096;
                        work->matrix.words[3] = 0;
                        work->matrix.words[4] = 4096;
                        work->matrix.matrix.translation[0] = 0;
                        work->matrix.matrix.translation[1] = 0;
                        work->matrix.matrix.translation[2] = 0;
                        RotMatrixYXZ_gte(&work->segmentAngles, &work->matrix.matrix);
                        gte_SetRotMatrix(&work->matrix.matrix);
                        gte_SetTransMatrix(&work->matrix.matrix);
                        if (i != 5) {
                            reach = (i + 1) * segmentLength - (NEXT_RANDOM2() & 0xf) + 40;
                        } else {
                            reach = boltLength;
                        }
                        width = (NEXT_RANDOM2() & 7) + 5 + i;
                        work->points.vertices[5].x = -width;
                        work->points.vertices[5].y = 0;
                        work->points.vertices[5].z = reach;
                        work->points.vertices[6].x = 0;
                        work->points.vertices[6].y = -width;
                        work->points.vertices[6].z = reach;
                        work->points.vertices[7].x = 0;
                        work->points.vertices[7].y = width;
                        work->points.vertices[7].z = reach;
                        work->points.vertices[8].x = width;
                        work->points.vertices[8].y = 0;
                        work->points.vertices[8].z = reach;
                        work->points.vertices[9].x = 0;
                        work->points.vertices[9].y = 0;
                        work->points.vertices[9].z = reach;
                        for (k = 5; k < 10; k++) {
                            gte_ldv0(&work->points.vertices[k]);
                            gte_rt();
                            gte_stlvnl(&work->workVector);
                            work->points.vertices[k].x = (work->workVector.x + self->position.x) << g_mapScaleShift;
                            work->points.vertices[k].y = (work->workVector.y + self->position.y) << g_mapScaleShift;
                            work->points.vertices[k].z = (work->workVector.z + self->position.z) << g_mapScaleShift;
                        }
                        gte_SetRotMatrix(&g_viewMatrix);
                        gte_SetTransMatrix(&g_viewMatrix);
                        gte_ldv0(&work->points.vertices[9]);
                        gte_rtps();
                        gte_stsxy(&work->screenPoints[9]);
                        if (CHARGE_ARC_SCREEN_Y(4) < CHARGE_ARC_SCREEN_Y(9)) {
                            if (CHARGE_ARC_SCREEN_Y(4) > 240) {
                                goto next;
                            }
                        } else if (CHARGE_ARC_SCREEN_Y(4) < 0) {
                            goto next;
                        }
                        if (CHARGE_ARC_SCREEN_X(4) < CHARGE_ARC_SCREEN_X(9)) {
                            if (CHARGE_ARC_SCREEN_X(4) > 320) {
                                goto next;
                            }
                        } else if (CHARGE_ARC_SCREEN_X(4) < 0) {
                            goto next;
                        }
                        gte_ldv3(&work->points.vertices[5], &work->points.vertices[6], &work->points.vertices[7]);
                        gte_rtpt();
                        gte_ldv0(&work->points.vertices[8]);
                        gte_stsxy3(&work->screenPoints[5], &work->screenPoints[6], &work->screenPoints[7]);
                        gte_rtps();
                        gte_stsxy(&work->screenPoints[8]);
                        gte_avsz4();
                        gte_stotz(&work->segmentDepth);
                        work->averageDepth = (work->previousDepth + work->segmentDepth) >> 1;
                        if (work->averageDepth >= 1) {
                            packet = g_nextPacket;
                            setDrawTPage(packet, 1, 1, 0x3e);
                            packet[0] = PACKET_TAG(packet + 2, 1);
                            packet += 2;
                            CopyScreenPoint(&packet[2], &work->screenPoints[0]); /* frame interpolation */
                            CopyScreenPoint(&packet[4], &work->screenPoints[5]); /* frame interpolation */
                            CopyScreenPoint(&packet[6], &work->screenPoints[4]); /* frame interpolation */
                            CopyScreenPoint(&packet[8], &work->screenPoints[9]); /* frame interpolation */
                            packet[1] = 0x3a000000;
                            packet[3] = 0;
                            packet[5] = work->firstColor.word;
                            packet[7] = work->secondColor.word;
                            packet[0] = PACKET_TAG(packet + 9, 8);
                            packet += 9;
                            CopyScreenPoint(&packet[2], &work->screenPoints[4]); /* frame interpolation */
                            CopyScreenPoint(&packet[4], &work->screenPoints[9]); /* frame interpolation */
                            CopyScreenPoint(&packet[6], &work->screenPoints[3]); /* frame interpolation */
                            CopyScreenPoint(&packet[8], &work->screenPoints[8]); /* frame interpolation */
                            packet[1] = work->firstColor.word | 0x3a000000;
                            packet[3] = work->secondColor.word;
                            packet[5] = 0;
                            packet[7] = 0;
                            packet[0] = PACKET_TAG(packet + 9, 8);
                            packet += 9;
                            CopyScreenPoint(&packet[2], &work->screenPoints[1]); /* frame interpolation */
                            CopyScreenPoint(&packet[4], &work->screenPoints[6]); /* frame interpolation */
                            CopyScreenPoint(&packet[6], &work->screenPoints[4]); /* frame interpolation */
                            CopyScreenPoint(&packet[8], &work->screenPoints[9]); /* frame interpolation */
                            packet[1] = 0x3a000000;
                            packet[3] = 0;
                            packet[5] = work->firstColor.word;
                            packet[7] = work->secondColor.word;
                            packet[0] = PACKET_TAG(packet + 9, 8);
                            packet += 9;
                            CopyScreenPoint(&packet[2], &work->screenPoints[4]); /* frame interpolation */
                            CopyScreenPoint(&packet[4], &work->screenPoints[9]); /* frame interpolation */
                            CopyScreenPoint(&packet[6], &work->screenPoints[2]); /* frame interpolation */
                            CopyScreenPoint(&packet[8], &work->screenPoints[7]); /* frame interpolation */
                            packet[1] = work->firstColor.word | 0x3a000000;
                            packet[3] = work->secondColor.word;
                            packet[5] = 0;
                            packet[7] = 0;
                            packet[0] = g_orderingTable[work->averageDepth] | 0x8000000;
                            packet += 9;
                            g_orderingTable[work->averageDepth] = PACKET_ADDRESS(g_nextPacket);
                            g_nextPacket = packet;
                        }
                        CopyScreenPoint(&work->screenPoints[0], &work->screenPoints[5]); /* frame interpolation */
                        CopyScreenPoint(&work->screenPoints[1], &work->screenPoints[6]); /* frame interpolation */
                        CopyScreenPoint(&work->screenPoints[2], &work->screenPoints[7]); /* frame interpolation */
                        CopyScreenPoint(&work->screenPoints[3], &work->screenPoints[8]); /* frame interpolation */
                        CopyScreenPoint(&work->screenPoints[4], &work->screenPoints[9]); /* frame interpolation */
                        work->previousDepth = work->segmentDepth;
                        work->firstColor.word = work->secondColor.word;
                        work->secondColor.rgb.r -= 8;
                        work->secondColor.rgb.g -= 8;
                        work->secondColor.rgb.b -= 8;
                    }
                    work->matrix.words[0] = 4096;
                    work->matrix.words[1] = 0;
                    work->matrix.words[2] = 4096;
                    work->matrix.words[3] = 0;
                    work->matrix.words[4] = 4096;
                    work->matrix.matrix.translation[0] = 0;
                    work->matrix.matrix.translation[1] = 0;
                    work->matrix.matrix.translation[2] = 0;
                    RotMatrixYXZ_gte(&work->segmentAngles, &work->matrix.matrix);
                    gte_SetRotMatrix(&work->matrix.matrix);
                    gte_SetTransMatrix(&work->matrix.matrix);
                    work->nextRingVertex.z = 0;
                    work->firstRingVertex.z = 0;
                    work->points.vertices[1] = work->points.vertices[3] = work->points.vertices[9];
                    for (i = 0; i < 8; i++) {
                        gte_SetRotMatrix(&work->matrix.matrix);
                        gte_SetTransMatrix(&work->matrix.matrix);
                        if (i == 0) {
                            work->firstRingVertex.x = g_cosTable64[0] >> 6;
                            work->firstRingVertex.y = -(g_sinTable64[0] >> 6);
                            gte_ldv0(&work->firstRingVertex);
                            gte_rt();
                            work->nextRingVertex.x = g_cosTable64[8] >> 6;
                            work->nextRingVertex.y = -(g_sinTable64[8] >> 6);
                            gte_stlvnl(&work->workVector);
                            work->points.vertices[0].x = (short)work->workVector.x + work->points.vertices[1].x;
                            work->points.vertices[0].y = (short)work->workVector.y + work->points.vertices[1].y;
                            work->points.vertices[0].z = (short)work->workVector.z + work->points.vertices[1].z;
                            gte_ldv0(&work->nextRingVertex);
                            gte_rt();
                            gte_stlvnl(&work->workVector);
                            work->points.vertices[2].x = (short)work->workVector.x + work->points.vertices[1].x;
                            work->points.vertices[2].y = (short)work->workVector.y + work->points.vertices[1].y;
                            work->points.vertices[2].z = (short)work->workVector.z + work->points.vertices[1].z;
                            gte_SetRotMatrix(&g_viewMatrix);
                            gte_SetTransMatrix(&g_viewMatrix);
                            gte_ldv3c(work->points.vertices);
                            gte_rtpt();
                        } else {
                            work->nextRingVertex.x = g_cosTable64[((i + 1) * 8) & 0x3f] >> 6;
                            work->nextRingVertex.y = -(g_sinTable64[((i + 1) * 8) & 0x3f] >> 6);
                            gte_ldv0(&work->nextRingVertex);
                            gte_rt();
                            gte_stlvnl(&work->workVector);
                            work->points.vertices[2].x = (short)work->workVector.x + work->points.vertices[1].x;
                            work->points.vertices[2].y = (short)work->workVector.y + work->points.vertices[1].y;
                            work->points.vertices[2].z = (short)work->workVector.z + work->points.vertices[1].z;
                            gte_SetRotMatrix(&g_viewMatrix);
                            gte_SetTransMatrix(&g_viewMatrix);
                            gte_ldv0(&work->points.vertices[2]);
                            gte_rtps();
                        }
                        gte_ldv0(&work->points.vertices[3]);
                        gte_stsxy3(&work->screenPoints[0], &work->screenPoints[1], &work->screenPoints[2]);
                        gte_rtps();
                        gte_stsxy(&work->screenPoints[3]);
                        gte_avsz4();
                        gte_stotz(&work->previousDepth);
                        if (work->previousDepth >= 1) {
                            packet = g_nextPacket;
                            setDrawTPage(packet, 1, 1, 0x3e);
                            packet[0] = PACKET_TAG(packet + 2, 1);
                            packet += 2;
                            CopyScreenPoint(&packet[2], &work->screenPoints[0]); /* frame interpolation */
                            CopyScreenPoint(&packet[4], &work->screenPoints[1]); /* frame interpolation */
                            CopyScreenPoint(&packet[6], &work->screenPoints[2]); /* frame interpolation */
                            packet[1] = 0x32000000;
                            packet[3] = work->glowColor.word;
                            packet[5] = 0;
                            packet[0] = g_orderingTable[work->previousDepth] | 0x6000000;
                            firstPacket = g_nextPacket;
                            packet += 7;
                            g_nextPacket = packet;
                            g_orderingTable[work->previousDepth] = PACKET_ADDRESS(firstPacket);
                        }
                    }
                next:;
                }
                NEXT_RANDOM2();
                if ((g_randomSeed & 3) == 0) {
                    work->workVector.x = self->position.x << 16;
                    work->workVector.y = self->position.y << 16;
                    work->workVector.z = self->position.z << 16;
                    PlaySoundAt(SOUND_FINGERII_CHARGE_ARC, (EntityPosition *)&work->workVector);
                }
            }
            work->glowColor.rgb.r >>= 1;
            work->glowColor.rgb.g >>= 1;
            work->glowColor.rgb.b >>= 1;
            if (self->state == 0) {
                fade = 8 - self->subPhase;
                work->glowColor.rgb.r = work->glowColor.rgb.r * fade / 8;
                work->glowColor.rgb.g = work->glowColor.rgb.g * fade / 8;
                work->glowColor.rgb.b = work->glowColor.rgb.b * fade / 8;
            } else if (self->state == 3) {
                work->glowColor.rgb.r = (uint32_t)(work->glowColor.rgb.r * self->subPhase) >> 3;
                work->glowColor.rgb.g = (uint32_t)(work->glowColor.rgb.g * self->subPhase) >> 3;
                work->glowColor.rgb.b = (uint32_t)(work->glowColor.rgb.b * self->subPhase) >> 3;
            }
            boltLength = ((signed char)self->spawn.settings.spawnSetting4 + 2) * 16;
            work->matrix.words[0] = 4096;
            work->matrix.words[1] = 0;
            work->matrix.words[2] = 4096;
            work->matrix.words[3] = 0;
            work->matrix.words[4] = 4096;
            work->matrix.matrix.translation[0] = 0;
            work->matrix.matrix.translation[1] = 0;
            work->matrix.matrix.translation[2] = 0;
            work->boltAngles.x = g_cameraState.rotation.angles.pitch;
            work->boltAngles.y = g_cameraState.rotation.angles.yaw;
            work->boltAngles.z = (NEXT_RANDOM2() * 2) & 0xfff;
            RotMatrixYXZ(&work->boltAngles, &work->matrix.matrix);
            FIChargeArcsBall(boltLength, &work->boltAngles, work->glowColor.word); /* frame interpolation */
            work->nextRingVertex.z = 0;
            work->firstRingVertex.z = 0;
            work->points.vertices[1].x = (work->points.vertices + 3)->x = self->position.x << g_mapScaleShift;
            work->points.vertices[1].y = (work->points.vertices + 3)->y = self->position.y << g_mapScaleShift;
            work->points.vertices[1].z = (work->points.vertices + 3)->z = self->position.z << g_mapScaleShift;
            gte_SetRotMatrix(&work->matrix.matrix);
            gte_SetTransMatrix(&work->matrix.matrix);
            work->points.vertices[0].x = 0;
            work->points.vertices[0].y = 0;
            work->points.vertices[0].z = -280;
            gte_ldv0(work->points.vertices);
            gte_rt();
            gte_stlvnl(&work->workVector);
            work->points.vertices[0].x = (work->workVector.x + self->position.x) << g_mapScaleShift;
            work->points.vertices[0].y = (work->workVector.y + self->position.y) << g_mapScaleShift;
            work->points.vertices[0].z = (work->workVector.z + self->position.z) << g_mapScaleShift;
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            gte_ldv0(work->points.vertices);
            gte_rtps();
            gte_stszotz(&work->segmentDepth);
            for (j = 0; j < 16; j++) {
                gte_SetRotMatrix(&work->matrix.matrix);
                gte_SetTransMatrix(&work->matrix.matrix);
                if (j == 0) {
                    work->firstRingVertex.x = g_cosTable64[0] * boltLength >> 12;
                    work->firstRingVertex.y = -(g_sinTable64[0] * boltLength >> 12);
                    gte_ldv0(&work->firstRingVertex);
                    gte_rt();
                    work->nextRingVertex.x = g_cosTable64[4] * boltLength >> 12;
                    work->nextRingVertex.y = -(g_sinTable64[4] * boltLength >> 12);
                    gte_stlvnl(&work->workVector);
                    work->points.vertices[0].x = (work->workVector.x + self->position.x) << g_mapScaleShift;
                    work->points.vertices[0].y = (work->workVector.y + self->position.y) << g_mapScaleShift;
                    work->points.vertices[0].z = (work->workVector.z + self->position.z) << g_mapScaleShift;
                    gte_ldv0(&work->nextRingVertex);
                    gte_rt();
                    gte_stlvnl(&work->workVector);
                    work->points.vertices[2].x = (work->workVector.x + self->position.x) << g_mapScaleShift;
                    work->points.vertices[2].y = (work->workVector.y + self->position.y) << g_mapScaleShift;
                    work->points.vertices[2].z = (work->workVector.z + self->position.z) << g_mapScaleShift;
                    gte_SetRotMatrix(&g_viewMatrix);
                    gte_SetTransMatrix(&g_viewMatrix);
                    gte_ldv3c(work->points.vertices);
                    gte_rtpt();
                } else {
                    work->nextRingVertex.x = g_cosTable64[((j + 1) * 4) & 0x3f] * boltLength >> 12;
                    work->nextRingVertex.y = -(g_sinTable64[((j + 1) * 4) & 0x3f] * boltLength >> 12);
                    gte_ldv0(&work->nextRingVertex);
                    gte_rt();
                    gte_stlvnl(&work->workVector);
                    work->points.vertices[2].x = (work->workVector.x + self->position.x) << g_mapScaleShift;
                    work->points.vertices[2].y = (work->workVector.y + self->position.y) << g_mapScaleShift;
                    work->points.vertices[2].z = (work->workVector.z + self->position.z) << g_mapScaleShift;
                    gte_SetRotMatrix(&g_viewMatrix);
                    gte_SetTransMatrix(&g_viewMatrix);
                    gte_ldv0(&work->points.vertices[2]);
                    gte_rtps();
                }
                gte_ldv0(&work->points.vertices[3]);
                gte_stsxy3(&work->screenPoints[0], &work->screenPoints[1], &work->screenPoints[2]);
                gte_rtps();
                gte_stsxy(&work->screenPoints[3]);
                gte_avsz4();
                gte_stotz(&work->previousDepth);
                work->previousDepth = (work->previousDepth + work->segmentDepth) >> 1;
                if (work->previousDepth >= 1) {
                    packet = g_nextPacket;
                    setDrawTPage(packet, 1, 1, 0x3e);
                    packet[0] = PACKET_TAG(packet + 2, 1);
                    packet += 2;
                    CHARGE_ARC_SCREEN_X(4) = (CHARGE_ARC_SCREEN_X(0) * 15 + CHARGE_ARC_SCREEN_X(1)) >> 4;
                    CHARGE_ARC_SCREEN_Y(4) = (CHARGE_ARC_SCREEN_Y(0) * 15 + CHARGE_ARC_SCREEN_Y(1)) >> 4;
                    CHARGE_ARC_SCREEN_X(5) = (CHARGE_ARC_SCREEN_X(2) * 15 + CHARGE_ARC_SCREEN_X(3)) >> 4;
                    CHARGE_ARC_SCREEN_Y(5) = (CHARGE_ARC_SCREEN_Y(2) * 15 + CHARGE_ARC_SCREEN_Y(3)) >> 4;
                    CopyScreenPoint(&packet[2], &work->screenPoints[0]); /* frame interpolation */
                    HOOK_CORNER_BETWEEN(packet, 1, &work->screenPoints[0], 1, 16); /* frame interpolation */
                    HOOK_CORNER_BETWEEN(packet, 3, &work->screenPoints[2], 1, 16); /* frame interpolation */
                    packet[4] = work->screenPoints[4];
                    CopyScreenPoint(&packet[6], &work->screenPoints[2]); /* frame interpolation */
                    packet[8] = work->screenPoints[5];
                    packet[1] = 0x3a000000;
                    packet[3] = work->glowColor.word;
                    packet[5] = 0;
                    packet[7] = work->glowColor.word;
                    packet[0] = PACKET_TAG(packet + 9, 8);
                    packet += 9;
                    packet[2] = work->screenPoints[4];
                    CopyScreenPoint(&packet[4], &work->screenPoints[1]); /* frame interpolation */
                    HOOK_CORNER_BETWEEN(packet, 0, &work->screenPoints[0], 1, 16); /* frame interpolation */
                    HOOK_CORNER_BETWEEN(packet, 2, &work->screenPoints[2], 1, 16); /* frame interpolation */
                    packet[6] = work->screenPoints[5];
                    packet[1] = work->glowColor.word | 0x32000000;
                    packet[3] = 0;
                    packet[5] = work->glowColor.word;
                    packet[0] = g_orderingTable[work->previousDepth] | 0x6000000;
                    g_orderingTable[work->previousDepth] = PACKET_ADDRESS(g_nextPacket);
                    packet += 7;
                    g_nextPacket = packet;
                }
            }
        }
    }
    EndFIChargeArcs(); /* frame interpolation */
    if (self->state == 1 || self->state == 2) {
        AddHitSphere(&self->position.x, HIT_RECORD_DATA(self),
                     (self->index << 24) | 0x680000 | ((signed char)self->spawn.settings.spawnSetting4 << 2),
                     self->extra.damage | HIT_ATTACK);
        HIT_RECORD_DATA(self)->flags = 0;
        HIT_RECORD_DATA(self)->x = self->position.x;
        HIT_RECORD_DATA(self)->z = self->position.z;
    }
    state = self->state;
    self->phase++;
    if (state == 2) {
        if ((signed char)self->spawn.settings.spawnSetting == 0) {
            self->state = 3;
            self->step = 0;
        }
    } else if (self->subPhase == 0) {
        self->state = state + 1;
        self->step = 0;
    } else {
        if (state == 1) {
            self->spawn.settings.spawnSetting4 += 2;
        }
        self->subPhase--;
    }
    if (self->state == 4) {
        RemoveUnit(self);
    } else {
        self->spawn.settings.spawnSetting = 0;
    }
}

/* 0x800F4198 */
void DrawAttachedGlowPair(Unit *self)
{
    ScenePackedCoordinates position;
    EffectLight *packet;
    int glowColor;
    int outerGlowColor;
    position = GetAttachedEntityPosition(self);
    packet = (EffectLight *)g_nextEffectPacket;
    glowColor = g_unitGlowColors[7 - self->subPhase] * ATTACHED_GLOW_DATA(self)->brightness << 1;
    outerGlowColor = glowColor << 1;
    packet->color = glowColor | 0xf0000000;
    packet->outerColor = outerGlowColor | 0x42000000;
    *(uint32_t *)&packet->x = (uint16_t)position.x | position.y << 16;
    *(uint32_t *)&packet->z = (uint16_t)position.z | 0x30000;
    *(uint32_t *)&packet->innerSize = self->phase;
    packet->arcShape = 0x4000;
    packet++;
    glowColor = g_unitGlowColors[self->subPhase] * ATTACHED_GLOW_DATA(self)->brightness << 2;
    outerGlowColor = glowColor << 1;
    packet->color = glowColor | 0xf0000000;
    packet->outerColor = outerGlowColor | 0x22000000;
    *(uint32_t *)&packet->x = (uint16_t)position.x | position.y << 16;
    *(uint32_t *)&packet->z = (uint16_t)position.z | 0x30000;
    *(uint32_t *)&packet->innerSize = self->phase;
    packet->arcShape = 0x4000;
    packet++;
    g_nextEffectPacket = (uint32_t *)packet;
}

/* 0x800F3810 */
void UpdateSnowstormOverlay(Unit *self)
{
    SnowstormOverlayData *data = (SnowstormOverlayData *)&self->data;
    int x, y;
    int u0, u1, v0, v1;
    int i, j;
    int shade;
    int cellX, cellY;
    int textureU, textureV;
    uint32_t *packet;
    uint32_t *entry;

    if (self->state == 0) {
        data->wave = &g_snowstormOverlayWaves[(self->variant >> 4) & 7];
        if (!(self->variant & 0x80)) {
            self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
        }
        self->state++;
    }
    if (self->variant & 1) {
        self->position.x -= data->wave->xSpeed;
        x = (self->position.x >> 4) + g_cameraState.rotation.angles.yaw;
        u0 = 0x1f;
        u1 = 0;
    } else {
        self->position.x += data->wave->xSpeed;
        u0 = 0;
        x = (self->position.x >> 4) + g_cameraState.rotation.angles.yaw;
        u1 = 0x1f;
    }
    if (self->variant & 2) {
        v0 = 0x1f;
        v1 = 0;
        self->position.z -= data->wave->zSpeed;
        y = (self->position.z >> 4) + g_cameraState.rotation.angles.pitch;
    } else {
        v0 = 0;
        self->position.z += data->wave->zSpeed;
        y = (self->position.z >> 4) + g_cameraState.rotation.angles.pitch;
        v1 = 0x1f;
    }
    if (!(self->flags & ENTITY_VISIBLE)) {
        return;
    }
    if (g_screenWipeActive != 0) {
        return;
    }
    BeginFISnowstorm(self, x, y, data->wave->shadeAmplitude, data->wave->baseShade, self->variant, (uint16_t)self->spawn.values.spawnValue); /* frame interpolation */
    packet = g_nextPacket;
    for (j = 0; j < 9; j++) {
        for (i = -((g_screenExtraWidth + 31) >> 5); i < 11 + ((g_screenExtraWidth + 31) >> 5); i++) { /* widescreen */
            shade = ((TS((x + i * 32) + (y + j * 32)) * data->wave->shadeAmplitude) >> 12) + data->wave->baseShade;
            packet[1] = shade | 0x3e000000 | (shade << 8) | (shade << 16);
            shade =
                ((TS((x + (i + 1) * 32) + (y + j * 32)) * data->wave->shadeAmplitude) >> 12) + data->wave->baseShade;
            packet[4] = shade | (shade << 8) | (shade << 16);
            shade =
                ((TS((x + i * 32) + (y + (j + 1) * 32)) * data->wave->shadeAmplitude) >> 12) + data->wave->baseShade;
            packet[7] = shade | (shade << 8) | (shade << 16);
            shade = ((TS((x + (i + 1) * 32) + (y + (j + 1) * 32)) * data->wave->shadeAmplitude) >> 12) +
                    data->wave->baseShade;
            cellX = -(x & 0x1f) + i * 32;
            cellY = -(y & 0x1f) + j * 32;
            packet[2] = (cellX & 0xffff) | (cellY << 16);
            packet[5] = ((cellX + 32) & 0xffff) | (cellY << 16);
            packet[8] = (cellX & 0xffff) | ((cellY + 32) << 16);
            packet[11] = ((cellX + 32) & 0xffff) | ((cellY + 32) << 16);
            packet[10] = shade | (shade << 8) | (shade << 16);
            if (self->variant & 1) {
                textureU = ~(x + i * 32) & 0x60;
            } else {
                textureU = (x + i * 32) & 0x60;
            }
            if (self->variant & 2) {
                textureV = -((y + j * 32) & 0x60) + 0xe0;
            } else {
                textureV = ((y + j * 32) & 0x60) + 0x80;
            }
            packet[3] = ((textureV + v0) << 8) | 0x7c920000 | (textureU + u0);
            packet[6] = ((textureV + v0) << 8) | 0x2e0000 | (textureU + u1);
            packet[9] = ((textureV + v1) << 8) | (textureU + u0);
            packet[12] = ((textureV + v1) << 8) | (textureU + u1);
            entry = &g_orderingTable[(uint16_t)self->spawn.values.spawnValue];
            packet[0] = *entry | 0xc000000;
            *entry = PACKET_ADDRESS(packet);
            packet += 13;
        }
    }
    g_nextPacket = packet;
    EndFISnowstorm(); /* frame interpolation */
}

/* 0x800F4130 */
void AttachedGlow_DrawTrail(Unit *self)
{
    short depth;
    AttachedEntityWork *attachment = &((AttachedEntityData *)self)->attachment.work;
    unsigned int i;
    uint32_t *slot;
    TrailScreenPair screen;
    ScenePackedCoordinates position;
    uint32_t size;
    uint32_t *packet;
    unsigned color;
    unsigned tailColor;
    int scale;
    short normalY;
    short normalX;
    depth = 0;
    if (self->step <= 3) {
        self->step++;
    }
    position = GetAttachedEntityPosition(self);
    size = ProjectRenderVector(&position.x, self->phase, &depth);
    TransformPlayerRenderVector(&position.x, screen.coordinates);
    attachment->trail[3] = attachment->trail[2];
    attachment->trail[2] = attachment->trail[1];
    attachment->trail[1] = attachment->trail[0];
    CopyScreenPoint(&attachment->trail[0], &screen.points[0]); /* frame interpolation */
    if (size == 0 || depth < 96) {
        return;
    }
    packet = g_nextEffectPacket;
    color = g_unitGlowColors[self->subPhase] * 36;
    packet[1] = color | 0xf1000000;
    packet[3] = color * 2 | 0x22000000;
    CopyScreenPoint(&packet[2], &attachment->trail[0]); /* frame interpolation */
    packet[4] = depth & 0xffff | 0x30000;
    packet[5] = size & 0xffff;
    packet[0] = 0x4000;
    packet += 6;
    g_nextEffectPacket = packet;
    packet = g_nextPacket;
    slot = g_orderingTable + depth;
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = 0xe1000220;
    packet += 2;
    i = self->step - 1;
    while (i-- > 0) {
        color = g_unitGlowColors[self->subPhase] * ((3 - i) << 2) * 4;
        tailColor = g_unitGlowColors[self->subPhase] * ((2 - i) << 2) * 4;
        screen.coordinates[0] = attachment->trail[i].x - attachment->trail[i + 1].x;
        screen.coordinates[1] = attachment->trail[i].y - attachment->trail[i + 1].y;
        scale =
            SquareRoot0(screen.coordinates[0] * screen.coordinates[0] + screen.coordinates[1] * screen.coordinates[1]);
        if (scale == 0) {
            scale = 1;
        }
        scale = (int)(size << 10) / scale;
        normalX = (short)(screen.coordinates[1] * scale + 0x600 >> 10) - 1;
        normalY = (short)(screen.coordinates[0] * scale + 0x600 >> 10) - 1;
        screen.coordinates[0] = attachment->trail[i].x - normalX;
        screen.coordinates[1] = attachment->trail[i].y - normalY;
        screen.coordinates[2] = attachment->trail[i + 1].x - normalX;
        screen.coordinates[3] = attachment->trail[i + 1].y - normalY;
        packet[0] = PACKET_TAG(packet + 9, 8);
        packet[1] = color | 0x3a000000;
        packet[3] = color * 2;
        packet[5] = tailColor;
        packet[7] = tailColor * 2;
        packet[2] = screen.xy[0];
        packet[4] = *(uint32_t *)&attachment->trail[i];
        packet[6] = screen.xy[1];
        packet[8] = *(uint32_t *)&attachment->trail[i + 1];
        packet += 9;
        screen.coordinates[0] = attachment->trail[i].x + normalX;
        screen.coordinates[1] = attachment->trail[i].y + normalY;
        screen.coordinates[2] = attachment->trail[i + 1].x + normalX;
        screen.coordinates[3] = attachment->trail[i + 1].y + normalY;
        packet[0] = PACKET_TAG(packet + 9, 8);
        packet[1] = color * 2 | 0x3a000000;
        packet[3] = color;
        packet[5] = tailColor * 2;
        packet[7] = tailColor;
        packet[2] = *(uint32_t *)&attachment->trail[i];
        packet[4] = screen.xy[0];
        packet[6] = *(uint32_t *)&attachment->trail[i + 1];
        packet[8] = screen.xy[1];
        packet += 9;
    }
    FIGlowTrail(self, &position.x, self->phase, size, attachment->trail, self->step, g_unitGlowColors[self->subPhase], packet); /* frame interpolation */
    if (g_nextPacket != packet - 2) {
        packet[-9] = *slot | 0x8000000;
        *slot = PACKET_LINK(g_nextPacket);
        g_nextPacket = packet;
    }
}

/* 0x800FBB0C */
void DrawThreeFadingSprites(Unit *self, void *argument)
{
    uint32_t *packet;
    int fade;
    int size;
    uint32_t halfSize;
    fade = self->phase << 5;
    packet = g_nextEffectPacket;
    size = ((uint16_t)self->spawn.values.spawnValue * (12 - self->phase)) >> 4;
    packet[1] = packet[7] = packet[13] = 0xf0000000 | ((uint32_t)(self->subPhase * fade) >> 8) |
                                         (((uint32_t)(self->spawn.settings.spawnSetting3 * fade) >> 8) << 8);
    packet[3] = packet[9] = packet[15] = 0x22000000;
    halfSize = (uint32_t)size >> 1;
    packet[2] = packet[8] = packet[14] = *(uint32_t *)&self->position;
    packet[4] = packet[10] = packet[16] = (uint16_t)self->position.z | 0x20000;
    packet[5] = ((halfSize * 3) & 0xfffc) << 14 | halfSize;
    packet[11] = ((halfSize * 5) & 0xfffc) << 14 | halfSize;
    packet[17] = (size & 0xfffe) << 15;
    packet[0] = packet[6] = packet[12] = 0x4000;
    packet += 18;
    g_nextEffectPacket = packet;
}

/* 0x800FAA90 */
void DrawTundraQuadPair(Unit *self, EnergyBallBurstData *data)
{
    uint32_t *packet;
    uint16_t textureLeft;
    uint16_t textureRight;
    int textureTop;
    int textureBottom;

    textureTop = 0xc0;
    textureBottom = textureTop + 0x1f;
    textureLeft = (8 - data->timer) << 5;
    textureRight = textureLeft + 0x1f;
    packet = g_nextEffectPacket;
    packet[1] = 0x2e606060;
    packet[11] = 0x2ec0c0c0;
    packet[2] = packet[12] = *(uint32_t *)&self->position;
    packet[4] = packet[14] = self->position.z;
    packet[3] = packet[13] = textureTop << 8 | 0x7e100000 | textureLeft;
    packet[5] = packet[15] = textureTop << 8 | 0x2f0000 | textureRight;
    packet[7] = packet[17] = textureBottom << 8 | textureLeft;
    packet[9] = packet[19] = textureBottom << 8 | textureRight;
    packet[6] = data->angle << 16 | (uint16_t)self->spawn.values.spawnValue;
    packet[16] = data->angle << 16 | (uint16_t)self->spawn.values.spawnValue * 3 >> 2;
    packet[18] = 0;
    packet[8] = 0;
    packet += 20;
    g_nextEffectPacket = packet;
}

/* 0x800F5BE4 */
void ShoebafunSparkle_Init(Unit *self, CounterUnitData *data)
{
    data->timer = 8;
    QueueFlashSprite(self, data);
    ++self->state;
}

/* 0x800F5C20 */
void ShoebafunSparkle_Rise(Unit *self, CounterUnitData *data)
{
    --data->timer;
    if ((short)data->timer != 0) {
        self->position.y -= 64;
        QueueFlashSprite(self, data);
        return;
    }
    RemoveUnit(self);
}

/* 0x800EB084 */
void CandleFlame_Yosyonke_DrawFlame(Unit *self)
{
    uint16_t *scroll;
    uint32_t *packet;
    FlameDrawPoint scaledPosition;
    /* Dead code - this stack space is never used. */
    uint8_t unused[24];
    int textureLeft;
    int textureRight;
    uint32_t depth;
    int sizeAngle;
    uint16_t scrollValue;
    scroll = (uint16_t *)&self->data;
    if (self->state == 0) {
        self->spawnFlags |= SPAWN_LATE_UPDATE;
        ZeroWordRange(scroll, &self->data.words[3]);
        self->state = 1;
        *scroll += ((uint32_t)(signed char)self->spawn.settings.spawnSetting * 32) & 0xff;
    }
    scaledPosition = *(FlameDrawPoint *)&self->position;
    scaledPosition.vx = (uint32_t)scaledPosition.vx << g_mapScaleShift;
    scaledPosition.vy = (uint32_t)scaledPosition.vy << g_mapScaleShift;
    scaledPosition.vz = (uint32_t)scaledPosition.vz << g_mapScaleShift;
    textureLeft = (short)*scroll;
    textureRight = textureLeft + 0x1f;
    packet = (uint32_t *)g_nextEffectPacket;
    packet[1] = 0x2e808080;
    packet[2] = ((uint32_t)(uint16_t)scaledPosition.vy << 16) | (uint16_t)scaledPosition.vx;
    depth = (uint16_t)scaledPosition.vz;
    packet[3] = textureLeft | 0x7cd24000;
    packet[5] = textureRight | 0x2f4000;
    packet[7] = textureLeft | 0x5f00;
    packet[9] = textureRight | 0x5f00;
    packet[4] = depth;
    sizeAngle = self->spawn.values.spawnValue2;
    packet[8] = 0;
    packet[6] = sizeAngle;
    scrollValue = *scroll;
    g_nextEffectPacket = packet + 10;
    *scroll = (scrollValue + 32) & 0xff;
}

/* 0x800F7AA4 */
void UpdateFallingDebris_KimotomaE(Unit *self)
{
    SVECTOR corner;
    SVECTOR corners[4];
    VECTOR viewPosition;
    int depth;
    MotionUnitData *motion;
    SVECTOR *shape;
    FallingDebrisUV *uv;
    POLY_FT4 *packet;
    unsigned int k;
    int left;
    int right;
    int top;
    int bottom;

    motion = MOTION_UNIT_DATA(self);
    if (self->state == 0) {
        self->state++;
    }
    motion->spinX += self->spawn.values.spawnValue;
    motion->spinY += self->spawn.values.spawnValue2;
    self->position.x += motion->velocityX >> 4;
    self->position.y += motion->velocityY >> 4;
    self->position.z += motion->velocityZ >> 4;
    motion->velocityY += 64;
    if (self->position.y > 0) {
        RemoveUnit(self);
        return;
    }
    ((uint32_t *)&g_modelViewMatrix)[0] = 4096;
    ((uint32_t *)&g_modelViewMatrix)[1] = 0;
    ((uint32_t *)&g_modelViewMatrix)[2] = 4096;
    ((uint32_t *)&g_modelViewMatrix)[3] = 0;
    ((uint32_t *)&g_modelViewMatrix)[4] = 4096;
    ((uint32_t *)&g_modelViewMatrix)[5] = 0;
    ((uint32_t *)&g_modelViewMatrix)[6] = 0;
    ((uint32_t *)&g_modelViewMatrix)[7] = 0;
    RotMatrixYXZ((SVECTOR *)motion, &g_modelViewMatrix);
    shape = g_fallingDebrisQuads[self->variant];
    k = 4;
    while (k-- > 0) {
        corner.x = shape->x;
        corner.y = shape->y;
        corner.z = shape->z;
        ApplyMatrixSV(&g_modelViewMatrix, &corner, &corners[3 - k]);
        shape++;
        corners[3 - k].x += self->position.x;
        corners[3 - k].y += self->position.y;
        corners[3 - k].z += self->position.z;
    }
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    gte_ldv0(&self->position);
    gte_rt();
    gte_stlvnl(&viewPosition);
    if (viewPosition.z <= g_pointDrawDistance * 4 && viewPosition.z >= 48) {
        packet = (POLY_FT4 *)g_nextPacket;
        uv = &g_fallingDebrisUVs[self->variant];
        left = uv->u;
        top = uv->v;
        right = left + uv->w;
        bottom = top + uv->h;
        packet->tag = 0x9000000;
        PRIM_RGBC(packet) = 0x2c808080;
        setTPage(packet, 0, 1, 384, 256);
        setClut(packet, 128, 252);
        *(uint16_t *)&packet->u0 = (top << 8) | left;
        *(uint16_t *)&packet->u1 = (top << 8) | right;
        *(uint16_t *)&packet->u2 = (bottom << 8) | left;
        *(uint16_t *)&packet->u3 = (bottom << 8) | right;
        gte_ldv3c(corners);
        gte_rtpt();
        gte_stsxy3_ft4(packet);
        gte_ldv0(&corners[3]);
        gte_rtps();
        gte_stsxy(&packet->x3);
        gte_avsz4();
        gte_stszotz(&depth);
        addPrims(g_orderingTable + depth, packet, packet);
        packet++;
        g_nextPacket = (uint32_t *)packet;
    }
}

extern UnitFunc g_elysiumLightEffectVariants[];
extern UnitFunc g_mandaRuinsRibbonVariants[];
extern CounterUnitFunc g_shoebafunSparkleStates[];
extern UnitFunc g_saulKadaRuinsBFlameStates[];

/* 0x800F9BB4 */
void UpdateSaulKadaRuinsBFlame(Unit *self)
{
    g_saulKadaRuinsBFlameStates[self->state](self);
}

/* 0x800FEC90 */
void UpdateMandaRuinsUnit(Unit *self)
{
    ENTITY_HANDLER(self, g_mandaRuinsRibbonVariants, variant)(self);
}

/* 0x800F35B0 */
void UpdateElysiumLightEffect(Unit *self)
{
    ENTITY_HANDLER(self, g_elysiumLightEffectVariants, variant)(self);
}

/* 0x800F5BA8 */
void UpdateShoebafunSparkle(Unit *self)
{
    g_shoebafunSparkleStates[self->state](self, COUNTER_UNIT_DATA(self));
}

/* 0x800EB048 */
void UpdateCandleFlame_Yosyonke(Unit *self)
{
    ENTITY_HANDLER(self, g_candleFlameYosyonkeVariants, variant)(self);
}
