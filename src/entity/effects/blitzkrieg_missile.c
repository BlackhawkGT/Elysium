#include "angles.h"
#include "entity.h"
#include "entity_views.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "blitzkrieg_missile_functions.h"
#include "flag_names.h"
#include "packet_tags.h"
#include "player_struct.h"
#include "struct_copies.h"
#include "world_units.h"
#include "blitzkrieg_linked_pose.h"
#include "game_macros.h"
#include "hit_record.h"
#include "blitzkrieg_missile_steps.h"
#include "effect_sprite.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800F9FF4 */
void BlitzkriegMissile_AddLinkedHitSphere(SceneObject *self)
{
    g_blitzkriegMissileLinkedData->hitData.linked.hit.x = *(uint16_t *)&self->previousPosition.x.parts.units;
    g_blitzkriegMissileLinkedData->hitData.linked.hit.z = *(uint16_t *)&self->previousPosition.z.parts.units;
    g_blitzkriegMissileLinkedData->hitData.linked.hit.flags = 0;
    g_workPoint.parts.x = *(uint16_t *)&self->position.components.x.parts.units;
    g_workPoint.parts.y = *(uint16_t *)&self->position.components.y.parts.units;
    g_workPoint.parts.z = *(uint16_t *)&self->position.components.z.parts.units;
    AddHitSphere(&g_workPoint.point.x, &g_blitzkriegMissileLinkedData->hitData.linked.hit,
                 (uint32_t)self->index << 24 | 0x600019,
                 (int)*(signed char *)&self->spawn.settings.spawnSetting |
                     (HIT_NO_DANGER_WARNING | HIT_ATTACK | HIT_KNOCKDOWN | HIT_BODY));
}

/* 0x800FA07C */
void BlitzkriegMissile_SyncLinkedModel(SceneObject *self)
{
    if (g_blitzkriegMissileLinkedData->linkedModelData.linkedModel != 0) {
        *(FollowPosition *)&g_blitzkriegMissileLinkedData->linkedModelData.linkedModel->position =
            *(FollowPosition *)&self->position;
        *(EntityFacing *)&g_blitzkriegMissileLinkedData->linkedModelData.linkedModel->rotation =
            *(EntityFacing *)&g_blitzkriegMissileLinkedData->linkedRotation;
        *(FollowMatrix *)&g_blitzkriegMissileLinkedData->linkedModelData.linkedModel->matrix =
            *(FollowMatrix *)&self->matrix;
        g_blitzkriegMissileLinkedData->linkedModelData.linkedModel->spawn.values.spawnValue =
            g_blitzkriegMissileLinkedData->linkedSpawnValue;
    }
}

/* 0x800F9A18 */
void BlitzkriegMissile_RemoveWithModel(SceneObject *self)
{
    BlitzkriegMissileData *data = (BlitzkriegMissileData *)self->data.bytes;
    g_blitzkriegMissileLinkedData = (BlitzkriegMissileData *)self->data.bytes;
    if (data->linkedModelData.linkedModel)
        RemoveModel(data->linkedModelData.linkedModel);
    RemoveObject(self);
}

