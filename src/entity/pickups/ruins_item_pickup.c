#include "angles.h"
#include "audio_state.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "dialogue_event.h"
#include "drill_bon.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_dispatch.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "handler_tables.h"
#include "hit_record.h"
#include "libgte.h"
#include "main_resource_updates.h"
#include "map_piece.h"
#include "message_functions.h"
#include "message_ids.h"
#include "model_part_transform_views.h"
#include "models_props.h"
#include "object_functions.h"
#include "player.h"
#include "player_record.h"
#include "player_views.h"
#include "scalar_types.h"
#include "sound_names.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "world_functions.h"

extern ModelFunc g_saulKadaRuinsKeyVariant2Steps[2];

extern ModelFunc g_flyingRuinsItemStates[];

extern ModelFunc g_ninoRuinsDoorKeyStates[];

extern ModelFunc g_saulKadaRuinsKeyVariant1States[];

extern ModelFunc g_saulKadaRuinsKeyVariant3States[];

extern void (*g_saulKadaRuinsKeyVariant2States[])(Model *self);

extern ModelFunc g_ruinsItemInHandStates[];

extern ModelFunc g_ruinsItemPickupStates[];

/* 0x800F7978 */
void SaulKadaRuinsKey_Variant2_AttachToParentPart(Model *self)
{
    ShortVector localPoint;
    RuinsKeyData *data = RUINS_KEY_DATA(self);
    ShortVector worldPoint;

    localPoint.x = 0;
    localPoint.y = 0;
    localPoint.z = -32;
    TransformPointByModelPart(data->holder, 3, &localPoint, &worldPoint);
    self->position.components.x.value = (uint32_t)(int32_t)worldPoint.x << 16;
    self->position.components.y.value = (uint32_t)(int32_t)worldPoint.y << 16;
    self->position.components.z.value = (uint32_t)(int32_t)worldPoint.z << 16;
    if (*(signed char *)&data->holder->spawn.settings.spawnSetting != 0) {
        self->step++;
    }
}

/* 0x800F04DC */
void RuinsItemInHand_FollowHand(Model *self)
{
    EntityRotation angles;
    LongVector rotated;
    Player *player = &g_player;

    if (self->variant == 0) {
        angles.pitch = player->rotation.pitch;
        angles.heading = player->rotation.heading;
        angles.roll = player->rotation.roll;
        rotated = RotateVectorYXZ(&angles, -512, -64, -256);
        self->position.components.x.value = ((uint32_t)player->partPositions[7].x << 16) + rotated.x;
        self->position.components.y.value = ((uint32_t)player->partPositions[7].y << 16) + rotated.y;
        self->position.components.z.value = ((uint32_t)player->partPositions[7].z << 16) + rotated.z;
        self->rotation.heading = player->rotation.heading + ANGLE_180;
        if (*(signed char *)&self->spawn.settings.spawnSetting == 0) {
            self->rotation.roll = ANGLE_315;
            return;
        }
        self->rotation.roll = 3328;
    }
}

/* 0x800F06BC */
void RuinsItemPickup_State0(Model *self)
{
    int attached;
    RuinsKeyData *data = RUINS_KEY_DATA(self);
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    self->state = 1;
    self->flags |= ENTITY_VISIBLE;
    self->step = 0;
    data->activity.collision.flags = 0;
    if (self->variant == 0) {
        self->extraCollisionShapeCount = 0;
        return;
    }
    self->extraCollisionShapes = g_doorKeyExtraCollisionShapes;
    self->extraCollisionShapeCount = 1;
}

void NinoRuinsDoorKey_Init(Model *self)
{
    int attached;
    RuinsKeyData *data = RUINS_KEY_DATA(self);
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    self->state = 1;
    self->flags |= ENTITY_VISIBLE;
    self->step = 0;
    data->activity.collision.flags = 0;
    if (self->variant == 0) {
        self->extraCollisionShapeCount = 0;
        return;
    }
    self->extraCollisionShapes = g_ninoRuinsADoorKeyExtraCollisionShapes;
    self->extraCollisionShapeCount = 1;
}

