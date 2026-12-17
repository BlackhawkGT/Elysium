#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "model_state_views.h"
#include "player_views.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "flag_names.h"
#include "player.h"
#include "sound_names.h"

/* 0x800F3BF0 */
void GlydeDrache_BankingTurn(Model *self)
{
    LongVector move;
    if (self->phase == 0) {
        if (GlydeDrache_TurnTowardAngle(self, 3584, 576, 24) == 0) {
            self->phase = 1;
            DecayTurnSpeed(self, 24);
        }
    } else {
        DecayTurnSpeed(self, 24);
    }
    switch (self->subPhase) {
        case 0:
            *(short *)&self->pitchSpeed = -768;
            self->rotation.pitch = -128;
            self->subPhase++;
            self->velocity.z = -384;
        case 1:
            if (TurnPitchTowardSmoothly(self, -512, 768, 128) == 0) {
                self->subPhase++;
                DecayPitchTurnSpeed(self, 128);
            }
            break;
        case 2:
            if (TurnPitchTowardSmoothly(self, 512, 768, 128) == 0) {
                self->subPhase++;
                DecayPitchTurnSpeed(self, 128);
                PlaySoundAlways(SOUND_GLYDE_DRACHE_ACE_DIVE);
            }
            break;
        case 3:
            DecayPitchTurnSpeed(self, 128);
            break;
    }
    if (g_eventSceneCueTime < 50) {
        move = RotateVectorYXZ(&self->rotation, 0, 0, self->velocity.z);
        self->position.components.y.value += move.y;
        if (self->position.components.y.value > -0xc000000) {
            self->position.components.y.value = -0xc000000;
        }
    }
}

/* 0x800F7F8C */
void UpdateNinoProtectedStructure(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    ModelHitData *data;
    int firstCapsule;
    uint32_t capsuleCount;
    int16_t *capsule;
    NinoProtectedStructureSetting *settings;
    int16_t(*capsules)[8];
    data = MODEL_HIT_DATA(self);
    capsules = g_ninoProtectedStructureHitCapsules;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_ninoProtectedStructureStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        settings = &g_ninoProtectedStructureSettings[self->variant];
        firstCapsule = settings->firstCapsule;
        capsuleCount = settings->capsuleCount;
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        capsule = capsules[firstCapsule];
        data->hit.z = self->previousPosition.z.parts.units;
        if (settings->hitKinds != 0) {
            while (capsuleCount-- > 0) {
                AddHitCapsule(capsule, capsule[3] >> 2, capsule + 4, capsule[3] >> 2, &data->hit,
                              (uint32_t)self->index << 24 | (HIT_RECORD_CONTACT_POINT | 0x1000), 0);
                capsule += 8;
            }
        }
    }
}
