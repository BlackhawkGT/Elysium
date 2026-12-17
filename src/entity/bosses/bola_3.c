#include "entity_views.h"
#include "entity_helpers.h"
#include "angles.h"
#include "bola_kon.h"
#include "bola_calls.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "sound_names.h"
#include "boss_functions.h"
#include "entity_allocators.h"

/* 0x800F408C */
void Bola_StartMotion1AtRestHeight(Actor *self, BolaData *data)
{
    Bola_StartMotion1WithSound(self, data);
    self->position.components.y.parts.units = -256;
    self->velocity.y = 0;
}

/* 0x800F338C */
void Bola_Variant0_LeapAtPlayer(Actor *self)
{
    Player *player = &g_player;
    BolaData *data;
    SceneObject *impact;
    int distance;

    data = (BolaData *)&self->data;
    switch (self->phase) {
        case 0:
            data->status = 0x13;
            data->bobMode = 1;
            self->animation = 0;
            ENTITY_START_PHASE(self, 1);
            return;
        case 1:
            TurnEntityTowardPoint(self, &player->position.coordinates, 128);
            if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                ENTITY_START_PHASE(self, 2);
            }
            return;
        case 2:
            TurnEntityTowardPoint(self, &player->position.coordinates, 128);
            if (self->subPhase == 0) {
                self->animation = 7;
                data->waitTimer = 75;
                self->subPhase = 1;
                return;
            }
            if (data->waitTimer != 0) {
                data->waitTimer--;
            }
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) && data->waitTimer == 0) {
                ENTITY_START_PHASE(self, 3);
            }
            return;
        case 3: {
            EntityPosition *position;
            self->animation = 1;
            data->volleysInARow = 0;
            data->bobMode = 0;
            position = &self->position.coordinates;
            distance = GetDistanceXZ(position, &player->position.coordinates);
            if (distance > 512) {
                self->velocity.z = -512;
                self->velocity.y = CalcArcSpeedY(position, &player->position.coordinates, 512, 64, 1024);
            } else if (distance < 256) {
                self->velocity.z = 0;
                self->velocity.y = -1024;
            } else {
                self->velocity.z = -160;
                self->velocity.y = CalcArcSpeedY(position, &player->position.coordinates, 160, 64, 512);
            }
            ENTITY_START_PHASE(self, 4);
            return;
        }
        case 4:
            if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                self->animation = 2;
                PlaySoundAt(SOUND_BOLA_JUMP, &self->position.coordinates);
                ENTITY_START_PHASE(self, 5);
            }
            return;
        case 5:
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += 64;
            if (self->velocity.y >= 0) {
                self->animation = 3;
                ENTITY_START_PHASE(self, 6);
                data->status |= BOLA_ARM_ATTACK;
            }
            return;
        case 6: {
            EntityPosition *position;
            if (!(data->contact & 2)) {
                MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
                self->velocity.y += 64;
                if (self->subPhase == 0 && self->position.components.y.parts.units >= -448) {
                    self->animation = 12;
                    self->subPhase = 1;
                }
                return;
            }
            ENTITY_START_PHASE(self, 7);
            self->animation = 5;
            position = &self->position.coordinates;
            StartCameraShakeAt(7680, 768, 512, 4096, position);
            impact = CreateStageObject();
            if (impact != 0) {
                impact->flags = 1;
                impact->spawnFlags |= 2;
                impact->type = 3;
                impact->variant = 9;
                impact->spawn.settings.spawnSetting = 1;
                impact->spawn.settings.spawnSetting2 = 0;
                impact->position.coordinates = *position;
            }
            PlaySoundAt(SOUND_BOLA_LAND, position);
            return;
        }
        case 7:
            if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                ENTITY_START_PHASE(self, 8);
            }
            return;
        case 8:
            self->animation = 6;
            self->velocity.y = -512;
            self->velocity.z = 256;
            Bola_StartMotion1WithSound(self, data);
            data->ringCountData.ringCount = 0;
            data->status = (data->status & ~BOLA_NO_HIT_SHAPES) | BOLA_HARMLESS;
            ENTITY_START_PHASE(self, 9);
        case 9:
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += 32;
            if (self->velocity.y >= 0) {
                self->velocity.z += 64;
            }
            /* The fade tests brightness 26 through 0 before changing the state. */
            if ((int32_t)(0x1115c0u << data->brightness) < 0) {
                BolaShared_SpawnDustPuff(self, self->rotation.heading + ANGLE_180, 0x10);
                data->ringCountData.ringCount++;
            }
            if (Bola_FadeOutParts(self, data) != 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
            return;
    }
}
