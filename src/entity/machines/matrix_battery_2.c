#include "audio_state.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "mirumijee_matrix_battery.h"
#include "matrix_battery_motion.h"
#include "matrix_battery_states.h"
#include "models_misc.h"
#include "player_views.h"
#include "random.h"
#include "save_data.h"
#include "scalar_types.h"
#include "world_functions.h"
#include "entity_allocators.h"
#include "life_and_energy.h"

/* 0x800EB960 */
void MatrixBattery_Die(Actor *self)
{
    Model *spawned;
    SmallEntity *smallEntity;
    Actor *actor;
    LongVector scatter;
    MatrixBatteryData *data = MATRIX_BATTERY_DATA(self);
    int angle;
    self->tint = ENTITY_TINT_NORMAL;
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            data->timer = 40;
            CountEnemyDefeat();
            SetGameFlag(0x5cc);
            ResetMessageBox(4, 1);
        case 1:
            if (((uint16_t)data->timer & 3) == 0 && (spawned = CreateCommonModel(), spawned != 0)) {
                spawned->flags = 1;
                spawned->type = 7;
                spawned->variant = 0;
                spawned->spawnFlags |= 2;
                angle = (NEXT_RANDOM2() & 0xff) << 4;
                RotateVectorY(&scatter, angle, 0, -(int)((NEXT_RANDOM2() & 0xf) << 9), -4096);
                spawned->position.components.x.value = self->position.components.x.value + scatter.x;
                spawned->position.components.y.value = self->position.components.y.value + scatter.y;
                spawned->position.components.z.value = self->position.components.z.value + scatter.z;
                spawned->spawn.values.spawnValue = ((NEXT_RANDOM2() & 3) << 4) + 64;
                spawned->spawn.values.spawnValue2 = 1;
                self->tint = 0x421f;
            }
            if (data->timer < 25) {
                data->broken = 1;
            }
            if (--data->timer == 0) {
                ENTITY_START_PHASE(self, 2);
                return;
            }
            break;
        case 2:
            spawned = CreateStageModel();
            if (spawned == 0) {
                return;
            }
            spawned->flags = 3;
            spawned->type = 8;
            spawned->subtype = 0;
            spawned->variant = 1;
            spawned->spawnFlags |= 2;
            spawned->position.components.x.value = self->position.components.x.value;
            spawned->position.components.y.value = self->position.components.y.value - 0x1900000;
            spawned->position.components.z.value = self->position.components.z.value;
            spawned->spawn.values.spawnValue = 0x3eb;
            spawned->spawn.settings.spawnSetting3 = 0;
            spawned->spawn.settings.spawnSetting4 = 0x32;
            ENTITY_START_PHASE(self, 3);
            smallEntity = CreateSmallEntity();
            if (smallEntity != 0) {
                smallEntity->flags = 1;
                smallEntity->type = 0x1b;
                smallEntity->variant = 0xe;
                smallEntity->spawn.values.spawnValue = 0x12;
                smallEntity->spawn.settings.spawnSetting3 = 0xc;
                smallEntity->position.x = 300;
                smallEntity->extra.gameFlag = 0x5cd;
            }
        case 3:
            spawned = CreateCommonModel();
            if (spawned != 0) {
                spawned->flags = 1;
                spawned->type = 7;
                spawned->subtype = 0;
                spawned->variant = 1;
                spawned->spawnFlags |= 2;
                spawned->position.components.x.value = self->position.components.x.value;
                spawned->position.components.y.value = self->position.components.y.value - 0x1900000;
                spawned->position.components.z.value = self->position.components.z.value;
                spawned->spawn.values.spawnValue = 512;
                spawned->spawn.values.spawnValue2 = 1;
            }
            actor = CreateActor();
            if (actor != 0) {
                actor->flags = 1;
                actor->type = 0xb;
                actor->subtype = 0;
                actor->variant = 0;
                actor->spawnFlags |= 2;
                actor->position.components.x.value = self->position.components.x.value;
                actor->position.components.y.value = self->position.components.y.value - 0x1900000;
                actor->position.components.z.value = self->position.components.z.value;
            }
            DropPickups(&self->position.coordinates, g_entityStats[self->type]->dropTable);
            self->step = 1;
            ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EB648 */
void MatrixBattery_FireStraightShells(Actor *self)
{
    EntityPosition muzzle;
    ShortVector velocity;
    int angleDiff;
    MatrixBatteryData *data = MATRIX_BATTERY_DATA(self);
    Player *player = &g_player;
    switch (self->phase) {
        case 0:
            data->goalPitch = 256;
            data->pitchState = 1;
            self->phase = 1;
            self->subPhase = 3;
        case 1:
            data->turnState = 1;
            self->phase = 2;
        case 2:
            if (data->turnState == 0 && data->pitchState == 0) {
                self->phase = 3;
                return;
            }
            break;
        case 3:
            muzzle = MatrixBattery_GetMuzzlePosition(self);
            velocity.y = 0;
            velocity.z = 1536;
            MatrixBattery_FireShell(self, &muzzle, &velocity, 2);
            data->timer = 120;
            self->phase = 4;
            if (self->subPhase != 0) {
                self->subPhase--;
            }
        case 4:
            if (--data->timer == 0) {
                self->phase = 1;
            }
            if (self->subPhase == 0) {
                angleDiff =
                    ShortestAngleDelta12(self->rotation.heading + data->turretTurn,
                                         GetHeadingTo(&player->position.coordinates, &self->position.coordinates));
                GetDistanceXZ(&player->position.coordinates, &self->position.coordinates);
                /* This condition is always true. */
                if ((uint32_t)(angleDiff + 32) > 64 || angleDiff > 2100 || angleDiff < 1200) {
                    self->step = 3;
                    ENTITY_RESET_PHASE(self);
                }
            }
            if (player->position.components.x.parts.units >= -1024) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}
