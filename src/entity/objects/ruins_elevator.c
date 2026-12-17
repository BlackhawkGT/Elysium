#include "angles.h"
#include "area_transition.h"
#include "dialogue_event.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "ruins_elevator.h"
#include "scene_event_runners.h"
#include "struct_copies.h"

/* 0x800FC270 */
void UpdateRuinsElevator(Model *self)
{
    int playerHeading;
    int facing;
    int difference;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    switch (self->state) {
        case 0:
            if (AttachEntityModelVariant(self, &self->variant) == 0) {
                RemoveModel(self);
                return;
            }
            self->airborne = 0;
            self->onEntity = 0;
            self->touchedEntity = 0;
            self->collisionShape = &g_ruinsElevatorCollisionShape;
            self->rotation.roll = 0;
            self->rotation.pitch = 0;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            switch (self->rotation.heading) {
                case 0:
                    self->extraCollisionShapes = g_ruinsElevatorShapesTurned0;
                    break;
                case 1024:
                    self->extraCollisionShapes = g_ruinsElevatorShapesTurned90;
                    break;
                case 2048:
                    self->extraCollisionShapes = g_ruinsElevatorShapesTurned180;
                    break;
                default:
                    self->extraCollisionShapes = g_ruinsElevatorShapesTurned270;
                    break;
            }
            self->extraCollisionShapeCount = 1;
            ENTITY_START_STATE(self, 1);
        case 1:
            playerHeading = (g_playerRotY + 512) & ANGLE_MASK;
            facing = (self->rotation.heading + ANGLE_180) & ANGLE_MASK;
            difference = playerHeading - facing;
            if ((difference >= 0 ? difference < 1024 : facing - playerHeading < 1024) &&
                IsPlayerExaminingEntity(self) != 0 && g_dialogueEvent.active == 0) {
                BeginDialogueAtPosition(
                    0, 0, 0, 0,
                    IsGameFlagSet((signed char)self->spawn.settings.spawnSetting3 + FLAG_ALL_DOORS_LOCKED) != 0
                        ? (signed char)self->spawn.settings.spawnSetting4
                        : (signed char)self->spawn.settings.spawnSetting);
                self->state = 2;
            }
            break;
        case 2:
            if (g_dialogueEvent.active == 0) {
                if (IsGameFlagSet(FLAG_RUINS_ELEVATOR_RIDE_CHOSEN) != 0) {
                    g_areaTransition.eventSceneIndex = 0xe;
                    SetGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                    ClearGameFlag(FLAG_RUINS_ELEVATOR_RIDE_CHOSEN);
                }
                self->state = 1;
            }
            break;
    }
    QueueCollisionProbe(self, 1, -1, 0);
}

/* 0x800F14BC */
CollisionShape g_ruinsElevatorCollisionShape = { -256, 256, -64, 0, -256, 256 };

/* 0x800F14C8 */
CollisionCylinder g_ruinsElevatorShapesTurned0[1] = { { 0, -64, 88, 64, -80, 80 } };

/* 0x800F14D4 */
CollisionCylinder g_ruinsElevatorShapesTurned90[1] = { { 88, -64, 0, 64, -80, 80 } };

/* 0x800F14E0 */
CollisionCylinder g_ruinsElevatorShapesTurned180[1] = { { 0, -64, -88, 64, -80, 80 } };

/* 0x800F14EC */
CollisionCylinder g_ruinsElevatorShapesTurned270[1] = { { -88, -64, 0, 64, -80, 80 } };
