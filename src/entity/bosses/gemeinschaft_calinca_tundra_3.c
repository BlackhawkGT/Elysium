#include "boss_functions.h"
#include "entity.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gemeinschaft_janfoden.h"
#include "main_resource_sound_dispatch.h"
#include "models_misc.h"
#include "player_views.h"
#include "scalar_types.h"
#include "servbot_mole.h"
#include "struct_copies.h"
#include "world_functions.h"
#include "sound_names.h"
#include "audio_functions.h"
#include "entity_allocators.h"
#include "model_part_transform_views.h"

typedef EntityFacing SavedRotation;

/* 0x800F037C */
void Gemeinschaft_CalincaTundra_AimAtPlayer(Actor *self)
{
    GemeinschaftParts *parts;
    Model *muzzleModel;
    short aimError;
    short aimStatus;
    EntityPosition gunPosition;
    short localPoint[4];
    short partPoint[4];

    GemeinschaftData *data = GEMEINSCHAFT_DATA(self);
    parts = data->parts;
    localPoint[0] = 0;
    localPoint[1] = -186;
    localPoint[2] = 0;
    TransformPointByModelPart(self, 1, localPoint, partPoint);
    gunPosition.x.value = partPoint[0] * 65536;
    gunPosition.y.value = partPoint[1] * 65536;
    gunPosition.z.value = partPoint[2] * 65536;
    aimError = ShortestAngleDelta12(self->rotation.heading + data->headTurn,
                                    (short)GetHeadingTo(&g_player.position.coordinates, &gunPosition));
    if ((uint32_t)(aimError + 8) > 16) {
        if (aimError > 8) {
            data->headTurn += 8;
        } else {
            data->headTurn -= 8;
        }
    } else {
        data->headTurn += aimError;
    }
    aimStatus = *(int16_t *)&data->statusData.status;
    if (aimStatus & GEMEINSCHAFT_CHARGING_SHOT) {
        if (self->subPhase == 0) {
            parts->energyBall = (Model *)-1;
            muzzleModel = CreateStageModel();
            if (muzzleModel != 0) {
                muzzleModel->flags = 1;
                muzzleModel->spawnFlags |= 2;
                muzzleModel->type = 0x5c;
                muzzleModel->subtype = 0;
                muzzleModel->variant = 0;
                muzzleModel->statsRow = 0;
                muzzleModel->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
                muzzleModel->rotation.roll = 0;
                muzzleModel->rotation.pitch = 0;
                parts->energyBall = muzzleModel;
                self->subPhase++;
            }
        } else if (!(aimStatus & GEMEINSCHAFT_CHARGE_BROKEN)) {
            if (parts->chargeFrames != 0) {
                parts->chargeFrames--;
            } else {
                (*(int16_t *)&data->statusData.status) = aimStatus & ~GEMEINSCHAFT_CHARGING_SHOT;
                parts->fireCooldown = 90;
                parts->energyBall = (Model *)-1;
                PlaySoundAt(0x268, &self->position.coordinates);
            }
        } else if (parts->energyBall != (Model *)-1) {
            parts->energyBall->state = 2;
            PlaySoundAt(SOUND_GEMEINSCHAFT_ENERGY_BALL_BURST, &parts->energyBall->position.coordinates);
            PlaySoundAt(0x27a, &self->position.coordinates);
            (*(int16_t *)&data->statusData.status) &= ~(GEMEINSCHAFT_CHARGING_SHOT | GEMEINSCHAFT_CHARGE_BROKEN);
            parts->fireCooldown = 180;
            parts->energyBall = (Model *)-1;
        }
        if (parts->energyBall != (Model *)-1) {
            localPoint[0] = 0;
            localPoint[1] = -231;
            localPoint[2] = -222;
            TransformPointByModelPart(self, 1, localPoint, partPoint);
            parts->energyBall->position.components.x.value = partPoint[0] * 65536;
            parts->energyBall->position.components.y.value = partPoint[1] * 65536;
            parts->energyBall->position.components.z.value = partPoint[2] * 65536;
            parts->energyBall->rotation.heading = self->rotation.heading + data->headTurn;
        }
    } else if (!(aimStatus & GEMEINSCHAFT_BELOW_THIRD_LIFE)) {
        if (parts->fireCooldown == 0) {
            *(SavedRotation *)localPoint = *(SavedRotation *)&self->rotation;
            self->rotation.heading += data->headTurn;
            if (((uint32_t)IsInFacingArc((struct EntityBody *)self, &g_player.position.coordinates, 256) << 24)) {
                if (!((*(int16_t *)&data->statusData.status) & GEMEINSCHAFT_CHARGE_BROKEN)) {
                    (*(int16_t *)&data->statusData.status) |= GEMEINSCHAFT_CHARGING_SHOT;
                    parts->chargeFrames = 60;
                    self->subPhase = 0;
                    PlaySoundPanned(0x280, 0, 0);
                }
            } else if (((uint32_t)IsInFacingArc((struct EntityBody *)self, &g_player.position.coordinates, 768)
                        << 24) &&
                       !(short)((*(int16_t *)&data->statusData.status) & GEMEINSCHAFT_WIDE_ARC_SOUND_PLAYED)) {
                PlaySoundPanned(0x27e, 0, 0);
                (*(int16_t *)&data->statusData.status) |= GEMEINSCHAFT_WIDE_ARC_SOUND_PLAYED;
            }
            *(SavedRotation *)&self->rotation = *(SavedRotation *)localPoint;
        } else {
            parts->fireCooldown--;
        }
    }
}
