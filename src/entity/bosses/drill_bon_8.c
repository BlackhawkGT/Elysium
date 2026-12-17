#include "drill_bon.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"

/* 0x800EAE54 */
void DrillBon_FlyAtTarget(Actor *self)
{
    EntityPosition *position;
    int savedHeading;
    /* Only the low byte of each result is tested. */
    signed char chasing;
    signed char facingTarget;
    uint8_t targetIndex;
    uint32_t collision;
    int turnLeft;
    int distance;
    uint32_t heading;
    DrillBonData *data = (DrillBonData *)&self->data;
    switch (self->phase) {
        case 0:
            data->heightData.target.targetIndex = DrillBon_PickTarget(self);
            if (data->heightData.target.targetIndex != 0xff) {
                self->subPhase = 0;
                self->velocity.z = -320;
                self->phase++;
            }
            break;
        case 1:
            if ((signed char)g_actors[data->heightData.target.targetIndex].flags != 0) {
                targetIndex = DrillBon_PickTarget(self);
                if (targetIndex == 0xff)
                    break;
                if ((data->heightData.target.targetIndex != targetIndex) &&
                    (((facingTarget =
                           IsInFacingArc((struct EntityBody *)self, &g_actors[targetIndex].position.coordinates, 256),
                       facingTarget != 0 || ((data->heightData.target.flyFlags & DRILL_BON_PREFERRED_TARGET) != 0)) ||
                      ((g_actors[data->heightData.target.targetIndex].spawn.settings.spawnSetting4 & 1) != 0)))) {
                    data->heightData.target.targetIndex = targetIndex;
                }
                position = &self->position.coordinates;
                distance = GetDistanceXZ(position, &g_actors[data->heightData.target.targetIndex].position.coordinates);
                if (((int)distance < 768) &&
                    (g_actors[data->heightData.target.targetIndex].spawn.settings.spawnSetting4 & 2) != 0) {
                    distance =
                        GetDistanceXZ(position, &g_actors[data->heightData.target.targetIndex].position.coordinates);
                    if ((int)distance < 384) {
                        MoveEntityLocal((struct EntityBody *)self, 0, 0, -320);
                        MoveEntityWithMapCollision((struct EntityBody *)self);
                        break;
                    }
                    chasing = DrillBon_ChaseTargetActor(self);
                    if (chasing != 0)
                        break;
                }
                heading = GetHeadingTo(&g_actors[data->heightData.target.targetIndex].position.coordinates,
                                       &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, heading, 32);
                MoveEntityLocal((struct EntityBody *)self, 0, 0, -320);
                collision = MoveEntityWithMapCollision((struct EntityBody *)self);
                if ((collision & COLLISION_WALL) != 0) {
                    savedHeading = self->rotation.heading;
                    ReflectAnglesOnCollision(&self->rotation, collision);
                    data->hoverWave = self->rotation.heading;
                    self->rotation.heading = savedHeading;
                    self->phase = 4;
                }
                break;
            }
            self->phase = 0;
            break;
        case 2:
            if ((signed char)g_actors[data->heightData.target.targetIndex].flags != 0) {
                targetIndex = DrillBon_PickTarget(self);
                if (targetIndex == 0xff)
                    break;
                if ((data->heightData.target.targetIndex != targetIndex) &&
                    (((facingTarget =
                           IsInFacingArc((struct EntityBody *)self, &g_actors[targetIndex].position.coordinates, 256),
                       facingTarget != 0 || ((data->heightData.target.flyFlags & DRILL_BON_PREFERRED_TARGET) != 0)) ||
                      ((g_actors[data->heightData.target.targetIndex].spawn.settings.spawnSetting4 & 1) != 0)))) {
                    data->heightData.target.targetIndex = targetIndex;
                    self->phase = 3;
                    self->velocity.z = -320;
                    self->animation = 0;
                    data->heightData.target.flyFlags &= ~DRILL_BON_HOLD_ANIMATION;
                }
                if ((g_actors[data->heightData.target.targetIndex].spawn.settings.spawnSetting4 & 2) != 0) {
                    if (self->animationFrame == 6) {
                        data->heightData.target.flyFlags |= DRILL_BON_HOLD_ANIMATION;
                    }
                    distance = GetDistance3D(&self->position.coordinates,
                                             &g_actors[data->heightData.target.targetIndex].position.coordinates);
                    if ((uint32_t)distance < 384) {
                        self->step = 3;
                        self->phase = 0;
                        g_actors[data->heightData.target.targetIndex].spawn.settings.spawnSetting4 = 8;
                        self->velocity.y -= 20;
                        data->heightData.target.flyFlags &= ~DRILL_BON_HOLD_ANIMATION;
                    } else {
                        self->velocity.y -= 20;
                    }
                } else {
                    self->phase = 3;
                    self->animation = 0;
                    data->heightData.target.flyFlags &= ~DRILL_BON_HOLD_ANIMATION;
                }
                heading = GetHeadingTo(&g_actors[data->heightData.target.targetIndex].position.coordinates,
                                       &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, heading, 32);
                MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
                MoveEntityWithMapCollision((struct EntityBody *)self);
            } else {
                self->phase = 3;
                self->animation = 0;
                data->heightData.target.flyFlags &= ~DRILL_BON_HOLD_ANIMATION;
            }
            break;
        case 3:
            targetIndex = DrillBon_PickTarget(self);
            data->heightData.target.targetIndex = targetIndex;
            self->velocity.y += 8;
            if (self->velocity.z < -320) {
                self->velocity.z += 4;
            } else {
                self->velocity.z = -320;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            MoveEntityWithMapCollision((struct EntityBody *)self);
            if ((data->heightData.target.flyFlags & DRILL_BON_AT_FLIGHT_HEIGHT) != 0) {
                if (self->position.components.y.parts.units <= -512) {
                    self->velocity.y += 4;
                } else {
                    self->velocity.y = 0;
                    self->position.components.y.parts.units = -512;
                    self->phase = 1;
                }
            } else if (self->position.components.y.parts.units <= -512) {
                if (self->velocity.y < 0) {
                    self->velocity.y += 20;
                } else {
                    self->velocity.y = 0;
                    data->heightData.target.flyFlags |= DRILL_BON_AT_FLIGHT_HEIGHT;
                }
            } else {
                self->velocity.y -= 20;
            }
            break;
        case 4:
            turnLeft = TurnEntityToward((struct EntityBody *)self, data->hoverWave, 32);
            if (turnLeft != 0)
                break;
            self->phase = 0;
    }
    RaiseAreaSignal((uint32_t)data->heightData.target.areaSignal, (1 << (data->heightData.target.targetIndex)));
}
