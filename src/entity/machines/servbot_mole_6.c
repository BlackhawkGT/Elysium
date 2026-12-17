#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "servbot_mole.h"

/* 0x800F5020 */
void ServbotMole_TurnAndApproachPlayer(Actor *self)
{
    int result;
    int turnSpeed;
    switch (self->phase) {
        case 0:
            self->velocity.z = -128;
            self->turnSpeed = 48;
            self->phase++;
        case 1:
            turnSpeed = self->turnSpeed;
            result = TurnEntityToward((struct EntityBody *)self, g_servbotMoleData->headingToPlayer, turnSpeed);
            if (result < 0) {
                if (-TurnEntityToward((struct EntityBody *)self, g_servbotMoleData->headingToPlayer, self->turnSpeed) <=
                    turnSpeed) {
                    self->phase++;
                }
                break;
            } else {
                if (turnSpeed <
                    TurnEntityToward((struct EntityBody *)self, g_servbotMoleData->headingToPlayer, self->turnSpeed)) {
                    break;
                }
            }
            self->phase++;
            break;
        case 2:
            TurnEntityToward((struct EntityBody *)self, g_servbotMoleData->headingToPlayer, self->turnSpeed);
            MoveEntityByRotation((struct EntityBody *)self, 0, 0, self->velocity.z);
            result = ServbotMole_StickToFloor(self, 2);
            if (g_servbotMoleData->playerDistance <= 1536) {
                self->step = 5;
                ENTITY_RESET_PHASE(self);
            }
            if (result == 2) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
                break;
            }
            break;
    }
    SpawnAnimatedSpriteAtRandomGroundSpot(self);
}

/* 0x800F5198 */
void ServbotMole_UnusedTurnAndApproachPlayer(Actor *self)
{
    int result;
    int turnSpeed;
    switch (self->phase) {
        case 0:
            self->velocity.z = -128;
            self->turnSpeed = 48;
            self->phase++;
        case 1:
            turnSpeed = self->turnSpeed;
            result = TurnEntityToward((struct EntityBody *)self, g_servbotMoleData->headingToPlayer, turnSpeed);
            if (result < 0) {
                if (-TurnEntityToward((struct EntityBody *)self, g_servbotMoleData->headingToPlayer, self->turnSpeed) <=
                    turnSpeed) {
                    self->phase++;
                }
                break;
            } else {
                if (turnSpeed <
                    TurnEntityToward((struct EntityBody *)self, g_servbotMoleData->headingToPlayer, self->turnSpeed)) {
                    break;
                }
            }
            self->phase++;
            break;
        case 2:
            TurnEntityToward((struct EntityBody *)self, g_servbotMoleData->headingToPlayer, self->turnSpeed);
            MoveEntityByRotation((struct EntityBody *)self, 0, 0, self->velocity.z);
            result = ServbotMole_StickToFloor(self, 2);
            if (g_servbotMoleData->playerDistance <= 1536) {
                self->step = 5;
                ENTITY_RESET_PHASE(self);
            }
            if (result == 2) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
                break;
            }
            break;
    }
    SpawnAnimatedSpriteAtRandomGroundSpot(self);
}
