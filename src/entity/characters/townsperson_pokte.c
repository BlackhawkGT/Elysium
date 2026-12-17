#include "character_functions.h"
#include "entity.h"
#include "game_functions.h"
#include "random.h"
#include "townsperson.h"
#include "townsperson_route_branch.h"

/* 0x800EA500 */
void WalkToRouteTarget(Actor *self)
{
    EntityPosition waypoint;
    int heading;
    int distance;
    TownspersonData *data = TOWNSPERSON_DATA(self);
    if (self->subPhase == 0) {
        Townsperson_InitMotion(self);
        data->behavior = 0xc;
        self->subPhase = 1;
    }
    waypoint.x.value = data->lookX << 16;
    waypoint.z.value = data->lookZ << 16;
    heading = GetHeadingTo(&waypoint, &self->position.coordinates);
    TurnEntityTowardNoSnap((EntityBody *)self, heading, self->turnSpeed);
    MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
    distance = waypoint.x.parts.units - self->position.components.x.parts.units;
    if ((uint32_t)(distance + 128) < 256) {
        distance = waypoint.z.parts.units - self->position.components.z.parts.units;
        if ((uint32_t)(distance + 128) < 256) {
            NEXT_RANDOM2();
            /* Walkers with setting bit 0x10 branch off about one time in four: 8 of the 32 bits of 0x5500AA are set. */
            if ((0x5500aa << (g_randomSeed & 0x1f)) >= 0 || (self->spawn.settings.spawnSetting2 & 0x10) == 0) {
                ENTITY_START_PHASE(self, 2);
            } else {
                PickRandomRouteBranch(self);
                ENTITY_START_PHASE(self, 4);
                return;
            }
        }
    }
    if ((data->contact & TOWNSPERSON_CONTACT_WALL) != 0) {
        ENTITY_START_PHASE(self, 3);
    }
}
