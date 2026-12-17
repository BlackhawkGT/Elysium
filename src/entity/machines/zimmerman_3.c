#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "geetz_wingtip_trail_work.h"
#include "machine_functions.h"
#include "player.h"
#include "player_struct.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "world_units.h"
#include "zimmerman_glyde_gun.h"

/* 0x800F2C6C */
void Zimmerman_PickClosestWaypoint(Actor *self, ZimmermanData *data)
{
    Model *entityModel;
    SmallEntity *entitySmallEntity;
    short *members;
    int bestDistance;
    int distance;
    uint32_t closest;
    int remaining;
    int again;
    if ((signed char)self->spawn.settings.spawnSetting2 != 0 || self->variant == 3) {
        self->step = 7;
        ENTITY_RESET_PHASE(self);
        return;
    }
    if ((ReadAreaSignal(data->areaSignal, 0) & 1) == 0 && self->variant != 2) {
        if ((signed char)self->spawn.settings.spawnSetting4 != 0) {
            entitySmallEntity = &g_smallEntities[self->spawn.settings.spawnSetting4 - SMALL_ENTITY_FIRST_INDEX];
            members = (short *)&entitySmallEntity->position;
            if ((signed char)entitySmallEntity->spawn.settings.spawnSetting != 0) {
                closest = 0;
                bestDistance = 0x7fffffff;
                remaining = 3;
                do {
                    if (*members > 0) {
                        entityModel = &g_models[(*members & 0xff) - MODEL_FIRST_INDEX];
                        if ((entityModel->flags & ENTITY_ACTIVE) != 0 &&
                            entityModel->spawn.settings.spawnSetting == 0 &&
                            entityModel->spawn.settings.spawnSetting2 == 0 &&
                            entityModel->position.components.y.parts.units > self->position.components.y.parts.units) {
                            distance = GetDistance3D(&self->position.coordinates, &entityModel->position.coordinates);
                            if (bestDistance > distance) {
                                bestDistance = distance;
                                closest = entityModel->index;
                            }
                        }
                    }
                    members++;
                    again = remaining;
                    remaining--;
                } while (again != 0);
                if (closest != 0) {
                    data->crate = closest - MODEL_FIRST_INDEX;
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                    return;
                }
            }
        }
    }
    self->step = 5;
    ENTITY_RESET_PHASE(self);
}

/* 0x800F2FE8 */
void Zimmerman_ReleaseChildActors(Actor *self, ZimmermanData *data)
{
    uint32_t i;
    uint32_t index;
    Actor *pilot;
    i = 2;
    while (i-- > 0) {
        index = data->pilotIndices[i];
        if (index != 0) {
            pilot = g_actors + (index - ACTOR_FIRST_INDEX);
            if ((pilot->flags & ENTITY_ACTIVE) != 0) {
                pilot->spawn.settings.spawnSetting3 = 0;
            }
            data->pilotIndices[i] = 0;
        }
    }
    data->status &= ~ZIMMERMAN_HOLDING_PILOTS;
}
