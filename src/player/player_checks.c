#include "angles.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "entity_allocators.h"

/* 0x800CF500 */
int CheckShieldArmBlockAndSpawnFlash(EntityBody *object, unsigned limit)
{
    Player *player = &g_player;
    Unit *flash;
    int blocks;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int16_t position[3];
    /* Dead code - this stack space is never used. */
    uint8_t unused2[8];
    if (player->specialWeaponActive != 0 &&
        (unsigned)GetEntityDistance(object, (struct EntityBody *)player) <= limit + 160U) {
        blocks = player->specialWeaponActive & 15;
        if (blocks < 15)
            ++blocks;
        player->specialWeaponActive = blocks | 0x10;
        flash = CreateCommonUnit();
        if (flash) {
            flash->flags = 3;
            flash->type = 6;
            flash->spawnFlags |= SPAWN_LATE_UPDATE;
            position[0] = object->previousPosition.x.parts.units;
            position[1] = object->previousPosition.y.parts.units;
            position[2] = object->previousPosition.z.parts.units;
            flash->spawn.values.spawnValue = -GetPitchToShort(position, &player->partPositions[0].x);
            flash->spawn.values.spawnValue2 = GetHeadingToShort(position, &player->partPositions[0].x);
        }
        return 1;
    }
    return 0;
}

/* 0x800CF730 */
int GetLiftedEntityRelease(void *unused)
{
    Player *player = &g_player;
    int mode = player->action;
    if (mode == 14 || mode == 15 || (mode == 16 && *(signed char *)&player->airborne != 0))
        return 2;
    return player->interactTarget == 0;
}
