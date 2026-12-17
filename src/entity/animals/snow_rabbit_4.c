#include "angles.h"
#include "bola_kon.h"
#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800ED8DC */
void SnowRabbit_Wander(Actor *self)
{
    EntityPosition *position;
    SnowRabbitData *data = (SnowRabbitData *)&self->data;
    int angleToPlayer;
    int watchArc;
    uint32_t seed;
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->animation = 0;
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->phase++;
            }
            break;
        case 2:
            NEXT_RANDOM2();
            if ((g_randomSeed & 3) == 0) {
                self->animation = 1;
                self->phase = 1;
            } else {
                NEXT_RANDOM2();
                if ((g_randomSeed & 0xf) == 0) {
                    self->animation = 0;
                    self->phase = 1;
                } else {
                    NEXT_RANDOM2();
                    if ((g_randomSeed & 3) == 0) {
                        seed = NEXT_RANDOM2();
                        data->targetHeading = self->rotation.heading + (seed & 0x3ff) - ANGLE_45;
                        self->animation = 9;
                        self->velocity.z = -256;
                        self->phase = 3;
                    } else {
                        seed = NEXT_RANDOM2();
                        data->targetHeading = self->rotation.heading + (seed & 0x3ff) - ANGLE_45;
                        self->animation = 8;
                        self->velocity.z = -64;
                        self->phase = 3;
                    }
                }
            }
            break;
        case 3:
            TurnEntityToward((struct EntityBody *)self, data->targetHeading, 32);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if ((data->contact & (SNOW_RABBIT_CONTACT_WALL_X | SNOW_RABBIT_CONTACT_WALL_Z)) != 0) {
                switch (self->subPhase) {
                    case 0:
                        NEXT_RANDOM2();
                        if ((g_randomSeed & 1) != 0) {
                            data->turnStep = 32;
                        } else {
                            data->turnStep = -32;
                        }
                        self->subPhase = 1;
                    case 1:
                        data->targetHeading += data->turnStep;
                }
            } else if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                NEXT_RANDOM2();
                if ((g_randomSeed & 1) != 0) {
                    self->animation = 0;
                    self->phase = 1;
                    self->subPhase = 0;
                }
            }
            break;
    }
    position = &self->position.coordinates;
    angleToPlayer =
        (self->rotation.heading & ANGLE_MASK) - (GetHeadingTo(&g_player.position.coordinates, position) & ANGLE_MASK);
    if ((uint32_t)(angleToPlayer + ANGLE_180) > ANGLE_360) {
        angleToPlayer = (-angleToPlayer ^ 0xfff) + 1;
    }
    watchArc = ANGLE_90;
    if (self->animation == 1) {
        watchArc = ANGLE_135;
    }
    ORIGINAL_STACK(0x1F800360) = (uint32_t)(watchArc + angleToPlayer) < (uint32_t)(watchArc * 2) ? 0x800EDBFC : 0x800EDBA4; /* original stack */
    if ((uint32_t)(angleToPlayer + watchArc) < (uint32_t)(watchArc * 2) &&
        GetDistanceXZ(&g_player.position.coordinates, position) < 1024) {
        if (angleToPlayer < 0) {
            data->targetHeading = self->rotation.heading + ANGLE_90;
        } else {
            data->targetHeading = self->rotation.heading - ANGLE_90;
        }
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}