/* 0x800F0814 */
void NinoRuinsDoorKey_DrainRuins(Model *self)
{
    ClearGameFlag(FLAG_NINO_RUINS_B_FLOODED);
    SetGameFlag(FLAG_NINO_RUINS_C_DRAINED);
    SetGameFlag(FLAG_NINO_RUINS_D_DRAINED);
    RemoveModel(self);
}

/* 0x800F2568 */
void NinoRuinsCKeyPickup_InitCollectible(Model *self)
{
    int attached;
    RuinsKeyData *data = RUINS_KEY_DATA(self);
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    self->state = 1;
    self->flags |= ENTITY_VISIBLE;
    self->step = 0;
    data->activity.collision.flags = 0;
    self->scale.x = 128;
    self->scale.y = 128;
    self->scale.z = 128;
    self->extraCollisionShapeCount = 0;
}

/* 0x800FC454 */
void FlyingRuinsItem_FlyOff(Model *self)
{
    self->velocity.y += self->acceleration.y;
    self->rotation.heading = (self->rotation.heading + 256) & ANGLE_MASK;
    MovePositionAtHeading(&self->position.coordinates, 512, 0, self->velocity.y, self->velocity.z);
    if (self->position.components.x.parts.units <= 512)
        ++self->state;
}

/* 0x800F7A20 */
void SaulKadaRuinsKey_Variant2_FallAndBounce(Model *self)
{
    uint32_t collision;
    if (self->phase < 2) {
        MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
        self->velocity.y += self->acceleration.y;
        if (self->velocity.y > 0) {
            collision = MoveEntityWithMapCollision((struct EntityBody *)self);
            if (collision & (COLLISION_FLOOR | COLLISION_CEILING)) {
                self->velocity.y = -(self->velocity.y / 2);
                ++self->phase;
                return;
            }
        }
    } else {
        self->rotation.heading = (self->rotation.heading + 32) & ANGLE_MASK;
    }
}

/* 0x800F0730 */
void NinoRuinsDoorKey_WaitForPickup(Model *self)
{
    RecoveredShortVector3 position;
    RuinsKeyData *data = RUINS_KEY_DATA(self);
    if (IsPlayerExaminingEntity(self) != 0 && g_dialogueEvent.active == 0) {
        BeginDialogueWithEntity((EntityBody *)self, 0x20022, 1, MESSAGE_NINO_RUINS_A_GOT_ITEM);
        SetGameFlag(*(uint16_t *)&self->spawn.values.spawnValue2);
        ENTITY_START_STATE(self, 2);
    }
    if (*(signed char *)&self->spawn.settings.spawnSetting != 0)
        self->rotation.heading += 32;
    data->activity.collision.x = self->previousPosition.x.parts.units;
    data->activity.collision.z = self->previousPosition.z.parts.units;
    data->activity.collision.flags = 0;
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    AddHitSphere(&position.x, &data->activity.collision, ((uint32_t)self->index << 24) | 0x600019, HIT_ATTACK);
}

/* 0x800E9744 */
void UpdateBobbingRuinsItem(Model *self)
{
    if (self->state == 0) {
        uint8_t phase;
        uint32_t restHeight;
        if (AttachEntityModelVariant(self, &self->variant) == 0) {
            RemoveModel(self);
            return;
        }
        phase = self->spawn.settings.spawnSetting;
        restHeight = self->position.components.y.value;
        self->collisionShape = &g_bobbingRuinsItemCollisionShape;
        self->airborne = 1;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->acceleration.z = 0;
        self->acceleration.y = 0;
        self->acceleration.x = 0;
        ENTITY_START_STATE(self, 1);
        self->step = phase;
        self->spawn.spawnSettings = restHeight;
    }
    self->rotation.heading = (uint16_t)((self->step << 5) & ANGLE_MASK);
    self->position.components.y.value =
        self->spawn.spawnSettings + (uint32_t)rcossin_tbl[(uint32_t)self->step * 32] * 512;
    ++self->step;
}

