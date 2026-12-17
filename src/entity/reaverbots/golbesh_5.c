#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "golbesh_horokko.h"
#include "player_struct.h"
#include "random.h"
#include "scalar_types.h"
#include "effects_small.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "wrapped_weapon_updates.h"
#include "sound_names.h"
#include "entity_model_parts.h"
#include "golbesh_debris.h"


/* 0x800EB470 */
void Golbesh_KnockedBackwardWhenDefeated(Actor *self)
{
    self->animation = 13;
    self->velocity.x = 0;
    self->velocity.y = -256;
    self->velocity.z = 384;
    self->acceleration.y = 64;
    self->moveHeading = self->rotation.heading;
    self->airborne = 1;
    Golbesh_SetLowModeBits(self, 3);
    Golbesh_ClearMode(self);
    PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
    self->step = 2;
    ENTITY_RESET_PHASE(self);
    Golbesh_LandAfterDefeatHit(self);
}

/* 0x800EAF00 */
void Golbesh_LoseGuardArmor(Actor *self)
{
    PartPosition *modelPartPosition;
    if (self->phase == 0) {
        self->animation = 20;
        Golbesh_SetLowModeBits(self, 1);
        GOLBESH_DATA(self)->canTurn = 1;
        Golbesh_ClearMode(self);
        GOLBESH_DATA(self)->mode |= 0x40;
        self->parts[3].display |= PART_HIDDEN;
        self->parts[11].display &= ~PART_HIDDEN;
        modelPartPosition = GetModelPartPosition(self, 3);
        Golbesh_SpawnBouncingDebris(self, modelPartPosition);
        AllocateAuxRuntimeRecord(2, modelPartPosition->x, modelPartPosition->y, modelPartPosition->z);
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        ENTITY_START_PHASE(self, 1);
        return;
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        Golbesh_CheckPlayerInRange(self);
    }
}

/* 0x800EBED0 */
SceneObject *Golbesh_FireFlames(Actor *self, uint32_t extraPitch, int extraHeading, int alternate)
{
    SceneObject *shot;
    shot = Golbesh_SpawnFlameSpray(self, extraPitch, extraHeading, alternate);
    if (shot != 0) {
        if (self->moveHeading != 0) {
            shot->variant = 1;
        } else {
            shot->variant = 0;
            self->moveHeading = 24;
        }
    }
    return shot;
}

/* 0x800EB4F4 */
void Golbesh_KnockedForwardWhenDefeated(Actor *self)
{
    self->animation = 10;
    self->velocity.x = 0;
    self->velocity.y = -256;
    self->velocity.z = -384;
    self->acceleration.y = 64;
    self->moveHeading = self->rotation.heading;
    self->airborne = 1;
    Golbesh_SetLowModeBits(self, 3);
    Golbesh_ClearMode(self);
    PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
    self->step = 2;
    ENTITY_RESET_PHASE(self);
    Golbesh_LandAfterDefeatHit(self);
}
