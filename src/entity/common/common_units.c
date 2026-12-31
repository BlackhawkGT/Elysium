#include "angles.h"
#include "animation_playback.h"
#include "blade_arm_wall_flash.h"
#include "callbacks_entity.h"
#include "colors.h"
#include "common_entity_dispatchers.h"
#include "common_unit_views.h"
#include "common_unit_work.h"
#include "controller.h"
#include "drache_ships.h"
#include "dust_puff_work.h"
#include "effect_functions.h"
#include "effect_light.h"
#include "effects_small.h"
#include "electric_arc.h"
#include "energy_blast_glow.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "gpu_primitives.h"
#include "gpu_textured_quads.h"
#include "ground_impact_ring.h"
#include "ground_impact_ring_view.h"
#include "libgte.h"
#include "machine_gun_unit_effects.h"
#include "menu_data.h"
#include "message_window.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "models_props.h"
#include "packet_tags.h"
#include "palette_fade.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "rainbow_draw.h"
#include "random.h"
#include "render_data.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "screen_fade_tasks.h"
#include "shop_menu.h"
#include "sine_cosine_table.h"
#include "sky_effects.h"
#include "ps1_libc.h"
#include "ps1_libgte.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "units.h"
#include "vacuum_arm_work.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_unit_updates.h"
#include "wrapped_weapon_updates.h"
#include <INLINE_C.H>

typedef struct FlarePair {
    int16_t xSpeed, ySpeed, forwardSpeed, speedStep;
} FlarePair;

typedef union PaletteFadeWords {
    PaletteFade fade;
    struct {
        uint8_t prefix[offsetof(PaletteFade, from)];
        uint16_t from, to;
        uint8_t dst, mode;
    } packed;
} PaletteFadeWords;

/* 0x800DD6E0 */
CollisionShape g_groundImpactRingFloorTestShape = { -32, 32, -176, 0, -32, 32 };

extern UnitFunc g_bladeArmWallFlashStates[];

extern DustPuffFunc g_dustPuffStates[];

extern void (*g_groundImpactRingStates[])(Unit *self, uint16_t *data);

extern EnergyBlastGlowFunc g_machineGunArmBulletGlowStates[];

extern PaletteFadeFunc g_paletteFadeStates[];

extern void (*g_shieldArmBlockFlashStates[])(Unit *self, uint16_t *data);

extern void (*g_shiningLaserBeamStates[])(Unit *self, ShiningLaserWork *data);

extern void (*g_machineGunArmHitBurstStates[])(Unit *self, uint8_t *data);

#define VRAM_STAGING_BUFFER_BYTES 8192

/* 0x800D8EC0 */
void DustPuff_Init(Unit *self, DustPuffWork *data)
{
    data->settings = &g_dustPuffSettings[self->variant];
    *(FlarePair *)&data->xSpeed = *(FlarePair *)&data->settings->xSpeed;
    {
        uint16_t lifetime = data->settings->lifetime;
        data->age = 0;
        data->lifetime = lifetime;
    }
    self->spawn.values.spawnValue = (self->spawn.values.spawnValue + ANGLE_180) & ANGLE_MASK;
    ++self->state;
}

/* 0x8010A2F8 */
void VacuumArmVortex_SpinWhileInUse(Unit *self, ParticleSet *data)
{
    signed char soundTimer;
    Player *player = &g_player;
    if ((player->specialWeaponInUse & 1) != 0) {
        soundTimer = (signed char)self->spawn.settings.spawnSetting4 - 1;
        self->spawn.settings.spawnSetting4 = soundTimer;
        if (soundTimer == 0) {
            self->spawn.settings.spawnSetting4 = 9;
            PlaySoundAtPlayer(SOUND_VACUUM_ARM_RUNNING);
        }
        self->position.x = player->partPositions[4].x;
        self->position.y = player->partPositions[4].y;
        self->position.z = player->partPositions[4].z;
        if ((signed char)self->spawn.settings.spawnSetting3 < 8) {
            self->spawn.settings.spawnSetting3++;
        }
    } else {
        PlaySoundAtPlayer(SOUND_VACUUM_ARM_STOP);
        self->state++;
    }
    DrawVacuumArmVortex(self, data);
}

/* 0x8010A438 */
void DrawVacuumArmVortex(Unit *self, ParticleSet *sparks)
{
    ModelPartMatrixCopy rotation;
    EntityMatrix transform;
    LongVector viewPosition;
    PaddedShortVector vectors[4];
    ScreenPoint screen[4];
    int otz;
    uint32_t *packet;
    Player *player;
    uint32_t *ot;
    uint32_t scale;
    uint32_t ring;
    uint32_t phase;
    uint32_t nextAngle;
    uint32_t brightness;
    uint32_t outerBrightness;
    uint32_t tint;
    uint32_t color;
    uint32_t i;
    uint32_t angle;

    packet = g_nextPacket;
    rotation.copy.v[0] = 4096;
    rotation.copy.v[1] = 0;
    rotation.copy.v[2] = 4096;
    rotation.copy.v[3] = 0;
    rotation.copy.v[4] = 4096;
    rotation.copy.v[5] = 0;
    rotation.copy.v[6] = 0;
    rotation.copy.v[7] = 0;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    vectors[0].x = self->position.x << g_mapScaleShift;
    vectors[0].y = self->position.y << g_mapScaleShift;
    vectors[0].z = self->position.z << g_mapScaleShift;
    gte_ldv0(&vectors[0]);
    gte_rt();
    gte_stlvnl(&viewPosition);
    if (viewPosition.z > g_pointDrawDistance * 4 || viewPosition.z < 48) {
        return;
    }
    gte_rtps_b();
    scale = ((signed char)self->spawn.settings.spawnSetting + 2) << (g_mapScaleShift + 9);
    gte_stsxy(&screen[0]);
    if ((uint16_t)(screen[0].x + 352) > 1024 || (uint16_t)(screen[0].y + 136) > 1024) {
        return;
    }
    player = &g_player;
    ((uint32_t *)&vectors[1])[0] = player->rotation.heading << 16 | (player->rotation.pitch + 1024);
    ((uint32_t *)&vectors[1])[1] = 0;
    RotMatrixZYX_gte(&vectors[1], &rotation.matrix);
    rotation.matrix.rotation[0][0] = rotation.matrix.rotation[0][0] * scale >> 12;
    rotation.matrix.rotation[0][1] = rotation.matrix.rotation[0][1] * scale >> 12;
    rotation.matrix.rotation[0][2] = rotation.matrix.rotation[0][2] * scale >> 12;
    rotation.matrix.rotation[1][0] = rotation.matrix.rotation[1][0] * scale >> 12;
    rotation.matrix.rotation[1][1] = rotation.matrix.rotation[1][1] * scale >> 12;
    rotation.matrix.rotation[1][2] = rotation.matrix.rotation[1][2] * scale >> 12;
    rotation.matrix.rotation[2][0] = rotation.matrix.rotation[2][0] * scale >> 12;
    rotation.matrix.rotation[2][1] = rotation.matrix.rotation[2][1] * scale >> 12;
    rotation.matrix.rotation[2][2] = rotation.matrix.rotation[2][2] * scale >> 12;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_ldclmv(&rotation.matrix);
    gte_rtir();
    gte_stclmv(&transform);
    gte_ldclmv(&rotation.matrix.rotation[0][1]);
    gte_rtir();
    gte_stclmv(&transform.rotation[0][1]);
    gte_ldclmv(&rotation.matrix.rotation[0][2]);
    gte_rtir();
    gte_stclmv(&transform.rotation[0][2]);
    gte_SetRotMatrix(&g_viewMatrix);
    gte_ldv0(&vectors[0]);
    gte_rtv0();
    gte_stlvnl(&viewPosition);
    transform.translation[0] = g_viewMatrix.translation[0] + viewPosition.x;
    transform.translation[1] = g_viewMatrix.translation[1] + viewPosition.y;
    transform.translation[2] = g_viewMatrix.translation[2] + viewPosition.z;
    gte_SetRotMatrix(&transform);
    gte_SetTransMatrix(&transform);
    /* From here on, scale is the shift that brings table values down to map units. */
    scale = 12 - g_mapScaleShift;
    for (ring = 0; ring < 8; ring++) {
        vectors[1].x = (ring << 5) * g_cosTable64[60] >> scale;
        vectors[1].y = -ring * 32;
        vectors[1].z = (ring << 5) * g_sinTable64[60] >> scale;
        vectors[2].y = -(ring + 1) * 32;
        gte_ldv0(&vectors[1]);
        gte_rtps();
        phase = ring * 8 + g_frameCounter * 16;
        brightness =
            (8 - ring) * 3 * (signed char)self->spawn.settings.spawnSetting3 * (g_sinTable64[phase & 0x3f] + 8192) >>
            15;
        gte_stsxy(&screen[0]);
        vectors[2].x = ((ring + 1) << 5) * g_cosTable64[0] >> scale;
        vectors[2].z = ((ring + 1) << 5) * g_sinTable64[0] >> scale;
        gte_ldv0(&vectors[2]);
        gte_rtps();
        outerBrightness = (7 - ring) * 3 * (signed char)self->spawn.settings.spawnSetting3 *
                              (g_sinTable64[phase + 8 & 0x3f] + 8192) >>
                          15;
        gte_stsxy(&screen[1]);
        angle = 0;
        do {
            packet[1] = 0xe1000220;
            packet[2] = 0;
            packet[0] = PACKET_TAG(packet + 3, 2);
            vectors[1].x = (ring << 5) * g_cosTable64[angle] >> scale;
            vectors[1].z = (ring << 5) * g_sinTable64[angle] >> scale;
            gte_ldv0(&vectors[1]);
            CopyScreenPoint(&packet[5], &screen[0]); /* frame interpolation */
            gte_rtps_b();
            phase = angle + (g_frameCounter - ring) * 4;
            tint = g_sinTable64[phase * 4 & 0x3c] + 0x1000;
            color = brightness * tint >> 13;
            packet[4] = 0x3a000000 | color << 16 | color << 8 | color;
            color = outerBrightness * tint >> 13;
            packet[6] = color << 16 | color << 8 | color;
            gte_stsxy(&screen[0]);
            nextAngle = angle + 4;
            vectors[2].x = ((ring + 1) << 5) * g_cosTable64[nextAngle & 0x3f] >> scale;
            vectors[2].z = ((ring + 1) << 5) * g_sinTable64[nextAngle & 0x3f] >> scale;
            gte_ldv0(&vectors[2]);
            CopyScreenPoint(&packet[7], &screen[1]); /* frame interpolation */
            gte_rtps_b();
            tint = g_sinTable64[(phase + 4) * 4 & 0x3c] + 0x1000;
            color = brightness * tint >> 13;
            packet[8] = color << 16 | color << 8 | color;
            color = outerBrightness * tint >> 13;
            packet[10] = color << 16 | color << 8 | color;
            gte_stsxy(&screen[1]);
            gte_avsz4();
            CopyScreenPoint(&packet[9], &screen[0]); /* frame interpolation */
            CopyScreenPoint(&packet[11], &screen[1]); /* frame interpolation */
            gte_stotz(&otz);
            if (otz < 1) {
                otz = 1;
            }
            ot = g_orderingTable + otz;
            packet[3] = *ot | 0x08000000;
            *ot = PACKET_ADDRESS(packet);
            packet += 12;
            angle = nextAngle;
        } while (angle < 64);
    }
    g_nextPacket = packet;
    packet = g_nextEffectPacket;
    for (i = 0; i < 16; i++) {
        if (--sparks->timeLeft[i] != 0) {
            sparks->angle[i] = sparks->angle[i] + 2 & 0x3f;
            sparks->size[i] += 4;
        } else {
            sparks->angle[i] = NEXT_RANDOM2() & 0x3f;
            sparks->radius[i] = (NEXT_RANDOM2() & 0x7f) + 64;
            sparks->timeLeft[i] = (NEXT_RANDOM2() & 0xf) + 16;
            sparks->size[i] = 4;
        }
        /* angle is reused here for the spark's distance. */
        angle = sparks->timeLeft[i] * ((signed char)self->spawn.settings.spawnSetting + 2) << (g_mapScaleShift + 4);
        viewPosition = RotateVectorYXZ(&player->rotation, angle * g_cosTable64[sparks->angle[i]] >> scale,
                                       angle * g_sinTable64[sparks->angle[i]] >> scale, -angle >> 6);
        vectors[0].x = (viewPosition.x >> 16) + self->position.x;
        vectors[0].y = (viewPosition.y >> 16) + self->position.y;
        vectors[0].z = (viewPosition.z >> 16) + self->position.z;
        brightness = sparks->size[i] * (signed char)self->spawn.settings.spawnSetting3 >> 3;
        brightness |= brightness << 16 | brightness << 8;
        packet[3] = 0x22000000;
        packet[1] = brightness | 0xf0000000;
        FIEffectPlace(packet, i, sparks->size[i] == 4); /* frame interpolation */
        packet[2] = *(uint32_t *)&vectors[0];
        packet[4] = *(uint16_t *)&vectors[0].z | 0x40000;
        packet[5] = 0x20000;
        packet[0] = 0x4000;
        packet += 6;
    }
    g_nextEffectPacket = packet;
}