/* 0x800FC3EC */
void FlyingRuinsItem_Init(Model *self)
{
    uint8_t state;
    if (AttachEntityModelDefault(self) == 0) {
        RemoveModel(self);
        return;
    }
    state = self->state;
    self->velocity.y = -768;
    self->velocity.z = -320;
    self->velocity.x = 0;
    self->acceleration.x = 0;
    self->acceleration.y = 40;
    self->acceleration.z = 0;
    self->state = state + 1;
}

/* 0x800F25D4 */
void NinoRuinsCKeyPickup_CollectOnTouch(Model *self)
{
    RecoveredShortVector3 position;
    RuinsKeyData *data = RUINS_KEY_DATA(self);
    if ((data->activity.collision.flags & HIT_TOUCH) != 0) {
        BeginDialogueWithEntity((EntityBody *)self, 0x20000, 1, MESSAGE_NINO_RUINS_C_GOT_ITEM);
        SetGameFlag(*(uint16_t *)&self->spawn.values.spawnValue2);
        RemoveModelState(self);
        return;
    }
    if (*(signed char *)&self->spawn.settings.spawnSetting != 0)
        self->rotation.heading += 32;
    data->activity.collision.x = self->previousPosition.x.parts.units;
    data->activity.collision.z = self->previousPosition.z.parts.units;
    data->activity.collision.flags = 0;
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    AddHitSphere(&position.x, &data->activity.collision, ((uint32_t)self->index << 24) | 0x600019, HIT_ATTACK);
}

/* 0x800ED200 */
void UpdateMotherZoneKey(Model *self)
{
    RuinsKeyData *data = RUINS_KEY_DATA(self);
    ShortVector capsuleTop;
    ShortVector capsuleBottom;

    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if (self->state == 0) {
        if (AttachEntityModelVariant(self, &self->variant) == 0) {
            RemoveModel(self);
            return;
        }
        self->collisionShape = &g_motherZoneKeyCollisionShape;
        self->airborne = 1;
        self->onEntity = 0;
        self->touchedEntity = 0;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->acceleration.z = 0;
        self->acceleration.y = 0;
        self->acceleration.x = 0;
        self->extraCollisionShapeCount = 0;
        ENTITY_START_STATE(self, 1);
        self->spawn.spawnSettings = self->position.components.y.value;
    }
    self->rotation.heading = (self->rotation.heading + 32) & ANGLE_MASK;
    self->position.components.y.value =
        self->spawn.spawnSettings + ((uint32_t) * (rcossin_tbl + ((g_frameCounter << 4) & ANGLE_MASK) * 2) << 8);
    data->activity.collision.x = self->previousPosition.x.parts.units;
    data->activity.collision.z = self->previousPosition.z.parts.units;
    data->activity.collision.flags = 0;
    capsuleTop.x = capsuleBottom.x = self->position.components.x.parts.units;
    capsuleTop.y = capsuleBottom.y = self->position.components.y.parts.units;
    capsuleTop.z = capsuleBottom.z = self->position.components.z.parts.units;
    capsuleTop.y -= 128;
    capsuleBottom.y += 128;
    AddHitCapsule(&capsuleTop.x, 16, &capsuleBottom.x, 16, &data->activity.collision,
                  ((uint32_t)self->index << 24) | HIT_NO_LOCK_ON | 0x402000,
                  HIT_NO_DAMAGE_FROM_PLAYER_ATTACKS | HIT_NO_DANGER_WARNING | HIT_ARMOR);
}

