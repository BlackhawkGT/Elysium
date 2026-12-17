#include "angles.h"
#include "servbot_helpers.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "common_unit_work.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "object_functions.h"
#include "player.h"
#include "player_record.h"
#include "player_struct.h"
#include "random.h"
#include "scalar_types.h"
#include "servbot.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "model_state_views.h"
#include "character_attack_tables.h"
#include "entity_model_parts.h"
#include "model_part_transform_views.h"

/* 0x800EBAE8 */
void Servbot_Thrower_Init(Actor *self)
{
    int life;
    EntityStats *stats;
    ServbotThrowerData *data = SERVBOT_THROWER_DATA(self);
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->flags |= ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    self->animation = 0;
    stats = g_entityStats[self->type];
    life = (uint16_t)stats[2].life;
    self->maxLife = life;
    self->life = life;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->rotation.heading &= ANGLE_MASK;
    self->collisionShape = &g_servbotThrowerCollisionShape;
    self->extraCollisionShapes = g_servbotThrowerExtraCollisionShapes;
    self->scale.z = 563;
    self->scale.y = 563;
    self->scale.x = 563;
    ZeroWordRange(data, &self->data.words[7]);
    data->homeHeading = self->rotation.heading;
    ENTITY_START_STATE(self, 1);
}

/* 0x800ED474 */
void Servbot_TiltTowardTargetHeight(Actor *self, ServbotData *data, short *target)
{
    PartPosition *modelPartPosition;
    int heightDifference;
    int tilt;
    modelPartPosition = GetModelPartPosition(self, 1);
    tilt = 0;
    heightDifference = (int)modelPartPosition->y - (int)target[1];
    if (64 < heightDifference) {
        tilt = -192;
    }
    if (heightDifference < -64) {
        tilt = 192;
    }
    data->goalTilt = (char)(tilt >> 4);
}

/* 0x800EC94C */
void Servbot_CalincaTundra_Variant1_PaceOnPerch(Actor *self)
{
    uint8_t *perchObject;
    uint32_t heading;
    PaddedShortVector partPoint;
    PaddedShortVector spot;
    PaddedShortVector *spots = g_servbotPerchSpots;
    ServbotPerchedData *data = SERVBOT_PERCHED_DATA(self);
    perchObject = g_stageEntities.bytes;
    partPoint.x = spots[self->variant].x;
    partPoint.y = spots[self->variant].y;
    partPoint.z = spots[self->variant].z;
    TransformPointByModelPart(perchObject, 2, &partPoint, &spot);
    if (data->timer != 0) {
        self->position.components.x.value = data->perchX << 16;
        self->position.components.y.value = data->perchY << 16;
        self->position.components.z.value = data->perchZ << 16;
        MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
        data->perchX = self->position.components.x.parts.units;
        data->perchY = self->position.components.y.parts.units;
        data->perchZ = self->position.components.z.parts.units;
        data->timer--;
    } else {
        data->timer = self->pitchSpeed;
        heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
        TurnEntityToward((EntityBody *)self, (short)heading, 32);
        self->step++;
        self->phase = 0;
        self->subPhase ^= 1;
    }
    self->position.components.x.value = (spot.x + data->perchX) * 0x10000;
    self->position.components.y.value = (spot.y + data->perchY) * 0x10000;
    self->position.components.z.value = (spot.z + data->perchZ) * 0x10000;
}

/* 0x800EB934 */
void PickServbotRouteNode(Actor *self)
{
    uint8_t *links;
    uint8_t previousNode;
    int nextNode;
    int i;
    unsigned linkIndex;
    int linkCount;
    uint32_t seed;
    ServbotData *data = SERVBOT_DATA(self);
    linkCount = 0;
    links =
        (uint8_t *)&g_stageWalkRoutes[(signed char)self->spawn.settings.spawnSetting][(signed char)data->routePoint];
    linkIndex = 3;
    do {
        linkCount += ((links[linkIndex] ^ 0x80) >> 7);
    } while (linkIndex-- > 0);
    if (linkCount <= 1) {
        nextNode = (signed char)*links;
    } else {
        seed = NEXT_RANDOM_SEED2(g_randomSeed);
        i = (int)(seed & 0xffff) % linkCount;
        g_randomSeed = seed;
        if ((signed char)links[i] == data->previousRoutePoint) {
            i = (i + 1) % linkCount;
        }
        nextNode = (signed char)links[i];
    }
    previousNode = data->routePoint;
    data->routePoint = (uint8_t)nextNode;
    data->previousRoutePoint = previousNode;
}

/* 0x800F0D54 */
CollisionShape g_servbotThrowerCollisionShape = {
    -16, 16, -64, 0, -16, 16,
};
