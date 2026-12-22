#include "angles.h"
#include "boss_functions.h"
#include "boss_master_tables.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_helpers.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "galgalfummi.h"
#include "galgalfummi_pose_work.h"
#include "galgalfummi_scene_calls.h"
#include "galgalfummi_step_calls.h"
#include "galgalfummi_tongue.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "menu_data.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "render_data.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "servbot_mole.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

extern ActorFunc g_galgalfummiVariant1States[];

extern ActorFunc g_galgalfummiVariant2States[];

/* 0x800F4720 */
void Galgalfummi_SpawnFloorExplosion(Actor *self)
{
    uint16_t floorHeight;
    SceneObject *object;
    object = CreateStageObject();
    if (object != 0) {
        object->flags = 1;
        object->type = 3;
        object->variant = 10;
        object->spawnFlags |= 2;
        object->spawn.settings.spawnSetting = 1;
        object->spawn.settings.spawnSetting2 = 0;
        object->position.components.x.parts.units = self->position.components.x.parts.units;
        floorHeight = GetEntityFloorHeight(self);
        object->position.components.y.parts.units = floorHeight;
        object->position.components.z.parts.units = self->position.components.z.parts.units;
    }
}

/* 0x800F4E1C */
void Galgalfummi_SpawnDustPuffCluster(Actor *self)
{
    short point[4];
    point[0] = -128;
    point[1] = 0;
    point[2] = -128;
    SpawnDustPuffAtRotatedOffset(self, 0x1b, self->rotation.heading, point);
    point[0] = 128;
    point[1] = 0;
    point[2] = -128;
    SpawnDustPuffAtRotatedOffset(self, 0x1b, self->rotation.heading, point);
    point[0] = -192;
    point[1] = 0;
    point[2] = 128;
    SpawnDustPuffAtRotatedOffset(self, 0x1b, self->rotation.heading, point);
    point[0] = 192;
    point[1] = 0;
    point[2] = 128;
    SpawnDustPuffAtRotatedOffset(self, 0x1b, self->rotation.heading, point);
}

/* 0x800F3CB0 */
void Galgalfummi_BreatheGas(Actor *self)
{
    GalgalfummiData *data = (GalgalfummiData *)&self->data;
    switch (self->phase) {
        case 0:
            self->animation = 23;
            self->spawn.settings.spawnSetting4 = 0;
            self->phase++;
            data->timer = 16;
            break;
        case 1:
            data->timer--;
            if (data->timer == 0) {
                self->phase++;
                data->timer = 90;
            }
            break;
        case 2:
            if ((int)data->timer % 6 == 0) {
                PlaySoundAt(SOUND_GALGALFUMMI_GAS, &self->position.coordinates);
                Galgalfummi_SpawnGasCloud(self);
            }
            data->timer--;
            if (data->timer == 0) {
                self->animation = 24;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
            }
            break;
        case 3:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 0;
                self->spawn.settings.spawnSetting4 = 0;
                self->step = 0;
                self->phase = 0;
                data->timer = 30;
            }
    }
    if ((data->statusData.status & GALGALFUMMI_HURT) != 0) {
        data->statusData.status &= ~GALGALFUMMI_MOVE_PLANS;
        self->step = 9;
        self->phase = 0;
    }
}

/* 0x800F5580 */
void Galgalfummi_InitDropping(Actor *self)
{
    uint16_t floorHeight;
    int attached;
    GalgalfummiDroppingData *data;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    data = (GalgalfummiDroppingData *)&self->data;
    ZeroWordRange(data, &data->unusedTail[22]);
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->acceleration = 0;
    *(uint32_t *)&self->acceleration.z = 0;
    self->collisionShape = &g_galgalfummiDroppingCollisionShape;
    self->airborne = 1;
    floorHeight = GetEntityFloorHeight(self);
    data->floorHeight = floorHeight;
    self->animation = 9;
    self->spawn.settings.spawnSetting4 = 0;
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    self->step = 0;
    self->state++;
}

/* 0x800F5044 */
void Galgalfummi_InitExploding(Actor *self)
{
    uint16_t floorHeight;
    int attached;
    GalgalfummiExplodingData *data;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    data = (GalgalfummiExplodingData *)&self->data;
    ZeroWordRange(data, &data->unusedTail[20]);
    self->collisionShape = &g_galgalfummiExplodingCollisionShape;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->acceleration = 0;
    *(uint32_t *)&self->acceleration.z = 0;
    self->airborne = 1;
    self->tint = 0x421f;
    data->burnTimeLeft = 130;
    data->puffTimer = 45;
    floorHeight = GetEntityFloorHeight(self);
    data->floorHeight = floorHeight;
    self->animation = 12;
    self->spawn.settings.spawnSetting4 = 0;
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    self->step = 0;
    self->state++;
    self->phase = 16;
}

/* 0x800F5418 */
void Galgalfummi_SpawnShockwave(Actor *self)
{
    ShortVector position;
    Model *model;
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    model = CreateStageModel();
    if (model != 0) {
        model->flags = 1;
        model->type = 0x11;
        model->variant = 0;
        model->spawnFlags |= 2;
        model->position.components.x.parts.units = position.x;
        model->position.components.y.parts.units = position.y;
        model->position.components.z.parts.units = position.z;
        model->spawn.values.spawnValue = 128;
        model->spawn.values.spawnValue2 = 240;
    }
}

/* 0x800F54AC */
void Galgalfummi_SpawnLargeShockwave(Actor *self)
{
    ShortVector spawnPoint;
    Model *model;
    spawnPoint.x = self->position.components.x.parts.units;
    spawnPoint.y = self->position.components.y.parts.units;
    spawnPoint.z = self->position.components.z.parts.units;
    model = CreateStageModel();
    if (model != 0) {
        model->flags = 1;
        model->type = 0x11;
        model->variant = 0x10;
        model->spawnFlags |= 2;
        model->position.components.x.parts.units = spawnPoint.x;
        model->position.components.y.parts.units = spawnPoint.y;
        model->position.components.z.parts.units = spawnPoint.z;
        model->spawn.values.spawnValue = 512;
        model->spawn.values.spawnValue2 = 240;
    }
}

