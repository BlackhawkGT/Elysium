#include "frame_counter.h"
#include "ps1_libc.h"
#include "drache_ships.h"
#include "entity.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "giwan_kuruguru.h"
#include "juraid.h"
#include "models_misc.h"
#include "player_struct.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "sound_names.h"
#include "entity_model_parts.h"
#include "giwan_attack.h"


/* 0x800E7F6C */
void Juraid_SkidWhileTurning(Actor *self)
{
    JuraidData *data = JURAID_DATA(self);
    if (self->subPhase == 0) {
        self->subPhase = 1;
        if (self->turnSpeed > 0) {
            self->turnSpeed = 48;
        } else {
            self->turnSpeed = -48;
        }
    }
    self->rotation.heading += self->turnSpeed;
    self->moveHeading += self->pitchSpeed;
    DecelerateToSpeedXZ(self, 384);
    data->timer--;
    if (data->timer <= 0) {
        ENTITY_START_PHASE(self, 3);
    }
    if ((g_frameCounter & 1) != 0) {
        data->spawnDust = 1;
    }
    if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
        if (abs(self->velocity.z) > 128) {
            PlaySoundAt(SOUND_JURAID_SKID, &self->position.coordinates);
            self->spawn.settings.spawnSetting4 = 10;
            return;
        }
    } else {
        --self->spawn.settings.spawnSetting4;
    }
}

/* 0x800EB638 */
void Giwan_StrikeWithAnimation7(Actor *self)
{
    GiwanData *data = GIWAN_DATA(self);
    int cues;
    PartPosition *modelPartPosition;
    uint32_t smashed;
    ShortVector strikePoint;
    cues = (signed char)self->animationEvents;
    if (self->subPhase == 0) {
        self->subPhase = 1;
        self->animation = 7;
    }
    modelPartPosition = GetModelPartPosition(self, 5);
    strikePoint.x = modelPartPosition->x;
    strikePoint.y = modelPartPosition->y + 150;
    strikePoint.z = modelPartPosition->z;
    if ((cues & 1) != 0) {
        Giwan_AddAttackHitSphere(self, &strikePoint.x, 180);
    }
    if ((cues & 2) != 0) {
        Giwan_SpawnExplosionBlast(0x81, modelPartPosition->x, self->position.components.y.parts.units + 16,
                                  modelPartPosition->z);
        PlaySoundAt(SOUND_GIWAN_STRIKE7_BLAST, &self->position.coordinates);
        StartCameraShakeAtShortPosition(7680, 768, 512, 4096, &strikePoint.x);
    }
    if ((cues & 4) != 0) {
        smashed = Giwan_SmashMapPieceWithShake(self, &strikePoint.x, 1);
        if (smashed != 0) {
            ENTITY_START_PHASE(self, 5);
            self->animation = 15;
            data->animationFrame = 65 - self->animationPose;
        }
    }
    Giwan_ReactToHit(self);
}

/* 0x800EB76C */
void Giwan_StrikeWithAnimation17(Actor *self)
{
    GiwanData *data = GIWAN_DATA(self);
    int cues;
    PartPosition *part5Position;
    PartPosition *part9Position;
    uint32_t smashedToo;
    uint32_t smashed;
    cues = (signed char)self->animationEvents;
    if (self->subPhase == 0) {
        self->subPhase = 1;
        data->targetHeading = 0;
        self->animation = 17;
    }
    part5Position = GetModelPartPosition(self, 5);
    part9Position = GetModelPartPosition(self, 9);
    if ((cues & 1) != 0) {
        Giwan_AddAttackHitSphere(self, &part9Position->x, 180);
        data->status |= GIWAN_STRIKING;
        if (data->targetHeading == 0) {
            PlaySoundAt(SOUND_GIWAN_STRIKE17, &self->position.coordinates);
            data->targetHeading = 1;
        }
    }
    if ((cues & 0x10) != 0) {
        Giwan_AddAttackHitSphere(self, &part5Position->x, 180);
    }
    if ((cues & 2) != 0) {
        Giwan_SpawnExplosionBlast(0x81, part9Position->x, self->position.components.y.parts.units + 16,
                                  part9Position->z);
        StartCameraShakeAtShortPosition(7680, 768, 512, 4096, &part9Position->x);
    }
    smashed = 0;
    if ((cues & 4) != 0) {
        smashed = Giwan_SmashMapPieceWithShake(self, &part9Position->x, 1);
    }
    if ((cues & 0x20) != 0) {
        smashedToo = Giwan_SmashMapPieceWithShake(self, &part5Position->x, 1);
        smashed |= smashedToo;
    }
    if (smashed != 0) {
        ENTITY_START_PHASE(self, 5);
        self->animation = 19;
        data->animationFrame = 36 - self->animationPose;
    }
    Giwan_ReactToHit(self);
}