/* 0x800F7B00 */
void SpawnSaulKadaRuinsDoorKeyAtHolderPart(void *holder)
{
    Model *item;
    RuinsKeyData *data;
    ShortVector localPoint;
    ShortVector worldPoint;

    item = CreateStageModel();
    if (item != 0) {
        data = RUINS_KEY_DATA(item);
        item->flags = 1;
        item->type = 0x40;
        item->subtype = 2;
        item->variant = 0;
        item->statsRow = 0;
        localPoint.x = 0;
        localPoint.y = 0;
        localPoint.z = -32;
        TransformPointByModelPart(holder, 3, &localPoint, &worldPoint);
        item->position.components.x.value = (uint32_t)worldPoint.x << 16;
        item->position.components.y.value = (uint32_t)worldPoint.y << 16;
        item->position.components.z.value = (uint32_t)worldPoint.z << 16;
        item->rotation.pitch = 0;
        item->rotation.heading = 0;
        item->rotation.roll = 0;
        item->spawn.settings.spawnSetting = 0;
        data->holder = holder;
    }
}

/* 0x800FC3B0 */
void UpdateFlyingRuinsItem(Model *self)
{
    ENTITY_HANDLER(self, g_flyingRuinsItemStates, state)(self);
}

/* 0x800F0680 */
void UpdateNinoRuinsDoorKey(Model *self)
{
    ENTITY_HANDLER(self, g_ninoRuinsDoorKeyStates, state)(self);
}

/* 0x800F0394 */
void UpdateRuinsItemInHand(Model *self)
{
    ENTITY_HANDLER(self, g_ruinsItemInHandStates, state)(self);
}

/* 0x800F03D0 */
void RuinsItemInHand_Init(Model *self)
{
    int variant;
    EntityRotation playerAngles;
    LongVector rotationOutput;
    Player *player = &g_player;
    uint16_t *hitX = &RUINS_KEY_DATA(self)->activity.collision.x;
    if (AttachEntityModelDefault(self) == 0) {
        RemoveModel(self);
    } else {
        self->flags |= ENTITY_VISIBLE;
        *hitX = 0;
        variant = self->variant;
        *(uint32_t *)&self->velocity = 0;
        *(uint32_t *)&self->velocity.z = 0;
        if (variant == 0) {
            playerAngles.pitch = player->rotation.pitch;
            playerAngles.heading = player->rotation.heading;
            playerAngles.roll = player->rotation.roll;
            rotationOutput = RotateVectorYXZ(&playerAngles, -512, -64, -256);
            self->position.components.x.value = ((uint32_t)player->partPositions[7].x << 16) + rotationOutput.x;
            self->position.components.y.value = ((uint32_t)player->partPositions[7].y << 16) + rotationOutput.y;
            self->position.components.z.value = ((uint32_t)player->partPositions[7].z << 16) + rotationOutput.z;
            self->rotation.heading = player->rotation.heading + ANGLE_180;
            if (*(signed char *)&self->spawn.settings.spawnSetting == 0) {
                self->rotation.roll = ANGLE_315;
            } else {
                self->rotation.roll = 3328;
            }
        }
        self->state = 1;
        self->step = 0;
    }
}

/* 0x800FC268 */
void RuinsItemPickup_WaitToBeTaken(Model *self)
{
    RuinsKeyData *data = (RuinsKeyData *)&self->data;
    ShortVector center;

    if (self->variant == 0) {
        if ((data->activity.collision.flags & HIT_TOUCH) != 0) {
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 546, 0);
            BeginDialogueWithEntity((EntityBody *)self, 0x20022, 0,
                                    (short)(signed char)self->spawn.settings.spawnSetting2);
            SetGameFlag((uint16_t)self->spawn.values.spawnValue2);
            RemoveModelState(self);
            return;
        }
    } else {
        if (IsPlayerExaminingEntity(self) != 0 && g_dialogueEvent.active == 0) {
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 546, 0);
            BeginDialogueWithEntity((EntityBody *)self, 0x20022, 0,
                                    (short)(signed char)self->spawn.settings.spawnSetting2);
            SetGameFlag((uint16_t)self->spawn.values.spawnValue2);
            RemoveModelState(self);
            return;
        }
    }
    if (*(signed char *)&self->spawn.settings.spawnSetting != 0) {
        self->rotation.heading += 32;
    }
    data->activity.collision.x = self->previousPosition.x.parts.units;
    data->activity.collision.z = self->previousPosition.z.parts.units;
    data->activity.collision.flags = 0;
    center.x = self->position.components.x.parts.units;
    center.y = self->position.components.y.parts.units;
    center.z = self->position.components.z.parts.units;
    AddHitSphere(&center.x, &data->activity.collision, (uint32_t)(uint8_t)self->index << 24 | 0x600019, HIT_ATTACK);
}

