#include "game_functions.h"
#include "entity.h"
#include "entity_views.h"
#include "actor_animation_status.h"
#include "scalar_types.h"
#include "angles.h"
#include "scene_entity_functions.h"
#include "johnny_defense_platform_data.h"
#include "johnny_defense_platform_functions.h"
#include "johnny_defense_platform_paths.h"
#include "player.h"
#include "game_globals.h"
#include "sound_names.h"

/* 0x800EFAB4 */
void Johnny_DefensePlatform_SprayAtRoutePoint(Actor *self)
{
    JohnnyDefensePlatformData *data;
    int headingToPoint;
    int turnLeft;
    SceneObject *stageObject;
    signed char settings;
    JohnnyDefensePlatformPath *path;
    data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    path = &g_johnnyDefensePlatformPaths[self->variant];
    headingToPoint = GetHeadingTo(&path->points[data->target], &self->position.coordinates);
    switch (self->phase) {
        case 0:
            data->status = 0;
            turnLeft = ShortestAngleDelta12(self->rotation.heading, headingToPoint);
            if ((uint32_t)(turnLeft + ANGLE_90) > ANGLE_180) {
                ENTITY_START_PHASE(self, 1);
                return;
            }
            self->animation = 6;
            ENTITY_START_PHASE(self, 2);
            return;
        case 1:
            turnLeft = TurnEntityToward((EntityBody *)self, headingToPoint, 64);
            if ((uint32_t)(turnLeft + 64) <= 128) {
                self->animation = 6;
                ENTITY_START_PHASE(self, 2);
            }
            return;
        case 2:
            turnLeft = TurnEntityToward((EntityBody *)self, headingToPoint, 64);
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                ENTITY_START_PHASE(self, 3);
                self->turnSpeed = 16;
                data->frameCount = 1;
                PlaySoundAt(SOUND_JOHNNY_SPRAY_START, &self->position.coordinates);
            }
            if ((uint32_t)(turnLeft + 256) >= 512) {
                return;
            }
            settings = self->spawn.settings.spawnSetting;
            if ((settings & (0x11 << data->target)) != 0) {
                return;
            }
            if (settings != 0) {
                Johnny_DefensePlatform_StartPathToNearestPoint(self, data);
            } else {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            return;
        case 3:
            if (self->subPhase == 0) {
                stageObject = Johnny_DefensePlatform_SpawnDamagingParticles(self);
                if (stageObject != 0) {
                    data->objectIndex = stageObject->index;
                } else {
                    data->objectIndex = 0;
                }
                self->subPhase = 1;
            } else {
                Johnny_DefensePlatform_TurnDamagingParticles(data->objectIndex, self->rotation.heading);
                if (++self->subPhase == 3) {
                    self->subPhase = 0;
                }
            }
            self->rotation.heading += self->turnSpeed;
            if (--data->frameCount == 0) {
                self->turnSpeed = -self->turnSpeed;
                data->frameCount = 16;
                PlaySoundAt(SOUND_JOHNNY_SPRAY, &self->position.coordinates);
            }
            if (((signed char)self->spawn.settings.spawnSetting & (0x11 << data->target)) != 0) {
                return;
            }
            ENTITY_START_PHASE(self, 4);
            return;
        case 4:
            if (self->subPhase == 0) {
                self->animation = 7;
                self->subPhase = 1;
                return;
            }
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                if ((signed char)self->spawn.settings.spawnSetting != 0) {
                    Johnny_DefensePlatform_StartPathToNearestPoint(self, data);
                } else {
                    self->step = 0;
                    ENTITY_RESET_PHASE(self);
                }
            }
            return;
    }
}

