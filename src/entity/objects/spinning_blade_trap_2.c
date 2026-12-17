#include "ps1_libgte.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "object_functions.h"
#include "player_position_words.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "sound_names.h"

/* 0x800FABCC */
void SpinningBladeTrap_SlideBackAndForth(Model *self)
{
    int reached = 0;
    SpinningBladeTrapData *data = SPINNING_BLADE_TRAP_DATA(self);
    EntityBody *child;
    int16_t *maxSpeed = g_spinningBladeTrapSpeeds[self->variant], *target;
    int distance, dx, dz;
    if (self->travelHeadingData.reversed == 0) {
        target = &data->endX;
    } else {
        target = (int16_t *)&data->startX;
    }
    dx = self->position.components.x.parts.units - target[0];
    dz = self->position.components.z.parts.units - target[1];
    distance = SquareRoot0(dx * dx + dz * dz);
    if (!*(signed char *)&self->spawn.settings.spawnSetting4) {
        switch (self->step) {
            case 0:
                self->velocity.z += self->acceleration.z;
                if (self->velocity.z >= *maxSpeed) {
                    self->velocity.z = *maxSpeed;
                    self->step = 1;
                }
                break;
            case 1:
                if (ComputeFixedPointProjectionTerm(-self->velocity.z, self->acceleration.z) >= (distance << 16)) {
                    self->velocity.z -= self->acceleration.z;
                    self->step = 2;
                    PlaySoundAt(SOUND_GRINDING, &self->position.coordinates);
                }
                break;
            case 2:
                self->velocity.z -= self->acceleration.z;
                if (self->velocity.z <= 0 || (distance << 4) < self->velocity.z) {
                    self->position.components.x.parts.units = target[0];
                    self->position.components.z.parts.units = target[1];
                    SpinningBladeTrap_ToggleTargetHeading(self, data);
                    reached = 1;
                    self->step = 0;
                }
                break;
        }
        MovePositionAtHeading(&self->position.coordinates, self->moveHeading, 0, 0, -self->velocity.z);
        if (TestEntityMapCollision(self) < 0) {
            if ((MoveEntityWithMapCollision((struct EntityBody *)self) & COLLISION_WALL) && !reached) {
                StartCameraShakeAt(2560, 512, 256, 2048, &self->position.coordinates);
                SpinningBladeTrap_ToggleTargetHeading(self, data);
                self->step = 0;
            }
        }
        self->rotation.heading -= 128;
        if (self->subPhase) {
            child = GetEntityByHandle(self->subPhase);
            if ((child->flags & 1) && child->type == 0x18) {
                child->position.coordinates = self->position.coordinates;
                COPY_FACING(child->rotation, self->rotation);
            }
        }
    }
}
