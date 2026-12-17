#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "entity_helpers.h"
#include "drill_bon_roaming.h"
#include "boss_functions.h"
#include "flag_names.h"
#include "struct_copies.h"
#include "sound_names.h"
#include "model_part_transform_views.h"

/* 0x800EE198 */
void DrillBon_RoamUntilAlerted(Actor *self)
{
    EntityPosition goal;
    DrillBonData *data;
    int collision, floorHeight, hoverHeight;
    short heading;

    data = (DrillBonData *)&self->data;
    READ_ORIGINAL_STACK_FRACTIONS(goal, 0x1F800358); /* original stack */
    if (IsInCellArea(&self->position.coordinates, &g_drillBonRoamPoint1Cells) == 0) {
        data->roamPoint = 0;
        self->headPitchData.roamPoint = 0;
    } else {
        data->roamPoint = 1;
        self->headPitchData.roamPoint = 1;
    }
    switch (self->phase) {
        case 0:
            if (data->flags & DRILL_BON_ALERTED) {
                if (GetEntityFloorHeight(self) - self->position.components.y.parts.units > 256) {
                    self->phase = 5;
                    self->velocity.y = 0;
                    self->acceleration.y = 24;
                } else if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 3072 &&
                           (data->status & DRILL_BON_ARM_LAUNCHED) == 0) {
                    if (self->life < *(short *)&self->maxLife / 2) {
                        self->step = 8;
                        self->phase = 0;
                        self->subPhase = 0;
                    } else {
                        self->step = 6;
                        self->phase = 0;
                        self->subPhase = 0;
                    }
                } else if ((data->flags & DRILL_BON_LOB_CHOSEN) == 0) {
                    self->step = 7;
                    self->phase = 0;
                    self->subPhase = 0;
                    data->flags |= DRILL_BON_LOB_CHOSEN;
                } else {
                    if (self->life < *(short *)&self->maxLife / 2) {
                        self->step = 8;
                        self->phase = 0;
                        self->subPhase = 0;
                    } else {
                        self->step = 6;
                        self->phase = 0;
                        self->subPhase = 0;
                    }
                }
            } else {
                goal.x.parts.units = g_drillBonGoalPoints[data->roamPoint].x;
                goal.y.parts.units = g_drillBonGoalPoints[data->roamPoint].y;
                goal.z.parts.units = g_drillBonGoalPoints[data->roamPoint].z;
                heading = GetHeadingTo(&goal, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, heading, 32);
                if ((data->flags & DRILL_BON_LEAVING_WALL) != 0 &&
                    (signed char)IsInFacingArc((struct EntityBody *)self, &goal, 128) != 0)
                    data->flags &= ~DRILL_BON_LEAVING_WALL;
                if ((signed char)IsInFacingArc((struct EntityBody *)self, &goal, 128) != 0 ||
                    (data->flags & DRILL_BON_LEAVING_WALL) != 0) {
                    MoveEntityLocal((struct EntityBody *)self, 0, 0, -256);
                    collision = MoveEntityWithMapCollision((struct EntityBody *)self);
                    if ((collision & COLLISION_WALL) != 0) {
                        data->timer = self->rotation.heading;
                        ReflectAnglesOnCollision(&self->rotation, collision);
                        heading = self->rotation.heading;
                        self->rotation.heading = data->timer;
                        data->timer = heading;
                        self->phase++;
                        break;
                    }
                    if (GetEntityFloorHeight(self) - self->position.components.y.parts.units > 256) {
                        self->phase = 5;
                        self->velocity.y = 0;
                        self->acceleration.y = 24;
                    } else {
                        DrillBon_HoverOverFloor(self);
                    }
                }
            }
            if ((signed char)IsInFacingArc((struct EntityBody *)self, &g_player.position.coordinates, 128) != 0 &&
                GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 4096 &&
                self->moveHeading == 0)
                data->flags |= DRILL_BON_ALERTED;
            break;
        case 1:
            goal = self->position.coordinates;
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -256);
            self->position.components.y.parts.units -= 512;
            if ((MoveEntityWithMapCollision((struct EntityBody *)self) &
                 (COLLISION_WALL | COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
                self->position.coordinates = goal;
                self->phase++;
            } else {
                self->position.coordinates = goal;
                self->phase = 3;
                self->velocity.y = 0;
                self->acceleration.y = 24;
            }
            break;
        case 2:
            if (TurnEntityToward((struct EntityBody *)self, data->timer, 32) == 0) {
                self->phase = 0;
                data->flags |= DRILL_BON_LEAVING_WALL;
            }
            break;
        case 3:
            if (self->velocity.y > 512)
                self->velocity.y = 512;
            else
                self->velocity.y += self->acceleration.y;
            MoveEntityLocal((struct EntityBody *)self, 0, -self->velocity.y, 0);
            goal = self->position.coordinates;
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -256);
            collision = MoveEntityWithMapCollision((struct EntityBody *)self);
            self->position.coordinates = goal;
            if ((collision & (COLLISION_WALL | COLLISION_FLOOR | COLLISION_CEILING)) == 0) {
                self->phase++;
                data->heightData.heights.floorHeight = data->heightData.heights.previousFloorHeight =
                    self->position.components.y.parts.units;
            }
            break;
        case 4:
            goal = self->position.coordinates;
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -256);
            floorHeight = GetEntityFloorHeight(self);
            hoverHeight = floorHeight - 192;
            if (self->position.components.y.parts.units > hoverHeight) {
                self->position.coordinates = goal;
                MoveEntityLocal((struct EntityBody *)self, 0, -self->velocity.y, 0);
                if (self->position.components.y.parts.units <= hoverHeight) {
                    self->position.components.y.parts.units = floorHeight - 192;
                    self->phase = 0;
                    data->heightData.heights.floorHeight = data->heightData.heights.previousFloorHeight =
                        self->position.components.y.parts.units;
                }
            } else {
                self->position.coordinates = goal;
                MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
                if (self->position.components.y.parts.units >= hoverHeight) {
                    self->position.components.y.parts.units = floorHeight - 192;
                    self->phase = 0;
                    data->heightData.heights.floorHeight = data->heightData.heights.previousFloorHeight =
                        self->position.components.y.parts.units;
                }
            }
            break;
        case 5:
            if (self->velocity.y > 512)
                self->velocity.y = 512;
            else
                self->velocity.y += self->acceleration.y;
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
            MoveEntityWithMapCollision((struct EntityBody *)self);
            floorHeight = GetEntityFloorHeight(self);
            if (self->position.components.y.parts.units > floorHeight - 192) {
                self->position.components.y.parts.units = floorHeight - 192;
                self->phase = 0;
                data->heightData.heights.floorHeight = data->heightData.heights.previousFloorHeight =
                    self->position.components.y.parts.units;
            }
            break;
    }
    if (data->roamPoint != 0) {
        goal.x.parts.units = g_drillBonGoalPoints[data->roamPoint].x;
        goal.y.parts.units = g_drillBonGoalPoints[data->roamPoint].y;
        goal.z.parts.units = g_drillBonGoalPoints[data->roamPoint].z;
        if (GetDistanceXZ(&goal, &self->position.coordinates) < 256) {
            SetGameFlag(FLAG_DRILL_BON_FIGHT_OVER);
            SetGameFlag(FLAG_DRILL_BON_REACHED_GOAL);
        }
    }
}