/* 0x8010B7D8 */
void AddShiningLaserBeamSprite(void *self, ShiningLaserWork *shotData)
{
    uint32_t *light = g_nextEffectPacket;
    int z;
    light[1] = 0xf0ffffff;
    light[3] = 0x22000000;
    light[2] = SHINING_LASER_WORK_DATA(shotData)->sprite.xy;
    z = SHINING_LASER_WORK_DATA(shotData)->sprite.z;
    light[5] = 0x800000;
    light[0] = 0x4000;
    light[4] = z | 0x10000;
    light += 6;
    g_nextEffectPacket = light;
}

/* 0x8010A7A4 */
void ShiningLaserBeam_FireBeam(Unit *unit, ShiningLaserWork *shotData)
{
    Player *player = &g_player;
    if ((player->weaponFireFlags & PLAYER_FIRING_SPECIAL) && player->specialWeaponFiring) {
        DrawShiningLaserBeam(unit, shotData);
        DrawShiningLaserBeamGeometry(unit, shotData);
        --shotData->soundTimer;
        if (!shotData->soundTimer) {
            PlaySoundAtPlayer(SOUND_SHINING_LASER_BEAM);
            shotData->soundTimer = 6;
            return;
        }
    } else {
        shotData->firing = 0;
        shotData->age = 4;
        PlaySoundAtPlayer(SOUND_SHINING_LASER_STOP);
        DrawShiningLaserBeamGlow(unit, shotData);
        ++unit->state;
    }
}

/* 0x800D89DC */
void PaletteFade_BlendKeys(Unit *self, PaletteFade *fade)
{
    uint8_t *key;
    uint32_t *fromRow;
    uint32_t *toRow;
    uint32_t *row;
    int wordsLeft;
    uint32_t blend;

    if (self->step == 0) {
        self->step = 1;
        fade->cur = *fade->res + (signed char)fade->step * 4;
        fade->count = ((PaletteFadeCue *)fade->cur)->frames - 1;
        *(uint16_t *)&fade->to = *(uint16_t *)fade->cur;
    }
    key = fade->cur;
    if (fade->from.flags & 1) {
        fromRow = (uint32_t *)(fade->from.idx * 32 + fade->res[1]);
    } else {
        fromRow = (uint32_t *)(g_vramStagingRows + fade->from.idx * 32);
    }
    if (fade->to.flags & 1) {
        toRow = (uint32_t *)(fade->to.idx * 32 + fade->res[1]);
    } else {
        toRow = (uint32_t *)(g_vramStagingRows + fade->to.idx * 32);
    }
    row = (uint32_t *)(g_vramStagingRowsCommitted + fade->dst * 32);
    switch (fade->mode & 6) {
        case 2:
            wordsLeft = 64;
            break;
        case 4:
            wordsLeft = 128;
            break;
        case 0:
        default:
            wordsLeft = 8;
            break;
    }
    blend =
        (uint32_t)((uint32_t)(((PaletteFadeCue *)key)->frames - fade->count) << 12) / ((PaletteFadeCue *)key)->frames;
    FIPaletteFade(self, fade->dst, wordsLeft / 8, fromRow, toRow, blend); /* frame interpolation */
    do {
        *row = LerpPackedColor(*fromRow, *toRow, blend);
        fromRow++;
        toRow++;
        row++;
    } while (--wordsLeft != 0);
    if (fade->count-- == 0) {
        if (((PaletteFadeCue *)key)->next == 0xff) {
            self->state = 2;
            return;
        }
        self->step = 0;
        ((PaletteFadeWords *)fade)->packed.from = ((PaletteFadeWords *)fade)->packed.to;
        if (((PaletteFadeCue *)key)->next & 0x80) {
            fade->step = ((PaletteFadeCue *)key)->next & 0x7f;
            return;
        }
        fade->step = (signed char)fade->step + 1;
    }
}

/* 0x800D9300 */
void GroundImpactRing_Init(Unit *self, uint16_t *data)
{
    EntityPosition position;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    position.x.value = (uint32_t)(int32_t)self->position.x << 16;
    position.y.value = (uint32_t)(int32_t)self->position.y << 16;
    position.z.value = (uint32_t)(int32_t)self->position.z << 16;
    if (!*(signed char *)&self->spawn.settings.spawnSetting4)
        self->position.y = (uint16_t)FindFloorHeightAt(&position, &g_groundImpactRingFloorTestShape, 0, 4);
    *data = 1;
    DrawGroundImpactRing(self, data);
    ++self->state;
}

/* 0x800D93B0 */
void GroundImpactRing_DrawUntilExpired(Unit *self, uint16_t *data)
{
    ++*data;
    if ((int)*data < (int)(signed char)self->spawn.settings.spawnSetting3) {
        DrawGroundImpactRing(self, data);
        return;
    }
    RemoveUnit(self);
}

/* 0x800D8924 */
void PaletteFade_Init(Unit *self, PaletteFade *fade)
{
    if (g_stagePaletteFades == 0) {
        self->phase = 2;
        return;
    }
    fade->res = (uint8_t **)&g_stagePaletteFades[(signed char)self->spawn.settings.spawnSetting];
    fade->cur = *fade->res;
    if (fade->cur == 0) {
        self->phase = 2;
        return;
    }
    *(uint8_t *)&fade->step = 1;
    *(uint16_t *)&fade->dst = *(uint16_t *)&((PaletteFadeCue *)fade->cur)->color;
    fade->from.idx = ((PaletteFadeCue *)fade->cur)->color.idx;
    fade->from.flags = ((PaletteFadeCue *)fade->cur)->color.flags & 1;
    self->state = 1;
    self->step = 0;
    if (*(char *)&((PaletteFadeCue *)fade->cur)->frames == 1) {
        PaletteFade_BlendKeys(self, fade);
    }
}

/* 0x8010A1BC */
void UpdateVacuumArmVortex(Unit *unit)
{
    g_vacuumArmVortexStates[unit->state](unit, WEAPON_UNIT_DATA(unit)->vortex);
}

/* 0x8010B3A8 */
void ShieldArmBlockFlash_Init(Unit *self, uint16_t *data)
{
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    *data = 8;
    DrawRotatedCommonUnit(self, data);
    PlaySoundAtPlayer(SOUND_SHIELD_ARM_BLOCK);
    ++self->state;
}

/* 0x8010B3FC */
void ShieldArmBlockFlash_DrawUntilExpired(Unit *self, uint16_t *data)
{
    --*data;
    if (*data) {
        DrawRotatedCommonUnit(self, data);
        return;
    }
    RemoveUnit(self);
}

