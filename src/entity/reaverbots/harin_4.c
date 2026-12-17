#include "ps1_libc.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "harin_states.h"
#include "long_vector_views.h"
#include "menu_data.h"
#include "player_position_words.h"
#include "player_views.h"
#include "player_record.h"
#include "puurian_harin_miroc.h"
#include "scalar_types.h"
#include "scene_spawn_helpers.h"
#include "wrapped_weapon_updates.h"

/* 0x800F17CC */
void Harin_TurnAwayFromWall(Actor *self)
{
    int turn;
    HarinData *data = (HarinData *)&self->data;
    switch (self->phase) {
        case 0:
            data->status = 4;
            ENTITY_START_PHASE(self, 1);
            self->animation = 4;
            if (self->spawn.settings.spawnSetting2 == 0) {
                self->animation = 4;
            }
            data->targetHeading = ((uint16_t)rand() & 0x3ff) + g_harinHeadings[data->wallSides] - ANGLE_45;
            break;
        case 1:
            turn = 48;
            if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
                turn = 24;
            }
            turn = TurnEntityToward((struct EntityBody *)self, data->targetHeading, turn);
            if (turn + 512U < 1024) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800F0A60 */
int Harin_TurnTowardPlayer(Actor *self, int bias, int turnSpeed)
{
    int heading;
    EntityPosition target;
    HarinData *data = HARIN_DATA(self);
    target = g_player.position.coordinates;
    target.x.parts.units += data->aimOffsetX;
    target.z.parts.units += data->aimOffsetZ;
    heading = GetHeadingTo(&target, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, heading, turnSpeed);
    return ShortestAngleDelta12(self->rotation.heading, heading) + bias;
}
