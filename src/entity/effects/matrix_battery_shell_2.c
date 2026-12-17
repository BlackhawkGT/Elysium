#include "common_unit_work.h"
#include "entity.h"
#include "entity_helpers.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "player.h"
#include "player_record.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "state_tables.h"
#include "sound_names.h"

/* 0x800F4114 */
CollisionShape g_matrixBatteryShellCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* 0x800F4130 */
uint16_t g_matrixBatteryShellGravities[4] = { 32, 32, 0, 32 };

/* 0x800EDEF0 */
void MatrixBatteryShell_Init(SceneObject *self)
{
    uint8_t oldFlags;
    LongVector rotationOutput;
    if (AttachEntityModelDefault(self) == 0) {
        RemoveObject(self);
        return;
    }
    oldFlags = self->flags;
    self->maxLife = 255;
    self->life = 255;
    self->flags = oldFlags | ENTITY_VISIBLE;
    self->collisionShape = &g_matrixBatteryShellCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 1;
    self->onEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    switch (self->variant) {
        case 0:
        case 1:
            MatrixBatteryShell_SpawnAttachedSmokeTrail(self);
            break;
        case 2:
            rotationOutput = RotateVectorYXZ(&self->rotation, 0, 0, self->velocity.z);
            self->velocity.y = rotationOutput.y >> 12;
            MatrixBatteryShell_SpawnAttachedSmokeTrail(self);
            break;
        case 3:
            break;
    }
    self->acceleration.y = g_matrixBatteryShellGravities[self->variant];
    MATRIX_BATTERY_SHELL_DATA(self)->targetX = self->spawn.values.spawnValue;
    MATRIX_BATTERY_SHELL_DATA(self)->targetZ = self->spawn.values.spawnValue2;
    PlaySoundAt(SOUND_MATRIX_BATTERY_FIRE, &self->position.coordinates);
    ENTITY_START_STATE(self, 1);
}
