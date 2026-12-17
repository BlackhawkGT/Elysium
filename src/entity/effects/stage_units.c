#include "frame_counter.h"
#include "ps1_libgte.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"
#include "model_part_transform_views.h"

#include "ps1_libgpu.h"

#include "ps1_libc.h"
#include "angles.h"
#include "attached_flame_work.h"
#include "attached_glow_states.h"
#include "common_unit_work.h"
#include "effect_functions.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "gpu_primitives.h"
#include "packet_tags.h"
#include "player.h"
#include "player_record.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "units.h"
#include "math_macros.h"
#include "rising_sprite_stream.h"
#include <INLINE_C.H>
#include "camera_orbit.h"
#include "fading_spark_line.h"
#include "libgpu.h"
#include "elysium_light_effect.h"
#include "falling_debris.h"
#include "animation_playback.h"
#include "libgte.h"
#include "map_tile_work.h"
#include "map_drawing.h"
#include "render_functions.h"
#include "sine_cosine_table.h"
#include "stage_sparks.h"
#include "quad_drawing.h"
#include "position_math_functions.h"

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

/* 0x800EEBDC */
void ExplosionFlash_Init(Unit *self, uint8_t *data)
{
    uint32_t seed;
    uint32_t nextSeed;
    uint32_t i;
    self->subPhase = 0x7f;
    self->spawn.settings.spawnSetting3 = 0x7f;
    self->spawn.settings.spawnSetting4 = 0x7f;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    if (self->variant == 0) {
        i = 0;
        do {
            seed = NEXT_RANDOM_SEED2(g_randomSeed);
            nextSeed = NEXT_RANDOM_SEED2(seed);
            g_randomSeed = nextSeed;
            *(i + data) = (seed & 0x3f) | (nextSeed & 3) << 6;
            i++;
        } while (i < 16);
        PlaySoundAtShortPosition(SOUND_EXPLOSION_FLASH, &self->position.x);
        self->phase = 6;
        self->state = 1;
        return;
    }
    self->phase = 6;
    self->state = 2;
}

/* 0x800FA27C */
void RisingSpriteStream_EmitSprites(Unit *self, StreamUnitData *data)
{
    Model *newModel;
    int count;
    int speed;
    int i;
    Model *streamModel;
    PaddedShortVector position;
    count = 0;
    if (self->step == 0) {
        newModel = CreateStageModel();
        if (newModel != 0) {
            newModel->flags = 1;
            newModel->type = 0x11;
            newModel->variant = 0x31;
            newModel->spawnFlags |= (self->spawnFlags & 3) | 4;
            data->streamModel = newModel;
            self->step++;
        }
        if ((signed char)self->spawn.settings.spawnSetting4 != 0) {
            speed = (signed char)self->spawn.settings.spawnSetting3 * 8;
            if (data->speed >= 0)
                speed /= data->speed;
            else
                speed /= -data->speed;
            count = speed / (signed char)self->spawn.settings.spawnSetting4;
        }
        for (i = 0; i < count; i++) {
            position = *(PaddedShortVector *)&self->position;
            position.y += i * (data->speed * (signed char)self->spawn.settings.spawnSetting4);
            SpawnRisingSprite(self, position, self->spawn.values.spawnValue,
                              (signed char)self->spawn.settings.spawnSetting3);
        }
    }
    streamModel = data->streamModel;
    if (streamModel != 0) {
        newModel = streamModel;
        newModel->spawn.values.spawnValue = (uint16_t)self->spawn.values.spawnValue;
        newModel->spawn.settings.spawnSetting3 = self->spawn.settings.spawnSetting3;
        newModel->spawn.settings.spawnSetting4 = 1;
        newModel->position.components.x.value = (uint32_t)self->position.x << 16;
        newModel->position.components.y.value = (uint32_t)self->position.y << 16;
        newModel->position.components.z.value = (uint32_t)self->position.z << 16;
    }
    if (data->timer == 0) {
        SpawnRisingSprite(self, *(PaddedShortVector *)&self->position, self->spawn.values.spawnValue,
                          (signed char)self->spawn.settings.spawnSetting3);
        data->timer = (signed char)self->spawn.settings.spawnSetting4;
    } else {
        data->timer--;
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

extern signed char g_mandaRuinsRibbonSwaySteps[];

/* Fast memory used while drawing the ribbon. */
#define previousScreen (*(PaddedShortVector *)FAST_MEMORY(0x1F800120))
#define segmentScreen (*(PaddedShortVector *)FAST_MEMORY(0x1F800128))
#define segmentPoint (*(SVECTOR *)FAST_MEMORY(0x1F800130))
#define rotatedCenter (*(VECTOR *)FAST_MEMORY(0x1F800160))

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