/* 0x800F3478 */
void Galgalfummi_JumpToSpot(Actor *self)
{
    GalgalfummiData *bossData = (GalgalfummiData *)&self->data;
    GalgalfummiMove *data = bossData->moveData;
    EntityPosition *landing;
    switch (self->phase) {
        case 0:
            self->animation = 7;
            self->spawn.settings.spawnSetting4 = 0;
            self->phase++;
            break;
        case 1:
            if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                PlaySoundAt(SOUND_GALGALFUMMI_JUMP, &self->position.coordinates);
                Galgalfummi_SpawnDustPuffCluster(self);
                landing = &g_galgalfummiJumpSpots[(signed char)data->nextSpot];
                self->velocity.x = 0;
                self->velocity.y = CalcArcSpeedY(&self->position.coordinates, landing, 1024, 48, -1);
                self->velocity.z = -1024;
                self->acceleration.x = 0;
                self->acceleration.y = 48;
                self->acceleration.z = 0;
                self->animation = 8;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                bossData->statusData.status &= ~GALGALFUMMI_ON_FLOOR;
            }
            break;
        case 2:
            if (self->velocity.y > 0) {
                self->animation = 9;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
            }
            break;
        case 3:
            landing = &g_galgalfummiJumpSpots[(signed char)data->nextSpot];
            if (self->position.components.y.parts.units >= landing->y.parts.units) {
                PlaySoundAt(SOUND_GALGALFUMMI_LAND, &self->position.coordinates);
                Galgalfummi_SpawnDustPuffCluster(self);
                self->position.components.x.value = landing->x.value;
                self->position.components.y.value = landing->y.value;
                self->position.components.z.value = landing->z.value;
                *(uint32_t *)&self->velocity = 0;
                *(uint32_t *)&self->velocity.z = 0;
                *(uint32_t *)&self->acceleration = 0;
                *(uint32_t *)&self->acceleration.z = 0;
                self->animation = 10;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                bossData->statusData.status |= GALGALFUMMI_ON_FLOOR;
                StartCameraShakeAt(4096, 512, 256, 4096, &self->position.coordinates);
            }
            break;
        case 4:
            if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                self->animation = 0;
                self->spawn.settings.spawnSetting4 = 0;
                self->step = 0;
                self->phase = 0;
                bossData->timer = 30;
                data->spot = data->nextSpot;
                bossData->statusData.status =
                    (bossData->statusData.status | GALGALFUMMI_JUST_LANDED) & ~GALGALFUMMI_HURT;
            }
            break;
    }
}

/* 0x800F562C */
void Galgalfummi_DropAndShakeCamera(Actor *self)
{
    EventScene *scene = &g_eventScene;
    GalgalfummiDroppingData *data = (GalgalfummiDroppingData *)&self->data;
    *(WorldPoint *)&self->previousPosition = *(WorldPoint *)&self->position;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    switch (self->step) {
        case 0:
            self->velocity.y += 48;
            if (self->position.components.y.parts.units >= data->floorHeight) {
                StartCameraShake(CAMERA_SHAKE_IF_STRONGER, 4096, 128);
                StartVibration(0, 0x10210bd);
                self->position.components.y.parts.units = data->floorHeight;
                self->velocity.y = 0;
                self->airborne = 0;
                self->animation = 10;
                data->shakeTime = 48;
                self->step++;
            }
            break;
        case 1:
            if (--data->shakeTime == 0) {
                StartVibration(0, VIBRATION_STOP);
                self->step++;
            }
            break;
        case 2:
            if (scene->cue == 6) {
                self->animation = 30;
                self->step++;
            }
            break;
        case 3:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step++;
            }
            break;
        case 4:
            break;
    }
    self->velocity.x += self->acceleration.x;
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, self->velocity.x, self->velocity.y,
                          self->velocity.z);
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, (signed char)self->spawn.settings.spawnSetting4);
        return;
    }
    StepPrimaryAnimation(self);
}

/* 0x800F2360 */
void UpdateGalgalfummi(Actor *self)
{
    g_galgalfummiStates[self->state](self);
    AddShadow((struct EntityBody *)self, 256, 256, 0);
}

/* 0x800F29E0 */
void Galgalfummi_SetDefeatedFlagAndRemove(Actor *self)
{
    if (self->statsRow == 0) {
        SetGameFlag(FLAG_GALGALFUMMI_DEFEATED);
    }
    RemoveActor(self);
}

/* 0x800F3AC4 */
void Galgalfummi_SpitObjects(Actor *self)
{
    GalgalfummiData *data = (GalgalfummiData *)&self->data;
    switch (self->phase) {
        case 0:
            data->statusData.status |= GALGALFUMMI_FOLLOW_UP_NEXT;
            self->animation = 1;
            self->spawn.settings.spawnSetting4 = 0;
            self->phase++;
            break;
        case 1:
            if (self->animationFrame == 16) {
                PlaySoundAt(SOUND_GALGALFUMMI_OPEN_MOUTH, &self->position.coordinates);
            }
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) == 0)
                break;
            self->animation = 3;
            self->spawn.settings.spawnSetting4 = 0;
            self->phase++;
            data->timer = 90;
            data->statusData.status |= GALGALFUMMI_FRONT_EXPOSED;
            break;
        case 2:
            if ((int)data->timer % 6 == 0) {
                Galgalfummi_LaunchStageObjectFromPart(self);
            }
            data->timer--;
            if (data->timer == 0) {
                self->animation = 2;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
            }
            break;
        case 3:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) == 0)
                break;
            self->animation = 0;
            self->spawn.settings.spawnSetting4 = 0;
            self->step = 0;
            self->phase = 0;
            data->timer = 30;
            data->statusData.status &= ~GALGALFUMMI_FRONT_EXPOSED;
    }
    if ((data->statusData.status & GALGALFUMMI_HURT) != 0) {
        data->statusData.status &= ~GALGALFUMMI_MOVE_PLANS;
        self->step = 9;
        self->phase = 0;
    }
    if ((self->statsRow != 0) && ((data->statusData.status & GALGALFUMMI_DEFEATED) != 0)) {
        self->step = 10;
        self->phase = 0;
    }
}

/* 0x800F3E48 */
void Galgalfummi_TongueAttack(Actor *self)
{
    GalgalfummiData *bossData = GALGALFUMMI_DATA(self);
    GalgalfummiMove *data;
    data = bossData->moveData;
    switch (self->phase) {
        case 0:
            PlaySoundAt(SOUND_GALGALFUMMI_OPEN_MOUTH, &self->position.coordinates);
            self->animation = 4;
            self->spawn.settings.spawnSetting4 = 0;
            self->phase++;
            bossData->statusData.status |= GALGALFUMMI_FRONT_EXPOSED;
            bossData->timer = 20;
            data->lastPlayerSpot = data->playerSpot;
            return;
        case 1:
            bossData->timer--;
            if (bossData->timer == 0) {
                PlaySoundAt(SOUND_GALGALFUMMI_TONGUE, &self->position.coordinates);
                self->animation = 6;
                self->spawn.settings.spawnSetting4 = 0;
                Galgalfummi_SpawnTongue(self);
                self->phase++;
                return;
            }
            if ((bossData->statusData.status & GALGALFUMMI_HURT) != 0) {
                bossData->statusData.status &= ~GALGALFUMMI_MOVE_PLANS;
                self->step = 9;
                self->phase = 0;
            }
            break;
        case 2:
            if (*(signed char *)&bossData->spawnedModel->object.spawn.settings.spawnSetting3 == 1) {
                RemoveModel(bossData->spawnedModel);
                self->animation = 2;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                bossData->statusData.status &= ~(GALGALFUMMI_FRONT_EXPOSED | GALGALFUMMI_HOLDING_ENTITY);
                return;
            }
            break;
        case 3:
            if (self->statsRow != 0 && (bossData->statusData.status & GALGALFUMMI_DEFEATED) != 0) {
                self->step = 10;
                self->phase = 0;
            }
            if ((bossData->statusData.status & GALGALFUMMI_HURT) != 0) {
                bossData->statusData.status &= ~GALGALFUMMI_MOVE_PLANS;
                self->step = 9;
                self->phase = 0;
                break;
            }
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                bossData->stepCount--;
                if (data->lastPlayerSpot != data->playerSpot || bossData->stepCount == 0) {
                    self->animation = 0;
                    self->spawn.settings.spawnSetting4 = 0;
                    self->step = 0;
                    self->phase = 0;
                    bossData->timer = 1;
                } else {
                    self->phase = 0;
                }
            }
            break;
    }
}

