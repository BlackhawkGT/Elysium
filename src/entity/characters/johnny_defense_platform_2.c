#include "frame_counter.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "johnny_defense_platform_data.h"
#include "johnny_defense_platform_functions.h"
#include "johnny_defense_platform_paths.h"
#include "nino_gun_crewman.h"
#include "player.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "entity_views.h"
#include "player_struct.h"
#include "stage_data.h"

/* 0x800F0040 */
void Johnny_DefensePlatform_TumbleAndBounce(Actor *self)
{
    EntityStats *stats;
    uint32_t landed;
    JohnnyDefensePlatformData *data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    stats = g_entityStats[self->type];
    if (self->phase == 0) {
        self->rotation.pitch += 64;
        if (self->rotation.pitch > ANGLE_45) {
            self->rotation.pitch = ANGLE_45;
        }
        if ((data->contact & 1) != 0) {
            self->animation = 8;
            data->animationFrame = 16;
            self->velocity.z >>= 1;
            self->rotation.pitch = 0;
            ENTITY_START_PHASE(self, 1);
        }
    }
    if ((data->hit.flags & HIT_BODY) != 0 && self->animation != 8) {
        self->animation = 8;
        data->animationFrame = 16;
        self->velocity.z >>= 1;
        self->headPitchData.travelHeading += ANGLE_180;
        self->rotation.pitch = 0;
        data->status |= JOHNNY_DEFENSE_PLATFORM_NO_HIT_SPHERE;
        ENTITY_START_PHASE(self, 1);
        if (self->life >= 0) {
            if (AddEntityLife(self, -stats->attackDamage) != 0) {
                NinoGunCrewman_SpawnRisingSmoke(self, 0, 0);
                data->smoking = 1;
            }
        }
    }
    landed = Johnny_DefensePlatform_Bounce(self, self->headPitchData.travelHeading);
    if (landed != 0) {
        self->airborne = 0;
        ENTITY_START_STATE(self, 0x901);
    }
    Johnny_DefensePlatform_MoveWithCollision(self);
}

/* 0x800EFCA0 */
void Johnny_DefensePlatform_RunAroundSmoking(Actor *self)
{
    uint32_t random;
    int headingToPlayer;
    int turnSpeed;
    JohnnyDefensePlatformData *data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 2;
            *(uint32_t *)&self->velocity = 0;
            self->velocity.z = -320;
            self->headTurnData.running = 1;
            data->status = 0;
            random = NEXT_RANDOM2();
            turnSpeed = ((uint8_t)(0xaaaaaaaa >> (random & 0x1f)) & 1) ? 1536 : -1536;
            self->turnSpeed = turnSpeed;
            ENTITY_START_PHASE(self, 1);
        case 1:
            headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityTowardNoSnap((EntityBody *)self, headingToPlayer + self->turnSpeed, 64);
            break;
    }
    MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
    if ((data->contact & 1) != 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    if ((data->target & 7) == 0) {
        random = NEXT_RANDOM2();
        if ((int32_t)(0x15c200u << (random & 0x1f)) < 0) {
            NinoGunCrewman_SpawnRisingSmoke(self, -140, 8);
        }
    }
    data->target++;
}

/* 0x800EE4B8 */
int Johnny_DefensePlatform_IsLinkedModelAwayFromPlayer(Actor *self, JohnnyDefensePlatformData *unusedData)
{
    Model *linkedModel = Johnny_DefensePlatform_GetLinkedModel(self);
    SmallEntity *group = &g_smallEntities[self->spawn.settings.spawnSetting3 - SMALL_ENTITY_FIRST_INDEX];
    if (linkedModel != 0 && *(signed char *)&group->spawn.settings.spawnSetting4 != 0 &&
        GetDistanceXZ(&g_player.position.coordinates, &linkedModel->position.coordinates) > 512 &&
        (linkedModel->flags & ENTITY_ACTIVE) != 0 && *(signed char *)&linkedModel->spawn.settings.spawnSetting2 == 0) {
        return 1;
    }
    return 0;
}

/* 0x800EE410 */
void Johnny_DefensePlatform_SetPathPoint(JohnnyDefensePlatformData *data, int variant, int pointNumber)
{
    int16_t *point;
    JohnnyDefensePlatformPath *path;
    pointNumber--;
    path = &g_johnnyDefensePlatformPaths[variant];
    data->target = pointNumber;
    point = path->targets[pointNumber];
    data->goalX = point[0];
    data->goalZ = point[1];
}

