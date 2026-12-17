#include "angles.h"
#include "appo_and_dah.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "long_vector_views.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "sound_names.h"
#include "entity_allocators.h"
uint32_t AppoAndDah_AdvanceQueuedMove();


/* 0x800F23C0 */
void AppoAndDah_FrontOfBase_ShootNearestEnemy(Actor *self)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    SceneObject *shot;
    int zOffset;
    EntityPosition *targetPosition;
    struct {
        int targetIndex;
        int distance;
        int heading;
    } target;
    switch (self->phase) {
        case 0:
            data->routeData.frontOfBase.behavior = 0;
            self->animation = 11;
            ENTITY_START_PHASE(self, 1);
            data->hitHeading = 64;
            self->parts[2].display |= PART_HIDDEN;
            self->parts[6].display &= ~PART_HIDDEN;
            break;
        case 1:
            if (--data->hitHeading != 0 &&
                FindAppoAndDahNearestActor(self, &target.targetIndex, &target.distance, &target.heading) == 0) {
                TurnEntityToward((EntityBody *)self, target.heading, 256);
                if ((signed char)self->animationPose != 9) {
                    return;
                }
                if (self->variant == 0) {
                    PlaySoundAt(SOUND_APPO_SHOOT, &self->position.coordinates);
                } else {
                    PlaySoundAt(SOUND_DAH_SHOOT, &self->position.coordinates);
                }
                shot = CreateStageObject();
                if (shot == 0) {
                    return;
                }
                shot->flags = 1;
                shot->type = 0x15;
                shot->spawnFlags |= 2;
                shot->position = self->position;
                shot->position.components.y.parts.units -= 96;
                shot->position.components.x.parts.units -=
                    (g_sinTable64[(self->rotation.heading >> 6) & 0x3f] * 32) >> 12;
                zOffset = (g_cosTable64[(self->rotation.heading >> 6) & 0x3f] * 32) >> 12;
                *(uint32_t *)&shot->velocity = 0;
                targetPosition = &g_actors[target.targetIndex].position.coordinates;
                shot->velocity.z = -768;
                shot->position.components.z.parts.units -= zOffset;
                shot->rotation.pitch = GetPitchTo(&shot->position.coordinates, targetPosition) + 1920;
                shot->rotation.heading = self->rotation.heading;
                shot->rotation.roll = 0;
                shot->spawn.values.spawnValue = 100;
                shot->spawn.settings.spawnSetting3 = g_entityStats[self->type]->contactDamage;
                break;
            }
            self->animation = 12;
            self->phase = 2;
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->parts[2].display &= ~PART_HIDDEN;
                self->parts[6].display |= PART_HIDDEN;
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800F1E84 */
void AppoAndDah_FrontOfBase_RunBackAlongRoute(Actor *self)
{
    EntityPosition routePoint;
    int heading;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    switch (self->phase) {
        case 0:
            data->routeData.frontOfBase.behavior = 0;
            self->animation = 2;
            self->velocity.z = -512;

            /* The target fractions and Y are left unchanged. */
            routePoint.x.parts.units =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.nextRoutePoint].x[self->variant];
            routePoint.z.parts.units =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.nextRoutePoint].z[self->variant];
            heading = GetHeadingTo(&routePoint, &self->position.coordinates);
            if (routePoint.x.parts.units > self->position.components.x.parts.units) {
                self->phase = 1;
            } else {
                self->phase = 2;
            }
            TurnEntityToward((EntityBody *)self, heading, 64);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            data->timer = 27;
            break;
        case 1:
            routePoint.x.parts.units =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.nextRoutePoint].x[self->variant];
            routePoint.z.parts.units =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.nextRoutePoint].z[self->variant];
            heading = GetHeadingTo(&routePoint, &self->position.coordinates);
            TurnEntityToward((EntityBody *)self, heading, 64);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if (--data->timer == 0) {
                NEXT_RANDOM2();
                if ((g_randomSeed & 3) != 0) {
                    if (--data->routeData.frontOfBase.nextRoutePoint == 0) {
                        data->routeData.frontOfBase.nextRoutePoint = (NEXT_RANDOM2() & 3) + 1;
                    }
                    if (routePoint.x.parts.units <= self->position.components.x.parts.units) {
                        self->phase = 2;
                    } else {
                        self->phase = 1;
                    }
                    data->timer = 27;
                } else if (AppoAndDah_AdvanceQueuedMove(self) != 0) {
                    self->step = 6;
                    ENTITY_RESET_PHASE(self);
                }
            }
            break;
        case 2:
            routePoint.x.parts.units =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.nextRoutePoint].x[self->variant];
            routePoint.z.parts.units =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.nextRoutePoint].z[self->variant];
            heading = GetHeadingTo(&routePoint, &self->position.coordinates);
            TurnEntityToward((EntityBody *)self, heading, 64);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if (--data->timer == 0) {
                NEXT_RANDOM2();
                if ((g_randomSeed & 3) != 0) {
                    if (--data->routeData.frontOfBase.nextRoutePoint == 0) {
                        data->routeData.frontOfBase.nextRoutePoint = (NEXT_RANDOM2() & 3) + 1;
                    }
                    if (routePoint.x.parts.units > self->position.components.x.parts.units) {
                        self->phase = 1;
                    } else {
                        self->phase = 2;
                    }
                    data->timer = 27;
                } else if (AppoAndDah_AdvanceQueuedMove(self) != 0) {
                    self->step = 6;
                    ENTITY_RESET_PHASE(self);
                }
            }
            break;
    }
}

