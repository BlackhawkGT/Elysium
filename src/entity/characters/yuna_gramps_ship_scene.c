#include "ps1_libgte.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "libgte.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_group.h"
#include "player.h"
#include "player_position_words.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "unit_spatial_views.h"
#include "world_map_positions.h"
#include "wrapped_weapon_updates.h"
#include "yuna_gramps_ship.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"

/* 0x800E99BC */
void UpdateYuna_GrampsShipScene(Actor *self)
{
    Actor *owner;
    ModelPartGroup *ownerPart;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    int scale[4];
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_yunaGrampsShipSceneVariants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        owner = GetEntityByHandle((signed char)self->spawn.settings.spawnSetting);
        if ((owner->flags & ENTITY_ACTIVE) == 0) {
            RemoveActor(self);
            return;
        }
        self->scale.x = owner->scale.x;
        self->scale.y = owner->scale.y;
        self->scale.z = owner->scale.z;
        ownerPart = GetModelPartGroup(owner, 0);
        *(MatrixCopy *)&self->matrix = *(MatrixCopy *)&ownerPart->matrices;
        scale[0] = 4096 << (3 - g_mapScaleShift);
        scale[1] = 4096 << (3 - g_mapScaleShift);
        scale[2] = 4096 << (3 - g_mapScaleShift);
        ScaleMatrix(&self->matrix, (VECTOR *)scale);
        FIObjectCarried(self, owner); /* frame interpolation */
        self->position.components.x.parts.units = ownerPart->positions[0].x >> g_mapScaleShift;
        self->position.components.y.parts.units = ownerPart->positions[0].y >> g_mapScaleShift;
        self->position.components.z.parts.units = ownerPart->positions[0].z >> g_mapScaleShift;
        AdvanceFaceAnimation(self, &motion->faceData.face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              motion->motionCueIndicesData.animation.animationFrame);
        } else if (motion->motionCueIndicesData.animation.animationFlags &
                   (SCENE_ACTOR_HOLD_ANIMATION | SCENE_ACTOR_HOLD_FRAME)) {
            ProcessPrimaryAnimationFrame(self);
            UpdateAnimationRootTransform(self);
        } else {
            StepPrimaryAnimation(self);
        }
    }
}