/* 0x8010A86C */
void ShiningLaserBeam_FadeOut(Unit *self, ShiningLaserWork *data)
{
    --data->age;
    if (data->age) {
        DrawShiningLaserBeamGlow(self, data);
        return;
    }
    RemoveUnit(self);
}

/* 0x8010AC90 */
void MachineGunArmBulletGlow_Draw(Unit *self, EnergyBlastGlowData *data)
{
    DrawEnergyBlastGlow(self, data);
}

/* 0x8010BB8C */
void BladeArmWallFlash_Init(Unit *self)
{
    ShrinkingRingUnitData *data;
    unsigned int size;

    size = (uint16_t)self->spawn.values.spawnValue;
    self->flags |= ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    self->state = 1;
    ENTITY_RESET_PHASE(self);
    data = SHRINKING_RING_UNIT_DATA(self);
    data->sizeStep = size / 7;
    data->size = size / 7 + self->spawn.values.spawnValue;
    *(uint16_t *)&self->spawn.values.spawnValue *= 3;
    data->colorStep = 0;
    BladeArmWallFlash_ShrinkAndDraw(self);
}

/* 0x800D9404 */
void DrawGroundImpactRing(Unit *self, uint16_t *frame)
{
    uint32_t *light;
    uint32_t color;
    uint32_t width;
    uint32_t height;
    light = g_nextEffectPacket;
    color = ((signed char)self->spawn.settings.spawnSetting3 - *frame) << 3;
    color = color | color << 8 | color << 16;
    width = (int32_t)((uint32_t)(uint16_t)self->spawn.values.spawnValue * *frame) /
            (signed char)self->spawn.settings.spawnSetting3;
    height = width * 3 >> 2;
    light[1] = color | 0xf8000000;
    light[3] = 0x22000000;
    light[2] = GROUND_IMPACT_RING_DATA(self)->position.xy;
    light[4] = (uint16_t)self->position.z | 0x1020000;
    light[5] = width | height << 16;
    light[0] = ((*(volatile uint16_t *)&g_frameCounter) & 0x3f) << 16 | 0x200100f;
    light[6] = 0x7c9120e0;
    light[7] = 0x2f3fff;
    light += 8;
    light[1] = color | 0xf8000000;
    light[3] = 0x22000000;
    light[2] = GROUND_IMPACT_RING_DATA(self)->position.xy;
    light[4] = (uint16_t)self->position.z | 0x1020000;
    light[5] = height | (width >> 1) << 16;
    light[0] = ((*(volatile uint16_t *)&g_frameCounter) & 0x3f) << 16 | 0x200100e;
    light[6] = 0x7c9120e0;
    light[7] = 0x2f3fff;
    light += 8;
    g_nextEffectPacket = light;
}

/* 0x8010BC1C */
void BladeArmWallFlash_ShrinkAndDraw(Unit *self)
{
    short depth;
    PaddedShortVector position;
    PackedPoint screen;
    uint8_t unused[16]; /* Dead code - this stack space is never used. */
    /* Past phase 2 nothing sets the colors, so the packets use whatever is on the stack. */
    uint32_t colors[2];
    uint32_t *light;
    uint16_t outer;
    uint16_t inner;
    ShrinkingRingUnitData *data;

    data = SHRINKING_RING_UNIT_DATA(self);
    switch (self->phase) {
        case 0:
            data->colorStep = 7;
            self->phase++;
        case 1:
            data->size -= data->sizeStep;
            BuildBladeArmWallFlashColors(colors, data->colorStep);
            if (--data->colorStep == 0) {
                self->phase++;
            }
            break;
        case 2:
            RemoveUnit(self);
            return;
    }
    position = *(PaddedShortVector *)&self->position;
    if (TransformPlayerRenderVector(&position.x, &screen) < 0) {
        return;
    }
    light = g_nextEffectPacket;
    outer = ProjectRenderVector(&position.x, (uint16_t)self->spawn.values.spawnValue, &depth);
    if (outer == 0) {
        return;
    }
    inner = ProjectRenderVector(&position.x, data->size, &depth);
    if (inner == 0) {
        return;
    }
    if (depth < 48) {
        depth = 0;
    } else {
        depth -= 48;
    }
    if (inner < 4) {
        inner = 4;
    }
    light[1] = colors[0] | 0xf4000000;
    light[3] = colors[1] | 0x22000000;
    CopyScreenPoint(&light[2], &screen.packed.xy); /* frame interpolation */
    light[4] = (uint16_t)depth | 0x20000;
    light[5] = (uint32_t)inner << 16;
    light[0] = 0x4000;
    light[7] = colors[1] | 0xf4000000;
    light[9] = 0x22000000;
    CopyScreenPoint(&light[8], &screen.packed.xy); /* frame interpolation */
    light[10] = (uint16_t)depth | 0x20000;
    light[6] = 0x4000;
    light[11] = (uint32_t)outer << 16 | inner;
    light += 12;
    g_nextEffectPacket = light;
}

/* 0x8010B448 */
void DrawRotatedCommonUnit(Unit *unit, uint16_t *data)
{
    ModelPartMatrixCopy rotation;
    MATRIX transform;
    VECTOR translated;
    PaddedShortVector in;
    PaddedShortVector out;
    PaddedShortVector angles;
    ScreenPoint sxy0;
    ScreenPoint sxy1;
    int otz;
    POLY_GT4 *packet;
    uint32_t *ot;
    uint32_t brightness;
    uint32_t halfBrightness;
    uint32_t ring;
    uint32_t j;
    int innerAngle;
    int outerAngle;
    int innerRadius;
    int outerRadius;

    rotation.copy.v[0] = 4096;
    rotation.copy.v[1] = 0;
    rotation.copy.v[2] = 4096;
    rotation.copy.v[3] = 0;
    rotation.copy.v[4] = 4096;
    rotation.copy.v[5] = 0;
    rotation.copy.v[6] = 0;
    rotation.copy.v[7] = 0;
    angles.x = unit->spawn.values.spawnValue;
    angles.y = unit->spawn.values.spawnValue2;
    angles.z = 0;
    RotMatrixZYX_gte(&angles, &rotation.matrix);
    in.x = 0;
    in.y = 0;
    in.z = 128;
    gte_SetRotMatrix(&rotation.matrix);
    gte_ldv0(&in);
    gte_rtv0();
    gte_stsv(&out);
    out.x += g_player.partPositions[0].x;
    out.y += g_player.partPositions[0].y;
    out.z += g_player.partPositions[0].z;
    brightness = data[0] * 16 + 64;
    packet = (POLY_GT4 *)g_nextEffectPacket;
    GPU_PACKET_FIELD((uint32_t *)packet, EffectLight, outerColor) = 0x22000000;
    brightness = brightness | (brightness << 16 | brightness << 8);
    GPU_PACKET_FIELD((uint32_t *)packet, EffectLight, color) = brightness | 0xf0000000;
    GPU_PACKET_FIELD((uint32_t *)packet, EffectLight, x) = (uint16_t)out.x | (uint32_t)out.y << 16;
    GPU_PACKET_FIELD((uint32_t *)packet, EffectLight, z) = (uint16_t)out.z | 0x20000;
    GPU_PACKET_FIELD((uint32_t *)packet, EffectLight, innerSize) = 0x400000;
    GPU_PACKET_FIELD((uint32_t *)packet, EffectLight, arcShape) = 0x4000;
    packet = (POLY_GT4 *)((EffectLight *)packet + 1);
    g_nextEffectPacket = (uint32_t *)packet;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_ldclmv(&rotation.matrix.rotation[0][0]);
    gte_rtir();
    gte_stclmv(&transform.rotation[0][0]);
    gte_ldclmv(&rotation.matrix.rotation[0][1]);
    gte_rtir();
    gte_stclmv(&transform.rotation[0][1]);
    gte_ldclmv(&rotation.matrix.rotation[0][2]);
    gte_rtir();
    gte_stclmv(&transform.rotation[0][2]);
    gte_SetRotMatrix(&g_viewMatrix);
    gte_ldv0(&g_player.partPositions[0]);
    gte_rtv0();
    gte_stlvnl(&translated);
    transform.translation[0] = g_viewMatrix.translation[0] + translated.x;
    transform.translation[1] = g_viewMatrix.translation[1] + translated.y;
    transform.translation[2] = g_viewMatrix.translation[2] + translated.z;
    gte_SetRotMatrix(&transform);
    gte_SetTransMatrix(&transform);
    packet = (POLY_GT4 *)g_nextPacket;
    for (ring = 0; ring < 2; ring++) {
        innerAngle = (8 + ring - data[0]) * 2;
        outerAngle = (9 + ring - data[0]) * 2;
        in.z = (g_cosTable64[innerAngle] << 7) >> 12;
        out.z = (g_cosTable64[outerAngle] << 7) >> 12;
        innerRadius = (g_sinTable64[innerAngle] << 7) >> 12;
        in.x = g_cosTable64[60] * innerRadius >> 12;
        in.y = g_sinTable64[60] * innerRadius >> 12;
        gte_ldv0(&in);
        gte_rtps();
        gte_stsxy(&sxy0);
        outerRadius = (g_sinTable64[outerAngle] << 7) >> 12;
        out.x = g_cosTable64[60] * outerRadius >> 12;
        out.y = g_sinTable64[60] * outerRadius >> 12;
        gte_ldv0(&out);
        gte_rtps();
        brightness = (uint32_t)data[0] << (3 - ring);
        brightness = brightness | (brightness << 8) | (brightness << 16);
        halfBrightness = brightness >> 1;
        gte_stsxy(&sxy1);
        for (j = 0; j < 64; j += 4) {
            in.x = g_cosTable64[j] * innerRadius >> 12;
            in.y = g_sinTable64[j] * innerRadius >> 12;
            gte_ldv0(&in);
            CopyScreenPoint(&PRIM_XY(packet, 0), &sxy0); /* frame interpolation */
            gte_rtps_b();
            PRIM_RGBC(packet) = brightness | 0x3e000000;
            PRIM_VERTEX_COLOR(packet, 1) = halfBrightness;
            PRIM_UV(packet) = (0x3f - (ring << 4)) << 8 | 0x7c9100e0;
            PRIM_VERTEX_UV(packet, 1) = (0x30 - (ring << 4)) << 8 | 0x2f00e0;
            gte_stsxy(&sxy0);
            out.x = g_cosTable64[j] * outerRadius >> 12;
            out.y = g_sinTable64[j] * outerRadius >> 12;
            gte_ldv0(&out);
            CopyScreenPoint(&PRIM_XY(packet, 1), &sxy1); /* frame interpolation */
            gte_rtps_b();
            PRIM_VERTEX_COLOR(packet, 2) = brightness;
            PRIM_VERTEX_COLOR(packet, 3) = halfBrightness;
            PRIM_VERTEX_UV(packet, 2) = (0x3f - (ring << 4)) << 8 | 0xf0;
            PRIM_VERTEX_UV(packet, 3) = (0x30 - (ring << 4)) << 8 | 0xf0;
            gte_stsxy(&sxy1);
            gte_avsz4();
            CopyScreenPoint(&PRIM_XY(packet, 2), &sxy0); /* frame interpolation */
            CopyScreenPoint(&PRIM_XY(packet, 3), &sxy1); /* frame interpolation */
            gte_stszotz(&otz);
            if (otz < 1) {
                otz = 1;
            }
            ot = g_orderingTable + otz;
            packet->tag = *ot | 0x0c000000;
            *ot = PACKET_ADDRESS(packet);
            packet++;
        }
    }
    g_nextPacket = (uint32_t *)packet;
}

