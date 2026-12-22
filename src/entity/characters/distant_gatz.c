#include "audio_state.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "distant_gatz_scenes.h"
#include "drache_ships.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "sera.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"

/* 0x800F56D0 */
CollisionShape g_distantGatzCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800EB8E8 */
void DistantGatz_SpawnCarriedYuna(Actor *self)
{
    Model *model;
    model = CreateStageModel();
    if (model != 0) {
        model->type = 0x47;
        model->flags |= (ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_COMBINE_MATRIX);
        model->subtype = 0;
        model->variant = self->variant;
        model->statsRow = 0;
        model->spawn.spawnSettings = 0;
        model->previousPosition = self->position.coordinates;
        model->position.coordinates = model->previousPosition;
        model->rotation.roll = 0;
        model->rotation.heading = 0;
        model->rotation.pitch = 0;
        SAVE_PREVIOUS_FACING(model);
        model->spawn.settings.spawnSetting = self->index;
        self->spawn.settings.spawnSetting = model->index;
    }
}

/* 0x800EB7CC */
void DistantGatz_FollowAsShadow(Actor *self)
{
    int attached;
    SceneActorAnimationData *data = SCENE_ACTOR_ANIMATION_DATA(self);
    EntityBody *anchor;
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_distantGatzCollisionShape;
        ZeroWordRange(&self->data, &self->data.words[7]);
        ENTITY_START_STATE(self, 1);
        self->animation = 3;
        self->previousAnimation = ANIMATION_NONE;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->acceleration.z = 0;
        self->acceleration.y = 0;
        self->acceleration.x = 0;
        data->heldFrame = 0;
        self->scale.z = 512;
        self->scale.x = 512;
        self->scale.y = 0;
        self->tint = 0x400;
        SetPrimaryMotionModeBits(self, 1, 0);
    }
    anchor = GetEntityByHandle((signed char)self->spawn.settings.spawnSetting4);
    FIObjectCarried(self, anchor); /* frame interpolation */
    self->position = anchor->position;
    *(ResidualVector *)&self->rotation = *(ResidualVector *)&anchor->rotation;
    self->position.components.y.parts.units += 160;
}

/* 0x800EB588 */
void DistantGatz_InitAndSpawnUnits(Actor *self, EventScene *scene)
{
    uint32_t i;
    SceneActorAnimationData *data = SCENE_ACTOR_ANIMATION_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_distantGatzCollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 1;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            data->heldFrame = 0;
            DistantGatz_SpawnCarriedYuna(self);
        case 1:
            if (scene->cue == 7) {
                switch (scene->cueTime) {
                    case 1:
                        self->animation = 1;
                        data->heldFrame = 0;
                        break;
                    case 45:
                        self->animation = 2;
                        data->heldFrame = 0;
                        break;
                    case 77:
                        SpawnCutsceneBattleEffectSet(self, 0);
                        break;
                    case 97:
                        SpawnCutsceneBattleEffectSet(self, 2);
                        break;
                }
                if (scene->cueTime >= 77 && scene->cueTime <= 89) {
                    for (i = 0; i < 5; i++) {
                        SpawnCutsceneBattleEffectSet(self, 1);
                    }
                }
            } else {
                ENTITY_START_STATE(self, 2);
            }
            break;
        case 2:
            switch (scene->cueTime) {
                case 1:
                    self->animation = 3;
                    self->position.components.x.value = 0x1800000;
                    self->position.components.y.value = -0x2800000;
                    self->position.components.z.value = -0x7800000;
                    self->rotation.roll = 256;
                    self->velocity.x = -384;
                    self->velocity.y = -128;
                    self->velocity.z = -1024;
                    self->acceleration.x = -16;
                    self->acceleration.y = -8;
                    self->acceleration.z = -32;
                    break;
                case 65:
                    self->velocity.z = 0;
                    self->velocity.y = 0;
                    self->velocity.x = 0;
                    self->acceleration.z = 0;
                    self->acceleration.y = 0;
                    self->acceleration.x = 0;
                    break;
            }
            break;
    }
}

