#include "ps1_libgte.h"
#include "crusher_shots.h"
#include "sine_cosine_table.h"
#include "struct_copies.h"
#include "angles.h"
#include "collision_angles.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_objects.h"
#include "sera.h"
#include "shop_menu.h"
#include "smoke_ribbon_trail.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "sound_names.h"
#include "effect_sprite.h"
#include "wrapped_weapon_updates.h"
#include "entity_allocators.h"

/* 0x8010A078 */
void CrusherShot_Init(Effect *self, CrusherShotData *data)
{
    LongVector launch;
    Model *model;
    WorldPoint *groundPosition;
    WorldPoint *groundPreviousPosition;
    int cost;
    Player *player = &g_player;
    self->flags |= (ENTITY_VISIBLE | ENTITY_MODEL_ATTACHED);
    self->engineFlags |= (ENGINE_DRAW | 0x04 | ENGINE_KEEP_ON_AREA_CHANGE);
    if (AttachEntityModelDefault(self) != 0 && (model = CreateCommonModel()) != 0) {
        model->flags = 1;
        model->type = 0x10;
        model->spawnFlags |= 5;
        model->variant = 0;
        model->spawn.spawnSettings = 0;
        data->link = (uint8_t *)model;
    } else {
        RemoveEffect(self);
        return;
    }
    self->hit.flags = 0;
    self->position.components.x.value = player->partPositions[4].x * 65536;
    self->position.components.y.value = player->partPositions[4].y * 65536;
    self->position.components.z.value = player->partPositions[4].z * 65536;
    self->rotation.pitch = 0;
    self->rotation.heading = player->rotation.heading;
    self->rotation.roll = 0;
    data->heading = player->rotation.heading;
    BuildOrientationFromVector(&launch, 0, -256, -1536);
    if ((signed char)player->onEntity == 0) {
        self->velocity.x = 0;
        self->velocity.z = launch.z;
    } else {
        groundPosition = (WorldPoint *)&player->groundEntity->position;
        groundPreviousPosition = (WorldPoint *)&player->groundEntity->previousPosition;
        self->velocity.x = (((groundPosition->x - groundPreviousPosition->x) >> 12) *
                                *(rcossin_tbl + (player->rotation.heading & ANGLE_MASK) * 2 + 1) >>
                            12) -
                           (((groundPosition->z - groundPreviousPosition->z) >> 12) *
                                rcossin_tbl[(player->rotation.heading & ANGLE_MASK) * 2] >>
                            12);
        self->velocity.z = launch.z +
                           (((groundPosition->x - groundPreviousPosition->x) >> 12) *
                                rcossin_tbl[(player->rotation.heading & ANGLE_MASK) * 2] >>
                            12) -
                           (((groundPosition->z - groundPreviousPosition->z) >> 12) *
                                *(rcossin_tbl + (player->rotation.heading & ANGLE_MASK) * 2 + 1) >>
                            12);
    }
    self->velocity.y = launch.y;
    MovePositionAtHeading(&self->previousPosition, data->heading, 0, 0, -self->velocity.z * 2);
    *(WorldPoint *)&((Model *)data->link)->position.coordinates = *(WorldPoint *)&self->position;
    self->airborne = 0;
    self->onEntity = 0;
    self->collisionShape = &g_crusherShotCollisionShape;
    self->entityCollision = 0;
    MoveEntityWithMapCollision((EntityBody *)self);
    cost = player->specialWeaponShotCost;
    player->specialWeaponEnergy -= cost;
    if (player->specialWeaponEnergy < cost) {
        player->weaponFireFlags &= ~(PLAYER_SPECIAL_WEAPON_READY | PLAYER_QUEUED_SHOTS);
    }
    data->timer = 4;
    self->state++;
}