/* 0x8010BB50 */
void UpdateBladeArmWallFlash(Unit *unit)
{
    g_bladeArmWallFlashStates[unit->state](unit);
}

/* 0x800D8E84 */
void UpdateDustPuff(Unit *self)
{
    g_dustPuffStates[self->state](self, DUST_PUFF_DATA(self));
}

/* 0x800D92C4 */
void UpdateGroundImpactRing(Unit *self)
{
    g_groundImpactRingStates[self->state](self, (uint16_t *)&self->data);
}

/* 0x8010ABB4 */
void UpdateMachineGunArmBulletGlow(Unit *self)
{
    g_machineGunArmBulletGlowStates[self->state](self, ENERGY_BLAST_GLOW_DATA(self));
}

/* 0x800D88E8 */
void UpdatePaletteFade(Unit *self)
{
    g_paletteFadeStates[self->state](self, PALETTE_FADE_DATA(self));
}

/* 0x8010B36C */
void UpdateShieldArmBlockFlash(Unit *self)
{
    g_shieldArmBlockFlashStates[self->state](self, (uint16_t *)&self->data);
}

/* 0x8010A5E8 */
void UpdateShiningLaserBeam(Unit *self)
{
    g_shiningLaserBeamStates[self->state](self, WEAPON_UNIT_DATA(self)->laser);
}

/* 0x8010B87C */
void UpdateMachineGunArmHitBurst(Unit *self)
{
    g_machineGunArmHitBurstStates[self->state](self, self->data.bytes);
}

/* 0x8010A6FC */
void ShiningLaserBeam_ChargeUp(Unit *unit, ShiningLaserWork *shotData)
{
    if (*(uint16_t *)&g_weaponFireStatus & PLAYER_FIRING_SPECIAL) {
        DrawShiningLaserBeam(unit, shotData);
        ++shotData->age;
        if (shotData->age == 8) {
            shotData->age = 16;
            shotData->soundTimer = 6;
            shotData->firing = 1;
            AddShiningLaserBeamSprite(unit, shotData);
            PlaySoundAtPlayer(SOUND_SHINING_LASER_BEAM);
            ++unit->state;
            return;
        }
    } else {
        shotData->age = 0;
        RemoveUnit(unit);
    }
}

/* 0x800D8BFC */
void PaletteFade_Finish(Unit *unit, PaletteFade *request)
{
    uint32_t *from, *to;
    int count;
    if (unit->variant == 1) {
        from = (uint32_t *)(g_vramStagingRows + request->dst * 32);
        to = (uint32_t *)((uintptr_t)g_vramStagingRows + VRAM_STAGING_BUFFER_BYTES + request->dst * 32);
        count = request->mode & 6;
        switch (count) {
            case 0:
                count = 8;
                break;
            case 2:
                count = 64;
                break;
            case 4:
                count = 128;
                break;
            default:
                count = 8;
                break;
        }
        do {
            uint32_t value = *from;
            *to = value;
            ++from;
            ++to;
        } while (--count);
    }
    RemoveUnit(unit);
}

/* 0x800D8CA0 */
uint32_t LerpPackedColor(uint32_t fromColor, uint32_t toColor, uint32_t t)
{
    uint32_t red;
    uint32_t green;
    uint32_t blue;
    int difference;
    uint32_t high;

    red = EXPAND_TO_8_BITS(fromColor >> 18, fromColor >> 13);
    difference = red - EXPAND_TO_8_BITS(toColor >> 18, toColor >> 13);
    red -= (difference * t + 0x800) >> 12;
    green = EXPAND_TO_8_BITS(fromColor >> 23, fromColor >> 18);
    difference = green - EXPAND_TO_8_BITS(toColor >> 23, toColor >> 18);
    green -= (difference * t + 0x800) >> 12;
    blue = EXPAND_TO_8_BITS(fromColor >> 28, fromColor >> 23);
    difference = blue - EXPAND_TO_8_BITS(toColor >> 28, toColor >> 23);
    blue -= (difference * t + 0x800) >> 12;
    high = (blue & 0xf8) << 23;
    high |= (green & 0xf8) << 18;
    high |= (red & 0xf8) << 13;
    red = EXPAND_TO_8_BITS((uint16_t)fromColor >> 2, (uint16_t)fromColor << 3);
    difference = red - EXPAND_TO_8_BITS((uint16_t)toColor >> 2, (uint16_t)toColor << 3);
    red -= (difference * t + 0x800) >> 12;
    green = EXPAND_TO_8_BITS((uint16_t)fromColor >> 7, (uint16_t)fromColor >> 2);
    difference = green - EXPAND_TO_8_BITS((uint16_t)toColor >> 7, (uint16_t)toColor >> 2);
    green -= (difference * t + 0x800) >> 12;
    blue = EXPAND_TO_8_BITS((uint16_t)fromColor >> 12, (uint16_t)fromColor >> 7);
    difference = blue - EXPAND_TO_8_BITS((uint16_t)toColor >> 12, (uint16_t)toColor >> 7);
    blue -= (difference * t + 0x800) >> 12;
    return high | ((fromColor | toColor) & 0x80008000 | (blue & 0xf8) << 7 | (green & 0xf8) << 2 | (red & 0xf8) >> 3);
}

/* 0x8010BE40 */
void BuildBladeArmWallFlashColors(uint32_t *out, uint32_t level)
{
    uint32_t scaled;
    uint32_t value;
    if (level > 7) {
        level = 7;
    }
    out[0] = level << 5;
    scaled = (level << 13) - out[0];
    value = scaled >> 8;
    out[1] = scaled >> 9 | value << 8 | (value & 0xfe) << 15;
    value = scaled >> 8;
    out[0] = scaled >> 10 | (value & 0xff) << 8 | (value & 0xfc) << 14;
}

/* 0x8010B8B8 */
void MachineGunArmHitBurst_Init(Unit *self, uint8_t *data)
{
    int i;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    for (i = 0; i < 8; i++) {
        data[i] = i * 8 + (NEXT_RANDOM2() & 7);
        data[8 + i] = NEXT_RANDOM2() & 0xf;
    }
    self->spawn.settings.spawnSetting = 5;
    DrawMachineGunArmHitBurst(self, data);
    self->state++;
}

/* 0x8010ABF0 */
void MachineGunArmBulletGlow_Init(Unit *self, EnergyBlastGlowData *data)
{
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    self->position.x = (NEXT_RANDOM2() & 0x1f) - 16;
    self->position.y = (NEXT_RANDOM2() & 0x1f) - 16;
    self->position.z = 0;
    AddMachineGunArmBulletGlowSprite(self, data);
    self->state++;
}

/* 0x8010A628 */
void ShiningLaserBeam_Init(Unit *self, ShiningLaserWork *data)
{
    int i;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    data->age = 1;
    for (i = 0; i < 32; i++) {
        data->spikeRadii[i] = (NEXT_RANDOM2() & 0x3f) + 16;
        data->spikeAngles[i] = NEXT_RANDOM2() & 0x3f;
    }
    PlaySoundAtPlayer(SOUND_SHINING_LASER_START);
    DrawShiningLaserBeam(self, data);
    self->state++;
}

