#include "callbacks_entity.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "models_props.h"
#include "object_model_numbers.h"
#include "player.h"
#include "player_position_words.h"
#include "player_views.h"
#include "scalar_types.h"
#include "spawners.h"
#include "spinning_platform.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "model_state_views.h"

/* 0x800F1EFC */
void DefenseAreaCrumblingFloor_Init(Model *self)
{
    ENTITY_START_STATE(self, 1);
    ZeroWordRange(&self->data, &self->data.words[3]);
    if ((signed char)self->spawn.settings.spawnSetting == 0) {
        if (!AttachEntityModelVariant(self, g_defenseAreaCrumblingFloorModels + (unsigned)self->variant))
            return;
        self->collisionShape = &g_defenseAreaCrumblingFloorCollisionShape;
    } else {
        if (!AttachEntityModelVariant(self, g_defenseAreaCrumblingFloorKindModels +
                                                (signed char)self->spawn.settings.spawnSetting2))
            return;
        if ((signed char)self->spawn.settings.spawnSetting == 1) {
            self->collisionShape = &g_defenseAreaCrumblingFloorKind1CollisionShape;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.y = (uint16_t)GetEntityFloorHeight(self);
        }
    }
    self->airborne = 0;
    self->onEntity = 0;
    self->flags |= ENTITY_VISIBLE;
    self->groundEntity = 0;
    self->entityCollision = 0;
}

/* 0x800FB8FC */
void SpinningPlatform_Variant1_ShuttleBackAndForth(Model *self)
{
    SpinningPlatformData *data = SPINNING_PLATFORM_DATA(self);
    switch (self->step) {
        case 0:
            data->flagData.distance.lift = 4096;
            self->step = 1;
        case 1:
            MovePositionAtHeading(&self->position.coordinates, self->travelHeadingData.travelHeading, 0, 0,
                                  self->velocity.z);
            data->flagData.distance.lift += self->velocity.z >> 4;
            if (data->flagData.distance.lift <= 0) {
                self->step = 2;
                self->turnAcceleration = 15;
            }
            break;
        case 2:
            if (--*(short *)&self->turnAcceleration == 0) {
                self->travelHeadingData.travelHeading ^= 0x800;
                self->step = 0;
            }
    }
    self->rotation.heading -= 128;
    AddModelBodyHitSphere(self);
}

/* 0x800FB348 */
void SpinningPlatform_Variant1_MoveToCenterThenPause(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    EntityPosition target;
    self->rotation.roll = -self->rotation.roll;
    switch (self->phase) {
        case 0:
            self->velocity.z = 0;
            target.x.value = 0;
            target.z.value = 0xfe000000;
            self->travelHeadingData.travelHeading = (uint16_t)GetHeadingTo(&target, &self->position.coordinates);
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (SpinningPlatform_MoveTowardTargetWithShake(self)) {
                self->turnAcceleration = 45;
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            --self->turnAcceleration;
            if ((int16_t)self->turnAcceleration == 0) {
                ENTITY_RESET_PHASE(self);
                ++self->step;
            }
            break;
    }
}
