#include "frame_counter.h"
#include "ps1_libc.h"
#include "angles.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "mammoo.h"
#include "mammoo_combat.h"
#include "random.h"
#include "player_struct.h"
#include "player.h"
#include "rush_mammoo_charge.h"
#include "rush_mammoo_reactions.h"
#include "rush_mammoo_update.h"

/* 0x800F1A74 */
void RushMammoo_ApproachThenPickMove(Actor *self)
{
    RushMammooData *data = RUSH_MAMMOO_DATA(self);
    uint8_t nextMoves[8] = { 0, 0, 1, 1, 2, 3, 3, 4 };
    switch (self->phase) {
        case 0:
            data->timer = (NEXT_RANDOM2() & 0xf) + 30;
            self->velocity.z = -256;
            self->animation = 15;
            self->turnSpeed = 24;
            self->phase++;
        case 1:
            if (TurnEntityToward((struct EntityBody *)self, data->headingToPlayer, self->turnSpeed) < 0) {
                TurnEntityToward((struct EntityBody *)self, data->headingToPlayer, self->turnSpeed);
            } else {
                TurnEntityToward((struct EntityBody *)self, data->headingToPlayer, self->turnSpeed);
            }
            data->timer--;
            if (data->timer == 0) {
                self->turnSpeed = 0;
                self->velocity.z = 0;
                data->timer = (NEXT_RANDOM2() & 0xf) + 30;
                switch (nextMoves[NEXT_RANDOM2() & 7]) {
                    case 0:
                        self->step = 6;
                        ENTITY_RESET_PHASE(self);
                        break;
                    case 1:
                        self->step = 12;
                        ENTITY_RESET_PHASE(self);
                        break;
                    case 2:
                        self->step = 11;
                        ENTITY_RESET_PHASE(self);
                        break;
                    case 3:
                        self->step = 13;
                        ENTITY_RESET_PHASE(self);
                        break;
                    case 4:
                        self->step = 5;
                        ENTITY_RESET_PHASE(self);
                        break;
                }
            }
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    RushMammoo_StickToFloor(self, 2);
}

/* 0x800F0F78 */
void UpdateRushMammoo(Actor *self)
{
    RushMammooData *data;
    EntityPosition *position;
    int angleToPlayer;
    short headingToPlayer;
    data = (RushMammooData *)&self->data;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    RUSH_MAMMOO_UPDATE_DATA(self)->facing.previous = RUSH_MAMMOO_UPDATE_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if ((data->status & RUSH_MAMMOO_ANGRY) != 0) {
        self->tint = (g_frameCounter & 0xf) + 0x10 | 0x4200;
    } else {
        self->tint = ENTITY_TINT_NORMAL;
    }
    if (RUSH_MAMMOO_UPDATE_DATA(self)->movement.airborne != 0) {
        self->velocity.y += self->acceleration.y;
        if (self->velocity.y > 8192) {
            self->velocity.y = 8192;
        }
    } else {
        self->velocity.y = 0;
    }
    g_rushMammooStates[self->state](self);
    if ((unsigned)GetDistanceXZ(&self->position.coordinates, &g_rushMammooArenaCenter) >= 2816) {
        data->status |= RUSH_MAMMOO_OUTSIDE_ARENA;
    } else {
        data->status &= ~RUSH_MAMMOO_OUTSIDE_ARENA;
    }
    if ((unsigned)GetDistanceXZ(&g_rushMammooArenaCenter, &g_player.position.coordinates) < 2816) {
        data->status |= RUSH_MAMMOO_PLAYER_IN_ARENA;
    } else {
        data->status &= ~RUSH_MAMMOO_PLAYER_IN_ARENA;
    }
    position = &self->position.coordinates;
    data->playerDistanceData.playerDistance = GetDistanceXZ(position, &g_player.position.coordinates);
    headingToPlayer = GetHeadingTo(&g_player.position.coordinates, position);
    data->headingToPlayer = headingToPlayer;
    if (ShortestAngleDelta12(self->rotation.heading, headingToPlayer) < 0) {
        angleToPlayer = -ShortestAngleDelta12(self->rotation.heading, data->headingToPlayer);
    } else {
        angleToPlayer = ShortestAngleDelta12(self->rotation.heading, data->headingToPlayer);
    }
    if (angleToPlayer < ANGLE_45) {
        data->status = data->status & ~RUSH_MAMMOO_PLAYER_BESIDE | RUSH_MAMMOO_PLAYER_AHEAD;
    } else if (angleToPlayer < ANGLE_135) {
        data->status = data->status & ~RUSH_MAMMOO_PLAYER_AHEAD | RUSH_MAMMOO_PLAYER_BESIDE;
    } else {
        data->status &= ~(RUSH_MAMMOO_PLAYER_AHEAD | RUSH_MAMMOO_PLAYER_BESIDE);
    }
    UpdateOffscreenFlag(self, 0);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 768, 256, 0);
    }
}

/* 0x800F18A0 */
void RushMammoo_ApproachUntilAttackChance(Actor *self)
{
    RushMammooData *data;
    uint8_t chargeChances[8];
    memset(chargeChances, 0, sizeof(chargeChances));
    chargeChances[6] = 1;
    chargeChances[7] = 1;
    data = RUSH_MAMMOO_DATA(self);
    switch (self->phase) {
        case 0:
            data->timer = (NEXT_RANDOM2() & 0xf) + 30;
            self->velocity.z = -256;
            self->animation = 15;
            self->turnSpeed = 24;
            self->phase++;
        case 1:
            if (TurnEntityToward((struct EntityBody *)self, data->headingToPlayer, self->turnSpeed) < 0) {
                TurnEntityToward((struct EntityBody *)self, data->headingToPlayer, self->turnSpeed);
            } else {
                TurnEntityToward((struct EntityBody *)self, data->headingToPlayer, self->turnSpeed);
            }
            data->timer--;
            if (data->timer == 0 || ((data->status & RUSH_MAMMOO_OUTSIDE_ARENA) != 0 &&
                                     (data->status & RUSH_MAMMOO_PLAYER_IN_ARENA) == 0)) {
                data->timer = (NEXT_RANDOM2() & 0xf) + 30;
                if (RushMammoo_RollAttackChance(self) != 0) {
                    if (chargeChances[NEXT_RANDOM2() & 7] != 0) {
                        self->step = 5;
                    } else {
                        self->turnSpeed = 0;
                        self->velocity.z = 0;
                        self->step = 11;
                    }
                    ENTITY_RESET_PHASE(self);
                }
            }
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    RushMammoo_StickToFloor(self, 2);
}