/* 0x8010A8B8 */
void DrawShiningLaserBeam(Unit *unit, ShiningLaserWork *data)
{
    ModelPartMatrixCopy identity;
    LongVector center;
    PaddedShortVector corners[4];
    uint32_t *light;
    uint32_t *packet;
    uint32_t *ot;
    int glowSize;
    int scaleShift;
    unsigned ray;
    uint32_t angle;
    int leftAngle;
    int rightAngle;
    int spikeLength;
    int shortLength;
    int longLength;
    int depth;
    glowSize = data->age * 2;
    light = g_nextEffectPacket;
    light[1] = 0xf0ffffff;
    light[3] = 0x22000000;
    light[2] = SHINING_LASER_WORK_DATA(data)->sprite.xy;
    light[4] = SHINING_LASER_WORK_DATA(data)->sprite.z | 0x20000;
    light[5] = glowSize << 16;
    light[0] = 0x4000;
    light += 6;
    light[1] = 0xf0ffffff;
    light[3] = 0x22000000;
    light[2] = SHINING_LASER_WORK_DATA(data)->sprite.xy;
    light[4] = SHINING_LASER_WORK_DATA(data)->sprite.z | 0x20000;
    light[5] = glowSize << 17;
    light[0] = 0x4000;
    light += 6;
    light[1] = 0xf078b858;
    light[3] = 0x22000000;
    light[2] = SHINING_LASER_WORK_DATA(data)->sprite.xy;
    light[4] = SHINING_LASER_WORK_DATA(data)->sprite.z | 0x20000;
    light[5] = glowSize * 0x30000;
    light[0] = 0x4000;
    light += 6;
    light[1] = 0xf00c1808;
    light[3] = 0x220c1808;
    light[2] = SHINING_LASER_WORK_DATA(data)->sprite.xy;
    light[4] = SHINING_LASER_WORK_DATA(data)->sprite.z | 0x10000;
    light[5] = glowSize * 4 | (glowSize * 4 + 1) << 16;
    light[0] = 0x4000;
    light += 6;
    g_nextEffectPacket = light;
    SetRotMatrix(&g_viewMatrix);
    SetTransMatrix(&g_viewMatrix);
    gte_ldv0(&data->position);
    gte_rt();
    gte_stlvnl(&center);
    if (center.z > (int)(g_pointDrawDistance * 4))
        return;
    if (center.z < 48)
        return;
    identity.copy.v[0] = 4096;
    identity.copy.v[1] = 0;
    identity.copy.v[2] = 4096;
    identity.copy.v[3] = 0;
    identity.copy.v[4] = 4096;
    identity.copy.v[5] = 0;
    identity.copy.v[6] = 0;
    identity.copy.v[7] = 0;
    SetRotMatrix(&identity.matrix);
    SetTransMatrix(&identity.matrix);
    packet = g_nextPacket;
    light = packet;
    packet[1] = 0xe1000220;
    packet[2] = 0;
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    scaleShift = 12 - g_mapScaleShift;
    corners[2].x = center.x;
    corners[2].y = center.y;
    corners[0].z = corners[1].z = corners[2].z = center.z;
    for (ray = 0; ray < 4; ray++) {
        NEXT_RANDOM2();
        angle = g_randomSeed & ANGLE_MASK;
        leftAngle = angle - ANGLE_90 & ANGLE_MASK;
        rightAngle = angle + ANGLE_90 & ANGLE_MASK;
        NEXT_RANDOM2();
        glowSize = (g_randomSeed & 0x7f) + 96;
        longLength = 4;
        corners[0].x = (longLength * (rcossin_tbl + 1)[(leftAngle & ANGLE_MASK) * 2] >> scaleShift) + center.x;
        corners[0].y = (longLength * rcossin_tbl[(leftAngle & ANGLE_MASK) * 2] >> scaleShift) + center.y;
        corners[1].x = (glowSize * (rcossin_tbl + 1)[(angle & ANGLE_MASK) * 2] >> scaleShift) + center.x;
        corners[1].y = (glowSize * rcossin_tbl[(angle & ANGLE_MASK) * 2] >> scaleShift) + center.y;
        gte_ldv3c(corners);
        GPU_PACKET_FIELD(packet, POLY_G4, r0) = GPU_PACKET_FIELD(packet, POLY_G4, r3) = 0x3a0c1808;
        gte_rtpt_b();
        GPU_PACKET_FIELD(packet, POLY_G4, r2) = 0x303030;
        GPU_PACKET_FIELD(packet, POLY_G4, r1) = 0;
        gte_stsxy3_g3(packet);
        corners[0].x = (longLength * (rcossin_tbl + 1)[(rightAngle & ANGLE_MASK) * 2] >> scaleShift) + center.x;
        corners[0].y = (longLength * rcossin_tbl[(rightAngle & ANGLE_MASK) * 2] >> scaleShift) + center.y;
        gte_ldv0(corners);
        gte_rtps();
        packet[0] = PACKET_TAG(packet + 9, 8);
        gte_stsxy(packet + 8);
        packet += 9;
    }
    depth = (center.z - ((glowSize > longLength ? glowSize : longLength) >> 1)) >> 2;
    if (depth < 0)
        depth = 1;
    ot = g_orderingTable + depth;
    ((POLY_G4 *)packet)[-1].tag = *ot | 0x8000000;
    *ot = PACKET_ADDRESS(light);
    if (unit->state == 1) {
        light = packet;
        packet[1] = 0xe1000220;
        packet[2] = 0;
        packet[0] = PACKET_TAG(packet + 3, 2);
        packet += 3;
        corners[0].z = corners[1].z = corners[2].z = center.z;
        for (ray = 0; ray < 32; ray++, packet += 18) {
            angle = data->spikeAngles[ray] << 6;
            leftAngle = angle - 0x10 & ANGLE_MASK;
            rightAngle = angle + 0x10 & ANGLE_MASK;
            spikeLength = data->spikeRadii[ray] * (9 - data->age);
            shortLength = spikeLength - (spikeLength >> 2);
            longLength = spikeLength + (spikeLength >> 2);
            corners[2].x = (spikeLength * (rcossin_tbl + 1)[(angle & ANGLE_MASK) * 2] >> scaleShift) + center.x;
            corners[2].y = (spikeLength * rcossin_tbl[(angle & ANGLE_MASK) * 2] >> scaleShift) + center.y;
            corners[0].x = (spikeLength * (rcossin_tbl + 1)[(leftAngle & ANGLE_MASK) * 2] >> scaleShift) + center.x;
            corners[0].y = (spikeLength * rcossin_tbl[(leftAngle & ANGLE_MASK) * 2] >> scaleShift) + center.y;
            corners[1].x = (shortLength * (rcossin_tbl + 1)[(angle & ANGLE_MASK) * 2] >> scaleShift) + center.x;
            corners[1].y = (shortLength * rcossin_tbl[(angle & ANGLE_MASK) * 2] >> scaleShift) + center.y;
            gte_ldv3c(corners);
            GPU_PACKET_FIELD(packet, POLY_G4, r0) = GPU_PACKET_FIELD(packet, POLY_G4, r3) = 0x3a000000;
            gte_rtpt_b();
            GPU_PACKET_FIELD(packet, POLY_G4, r1) = 0xc1808;
            GPU_PACKET_FIELD(packet, POLY_G4, r2) = 0x404040;
            gte_stsxy3_g3(packet);
            corners[0].x = (spikeLength * (rcossin_tbl + 1)[(rightAngle & ANGLE_MASK) * 2] >> scaleShift) + center.x;
            corners[0].y = (spikeLength * rcossin_tbl[(rightAngle & ANGLE_MASK) * 2] >> scaleShift) + center.y;
            gte_ldv0(corners);
            gte_rtps();
            packet[0] = PACKET_TAG(packet + 9, 8);
            gte_stsxy(packet + 8);
            corners[0].x = (spikeLength * (rcossin_tbl + 1)[(leftAngle & ANGLE_MASK) * 2] >> scaleShift) + center.x;
            corners[0].y = (spikeLength * rcossin_tbl[(leftAngle & ANGLE_MASK) * 2] >> scaleShift) + center.y;
            corners[1].x = (longLength * (rcossin_tbl + 1)[(angle & ANGLE_MASK) * 2] >> scaleShift) + center.x;
            corners[1].y = (longLength * rcossin_tbl[(angle & ANGLE_MASK) * 2] >> scaleShift) + center.y;
            gte_ldv3c(corners);
            GPU_PACKET_FIELD(packet + GPU_PACKET_WORDS(POLY_G4), POLY_G4, r0) =
                GPU_PACKET_FIELD(packet + GPU_PACKET_WORDS(POLY_G4), POLY_G4, r3) = 0x3a000000;
            gte_rtpt_b();
            GPU_PACKET_FIELD(packet + GPU_PACKET_WORDS(POLY_G4), POLY_G4, r1) = 0xc1808;
            GPU_PACKET_FIELD(packet + GPU_PACKET_WORDS(POLY_G4), POLY_G4, r2) = 0x404040;
            gte_stsxy3_g3(packet + 9);
            corners[0].x = (spikeLength * (rcossin_tbl + 1)[(rightAngle & ANGLE_MASK) * 2] >> scaleShift) + center.x;
            corners[0].y = (spikeLength * rcossin_tbl[(rightAngle & ANGLE_MASK) * 2] >> scaleShift) + center.y;
            gte_ldv0(corners);
            gte_rtps();
            packet[9] = PACKET_TAG(packet + 18, 8);
            gte_stsxy(packet + 17);
        }
        depth = (center.z - ((shortLength > longLength ? shortLength : longLength) >> 1)) >> 2;
        if (depth < 0)
            depth = 1;
        ot = g_orderingTable + depth;
        ((POLY_G4 *)packet)[-1].tag = *ot | 0x8000000;
        *ot = PACKET_ADDRESS(light);
    }
    g_nextPacket = packet;
}