/* 0x800F9460 */
void BlitzkriegMissile_Init(SceneObject *self)
{
    int attached;
    Model *model;
    g_blitzkriegMissileData = (BlitzkriegMissileData *)self->data.bytes;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveObject(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    SCENE_OBJECT_DATA(self)->velocity.xy = 0;
    self->velocity.z = -1664;
    self->rotation.pitch = -ANGLE_90;
    self->rotation.heading = 0;
    self->rotation.roll = 0;
    *(uint32_t *)&self->pitchSpeed = 0x540054;
    self->collisionShape = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    model = CreateCommonModel();
    if (model != 0) {
        model->flags = 1;
        model->type = 6;
        model->variant = 2;
        model->spawnFlags |= 5;
        model->spawn.owner = (EntityBody *)self;
    }
    ENTITY_START_STATE(self, 1);
    BlitzkriegMissile_UpdateAndCheckWalls(self);
}

/* 0x800F9868 */
void BlitzkriegMissile_InitWithLinkedModel(SceneObject *self)
{
    void *stageModel;
    g_blitzkriegMissileLinkedData = (BlitzkriegMissileData *)self->data.bytes;
    self->flags &= ~ENTITY_VISIBLE;
    SCENE_OBJECT_DATA(self)->velocity.tail.zAndTypeWork = 0;
    SCENE_OBJECT_DATA(self)->velocity.xy = 0;
    self->collisionShape = 0;
    ZeroWordRange((uint8_t *)&((BlitzkriegMissileData *)self->data.bytes)->hitData.linked.hit.flags,
                  &((BlitzkriegMissileData *)self->data.bytes)->reservedTail[0]);
    stageModel = CreateStageModel();
    g_blitzkriegMissileLinkedData->linkedModelData.linkedModel = stageModel;
    if (g_blitzkriegMissileLinkedData->linkedModelData.linkedModel != 0) {
        g_blitzkriegMissileLinkedData->linkedModelData.linkedModel->flags = 1;
        g_blitzkriegMissileLinkedData->linkedModelData.linkedModel->type = 0x53;
        g_blitzkriegMissileLinkedData->linkedModelData.linkedModel->subtype = 1;
        g_blitzkriegMissileLinkedData->linkedModelData.linkedModel->variant = 0;
        g_blitzkriegMissileLinkedData->linkedModelData.linkedModel->statsRow = 0;
        g_blitzkriegMissileLinkedData->linkedModelData.linkedModel->spawnFlags |= 6;
    }
    ENTITY_START_STATE(self, 1);
    BlitzkriegMissile_UpdateLinkedAndCheckWalls(self);
}

/* 0x800F9664 */
void BlitzkriegMissile_FlyAtPlayer(SceneObject *self)
{
    Player *player;
    uint32_t playerDistance;
    uint32_t heading;
    /* The phase-one turn reads a target left over on the stack. */
    EntityPosition target;

    self->rotation.roll += 243;
    switch (self->phase) {
        case 0:
            g_blitzkriegMissileData->linkedModelData.timer = 15;
            self->phase++;
            return;
        case 1:
            MoveEntityByRotation((EntityBody *)self, 0, 0, self->velocity.z);
            g_blitzkriegMissileData->linkedModelData.timer--;
            if (*(uint16_t *)&g_blitzkriegMissileData->linkedModelData.timer == 0) {
                g_blitzkriegMissileData->linkedModelData.timer = 0;
                self->spawn.settings.spawnSetting4 = 1;
                heading = GetHeadingTo(&target, &self->position.coordinates);
                self->rotation.heading = (short)heading;
                self->phase++;
                return;
            }
            break;
        case 2:
            player = &g_player;
            target.x.value = player->position.coordinates.x.value;
            target.y.value = player->position.coordinates.y.value - WORLD_UNITS(128);
            target.z.value = player->position.coordinates.z.value;
            TurnEntityToward((EntityBody *)self, (uint32_t)GetHeadingTo(&target, &self->position.coordinates),
                             self->turnSpeed);
            TurnBlitzkriegMissileToward(self, GetPitchTo(&self->position.coordinates, &target) + ANGLE_180,
                                        *(short *)&self->pitchSpeed);
            MoveEntityByRotation((EntityBody *)self, 0, 0, self->velocity.z);
            g_blitzkriegMissileData->linkedModelData.timer++;
            if (*(uint16_t *)&g_blitzkriegMissileData->linkedModelData.timer == 60) {
                g_blitzkriegMissileData->linkedModelData.timer = 180;
                self->phase++;
                return;
            }
            if (*(uint16_t *)&g_blitzkriegMissileData->linkedModelData.timer >= 20 &&
                (playerDistance = GetEntityDistance((struct EntityBody *)player, (EntityBody *)self),
                 playerDistance < 1024)) {
                g_blitzkriegMissileData->linkedModelData.timer = 180;
                self->phase++;
                return;
            }
            break;
        case 3:
            MoveEntityByRotation((EntityBody *)self, 0, 0, self->velocity.z);
            g_blitzkriegMissileData->linkedModelData.timer--;
            if (*(uint16_t *)&g_blitzkriegMissileData->linkedModelData.timer == 0) {
                ENTITY_START_STATE(self, 2);
            }
    }
}

/* Callers ignore the returned angle difference. */
/* 0x800FA13C */
int TurnBlitzkriegMissileToward(SceneObject *self, int target, int step)
{
    int delta;
    uint32_t stepSize;
    delta = ShortestAngleDelta12(self->rotation.pitch, target);
    stepSize = step;
    if (step < 0)
        stepSize = 0u - (uint32_t)step;
    if ((uint32_t)delta + stepSize <= stepSize * 2) {
        if (step > 0)
            *(uint16_t *)&self->rotation.pitch += delta;
        else
            *(uint16_t *)&self->rotation.pitch -= delta;
    } else {
        if (delta > (int32_t)stepSize)
            *(uint16_t *)&self->rotation.pitch += step;
        if (delta < (int32_t)(0u - stepSize))
            *(uint16_t *)&self->rotation.pitch -= step;
    }
    return delta;
}

/* 0x800F3C10 */
void UpdateGolbeshSprayShot(SceneObject *self)
{
    FlameData *data;
    RecoveredShortVector3 point;
    EffectSprite *packet;
    uint32_t shade;
    uint32_t frameLeft;
    uint32_t frameRight;
    uint32_t sphereFlags;
    uint32_t indexBits;
    data = (FlameData *)&self->data;
    *(WorldPoint *)&self->previousPosition = *(WorldPoint *)&self->position;
    *(EntityFacing *)&self->previousRotation = *(EntityFacing *)&self->rotation;
    self->wasAirborne = self->airborne;
    switch (self->state) {
        case 0:
            ZeroWordRange(data, &self->data.words[7]);
            data->lifetime = *(signed char *)&self->spawn.settings.spawnSetting4;
            data->size = self->moveHeading;
            data->fade = 128;
            self->velocity.y = 0;
            self->collisionShape = &g_golbeshSprayShotCollisionShape;
            if (self->variant == 0) {
                PlaySoundAt(SOUND_GOLBESH_SPRAY_SHOT, &self->position.coordinates);
            }
            ENTITY_START_STATE(self, 1);
        case 1:
            MoveEntityByRotation((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y -= 4;
            data->size += self->sizeGrowthData.sizeGrowth;
            if (--data->lifetime == 0) {
                ENTITY_START_STATE(self, 2);
            }
            if (TestEntityMapCollision(self) < 0) {
                self->velocity.z = 0;
                ENTITY_START_STATE(self, 3);
            }
            if (*(signed char *)&self->spawn.settings.spawnSetting3 != 0) {
                if (data->hit.flags & HIT_TOUCH) {
                    self->velocity.z = 0;
                    ENTITY_START_STATE(self, 3);
                } else {
                    data->hit.flags = 0;
                    point.x = self->position.components.x.parts.units;
                    point.y = self->position.components.y.parts.units;
                    point.z = self->position.components.z.parts.units;
                    data->hit.x = self->previousPosition.x.parts.units;
                    data->hit.z = self->previousPosition.z.parts.units;
                    indexBits = (uint32_t)self->index << 24;
                    sphereFlags = (short)(data->size >> 2) | HIT_CLASS_ENEMY_ATTACK;
                    AddHitSphere(&point.x, &data->hit, indexBits | sphereFlags,
                                 (short)self->spawn.values.spawnValue | HIT_ATTACK);
                }
            }
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y -= 4;
            data->fade -= 16;
            if (TestEntityMapCollision(self) < 0) {
                self->velocity.z = 0;
            }
            if (data->fade <= 0) {
                RemoveObject(self);
                return;
            }
            break;
        case 3:
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y -= 4;
            if (++data->frame > 7) {
                RemoveObject(self);
                return;
            }
            break;
    }
    shade = data->fade & 0xff;
    packet = (EffectSprite *)g_nextEffectPacket;
    shade = (shade << 16) | (shade << 8) | shade;
    frameLeft = (uint32_t)data->frame << 5;
    packet->colorCode = shade | 0x2e000000;
    packet->xy = ((uint32_t)(uint16_t)self->position.components.y.parts.units << 16) |
                 (self->position.components.x.parts.units & 0xffff);
    frameRight = frameLeft + 31;
    packet->z = self->position.components.z.parts.units & 0xffff;
    packet->uv0Clut = frameLeft | 0x3c388000;
    packet->uv1Tpage = frameRight | 0x2e8000;
    packet->uv2 = frameLeft | 0x9f00;
    packet->uv3 = frameRight | 0x9f00;
    packet->sizeAngle = data->size;
    packet->x3y3 = 0;
    g_nextEffectPacket += 10;
}
