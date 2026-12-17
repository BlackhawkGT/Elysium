#include "character_functions.h"
#include "drache_ships.h"
#include "entity.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "main_resource_sound_dispatch.h"
#include "models_misc.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "tanks.h"
#include "townsperson.h"
#include "world_functions.h"
#include "townsperson_city_scene.h"

/* 0x800EA114 */
void Townsperson_KitoCutsceneWalkVariant11(Actor *self, EventScene *scene)
{
    TownspersonSceneWalkerData *data = TOWNSPERSON_SCENE_WALKER_DATA(self);
    uint8_t phase;
    int attached;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelVariant(self, &self->variant);
            if (attached == 0) {
                RemoveActor(self);
            } else {
                self->collisionShape = &g_townspersonKitoWalkCollisionShape;
                ZeroWordRange(&self->data, &self->data.words[7]);
                ENTITY_START_STATE(self, 1);
                self->animation = 2;
                self->previousAnimation = ANIMATION_NONE;
                data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                self->velocity.z = -256;
                AppoAndDah_ResetFace(self);
            }
            return;
        case 1:
            if (self->phase == 0) {
                MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
                if (scene->cueTime == 30) {
                    self->animation = 0;
                    data->animationFlags |= TOWNSPERSON_HOLD_ANIMATION;
                    self->phase = 1;
                }
            }
            if (scene->cue == 1) {
                ENTITY_START_STATE(self, 2);
                return;
            }
            break;
        case 2:
            switch (self->phase) {
                case 0:
                    FIObjectPlaced(self); /* frame interpolation */
                    self->position.components.x.parts.units = 1472;
                    self->position.components.y.parts.units = -640;
                    self->position.components.z.parts.units = 256;
                    self->rotation.heading = 3232;
                    self->phase = 1;
                case 1:
                    if (IsGameFlagSet(0x592) != 0) {
                        self->animation = 3;
                        self->previousAnimation = ANIMATION_NONE;
                        data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                        ClearGameFlag(0x592);
                    }
            }
            if (scene->cue == 2) {
                ENTITY_START_STATE(self, 3);
                return;
            }
            break;
        case 3:
            phase = self->phase;
            switch (phase) {
                case 0:
                    if (scene->cueTime == 3) {
                        self->phase = 1;
                    }
                    break;
                case 1:
                    self->velocity.z = -384;
                    self->animation = 2;
                    data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                    self->phase = 2;
                case 2:
                    TurnEntityToward((EntityBody *)self, 1376, 512);
                    MovePositionAtHeading(&self->position.coordinates, 1376, 0, 0, self->velocity.z);
                    break;
            }
            if (scene->cue == 3) {
                ENTITY_START_STATE(self, 4);
            }
            return;
        case 4:
            return;
    }
}