/* 0x800F185C */
void AppoAndDah_FrontOfBase_RunToNextRoutePoint(Actor *self)
{
    int nearestDistance;
    int nearestActor;
    EntityPosition goal;
    int heading;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    switch (self->phase) {
        case 0:
            data->routeData.frontOfBase.behavior = 0;
            self->animation = 2;
            self->velocity.z = -512;
            NEXT_RANDOM2();
            data->routeData.frontOfBase.nextRoutePoint =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.routePoint]
                    .next[g_randomSeed & g_appoAndDahEscortRoute[data->routeData.frontOfBase.routePoint].mask];
            /* The target fractions and Y are left unchanged. */
            goal.x.parts.units =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.nextRoutePoint].x[self->variant];
            goal.z.parts.units =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.nextRoutePoint].z[self->variant];
            heading = GetHeadingTo(&goal, &self->position.coordinates);
            if (goal.x.parts.units > self->position.components.x.parts.units) {
                self->phase = 1;
            } else {
                self->phase = 2;
            }
            TurnEntityToward((struct EntityBody *)self, heading, 64);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            break;
        case 1:
            goal.x.parts.units =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.nextRoutePoint].x[self->variant];
            goal.z.parts.units =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.nextRoutePoint].z[self->variant];
            heading = GetHeadingTo(&goal, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, heading, 32);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if (goal.x.parts.units < self->position.components.x.parts.units) {
                AppoAndDah_AdvanceQueuedMove(self);
            }
            break;
        case 2:
            goal.x.parts.units =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.nextRoutePoint].x[self->variant];
            goal.z.parts.units =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.nextRoutePoint].z[self->variant];
            heading = GetHeadingTo(&goal, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, heading, 32);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if (goal.x.parts.units > self->position.components.x.parts.units) {
                AppoAndDah_AdvanceQueuedMove(self);
            }
            break;
    }
    if (FindAppoAndDahNearestActor(self, &nearestActor, &nearestDistance, &heading) == 0 && nearestDistance < 2048) {
        NEXT_RANDOM2();
        if ((g_randomSeed & 3) == 0) {
            self->step = 5;
            ENTITY_RESET_PHASE(self);
        } else {
            self->step = 6;
            ENTITY_RESET_PHASE(self);
        }
    }
}
