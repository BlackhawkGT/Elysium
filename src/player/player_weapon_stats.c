#include "player_struct.h"
#include "game_globals.h"
#include "weapon.h"
#include "angles.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x800CF150 */
int GetWeaponAttack(Player *player, int weapon)
{
    int value;
    value = WeaponStatsOf(weapon)[(signed char)player->weaponLevels[weapon][STAT_ATTACK]].attack;
    if (g_difficulty == 4)
        value >>= 1;
    return value;
}

/* 0x800CF1A4 */
int GetWeaponEnergy(Player *player, int weapon)
{
    return WeaponStatsOf(weapon)[(signed char)player->weaponLevels[weapon][STAT_ENERGY]].energy;
}

/* 0x800CF1D8 */
int GetWeaponRange(Player *player, int weapon)
{
    return WeaponStatsOf(weapon)[(signed char)player->weaponLevels[weapon][STAT_RANGE]].range;
}

/* 0x800CF20C */
int GetWeaponRapid(Player *player, int weapon)
{
    return WeaponStatsOf(weapon)[(signed char)player->weaponLevels[weapon][STAT_RAPID]].rapid;
}

/* 0x800CF118 */
int ClassifyPlayerMotionFlags(Player *player)
{
    if (player->weaponFireFlags &
        (PLAYER_FIRING_SPECIAL | PLAYER_FIRING_MAIN | PLAYER_SPECIAL_REFIRE | PLAYER_MAIN_REFIRE))
        return 1;
    if (player->carryFlags & 0xc3)
        return -1;
    return 0;
}