/* 0x800F4068 */
void Galgalfummi_TongueGrabToHeal(Actor *self)
{
    GalgalfummiMove *data;
    GalgalfummiData *bossData = GALGALFUMMI_DATA(self);
    data = bossData->moveData;
    switch (self->phase) {
        case 0:
            PlaySoundAt(SOUND_GALGALFUMMI_OPEN_MOUTH, &self->position.coordinates);
            self->animation = 4;
            self->spawn.settings.spawnSetting4 = 0;
            self->phase++;
            bossData->timer = 20;
            bossData->statusData.status |= GALGALFUMMI_FRONT_EXPOSED;
            data->lastPlayerSpot = data->playerSpot;
            return;
        case 1:
            bossData->timer--;
            if (bossData->timer == 0) {
                PlaySoundAt(SOUND_GALGALFUMMI_TONGUE, &self->position.coordinates);
                self->animation = 6;
                self->spawn.settings.spawnSetting4 = 0;
                Galgalfummi_SpawnTongue(self);
                self->phase++;
                return;
            }
            if ((bossData->statusData.status & GALGALFUMMI_HURT) != 0) {
                bossData->statusData.status &= ~GALGALFUMMI_MOVE_PLANS;
                self->step = 9;
                self->phase = 0;
                return;
            }
            break;
        case 2:
            if (*(signed char *)&bossData->spawnedModel->object.spawn.settings.spawnSetting3 == 1) {
                RemoveModel(bossData->spawnedModel);
                self->animation = 2;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                bossData->statusData.status &=
                    ~(GALGALFUMMI_MOVE_PLANS | GALGALFUMMI_FRONT_EXPOSED | GALGALFUMMI_HOLDING_ENTITY);
                bossData->spawner->spawn.settings.spawnSetting &= ~GALGALFUMMI_ARENA_BALFURA_AT_CENTER;
                return;
            }
            break;
        case 3:
            if ((self->statsRow != 0) && ((bossData->statusData.status & GALGALFUMMI_DEFEATED) != 0)) {
                self->step = 10;
                self->phase = 0;
            }
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            if (*(signed char *)&bossData->linkedEntity->spawn.settings.spawnSetting3 == 0) {
                self->animation = 0;
                self->spawn.settings.spawnSetting4 = 0;
                self->step = 0;
                self->phase = 0;
                bossData->timer = 1;
            } else {
                self->life += *(short *)&self->maxLife >> 3;
                self->animation = 5;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                bossData->stepCount = 5;
            }
            if ((bossData->statusData.status & GALGALFUMMI_HURT) != 0) {
                bossData->statusData.status &= ~GALGALFUMMI_MOVE_PLANS;
                self->step = 9;
                self->phase = 0;
                return;
            }
            break;
        case 4:
            if ((bossData->statusData.status & GALGALFUMMI_HURT) != 0) {
                bossData->statusData.status &= ~GALGALFUMMI_MOVE_PLANS;
                self->step = 9;
                self->phase = 0;
                return;
            }
            if (((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) && --bossData->stepCount == 0) {
                self->animation = 0;
                self->spawn.settings.spawnSetting4 = 0;
                self->step = 0;
                self->phase = 0;
                bossData->timer = 1;
            }
    }
}

/* 0x800F2A20 */
void Galgalfummi_ChooseNextMove(Actor *self)
{
    GalgalfummiMove *data;
    GalgalfummiData *bossData = GALGALFUMMI_DATA(self);
    uint8_t arenaFlags;
    int turn;
    data = bossData->moveData;
    if (bossData->statusData.status & GALGALFUMMI_HURT) {
        bossData->statusData.status &= ~GALGALFUMMI_MOVE_PLANS;
        self->step = 9;
        self->phase = 0;
        return;
    }
    --bossData->timer;
    if (bossData->timer != 0)
        return;
    /* The original has a loop here that runs once. */
    for (;;) {
        if (bossData->statusData.status & GALGALFUMMI_HEALING) {
            arenaFlags = bossData->spawner->spawn.settings.spawnSetting;
            if (!(arenaFlags & GALGALFUMMI_ARENA_BALFURA_PRESENT)) {
                bossData->spawner->spawn.settings.spawnSetting = arenaFlags & ~GALGALFUMMI_ARENA_BALFURA_AT_CENTER;
                bossData->statusData.status &= ~(GALGALFUMMI_HEAL_REQUESTED | GALGALFUMMI_HEALING);
            } else {
                self->step = 8;
                self->phase = 0;
                return;
            }
        }
        if (bossData->statusData.status & GALGALFUMMI_HEAL_REQUESTED) {
            arenaFlags = bossData->spawner->spawn.settings.spawnSetting;
            if (arenaFlags & GALGALFUMMI_ARENA_BALFURA_PRESENT) {
                bossData->statusData.status |= GALGALFUMMI_HEALING;
                data->nextSpot = 3 - data->spot;
                data->spotHeading = g_galgalfummiSpotHeadings[data->spot][data->nextSpot];
                turn = ShortestAngleDelta12(self->rotation.heading, data->spotHeading);
                if (turn > 0) {
                    self->step = 1;
                } else if (turn < 0) {
                    self->step = 2;
                } else {
                    bossData->timer = 1;
                }
                self->phase = 0;
                return;
            }
            bossData->spawner->spawn.settings.spawnSetting = arenaFlags & ~GALGALFUMMI_ARENA_BALFURA_AT_CENTER;
            bossData->statusData.status &= ~GALGALFUMMI_HEAL_REQUESTED;
        }
        if (bossData->statusData.status & GALGALFUMMI_ATTACK_FROM_SPOT) {
            bossData->statusData.status &= ~GALGALFUMMI_ATTACK_FROM_SPOT;
            if (data->spot + data->playerSpot == 3) {
                self->step = 5;
            } else if (data->playerSpot == -1 || self->rotation.heading % 1024 != 0 ||
                       !(bossData->statusData.status & GALGALFUMMI_FOLLOW_UP_NEXT)) {
                self->step = 5;
            } else {
                bossData->statusData.status &= ~(GALGALFUMMI_FOLLOW_UP_NEXT | GALGALFUMMI_SHORT_TONGUE);
                bossData->stepCount = 3;
                self->step = 7;
            }
            self->phase = 0;
            return;
        }
        if (data->spot == data->playerSpot) {
            bossData->statusData.status &= ~GALGALFUMMI_JUST_LANDED;
            if (bossData->statusData.status & GALGALFUMMI_FOLLOW_UP_NEXT) {
                bossData->statusData.status &= ~GALGALFUMMI_FOLLOW_UP_NEXT;
                self->step = 6;
                self->phase = 0;
                return;
            } else {
                data->spotHeading = (bossData->headingToTarget + 256) & 0xfe00;
                if (data->spotHeading >= 2048)
                    data->spotHeading -= 4096;
                turn = ShortestAngleDelta12(self->rotation.heading, data->spotHeading);
                if (turn > 0) {
                    self->step = 1;
                } else if (turn < 0) {
                    self->step = 2;
                } else {
                    bossData->stepCount = 1;
                    bossData->statusData.status |= GALGALFUMMI_FOLLOW_UP_NEXT | GALGALFUMMI_SHORT_TONGUE;
                    self->step = 7;
                }
            }
            self->phase = 0;
            return;
        }
        if (data->playerSpot == -1) {
            data->spotHeading = (bossData->headingToTarget + 256) & 0xfe00;
            if (data->spotHeading >= 2048)
                data->spotHeading -= 4096;
            turn = ShortestAngleDelta12(self->rotation.heading, data->spotHeading);
            if (turn > 0) {
                self->step = 1;
            } else if (turn < 0) {
                self->step = 2;
            } else {
                bossData->timer = 1;
            }
            self->phase = 0;
            return;
        }
        data->nextSpot = data->playerSpot;
        data->spotHeading = g_galgalfummiSpotHeadings[data->spot][data->nextSpot];
        turn = ShortestAngleDelta12(self->rotation.heading, data->spotHeading);
        if (turn > 0) {
            self->step = 1;
        } else if (turn < 0) {
            self->step = 2;
        } else {
            if (data->spot + data->playerSpot == 3) {
                if (NEXT_RANDOM2() & 1) {
                    self->step = 4;
                    bossData->statusData.status |= GALGALFUMMI_HIGH_JUMP;
                } else {
                    self->step = 3;
                }
            } else {
                if (NEXT_RANDOM2() & 1) {
                    if (NEXT_RANDOM2() & 2) {
                        self->step = 4;
                    } else {
                        self->step = 3;
                    }
                } else {
                    bossData->statusData.status |= GALGALFUMMI_ATTACK_FROM_SPOT;
                    bossData->timer = 1;
                }
            }
        }
        self->phase = 0;
        return;
    }
}

/* 0x800F2E20 */
void Galgalfummi_TurnHeadingUp(Actor *self)
{
    GalgalfummiMove *data;
    uint32_t status;
    GalgalfummiData *bossData = (GalgalfummiData *)&self->data;
    data = bossData->moveData;
    switch (self->phase) {
        case 0:
            self->animation = 19;
            self->spawn.settings.spawnSetting4 = 0;
            self->phase++;
            data->jumpHeading = self->rotation.heading;
            bossData->stepCount = 0;
            break;
        case 1:
            self->rotation.heading = (bossData->stepCount << 9) / 18 + data->jumpHeading;
            bossData->stepCount++;
            if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                PlaySoundAt(SOUND_GALGALFUMMI_TURN, &self->position.coordinates);
                self->animation = 16;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                data->jumpHeading += 512;
                bossData->stepCount = 0;
            }
            break;
        case 2:
            self->rotation.heading = data->jumpHeading;
            if (bossData->statusData.status & GALGALFUMMI_HURT) {
                bossData->statusData.status &= ~GALGALFUMMI_MOVE_PLANS;
                self->step = 9;
                self->phase = 0;
            } else if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                PlaySoundAt(SOUND_GALGALFUMMI_TURN, &self->position.coordinates);
                if (data->spotHeading == data->jumpHeading) {
                    self->animation = 18;
                    self->spawn.settings.spawnSetting4 = 0;
                    self->phase = 5;
                } else {
                    self->animation = 17;
                    self->spawn.settings.spawnSetting4 = 0;
                    self->phase++;
                }
            }
            break;
        case 3:
            self->rotation.heading = (bossData->stepCount << 9) / 18 + data->jumpHeading;
            bossData->stepCount++;
            if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                PlaySoundAt(SOUND_GALGALFUMMI_TURN, &self->position.coordinates);
                self->animation = 14;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                data->jumpHeading += 512;
                bossData->stepCount = 0;
            }
            break;
        case 4:
            self->rotation.heading = data->jumpHeading;
            if (bossData->statusData.status & GALGALFUMMI_HURT) {
                bossData->statusData.status &= ~GALGALFUMMI_MOVE_PLANS;
                self->step = 9;
                self->phase = 0;
            } else if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                PlaySoundAt(SOUND_GALGALFUMMI_TURN, &self->position.coordinates);
                if (data->spotHeading == data->jumpHeading) {
                    self->animation = 18;
                    self->spawn.settings.spawnSetting4 = 0;
                    self->phase = 5;
                } else {
                    self->animation = 15;
                    self->spawn.settings.spawnSetting4 = 0;
                    self->phase = 1;
                }
            }
            break;
        case 5:
            status = bossData->statusData.status;
            if (status & GALGALFUMMI_HURT) {
                bossData->statusData.status = status & ~GALGALFUMMI_MOVE_PLANS;
                self->step = 9;
                self->phase = 0;
            } else if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                if (data->spot != data->playerSpot && (status & GALGALFUMMI_JUST_LANDED)) {
                    bossData->statusData.status = (status & ~GALGALFUMMI_JUST_LANDED) | GALGALFUMMI_ATTACK_FROM_SPOT;
                }
                self->animation = 0;
                self->spawn.settings.spawnSetting4 = 0;
                self->step = 0;
                self->phase = 0;
                bossData->timer = 1;
            }
            break;
    }
    if (data->jumpHeading >= 2048) {
        data->jumpHeading -= 4096;
    }
    if (data->jumpHeading < -2048) {
        data->jumpHeading += 4096;
    }
}

