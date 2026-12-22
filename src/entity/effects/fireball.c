#include "callbacks.h"
#include "callbacks_entity.h"
#include "colored_stage_unit.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effect_functions.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_helpers.h"
#include "entity_variant_dispatch.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fireball.h"
#include "fireball_collision.h"
#include "fireball_render.h"
#include "fireball_steering.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "map_piece.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "packet_tags.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "ps1_libgte.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"

/* 0x80100270 */
int16_t g_fireballBounceSpeeds[3][2] = {
    { -256, -768 },
    { -256, -256 },
    { -192, -128 },
};

/* 0x800F0B50 */
int GetAngleToYZ(const WorldPoint *target, const WorldPoint *from)
{
    int angle;
    angle =
        ratan2((int32_t)((uint32_t)from->y - (uint32_t)target->y), (int32_t)((uint32_t)from->z - (uint32_t)target->z));
    return angle & 0xfff;
}

/* 0x800EFD98 */
void Fireball_Init(SceneObject *self)
{
    ShotHitData *data = SHOT_HIT_DATA(self);
    ENTITY_START_STATE(self, 1);
    self->collisionShape = &g_fireballCollisionShapes[self->variant];
    data->frame = 5;
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
}

/* 0x800F0A04 */
void AddFireballSprite(short *position, uint32_t color, uint32_t size, uint32_t blendMode)
{
    EffectSprite *packet;
    packet = (EffectSprite *)g_nextEffectPacket;
    packet->colorCode = color;
    packet->xy = (uint32_t)(uint16_t)position[1] << 16 | (position[0] & 0xffff);
    packet->z = position[2];
    packet->uv0Clut = 0x7c502020;
    packet->uv2 = 0x3f20;
    packet->uv1Tpage = (((blendMode & 3) << 5) | 0xf) << 16 | 0x203f;
    packet->uv3 = 0x3f3f;
    packet->sizeAngle = size;
    packet->x3y3 = 0;
    g_nextEffectPacket = (uint32_t *)(packet + 1);
}

/* 0x800EFE28 */
void Fireball_BounceAlongGround(SceneObject *self)
{
    ShotHitData *data;
    signed char bounceCount;
    int collision;
    uint32_t mapHits;
    ShortVector position;
    data = (ShotHitData *)&self->data;
    switch (self->step) {
        case 0:
            self->step = 1;
            self->velocity.x = 0;
            self->velocity.z = -768;
            self->acceleration.y = 32;
            self->spawn.settings.spawnSetting = 0;
        case 1:
            self->step = 2;
            self->velocity.y = g_fireballBounceSpeeds[*(signed char *)&self->spawn.settings.spawnSetting][0];
        case 2:
            MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += self->acceleration.y;
    }
    collision = TestEntityMapCollision(self);
    if (collision < 0) {
        mapHits = MoveEntityWithMapCollision((EntityBody *)self);
        collision = ReflectAnglesOnCollision(&self->rotation, mapHits);
        if (collision != 0) {
            bounceCount = *(signed char *)&self->spawn.settings.spawnSetting + 1;
            self->spawn.settings.spawnSetting = bounceCount;
            self->velocity.z >>= 2;
            if (*(signed char *)&self->spawn.settings.spawnSetting > 2) {
                ENTITY_START_STATE(self, 2);
                return;
            }
            self->step = 1;
        }
    }
    if ((data->hit.flags & HIT_TOUCH) != 0) {
        ENTITY_START_STATE(self, 2);
    } else {
        position.x = self->position.components.x.parts.units;
        position.y = self->position.components.y.parts.units;
        position.z = self->position.components.z.parts.units;
        AddHitSphere(&position.x, &data->hit, (uint32_t)self->index << 24 | (HIT_RECORD_CONTACT_POINT | 0x600008),
                     (HIT_ATTACK | 8));
        data->hit.flags = 0;
        data->hit.x = self->position.components.x.parts.units;
        data->hit.z = self->position.components.z.parts.units;
        Fireball_DrawAnimatedSprite(self);
    }
}

