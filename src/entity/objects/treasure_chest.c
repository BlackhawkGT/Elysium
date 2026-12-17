#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "mimic.h"
#include "object_functions.h"
#include "player.h"
#include "player_record.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "treasure_chest_contents.h"
#include "treasure_chest_tables.h"
#include "weapon_functions.h"
#include "common_model_work_views.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player_position_words.h"
#include "scene_event_helpers.h"
#include "shop_menu.h"
#include "treasure_chest_vanishing.h"
#include "wrapped_weapon_updates.h"
#include "player_weapon_loading.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"

/* 0x800EC900 */
void TreasureChest_InitDefaultModel(Actor *self)
{
    TreasureChestData *data = TREASURE_CHEST_DATA(self);
    uint16_t entityFloorHeight;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(data, &self->data.words[7]);
    self->life = 1;
    self->maxLife = 1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_treasureChestDefaultCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->touchedEntity = 0;
    entityFloorHeight = GetEntityFloorHeight(self);
    self->position.components.y.parts.units = entityFloorHeight;
    self->animation = 2;
    data->animationFrame = 16;
    ENTITY_START_STATE(self, 1);
}

/* 0x800EB55C */
void UpdateTreasureChest(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_treasureChestStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, TREASURE_CHEST_DATA(self)->animationFrame);
            TREASURE_CHEST_DATA(self)->animationFrame = 0;
        }
        QueueCollisionProbe(self, 1, -1, 0);
    }
}

void UpdateTreasureChest_Tutorial(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_tutorialTreasureChestStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, TREASURE_CHEST_DATA(self)->animationFrame);
            TREASURE_CHEST_DATA(self)->animationFrame = 0;
        }
        QueueCollisionProbe(self, 1, -1, 0);
    }
}

/* 0x800EB65C */
void TreasureChest_Init(Actor *self)
{
    TreasureChestData *data = TREASURE_CHEST_DATA(self);
    uint16_t entityFloorHeight;
    int result;
    const TreasureChestContents *contents;
    result = AttachEntityModelDefault(self);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->life = 1;
    self->maxLife = 1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_treasureChestCollisionShape;
    self->extraCollisionShapes = g_treasureChestExtraCollisionShapes;
    self->extraCollisionShapeCount = 1;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->touchedEntity = 0;
    entityFloorHeight = GetEntityFloorHeight(self);
    self->position.components.y.parts.units = entityFloorHeight;
    ENTITY_START_STATE(self, 1);
    contents = g_treasureChestContents[*(signed char *)&self->spawn.settings.spawnSetting] + self->variant;
    result = IsGameFlagSet(contents->openedFlag);
    if (result != 0) {
        *(volatile uint8_t *)&self->animation = 2;
        data->animationFrame = 16;
        ENTITY_START_STATE(self, 2);
    }
}

void TreasureChest_Tutorial_Init(Actor *self)
{
    TreasureChestData *data = TREASURE_CHEST_DATA(self);
    uint16_t entityFloorHeight;
    int result;
    const TreasureChestContents *contents;
    result = AttachEntityModelDefault(self);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->life = 1;
    self->maxLife = 1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_treasureChestCollisionShape;
    self->extraCollisionShapes = g_treasureChestExtraCollisionShapes;
    self->extraCollisionShapeCount = 1;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->touchedEntity = 0;
    entityFloorHeight = GetEntityFloorHeight(self);
    self->position.components.y.parts.units = entityFloorHeight;
    ENTITY_START_STATE(self, 1);
    contents = g_stage4ATreasureChestContents[*(signed char *)&self->spawn.settings.spawnSetting] + self->variant;
    result = IsGameFlagSet(contents->openedFlag);
    if (result != 0) {
        *(volatile uint8_t *)&self->animation = 2;
        data->animationFrame = 16;
        ENTITY_START_STATE(self, 2);
    }
}

/* 0x800EB760 */
void TreasureChest_WaitToBeOpened(Actor *self)
{
    const TreasureChestContents *contents;
    int result;
    ShortVector center;
    contents = g_treasureChestContents[*(signed char *)&self->spawn.settings.spawnSetting];
    contents += self->variant;
    result = ShortestAngleDelta12(self->rotation.heading,
                                  GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates));
    if (result + 384U > 768) {
        self->extraCollisionShapeCount = 0;
    } else {
        self->extraCollisionShapeCount = 1;
    }
    switch (self->step) {
        case 0:
            result = IsPlayerExaminingEntity(self);
            if (result != 0 && g_dialogueEvent.active == 0) {
                self->step = 1;
                return;
            }
            break;
        case 1:
            center.x = self->position.components.x.parts.units;
            center.y = self->position.components.y.parts.units;
            center.z = self->position.components.z.parts.units;
            BeginDialogueAtPosition(&center.x, 0, 0x40023, 0, contents->messageId);
            self->animation = 1;
            PlaySoundAt(SOUND_TREASURE_CHEST_OPEN, &self->position.coordinates);
            self->step = 2;
            return;
        case 2:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 3;
                return;
            }
            break;
        case 3:
            TreasureChest_GrantContents(contents);
            SetGameFlag(contents->openedFlag);
            self->step = 4;
        case 4:
            if (g_dialogueEvent.active == 0) {
                self->animation = 2;
                self->step = 5;
                PlaySoundAt(SOUND_TREASURE_CHEST_CLOSE, &self->position.coordinates);
                return;
            }
            break;
        case 5:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                ENTITY_START_STATE(self, 2);
            }
    }
}