/* 0x800FC1B8 */
void UpdateRuinsItemPickup(Model *self)
{
    ENTITY_HANDLER(self, g_ruinsItemPickupStates, state)(self);
}

/* 0x800F7BF8 */
void SaulKadaRuinsKey_Variant1_Init(Model *self)
{
    int attached;
    uint8_t *velocity = (uint8_t *)&self->velocity;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    *(uint32_t *)velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    RUINS_KEY_DATA(self)->activity.scene.sceneTimer = 0;
    self->state = 1;
    self->step = 0;
}

/* 0x800F7C54 */
void SaulKadaRuinsKey_Variant1_DropAndSink(Model *self)
{
    SVECTOR localPoint;
    SVECTOR worldPoint;
    SVECTOR groundPoint;
    EntityPosition target;
    Model *splash;
    RuinsKeyData *data = RUINS_KEY_DATA(self);
    EventScene *scene = &g_eventScene;
    switch (self->step) {
        case 0:
            localPoint.x = 0;
            localPoint.y = 0;
            localPoint.z = -32;
            TransformPointByModelPart(data->activity.scene.sceneHolder, 3, &localPoint, &worldPoint);
            self->position.components.x.value = (uint32_t)worldPoint.x << 16;
            self->position.components.y.value = (uint32_t)worldPoint.y << 16;
            self->position.components.z.value = (uint32_t)worldPoint.z << 16;
            if (scene->cueTime == 80) {
                /* Dead code - this target is never read. */
                target.x.parts.units = 2048;
                target.y.parts.units = 0;
                target.z.parts.units = -2304;
                self->velocity.x = 0;
                self->velocity.y = -1024;
                self->velocity.z = -448;
                self->rotation.heading = 2816;
                data->activity.scene.sceneTimer = 0;
                self->step++;
            }
            break;
        case 1:
            if (scene->cue != 2) {
                MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
                self->velocity.y += 64;
                data->activity.scene.sceneTimer++;
                if (data->activity.scene.sceneTimer > 41) {
                    splash = CreateStageModel();
                    if (splash != 0) {
                        splash->flags = 1;
                        splash->type = 3;
                        splash->variant = 0xb;
                        splash->spawnFlags |= 2;
                        splash->position.components.x.parts.units = self->position.components.x.parts.units + 64;
                        splash->position.components.y.parts.units = 32;
                        splash->position.components.z.parts.units = self->position.components.z.parts.units + 64;
                        splash->spawn.settings.spawnSetting = 0;
                        splash->spawn.settings.spawnSetting2 = 0;
                        splash->spawn.values.spawnValue2 = 50;
                    }
                    data->activity.scene.sceneTimer = 0;
                    self->velocity.y = 16;
                    self->step++;
                    return;
                }
            }
            break;
        case 2:
            MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, 0);
            if ((g_frameCounter & 7) == 0) {
                groundPoint.x = self->position.components.x.parts.units;
                groundPoint.y = 0;
                groundPoint.z = self->position.components.z.parts.units;
                SpawnFlameTrail((EntityBody *)self, 1, &groundPoint.x);
            }
            data->activity.scene.sceneTimer++;
            if (data->activity.scene.sceneTimer == 60) {
                splash = CreateStageModel();
                if (splash != 0) {
                    splash->flags = 1;
                    splash->type = 3;
                    splash->variant = 0xb;
                    splash->spawnFlags |= 2;
                    splash->position.components.x.parts.units = self->position.components.x.parts.units - 64;
                    splash->position.components.y.parts.units = 32;
                    splash->position.components.z.parts.units = self->position.components.z.parts.units + 96;
                    splash->spawn.settings.spawnSetting = 0;
                    splash->spawn.settings.spawnSetting2 = 0;
                    splash->spawn.values.spawnValue2 = 50;
                }
            }
            if (data->activity.scene.sceneTimer > 150) {
                self->state = 2;
                return;
            }
            break;
    }
}

