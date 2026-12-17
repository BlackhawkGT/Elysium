#include "glyde_tank_player_target.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player_position_words.h"
#include "scalar_types.h"

/* 0x800F0700 */
int GetDistanceToPlayerTarget(Actor *self, EntityBody **target)
{
    int distanceXZ;
    *target = (EntityBody *)&g_player;
    distanceXZ = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    return distanceXZ;
}
