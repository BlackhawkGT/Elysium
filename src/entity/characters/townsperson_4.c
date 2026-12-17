#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player_struct.h"
#include "entity_model_parts.h"

/* 0x800E8A70 */
void GetEntityPositionSnapped(uint32_t entityId, short *position)
{
    EntityBody *object;
    int actorIndex;
    object = 0;
    switch (GetEntityPool(entityId)) {
        case 0:
            object = (EntityBody *)&g_player;
            position[1] = g_player.partPositions[1].y >> g_mapScaleShift;
            break;
        case 0x20:
            actorIndex = entityId - ACTOR_FIRST_INDEX;
            object = (EntityBody *)&g_actors[actorIndex];
            position[1] = GetModelPartPosition(object, 1)->y >> g_mapScaleShift;
            break;
    }
    position[0] = object->position.components.x.parts.units;
    position[1] &= ~0x1f;
    position[2] = object->position.components.z.parts.units;
}
