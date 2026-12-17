#include "angles.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "entity_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "effects_small.h"
#include "ending_bird.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "scene_spawn_helpers.h"
#include "wrapped_weapon_updates.h"
#include "entity_dispatch.h"
#include "reaverbot_functions.h"
#include "position_math_functions.h"

/* 0x800EA008 */
void EndingBird_FlyInArc(Actor *self)
{
    short swing;
    switch (self->phase) {
        case 0:
            self->rotation.pitch = 0;
            self->rotation.heading = ANGLE_90;
            ENDING_BIRD_DATA(self)->swingAngle = 0;
            break;
        case 1:
            self->rotation.pitch = *(rcossin_tbl + (ENDING_BIRD_DATA(self)->swingAngle & ANGLE_MASK) * 2 + 1);
            MovePositionByRotation(&self->position.coordinates, &self->rotation, 0, 0, -384);
            swing = ENDING_BIRD_DATA(self)->swingAngle;
            if (swing < 960) {
                if (*(signed char *)&self->spawn.settings.spawnSetting2 != 0) {
                    ENDING_BIRD_DATA(self)->swingAngle = swing + 4;
                } else {
                    ENDING_BIRD_DATA(self)->swingAngle = swing + 3;
                }
            } else {
                ENDING_BIRD_DATA(self)->swingAngle = 960;
            }
            break;
    }
}

/* 0x800E9E5C */
void UpdateEndingBird(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_endingBirdStates[self->state](self);
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, self->animation, (signed char)self->spawn.settings.spawnSetting);
    }
    UpdateAnimationRootTransform(self);
}

/* 0x800E9F38 */
void EndingBird_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 1;
    self->flags |= ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN;
    self->previousAnimation = ANIMATION_NONE;
    self->collisionShape = &g_endingBirdCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    ACTOR_DATA(self)->velocity.xy = 0;
    ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->state = 1;
    self->step = 0;
    self->phase = 0;
}

extern ActorFunc g_endingBirdSteps[];

/* 0x800E9FCC */
void EndingBird_RunStep(Actor *self)
{
    ENTITY_HANDLER(self, g_endingBirdSteps, step)(self);
}
