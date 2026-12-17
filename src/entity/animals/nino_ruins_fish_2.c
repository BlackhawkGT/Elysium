#include "angles.h"
#include "cannon_fish_snowlbit.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "nino_ruins_fish_scales.h"
#include "player_struct.h"
#include "random.h"

/* 0x800EEC0C */
void NinoRuinsFish_SwimAround(Actor *self)
{
    NinoRuinsFishData *data = (NinoRuinsFishData *)&self->data;
    EntityPosition *position;
    EntityPosition *playerPosition;
    uint32_t otherHeading;
    uint32_t found;
    EntityBody *entity;
    int i;
    int turn;
    int distance;
    uint32_t heading;
    uint16_t *nearbyLink;

    if (self->phase == 0) {
        data->status = 0x40;
        self->phase = 1;
        self->animation = 0;
        data->animationStartFrame = 0;
        *(uint32_t *)&self->velocity = 0;
        self->velocity.z = -128;
        self->acceleration.z = 0;
        data->timer = 16;
    }
    data->timer--;
    if (data->timer == 0) {
        NEXT_RANDOM2();
        i = g_randomSeed & 0xff;
        data->timer = i + 16;
        if ((i & 1) != 0) {
            self->rotation.heading += i;
        } else {
            self->rotation.heading -= i;
        }
        data->status &= ~(NINO_RUINS_FISH_DARTING | NINO_RUINS_FISH_STARTLED);
    }
    if ((data->status & NINO_RUINS_FISH_DARTING) == 0) {
        nearbyLink = &data->targetLink;
        found = FindEntityInNearbyCells((EntityBody *)self, nearbyLink, 0);
        if (found != 0) {
            entity = (EntityBody *)GetEntityFromLink(*nearbyLink);
            self->rotation.heading = -self->rotation.heading;
            if (entity->velocity.z < self->velocity.z) {
                self->velocity.z = -224;
                self->acceleration.z = 96;
            }
            data->timer = 16;
            data->status |= NINO_RUINS_FISH_DARTING;
        }
        playerPosition = &g_player.position.coordinates;
        distance = GetDistanceXZ(playerPosition, &self->position.coordinates);
        if (distance < 256) {
            if (g_player.animation != 0) {
                heading = GetHeadingTo(playerPosition, &self->position.coordinates);
                self->rotation.heading = -heading;
                self->velocity.z = -512;
                self->acceleration.z = 384;
                data->timer = 16;
                data->status |= NINO_RUINS_FISH_DARTING | NINO_RUINS_FISH_STARTLED;
            }
        } else {
            i = 16;
            position = &self->position.coordinates;
            while (i != 0) {
                i--;
                if ((signed char)g_effects[i].flags != 0 &&
                    (distance = GetDistanceXZ(&g_effects[i].position.coordinates, position), distance < 256)) {
                    heading = GetHeadingTo(&g_effects[i].position.coordinates, position);
                    otherHeading = (uint16_t)g_effects[i].rotation.heading;
                    turn = (otherHeading & ANGLE_MASK) - (heading & ANGLE_MASK);
                    if (turn + 2048U > 4096) {
                        turn = (-turn ^ 0xfffU) + 1;
                    }
                    if (turn < 0) {
                        self->rotation.heading = otherHeading - ANGLE_90;
                    } else {
                        self->rotation.heading = otherHeading + ANGLE_90;
                    }
                    self->velocity.z = -896;
                    self->acceleration.z = 768;
                    data->timer = 16;
                    data->status |= NINO_RUINS_FISH_DARTING | NINO_RUINS_FISH_STARTLED;
                    break;
                }
            }
        }
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    if (self->acceleration.z > 0) {
        self->acceleration.z -= 8;
        self->velocity.z += 8;
    }
}
