#include "ps1_libgte.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "libgte.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_group.h"
#include "player.h"
#include "player_position_words.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "struct_copies.h"
#include "tanks.h"
#include "townsperson.h"
#include "world_map_positions.h"
#include "wrapped_weapon_updates.h"
#include "entity_model_parts.h"

/* 0x800EC010 */
void Yuna_OpeningPart2_Variant3(Actor *self, EventScene *scene)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    EntityHeader *owner;
    ModelPartGroup *ownerPart;
    VECTOR scale;
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_yunaOpeningPart2CollisionShape;
            ZeroWordRange(&self->data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 12;
            self->previousAnimation = ANIMATION_NONE;
            track->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_HOLD_FRAME;
            track->motionCueIndicesData.animation.animationFrame = 0;
            self->parts[7].display &= ~PART_HIDDEN;
            self->parts[17].display |= PART_HIDDEN;
            InitializeDualMotionTrack(track, g_yunaOpeningPart2EyeAnimations, g_yunaOpeningPart2MouthAnimations);
            SetEyeAnimation(track, 2, 0);
            SetMouthAnimation(track, 1, 0);
            break;
        case 1:
            if (scene->cue == 12) {
                break;
            }
            if (scene->cue == 13) {
                ENTITY_START_STATE(self, 2);
            }
            break;
        case 2:
            if (scene->cue == 13) {
                switch (scene->cueTime) {
                    case 1:
                        self->animation = 12;
                        self->previousAnimation = ANIMATION_NONE;
                        track->motionCueIndicesData.animation.animationFrame = 0;
                        track->motionCueIndicesData.animation.animationFlags &= ~SCENE_ACTOR_HOLD_FRAME;
                        break;
                    case 31:
                        SetMouthAnimation(track, 3, 0);
                        break;
                    case 95:
                        SetMouthAnimation(track, 1, 0);
                        break;
                }
            } else if (scene->cue == 14) {
                ENTITY_START_STATE(self, 3);
            }
            break;
        case 3:
            if (scene->cue == 14) {
                switch (scene->cueTime) {
                    case 1:
                        self->flags &= ~ENTITY_VISIBLE;
                        break;
                }
            } else if (scene->cue == 15) {
                ENTITY_START_STATE(self, 4);
            }
            break;
        case 4:
            if (scene->cue == 15) {
                switch (scene->cueTime) {
                    case 1:
                        self->flags |= ENTITY_VISIBLE;
                        self->animation = 13;
                        track->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(track, 3, 0);
                        SetMouthAnimation(track, 1, 0);
                        break;
                    case 11:
                        SetMouthAnimation(track, 3, 0);
                        break;
                    case 36:
                        SetMouthAnimation(track, 1, 0);
                        break;
                    case 61:
                        SetMouthAnimation(track, 3, 0);
                        break;
                    case 91:
                        SetMouthAnimation(track, 1, 0);
                        break;
                    case 101:
                        self->animation = 14;
                        track->motionCueIndicesData.animation.animationFrame = 0;
                        break;
                    case 160:
                        self->parts[4].display &= ~PART_HIDDEN;
                        self->parts[18].display |= PART_HIDDEN;
                        break;
                }
            }
            break;
    }
    owner = GetEntityByHandle((signed char)self->spawn.settings.spawnSetting);
    if ((owner->flags & ENTITY_ACTIVE) == 0) {
        RemoveActor(self);
        return;
    }
    ownerPart = GetModelPartGroup(owner, 0);
    *(MatrixCopy *)&self->matrix = *(MatrixCopy *)&ownerPart->matrices;
    scale.x = 4096 << (3 - g_mapScaleShift);
    scale.y = 4096 << (3 - g_mapScaleShift);
    scale.z = 4096 << (3 - g_mapScaleShift);
    ScaleMatrix(&self->matrix, &scale);
    FIObjectCarried(self, owner); /* frame interpolation */
    self->position.components.x.parts.units = ownerPart->positions[0].x >> g_mapScaleShift;
    self->position.components.y.parts.units = ownerPart->positions[0].y >> g_mapScaleShift;
    self->position.components.z.parts.units = ownerPart->positions[0].z >> g_mapScaleShift;
}
