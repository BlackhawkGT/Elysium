#include "ps1_libc.h"
#include "angles.h"
#include "boss_functions.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "jagd_krabbe.h"
#include "klaymoor.h"
#include "minimap_runtime_state.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "render_data.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "klaymoor_calls.h"
#include "common_unit_work.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "stage_data.h"
#include "townsperson.h"
#include "world_functions.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"

/* 0x800E8F1C */
void Klaymoor_TrainScenes_WalkForward(Actor *self, void *data, EventScene *scene)
{
    if (scene->actorTimeData.actor.actorTime == 0) {
        self->animation = 1;
        self->velocity.z = 57;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -self->velocity.z);
}

/* 0x800ED960 */
uint32_t Klaymoor_TakeDamage(Actor *self)
{
    int result;
    uint32_t damage;
    uint16_t *hurtSounds;
    KlaymoorData *data = KLAYMOOR_DATA(self);
    damage = data->hit.flags & HIT_DAMAGE;
    if (damage != 0) {
        if (*(uint16_t *)&data->hitCooldown == 0) {
            result = rand();
            data->hitCooldown = ((uint16_t)result & 0x7f) + 300;
            hurtSounds = (uint16_t *)&g_klaymoorHurtSounds;
            PlaySoundAt((uint32_t)hurtSounds[rand() & 3], &self->position.coordinates);
        }
        self->tint = ENTITY_TINT_FLASH;
        result = AddEntityLife(self, -damage);
        if (result != 0) {
            return 0xffffffff;
        }
    }
    return 0;
}

/* 0x800EE170 */
void Klaymoor_NinoRuins_Variant3_FallAndLand(Actor *self)
{
    int i;
    Unit *debris;
    uint32_t seed;
    switch (self->step) {
        case 0:
            self->velocity.y = 128;
            self->step++;
            break;
        case 1:
            self->velocity.y += 48;
            if (self->velocity.y > 768) {
                self->velocity.y = 768;
            }
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
    i = TestEntityMapCollision(self);
    if (i < 0) {
        MoveEntityWithMapCollision((struct EntityBody *)self);
        StartCameraShake(CAMERA_SHAKE_FORCE, 2048, 64);
        StartVibration(0x601, 0x618e0);
        i = 0;
        do {
            debris = CreateCommonUnit();
            if (debris != 0) {
                debris->flags = 1;
                *(uint32_t *)&debris->type = 0x1a0003;
                debris->spawnFlags |= SPAWN_LATE_UPDATE;
                debris->position.x = self->position.components.x.parts.units;
                debris->position.y = self->position.components.y.parts.units;
                debris->position.z = self->position.components.z.parts.units;
                seed = NEXT_RANDOM2();
                debris->spawn.values.spawnValue = (i << 8) + (seed & 0xff);
                debris->spawn.values.spawnValue2 = 0;
            }
            i++;
        } while (i < 16);
        self->animation = 30;
        self->previousAnimation = ANIMATION_NONE;
        self->animationPose = 0;
        ENTITY_SET_STATE(self, 2);
    }
}

/* 0x800E8F64 */
void Klaymoor_TrainScenes_WalkInAndTalk(Actor *self, void *data, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            self->animation = 1;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 57;
            self->turnSpeed = 0;
            self->step = 0;
            break;
        case 24:
            scene->actorTimeData.actor.speaker = 3;
            self->velocity.z = 40;
            self->step = 1;
            break;
        case 48:
            self->animation = 2;
            self->velocity.z = 29;
            break;
        case 61:
            self->velocity.z = 0;
            self->turnSpeed = 9;
            break;
        case 102:
            self->animation = 3;
            break;
        case 122:
            scene->actorTimeData.actor.speaker = 3;
            break;
        case 405:
        case 640:
        case 743:
            scene->actorTimeData.actor.speaker = 2;
            break;
        case 98:
        case 385:
        case 620:
        case 715:
        case 858:
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 585:
            self->animation = 4;
            self->turnSpeed = -14;
            self->step = 2;
            break;
        case 613:
            self->animation = 5;
            break;
    }
    switch (self->step) {
        case 1:
            if ((self->turnSpeed == 0) ||
                (self->rotation.heading = self->rotation.heading + self->turnSpeed, self->rotation.heading < 3456)) {
                break;
            }
            self->rotation.heading = 3456;
            self->turnSpeed = 0;
            self->step = 0;
            break;
        case 2:
            if (((self->turnSpeed == 0)) || (self->rotation.heading = self->rotation.heading + self->turnSpeed,
                                             ANGLE_270 < self->rotation.heading)) {
                break;
            }
            self->rotation.heading = ANGLE_270;
            self->turnSpeed = 0;
            self->step = 0;
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -self->velocity.z);
}

