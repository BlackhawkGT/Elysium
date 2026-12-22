#include "angles.h"
#include "common_model_functions.h"
#include "drache_ships.h"
#include "effect_functions.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_dispatch.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "explosion_particles.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "flying_ship_dock_elevator.h"
#include "flying_ship_dock_elevator_spawning.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "machine_functions.h"
#include "main_resource_bits.h"
#include "models_misc.h"
#include "pickup_states.h"
#include "player.h"
#include "player_views.h"
#include "rotating_ice_blade_functions.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "struct_copies.h"
#include "world_functions.h"
#include <INLINE_C.H>

/* 0x800F7914 */
void FlyingShipDockElevator_Init(Model *self)
{
    EntityStats *stats;
    int life;
    int attached;
    Model *prop;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_DRAWN_OFF_SCREEN;
    stats = VariantStatsOf(self->type);
    life = (uint16_t)stats->life;
    *(uint32_t *)&self->velocity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->collisionShape = g_flyingShipDockElevatorCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(&self->data, &self->data.words[3]);
    self->spawn.settings.spawnSetting = 0;
    prop = CreateStageModel();
    if (prop != 0) {
        prop->flags = 1;
        prop->type = 1;
        prop->variant = 1;
        prop->position.components.x.parts.units = -1296;
        prop->position.components.y.parts.units = -2408;
        prop->position.components.z.parts.units = 2176;
        prop->subtype = 0;
        prop->rotation.heading = ANGLE_180;
        prop->spawn.settings.spawnSetting = self->index;
    }
    SetStageFlag(STAGE_FLAG_NINO_SHIP_DOCK_ELEVATOR_PROP_SLOT_FREE(1));
    SetStageFlag(STAGE_FLAG_NINO_SHIP_DOCK_ELEVATOR_PROP_SLOT_FREE(2));
    SetStageFlag(STAGE_FLAG_NINO_SHIP_DOCK_ELEVATOR_PROP_SLOT_FREE(3));
    ENTITY_START_STATE(self, 1);
}

/* 0x800F7A5C */
void FlyingShipDockElevator_WaitForSwitch(Model *self)
{
    ElevatorData *data = ELEVATOR_DATA(self);
    if (IsStageFlagSet(STAGE_FLAG_NINO_SHIP_DOCK_ELEVATOR_PROP_SLOT_FREE(1)) != 0 &&
        IsStageFlagSet(STAGE_FLAG_NINO_SHIP_DOCK_ELEVATOR_PROP_SLOT_FREE(2)) != 0) {
        self->spawn.settings.spawnSetting = 0;
    } else {
        self->spawn.settings.spawnSetting = 1;
    }
    if ((signed char)self->spawn.settings.spawnSetting2 != 0) {
        self->spawn.settings.spawnSetting = 1;
        self->spawn.settings.spawnSetting2 = 0;
        self->velocity.y = 0;
        if (data->moving == 0) {
            data->targetHeight = 64000;
            self->acceleration.y = 8;
        } else {
            data->targetHeight = -2048;
            self->acceleration.y = -8;
        }
        data->unusedMoveByte = 1;
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F7B0C */
void FlyingShipDockElevator_MoveToTargetHeight(Model *self)
{
    ElevatorData *data = ELEVATOR_DATA(self);
    int height;
    int shake;
    switch (self->phase) {
        case 0:
            self->velocity.y += self->acceleration.y;
            if (self->acceleration.y > 0) {
                if (self->velocity.y > 256) {
                    self->velocity.y = 256;
                }
                if (self->position.components.y.parts.units > data->targetHeight) {
                    self->position.components.y.parts.units = data->targetHeight;
                    ENTITY_START_PHASE(self, 1);
                    return;
                }
            } else {
                if (self->velocity.y < -256) {
                    self->velocity.y = -256;
                }
                if (self->position.components.y.parts.units < data->targetHeight) {
                    self->position.components.y.parts.units = data->targetHeight;
                    ENTITY_START_PHASE(self, 1);
                    return;
                }
            }
            self->position.components.y.value += self->velocity.y << 12;
            break;
        case 1:
            data->timer = 15;
            self->velocity.y = 0;
            ENTITY_START_PHASE(self, 2);
        case 2:
            shake = data->timer & 1;
            height = data->targetHeight;
            if (shake) {
                shake = data->timer;
                height += shake >> 1;
            }
            self->position.components.y.parts.units = height;
            if (--data->timer == 0) {
                self->position.components.y.parts.units = data->targetHeight;
                if ((data->moving ^= 1) == 0) {
                    self->step = 0;
                    ENTITY_RESET_PHASE(self);
                    return;
                }
                self->step = 2;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

extern void (*g_flyingShipDockElevatorStates[2])(Model *self);

/* 0x800F7860 */
void UpdateFlyingShipDockElevator(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    g_flyingShipDockElevatorStates[self->state](self);
    self->wasOnEntity = self->onEntity;
    if (self->flags & ENTITY_ACTIVE) {
        QueueCollisionProbe(self, 1, -1, 0);
    }
}

extern ModelFunc g_flyingShipDockElevatorSteps[];

/* 0x800F7A20 */
void FlyingShipDockElevator_RunStep(Model *self)
{
    ENTITY_HANDLER(self, g_flyingShipDockElevatorSteps, step)(self);
}

/* 0x800F7C80 */
void FlyingShipDockElevator_UnloadProps(Model *self)
{
    ElevatorData *data = ELEVATOR_DATA(self);
    Model *spawned;
    uint32_t flag;
    switch (self->phase) {
        case 0:
            data->childCount = 2;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (g_storyProgress == 6 && (spawned = CreateStageModel()) != 0) {
                spawned->flags = 1;
                spawned->type = 1;
                spawned->subtype = 0;
                spawned->variant = 2;
                spawned->position.components.x.value = -0x6800000;
                spawned->position.components.y.value = -0x6000000;
                spawned->position.components.z.value = 0x7000000;
                spawned->rotation.heading = ANGLE_270;
                spawned->spawn.settings.spawnSetting =
                    g_flyingShipDockElevatorChildSettings[2u - (uint32_t)data->childCount];
                spawned->spawn.settings.spawnSetting2 = self->index;
                flag = STAGE_FLAG_NINO_SHIP_DOCK_ELEVATOR_PROP_SLOT_FREE(data->childCount);
                ClearStageFlag(flag);
                TrackCountingSpawn(spawned, (short)flag);
            }
            data->timer = 30;
            ENTITY_START_PHASE(self, 2);
            break;
        case 2:
            if (--data->timer != 0) {
                return;
            }
            if (--data->childCount == 0) {
                data->targetHeight = -2048;
                self->acceleration.y = -8;
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                return;
            }
            ENTITY_START_PHASE(self, 1);
            break;
    }
}