/* 0x800F0A78 */
void Fireball_DrawAnimatedSprite(SceneObject *self)
{
    EffectSprite *packet;
    ShotHitData *data = SHOT_HIT_DATA(self);
    signed char frame;
    uint32_t frameU;
    frameU = (uint32_t)data->frame * 32;
    packet = (EffectSprite *)g_nextEffectPacket;
    packet->colorCode = 0x2c808080;
    g_nextEffectPacket = (uint32_t *)(packet + 1);
    packet->xy =
        (uint32_t)self->position.components.y.parts.units << 16 | (self->position.components.x.parts.units & 0xffff);
    packet->z = self->position.components.z.parts.units;
    packet->uv0Clut = frameU | 0x7c926000;
    packet->uv1Tpage = frameU + 0x1f | 0xf6000;
    packet->uv2 = frameU | 0x7f00;
    packet->uv3 = frameU + 0x1f | 0x7f00;
    packet->sizeAngle = 32;
    packet->x3y3 = 0;
    frame = data->frame - 1;
    data->frame = frame;
    if (frame < 0) {
        data->frame = 5;
    }
}

/* 0x800F1940 */
void DrawPulsingColumn(SceneObject *self, int height)
{
    uint32_t previousY;
    uint32_t y;
    uint32_t i;
    uint32_t fade;

    y = (uint32_t)height / 7;
    AddColoredSprite(self, 0, y, 0xf0ffffff, GetPulsingColor(0, 32) | 0x42000000);
    for (i = 0; i < 4; i++) {
        previousY = y;
        y = (uint32_t)height * (i + 2) / 7;
        fade = i << 2;
        AddColoredSprite(self, previousY, y, GetPulsingColor(i, 32 - fade) | 0xf0000000,
                         GetPulsingColor(i + 1, 28 - fade) | 0x42000000);
    }
    previousY = y;
    y = (uint32_t)height + 64;
    AddColoredSprite(self, previousY, y, GetPulsingColor(4, 16) | 0xf0000000, 0x42000000);
}

/* 0x800F1AAC */
void AddColoredSprite(SceneObject *self, unsigned x, unsigned y, unsigned color, unsigned command)
{
    uint32_t *packet = g_nextEffectPacket;
    unsigned z;
    packet[1] = color;
    packet[3] = command;
    packet[2] = (unsigned)(uint16_t)self->position.components.x.parts.units |
                ((unsigned)self->position.components.y.parts.units << 16);
    z = (uint16_t)self->position.components.z.parts.units;
    packet[4] = 0x1010000 | z;
    packet[0] = 0x4000;
    packet[5] = x | (y << 16);
    g_nextEffectPacket = packet + 6;
}

/* 0x800ECD78 */
void SpawnColoredStageUnitAtEntityOffset(const EntityBody *source, const ShortVector *offset, uint32_t color)
{
    Unit *unit;
    unit = CreateStageUnit();
    if (unit != 0) {
        unit->flags = 1;
        unit->type = 1;
        unit->variant = 0;
        unit->index |= 2;
        unit->position.x = source->position.components.x.parts.units + offset->x;
        unit->position.y = source->position.components.y.parts.units + offset->y;
        unit->position.z = source->position.components.z.parts.units + offset->z;
        unit->spawn.settings.spawnSetting = color >> 16;
        unit->spawn.settings.spawnSetting2 = color >> 8;
        unit->spawn.settings.spawnSetting3 = color;
    }
}

/* 0x800F0B28 */
uint32_t GetAngleDifference(uint32_t a, uint32_t b)
{
    unsigned delta = (a & 0xfff) - (b & 0xfff);
    if (delta + 2048 > 4096)
        delta = ~delta;
    return delta;
}

/* 0x800F0C10 */
void Fireball_SpawnBurstSprite(const uint16_t *position)
{
    Unit *unit = CreateCommonUnit();
    if (unit) {
        unit->flags = 3;
        unit->type = 0;
        unit->variant = 0;
        unit->spawnFlags |= 2;
        unit->position.x = position[0];
        unit->position.y = position[1];
        unit->position.z = position[2];
        unit->spawn.values.spawnValue = 128;
    }
}

/* 0x800F0C80 */
void Fireball_SpawnColoredStageUnit(const void *unused, uint16_t *position, uint32_t color)
{
    Unit *unit;
    unit = CreateStageUnit();
    if (unit != 0) {
        unit->flags = 1;
        unit->type = 1;
        unit->variant = 0;
        unit->spawnFlags |= 2;
        unit->position.x = *position;
        unit->position.y = position[1];
        unit->position.z = position[2];
        unit->spawn.settings.spawnSetting = color >> 16;
        unit->spawn.settings.spawnSetting2 = color >> 8;
        unit->spawn.settings.spawnSetting3 = color;
    }
}

