#include "angles.h"
#include "effect_functions.h"
#include "effect_light.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_dispatch.h"
#include "entity_helpers.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "homing_torpedo_defeat.h"
#include "homing_torpedo_steps.h"
#include "life_and_energy.h"
#include "models_misc.h"
#include "object_effect_records.h"
#include "packet_tags.h"
#include "player.h"
#include "player_struct.h"
#include "random.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "torpedo_smoke_trail.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800FC394 */
void HomingTorpedo_RollTowardPlayer(SceneObject *self)
{
    PaddedShortVector back;
    PaddedShortVector front;
    BallShotData *data = (BallShotData *)&self->data;
    int heading;
    self->rotation.roll += 256;
    if (self->phase == 0) {
        self->phase++;
        data->timer = 180;
    }
    front.x = self->position.components.x.parts.units;
    front.y = self->position.components.y.parts.units;
    front.z = self->position.components.z.parts.units;
    back = front;
    MoveShortPositionAtHeading(&front.x, self->rotation.heading, 0, 0, 1120);
    MoveShortPositionAtHeading(&back.x, self->rotation.heading, 0, 0, -1120);
    AddHitCapsule(&front.x, 12, &back.x, 12, &data->hit, (uint32_t)self->index << 24 | 0x402000,
                  HIT_NO_DANGER_WARNING | HIT_ATTACK | 30);
    if (data->timer != 0) {
        data->timer--;
        heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
        TurnEntityToward((EntityBody *)self, heading, 32);
    }
    MoveEntityLocal((EntityBody *)self, 0, 0, -1120);
}

/* 0x800FC6DC */
void HomingTorpedo_HideThenRemove(SceneObject *self)
{
    if (self->step) {
        ++self->step;
        self->flags &= ~ENTITY_VISIBLE;
        return;
    }
    RemoveObject(self);
}

/* 0x800FC604 */
void HomingTorpedo_Fall(SceneObject *self)
{
    self->velocity.y += 64;
    MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    HomingTorpedo_MoveAndCheckLifted(self);
}

/* 0x800F482C */
void HomingTorpedo_Defeat(SceneObject *self)
{
    Model *smoke;
    self->state = 4;
    CountEnemyDefeat();
    smoke = CreateCommonModel();
    if (smoke) {
        smoke->flags = 1;
        smoke->type = 7;
        smoke->variant = 0;
        smoke->spawnFlags |= 2;
        smoke->position.components.x.parts.units = self->position.components.x.parts.units;
        smoke->position.components.y.parts.units = self->position.components.y.parts.units - 20;
        smoke->position.components.z.parts.units = self->position.components.z.parts.units;
        smoke->spawn.values.spawnValue = 0x50;
        smoke->spawn.values.spawnValue2 = 5;
    }
}

