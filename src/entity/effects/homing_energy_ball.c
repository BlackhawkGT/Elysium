#include "angles.h"
#include "audio_listener.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "homing_energy_ball.h"
#include "map_piece.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "packet_tags.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_objects.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "effect_sprite.h"
#include "player_struct.h"
#include "math_macros.h"
#include "entity_views.h"
#include "entity_allocators.h"

/* 0x800F4DC4 */
void HomingEnergyBall_SpawnBurst(SceneObject *self, uint8_t kind)
{
    Unit *spawned = CreateStageUnit();
    if (spawned) {
        spawned->flags = 3;
        spawned->type = 8;
        spawned->variant = kind;
        spawned->spawnFlags |= 2;
        spawned->position.x = self->position.components.x.parts.units;
        spawned->position.y = self->position.components.y.parts.units;
        spawned->position.z = self->position.components.z.parts.units;
        spawned->spawn.values.spawnValue = 128;
    }
}

/* 0x800F4D4C */
void HomingEnergyBall_SpawnExplosion(SceneObject *self)
{
    Unit *explosion = CreateCommonUnit();
    if (explosion) {
        explosion->flags = 3;
        explosion->type = 0;
        explosion->variant = 0;
        explosion->spawnFlags |= 2;
        explosion->position.x = self->position.components.x.parts.units;
        explosion->position.y = self->position.components.y.parts.units;
        explosion->position.z = self->position.components.z.parts.units;
        explosion->spawn.values.spawnValue = 128;
        explosion->spawn.settings.spawnSetting3 = 1;
    }
}

/* 0x800F49EC */
void HomingEnergyBall_RiseThenHome(SceneObject *self)
{
    ShortVector center;
    EntityPosition target;
    EnergyShotData *data = ENERGY_SHOT_DATA(self);
    EffectSprite *packet;
    Player *player = &g_player;
    HitRecord *hit = (HitRecord *)data;
    int angle;
    int turnSpeed;

    switch (self->phase) {
        case 0:
            if (self->variant == 0 || self->variant == 2) {
                self->rotation.heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            }
            self->velocity.y += self->acceleration.y;
            MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, 0);
            if (ABS(self->velocity.y) <= ABS(self->acceleration.y)) {
                self->velocity.z = -self->velocity.z;
                self->phase++;
            }
            break;
        case 1:
            switch (self->variant) {
                case 0:
                    turnSpeed = 16;
                    break;
                case 1:
                    turnSpeed = 16;
                    break;
                case 2:
                default:
                    turnSpeed = 16;
                    break;
            }
            angle = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((EntityBody *)self, angle, turnSpeed);
            target = player->position.coordinates;
            target.y.parts.units -= 128;
            angle = GetPitchTo(&target, &self->position.coordinates);
            MoveEntityLocal((EntityBody *)self, 0,
                            self->velocity.z * ((int16_t(*)[2])rcossin_tbl)[angle & ANGLE_MASK][0] >> 12,
                            self->velocity.z * ((int16_t(*)[2])rcossin_tbl)[angle & ANGLE_MASK][1] >> 12);
            if (self->spawn.values.spawnValue > 0 && --self->spawn.values.spawnValue == 0) {
                HomingEnergyBall_SpawnBurst(self, 1);
                ENTITY_START_STATE(self, 2);
                return;
            }
            break;
    }
    if (CheckShieldArmBlockAndSpawnFlash((EntityBody *)self, 32) != 0) {
        ENTITY_START_STATE(self, 2);
        return;
    }
    if (TestEntityMapCollision((EntityBody *)self) < 0) {
        HomingEnergyBall_SpawnBurst(self, 0);
        ENTITY_START_STATE(self, 2);
        return;
    }
    center.x = self->position.components.x.parts.units;
    center.y = self->position.components.y.parts.units;
    center.z = self->position.components.z.parts.units;
    if (hit->flags & HIT_TOUCH) {
        HomingEnergyBall_SpawnExplosion(self);
        ENTITY_START_STATE(self, 2);
        return;
    }
    hit->x = self->previousPosition.x.parts.units;
    hit->z = self->previousPosition.z.parts.units;
    hit->flags = 0;
    AddHitSphere(&center.x, hit,
                 ((uint32_t)self->index << 24) | (HIT_RECORD_ATTACKER_DIRECTION | HIT_CLASS_ENEMY_ATTACK | 6),
                 (signed char)self->spawn.settings.spawnSetting3 | HIT_ATTACK);
    packet = (EffectSprite *)g_nextEffectPacket;
    packet->colorCode = 0x2e808080;
    packet->xy = ((uint32_t)(uint16_t)self->position.components.y.parts.units << 16) |
                 (uint16_t)self->position.components.x.parts.units;
    packet->z = self->position.components.z.parts.units;
    packet->uv0Clut = 0x7d1060e0;
    packet->uv1Tpage = 0x2f60ff;
    packet->uv2 = 0x7fe0;
    packet->uv3 = 0x7fff;
    packet->sizeAngle = ((uint32_t)(uint16_t)data->spin << 16) | 0x2d;
    packet->x3y3 = 0;
    g_nextEffectPacket = (uint32_t *)(packet + 1);
    data->spin += 256;
}

extern SceneObjectFunc g_homingEnergyBallStates[];

/* 0x800F4900 */
void UpdateHomingEnergyBall(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_homingEnergyBallStates[self->state](self);
}

extern CollisionShape g_homingEnergyBallCollisionShape;

/* 0x800F497C */
void HomingEnergyBall_Init(SceneObject *self)
{
    EnergyShotData *data = ENERGY_SHOT_DATA(self);
    ENTITY_START_STATE(self, 1);
    self->collisionShape = &g_homingEnergyBallCollisionShape;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->spin = (NEXT_RANDOM2() & 0x1f) << 7;
}
