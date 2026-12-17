#include "ps1_libgte.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player_struct.h"
#include "position_math_functions.h"
#include "scalar_types.h"
#include "spawners.h"
#include "struct_copies.h"

/* 0x80045A48 */
int GetAnglesAndDistanceToPlayer(Actor *entity, short *pitchDelta, short *headingDelta)
{
    Spawner *spawner;
    EntityBody *player = &g_playerEntity;
    int pitch;
    if ((signed char)g_spawnerByKind.kind.encounter < 0) {
        return 0;
    }
    spawner = &g_spawners.groups[g_spawnerByKind.kind.encounter];
    pitch = spawner->pitch > 0 ? 0 : spawner->pitch;
    *pitchDelta = (short)ShortestAngleDelta12(
        ratan2(
            (int32_t)((uint32_t)player->position.components.y.value - (uint32_t)entity->position.components.y.value),
            (int32_t)((uint32_t)player->position.components.z.value - (uint32_t)entity->position.components.z.value)),
        pitch);
    *headingDelta = (short)ShortestAngleDelta12(
        GetHeadingTo(&entity->position.coordinates, &player->position.coordinates), spawner->heading);
    return GetDistanceXZ(&entity->position.coordinates, &player->position.coordinates);
}