/* 0x800F314C */
void Galgalfummi_TurnHeadingDown(Actor *self)
{
    GalgalfummiMove *data;
    uint32_t status;
    GalgalfummiData *bossData = (GalgalfummiData *)&self->data;
    data = bossData->moveData;
    switch (self->phase) {
        case 0:
            self->animation = 13;
            self->spawn.settings.spawnSetting4 = 0;
            self->phase++;
            data->jumpHeading = self->rotation.heading;
            bossData->stepCount = 0;
            break;
        case 1:
            self->rotation.heading = data->jumpHeading - (bossData->stepCount << 9) / 18;
            bossData->stepCount++;
            if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                PlaySoundAt(SOUND_GALGALFUMMI_TURN, &self->position.coordinates);
                self->animation = 14;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                data->jumpHeading -= 512;
                bossData->stepCount = 0;
            }
            break;
        case 2:
            self->rotation.heading = data->jumpHeading;
            if (bossData->statusData.status & GALGALFUMMI_HURT) {
                bossData->statusData.status &= ~GALGALFUMMI_MOVE_PLANS;
                self->step = 9;
                self->phase = 0;
            } else if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                PlaySoundAt(SOUND_GALGALFUMMI_TURN, &self->position.coordinates);
                if (data->spotHeading == data->jumpHeading) {
                    self->animation = 18;
                    self->spawn.settings.spawnSetting4 = 0;
                    self->phase = 5;
                } else {
                    self->animation = 15;
                    self->spawn.settings.spawnSetting4 = 0;
                    self->phase++;
                }
            }
            break;
        case 3:
            self->rotation.heading = data->jumpHeading - (bossData->stepCount << 9) / 18;
            bossData->stepCount++;
            if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                PlaySoundAt(SOUND_GALGALFUMMI_TURN, &self->position.coordinates);
                self->animation = 16;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                data->jumpHeading -= 512;
                bossData->stepCount = 0;
            }
            break;
        case 4:
            self->rotation.heading = data->jumpHeading;
            if (bossData->statusData.status & GALGALFUMMI_HURT) {
                bossData->statusData.status &= ~GALGALFUMMI_MOVE_PLANS;
                self->step = 9;
                self->phase = 0;
            } else if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                PlaySoundAt(SOUND_GALGALFUMMI_TURN, &self->position.coordinates);
                if (data->spotHeading == data->jumpHeading) {
                    self->animation = 18;
                    self->spawn.settings.spawnSetting4 = 0;
                    self->phase = 5;
                } else {
                    self->animation = 17;
                    self->spawn.settings.spawnSetting4 = 0;
                    self->phase = 1;
                }
            }
            break;
        case 5:
            status = bossData->statusData.status;
            if (status & GALGALFUMMI_HURT) {
                bossData->statusData.status = status & ~GALGALFUMMI_MOVE_PLANS;
                self->step = 9;
                self->phase = 0;
            } else if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                if (data->spot != data->playerSpot && (status & GALGALFUMMI_JUST_LANDED)) {
                    bossData->statusData.status = (status & ~GALGALFUMMI_JUST_LANDED) | GALGALFUMMI_ATTACK_FROM_SPOT;
                }
                self->animation = 0;
                self->spawn.settings.spawnSetting4 = 0;
                self->step = 0;
                self->phase = 0;
                bossData->timer = 1;
            }
            break;
    }
    if (data->jumpHeading >= 2048) {
        data->jumpHeading -= 4096;
    }
    if (data->jumpHeading < -2048) {
        data->jumpHeading += 4096;
    }
}