/* 0x800F7BBC */
void UpdateSaulKadaRuinsKey_Variant1(Model *self)
{
    ENTITY_HANDLER(self, g_saulKadaRuinsKeyVariant1States, state)(self);
}

/* 0x800F7418 */
void SaulKadaRuinsKey_Variant3_RunStep(Model *self)
{
    RuinsKeyData *data = RUINS_KEY_DATA(self);
    ResidualVector position;
    if (data->activity.collision.flags & HIT_TOUCH) {
        FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 546, 0);
        ResetAllMessageBoxes(1);
        BeginDialogueWithEntity((EntityBody *)self, 0x20022, 0, MESSAGE_SAUL_KADA_RUINS_C_GOT_ITEM);
        SetGameFlag(FLAG_SAUL_KADA_RUINS_KEY_FOUND);
        AdjustUpgradeCostMeter(-2000);
        RemoveModelState(self);
        return;
    }
    g_saulKadaRuinsKeyVariant3Steps[self->step](self);
    if (*(signed char *)&self->spawn.settings.spawnSetting)
        self->rotation.heading += 32;
    if (!self->subPhase) {
        data->activity.collision.x = self->previousPosition.x.parts.units;
        data->activity.collision.z = self->previousPosition.z.parts.units;
        data->activity.collision.flags = 0;
        position.x = self->position.components.x.parts.units;
        position.y = self->position.components.y.parts.units;
        position.z = self->position.components.z.parts.units;
        AddHitSphere(&position.x, &data->activity.collision, ((unsigned)self->index << 24) | 0x400019, 0);
    }
}

/* 0x800F757C */
void SaulKadaRuinsKey_Variant3_Sink(Model *self)
{
    RuinsKeyData *data = RUINS_KEY_DATA(self);
    if (self->phase == 0) {
        self->phase++;
        data->timer = 90;
        PlaySoundAt(SOUND_SINK_SPLASH, &self->position.coordinates);
    } else {
        --data->timer;
        if ((short)data->timer == 0) {
            self->step = 3;
            self->phase = 0;
            self->subPhase = 1;
            data->timer = 30;
        }
    }
    self->position.components.y.parts.units += 4;
    if ((g_frameCounter & 7) == 0) {
        RecoveredShortVector3 position;
        position.x = self->position.components.x.parts.units;
        position.y = 32;
        position.z = self->position.components.z.parts.units;
        SpawnFlameTrail((EntityBody *)self, 1, &position.x);
    }
}

/* 0x800F7394 */
void SaulKadaRuinsKey_Variant3_Init(Model *self)
{
    RuinsKeyData *data = RUINS_KEY_DATA(self);
    if (!AttachEntityModelDefault(self)) {
        RemoveModel(self);
        return;
    }
    self->state = 1;
    self->flags |= ENTITY_VISIBLE;
    self->step = 3;
    self->phase = 0;
    self->subPhase = 1;
    self->travelHeadingData.typeWorkWord = 0;
    self->collisionShape = &g_saulKadaRuinsKeyVariant3CollisionShape;
    data->activity.collision.flags = 0;
    data->timer = 90;
}

