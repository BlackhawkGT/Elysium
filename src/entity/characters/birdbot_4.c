#include "ps1_libc.h"
#include "birdbot.h"
#include "birdbot_actions.h"
#include "character_functions.h"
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
#include "model_part_transform_views.h"
#include "player_position_words.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "stage_data.h"
#include "stage_event_reset.h"
#include "wrapped_weapon_updates.h"
#include "entity_allocators.h"

/* 0x800E9940 */
void Birdbot_ApproachAndLaunchObject(Actor *self)
{
    BirdbotData *data;
    EntityPosition *selfPosition;
    SceneObject *launchedObject;
    int angle;
    int angleToTarget;
    int dist;
    EntityPosition target;
    short out[4];
    short in[4];
    memset(in, 0, sizeof(in));
    data = BIRDBOT_DATA(self);
    Birdbot_GetTargetPosition(self, &target);
    ReadOriginalStackForBirdbotTarget(self, &target, 88); /* original stack */
    switch (self->phase) {
        case 0:
            data->moveFlags = 0;
            data->nextAction = 2;
            self->velocity.z = 0;
            self->acceleration.z = 0;
            *(short *)&self->phase = 1;
        case 1:
            if (Birdbot_WaitForAnimationEnd(self) != 0) {
                self->animation = 0;
                data->timer = 30;
                *(short *)&self->phase = 2;
                return;
            }
            break;
        case 2:
            selfPosition = &self->position.coordinates;
            angle = GetHeadingTo(&target, selfPosition);
            if (IsOffScreenAndFar(selfPosition, 64) != 0) {
                if ((self->spawn.settings.spawnSetting & 0xf) == 0 || data->heldModelData.damage.partSet != 0) {
                    angle += data->heldModelData.damage.swayAngle;
                }
            } else {
                data->heldModelData.damage.swayAngle = 64;
            }
            angleToTarget = TurnEntityToward((EntityBody *)self, angle, 8);
            dist = GetDistanceXZ(&self->position.coordinates, &target);
            if ((unsigned)(angleToTarget + 288) > 576 ||
                dist > g_birdbotAttackRanges[self->spawn.settings.spawnSetting & 0xf] + 256) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            if (data->timer != 0) {
                data->timer--;
            }
            if (data->timer == 0 && !(ReadAreaSignal((signed char)data->areaSignal, 1) & 1)) {
                self->animation = 5;
                *(short *)&self->phase = 3;
                RaiseAreaSignal((signed char)data->areaSignal, 1);
            }
            Birdbot_ReactToAreaSignal(self, data, angleToTarget, dist);
            return;
        case 3:
            RaiseAreaSignal((signed char)data->areaSignal, 1);
            if (self->animationEvents & 1) {
                launchedObject = CreateStageObject();
                if (launchedObject != 0) {
                    launchedObject->flags = 1;
                    launchedObject->type = 0x10;
                    launchedObject->variant = 0;
                    TransformPointByModelPart(self, 2, in, out);
                    launchedObject->position.components.x.parts.units = out[0];
                    launchedObject->position.components.y.parts.units = out[1];
                    launchedObject->position.components.z.parts.units = out[2];
                    launchedObject->rotation.heading = self->rotation.heading;
                    self->velocity.z = 256;
                    self->acceleration.z = -64;
                    if (data->heldModelData.damage.swayAngle != 0) {
                        data->heldModelData.damage.swayAngle >>= 1;
                    }
                }
            }
            MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
            self->velocity.z += self->acceleration.z;
            if ((short)(self->velocity.z ^ self->acceleration.z) >= 0) {
                self->acceleration.z = 0;
                self->velocity.z = 0;
            }
            if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                self->acceleration.z = 0;
                self->velocity.z = 0;
                self->animation = 6;
                *(short *)&self->phase = 4;
                return;
            }
            break;
        case 4:
            if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                if (Birdbot_CheckTargetInRange(self, &target, &angleToTarget, &dist) != 1) {
                    self->step = 0;
                }
                ENTITY_RESET_PHASE(self);
                Birdbot_ReactToAreaSignal(self, data, dist, angleToTarget);
            }
            break;
    }
}

/* 0x801049B4 */
int16_t g_birdbotAttackRanges[6] = { 800, 650, 650, 650, 650, 0 };