/* 0x800F49A0 */
void Galgalfummi_SpawnTongue(Actor *self)
{
    /* The tongue's own data takes the place of the model's matrix and begins with its owner. */
    GalgalfummiData *bossData = GALGALFUMMI_DATA(self);
    GalgalfummiMove *data;
    GalgalfummiTongueModel *tongue;
    uint32_t status;
    data = bossData->moveData;
    tongue = CreateStageModel();
    bossData->spawnedModel = tongue;
    if (tongue != 0) {
        tongue->object.flags = 1;
        bossData->spawnedModel->object.type = 0x2c;
        bossData->spawnedModel->object.variant = 0;
        bossData->spawnedModel->object.spawnFlags |= 6;
        bossData->spawnedModel->object.spawn.spawnSettings = 0;
        *(uint32_t *)&bossData->spawnedModel->object.state = 0;
        bossData->spawnedModel->work.tongueHead.owner = (EntityBody *)bossData->linkedEntity;
        status = bossData->statusData.status;
        if ((status & GALGALFUMMI_HEALING) != 0) {
            bossData->spawnedModel->object.spawn.settings.spawnSetting = 2;
            bossData->spawnedModel->object.life = 0;
        } else if ((status & GALGALFUMMI_SHORT_TONGUE) != 0) {
            bossData->spawnedModel->object.spawn.settings.spawnSetting = 1;
            bossData->spawnedModel->object.life = 128;
        } else if (data->spot == 3 || data->playerSpot == 0) {
            bossData->spawnedModel->object.life = 96;
        } else {
            bossData->spawnedModel->object.life = -96;
        }
        bossData->statusData.status |= GALGALFUMMI_HOLDING_ENTITY;
    }
}

/* 0x800F4C7C */
void Galgalfummi_SpawnExplosionRandomly(Actor *self)
{
    ShortVector point;
    Model *puff;
    uint32_t randomX, randomY, randomZ;
    randomX = NEXT_RANDOM2();
    point.x = self->position.components.x.parts.units - (randomX & 0x7f) + 64;
    randomY = NEXT_RANDOM_SEED2(randomX);
    g_randomSeed = randomY;
    point.y = self->position.components.y.parts.units - ((randomY & 0x7f00) >> 8) - 128;
    randomZ = NEXT_RANDOM_SEED2(randomY);
    g_randomSeed = randomZ;
    point.z = self->position.components.z.parts.units - ((randomZ >> 16) & 0x7f) + 64;
    puff = CreateCommonModel();
    if (puff != 0) {
        puff->flags = 1;
        puff->type = 7;
        puff->variant = 0;
        puff->spawnFlags |= 2;
        puff->position.components.x.parts.units = point.x;
        puff->position.components.y.parts.units = point.y;
        puff->position.components.z.parts.units = point.z;
        puff->spawn.values.spawnValue = 128;
        puff->spawn.values.spawnValue2 = 0;
    }
}

/* 0x800F4D88 */
void Galgalfummi_SpawnExplosion(Actor *self)
{
    ShortVector point;
    Model *puff;
    point.x = self->position.components.x.parts.units;
    point.y = self->position.components.y.parts.units - 192;
    point.z = self->position.components.z.parts.units;
    puff = CreateCommonModel();
    if (puff != 0) {
        puff->flags = 1;
        puff->type = 7;
        puff->variant = 0;
        puff->spawnFlags |= 2;
        puff->position.components.x.parts.units = point.x;
        puff->position.components.y.parts.units = point.y;
        puff->position.components.z.parts.units = point.z;
        puff->spawn.values.spawnValue = 512;
        puff->spawn.values.spawnValue2 = 0;
    }
}

/* 0x800F4AD0 */
void Galgalfummi_AttachLinkedEntityToPart(Actor *self)
{
    short linkedHeading;
    uint32_t pitch;
    uint32_t heading;
    struct {
        PaddedShortVector toPoint;
        PaddedShortVector fromPoint;
    } points;
    GalgalfummiData *bossData = GALGALFUMMI_DATA(self);

    points.fromPoint.x = 0;
    points.fromPoint.y = 40;
    points.fromPoint.z = -96;
    TransformPointByModelPart(self, 0, &points.fromPoint, &points.toPoint);
    bossData->spawnedModel->object.position.components.x.parts.units = points.toPoint.x;
    bossData->spawnedModel->object.position.components.y.parts.units = (uint16_t)points.toPoint.y;
    bossData->spawnedModel->object.position.components.z.parts.units = (uint16_t)points.toPoint.z;
    bossData->spawnedModel->object.rotation.pitch = (short)g_poseParts[0].pitch + self->rotation.pitch + 256;
    bossData->spawnedModel->object.rotation.heading = g_poseParts[0].heading + self->rotation.heading;
    bossData->spawnedModel->object.rotation.roll = (uint16_t)g_poseParts[0].roll;
    if ((bossData->statusData.status & GALGALFUMMI_HEALING) == 0) {
        bossData->spawnedModel->aim.pitch = bossData->pitchToTarget;
        bossData->spawnedModel->aim.heading = bossData->headingToTarget;
        return;
    }
    points.toPoint.x = self->position.components.x.parts.units;
    points.toPoint.y = self->position.components.y.parts.units;
    points.toPoint.z = self->position.components.z.parts.units;
    points.fromPoint.x = bossData->linkedEntity->position.components.x.parts.units;
    points.fromPoint.y = (uint16_t)bossData->linkedEntity->position.components.y.parts.units;
    points.fromPoint.z = (uint16_t)bossData->linkedEntity->position.components.z.parts.units;
    pitch = GetPitchToShort(&points.fromPoint.x, &points.toPoint.x);
    bossData->spawnedModel->aim.pitch = ANGLE_180 - (short)pitch;
    heading = GetHeadingToShort(&points.fromPoint.x, &points.toPoint.x);
    bossData->spawnedModel->aim.heading = (short)heading;
    linkedHeading = bossData->spawnedModel->aim.heading;
    if (ANGLE_180 <= linkedHeading) {
        bossData->spawnedModel->aim.heading = linkedHeading - ANGLE_360;
    }
}