/* 0x800FC538 */
void HomingTorpedo_HoldUntilThrown(SceneObject *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int release;
    Player *player;

    PlaceLiftedEntity((EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release) {
        self->engineFlags &= ~ENGINE_ALWAYS_IN_VIEW;
        if (release == 1) {
            self->velocity.y = -512;
            self->velocity.z = -896;
            self->velocity.x = 0;
            player = &g_player;
            COPY_FACING(self->rotation, player->rotation);
        } else {
            self->velocity.y = -480;
            self->velocity.x = 0;
            self->velocity.z = -64;
        }
        SetEntityPrevPositionToPlayer((EntityBody *)self);
        ++self->step;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800FC02C */
void HomingTorpedo_HoverAtPlayerHeight(SceneObject *self)
{
    int value;
    int targetHeight;
    Model *spawned;
    uint32_t color;
    PaddedShortVector point;
    EffectLight *packet;
    BallShotData *data = (BallShotData *)&self->data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    if (HomingTorpedo_MoveAndCheckLifted(self) == 0) {
        g_homingTorpedoHoverSteps[self->step](self);
        targetHeight = GetEntityFloorHeight(self);
        value = g_playerPosYHigh16;
        if (targetHeight > value) {
            targetHeight = value;
        }
        targetHeight -= 100;
        value = targetHeight - self->position.components.y.parts.units;
        if ((unsigned)(value + 10) > 20) {
            if (value < 0) {
                MoveEntityLocal((EntityBody *)self, 0, -96, 0);
            } else {
                MoveEntityLocal((EntityBody *)self, 0, 96, 0);
            }
        }
    }
    if (*(signed char *)&g_playerUnderwater == 0) {
        point.x = self->position.components.x.parts.units;
        point.y = self->position.components.y.parts.units;
        point.z = self->position.components.z.parts.units;
        MoveShortPositionAtHeading(&point.x, self->rotation.heading, 0, 0, 1792);
        packet = (EffectLight *)g_nextEffectPacket;
        value = data->frame++ & 7;
        color = g_homingTorpedoGlowLevels[value];
        color = color * 0x210 + 6 * 0x210;
        packet->color = color | 0xf0000000;
        packet->outerColor = color << 1 | 0x22000000;
        FIEffectColorsJumped(packet, 1); /* frame interpolation */
        *(uint32_t *)&packet->x = (uint16_t)point.x | (uint32_t)(int)point.y << 16;
        *(uint32_t *)&packet->z = (uint16_t)point.z | 0x30000;
        *(uint32_t *)&packet->innerSize = 20;
        packet->arcShape = 0x4000;
        packet++;
        g_nextEffectPacket = (uint32_t *)packet;
        return;
    }
    spawned = CreateStageModel();
    if (spawned != 0) {
        spawned->flags = 1;
        spawned->type = 0x48;
        spawned->spawnFlags |= 6;
        spawned->subtype = 0;
        spawned->variant = 0;
        spawned->position.coordinates = self->position.coordinates;
        MovePositionAtHeading(&spawned->position.coordinates, self->rotation.heading, 0, 0, 1792);
        spawned->rotation.pitch = 0;
        spawned->rotation.heading = self->rotation.heading + ANGLE_180;
        spawned->rotation.roll = 0;
        spawned->velocity.z = 128;
        spawned->spawn.settings.spawnSetting = 7;
        spawned->spawn.settings.spawnSetting2 = (NEXT_RANDOM2() & 3) + 8;
        spawned->spawn.settings.spawnSetting3 = 3;
    }
}

/* 0x800FBF10 */
void HomingTorpedo_Init(SceneObject *self)
{
    int variant;
    Model *spawned;
    BallShotData *data = (BallShotData *)&self->data;
    if (AttachEntityModelDefault(self) == 0) {
        self->state = 4;
        return;
    }
    variant = self->variant;
    self->state++;
    self->flags |= ENTITY_VISIBLE;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->extraCollisionShapeCount = 2;
    self->collisionShape = &g_homingTorpedoCollisionShapes[variant];
    self->extraCollisionShapes = &g_homingTorpedoExtraCollisionShapes[self->variant];
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    if (g_currentStage == 0x2f) {
        spawned = CreateStageModel();
        if (spawned != 0) {
            spawned->flags = 1;
            spawned->type = 0x68;
            spawned->spawnFlags |= 6;
            spawned->subtype = 0;
            spawned->variant = 0;
            ((TrailOwner *)&spawned->data)->owner = (EntityBody *)self;
        }
    }
}

/* 0x800FC2D4 */
uint32_t HomingTorpedo_MoveAndCheckLifted(SceneObject *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    BallShotData *data = (BallShotData *)&self->data;
    if ((data->hit.flags & 0xff0000) != 0 || (TestEntityMapCollision((EntityBody *)self) < 0 &&
                                              (MoveEntityWithMapCollision((EntityBody *)self) &
                                               (COLLISION_WALL | COLLISION_FLOOR | COLLISION_CEILING)) != 0)) {
        ENTITY_START_STATE(self, 3);
        return 1;
    }
    if (TryPlayerLiftEntity(self, 0) != 0) {
        ENTITY_START_STATE(self, 2);
        self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    }
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    AddShadow((EntityBody *)self, 96, 512, 0);
    return 0;
}

extern SceneObjectFunc g_homingTorpedoCarriedSteps[];

/* 0x800FC4FC */
void HomingTorpedo_RunCarriedStep(SceneObject *self)
{
    ENTITY_HANDLER(self, g_homingTorpedoCarriedSteps, step)(self);
}

extern SceneObjectFunc g_homingTorpedoStates[];

/* 0x800FBED4 */
void UpdateHomingTorpedo(SceneObject *self)
{
    ENTITY_HANDLER(self, g_homingTorpedoStates, state)(self);
}
