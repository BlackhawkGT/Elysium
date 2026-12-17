#include "angles.h"
#include "frame_counter.h"
#include "ps1_libgte.h"
#include "callbacks_entity.h"
#include "common_unit_views.h"
#include "common_unit_work.h"
#include "controller.h"
#include "drache_ships.h"
#include "dust_puff_work.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "ground_impact_ring.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "menu_data.h"
#include "message_window.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "models_props.h"
#include "packet_tags.h"
#include "palette_fade.h"
#include "player_record.h"
#include "player_struct.h"
#include "render_data.h"
#include "scalar_types.h"
#include "shop_menu.h"
#include "state_tables.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "stage_data.h"
#include "wrapped_unit_updates.h"
#include "wrapped_weapon_updates.h"
#include "blade_arm_wall_flash.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "scene_data.h"
#include "ground_impact_ring_view.h"
#include "struct_copies.h"
#include "effect_light.h"
#include "gpu_primitives.h"
#include "gpu_textured_quads.h"
#include "libgte.h"
#include "model_part_transform_views.h"
#include "screen_fade_tasks.h"
#include "sky_effects.h"
#include <INLINE_C.H>
#include "common_entity_dispatchers.h"
#include "electric_arc.h"
#include "random.h"
#include "vacuum_arm_work.h"
#include "sound_names.h"
void DrawZetsabreBeam();


typedef struct FlarePair {
    int16_t xSpeed, ySpeed, forwardSpeed, speedStep;
} FlarePair;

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

typedef union PaletteFadeWords {
    PaletteFade fade;
    struct {
        uint8_t prefix[offsetof(PaletteFade, from)];
        uint16_t from, to;
        uint8_t dst, mode;
    } packed;
} PaletteFadeWords;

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

/* 0x8010A738 */
void BladeArmBeam_Init(Unit *unit)
{
    unit->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    ++unit->state;
}

/* 0x8010A754 */
void BladeArmBeam_DrawWhileFiring(Unit *self, void *data)
{
    Player *player = &g_player;
    if ((player->weaponFireFlags & PLAYER_FIRING_SPECIAL) && player->specialWeaponFiring) {
        DrawZetsabreBeam(self, data);
        return;
    }
    RemoveUnit(self);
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

/* 0x800DD6E0 */
CollisionShape g_groundImpactRingFloorTestShape = { -32, 32, -176, 0, -32, 32 };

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

extern UnitFunc g_bladeArmWallFlashStates[];

/* 0x8010BB50 */
void UpdateBladeArmWallFlash(Unit *unit)
{
    g_bladeArmWallFlashStates[unit->state](unit);
}

extern DustPuffFunc g_dustPuffStates[];

/* 0x800D8E84 */
void UpdateDustPuff(Unit *self)
{
    g_dustPuffStates[self->state](self, DUST_PUFF_DATA(self));
}

extern void (*g_groundImpactRingStates[])(Unit *self, uint16_t *data);

/* 0x800D92C4 */
void UpdateGroundImpactRing(Unit *self)
{
    g_groundImpactRingStates[self->state](self, (uint16_t *)&self->data);
}

extern EnergyBlastGlowFunc g_machineGunArmBulletGlowStates[];

/* 0x8010ABB4 */
void UpdateMachineGunArmBulletGlow(Unit *self)
{
    g_machineGunArmBulletGlowStates[self->state](self, ENERGY_BLAST_GLOW_DATA(self));
}

extern PaletteFadeFunc g_paletteFadeStates[];

/* 0x800D88E8 */
void UpdatePaletteFade(Unit *self)
{
    g_paletteFadeStates[self->state](self, PALETTE_FADE_DATA(self));
}

extern void (*g_shieldArmBlockFlashStates[])(Unit *self, uint16_t *data);

/* 0x8010B36C */
void UpdateShieldArmBlockFlash(Unit *self)
{
    g_shieldArmBlockFlashStates[self->state](self, (uint16_t *)&self->data);
}

extern Handler g_bladeArmBeamStates[];

/* 0x8010A6F8 */
void UpdateBladeArmBeam(Unit *self)
{
    g_bladeArmBeamStates[self->state](self, WEAPON_UNIT_DATA(self)->trail);
}

extern void (*g_shiningLaserBeamStates[])(Unit *self, ShiningLaserWork *data);

/* 0x8010A5E8 */
void UpdateShiningLaserBeam(Unit *self)
{
    g_shiningLaserBeamStates[self->state](self, WEAPON_UNIT_DATA(self)->laser);
}

extern void (*g_machineGunArmHitBurstStates[])(Unit *self, uint8_t *data);

/* 0x8010B87C */
void UpdateMachineGunArmHitBurst(Unit *self)
{
    g_machineGunArmHitBurstStates[self->state](self, self->data.bytes);
}