void TreasureChest_Tutorial_WaitToBeOpened(Actor *self)
{
    const TreasureChestContents *contents;
    int result;
    ShortVector center;
    contents = g_stage4ATreasureChestContents[*(signed char *)&self->spawn.settings.spawnSetting];
    contents += self->variant;
    result = ShortestAngleDelta12(self->rotation.heading,
                                  GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates));
    if (result + 384U > 768) {
        self->extraCollisionShapeCount = 0;
    } else {
        self->extraCollisionShapeCount = 1;
    }
    switch (self->step) {
        case 0:
            result = IsPlayerExaminingEntity(self);
            if (result != 0 && g_dialogueEvent.active == 0) {
                self->step = 1;
                return;
            }
            break;
        case 1:
            center.x = self->position.components.x.parts.units;
            center.y = self->position.components.y.parts.units;
            center.z = self->position.components.z.parts.units;
            BeginDialogueAtPosition(&center.x, 0, 0x40023, 0, contents->messageId);
            self->animation = 1;
            PlaySoundAt(SOUND_TREASURE_CHEST_OPEN, &self->position.coordinates);
            self->step = 2;
            return;
        case 2:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 3;
                return;
            }
            break;
        case 3:
            TreasureChest_GrantContents(contents);
            SetGameFlag(contents->openedFlag);
            self->step = 4;
        case 4:
            if (g_dialogueEvent.active == 0) {
                self->animation = 2;
                self->step = 5;
                PlaySoundAt(SOUND_TREASURE_CHEST_CLOSE, &self->position.coordinates);
                return;
            }
            break;
        case 5:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                ENTITY_START_STATE(self, 2);
            }
    }
}

/* 0x800F0960 */
void FireMimicShotAtPlayer(Actor *self, int height)
{
    SceneObject *shot;
    EntityStats *stats;
    int heading;
    int delta;
    shot = CreateStageObject();
    stats = g_entityStats[self->type] + self->statsRow;
    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    delta = ShortestAngleDelta12(self->rotation.heading, heading);
    if (delta < -1024) {
        heading += -ANGLE_90 - delta;
    } else if (delta > 1024) {
        heading += ANGLE_90 - delta;
    }
    if (shot != 0) {
        shot->flags = 1;
        shot->type = 7;
        shot->variant = 1;
        shot->spawnFlags |= 2;
        shot->position.components.x.value = self->position.components.x.value;
        shot->position.components.y.value = self->position.components.y.value - height;
        shot->position.components.z.value = self->position.components.z.value;
        shot->rotation.pitch = 0;
        shot->rotation.heading = heading;
        shot->rotation.roll = 0;
        shot->velocity.x = 0;
        shot->velocity.y = -384;
        heading = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) << 4;
        heading = heading / 16;
        shot->velocity.z = -heading;
        shot->acceleration.y = 48;
        shot->moveHeading = 32;
        shot->spawn.values.spawnValue = stats->shotDamage;
        shot->spawn.values.spawnValue2 = 0xad;
        PlaySoundAt(SOUND_MIMIC_FIRE, &self->position.coordinates);
    }
}

/* 0x800EC81C */
void UpdateVanishingTreasureChest(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_vanishingTreasureChestStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
            return;
        }
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, TREASURE_CHEST_DATA(self)->animationFrame);
        TREASURE_CHEST_DATA(self)->animationFrame = 0;
    }
}

/* 0x800EC9B4 */
void TreasureChest_VanishOnceFlagSet(Actor *self)
{
    Model *explosion;
    if (IsGameFlagSet(0x680) != 0) {
        explosion = CreateCommonModel();
        if (explosion != 0) {
            explosion->flags = 1;
            explosion->type = 7;
            explosion->variant = 0;
            explosion->spawnFlags |= 2;
            explosion->position = self->position;
            explosion->spawn.values.spawnValue = 192;
            explosion->spawn.values.spawnValue2 = 0;
        }
        RemoveActor(self);
    }
}

