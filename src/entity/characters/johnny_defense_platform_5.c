#include "callbacks_entity.h"
#include "character_attack_tables.h"
#include "character_functions.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "johnny_defense_platform_data.h"
#include "player.h"
#include "player_struct.h"
#include "random.h"
#include "scene_entity_functions.h"
#include "struct_copies.h"
#include "walk_routes.h"
#include "entity_views.h"
#include "world_units.h"

/* 0x800EEC4C */
void Johnny_DefensePlatform_WalkRoute(Actor *self)
{
    JohnnyDefensePlatformData *data;
    WalkRoutePoint *point;
    int linkCount;
    unsigned i;
    int nextPoint;
    int targetHeading;
    EntityPosition waypoint;

    data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->animation = 1;
            self->velocity.z = -128;
            if (self->headTurnData.running != 0) {
                self->animation = 2;
                self->velocity.z = -320;
                data->status |= 0x20;
            }
            point = &g_stageWalkRoutes[0][(signed char)data->routePoint];
            data->goalX = point->x;
            data->goalZ = point->z;
            ENTITY_START_PHASE(self, 1);
        case 1:
            /* The waypoint's height is never set. */
            waypoint.x.value = (uint32_t)data->goalX << 16;
            waypoint.z.value = (uint32_t)data->goalZ << 16;
            targetHeading = GetHeadingTo(&waypoint, &self->position.coordinates);
            TurnEntityTowardNoSnap((EntityBody *)self, targetHeading, 32);
            MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
            i = waypoint.x.parts.units - self->position.components.x.parts.units;
            if (i + 128 < 256) {
                i = waypoint.z.parts.units - self->position.components.z.parts.units;
                if (i + 128 < 256) {
                    ENTITY_START_PHASE(self, 2);
                }
            }
            break;
        case 2:
            point = &g_stageWalkRoutes[0][(signed char)data->routePoint];
            linkCount = 0;
            i = 3;
            do {
                linkCount += ((uint8_t)point->next[i] ^ 0x80) >> 7;
            } while (i-- > 0);
            if (linkCount <= 1) {
                nextPoint = point->next[0];
            } else {
                i = (uint16_t)NEXT_RANDOM2() % linkCount;
                if (point->next[i] == (signed char)data->previousRoutePoint) {
                    i = (int)(i + 1) % linkCount;
                }
                nextPoint = point->next[i];
            }
            data->previousRoutePoint = data->routePoint;
            data->routePoint = nextPoint;
            ENTITY_RESET_PHASE(self);
            MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
            break;
    }
    if ((data->contact & 1) != 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    Johnny_DefensePlatform_CheckPlayerInFront(self);
    if ((signed char)self->spawn.settings.spawnSetting != 0) {
        Johnny_DefensePlatform_StartPathToNearestPoint(self, data);
    }
    if (self->variant != 0 && Johnny_DefensePlatform_HeadToPlayerModel(self, data) == 0) {
        Johnny_DefensePlatform_HeadToFixedPoint(self, data);
    }
}