/* 0x8010B830 */
void DrawShiningLaserBeamGlow(const void *self, ShiningLaserWork *glow)
{
    uint32_t *light;
    int age;
    uint32_t red;
    uint32_t blue;
    uint32_t green;
    int sparkCount;
    int i;
    int distance;
    int angle;
    int size;
    int x;
    int z;
    LongVector sparkPos;

    light = g_nextEffectPacket;
    age = glow->age;
    red = (age * 88) >> 2;
    green = (age * 184) >> 2;
    blue = (age * 120) >> 2;
    light[1] = red | 0xf0000000 | (green << 8) | (blue << 16);
    light[3] = 0x22000000;
    light[2] = SHINING_LASER_WORK_DATA(glow)->sprite.xy;
    light[4] = SHINING_LASER_WORK_DATA(glow)->sprite.z | 0x20000;
    light[5] = 0x400000;
    light[0] = 0x4000;
    light += 6;
    red >>= 2;
    green >>= 2;
    blue >>= 2;
    sparkCount = glow->ringCount * 2;
    if (sparkCount > 32) {
        sparkCount = 32;
    }
    for (i = 0; i < sparkCount; i++) {
        distance = glow->spikeRadii[i] >> 3;
        angle = glow->spikeAngles[i];
        sparkPos = RotateVectorYXZ(&glow->rotation, distance * g_cosTable64[angle] >> 8,
                                   distance * g_sinTable64[angle] >> 8, (i * -256 - ((4 - glow->age) << 7)) << 4);
        light[1] = red | 0xf0000000 | (green << 8) | (blue << 16);
        light[3] = 0x22000000;
        x = glow->position.x + (sparkPos.x >> 16);
        light[2] = (x & 0xffff) | ((glow->position.y + (sparkPos.y >> 16)) << 16);
        z = glow->position.z + (sparkPos.z >> 16);
        light[4] = (z & 0xffff) | 0x30000;
        light[5] = ((NEXT_RANDOM2() & 0x1f) + 4) << 16;
        light[0] = 0x4000;
        light += 6;
    }
    red = (red * 2) / 3;
    green = (green * 2) / 3;
    blue = (blue * 2) / 3;
    light[1] = red | 0xf0000000 | (green << 8) | (blue << 16);
    light[3] = red | 0x22000000 | (green << 8) | (blue << 16);
    light[2] = SHINING_LASER_WORK_DATA(glow)->sprite.xy;
    light[4] = SHINING_LASER_WORK_DATA(glow)->sprite.z | 0x10000;
    size = (5 - glow->age) << 6;
    light[5] = size | ((size - 1) << 16);
    light[0] = 0x4000;
    light += 6;
    g_nextEffectPacket = light;
}

/* 0x8010B110 */
void DrawShiningLaserBeamGeometry(void *self, ShiningLaserWork *data)
{
    ModelPartMatrixCopy rotation;
    MATRIX transform;
    VECTOR translated;
    PaddedShortVector a;
    PaddedShortVector b;
    ScreenPoint sxy0;
    ScreenPoint sxy1;
    int otz;
    int opz;
    uint32_t *ot;
    POLY_GT4 *packet;
    int ring;
    int side;
    int n;
    short phase;
    int radius;
    uint16_t textureV;
    uint16_t textureVEnd;
    short angleIndex;

    BeginFILaserBeam(&data->position, &data->rotation, data->level, data->ringCount); /* frame interpolation */
    rotation.copy.v[0] = 4096;
    rotation.copy.v[1] = 0;
    rotation.copy.v[2] = 4096;
    rotation.copy.v[3] = 0;
    rotation.copy.v[4] = 4096;
    rotation.copy.v[5] = 0;
    rotation.copy.v[6] = 0;
    rotation.copy.v[7] = 0;
    RotMatrixZYX_gte((SVECTOR *)&data->rotation, &rotation.matrix);
    MulMatrix0(&g_viewMatrix, &rotation.matrix, &transform);
    ApplyMatrix(&g_viewMatrix, (SVECTOR *)&data->position, &translated);
    transform.translation[0] = g_viewMatrix.translation[0] + translated.x;
    transform.translation[1] = g_viewMatrix.translation[1] + translated.y;
    transform.translation[2] = g_viewMatrix.translation[2] + translated.z;
    SetRotMatrix(&transform);
    SetTransMatrix(&transform);
    packet = (POLY_GT4 *)g_nextPacket;
    radius = (data->level + 4) * 4;
    phase = g_frameCounter & 7;
    a.z = 0;
    for (ring = 0; ring < data->ringCount; ring++) {
        b.z = -(ring + 1) * 256;
        b.x = (uint32_t)(g_cosTable64[phase + 56] * radius) >> 12;
        b.y = (uint32_t)(g_sinTable64[phase + 56] * radius) >> 12;
        *(uint32_t *)&a = ring ? *(uint32_t *)&b : 0;
        gte_ldv0(&a);
        gte_rtps();
        if ((textureV = ((ring << 5) - (g_frameCounter & 0xf) * 8) & 0x7f) >= 0x60) {
            textureV -= 0x60;
        }
        gte_stsxy(&sxy0);
        gte_ldv0(&b);
        gte_rtps();
        textureVEnd = textureV + 0x1f;
        gte_stsxy(&sxy1);
        for (side = 0; side < 64; side += 8) {
            b.x = (uint32_t)(g_cosTable64[phase + side] * radius) >> 12;
            b.y = (uint32_t)(g_sinTable64[phase + side] * radius) >> 12;
            *(uint32_t *)&a = ring ? *(uint32_t *)&b : 0;
            gte_ldv0(&a);
            CopyScreenPoint(&PRIM_XY(packet, 0), &sxy0); /* frame interpolation */
            gte_rtps_b();
            PRIM_RGBC(packet) = PRIM_VERTEX_COLOR(packet, 1) = 0x3e808080;
            PRIM_UV(packet) = (uint32_t)textureV << 8 | 0x7d5100e0;
            PRIM_VERTEX_UV(packet, 1) = (uint32_t)textureVEnd << 8 | 0x2e00e0;
            gte_stsxy(&sxy0);
            gte_ldv0(&b);
            CopyScreenPoint(&PRIM_XY(packet, 1), &sxy1); /* frame interpolation */
            gte_rtps_b();
            PRIM_VERTEX_COLOR(packet, 2) = PRIM_VERTEX_COLOR(packet, 3) = COLOR_NEUTRAL;
            PRIM_VERTEX_UV(packet, 2) = (uint32_t)textureV << 8 | 0xef;
            PRIM_VERTEX_UV(packet, 3) = (uint32_t)textureVEnd << 8 | 0xef;
            gte_stsxy(&sxy1);
            gte_nclip();
            CopyScreenPoint(&PRIM_XY(packet, 2), &sxy0); /* frame interpolation */
            CopyScreenPoint(&PRIM_XY(packet, 3), &sxy1); /* frame interpolation */
            gte_stopz(&opz);
            gte_avsz4();
            if (opz >= 0) {
                gte_stszotz(&otz);
                otz -= 32;
                if (otz < 0) {
                    otz = 0;
                }
                ot = g_orderingTable + otz;
                packet->tag = *ot | 0x0c000000;
                *ot = PACKET_ADDRESS(packet);
                packet++;
            }
        }
        a.z = b.z;
    }
    for (ring = g_frameCounter & 3; ring < data->ringCount; ring += 4) {
        a.x = (uint32_t)(g_cosTable64[phase + 56] * radius) >> 12;
        a.y = (uint32_t)(g_sinTable64[phase + 56] * radius) >> 12;
        a.z = -(ring + 1) * 256;
        gte_ldv0(&a);
        gte_rtps();
        gte_stsxy(&sxy0);
        b.x = (uint32_t)(g_cosTable64[(phase + 60) & 0x3f] * (radius + 64)) >> 12;
        b.y = (uint32_t)(g_sinTable64[(phase + 60) & 0x3f] * (radius + 64)) >> 12;
        b.z = -(ring * 256) - 384;
        gte_ldv0(&b);
        gte_rtps();
        gte_stsxy(&sxy1);
        for (n = 0; n < 64; n += 8) {
            a.x = (uint32_t)(g_cosTable64[phase + n] * radius) >> 12;
            a.y = (uint32_t)(g_sinTable64[phase + n] * radius) >> 12;
            gte_ldv0(&a);
            CopyScreenPoint(&PRIM_XY(packet, 0), &sxy0); /* frame interpolation */
            gte_rtps_b();
            PRIM_RGBC(packet) = PRIM_VERTEX_COLOR(packet, 2) = 0x3e404040;
            PRIM_UV(packet) = 0x7d526000;
            PRIM_VERTEX_UV(packet, 1) = 0x2e7f00;
            gte_stsxy(&sxy0);
            angleIndex = (phase + n + 4) & 0x3f;
            b.x = (uint32_t)(g_cosTable64[angleIndex] * (radius + 64)) >> 12;
            b.y = (uint32_t)(g_sinTable64[angleIndex] * (radius + 64)) >> 12;
            gte_ldv0(&b);
            CopyScreenPoint(&PRIM_XY(packet, 1), &sxy1); /* frame interpolation */
            gte_rtps_b();
            PRIM_VERTEX_COLOR(packet, 1) = PRIM_VERTEX_COLOR(packet, 3) = 0x404040;
            PRIM_VERTEX_UV(packet, 2) = 0x601f;
            PRIM_VERTEX_UV(packet, 3) = 0x7f1f;
            gte_stsxy(&sxy1);
            gte_avsz4();
            CopyScreenPoint(&PRIM_XY(packet, 2), &sxy0); /* frame interpolation */
            CopyScreenPoint(&PRIM_XY(packet, 3), &sxy1); /* frame interpolation */
            gte_stszotz(&otz);
            ot = g_orderingTable + otz;
            packet->tag = *ot | 0x0c000000;
            *ot = PACKET_ADDRESS(packet);
            packet++;
        }
    }
    g_nextPacket = (uint32_t *)packet;
    EndFILaserBeam(); /* frame interpolation */
}

/* 0x8010A1FC */
void VacuumArmVortex_Init(Unit *self, ParticleSet *data)
{
    uint32_t i;
    self->spawn.settings.spawnSetting3 = 1;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    self->spawn.settings.spawnSetting4 = 0x1a;
    for (i = 0; i < 16; i++) {
        data->angle[i] = NEXT_RANDOM2() & 0x3f;
        data->radius[i] = (NEXT_RANDOM2() & 0x7f) + 64;
        data->timeLeft[i] = (NEXT_RANDOM2() & 0xf) + 16;
        data->size[i] = 4;
    }
    DrawVacuumArmVortex(self, data);
    PlaySoundAtPlayer(SOUND_VACUUM_ARM_START);
    self->state++;
}

