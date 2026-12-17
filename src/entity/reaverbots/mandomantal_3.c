#include "actor_animation_status.h"
#include "angles.h"
#include "entity.h"
#include "entity_views.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "mandomantal.h"
#include "mandomantal_route.h"
#include "player_struct.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "reaverbots_small.h"
#include "sound_names.h"

/* 0x800ED8E4 */
void Mandomantal_SwimAndRam(Actor *self)
{
    MandomantalData *data = MANDOMANTAL_DATA(self);
    Player *player = &g_player;
    EntityPosition goal;
    int turnLeft;
    short height;
    uint8_t status;
    uint32_t pitchIndex;
    uint32_t heading;
    int stuck;
    int playerStanding;
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->phase = 1;
            self->animation = 0;
            data->animationFrame = 0;
            *(int *)&self->velocity = 0;
            self->velocity.z = -128;
        case 1:
            goal.x.parts.units = g_mandomantalRoutePoints[(signed char)data->routePoint].x;
            goal.z.parts.units = g_mandomantalRoutePoints[(signed char)data->routePoint].z;
            if (ACTOR_ANIMATION_POSE(self) == 0) {
                PlaySoundAt(SOUND_MANDOMANTAL_SWIM, &self->position.coordinates);
            }
            heading = GetHeadingTo(&goal, &self->position.coordinates);
            turnLeft = TurnEntityToward((EntityBody *)self, heading, 8);
            if ((data->status & MANDOMANTAL_AVOIDING_WALL) == 0 &&
                (data->contact & (MANDOMANTAL_CONTACT_WALL_X | MANDOMANTAL_CONTACT_WALL_Z)) != 0) {
                stuck = 0;
                if (data->contact & MANDOMANTAL_CONTACT_WALL_X) {
                    if ((self->position.components.z.parts.units - self->previousPosition.z.parts.units < 0
                             ? self->previousPosition.z.parts.units - self->position.components.z.parts.units
                             : self->position.components.z.parts.units - self->previousPosition.z.parts.units) < 4) {
                        stuck = 1;
                    }
                } else {
                    if ((self->position.components.x.parts.units - self->previousPosition.x.parts.units < 0
                             ? self->previousPosition.x.parts.units - self->position.components.x.parts.units
                             : self->position.components.x.parts.units - self->previousPosition.x.parts.units) < 4) {
                        stuck = 1;
                    }
                }
                if (stuck) {
                    data->status |= MANDOMANTAL_AVOIDING_WALL;
                    data->previousRoutePoint = data->routePoint;
                    data->timer = 48;
                    NEXT_RANDOM2();
                    data->routePoint =
                        g_mandomantalRoutePoints[(signed char)data->previousRoutePoint]
                            .next[g_randomSeed & g_mandomantalRoutePoints[(signed char)data->previousRoutePoint].mask];
                }
            } else if (data->timer == 0) {
                data->status &= ~MANDOMANTAL_AVOIDING_WALL;
            } else {
                data->timer--;
            }
            if (self->position.components.y.parts.units > -704) {
                height = self->position.components.y.parts.units - 4;
                self->position.components.y.parts.units = height;
                if (height < -704) {
                    self->position.components.y.parts.units = -704;
                }
            } else {
                height = self->position.components.y.parts.units + 4;
                self->position.components.y.parts.units = height;
                if (height > -704) {
                    self->position.components.y.parts.units = -704;
                }
            }
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if (turnLeft > 16) {
                self->rotation.roll -= 4;
                if (self->rotation.roll < -ANGLE_45) {
                    self->rotation.roll = -ANGLE_45;
                }
            } else if (turnLeft < -16) {
                self->rotation.roll += 4;
                if (self->rotation.roll > ANGLE_45) {
                    self->rotation.roll = ANGLE_45;
                }
            } else if (self->rotation.roll < -4) {
                self->rotation.roll += 4;
            } else if (self->rotation.roll > 4) {
                self->rotation.roll -= 4;
            } else {
                self->rotation.roll = 0;
            }
            if ((uint16_t)(self->position.components.x.parts.units - (goal.x.parts.units - 96)) < 192 &&
                (uint16_t)(self->position.components.z.parts.units - (goal.z.parts.units - 96)) < 192) {
                data->previousRoutePoint = data->routePoint;
                NEXT_RANDOM2();
                data->routePoint =
                    g_mandomantalRoutePoints[(signed char)data->previousRoutePoint]
                        .next[g_randomSeed & g_mandomantalRoutePoints[(signed char)data->previousRoutePoint].mask];
            }
            playerStanding = IsPlayerStandingOnEntity(self);
            NEXT_RANDOM2();
            if ((g_randomSeed & 7) == 0) {
                if (playerStanding == 0) {
                    NEXT_RANDOM2();
                    data->phase = (uint8_t)(g_randomSeed >> 8) & 3;
                } else {
                    NEXT_RANDOM2();
                    data->phase = ((uint8_t)(g_randomSeed >> 8) & 1) + 1;
                }
            }
            if (playerStanding == 0) {
                NEXT_RANDOM2();
                if ((g_randomSeed & 0xf) == 0 && (uint32_t)(player->position.components.x.parts.units + 1024) < 2048 &&
                    (uint32_t)(player->position.components.z.parts.units + 1024) < 2048 &&
                    self->position.components.y.parts.units < -512 &&
                    ((uint32_t)(self->position.components.x.parts.units + 1280) < 2560) ^
                        ((uint32_t)(self->position.components.z.parts.units + 1280) < 2560)) {
                    self->headPitchData.targetX = player->position.components.x.parts.units;
                    self->moveHeading = player->position.components.z.parts.units;
                    self->phase = 2;
                }
            }
            break;
        case 2:
            goal = player->position.coordinates;
            heading = GetHeadingTo(&goal, &self->position.coordinates);
            turnLeft = TurnEntityToward((EntityBody *)self, heading, 32);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if (turnLeft > 16) {
                self->rotation.roll -= 16;
                if (self->rotation.roll < -ANGLE_45) {
                    self->rotation.roll = -ANGLE_45;
                }
            } else if (turnLeft < -16) {
                self->rotation.roll += 16;
                if (self->rotation.roll > ANGLE_45) {
                    self->rotation.roll = ANGLE_45;
                }
            } else if (self->rotation.roll < -16) {
                self->rotation.roll += 16;
            } else if (self->rotation.roll > 16) {
                self->rotation.roll -= 16;
            } else {
                self->rotation.roll = 0;
            }
            if ((uint32_t)(turnLeft + 16) < 32 && self->rotation.roll == 0) {
                self->headPitchData.targetX = goal.x.parts.units = player->position.components.x.parts.units;
                goal.y.parts.units = -128;
                self->moveHeading = goal.z.parts.units = player->position.components.z.parts.units;
                self->velocity.z = 512;
                pitchIndex = GetPitchTo(&goal, &self->position.coordinates) & ANGLE_MASK;
                self->velocity.y = (self->velocity.z * rcossin_tbl[pitchIndex * 2] >> 12);
                self->velocity.z = (self->velocity.z * *(rcossin_tbl + pitchIndex * 2 + 1) >> 12);
                if ((self->velocity.y < 0 ? -self->velocity.y : self->velocity.y) <
                    (self->velocity.z < 0 ? -self->velocity.z : self->velocity.z) >> 1) {
                    self->animation = 1;
                    ENTITY_START_PHASE(self, 3);
                } else {
                    self->velocity.z = -128;
                    self->phase = 1;
                }
            } else if (IsPlayerStandingOnEntity(self) != 0) {
                self->phase = 1;
            } else {
                NEXT_RANDOM2();
                if ((g_randomSeed & 7) == 0) {
                    NEXT_RANDOM2();
                    data->phase = (uint8_t)(g_randomSeed >> 8) & 3;
                }
            }
            break;
        case 3:
            switch (self->subPhase) {
                case 0:
                    data->status |= (MANDOMANTAL_IGNORES_HITS | MANDOMANTAL_ATTACKING);
                    self->subPhase++;
                case 1:
                    if (ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) {
                        self->animation = 2;
                        PlaySoundAt(SOUND_MANDOMANTAL_RAM, &self->position.coordinates);
                        self->subPhase++;
                    }
                    break;
                case 2:
                    if (data->contact &
                        (MANDOMANTAL_CONTACT_WALL_X | MANDOMANTAL_CONTACT_WALL_Z | MANDOMANTAL_HIT_FLOOR_OR_CEILING)) {
                        self->animation = 3;
                        self->subPhase++;
                    }
                    break;
                case 3:
                    self->velocity.z += 32;
                    if (ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) {
                        data->status &= ~(MANDOMANTAL_IGNORES_HITS | MANDOMANTAL_ATTACKING);
                        self->velocity.z = -128;
                        self->animation = 0;
                        ENTITY_START_PHASE(self, 1);
                    }
                    break;
            }
            MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            break;
    }
    status = data->status;
    if ((status & MANDOMANTAL_IGNORES_HITS) == 0) {
        if (Mandomantal_TakeHit(self) != 0) {
            data->status |= MANDOMANTAL_IGNORES_HITS;
            self->animation = 4;
        }
    } else if ((status & MANDOMANTAL_ATTACKING) == 0 && (ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
        data->status = status & ~MANDOMANTAL_IGNORES_HITS;
        self->animation = 0;
    }
}
