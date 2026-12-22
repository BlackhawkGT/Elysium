#include "angles.h"
#include "effect_functions.h"
#include "electric_ball.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_helpers.h"
#include "entity_views.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "hit_record.h"
#include "homing_spark_ball.h"
#include "object_functions.h"
#include "player_struct.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"

extern SceneObjectFunc g_homingSparkBallNinoRuinsStates[];

/* 0x800F5A30 */
void HomingSparkBall_SpawnElectricBall(SceneObject *self)
{
    Model *model = CreateStageModel();
    if (model) {
        model->flags = 1;
        model->type = 0x5a;
        model->spawnFlags |= 6;
        model->subtype = 0;
        model->variant = 3;
        model->position.coordinates = self->position.coordinates;
    }
    model = CreateCommonModel();
    if (model) {
        model->spawnFlags |= 2;
        model->flags = 1;
        model->type = 7;
        model->variant = 0;
        model->position.coordinates = self->position.coordinates;
        model->spawn.values.spawnValue = 512;
        model->spawn.values.spawnValue2 = (signed char)self->spawn.settings.spawnSetting3;
    }
}

/* 0x800F5B00 */
void GetHomingSparkBallPulseColor(uint32_t *color, uint32_t pulseStep)
{
    unsigned brightness;
    unsigned intensity;
    if (pulseStep > 15) {
        brightness = 0;
    } else if (pulseStep > 7) {
        brightness = (15 - pulseStep) << 5;
    } else {
        brightness = pulseStep << 5;
    }
    brightness = (brightness << 8) - brightness;
    intensity = brightness >> 8;
    *color = (brightness >> 9) | ((intensity & 0xfe) << 7) | ((intensity & 0xff) << 16);
}

/* 0x800F54E8 */
void HomingSparkBall_NinoRuins_Init(SceneObject *self)
{
    EnergyShotData *data = ENERGY_SHOT_DATA(self);
    uint32_t random;
    ENTITY_START_STATE(self, 1);
    self->collisionShape = &g_homingSparkBallCollisionShape;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    random = NEXT_RANDOM_SEED2(g_randomSeed);
    data->hit.flags = 0;
    g_randomSeed = random;
    data->spin = (random & 0x1f) << 7;
}

/* 0x800F5558 */
void HomingSparkBall_NinoRuins_HomeOnPlayer(SceneObject *self)
{
    PackedPoint point;
    EntityPosition target;
    EnergyShotData *data;
    HitRecord *hit;
    EntityPosition *position;
    SmallEntity *spark;
    EffectPacket *packet;
    uint32_t color;
    Player *player;
    data = ENERGY_SHOT_DATA(self);
    player = &g_player;
    hit = (HitRecord *)data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    switch (self->phase) {
        case 0:
            self->spawn.settings.spawnSetting = 0x10;
            self->phase = 1;
            data->timer = 256;
            self->velocity.z = 256;
            break;
        case 1:
            if ((signed char)--self->spawn.settings.spawnSetting < 8) {
                self->rotation.heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
                self->phase = 2;
            }
            break;
        case 2:
            if ((NEXT_RANDOM2() & 7) == 0) {
                spark = CreateSmallEntity();
                if (spark != 0) {
                    spark->flags = 1;
                    spark->type = 0xf;
                    spark->variant = 2;
                    spark->spawnFlags |= SPAWN_LATE_UPDATE;
                    spark->position.x = self->position.components.x.parts.units;
                    spark->position.y = self->position.components.y.parts.units - 64;
                    spark->position.z = self->position.components.z.parts.units;
                    spark->extra.ownerIndex = self->index;
                    *(uint16_t *)&spark->spawn.values.spawnValue = 128;
                    spark->spawn.settings.spawnSetting3 = 16 - (NEXT_RANDOM2() & 7);
                    spark->spawn.settings.spawnSetting4 = 10 - (NEXT_RANDOM2() & 7);
                    spark->step = NEXT_RANDOM2() & 0x3f;
                    if (NEXT_RANDOM2() & 1) {
                        spark->phase = (NEXT_RANDOM2() & 3) + 8;
                    } else {
                        spark->phase = 248 - (NEXT_RANDOM2() & 3);
                    }
                    spark->subPhase = 16 - (NEXT_RANDOM2() & 7);
                }
            }
            {
                int playerHeading;
                position = &self->position.coordinates;
                playerHeading = GetHeadingTo(&g_player.position.coordinates, position);
                TurnEntityToward((struct EntityBody *)self, playerHeading, 32);
            }
            target = player->position.coordinates;
            target.y.parts.units -= 128;
            MoveEntityLocal(
                (struct EntityBody *)self, 0, 64,
                (self->velocity.z * *(rcossin_tbl + (GetPitchTo(&target, position) & ANGLE_MASK) * 2 + 1)) >> 12);
            if (data->timer > 0 && --data->timer == 0) {
                HomingSparkBall_SpawnElectricBall(self);
                ENTITY_START_STATE(self, 2);
                return;
            }
            break;
    }
    point.coordinates.x = self->position.components.x.parts.units;
    point.coordinates.y = self->position.components.y.parts.units;
    point.coordinates.z = self->position.components.z.parts.units;
    if (CheckShieldArmBlockAndSpawnFlash((struct EntityBody *)self, 32) != 0) {
        HomingSparkBall_SpawnElectricBall(self);
        ENTITY_START_STATE(self, 2);
        return;
    }
    if (TestEntityMapCollision((EntityBody *)self) < 0) {
        HomingSparkBall_SpawnElectricBall(self);
        ENTITY_START_STATE(self, 2);
        return;
    }
    if (hit->flags & HIT_TOUCH) {
        HomingSparkBall_SpawnElectricBall(self);
        ENTITY_START_STATE(self, 2);
        return;
    }
    hit->x = self->previousPosition.x.parts.units;
    hit->z = self->previousPosition.z.parts.units;
    hit->flags = 0;
    AddHitSphere(&point.coordinates.x, hit, (self->index << 24) | (HIT_RECORD_ATTACKER_DIRECTION | 0x60000c),
                 (signed char)self->spawn.settings.spawnSetting3 | HIT_ATTACK);
    packet = (EffectPacket *)g_nextEffectPacket;
    GetHomingSparkBallPulseColor(&color, (signed char)self->spawn.settings.spawnSetting);
    packet->c = 0xf0000000;
    packet->mode = color | 0x22000000;
    packet->xy = point.packed.xy;
    packet->z = point.packed.z | 0x20000;
    packet->tex = 0x400000;
    packet->tag = 0x4000;
    packet++;
    g_nextEffectPacket = (uint32_t *)packet;
}

/* 0x800F546C */
void UpdateHomingSparkBall_NinoRuins(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    g_homingSparkBallNinoRuinsStates[self->state](self);
}

/* 0x800F9904 */
void HomingSparkBall_Remove(SceneObject *self)
{
    RemoveObject(self);
}