/* 0x800F23B8 */
void Galgalfummi_Init(Actor *self)
{
    GalgalfummiPartGroup *parts;
    GalgalfummiMove *data;
    GalgalfummiData *bossData;
    HitRecord *hitData;
    const EntityStats *statsTable;
    const EntityStats *stats;
    int life;
    if (AttachEntityModelVariant(self, &self->statsRow) == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_DRAWN_OFF_SCREEN;
    ZeroWordRange(&self->velocity, &self->entityCollision);
    parts = GetModelPartGroup(self, 2);
    hitData = parts->hits;
    bossData = GALGALFUMMI_DATA(self);
    bossData->moveData = &parts->move;
    bossData->hitData = hitData;
    data = bossData->moveData;
    ZeroWordRange(&bossData->statusData.status, &self->data.words[7]);
    ZeroWordRange(data, LAST_WORD(*data));
    ZeroWordRange(hitData, &hitData[1].x);
    bossData->timer = 60;
    bossData->statusData.status |= GALGALFUMMI_ON_FLOOR;
    data->spot = 2;
    data->nextSpot = 2;
    statsTable = g_entityStats[self->type];
    stats = &statsTable[self->statsRow];
    data->stats = stats;
    life = stats->life << 6;
    self->maxLife = life;
    self->life = life;
    ShowTopLifeGauge((struct EntityBody *)self, 1, 4, 0x203050);
    self->animation = 0;
    self->spawn.settings.spawnSetting4 = 0;
    self->spawn.settings.spawnSetting = 16;
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, *(signed char *)&self->spawn.settings.spawnSetting4);
    self->state = 1;
    self->step = 0;
}

/* 0x800F2514 */
void Galgalfummi_Fight(Actor *self)
{
    Player *player = &g_player;
    GalgalfummiData *data = GALGALFUMMI_DATA(self);
    EntityPosition target;
    EntityPosition position;
    short center[4];
    PaddedShortVector point;
    GalgalfummiMove *move;
    HitRecord *hit;
    HitRecord *hitData;
    PartPosition *partPosition;
    uint32_t attackKind;

    move = data->moveData;
    hitData = data->hitData;
    partPosition = GetModelPartPosition(self, 0);
    target.x.value = player->position.components.x.value;
    target.y.value = player->position.components.y.value - 0x800000;
    target.z.value = player->position.components.z.value;
    position.x.value = partPosition->x << 16;
    position.y.value = partPosition->y << 16;
    position.z.value = partPosition->z << 16;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = (signed char)self->spawn.settings.spawnSetting | 0x4200;
    if (target.y.parts.units >= -128) {
        move->playerSpot = -1;
    } else if (target.x.parts.units >= -1056 && target.x.parts.units <= 32) {
        if (target.z.parts.units >= -1568 && target.z.parts.units <= -480) {
            move->playerSpot = 0;
        } else if (target.z.parts.units >= 480 && target.z.parts.units <= 1568) {
            move->playerSpot = 1;
        } else {
            move->playerSpot = -1;
        }
    } else if (target.x.parts.units >= 992 && target.x.parts.units <= 2080) {
        if (target.z.parts.units >= -1568 && target.z.parts.units <= -480) {
            move->playerSpot = 2;
        } else if (target.z.parts.units >= 480 && target.z.parts.units <= 1568) {
            move->playerSpot = 3;
        } else {
            move->playerSpot = -1;
        }
    } else {
        move->playerSpot = -1;
    }
    if (self->life < ((int16_t)self->maxLife >> 1)) {
        data->spawner->spawn.settings.spawnSetting |= GALGALFUMMI_ARENA_BOSS_BELOW_HALF_LIFE;
    } else {
        data->spawner->spawn.settings.spawnSetting &= ~GALGALFUMMI_ARENA_BOSS_BELOW_HALF_LIFE;
    }
    if (data->spawner->spawn.settings.spawnSetting & GALGALFUMMI_ARENA_BALFURA_AT_CENTER) {
        data->statusData.status |= GALGALFUMMI_HEAL_REQUESTED;
    }
    data->headingToTarget = GetHeadingTo(&target, &position);
    data->pitchToTarget = ANGLE_180 - GetPitchTo(&target, &position);
    g_galgalfummiFightSteps[self->step](self);
    if (data->headingToTarget >= ANGLE_180) {
        data->headingToTarget -= ANGLE_360;
    }
    if (self->rotation.heading >= ANGLE_180) {
        self->rotation.heading -= ANGLE_360;
    }
    if (self->rotation.heading < -ANGLE_180) {
        self->rotation.heading += ANGLE_360;
    }
    self->velocity.x += self->acceleration.x;
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, self->velocity.x, self->velocity.y,
                          self->velocity.z);
    if (data->statusData.status & GALGALFUMMI_ON_FLOOR) {
        self->position.components.y.parts.units = GetEntityFloorHeight(self);
    }
    if (data->statusData.status & (GALGALFUMMI_FRONT_EXPOSED | GALGALFUMMI_BODY_EXPOSED)) {
        Galgalfummi_TakeDamage(self);
    }
    Galgalfummi_CheckDamage(self);
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrame(self, self->animation, (signed char)self->spawn.settings.spawnSetting4);
    } else {
        AdvancePrimaryAnimationFrame(self);
    }
    if (data->statusData.status & GALGALFUMMI_HOLDING_ENTITY) {
        Galgalfummi_AttachLinkedEntityToPart(self);
    }
    UpdateAnimationRootTransform(self);
    hitData[0].flags = 0;
    hitData[0].x = self->previousPosition.x.parts.units;
    hitData[0].z = self->previousPosition.z.parts.units;
    hitData[1].flags = 0;
    hitData[1].x = self->previousPosition.x.parts.units;
    hitData[1].z = self->previousPosition.z.parts.units;
    attackKind = (data->statusData.status & GALGALFUMMI_FRONT_EXPOSED) ? 0x20000 : 0x200000;
    point.x = 0;
    point.y = 32;
    point.z = -128;
    TransformPointByModelPart(self, 0, &point, center);
    AddHitSphere(center, hitData, self->index << 24 | 0x400028, attackKind | 0x10);
    if (data->statusData.status & GALGALFUMMI_BODY_EXPOSED) {
        attackKind = 0x20000;
        hit = hitData;
    } else {
        attackKind = 0x200000;
        hit = &hitData[1];
    }
    partPosition = GetModelPartPosition(self, 0);
    AddHitSphere(&partPosition->x, hit, self->index << 24 | (HIT_NO_LOCK_ON | 0x400040), attackKind | 8);
    if (self->statsRow == 0 && (data->statusData.status & GALGALFUMMI_DEFEATED)) {
        ENTITY_START_STATE(self, 2);
    }
}