/* 0x800E75F4 */
void TreasureChest_ApplySceneCues(Actor *self, SceneActorData *motion, EventScene *ev)
{
    motion->motionCueIndicesData.animation.animationFlags &= ~1;
    switch (ev->actorTimeData.actor.actorCue) {
        case 1:
            switch (ev->actorTimeData.actor.actorTime) {
                case 1:
                    self->animation = 1;
                    self->velocity.z = 80;
                    break;
                case 71:
                    self->animation = 2;
                    self->velocity.z = 32;
                    break;
                case 93:
                    self->velocity.z = 0;
                    break;
            }
            break;
        case 2:
            switch (ev->actorTimeData.actor.actorTime) {
                case 0:
                    SetEyeAnimation(motion, 0, 0);
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 15:
                    SetEyeAnimation(motion, 1, 0);
                    break;
                case 40:
                    self->animation = 3;
                    break;
                case 44:
                    SetEyeAnimation(motion, 1, 0);
                    break;
                case 64:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 84:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 94:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 135:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 144:
                    SetEyeAnimation(motion, 3, 0);
                    self->animation = 4;
                    break;
            }
            break;
        case 4:
            switch (ev->actorTimeData.actor.actorTime) {
                case 5:
                    self->animation = 5;
                    break;
                case 10:
                    SetEyeAnimation(motion, 4, 0);
                    break;
                case 40:
                    SetMouthAnimation(motion, 3, 0);
                    break;
                case 81:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 101:
                    SetMouthAnimation(motion, 3, 0);
                    break;
                case 141:
                    self->animation = 6;
                    break;
                case 177:
                    SetMouthAnimation(motion, 0, 0);
                    break;
            }
            break;
        case 5:
            break;
        case 7:
            switch (ev->actorTimeData.actor.actorTime) {
                case 200:
                    SetEyeAnimation(motion, 5, 0);
                    SetMouthAnimation(motion, 3, 0);
                    self->animation = 7;
                    break;
                case 239:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 274:
                    SetMouthAnimation(motion, 3, 0);
                    break;
                case 339:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 367:
                    SetMouthAnimation(motion, 3, 0);
                    break;
                case 386:
                    SetEyeAnimation(motion, 6, 0);
                    self->animation = 8;
                    break;
                case 405:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 479:
                    SetEyeAnimation(motion, 3, 0);
                    SetMouthAnimation(motion, 2, 0);
                    self->animation = 9;
                    break;
            }
            break;
        case 8:
            switch (ev->actorTimeData.actor.actorTime) {
                case 5:
                    self->animation = 10;
                    self->velocity.z = 0;
                    break;
                case 12:
                    HoldMouth(self, motion, 2);
                    break;
                case 18:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 40:
                    SetEyeAnimation(motion, 7, 0);
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 47:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 54:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 78:
                    SetMouthAnimation(motion, 0, 0);
                    self->animation = 11;
                    break;
                case 90:
                    self->velocity.z = -72;
                    break;
                case 103:
                    self->animation = 12;
                    self->rotation.heading = (self->rotation.heading + ANGLE_180) & ANGLE_MASK;
                    self->velocity.z = 76;
                    break;
                case 175:
                    self->animation = 13;
                    self->velocity.z = 29;
                    break;
                case 199:
                    self->velocity.z = 0;
                    break;
                case 255:
                    SetMouthAnimation(motion, 3, 0);
                    break;
                case 275:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 284:
                    SetMouthAnimation(motion, 3, 0);
                    break;
                case 324:
                    SetMouthAnimation(motion, 0, 0);
                    break;
            }
            break;
        case 9:
            switch (ev->actorTimeData.actor.actorTime) {
                case 5:
                    SetEyeAnimation(motion, 8, 0);
                    SetMouthAnimation(motion, 1, 0);
                    self->animation = 14;
                    break;
                case 65:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 75:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 122:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 126:
                    SetEyeAnimation(motion, 10, 0);
                    break;
                case 133:
                    SetEyeAnimation(motion, 13, 0);
                    SetMouthAnimation(motion, 4, 0);
                    break;
                case 150:
                    self->animation = 15;
                    self->velocity.z = 32;
                    break;
                case 160:
                    SetEyeAnimation(motion, 1, 0);
                    break;
                case 165:
                    self->velocity.z = 76;
                    break;
                case 179:
                    self->animation = 12;
                    break;
            }
            break;
        default:
            motion->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_HOLD_ANIMATION;
            break;
    }
    if (self->velocity.z != 0) {
        MoveEntityLocal((struct EntityBody *)self, 0, 0, -self->velocity.z);
    }
}

/* 0x800EC780 */
void TreasureChest_GrantContents(const TreasureChestContents *contents)
{
    uint32_t item;
    uint32_t flag;
    item = contents->item;
    switch (item & 0xff000000) {
        case 0x1000000:
            g_equippedSpecialWeapon = (signed char)item;
            LoadSpecialWeaponStats(1);
            break;
        case 0x3000000:
        case 0x6000000:
            flag = item & 0xffffff;
            if (flag != 0) {
                SetGameFlag(flag);
            }
            break;
        case 0x2000000:
        case 0x4000000:
        case 0x5000000:
            break;
    }
}