/* 0x800EF9F0 */
void DrillBon_LaunchArmAboveHalfLife(Actor *self)
{
    DrillBonData *data;
    int d;
    int heading;
    EntityPosition goal;
    PaddedShortVector muzzle;
    PaddedShortVector muzzlePosition;
    data = (DrillBonData *)&self->data;
    switch (self->phase) {
        case 0:
            d = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, d, 96);
            if ((signed char)IsInFacingArc((struct EntityBody *)self, &g_player.position.coordinates, 128) != 0) {
                self->animation = 5;
                self->phase++;
                data->timer = 20;
                return;
            }
            DrillBon_HoverOverFloor(self);
            return;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                if (data->timer != 0) {
                    data->timer--;
                    return;
                }
                self->animation = 6;
                self->phase++;
                return;
            }
            if (((signed char)self->animationFrame) == 12) {
                muzzle.x = -24;
                muzzle.y = 93;
                muzzle.z = -159;
                TransformPointByModelPart(self, 0, &muzzle, &muzzlePosition);
                SpawnDrillBonLaunchedArmWithSound(self, &muzzlePosition.x, (struct EntityRotation *)&self->rotation, 0);
                self->moveHeading = 1;
                *(signed char *)&self->parts[2].display |= PART_HIDDEN;
                *(signed char *)&self->parts[3].display |= PART_HIDDEN;
                return;
            }
            break;
        case 2:
            if ((signed char)self->animationStatus < 0) {
                self->animation = 6;
                self->phase++;
                return;
            }
            break;
        case 3:
        case 4:
            if ((signed char)self->animationStatus < 0) {
                if (self->phase == 3) {
                    if ((data->status & DRILL_BON_SKIP_ARM_LAUNCH) != 0) {
                        data->hoverWave = 0;
                        self->step = 5;
                        self->phase = 0;
                        self->subPhase = 0;
                        data->heightData.heights.floorHeight = data->heightData.heights.previousFloorHeight =
                            self->position.components.y.parts.units;
                        data->cooldown = 3;
                        self->parts[2].display &= ~PART_HIDDEN;
                        self->parts[3].display &= ~PART_HIDDEN;
                        return;
                    }
                    self->animation = 2;
                }
                self->phase++;
                return;
            }
            break;
        case 5:
            if ((signed char)self->animationStatus < 0) {
                data->status |= DRILL_BON_ARM_LAUNCHED;
            }
            if (self->moveHeading == 0) {
                self->phase++;
                data->flags &= ~DRILL_BON_ALERTED;
                return;
            }
            if (IsInCellArea(&self->position.coordinates, &g_drillBonArmLaunchRoamPoint1Cells) == 0) {
                data->roamPoint = 0;
                self->headPitchData.roamPoint = 0;
            } else {
                data->roamPoint = 1;
                self->headPitchData.roamPoint = 1;
            }
            goal.x.parts.units = g_drillBonArmLaunchGoalPoints[data->roamPoint].x;
            goal.y.parts.units = g_drillBonArmLaunchGoalPoints[data->roamPoint].y;
            goal.z.parts.units = g_drillBonArmLaunchGoalPoints[data->roamPoint].z;
            d = GetHeadingTo(&goal, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, d, 32);
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -128);
            d = MoveEntityWithMapCollision((struct EntityBody *)self);
            if ((d & 0xf00) != 0) {
                data->timer = self->rotation.heading;
                ReflectAnglesOnCollision(&self->rotation, d);
                heading = self->rotation.heading;
                self->rotation.heading = data->timer;
                data->timer = heading;
                self->phase++;
                return;
            }
            if (GetEntityFloorHeight(self) - self->position.components.y.parts.units > 256) {
                self->phase++;
                return;
            }
            DrillBon_HoverOverFloor(self);
            return;
        case 6:
            self->animation = 1;
            data->status &= ~DRILL_BON_ARM_LAUNCHED;
            self->parts[2].display &= ~PART_HIDDEN;
            self->parts[3].display &= ~PART_HIDDEN;
            self->phase++;
            return;
        case 7:
            if ((signed char)self->animationStatus < 0) {
                self->animation = 0;
                data->hoverWave = 0;
                self->step = 0;
                self->phase = 0;
                self->subPhase = 0;
                data->heightData.heights.floorHeight = data->heightData.heights.previousFloorHeight =
                    self->position.components.y.parts.units;
            }
            break;
    }
}