/* 0x800ED210 */
void Klaymoor_NinoRuins_SignalProjectiles(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    char currentPhase;
    int random;
    KlaymoorData *data = KLAYMOOR_DATA(self);
    currentPhase = self->phase;
    switch ((uint8_t)currentPhase) {
        case 0:
            data->status = 0x20;
            ENTITY_START_PHASE(self, 1);
            self->animation = 14;
            random = rand();
            data->timer = ((uint16_t)random & 0x1f) + 5;
            PlaySoundAt(SOUND_KLAYMOOR_SIGNAL_PROJECTILES_START, &self->position.coordinates);
            break;
        case 1:
            if (*(signed char *)&self->animationStatus < 0 && --data->timer == 0) {
                self->animation = 15;
                self->phase++;
                RaiseAreaSignal((uint32_t)data->areaSignal, 1);
                return;
            }
            break;
        case 2:
            if (((*(signed char *)&self->animationStatus < 0))) {
                ENTITY_START_STATE(self, 1);
                return;
            }
            break;
    }
}

uint16_t g_klaymoorHurtSounds[4] = {
    0x1ED,
    0x1EE,
    0x1EF,
    0x1F0,
};

/* 0x800ED310 */
void Klaymoor_NinoRuins_SweepTwinBeams(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    KlaymoorData *data = (KlaymoorData *)&self->data;
    PartPosition *partPosition;
    Model *model;
    int i;
    switch (self->phase) {
        case 0:
            data->status = 0x20;
            ENTITY_START_PHASE(self, 1);
            self->animation = 16;
            break;
        case 1:
            if ((signed char)self->animationPose == 0x14)
                PlaySoundAt(0x1f9, &self->position.coordinates);
            if ((signed char)self->animationStatus < 0) {
                self->phase++;
                data->timer = 48;
                partPosition = GetModelPartPosition(self, 0);
                for (i = 0; i < 2; i++) {
                    data->linkedModelIds[i] = -1;
                    model = CreateStageModel();
                    if (model == 0)
                        break;
                    data->linkedModelIds[i] = model->index;
                    model->flags = 1;
                    model->type = 0x56;
                    model->subPhase = 30;
                    model->variant = 1;
                    model->position.components.x.parts.units = partPosition->x;
                    model->position.components.y.parts.units = partPosition->y;
                    model->position.components.z.parts.units = partPosition->z;
                    model->rotation.pitch = 0;
                    model->rotation.heading = (i << 11) + (int16_t)(self->rotation.heading + ANGLE_90);
                    model->rotation.roll = 0;
                    model->pitchSpeed = i << 10;
                    model->pitchAcceleration = 128;
                    model->turnSpeed = 0;
                    model->turnAcceleration = 8;
                    if (i != 0) {
                        *(int16_t *)&model->pitchAcceleration = -128;
                        *(int16_t *)&model->turnAcceleration = -8;
                    }
                    PlaySoundAt(SOUND_KLAYMOOR_BEAM, &model->position.coordinates);
                }
            }
            break;
        case 2:
            Klaymoor_TestLinkedEntityPaths(self);
            if (--data->timer == 0) {
                ENTITY_START_PHASE(self, 3);
                self->animation = 17;
                for (i = 0; i < 2; i++) {
                    if (data->linkedModelIds[i] < 0)
                        break;
                    ((EntityHeader *)GetEntityByHandle(data->linkedModelIds[i]))->state = 2;
                }
            }
            break;
        case 3:
            if ((signed char)self->animationStatus < 0)
                ENTITY_START_STATE(self, 1);
            break;
    }
}
