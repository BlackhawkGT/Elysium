#include "ps1_libgte.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "map_piece.h"
#include "menu_data.h"
#include "models_misc.h"
#include "model_state_views.h"
#include "packet_tags.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "stage_data.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "fireball_render.h"
#include "colored_stage_unit.h"
#include "fireball_steering.h"
#include "fireball_collision.h"
#include "struct_copies.h"
#include "minimap_runtime_state.h"
#include "player_position_words.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "stage_spawn_record_views.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"
#include "fireball.h"
#include "player_struct.h"
#include "effect_functions.h"
#include "entity_helpers.h"
#include "entity_views.h"
#include "entity_variant_dispatch.h"
#include "entity_allocators.h"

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
