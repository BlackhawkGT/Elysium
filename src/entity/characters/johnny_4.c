#include "scene_entity_functions.h"
#include "johnny_defense_platform_functions.h"
#include "game_macros.h"
#include "game_functions.h"
#include "fixed_point.h"
#include "angles.h"
#include "entity.h"

/* 0x800EFD64 */
void Johnny_DefensePlatform_JumpOntoLinkedModel(Actor *self)
{
    int turnLeft;
    uint32_t landed;
    Model *linkedModel;
    int awayFromPlayer;
    JohnnyDefensePlatformData *data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    EntityPosition *position = &self->position.coordinates;
    EntityPosition goal = {0}; /* original stack */

    goal.x.parts.units = data->goalX;
    goal.z.parts.units = data->goalZ;
    GetHeadingTo(&goal, position);
    switch (self->phase) {
        case 0:
            self->animation = 2;
            data->status = 0x18;
            self->velocity.z = -320;
            self->headTurnData.running = 1;
            ENTITY_START_PHASE(self, 1);
        case 1:
            turnLeft = TurnEntityToward((EntityBody *)self, ANGLE_270, 64);
            if (turnLeft + 64U <= 128) {
                self->rotation.heading = ANGLE_270;
                ENTITY_START_PHASE(self, 2);
            }
            awayFromPlayer = Johnny_DefensePlatform_IsLinkedModelAwayFromPlayer(self, data);
            if (awayFromPlayer == 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
        case 2:
            self->animation = 11;
            self->velocity.y = -512;
            self->velocity.z = 0;
            ENTITY_START_PHASE(self, 3);
            return;
        case 3:
            if (*(signed char *)&self->animationPose == 9) {
                self->airborne = 1;
                data->status |= JOHNNY_DEFENSE_PLATFORM_BOUNCES;
                ENTITY_START_PHASE(self, 4);
                return;
            }
            break;
        case 4:
            landed = Johnny_DefensePlatform_Bounce(self, self->rotation.heading);
            if (landed != 0 && self->velocity.y > 0) {
                self->step = 7;
                ENTITY_RESET_PHASE(self);
            }
            if ((((self->touchedEntity == 0) &&
                  (linkedModel = Johnny_DefensePlatform_GetLinkedModel(self), linkedModel != 0)) &&
                 ((unsigned int)(-self->position.components.y.parts.units +
                                 linkedModel->position.components.y.parts.units + 236) < 32)) &&
                (*(signed char *)&linkedModel->spawn.settings.spawnSetting2 == 0)) {
                linkedModel->spawn.settings.spawnSetting2 = 2;
                data->status &= ~JOHNNY_DEFENSE_PLATFORM_BOUNCES;
                ENTITY_START_PHASE(self, 5);
                PlaySoundAt(0x19a, &self->position.coordinates);
                return;
            }
            break;
        case 5:
            self->animation = 12;
            ENTITY_START_PHASE(self, 6);
        case 6:
            linkedModel = Johnny_DefensePlatform_GetLinkedModel(self);
            if (linkedModel != 0) {
                if (*(signed char *)&linkedModel->spawn.settings.spawnSetting2 == 0) {
                    self->step = 7;
                    ENTITY_RESET_PHASE(self);
                }
                if (self->touchedEntity != 0) {
                    if (*(signed char *)&linkedModel->spawn.settings.spawnSetting2 == 2) {
                        linkedModel->spawn.settings.spawnSetting2 = 0;
                    }
                    self->step = 7;
                    ENTITY_RESET_PHASE(self);
                }
            }
    }
}