/* 0x800F4ED8 */
void SpawnDustPuffAtRotatedOffset(Actor *self, uint8_t variant, int heading, short *relativePoint)
{
    Unit *unit;
    LongVector rotated;
    EntityRotation rotation;
    unit = CreateCommonUnit();
    if (unit != 0) {
        rotation.pitch = 0;
        rotation.heading = (short)heading;
        rotation.roll = 0;
        rotated = RotateVectorYXZ(&rotation, (int)relativePoint[0] << 4, (int)relativePoint[1] << 4,
                                  (int)relativePoint[2] << 4);
        unit->flags = 3;
        unit->type = 3;
        unit->variant = variant;
        unit->spawnFlags |= 2;
        unit->spawn.values.spawnValue = (uint16_t)heading;
        unit->position.x = (short)(rotated.x >> 16) + self->position.components.x.parts.units;
        unit->position.y = (uint16_t)GetEntityFloorHeight((EntityBody *)self);
        unit->position.z = (short)(rotated.z >> 16) + self->position.components.z.parts.units;
    }
}

/* 0x800F44D4 */
void Galgalfummi_ExplodeAndDie(Actor *self)
{
    GalgalfummiData *data = (GalgalfummiData *)&self->data;
    uint32_t random;
    switch (self->phase) {
        case 0:
            data->timer = 130;
            data->stepCount = 45;
            self->animation = 12;
            self->spawn.settings.spawnSetting4 = 0;
            self->phase++;
            break;
        case 1:
            data->stepCount--;
            if (data->stepCount == 0) {
                *(signed char *)&self->spawn.settings.spawnSetting += 1;
                if (*(signed char *)&self->spawn.settings.spawnSetting > 31) {
                    self->spawn.settings.spawnSetting = 31;
                }
                if (data->timer > 30) {
                    random = NEXT_RANDOM2();
                    data->stepCount = ((uint16_t)random & 7) + 6;
                } else {
                    data->stepCount = 4;
                }
                Galgalfummi_SpawnExplosionRandomly(self);
            }
            data->timer--;
            if (data->timer == 0) {
                Galgalfummi_SpawnExplosion(self);
                data->spawner->spawn.settings.spawnSetting |= GALGALFUMMI_ARENA_BOSS_DEFEATED;
                ENTITY_START_STATE(self, 2);
                return;
            }
            break;
    }
}

/* 0x800F47A0 */
void Galgalfummi_SpawnGasCloud(Actor *self)
{
    SceneObject *object;
    uint32_t seed;
    GalgalfummiData *data;
    data = (GalgalfummiData *)&self->data;
    object = CreateStageObject();
    if (object != 0) {
        object->flags = 1;
        object->type = 0xb;
        object->spawnFlags |= 2;
        object->variant = 0;
        object->position.components.x.parts.units = self->position.components.x.parts.units;
        object->position.components.y.parts.units = self->position.components.y.parts.units - 384;
        object->position.components.z.parts.units = self->position.components.z.parts.units;
        object->rotation.pitch = 256;
        seed = NEXT_RANDOM2();
        object->rotation.heading = data->headingToTarget + (seed & 0x1ff) - 256;
        object->rotation.roll = 0;
        object->spawn.spawnSettings = 0x20;
    }
}

/* 0x800F4864 */
void Galgalfummi_LaunchStageObjectFromPart(Actor *self)
{
    SceneObject *object;
    uint32_t random;
    uint32_t turnRandom;
    uint32_t pitchRandom;
    int turn;
    int pitch;
    int speed;
    PaddedShortVector spawnPoint;
    PaddedShortVector point;
    object = CreateStageObject();
    if (object != 0) {
        point.x = 0;
        point.y = 32;
        point.z = -128;
        TransformPointByModelPart(self, 0, &point, &spawnPoint);
        turnRandom = NEXT_RANDOM_SEED2(g_randomSeed);
        pitchRandom = NEXT_RANDOM_SEED2(turnRandom);
        random = NEXT_RANDOM_SEED2(pitchRandom);
        g_randomSeed = random;
        turn = (turnRandom & 0x1ff) * 2 - 512;
        speed = ((random & 0xff0) >> 4) + 128;
        pitch = ((pitchRandom & 0x7fc0) >> 6) - 384;
        object->spawnFlags |= 2;
        object->flags = 1;
        object->type = 0x12;
        object->variant = 0;
        object->position.components.x.parts.units = spawnPoint.x;
        object->position.components.y.parts.units = spawnPoint.y;
        object->position.components.z.parts.units = spawnPoint.z;
        object->rotation.pitch = pitch;
        object->rotation.heading = self->rotation.heading + turn;
        object->rotation.roll = 0;
        object->velocity.x = 0;
        object->velocity.y = 0;
        object->velocity.z = -speed;
        object->acceleration.x = 0;
        object->acceleration.y = 0;
        object->acceleration.z = 0;
        object->spawn.owner = 0;
    }
}

/* 0x800F5110 */
void Galgalfummi_AnimateAndSpawnModels(Actor *self)
{
    uint8_t shade;
    uint8_t *data = self->data.bytes;
    *(WorldPoint *)&self->previousPosition = *(WorldPoint *)&self->position;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    self->tint = self->phase | 0x4200;
    if (--((GalgalfummiExplodingData *)data)->puffTimer == 0) {
        shade = ++self->phase;
        if (shade > 31) {
            self->phase = 31;
        }
        if (((GalgalfummiExplodingData *)data)->burnTimeLeft > 30) {
            ((GalgalfummiExplodingData *)data)->puffTimer = (NEXT_RANDOM2() & 7) + 6;
        } else {
            ((GalgalfummiExplodingData *)data)->puffTimer = 4;
        }
        Galgalfummi_SpawnExplosionRandomly(self);
    }
    if (--((GalgalfummiExplodingData *)data)->burnTimeLeft == 2) {
        Galgalfummi_SpawnShockwave(self);
    }
    if (((GalgalfummiExplodingData *)data)->burnTimeLeft == 0) {
        Galgalfummi_SpawnLargeShockwave(self);
        self->state++;
    }
    self->velocity.x += self->acceleration.x;
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, self->velocity.x, self->velocity.y,
                          self->velocity.z);
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, (signed char)self->spawn.settings.spawnSetting4);
        return;
    }
    StepPrimaryAnimation(self);
}

