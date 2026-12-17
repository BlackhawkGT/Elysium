#include "frame_counter.h"
#include "callbacks_entity.h"
#include "damaged_ship_smoke_work.h"
#include "data_flutter_fire.h"
#include "data_flutter_fire_data.h"
#include "drache_ships.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "model_state_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_allocators.h"

/* 0x800E9CF8 */
void Data_FlutterFire_Variant1_Smolder(Actor *self)
{
    Unit *smoke;
    uint32_t random;
    self->tint = ENTITY_TINT_HALF;
    if ((g_frameCounter & 7) == 0) {
        smoke = CreateStageUnit();
        if (smoke != 0) {
            smoke->flags = 1;
            smoke->type = 0x12;
            smoke->subtype = 1;
            smoke->variant = 3;
            random = NEXT_RANDOM2();
            smoke->position.x = self->position.components.x.parts.units - ((random & 0x1f) - 16);
            smoke->position.y = self->position.components.y.parts.units - ((random >> 5) & 7);
            smoke->position.z = self->position.components.z.parts.units - (((random >> 8) & 0x1f) - 16);
        }
    }
}

/* 0x800E8C0C */
void Data_FlutterFire_ClimbToPathPoint(Actor *self)
{
    DataPathPoint *points = g_dataPathPoints[0];
    EntityPosition target;
    target.x.value = DATA_PATH_POINT(g_dataFlutterFireData, points)->x * 0x10000;
    target.y.value = DATA_PATH_POINT(g_dataFlutterFireData, points)->y * 0x10000;
    target.z.value = DATA_PATH_POINT(g_dataFlutterFireData, points)->z * 0x10000;
    switch (self->subPhase) {
        case 0:
            if (target.y.value < self->position.components.y.value) {
                self->rotation.heading = 1024;
                self->rotation.pitch = -1024;
            } else {
                self->rotation.heading = -1024;
                self->rotation.pitch = 1024;
            }
            self->subPhase++;
            break;
        case 1:
            if (Data_MoveTowardTarget(self, &target, 0) != 0) {
                self->subPhase = 0;
                self->phase++;
                return;
            }
            break;
    }
}
