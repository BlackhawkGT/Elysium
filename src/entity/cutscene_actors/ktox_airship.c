#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "jagd_krabbe.h"
#include "ktox_airship_scenes.h"
#include "player_position_words.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800EEF68 */
void UpdateKtoxAirship_Stage3A(Model *self)
{
    int variant;
    EventScene *scene = &g_eventScene;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelVariant(self, &self->spawn.settings.spawnSetting) == 0) {
                RemoveModel(self);
                return;
            }
            variant = self->variant;
            self->collisionShape = &g_ktoxAirshipStage3ACollisionShape;
            self->airborne = 0;
            self->scale.z = 256;
            self->scale.y = 256;
            self->scale.x = 256;
            self->rotation.roll = 0;
            self->rotation.pitch = 0;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            switch (variant) {
                case 0:
                    self->velocity.z = -47;
                    break;
                case 1:
                    self->velocity.z = -47;
                    break;
                case 2:
                    self->velocity.z = -47;
                    break;
            }
            break;
        case 1:
            if (scene->cueTime == 386) {
                self->velocity.z = 0;
                switch (self->variant) {
                    case 0:
                        ENTITY_START_STATE(self, 2);
                        break;
                    case 1:
                        ENTITY_START_STATE(self, 3);
                        break;
                    case 2:
                        ENTITY_START_STATE(self, 4);
                        break;
                }
            }
            break;
        case 2:
            if (scene->cueTime == 486) {
                self->velocity.x = 8;
                self->velocity.z = -16;
                self->acceleration.x = 4;
                self->acceleration.z = -2;
                self->state = 5;
                self->spawn.settings.spawnSetting2 = 0;
            }
            break;
        case 3:
            if (scene->cueTime == 536) {
                self->velocity.x = -16;
                self->velocity.z = -16;
                self->acceleration.x = -4;
                self->acceleration.z = -2;
                self->state = 5;
                self->spawn.settings.spawnSetting2 = 0;
            }
            break;
        case 4:
            if (scene->cueTime == 586) {
                self->velocity.x = -16;
                self->velocity.y = -16;
                self->velocity.z = -16;
                self->acceleration.x = -4;
                self->acceleration.y = -2;
                self->acceleration.z = -2;
                self->state = 5;
                self->spawn.settings.spawnSetting2 = 0;
            }
            break;
        case 5:
            if ((signed char)self->spawn.settings.spawnSetting2 == 16) {
                self->state = 5;
            } else {
                self->spawn.settings.spawnSetting2++;
            }
            break;
        case 6:
            break;
    }
    self->velocity.x += self->acceleration.x;
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
}

/* 0x800EDEB0 */
void KtoxAirship_Stage02_FlyForwardOnCue(Model *self, void *data, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorCue) {
        case 0:
            if (scene->actorTimeData.actor.actorTime == 0)
                self->velocity.z = 0;
            break;
        case 1:
            if (scene->actorTimeData.actor.actorTime == 0)
                self->velocity.z = 8;
        case 2:
            if (scene->actorTimeData.actor.actorTime == 0)
                self->velocity.z = 8;
            break;
    }
    if (self->velocity.z != 0)
        MoveEntityLocal((struct EntityBody *)self, 0, 0, -self->velocity.z);
}

/* 0x800EDDE0 */
void UpdateKtoxAirship_Stage02(Model *self)
{
    int state = self->state;
    uint32_t *data = self->data.words;
    if (state == 0) {
        if (AttachEntityModelVariant(self, &self->variant) == 0) {
            RemoveModel(self);
            return;
        }
        ZeroWordRange(data, &data[3]);
        self->collisionShape = &g_ktoxAirshipStage02CollisionShape;
        self->airborne = 0;
        self->rotation.roll = 0;
        self->rotation.heading = 0;
        self->rotation.pitch = 0;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->scale.z = 256;
        self->scale.y = 256;
        self->scale.x = 256;
        ENTITY_START_STATE(self, 1);
    }
    g_ktoxAirshipStage02Scenes[(signed char)self->spawn.settings.spawnSetting](self, data, &g_eventScene);
}