/* 0x800EEA18 */
void Johnny_DefensePlatform_Init(Actor *self)
{
    EntityStats *stats;
    int life;
    int attached;
    Model *linkedModel;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = (uint16_t)stats->life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->moveHeading = 0;
    self->collisionShape = &g_johnnyDefensePlatformCollisionShape;
    self->extraCollisionShapes = g_johnnyDefensePlatformExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->onEntity = 0;
    self->headTurnData.running = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(&self->data, &self->data.words[7]);
    if (self->variant != 0) {
        linkedModel = Johnny_DefensePlatform_GetLinkedModel(self);
        if (linkedModel != 0) {
            linkedModel->spawn.settings.spawnSetting3 = self->index;
        }
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x80104C1C */
CollisionShape g_johnnyDefensePlatformCollisionShape = { -32, 32, -180, 0, -32, 32 };

/* 0x800F0D50 */
int Johnny_DefensePlatform_FindNearestPoint(Actor *self)
{
    JohnnyDefensePlatformPath *path;
    int i;
    int mask;
    int distance;
    int nearestDistance;
    int nearest;
    path = &g_johnnyDefensePlatformPaths[self->variant];
    nearestDistance = 0x7fffffff;
    nearest = 0;
    i = path->count;
    mask = 0x10 << (i - 1);
    for (; i != 0; i--) {
        if (((signed char)self->spawn.settings.spawnSetting & mask) != 0) {
            distance = GetDistanceXZ(&self->position.coordinates, &path->points[i - 1]);
            if (distance < nearestDistance) {
                nearestDistance = distance;
                nearest = i;
            }
        }
        mask = (unsigned)mask >> 1;
    }
    if (nearest != 0) {
        return nearest;
    }
    nearestDistance = 0x7fffffff;
    i = path->count;
    mask = 1 << (i - 1);
    for (; i != 0; i--) {
        if (((signed char)self->spawn.settings.spawnSetting & mask) != 0) {
            distance = GetDistanceXZ(&self->position.coordinates, &path->points[i - 1]);
            if (distance < nearestDistance) {
                nearestDistance = distance;
                nearest = i;
            }
        }
        mask = (unsigned)mask >> 1;
    }
    return nearest;
}

/* 0x800EF0CC */
uint32_t Johnny_DefensePlatform_FindCrateToCarry(Actor *self)
{
    DefensePlatformBSpawnerData *group;
    Player *player = &g_player;
    Model *model;
    uint16_t *ids;
    uint32_t id;
    uint32_t modelKey;
    int x;
    int coordinate;
    unsigned int modelCount;
    unsigned int i;
    uint32_t groupModels[4];

    group = &(
        (DefensePlatformBSpawnerData *)g_smallEntities)[self->spawn.settings.spawnSetting3 - SMALL_ENTITY_FIRST_INDEX];
    if ((group->object.flags & ENTITY_ACTIVE) != 0) {
        modelCount = 0;
        ids = group->models.crates.modelIds;
        i = 3;
        do {
            id = *ids++;
            if (id != 0) {
                model = &g_models[id - MODEL_FIRST_INDEX];
                if ((signed char)model->onEntity != 0) {
                    groupModels[modelCount++] = (uintptr_t)model->groundEntity & 0x1fffff;
                }
            }
        } while (i-- > 0);
        i = group->models.crates.modelIds[g_frameCounter % 4];
        if (i != 0) {
            model = &g_models[i - MODEL_FIRST_INDEX];
            modelKey = (uintptr_t)model & 0x1fffff;
            if ((model->flags & ENTITY_ACTIVE) != 0 && (uint16_t)model->spawn.values.spawnValue == 0 &&
                ((signed char)player->onEntity == 0 || ((uintptr_t)player->groundEntity & 0x1fffff) != modelKey)) {
                coordinate = (model->position.components.y.value - self->position.components.y.value) >> 16;
                if ((uint32_t)(coordinate + 16) < 32) {
                    x = model->position.components.x.parts.units;
                    coordinate = model->position.components.z.parts.units;
                    if (x < 1280 || (uint32_t)coordinate > 1024) {
                        while (modelCount-- > 0) {
                            if (groupModels[modelCount] == modelKey) {
                                return 0;
                            }
                        }
                        return i;
                    }
                }
            }
        }
    }
    return 0;
}