/* 0x800EFDDC */
void DrillBon_LobProjectiles(Actor *self)
{
    short hoverHeight;
    uint32_t facingPlayer;
    int floorHeight;
    uint32_t heading;
    int distanceXZ;
    DrillBonData *data = (DrillBonData *)&self->data;
    switch (self->phase) {
        case 0:
            floorHeight = GetEntityFloorHeight(self);
            if (256 < floorHeight - self->position.components.y.parts.units) {
                self->phase = 4;
                self->velocity.y = 0;
                self->acceleration.y = 24;
                return;
            }
            facingPlayer = IsInFacingArc((struct EntityBody *)self, &g_player.position.coordinates, 128);
            if ((signed char)facingPlayer != 0) {
                self->phase++;
                data->cooldown = 7;
                data->flags &= ~DRILL_BON_LOB_CHOSEN;
            } else {
                heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, heading, 96);
            }
            DrillBon_HoverOverFloor(self);
            return;
        case 1:
            self->animation = 9;
            PlaySoundAt(SOUND_DRILL_BON_LOB, &self->position.coordinates);
            self->phase++;
            return;
        case 2:
            if (*(signed char *)&self->animationStatus < 0) {
                if (data->cooldown != 0) {
                    distanceXZ = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
                    if ((int)distanceXZ > 3072)
                        LobDrillBonProjectileAtPlayer(self, 0);
                    else
                        LobDrillBonProjectileAtPlayer(self, 1);
                    data->cooldown--;
                    self->phase = 1;
                } else {
                    self->animation = 0;
                    self->phase++;
                    data->timer = 30;
                    data->flags &= ~DRILL_BON_ALERTED;
                }
                return;
            }
            break;
        case 3:
            if (data->timer != 0) {
                data->timer--;
            } else {
                data->hoverWave = 0;
                self->step = 0;
                self->phase = 0;
                self->subPhase = 0;
                data->heightData.heights.floorHeight = data->heightData.heights.previousFloorHeight =
                    *(uint16_t *)&self->position.components.y.parts.units;
            }
            return;
        case 4:
            if (self->velocity.y > 512) {
                self->velocity.y = 512;
            } else {
                self->velocity.y += self->acceleration.y;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
            MoveEntityWithMapCollision((struct EntityBody *)self);
            floorHeight = GetEntityFloorHeight(self);
            if ((int)self->position.components.y.parts.units > floorHeight - 192) {
                hoverHeight = (short)floorHeight - 192;
                self->position.components.y.parts.units = hoverHeight;
                self->phase = 0;
                data->heightData.heights.previousFloorHeight = hoverHeight;
                data->heightData.heights.floorHeight = hoverHeight;
            }
        case 5:
            break;
    }
}

CellArea g_drillBonRoamPoint1Cells = { -2, -16, 8, 15 };

/* 0x80106B64 */
DrillBonRoamPoint g_drillBonGoalPoints[2] = {
    { 1024, -64, -1024, 0 },
    { 1024, -576, -4096, 0 },
};

CellArea g_drillBonArmLaunchRoamPoint1Cells = { -2, -16, 8, 15 };

/* 0x80106B84 */
DrillBonRoamPoint g_drillBonArmLaunchGoalPoints[2] = {
    { 1024, -64, -1024, 0 },
    { 1024, -576, -4096, 0 },
};
