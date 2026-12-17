#include "angles.h"
#include "cannon_fish_snowlbit.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800F1E54 */
void SnowlbitShot_FollowParentPart(SceneObject *self)
{
    SnowlbitShotData *data = SNOWLBIT_SHOT_DATA(self);
    EntityRotation parentAngles;
    LongVector fromParent;
    MatrixBatteryShell_DrawFlameLayers(self);
    data->size += 6;
    parentAngles.pitch = data->parent->rotation.pitch;
    parentAngles.heading = data->parent->rotation.heading;
    parentAngles.roll = data->parent->rotation.roll;
    fromParent = RotateVectorYXZ(&parentAngles, 0, -4096, -1536);
    self->position.components.x.value = data->parent->position.components.x.value + (uint32_t)fromParent.x;
    self->position.components.y.value =
        data->parent->position.components.y.value + (uint32_t)fromParent.y + (uint32_t)WORLD_UNITS(128);
    self->position.components.z.value = data->parent->position.components.z.value + (uint32_t)fromParent.z;
    if (data->parent->step != 2) {
        self->state = 2;
        return;
    }
    if (--data->timer == 0) {
        if (AttachEntityModelDefault(self) == 0) {
            self->state = 2;
            return;
        }
        self->collisionShape = &g_snowlbitShotCollisionShape;
        self->airborne = 1;
        self->onEntity = 0;
        self->groundEntity = 0;
        self->entityCollision = 0;
        self->transparency = 0x22;
        self->rotation.heading = data->parent->rotation.heading;
        self->step = 1;
        data->timer = 60;
        data->size = 64;
    }
}
