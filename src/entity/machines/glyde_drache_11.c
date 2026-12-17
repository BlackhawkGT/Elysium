#include "ps1_libc.h"
#include "model_state_views.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "machine_functions.h"
#include "models_misc.h"
#include "player_views.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "sound_names.h"

/* 0x800F3F48 */
void BankModelIntoTurn(Model *model)
{
    int delta;
    int target;
    short speed;
    if ((GLYDE_DRACHE_DATA(model)->status & GLYDE_DRACHE_NO_BANKING) == 0) {
        delta = ShortestAngleDelta12(model->rotation.heading, model->previousRotation.heading);
        speed = model->velocity.z;
        if (speed != 0) {
            model->moveHeading = delta * (abs(speed >> 6) + 2);
        } else {
            model->moveHeading = delta * 2;
        }
        target = model->moveHeading;
        delta = ShortestAngleDelta12(model->rotation.roll, target);
        if ((uint32_t)(delta + 8) < 16) {
            model->rotation.roll = target;
            return;
        }
        model->rotation.roll += (delta > 0) ? 8 : -8;
    }
}

/* 0x800F8204 */
void NinoProtectedStructure_TakeHits(Model *self)
{
    NinoProtectedStructureSetting *settings = &g_ninoProtectedStructureSettings[self->variant];
    uint32_t hit = MODEL_HIT_DATA(self)->hit.flags;
    uint32_t damage = hit & HIT_DAMAGE;
    if (self->travelHeadingData.timer == 0) {
        if (damage && (hit & ((uint32_t)settings->hitKinds << 16))) {
            self->tint = ENTITY_TINT_FLASH;
            self->travelHeadingData.timer = 15;
            PlaySoundAlways(SOUND_NINO_STRUCTURE_HIT);
            if (AddEntityLife(self, -(int)damage)) {
                SetGameFlag(settings->destroyedFlag);
                SetGameFlag(FLAG_DAMAGE_OFF);
                return;
            }
            if (!self->step && self->life <= (int16_t)self->maxLife >> 2) {
                if (settings->hasModel && !AttachEntityModelVariant(self, &settings->damagedModelVariant)) {
                    RemoveModel(self);
                    return;
                }
                self->step = 1;
                SetGameFlag(settings->damagedFlag);
                ResetMessageBox(4, 1);
                if (g_playerLife >= 0) {
                    OpenMessageBox(4, g_loadedMessages, settings->damagedMessage);
                }
            }
        }
    } else {
        self->travelHeadingData.timer--;
    }
}

/* 0x800F5928 */
void GlydeDrache_FlyToFixedPoint(Model *self)
{
    short *forwardSpeed;
    int result;
    EntityPosition target;
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    uint8_t flags;
    switch (self->phase) {
        case 0:
            flags = data->moveFlags;
            data->status = 0;
            data->climb = 48;
            data->moveFlags = (flags | 3) & 0xd7;
            self->acceleration.z = -32;
            ENTITY_START_PHASE(self, 1);
        case 1:
            target = g_glydeDracheDestination;
            break;
        case 2:
            break;
    }
    result = GlydeDrache_TurnTowardTarget(self, &target, 576, 24);
    if (result == 0) {
        DecayTurnSpeed(self, 24);
    }
    forwardSpeed = &self->velocity.z;
    result = ApproachMagnitude(forwardSpeed, self->acceleration.z, 1024);
    if (result != 0) {
        *forwardSpeed = -1024;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, *forwardSpeed);
    result = IsGameFlagSet(0x690);
    if (result != 0) {
        ENTITY_START_STATE(self, 2);
    }
}
