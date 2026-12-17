#include "frame_counter.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player.h"
#include "player_struct.h"
#include "random.h"
#include "entity_allocators.h"

/* 0x800E9080 */
void UpdateQuicksandPit(SmallEntity *self)
{
    ShortVector position;
    Player *player = &g_player;
    int distance;
    int moved;
    int bodyPoint;
    Unit *unit;
    int radius;

    position.x = player->position.components.x.parts.units;
    position.y = player->position.components.y.parts.units;
    position.z = player->position.components.z.parts.units;
    distance = GetDistanceXZShort(&position.x, &self->position.x);
    radius = (uint16_t)self->spawn.values.spawnValue2;
    if (distance < radius && (signed char)player->airborne == 0) {
        player->slowdown = 12;
        player->beingPulled = 1;
        player->pullCenter.x = self->position.x;
        player->pullCenter.y = self->position.y;
        player->pullCenter.z = self->position.z;
        player->pullStrength = self->spawn.values.spawnValue;
        player->pullRadius = radius;
        moved = GetDistanceXZ(&player->position.coordinates, &player->previousPosition);
        bodyPoint = 0;
        if (moved > 8 || player->action == 2 || player->action == 3) {
            bodyPoint = (g_frameCounter & 1) + 1;
        } else if (moved > 4 && (g_frameCounter & 1)) {
            bodyPoint = (NEXT_RANDOM2() & 1) + 1;
        }
        if (bodyPoint != 0) {
            unit = CreateCommonUnit();
            if (unit != 0) {
                unit->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
                unit->flags = ENTITY_ACTIVE;
                unit->spawnFlags |= 5;
                unit->type = 3;
                unit->variant = 0x1c;
                bodyPoint = bodyPoint * 3 + 11;
                unit->position.x = player->partPositions[bodyPoint].x >> g_mapScaleShift;
                unit->position.y = player->partPositions[bodyPoint].y >> g_mapScaleShift;
                unit->position.z = player->partPositions[bodyPoint].z >> g_mapScaleShift;
                unit->spawn.values.spawnValue = NEXT_RANDOM2() & 0xfff;
            }
        }
    }
}
