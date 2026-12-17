#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "mammoo.h"
#include "mammoo_pits_steps.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"

/* 0x800EFF68 */
void Mammoo_CalincaRuinsPits_MoveAroundLinkedEntity(Actor *self)
{
    MammooData *data = MAMMOO_DATA(self);
    uint32_t choice;
    int strayed;
    EntityBody *entity;
    int floorResult;
    entity = (EntityBody *)GetEntityFromLink(data->work.pits.nearbyLink);
    choice = data->work.pits.nearbyLink;
    strayed = 0;
    switch (self->phase) {
        case 0:
            data->work.home.y = 120;
            ChooseRelativeMoveDirection(self, &data->work.pits.nearbyLink);
            if ((data->work.pits.status & MAMMOO_CHARGING) != 0) {
                self->animation = 10;
                self->turnSpeed = 112;
            } else {
                self->animation = 9;
                self->turnSpeed = 64;
            }
            if ((choice & RELATIVE_MOVE_FLANK) != 0) {
                data->work.pits.goalHeading = (short)GetFlankHeading(self, entity, &data->work.pits.nearbyLink, 512);
            } else {
                data->work.pits.goalHeading = self->rotation.heading;
            }
            self->phase++;
            break;
        case 1:
            if (TurnEntityToward((struct EntityBody *)self, data->work.pits.goalHeading, self->turnSpeed) != 0) {
                break;
            }
            if ((data->work.pits.status & MAMMOO_CHARGING) != 0) {
                self->velocity.z = -960;
                self->animation = 3;
            } else {
                self->velocity.z = -512;
                self->animation = 1;
            }
            self->phase++;
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            if (Mammoo_PickClosestTarget(self, 384, 1792) != 0) {
                goto hit;
            }
            break;
    }
    if ((signed char)entity->flags == 0 ||
        (uint32_t)(entity->position.components.x.parts.units - self->position.components.x.parts.units + 1024) > 2048 ||
        (uint32_t)(entity->position.components.z.parts.units - self->position.components.z.parts.units + 1024) > 2048) {
        strayed = 1;
    }
    data->work.home.y--;
    if (data->work.home.y == 0) {
        strayed = 1;
    }
    if (strayed) {
        if ((choice & 8) != 0) {
        hit:
            self->animation = 6;
            self->step = 5;
            ENTITY_RESET_PHASE(self);
        } else {
            Mammoo_CalincaRuinsPits_ChooseHeadingOrLeap(self);
        }
    }
    floorResult = Mammoo_CalincaRuinsPits_StickToFloor(self, 2);
    if (floorResult == 2) {
        self->velocity.z = 256;
        self->animation = 8;
        ENTITY_RESET_PHASE(self);
        if (CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 384, 2560) == 1) {
            self->step = 3;
        } else {
            self->step = 8;
        }
        StartCameraShakeAt(24576, 1280, 0, 1536, &self->position.coordinates);
        return;
    }
    if (floorResult == 1) {
        self->acceleration.y = 96;
        self->velocity.y = 0;
        self->animation = 15;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}