/* 0x800EFFAC */
void Johnny_DefensePlatform_CarryModelAway(Actor *self)
{
    EntityPosition goal = {0}; /* original stack */
    JohnnyDefensePlatformData *data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    Model *linkedModel;
    int headingToGoal;
    linkedModel = &g_models[data->target - MODEL_FIRST_INDEX];
    /* The heading calculation uses leftover fractional coordinate bytes. */
    goal.x.parts.units = data->goalX;
    goal.z.parts.units = data->goalZ;
    ReadDefensePlatformFractions(&goal, 0x1F800370); /* original stack */
    headingToGoal = GetHeadingTo(&goal, &self->position.coordinates);
    switch (self->phase) {
        case 0:
            self->animation = 2;
            data->status = 8;
            self->velocity.z = -320;
            self->headTurnData.running = 1;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (Johnny_DefensePlatform_IsTargetCrateUnavailable(self, data) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                break;
            }
            headingToGoal = TurnEntityToward((EntityBody *)self, headingToGoal, 64);
            if ((uint32_t)(headingToGoal + 64) <= 128) {
                *(signed char *)&linkedModel->spawn.settings.spawnSetting = 0x81;
                data->status |= 0x60;
                ENTITY_START_PHASE(self, 2);
                return;
            }
            break;
        case 2:
            self->animation = 4;
            ENTITY_START_PHASE(self, 3);
            self->headPitchData.travelHeading =
                ((linkedModel->rotation.heading + 0x1ff) & 0x400) - self->rotation.heading;
            return;
        case 3:
            if (self->animationEvents & 1) {
                Johnny_DefensePlatform_PlaceObjectBetweenParts(self, linkedModel, &g_johnnyDefensePlatformHandHoldPoint,
                                                               self->headPitchData.travelHeading);
            }
            if ((signed char)self->animationFrame == 17) {
                PlaySoundAt(0x198, &self->position.coordinates);
            }
            if (ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) {
                ENTITY_START_PHASE(self, 4);
                return;
            }
            break;
        case 4:
            data->goalX = 1280;
            data->goalZ = 512;
            self->animation = 5;
            ENTITY_START_PHASE(self, 5);
            return;
        case 5:
            headingToGoal = TurnEntityToward((EntityBody *)self, headingToGoal, 32);
            if ((uint32_t)(headingToGoal + ANGLE_45) <= ANGLE_90) {
                MoveEntityLocal((EntityBody *)self, 0, 0, -128);
            }
            if (GetDistanceXZ(&self->position.coordinates, &goal) <= 32) {
                ENTITY_START_PHASE(self, 6);
            }
            if (linkedModel->entityCollision != 0 || linkedModel->touchedEntity != 0) {
                ENTITY_START_PHASE(self, 6);
            }
            Johnny_DefensePlatform_PlaceObjectBetweenParts(self, linkedModel, &g_johnnyDefensePlatformHandHoldPoint,
                                                           self->headPitchData.travelHeading);
            return;
        case 6:
            self->animation = 14;
            self->velocity.z = 48;
            ENTITY_START_PHASE(self, 7);
            if (!(data->status & JOHNNY_DEFENSE_PLATFORM_CARRYING)) {
                ENTITY_START_PHASE(self, 8);
                return;
            }
            break;
        case 7:
            if (self->subPhase == 0) {
                if (ACTOR_ANIMATION_POSE(self) <= 28) {
                    if ((linkedModel->flags & ENTITY_ACTIVE) &&
                        (signed char)linkedModel->spawn.settings.spawnSetting2 == 0) {
                        linkedModel->spawn.settings.spawnSetting = 2;
                        linkedModel->velocity.y = 64;
                        linkedModel->velocity.z = 0;
                    }
                    data->status = (data->status & 0x9f) | JOHNNY_DEFENSE_PLATFORM_IGNORES_HITS;
                    self->subPhase = 1;
                } else {
                    Johnny_DefensePlatform_PlaceObjectBetweenParts(
                        self, linkedModel, &g_johnnyDefensePlatformHandHoldPoint, self->headPitchData.travelHeading);
                }
            } else {
                MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
                if (self->velocity.z != 0) {
                    self->velocity.z -= 2;
                }
            }
        case 8:
            if (ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}