/* 0x800F0494 */
void Fireball_ArcWithSmokeTrail(SceneObject *self)
{
    ShotHitData *data = (ShotHitData *)&self->data;
    Model *child;
    uint16_t position[3];
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    if (!self->step) {
        self->step = 1;
        self->spawn.settings.spawnSetting = 0;
        self->velocity.x = 0;
        self->velocity.y = 0;
        self->velocity.z = -2048;
        MoveEntityLocal((EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
        self->velocity.x = 0;
        self->velocity.y = -768;
        self->velocity.z = -1152;
        self->acceleration.y = 32;
        child = CreateStageModel();
        if (child) {
            child->flags = 1;
            child->type = 3;
            child->variant = 3;
            child->spawnFlags |= 2;
            *(EffectPosition *)&child->position = *(EffectPosition *)&self->position;
            FLYING_SMOKE_DATA(child)->owner = (EntityBody *)self;
        }
    }
    MoveEntityLocal((EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    self->velocity.y += self->acceleration.y;
    if (ReflectAnglesOnCollision(&self->rotation, MoveEntityWithMapCollision((EntityBody *)self)) ||
        self->velocity.y > 768 || (data->hit.flags & HIT_TOUCH)) {
        ENTITY_START_STATE(self, 2);
        return;
    } else {
        position[0] = self->position.components.x.parts.units;
        position[1] = self->position.components.y.parts.units;
        position[2] = self->position.components.z.parts.units;
        AddHitSphere(position, &data->hit, ((uint32_t)self->index << 24) | (HIT_RECORD_CONTACT_POINT | 0xc00020),
                     (HIT_BODY | 8));
        data->hit.flags = 0;
        data->hit.x = self->position.components.x.parts.units;
        data->hit.z = self->position.components.z.parts.units;
        AddFireballSprite(position, 0x2e0000ff, 128, 0);
        return;
    }
}

/* 0x800F0B84 */
void Fireball_TurnTowardPlayer(SceneObject *self, int unused, int step)
{
    Player *player = &g_player;
    int angle = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
    int delta = (int)GetAngleDifference(angle, self->rotation.heading);

    if (delta > step)
        self->rotation.heading += step;
    if (delta < -step)
        self->rotation.heading -= step;
}

extern SceneObjectFunc g_fireballStates[];

/* 0x800EFD1C */
void UpdateFireball(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_fireballStates[self->state](self);
}

extern SceneObjectFunc g_fireballVariantUpdates[];

/* 0x800EFDEC */
void Fireball_RunVariant(SceneObject *self)
{
    ENTITY_HANDLER(self, g_fireballVariantUpdates, variant)(self);
}

/* 0x800F07AC */
void Fireball_Burst(SceneObject *self)
{
    SceneObject *shard;
    int i;
    uint16_t spawnAt[3];

    switch (self->variant) {
        case 0:
        case 4:
            spawnAt[0] = self->position.components.x.parts.units;
            spawnAt[1] = self->position.components.y.parts.units;
            spawnAt[2] = self->position.components.z.parts.units;
            Fireball_SpawnBurstSprite(spawnAt);
            break;
        case 1:
            PlaySoundAt(SOUND_LARGE_EXPLOSION, &self->position.coordinates);
            for (i = 0; i < 8; i++) {
                shard = CreateStageObject();
                if (shard != 0) {
                    shard->flags = 1;
                    shard->type = 1;
                    shard->variant = 2;
                    shard->spawnFlags |= 2;
                    shard->position.components.x.value = self->position.components.x.value;
                    shard->position.components.y.value = self->position.components.y.value;
                    shard->position.components.z.value = self->position.components.z.value;
                }
                NEXT_RANDOM2();
                spawnAt[0] = ((g_randomSeed & 0x1f) - 15) * 32 + self->position.components.x.parts.units;
                spawnAt[1] = self->position.components.y.parts.units;
                NEXT_RANDOM2();
                spawnAt[2] = ((g_randomSeed & 0x1f) - 15) * 32 + self->position.components.z.parts.units;
                Fireball_SpawnBurstSprite(spawnAt);
            }
            break;
        case 3:
            spawnAt[0] = self->position.components.x.parts.units;
            spawnAt[1] = self->position.components.y.parts.units;
            spawnAt[2] = self->position.components.z.parts.units;
            Fireball_SpawnBurstSprite(spawnAt);
            for (i = 0; i < 16; i++) {
                shard = CreateStageObject();
                if (shard != 0) {
                    shard->flags = 1;
                    shard->type = 1;
                    shard->variant = 4;
                    shard->spawnFlags |= 2;
                    shard->position.components.x.value = self->position.components.x.value;
                    shard->position.components.y.value = self->position.components.y.value;
                    shard->position.components.z.value = self->position.components.z.value;
                    COPY_FACING(shard->rotation, self->rotation);
                }
            }
            break;
    }
    RemoveObject(self);
}

/* 0x800F063C */
void Fireball_FallWithRandomDrift(SceneObject *self)
{
    ShotHitData *data = (ShotHitData *)&self->data;
    uint32_t mapHits;
    int bounced;
    ShortVector position;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];

    if (self->step == 0) {
        self->step = 1;
        self->spawn.settings.spawnSetting = 0;
        self->velocity.x = 0;
        self->velocity.y = 1024;
        self->velocity.z = -((NEXT_RANDOM2() & 0xf) << 7);
        self->rotation.heading += ((NEXT_RANDOM2() & 0xf) - 7) * 64;
    }
    MoveEntityLocal((EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    mapHits = MoveEntityWithMapCollision((EntityBody *)self);
    bounced = ReflectAnglesOnCollision(&self->rotation, mapHits);
    if (bounced != 0) {
        ENTITY_START_STATE(self, 2);
        return;
    }
    if ((data->hit.flags & HIT_TOUCH) != 0) {
        ENTITY_START_STATE(self, 2);
        return;
    }
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    AddHitSphere(&position.x, &data->hit, (uint32_t)self->index << 24 | (HIT_RECORD_CONTACT_POINT | 0xc00008),
                 (HIT_BODY | 1));
    data->hit.flags = 0;
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    AddFireballSprite(&position.x, 0x2e0000ff, 32, 0);
}

/* 0x800F02F0 */
void Fireball_ScatterEmber(SceneObject *self)
{
    ShotHitData *data = SHOT_HIT_DATA(self);
    PaddedShortVector position;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];

    if (self->step == 0) {
        self->step = 1;
        self->velocity.x = 0;
        self->acceleration.y = 32;
        self->velocity.y = -((NEXT_RANDOM2() & 7) + 32) * 16;
        self->velocity.z = -(NEXT_RANDOM2() & 0xf) * 16;
        self->rotation.heading = (NEXT_RANDOM2() & 0xf) << 8;
        self->spawn.settings.spawnSetting = NEXT_RANDOM2() & 0x1f;
        self->spawn.settings.spawnSetting2 = 0;
    }
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    AddFireballSprite(&position.x, 0x2e40c0ff, (signed char)self->spawn.settings.spawnSetting + 24, 1);
    MoveEntityLocal((EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    self->velocity.y += self->acceleration.y;
    if (ReflectAnglesOnCollision(&self->rotation, MoveEntityWithMapCollision((EntityBody *)self)) != 0) {
        ENTITY_START_STATE(self, 2);
        return;
    }
    data->hit.flags = 0;
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    AddFireballSprite(&position.x, 0x2e4040ff, (signed char)self->spawn.settings.spawnSetting + 48, 1);
}

extern uint32_t g_pulseColors[6];

/* 0x800F1B08 */
uint32_t GetPulsingColor(uint32_t phase, int brightness)
{
    uint32_t blend;
    int from;
    int to;
    uint32_t step;
    uint32_t colorIndex;
    uint32_t red;
    uint32_t green;
    uint32_t blue;
    step = g_frameCounter >> 4;
    blend = (g_frameCounter * 2) & 0x1f;
    colorIndex = step + phase;
    from = (colorIndex & 1) * 3;
    to = ((colorIndex + 1) & 1) * 3;
    red = (g_pulseColors[from] + ((g_pulseColors[to] - g_pulseColors[from]) * blend >> 5)) * brightness;
    green = (g_pulseColors[from + 1] + ((g_pulseColors[to + 1] - g_pulseColors[from + 1]) * blend >> 5)) * brightness;
    blue = (g_pulseColors[from + 2] + ((g_pulseColors[to + 2] - g_pulseColors[from + 2]) * blend >> 5)) * brightness;
    return ((red >> 4) & 0xff) | ((green << 4) & 0xff00) | (((blue >> 4) & 0xff) << 16);
}

/* 0x800EFFCC */
void Fireball_LobAtPlayer(SceneObject *self)
{
    ShotHitData *hitSphere = SHOT_HIT_DATA(self);
    ShotHitData *hit = SHOT_HIT_DATA(self);
    Player *player;
    PaddedShortVector point;
    PaddedShortVector previousPoint;
    int flightTime;
    int rise;
    int result;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];

    player = &g_player;
    if (self->step == 0) {
        self->step = 1;
        self->spawn.settings.spawnSetting = 0;
        self->velocity.x = 0;
        result = GetDistanceXZ(&player->position.coordinates, &self->position.coordinates);
        flightTime = result / 512;
        rise = (player->position.coordinates.y.parts.units - self->position.coordinates.y.parts.units) * 16;
        if (flightTime == 0)
            flightTime = 1;
        self->velocity.z = -8192;
        self->acceleration.y = 32;
        self->velocity.y = (rise - (((flightTime * 32) * flightTime) >> 1)) / flightTime;
    }
    MoveLoopingSound(hitSphere->loopSound, &self->position.coordinates, 0);
    Fireball_TurnTowardPlayer(self, 0, 1);
    MoveEntityLocal((EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    self->velocity.y += self->acceleration.y;
    result = TestEntityMapCollision((EntityBody *)self);
    if (result < 0) {
        QueueMapPieceHit(result, 0x81);
        if (MoveEntityWithMapCollision((EntityBody *)self) != 0) {
            ENTITY_START_STATE(self, 2);
            return;
        }
    }
    if (hit->hit.flags & HIT_TOUCH) {
        ENTITY_START_STATE(self, 2);
        return;
    }
    point.x = self->position.coordinates.x.parts.units;
    point.y = self->position.coordinates.y.parts.units;
    point.z = self->position.coordinates.z.parts.units;
    previousPoint.x = self->previousPosition.x.parts.units;
    previousPoint.y = self->previousPosition.y.parts.units;
    previousPoint.z = self->previousPosition.z.parts.units;
    AddHitCapsule(&point.x, 96, &previousPoint.x, 96, &hit->hit, (uint32_t)self->index << 24 | 0xc05000,
                  HIT_ATTACK | 0x40);
    hit->hit.flags = 0;
    hit->hit.x = self->position.coordinates.x.parts.units;
    hit->hit.z = self->position.coordinates.z.parts.units;
    AddFireballSprite(&point.x, 0x2e0000ff, 384, 0);
    point.x = self->position.coordinates.x.parts.units +
              ((g_sinTable64[(signed char)self->spawn.settings.spawnSetting] * 256) >> 12);
    point.y = self->position.coordinates.y.parts.units +
              ((g_sinTable64[(signed char)self->spawn.settings.spawnSetting] * 256) >> 12);
    point.z = self->position.coordinates.z.parts.units;
    AddFireballSprite(&point.x, 0x2e0080ff, 96, 1);
    point.x = self->position.coordinates.x.parts.units;
    point.y = self->position.coordinates.y.parts.units -
              ((g_sinTable64[(signed char)self->spawn.settings.spawnSetting] * 256) >> 12);
    point.z = self->position.coordinates.z.parts.units +
              ((g_sinTable64[(signed char)self->spawn.settings.spawnSetting] * 256) >> 12);
    AddFireballSprite(&point.x, 0x2e0080ff, 96, 1);
    self->spawn.settings.spawnSetting = (self->spawn.settings.spawnSetting + 4) & 0x3f;
    point.x = self->position.coordinates.x.parts.units;
    point.y = GetEntityFloorHeight((EntityBody *)self);
    point.z = self->position.coordinates.z.parts.units - 80;
    GetMapCellZone(&self->position.coordinates);
    Fireball_SpawnColoredStageUnit(self, (uint16_t *)&point, 0xff4040);
}