/* 0x8010AD0C */
void DrawEnergyBlastGlow(Unit *self, EnergyBlastGlowData *data)
{
    ModelPartMatrixCopy rotation;
    EntityMatrix transform;
    LongVector viewPosition;
    PaddedShortVector vectors[4];
    EnergyBlastScreenPoints screen;
    int facing;
    int otz;
    unsigned side;
    uint32_t *packet;
    uint32_t *layer;
    unsigned angle;
    unsigned count;

    vectors[0].x = (uint32_t)data->owner->position.components.x.parts.units << g_mapScaleShift;
    vectors[0].y = (uint32_t)data->owner->position.components.y.parts.units << g_mapScaleShift;
    vectors[0].z = (uint32_t)data->owner->position.components.z.parts.units << g_mapScaleShift;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    gte_ldv0(&vectors[0]);
    gte_rt();
    gte_stlvnl(&viewPosition);
    if (viewPosition.z > g_pointDrawDistance * 4 || viewPosition.z < 48) {
        return;
    }
    gte_rtps_b();
    gte_stsxy(&screen.edges[0]);
    if (!IN_WIDE_RANGE(screen.edges[0].components.x, 352, 1024) || /* widescreen */
        (uint16_t)(screen.edges[0].components.y + 136) > 1024) {
        return;
    }
    rotation.copy.v[0] = 4096;
    rotation.copy.v[1] = 0;
    rotation.copy.v[2] = 4096;
    rotation.copy.v[3] = 0;
    rotation.copy.v[4] = 4096;
    rotation.copy.v[5] = 0;
    rotation.copy.v[6] = 0;
    rotation.copy.v[7] = 0;
    RotMatrixZYX_gte((SVECTOR *)&data->owner->rotation, &rotation.matrix);
    gte_SetRotMatrix(&g_viewMatrix);
    gte_ldclmv(&rotation.matrix.rotation[0][0]);
    gte_rtir();
    gte_stclmv(&transform.rotation[0][0]);
    gte_ldclmv(&rotation.matrix.rotation[0][1]);
    gte_rtir();
    gte_stclmv(&transform.rotation[0][1]);
    gte_ldclmv(&rotation.matrix.rotation[0][2]);
    gte_rtir();
    gte_stclmv(&transform.rotation[0][2]);
    gte_SetRotMatrix(&g_viewMatrix);
    gte_ldv0(&vectors[0]);
    gte_rtv0();
    gte_stlvnl(&viewPosition);
    transform.translation[0] = g_viewMatrix.translation[0] + viewPosition.x;
    transform.translation[1] = g_viewMatrix.translation[1] + viewPosition.y;
    transform.translation[2] = g_viewMatrix.translation[2] + viewPosition.z;
    gte_SetRotMatrix(&transform);
    gte_SetTransMatrix(&transform);
    angle = 0;
    packet = g_nextPacket;
    vectors[0].z = self->position.z - 96;
    vectors[1].z = self->position.z + 96;
    vectors[0].x = (g_cosTable64[0] >> 9) + self->position.x;
    vectors[0].y = (g_sinTable64[0] >> 9) + self->position.y;
    gte_ldv0(&vectors[0]);
    gte_rtps();
    vectors[1].x = (g_cosTable64[0] >> 9) + self->position.x;
    vectors[1].y = (g_sinTable64[0] >> 9) + self->position.y;
    gte_stsxy(&screen.edges[0]);
    gte_ldv0(&vectors[1]);
    gte_rtps();
    gte_stsxy(&screen.edges[1]);
    count = 0;
    do {
        angle = (angle + 16) & 0x3f;
        vectors[0].x = (g_cosTable64[angle] >> 9) + self->position.x;
        vectors[0].y = (g_sinTable64[angle] >> 9) + self->position.y;
        gte_ldv0(&vectors[0]);
        CopyScreenPoints(&GPU_PACKET_FIELD(packet, POLY_G4, x0), &screen.edges[0], sizeof(screen.edges[0])); /* frame interpolation */
        gte_rtps_b();
        GPU_PACKET_FIELD(packet, POLY_G4, r2) = 0x38ffffff;
        GPU_PACKET_FIELD(packet, POLY_G4, r0) = 0x38ffffff;
        gte_stsxy(&screen.edges[0]);
        gte_nclip();
        vectors[1].x = (g_cosTable64[angle] >> 9) + self->position.x;
        vectors[1].y = (g_sinTable64[angle] >> 9) + self->position.y;
        gte_stopz(&facing);
        gte_ldv0(&vectors[1]);
        CopyScreenPoints(&GPU_PACKET_FIELD(packet, POLY_G4, x1), &screen.edges[1], sizeof(screen.edges[1])); /* frame interpolation */
        gte_rtps_b();
        GPU_PACKET_FIELD(packet, POLY_G4, r3) = 0x90ff;
        GPU_PACKET_FIELD(packet, POLY_G4, r1) = 0x90ff;
        gte_stsxy(&screen.edges[1]);
        if (facing >= 0) {
            gte_avsz4();
            CopyScreenPoints(&GPU_PACKET_FIELD(packet, POLY_G4, x2), &screen.edges[0], sizeof(screen.edges[0])); /* frame interpolation */
            CopyScreenPoints(&GPU_PACKET_FIELD(packet, POLY_G4, x3), &screen.edges[1], sizeof(screen.edges[1])); /* frame interpolation */
            gte_stotz(&otz);
            if (otz < 1) {
                otz = 1;
            }
            layer = &g_orderingTable[otz];
            packet[0] = *layer | 0x8000000;
            *layer = PACKET_ADDRESS(packet);
            packet += GPU_PACKET_WORDS(POLY_G4);
        }
        count++;
    } while (count < 4);
    gte_ldv0(&self->position);
    gte_rtps();
    vectors[0].z = self->position.z - 192;
    vectors[1].z = self->position.z + 192;
    gte_stsxy(&screen.edges[0]);
    count = 0;
    do {
        vectors[0].x = (g_cosTable64[angle] >> 8) + self->position.x;
        vectors[0].y = (g_sinTable64[angle] >> 8) + self->position.y;
        gte_ldv0(&vectors[0]);
        CopyScreenPoints(&GPU_PACKET_FIELD(packet + 2, POLY_G3, x0), &screen.edges[0], sizeof(screen.edges[0])); /* frame interpolation */
        gte_rtps_b();
        vectors[1].x = vectors[0].x;
        vectors[1].y = vectors[0].y;
        gte_stsxy(&screen.edges[1]);
        gte_ldv0(&vectors[1]);
        CopyScreenPoints(&GPU_PACKET_FIELD(packet + 2, POLY_G3, x1), &screen.edges[1], sizeof(screen.edges[1])); /* frame interpolation */
        gte_rtps_b();
        GPU_PACKET_FIELD(packet + 2, POLY_G3, r0) = 0x320090ff;
        GPU_PACKET_FIELD(packet + 2, POLY_G3, r2) = 0;
        GPU_PACKET_FIELD(packet + 2, POLY_G3, r1) = 0;
        gte_stsxy(&screen.edges[1]);
        gte_avsz4();
        CopyScreenPoints(&GPU_PACKET_FIELD(packet + 2, POLY_G3, x2), &screen.edges[1], sizeof(screen.edges[1])); /* frame interpolation */
        gte_stotz(&otz);
        packet[1] = 0xe1000220;
        packet[0] = PACKET_TAG(packet + 2, 1);
        if (otz < 1) {
            otz = 1;
        }
        layer = &g_orderingTable[otz];
        packet[2] = *layer | 0x6000000;
        *layer = PACKET_ADDRESS(packet);
        packet += 2 + GPU_PACKET_WORDS(POLY_G3);
        angle = (angle + 16) & 0x3f;
        count++;
    } while (count < 4);
    vectors[2].x = self->position.x;
    vectors[2].y = self->position.y;
    vectors[2].z = self->position.z - 320;
    gte_ldv0(&vectors[2]);
    gte_rtps();
    gte_stsxy(&screen.caps[0]);
    vectors[2].z = self->position.z + 320;
    gte_ldv0(&vectors[2]);
    gte_rtps();
    gte_stsxy(&screen.caps[1]);
    count = 0;
    do {
        side = (count >> 1) & 1;
        vectors[side].x = (g_cosTable64[angle] >> 8) + self->position.x;
        vectors[side].y = (g_sinTable64[angle] >> 8) + self->position.y;
        gte_ldv0(&vectors[side]);
        CopyScreenPoints(&GPU_PACKET_FIELD(packet + 2, POLY_G4, x1), &screen.edges[0], sizeof(screen.edges[0])); /* frame interpolation */
        gte_rtps_b();
        vectors[side].x = (g_cosTable64[(angle + 32) & 0x3f] >> 8) + self->position.x;
        vectors[side].y = (g_sinTable64[(angle + 32) & 0x3f] >> 8) + self->position.y;
        gte_stsxy(&screen.edges[1]);
        gte_ldv0(&vectors[side]);
        CopyScreenPoints(&GPU_PACKET_FIELD(packet + 2, POLY_G4, x0), &screen.edges[1], sizeof(screen.edges[1])); /* frame interpolation */
        gte_rtps_b();
        packet[1] = 0xe1000220;
        packet[0] = PACKET_TAG(packet + 2, 1);
        gte_stsxy(&screen.edges[1]);
        CopyScreenPoints(&GPU_PACKET_FIELD(packet + 2, POLY_G4, x2), &screen.caps[side], sizeof(screen.caps[side])); /* frame interpolation */
        CopyScreenPoints(&GPU_PACKET_FIELD(packet + 2, POLY_G4, x3), &screen.edges[1], sizeof(screen.edges[1])); /* frame interpolation */
        gte_avsz4();
        GPU_PACKET_FIELD(packet + 2, POLY_G4, r0) = 0x3a000000;
        GPU_PACKET_FIELD(packet + 2, POLY_G4, r1) = 0x90ff;
        GPU_PACKET_FIELD(packet + 2, POLY_G4, r3) = 0;
        GPU_PACKET_FIELD(packet + 2, POLY_G4, r2) = 0;
        gte_stotz(&otz);
        if (otz < 1) {
            otz = 1;
        }
        layer = &g_orderingTable[otz];
        packet[2] = *layer | 0x8000000;
        *layer = PACKET_ADDRESS(packet);
        packet += 2 + GPU_PACKET_WORDS(POLY_G4);
        angle = (angle + 16) & 0x3f;
        count++;
    } while (count < 4);
    vectors[0].x = (g_cosTable64[0] >> 9) + self->position.x;
    vectors[0].y = (g_sinTable64[0] >> 9) + self->position.y;
    vectors[1].x = (g_cosTable64[ANGLE_90 / 64] >> 9) + self->position.x;
    vectors[1].y = (g_sinTable64[ANGLE_90 / 64] >> 9) + self->position.y;
    vectors[2].x = (g_cosTable64[ANGLE_270 / 64] >> 9) + self->position.x;
    vectors[2].y = (g_sinTable64[ANGLE_270 / 64] >> 9) + self->position.y;
    vectors[0].z = vectors[1].z = vectors[2].z = self->position.z + 96;
    gte_ldv3c(vectors);
    gte_rtpt();
    packet[1] = 0xe1000220;
    packet[0] = PACKET_TAG(packet + 2, 1);
    gte_stsxy3c(&screen);
    CopyScreenPoints(&GPU_PACKET_FIELD(packet + 2, POLY_G4, x0), &screen.edges[0], sizeof(screen.edges[0])); /* frame interpolation */
    CopyScreenPoints(&GPU_PACKET_FIELD(packet + 2, POLY_G4, x1), &screen.edges[1], sizeof(screen.edges[1])); /* frame interpolation */
    CopyScreenPoints(&GPU_PACKET_FIELD(packet + 2, POLY_G4, x2), &screen.caps[0], sizeof(screen.caps[0])); /* frame interpolation */
    vectors[2].x = (g_cosTable64[ANGLE_180 / 64] >> 9) + self->position.x;
    vectors[2].y = (g_sinTable64[ANGLE_180 / 64] >> 9) + self->position.y;
    gte_ldv0(&vectors[2]);
    gte_rtps();
    GPU_PACKET_FIELD(packet + 2, POLY_G4, r1) = 0x380090ff;
    GPU_PACKET_FIELD(packet + 2, POLY_G4, r0) = 0x380090ff;
    GPU_PACKET_FIELD(packet + 2, POLY_G4, r3) = 0x90ff;
    GPU_PACKET_FIELD(packet + 2, POLY_G4, r2) = 0x90ff;
    gte_stsxy(&screen.caps[0]);
    gte_avsz4();
    CopyScreenPoints(&GPU_PACKET_FIELD(packet + 2, POLY_G4, x3), &screen.caps[0], sizeof(screen.caps[0])); /* frame interpolation */
    gte_stotz(&otz);
    if (otz < 1) {
        otz = 1;
    }
    layer = &g_orderingTable[otz];
    packet[2] = *layer | 0x8000000;
    *layer = PACKET_ADDRESS(packet);
    packet += 2 + GPU_PACKET_WORDS(POLY_G4);
    g_nextPacket = packet;
}

