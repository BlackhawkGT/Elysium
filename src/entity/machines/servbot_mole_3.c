#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "game_macros.h"
#include "drache_ships.h"
#include "glyde_drache_drops.h"
#include "random.h"
#include "angles.h"
#include "struct_copies.h"
#include "scene_actors.h"
#include "flag_names.h"
#include "machines_small.h"
#include "servbot_mole.h"

/* 0x800F5310 */
void ServbotMole_SteerAroundEdge(Actor *self)
{
    uint32_t floorResult;
    int angleDiff;
    uint32_t random;
    EntityPosition previousPosition;
    switch (self->phase) {
        case 0:
            self->velocity.z = -128;
            random = NEXT_RANDOM2();
            g_servbotMoleData->timer = (random & 0xf) + 15;
            self->phase++;
        case 1:
            MoveEntityByRotation((struct EntityBody *)self, 0, 0, self->velocity.z);
            previousPosition = self->position.coordinates;
            floorResult = ServbotMole_StickToFloor(self, 2);
            if (floorResult == 2) {
                g_servbotMoleData->moveHeading = (short)GetHeadingTo(&previousPosition, &self->position.coordinates);
                if (ShortestAngleDelta12(self->rotation.heading, g_servbotMoleData->moveHeading) < 0) {
                    self->turnSpeed = 48;
                } else {
                    self->turnSpeed = -48;
                }
                self->phase++;
                break;
            }
            self->phase = 3;
            break;
        case 2:
            MoveEntityByRotation((struct EntityBody *)self, 0, 0, self->velocity.z);
            floorResult = ServbotMole_StickToFloor(self, 2);
            if (floorResult == 2) {
                self->rotation.heading += self->turnSpeed;
            } else {
                self->rotation.heading -= self->turnSpeed;
                self->phase++;
            }
            break;
        case 3:
            MoveEntityByRotation((struct EntityBody *)self, 0, 0, self->velocity.z);
            floorResult = ServbotMole_StickToFloor(self, 2);
            if (floorResult == 2) {
                random = NEXT_RANDOM2();
                g_servbotMoleData->timer = (random & 0xf) + 15;
            }
            angleDiff = ShortestAngleDelta12(g_servbotMoleData->moveHeading, g_servbotMoleData->headingToPlayer);
            if (--g_servbotMoleData->timer == 0) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            } else {
                if (angleDiff < 0) {
                    angleDiff = -angleDiff;
                }
                if (angleDiff > 1024) {
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                }
            }
            break;
        default:
            break;
    }
    SpawnAnimatedSpriteAtRandomGroundSpot(self);
}
