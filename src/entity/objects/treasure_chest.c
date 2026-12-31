#include "callbacks_entity.h"
#include "common_model_work_views.h"
#include "common_unit_work.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "menu_data.h"
#include "mimic.h"
#include "minimap_runtime_state.h"
#include "object_functions.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "player_weapon_loading.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_event_helpers.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "treasure_chest_contents.h"
#include "treasure_chest_tables.h"
#include "treasure_chest_vanishing.h"
#include "wrapped_weapon_updates.h"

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