/* 0x8010A3D4 */
int ReflectorArmShot_FlyAndBounce(Effect *self, PlayerWeaponData *data)
{
    EntityRotation *angles;
    Model *model;
    uint32_t collision;
    uint32_t initialCollision;
    EffectSprite *packet;
    int32_t z;
    uint32_t level;
    if ((self->hit.flags & HIT_BODY) != 0) {
        self->position.components.x.value =
            (self->position.components.x.value >> 1) + (self->previousPosition.x.value >> 1);
        self->position.components.y.value =
            (self->position.components.y.value >> 1) + (self->previousPosition.y.value >> 1);
        self->position.components.z.value =
            (self->position.components.z.value >> 1) + (self->previousPosition.z.value >> 1);
        return 1;
    }
    initialCollision = self->entityCollision;
    if (initialCollision != 0) {
        if ((initialCollision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            self->entityCollision = initialCollision & 0xf0ff;
        }
        /* Japanese shots reflect both angles; US shots reverse their heading. */
#if MML2_REGION_JP
        ReflectAnglesBySideFlags(&self->rotation, self->entityCollision);
#else
        self->rotation.heading = (self->rotation.heading + ANGLE_180) & ANGLE_MASK;
#endif
        model = CreateCommonModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 0xf;
            model->spawnFlags |= 5;
            model->variant = 0;
            *(WorldPoint *)&model->position = *(WorldPoint *)&self->position;
            model->spawn.values.spawnValue = *(uint16_t *)&self->rotation.pitch;
            model->spawn.values.spawnValue2 = *(uint16_t *)&self->rotation.heading;
        }
        PlaySoundAt(SOUND_REFLECTOR_ARM_SHOT_BOUNCE, &self->position.coordinates);
    }
    self->previousPosition = self->position.coordinates;
    *(EntityFacing *)&self->previousRotation = *(EntityFacing *)&self->rotation;
    if (data->counter == 0) {
        if ((self->hit.flags & HIT_ARMOR) != 0) {
            int dx;
            int dz;
            dx = self->position.components.x.parts.units - self->hitPoint.x;
            dz = self->position.components.z.parts.units - self->hitPoint.z;
            self->rotation.heading = -ratan2(dx, -dz) & ANGLE_MASK;
            data->counter = 2;
            PlaySoundAt(SOUND_SHOT_DEFLECTED, &self->position.coordinates);
        }
    } else {
        data->counter--;
    }
    if (self->target != 0) {
        SteerTowardTarget(self, (struct EntityBody *)self->target, 2, 0);
    }
    --data->range;
    if (data->range != 0) {
        angles = &self->rotation;
        MovePositionByRotation(&self->position.coordinates, angles, self->velocity.x, 0, self->velocity.z);
        if (TestEntityMapCollision((EntityBody *)self) < 0) {
            collision = MoveEntityWithMapCollision((EntityBody *)self);
            ReflectHeadingOnCollision(angles, collision);
            if (data->work.trail.trailLength == 0 || (collision & (COLLISION_FLOOR | COLLISION_CEILING)) == 0 ||
                (collision & COLLISION_WALL) != 0) {
                if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0 && (collision & COLLISION_WALL) == 0) {
                    data->work.trail.trailLength = 4;
                }
                model = CreateCommonModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 0xf;
                    model->spawnFlags |= 5;
                    model->variant = 0;
                    *(WorldPoint *)&model->position = *(WorldPoint *)&self->position;
                    model->spawn.values.spawnValue = *(uint16_t *)&self->rotation.pitch;
                    model->spawn.values.spawnValue2 = *(uint16_t *)&self->rotation.heading;
                }
                PlaySoundAt(SOUND_REFLECTOR_ARM_SHOT_BOUNCE, &self->position.coordinates);
            }
        }
        if (data->work.trail.trailLength != 0) {
            data->work.trail.trailLength--;
        }
        packet = (EffectSprite *)g_nextEffectPacket;
        packet->colorCode = 0x2c808080;
        packet->xy = (uint32_t) * (uint16_t *)&self->position.components.x.parts.units |
                     ((uint32_t)(int32_t)self->position.components.y.parts.units << 16);
        z = self->position.components.z.parts.units;
        packet->uv2 = 0x9fe0;
        packet->uv0Clut = 0x7d5080e0;
        packet->uv1Tpage = 0xf80ff;
        packet->uv3 = 0x9fff;
        packet->z = z;
        level = data->level;
        g_nextEffectPacket = (uint32_t *)(packet + 1);
        packet->x3y3 = 0;
        packet->sizeAngle = level * 4 + 16;
        self->airborne = 1;
        self->onEntity = 0;
        self->groundEntity = 0;
        AddGraySprite(self, data);
        return 0;
    }
    return 2;
}