/* 0x800F7648 */
void SaulKadaRuinsKey_Variant3_Resurface(Model *self)
{
    RuinsKeyData *data = RUINS_KEY_DATA(self);
    Model *splash;
    uint16_t x;
    short timer;
    int16_t position[3];
    if (!self->phase) {
        ++self->phase;
        data->timer = 45;
        self->subPhase = 0;
        splash = CreateStageModel();
        if (splash) {
            splash->flags = 1;
            splash->type = 3;
            splash->variant = 11;
            splash->spawnFlags |= 2;
            x = self->position.components.x.parts.units;
            splash->position.components.x.parts.units = x;
            splash->position.components.y.parts.units = 0;
            splash->position.components.z.parts.units = self->position.components.z.parts.units;
            splash->spawn.settings.spawnSetting = 0;
            splash->spawn.settings.spawnSetting2 = 0;
            splash->spawn.values.spawnValue2 = 50;
        }
        PlaySoundAt(SOUND_SINK_SPLASH, &self->position.coordinates);
    } else if (self->phase == 1) {
        if (data->timer) {
            --data->timer;
        } else {
            ++self->phase;
            data->timer = 64;
        }
    } else {
        timer = --data->timer;
        if (!timer) {
            self->step = 0;
            self->phase = 0;
            data->timer = 90;
        }
        self->position.components.y.parts.units -= 4;
    }
    if (!(g_frameCounter & 7)) {
        position[0] = self->position.components.x.parts.units;
        position[1] = 32;
        position[2] = self->position.components.z.parts.units;
        SpawnFlameTrail((EntityBody *)self, 1, position);
    }
}

/* 0x800F754C */
void SaulKadaRuinsKey_Variant3_StayUp(Model *self)
{
    RuinsKeyData *data = RUINS_KEY_DATA(self);
    if (data->timer) {
        --data->timer;
        return;
    }
    self->phase = 0;
    ++self->step;
}

/* 0x800F77A4 */
void SaulKadaRuinsKey_Variant3_WaitAfterSinking(Model *self)
{
    RuinsKeyData *data = RUINS_KEY_DATA(self);
    if (data->timer) {
        --data->timer;
        return;
    }
    ++self->step;
}

/* 0x800F77D4 */
void SaulKadaRuinsKey_Variant3_WaitToBeMoved(Model *self)
{
    self->phase = 0;
}

/* 0x800F7358 */
void UpdateSaulKadaRuinsKey_Variant3(Model *self)
{
    ENTITY_HANDLER(self, g_saulKadaRuinsKeyVariant3States, state)(self);
}

/* 0x800F7880 */
void SaulKadaRuinsKey_Variant2_Init(Model *self)
{
    EntityPosition target;
    int speed;
    uint8_t state;
    if (!AttachEntityModelVariant(self, &self->variant)) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->airborne = 0;
    self->onEntity = 0;
    self->collisionShape = &g_saulKadaRuinsKeyCollisionShape;
    self->mapCollision = 0;
    self->entityCollision = 0;
    target.x.value = 0x02400000;
    target.y.value = 0xffc00000;
    target.z.value = 0xff000000;
    speed = CalcArcSpeedY(&self->position.coordinates, &target, 384, 48, -1);
    state = self->state;
    self->velocity.y = speed;
    self->velocity.z = -384;
    self->acceleration.y = 48;
    self->step = 0;
    self->state = state + 1;
}

/* 0x800F793C */
void SaulKadaRuinsKey_Variant2_RunStep(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[12];
    g_saulKadaRuinsKeyVariant2Steps[self->step](self);
}

/* 0x800F77FC */
void UpdateSaulKadaRuinsKey_Variant2(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_saulKadaRuinsKeyVariant2States[self->state](self);
}

/* 0x800F7F18 */
void SaulKadaRuinsKey_Remove(Model *self)
{
    RemoveModel(self);
}

/* 0x800F7AE0 */
void SaulKadaRuinsKey_Remove2(Model *self)
{
    RemoveModel(self);
}

extern ModelFunc g_ninoRuinsCKeyPickupStates[];

/* 0x800F252C */
void UpdateNinoRuinsCKeyPickup(Model *self)
{
    ENTITY_HANDLER(self, g_ninoRuinsCKeyPickupStates, state)(self);
}