/* 0x8010B9C0 */
void DrawMachineGunArmHitBurst(Unit *self, uint8_t *data)
{
    uint8_t unused[8]; /* Dead code - this stack space is never used. */
    ScreenPoint center;
    ScreenPoint point;
    short projectedDepth;
    short depth;
    int size;
    uint32_t *firstPacket;
    uint32_t *packet;
    uint32_t *orderingTable;
    uint32_t color1;
    uint32_t color2;
    int i;
    uint32_t angle;
    int radius;
    int outerRadius;
    int middleRadius;
    int cosine;
    int sine;
    if (TransformPlayerRenderVector(&self->position.x, &center.x) >= 0) {
        size = ProjectRenderVector(&self->position.x, (8 - (signed char)self->spawn.settings.spawnSetting) << 7,
                                   &projectedDepth);
        if (size != 0) {
            depth = projectedDepth - (size >> 4);
            if (depth <= 0) {
                depth = 1;
            }
            packet = g_nextPacket;
            firstPacket = packet;
            packet[1] = 0xe1000220;
            packet[0] = PACKET_TAG(packet + 2, 1);
            packet += 2;
            i = (signed char)self->spawn.settings.spawnSetting * 16;
            color1 = i * 12 >> 6 | (i * 24 >> 6 & 0xff) << 8 | (i * 8 >> 6 & 0xff) << 16;
            color2 = i * 64 >> 6 | (i * 96 >> 6 & 0xff) << 8 | (i * 32 >> 6 & 0xff) << 16;
            for (i = 0; i < 8; i++) {
                packet[1] = packet[7] = packet[10] = packet[16] = 0x3a000000;
                packet[3] = packet[12] = color1;
                packet[5] = packet[14] = color2;
                angle = data[i] << 6;
                cosine = *(rcossin_tbl + (angle & ANGLE_MASK) * 2 + 1);
                sine = rcossin_tbl[(angle & ANGLE_MASK) * 2];
                radius = size * data[i + 8] * 3;
                outerRadius = radius >> 8;
                middleRadius = radius >> 9;
                radius >>= 10;
                point.x = (outerRadius * cosine >> 12) + center.x;
                point.y = (outerRadius * sine >> 12) + center.y;
                packet[4] = *(uint32_t *)&point;
                point.x = (middleRadius * cosine >> 12) + center.x;
                point.y = (middleRadius * sine >> 12) + center.y;
                packet[6] = packet[15] = *(uint32_t *)&point;
                point.x = (radius * cosine >> 12) + center.x;
                point.y = (radius * sine >> 12) + center.y;
                packet[13] = *(uint32_t *)&point;
                angle -= 32;
                cosine = *(rcossin_tbl + (angle & ANGLE_MASK) * 2 + 1);
                sine = rcossin_tbl[(angle & ANGLE_MASK) * 2];
                point.x = (middleRadius * cosine >> 12) + center.x;
                point.y = (middleRadius * sine >> 12) + center.y;
                packet[2] = packet[11] = *(uint32_t *)&point;
                angle += 64;
                cosine = *(rcossin_tbl + (angle & ANGLE_MASK) * 2 + 1);
                sine = rcossin_tbl[(angle & ANGLE_MASK) * 2];
                point.x = (middleRadius * cosine >> 12) + center.x;
                point.y = (middleRadius * sine >> 12) + center.y;
                packet[8] = packet[17] = *(uint32_t *)&point;
                HookCornersMadeFrom(packet, 15, &center); /* frame interpolation */
                HookCornersMadeFrom(packet + 9, 15, &center); /* frame interpolation */
                packet[0] = PACKET_TAG(packet + 9, 8);
                packet[9] = PACKET_TAG(packet + 18, 8);
                packet += 18;
            }
            i = (signed char)self->spawn.settings.spawnSetting * 16;
            color1 = i | 0x26000000 | i << 8 | i << 16;
            for (i = 0; i < 16; i++) {
                packet[1] = color1;
                packet[6] = ((PackedScreenPoint *)&center)->word;
                packet[3] = 0x7d1020e0;
                packet[5] = 0x2f20ef;
                packet[7] = 0x3fe8;
                outerRadius = (size * (data[i] & 0xf) * 3 >> 9) + 1;
                point.x = (outerRadius * g_cosTable64[i * 4] >> 12) + center.x;
                point.y = (outerRadius * g_sinTable64[i * 4] >> 12) + center.y;
                packet[2] = *(uint32_t *)&point;
                cosine = (i + 1) * 4 & 0x3c;
                point.x = (outerRadius * g_cosTable64[cosine] >> 12) + center.x;
                point.y = (outerRadius * g_sinTable64[cosine] >> 12) + center.y;
                packet[4] = *(uint32_t *)&point;
                HookCornersMadeFrom(packet, 7, &center); /* frame interpolation */
                packet[0] = PACKET_TAG(packet + 8, 7);
                packet += 8;
            }
            orderingTable = g_orderingTable + depth;
            packet[-8] = *orderingTable | 0x7000000;
            *orderingTable = PACKET_ADDRESS(firstPacket);
            g_nextPacket = packet;
        }
    }
}

/* 0x8010B974 */
void MachineGunArmHitBurst_DrawUntilExpired(Unit *unit, uint8_t *data)
{
    if (--*(signed char *)&unit->spawn.settings.spawnSetting) {
        DrawMachineGunArmHitBurst(unit, data);
        return;
    }
    RemoveUnit(unit);
}

/* 0x8010A3CC */
void VacuumArmVortex_FadeOut(Unit *self, ParticleSet *data)
{
    if (--*(signed char *)&self->spawn.settings.spawnSetting3) {
        Player *player = &g_player;
        self->position.x = player->partPositions[4].x;
        self->position.y = player->partPositions[4].y;
        self->position.z = player->partPositions[4].z;
        DrawVacuumArmVortex(self, data);
        return;
    }
    RemoveUnit(self);
}

/* 0x8010ACB0 */
void AddMachineGunArmBulletGlowSprite(void *self, void *data)
{
    int z;
    uint32_t *light = g_nextEffectPacket;
    uint32_t handPosition = *(uint32_t *)&g_playerBodyPoints[4];
    light[1] = 0xf00090ff;
    light[3] = 0x22000000;
    light[2] = handPosition;
    z = g_playerBodyPoints[4].packed.z;
    light[4] = 0x20000 | z;
    light[5] = 0x200000;
    light[0] = 0x4000;
    light += 6;
    g_nextEffectPacket = light;
}