/* 0x800F36B8 */
void Galgalfummi_SpinJumpAndSlam(Actor *self)
{
    GalgalfummiData *data = (GalgalfummiData *)&self->data;
    GalgalfummiMove *jump = data->moveData;
    int16_t jumpSpeed;
    EntityPosition *landing;
    switch (self->phase) {
        case 0:
            self->animation = 7;
            self->spawn.settings.spawnSetting4 = 0;
            self->phase++;
            break;
        case 1:
            if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                PlaySoundAt(SOUND_GALGALFUMMI_JUMP, &self->position.coordinates);
                Galgalfummi_SpawnDustPuffCluster(self);
                if ((data->statusData.status & GALGALFUMMI_HIGH_JUMP) == 0) {
                    jumpSpeed = 640;
                } else {
                    data->statusData.status &= ~GALGALFUMMI_HIGH_JUMP;
                    jumpSpeed = 1024;
                }
                landing = &g_galgalfummiJumpSpots[(signed char)jump->nextSpot];
                self->velocity.x = 0;
                self->velocity.y = CalcArcSpeedY(&self->position.coordinates, landing, jumpSpeed, 64, -1);
                self->velocity.z = -(jumpSpeed << 1);
                self->acceleration.x = 0;
                self->acceleration.y = 64;
                self->acceleration.z = 0;
                self->animation = 20;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                data->statusData.status &= ~GALGALFUMMI_ON_FLOOR;
            }
            break;
        case 2:
            if (self->velocity.y > 0) {
                self->velocity.z = 0;
                self->phase++;
                self->spawn.settings.spawnSetting4 = 0;
                jump->jumpHeading = self->rotation.heading;
            }
            break;
        case 3:
            self->rotation.heading -= 480;
            landing = &g_galgalfummiJumpSpots[(signed char)jump->nextSpot];
            if (self->position.components.y.parts.units >= landing->y.parts.units) {
                PlaySoundAt(SOUND_GALGALFUMMI_LAND, &self->position.coordinates);
                self->position.components.x.value = landing->x.value;
                self->position.components.y.value = landing->y.value;
                self->position.components.z.value = landing->z.value;
                *(uint32_t *)&self->velocity = 0;
                *(uint32_t *)&self->velocity.z = 0;
                *(uint32_t *)&self->acceleration = 0;
                *(uint32_t *)&self->acceleration.z = 0;
                self->rotation.heading = jump->jumpHeading;
                self->animation = 22;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                data->statusData.status |= GALGALFUMMI_ON_FLOOR;
                Galgalfummi_SpawnFloorExplosion(self);
                StartCameraShakeAt(4096, 512, 256, 4096, &self->position.coordinates);
            }
            break;
        case 4:
            if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                self->velocity.z = 80;
                self->animation = 28;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
            }
            break;
        case 5:
            if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                self->animation = 29;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                data->statusData.status |= GALGALFUMMI_BODY_EXPOSED;
            }
            break;
        case 6:
            if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                self->velocity.z = 0;
                self->animation = 26;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                data->timer = 8;
            }
            break;
        case 7:
            if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED)
                --data->timer;
            if (data->timer == 0) {
                self->velocity.z = -208;
                self->animation = 27;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                data->statusData.status &= ~GALGALFUMMI_BODY_EXPOSED;
            }
            break;
        case 8:
            if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                landing = &g_galgalfummiJumpSpots[(signed char)jump->nextSpot];
                self->position.components.x.value = landing->x.value;
                self->position.components.y.value = landing->y.value;
                self->position.components.z.value = landing->z.value;
                self->velocity.z = 0;
                self->animation = 0;
                self->spawn.settings.spawnSetting4 = 0;
                self->step = 0;
                self->phase = 0;
                data->timer = 30;
                jump->spot = jump->nextSpot;
                data->statusData.status = (data->statusData.status | GALGALFUMMI_JUST_LANDED) & ~GALGALFUMMI_HURT;
                if (self->statsRow != 0 && (data->statusData.status & GALGALFUMMI_DEFEATED)) {
                    self->step = 10;
                    self->phase = 0;
                }
            }
            break;
    }
}

/* 0x800F4628 */
void Galgalfummi_TakeDamage(Actor *self)
{
    uint32_t damage = 0;
    int died;
    GalgalfummiData *data = GALGALFUMMI_DATA(self);
    if ((**(uint32_t **)&data->hitData & 0x40000) != 0) {
        damage = **(uint32_t **)&data->hitData & 0xfff;
        self->tint = ENTITY_TINT_FLASH;
    }
    if (damage != 0) {
        died = AddEntityLife(self, -damage);
        if (died != 0) {
            data->statusData.status |= GALGALFUMMI_DEFEATED;
        }
    }
}

/* 0x800F4698 */
void Galgalfummi_CheckDamage(Actor *self)
{
    uint32_t hit;
    uint32_t damage = 0;
    int died;
    GalgalfummiData *data = GALGALFUMMI_DATA(self);
    hit = **(uint32_t **)&data->hitData | (*(uint32_t **)&data->hitData)[2];
    if ((hit & HIT_KNOCKDOWN) != 0) {
        data->statusData.status |= GALGALFUMMI_HURT;
        damage = hit & 0xfff;
        self->tint = ENTITY_TINT_FLASH;
    }
    if (damage != 0) {
        died = AddEntityLife(self, -damage);
        if (died != 0) {
            data->statusData.status |= GALGALFUMMI_DEFEATED;
        }
    }
}

/* 0x800F5544 */
void UpdateGalgalfummi_Variant1(Actor *self)
{
    g_galgalfummiVariant1States[self->state](self);
}

/* 0x800F5008 */
void UpdateGalgalfummi_Variant2(Actor *self)
{
    g_galgalfummiVariant2States[self->state](self);
}

/* 0x800F5820 */
void Galgalfummi_RemoveActorState(Actor *self)
{
    RemoveActor(self);
}

/* JP 0x800F430C; US 0x800F420C */
void Galgalfummi_FlinchAndRecover(Actor *self)
{
    GalgalfummiData *work = (GalgalfummiData *)&self->data;
    GalgalfummiMove *data;
    uint32_t newStatus;
    EntityPosition *landing;
    data = work->moveData;
    switch (self->phase) {
        case 0:
            self->velocity.z = 80;
            self->animation = 25;
            self->spawn.settings.spawnSetting4 = 0;
            self->phase++;
            work->statusData.status = (work->statusData.status | GALGALFUMMI_BODY_EXPOSED) & ~GALGALFUMMI_FRONT_EXPOSED;
            data->nextSpot = data->spot;
            return;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->velocity.z = 0;
                self->animation = 26;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                work->timer = 8;
                return;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                work->timer--;
            }
            if (work->timer == 0) {
                self->velocity.z = -208;
                self->animation = 27;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                work->statusData.status &= ~GALGALFUMMI_BODY_EXPOSED;
                return;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                landing = &g_galgalfummiJumpSpots[data->nextSpot];
                self->position.coordinates.x.value = landing->x.value;
                self->position.coordinates.y.value = landing->y.value;
                self->position.coordinates.z.value = landing->z.value;
                self->velocity.z = 0;
                self->animation = 0;
                self->spawn.settings.spawnSetting4 = 0;
                self->step = 0;
                self->phase = 0;
                newStatus = work->statusData.status;
                work->timer = 30;
                work->statusData.status = newStatus & ~GALGALFUMMI_HURT;
                if (self->statsRow != 0 && (newStatus & GALGALFUMMI_DEFEATED) != 0) {
                    self->step = 10;
                    self->phase = 0;
                }
            }
            break;
    }
}
