#include "balfura_geetz_gatz_data.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "entity.h"
#include "entity_allocators.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "jagd_krabbe.h"
#include "minimap_runtime_state.h"
#include "packet_tags.h"
#include "player_position_words.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800EAFB4 */
void Gatz_SulphurBottomScene_SpawnYuna(Actor *self)
{
    Actor *yuna;
    yuna = CreateActor();
    if (yuna != 0) {
        yuna->type = 0x2f;
        yuna->flags |= (ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN | ENTITY_COMBINE_MATRIX);
        yuna->subtype = 0;
        yuna->variant = self->variant;
        yuna->statsRow = 0;
        yuna->spawn.spawnSettings = 0;
        yuna->previousPosition = self->position.coordinates;
        yuna->position.coordinates = yuna->previousPosition;
        yuna->rotation.roll = 0;
        yuna->rotation.heading = 0;
        yuna->rotation.pitch = 0;
        SAVE_PREVIOUS_FACING(yuna);
        yuna->spawn.settings.spawnSetting = self->index;
        self->spawn.settings.spawnSetting = yuna->index;
    }
}

/* 0x800EAE58 */
void Gatz_SulphurBottomScene_DriftAndReturnOnCues(Actor *self, EventScene *scene)
{
    int attached;
    GatzSceneData *data = GATZ_SCENE_DATA(self);
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_gatzSulphurBottomSceneCollisionShape;
            ZeroWordRange(&self->data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 1;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            data->animationFrame = 0;
            Gatz_SulphurBottomScene_SpawnYuna(self);
            break;
        case 1:
            switch (scene->cueTime) {
                case 161:
                    self->animation = 0;
                    data->animationFrame = 0;
                    self->rotation.roll = 128;
                    return;
                case 191:
                    self->acceleration.x = 16;
                    self->acceleration.y = 12;
                    self->acceleration.z = -8;
                    return;
                case 261:
                    self->animation = 1;
                    data->animationFrame = 0;
                    self->rotation.roll = 64;
                    self->position.components.x.value = 0;
                    self->position.components.y.value = -0x4000000;
                    self->position.components.z.value = 0;
                    self->velocity.z = 0;
                    self->velocity.y = 0;
                    self->velocity.x = 0;
                    self->acceleration.z = 0;
                    self->acceleration.y = 0;
                    self->acceleration.x = 0;
                    return;
            }
            break;
    }
}

/* 0x800EB074 */
void Gatz_SulphurBottomScene_SpawnSidePointUnits(Actor *self)
{
    uint32_t i;
    uint32_t flashSize;
    uint32_t packedY;
    LongVector point;
    Unit *unit;
    uint32_t *packet;
    GatzSceneData *data = GATZ_SCENE_DATA(self);

    if ((data->frameCount & 3) <= 1) {
        flashSize = (2 - (data->frameCount & 3)) << 22;
        packet = g_nextEffectPacket;
        for (i = 0; i < 2; i++) {
            point = RotateVectorYXZ(&self->rotation, i == 0 ? 1024 : -1024, 0, -4928);
            point.x += self->position.components.x.value;
            point.y += self->position.components.y.value;
            point.z += self->position.components.z.value;
            if ((data->frameCount & 3) == 0) {
                unit = CreateStageUnit();
                if (unit != 0) {
                    unit->flags = 3;
                    unit->type = 0xf;
                    unit->variant = 7;
                    unit->position.x = point.x >> 16;
                    unit->position.y = point.y >> 16;
                    unit->position.z = point.z >> 16;
                    unit->extra.stopDistance = 0;
                    unit->spawn.settings.spawnSetting = self->index;
                    unit->spawn.settings.spawnSetting2 = 0;
                    unit->spawn.settings.spawnSetting3 = 0;
                    unit->spawn.settings.spawnSetting4 = 0;
                    PlaySoundAtShortPosition(SOUND_BUSTER_SHOT, &unit->position.x);
                }
            }
            packet[1] = 0xf0c04040;
            packet[3] = 0x22000000;
            packedY = (uint32_t)(int16_t)(point.y >> 16) << 16;
            packet[2] = (point.x >> 16 & 0xffff) | packedY;
            packet[4] = 0x20000 | (point.z >> 16 & 0xffff);
            packet[5] = flashSize;
            packet[0] = 0x4000;
            packet += 6;
        }
        g_nextEffectPacket = packet;
    }
}

/* 0x800EA7EC */
void Gatz_SulphurBottomScene_FlyInOnCue5(Actor *self, EventScene *scene)
{
    GatzSceneData *data = (GatzSceneData *)&self->data;
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_gatzSulphurBottomSceneCollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 1;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            data->animationFrame = 0;
            Gatz_SulphurBottomScene_SpawnYuna(self);
            self->position.components.x.parts.units = -1024;
            self->position.components.y.parts.units = -512;
            self->rotation.roll = 128;
            data->frameCount = 0;
            break;
        case 1:
            if (scene->cue == 5) {
                switch (self->step) {
                    case 0:
                        self->velocity.x = -1024;
                        self->acceleration.x = 32;
                        self->velocity.y = -512;
                        self->acceleration.y = 16;
                        self->step = 1;
                    case 1:
                        if (self->velocity.x == -64) {
                            self->velocity.x = -64;
                            self->acceleration.x = 0;
                            self->velocity.y = -32;
                            self->acceleration.y = 0;
                            self->step = 2;
                        }
                    case 2:
                        if (self->position.components.x.parts.units >= 0) {
                            self->position.components.x.value = 0;
                            self->position.components.y.value = -0x4000000;
                            self->velocity.x = 0;
                            self->velocity.y = 0;
                            self->acceleration.x = 0;
                            self->acceleration.y = 0;
                            self->step = 3;
                        }
                        break;
                }
            } else {
                ENTITY_START_STATE(self, 2);
            }
            break;
        case 2:
            if (scene->cue != 6) {
                ENTITY_START_STATE(self, 3);
            }
            break;
        case 3:
            if (scene->cue == 7 && self->step == 0) {
                self->acceleration.x = 16;
                self->acceleration.y = 12;
                self->acceleration.z = -8;
                self->step++;
            }
            break;
    }
}