/* 0x800EB23C */
void UpdateDistantGatz(Actor *self)
{
    SceneActorAnimationData *data = SCENE_ACTOR_ANIMATION_DATA(self);
    EventScene *scene = &g_eventScene;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_distantGatzVariants[self->variant](self, scene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        self->velocity.x += self->acceleration.x;
        self->velocity.y += self->acceleration.y;
        self->velocity.z += self->acceleration.z;
        MoveEntityLocal((EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, (uint8_t)data->heldFrame);
            return;
        }
        if ((data->animationFlags & (SCENE_ACTOR_HOLD_ANIMATION | SCENE_ACTOR_HOLD_FRAME)) != 0) {
            ProcessPrimaryAnimationFrame(self);
            UpdateAnimationRootTransform(self);
            return;
        }
        StepPrimaryAnimation(self);
    }
}

/* 0x800EB9A8 */
void SpawnCutsceneBattleEffectSet(Actor *owner, uint32_t kind)
{
    Unit *unit;
    LongVector ahead;
    unit = CreateStageUnit();
    if (unit != 0) {
        unit->flags = 3;
        unit->type = 0xf;
        unit->spawn.settings.spawnSetting = owner->index;
        unit->extra.stopDistance = 0;
        if (kind < 2) {
            unit->variant = 8;
            unit->spawn.settings.spawnSetting2 = (char)kind;
            unit->spawn.settings.spawnSetting3 = 0;
            unit->spawn.settings.spawnSetting4 = 0;
            unit->position.x = 0;
            unit->position.y = 0;
            unit->position.z = 0;
            return;
        }
        ahead = RotateVectorYXZ(&owner->rotation, 0, 0, -1792);
        unit->variant = 9;
        unit->spawn.settings.spawnSetting2 = 0;
        unit->spawn.settings.spawnSetting3 = 0;
        unit->spawn.settings.spawnSetting4 = 0;
        unit->position.x = owner->position.components.x.parts.units + (ahead.x >> 16);
        unit->position.y = owner->position.components.y.parts.units + (ahead.y >> 16);
        unit->position.z = owner->position.components.z.parts.units + (ahead.z >> 16);
        unit = CreateStageUnit();
        if (unit != 0) {
            unit->flags = 3;
            unit->type = 0xf;
            unit->spawnFlags |= SPAWN_LATE_UPDATE;
            unit->spawn.settings.spawnSetting = owner->index;
            unit->variant = 0xb;
            unit->position.x = owner->position.components.x.parts.units + (ahead.x >> 16);
            unit->position.y = owner->position.components.y.parts.units + (ahead.y >> 16);
            unit->position.z = owner->position.components.z.parts.units + (ahead.z >> 16);
        }
    }
}

/* 0x800EB388 */
void DistantGatz_SulphurBottomScene_SpawnOnCues(Actor *self, EventScene *scene)
{
    Actor *shadow;
    EntityPosition *position;
    SceneActorAnimationData *data = SCENE_ACTOR_ANIMATION_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_distantGatzCollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            self->animation = 3;
            ENTITY_START_STATE(self, 1);
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            data->heldFrame = 0;
            DistantGatz_SpawnCarriedYuna(self);
            self->velocity.z = -1280;
            break;
        case 1:
            if (scene->cue == 5 && scene->cueTime == 13) {
                ENTITY_START_STATE(self, 2);
                shadow = CreateActor();
                if (shadow != 0) {
                    shadow->type = 0x74; /* another Distant Gatz, which runs DistantGatz_FollowAsShadow */
                    shadow->subtype = 0;
                    shadow->variant = 2;
                    shadow->statsRow = 0;
                    shadow->spawn.spawnSettings = 0;
                    shadow->flags |= (ENTITY_ACTIVE | ENTITY_VISIBLE);
                    position = &self->position.coordinates;
                    shadow->previousPosition = *position;
                    shadow->position.coordinates = shadow->previousPosition;
                    shadow->position.components.y.parts.units += 160;
                    SAVE_PREVIOUS_FACING(shadow);
                    *(EntityFacing *)&shadow->rotation = *(EntityFacing *)&shadow->previousRotation;
                    shadow->spawn.settings.spawnSetting4 = self->index;
                    self->spawn.settings.spawnSetting4 = shadow->index;
                    return;
                }
            }
            break;
        case 2:
            if (scene->cue == 5 && scene->cueTime == 65) {
                ENTITY_START_STATE(self, 3);
                RemoveActor(GetEntityByHandle(*(signed char *)&self->spawn.settings.spawnSetting4));
                return;
            }
            break;
    }
}
