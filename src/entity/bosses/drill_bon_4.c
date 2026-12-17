#include "frame_counter.h"
#include "boss_functions.h"
#include "cached_player_position.h"
#include "drill_bon.h"
#include "drill_bon_work.h"
#include "drill_bon_steps.h"
#include "entity.h"
#include "flag_names.h"
#include "game_macros.h"
#include "game_functions.h"
#include "game_globals.h"
#include "map_piece.h"
#include "sound_names.h"

/* 0x800EF238 */
void DrillBon_ChargeWithDrill(Actor *self)
{
    DrillBonData *data;
    int floorHeight;
    short spawnPoint[3];
    uint16_t savedHeading;
    int heading;
    data = DRILL_BON_DATA(self);
    switch (self->phase) {
        case 0:
            heading = GetHeadingTo(&g_cachedPlayerPosition, &self->position.coordinates);
            TurnEntityToward((EntityBody *)self, (int16_t)heading, 96);
            if ((signed char)IsInFacingArc((EntityBody *)self, &g_cachedPlayerPosition, 128) &&
                self->position.components.y.parts.units == data->heightData.heights.floorHeight) {
                self->animation = 2;
                self->phase++;
                data->status = 2;
                return;
            }
            DrillBon_HoverOverFloor(self);
            return;
        case 1:
        case 2:
            if ((signed char)self->animationStatus < 0) {
                if (self->phase == 2) {
                    self->animation = 4;
                    self->extraCollisionShapes = &g_drillBonExtraCollisionShapes[1];
                    data->flags |= DRILL_BON_DRILL_SPINNING;
                    self->phase++;
                    self->subPhase = 0;
                    data->hoverWave = 1639;
                    data->timer = 5;
                    self->velocity.z = 0;
                    self->acceleration.z = -128;
                    return;
                }
                self->animation = 3;
                PlaySoundAt(SOUND_DRILL_BON_DRILL, &self->position.coordinates);
                self->pitchSpeed = 12;
                self->phase++;
                return;
            }
            break;
        case 3:
            if (data->timer != 4) {
                if (data->timer != 9) {
                    data->hoverWave -= 409;
                    data->timer++;
                } else {
                    data->hoverWave = 0;
                    data->timer = 0;
                }
            } else {
                data->hoverWave = 2048;
                data->timer++;
            }
            if ((signed char)IsInFacingArc((EntityBody *)self, &g_cachedPlayerPosition, 512) && self->subPhase == 0) {
                EntityPosition *position = &self->position.components;

                if (GetDistanceXZ(&g_cachedPlayerPosition, position) > 1024) {
                    heading = GetHeadingTo(&g_cachedPlayerPosition, position);
                    TurnEntityToward((EntityBody *)self, (int16_t)heading, 32);
                }
                if (self->velocity.z < -1024) {
                    self->velocity.z = -1024;
                } else {
                    self->velocity.z += self->acceleration.z;
                }
            } else {
                if (self->velocity.z > 0) {
                    self->phase++;
                    return;
                }
                if (self->subPhase == 0) {
                    self->acceleration.z = 20;
                    self->spawn.values.spawnValue2 = self->rotation.heading;
                    self->subPhase++;
                } else {
                    savedHeading = self->rotation.heading;
                    self->rotation.heading = self->spawn.values.spawnValue2;
                    self->spawn.values.spawnValue2 = savedHeading;
                }
                self->velocity.z += self->acceleration.z;
                {
                    EntityPosition *position = &self->position.components;
                    heading = GetHeadingTo(&g_cachedPlayerPosition, position);
                    TurnEntityToward((EntityBody *)self, (int16_t)heading, 16);
                    savedHeading = self->rotation.heading;
                    self->rotation.heading = self->spawn.values.spawnValue2;
                    heading = GetHeadingTo(&g_cachedPlayerPosition, position);
                    TurnEntityToward((EntityBody *)self, (int16_t)heading, 64);
                    self->spawn.values.spawnValue2 = self->rotation.heading;
                    self->rotation.heading = savedHeading;
                }
            }
            MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
            if (self->subPhase != 0) {
                savedHeading = self->rotation.heading;
                self->rotation.heading = self->spawn.values.spawnValue2;
                self->spawn.values.spawnValue2 = savedHeading;
            }
            MoveEntityWithMapCollision((EntityBody *)self);
            if (self->velocity.z == 0) {
                self->phase++;
            }
            self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self) - 192;
            return;
        case 4:
            if (data->cooldown != 0) {
                if (data->timer != 4) {
                    if (data->timer != 9) {
                        data->hoverWave -= 409;
                        data->timer++;
                    } else {
                        data->hoverWave = 0;
                        data->timer = 0;
                    }
                } else {
                    data->hoverWave = 2048;
                    data->timer++;
                }
                heading = GetHeadingTo(&g_cachedPlayerPosition, &self->position.coordinates);
                TurnEntityToward((EntityBody *)self, (int16_t)heading, 96);
                if ((signed char)IsInFacingArc((EntityBody *)self, &g_cachedPlayerPosition, 128)) {
                    self->phase = 3;
                    self->subPhase = 0;
                    self->velocity.z = 0;
                    self->acceleration.z = -128;
                    data->cooldown--;
                }
                return;
            }
            self->phase++;
            self->animation = 16;
            self->subPhase = 0;
            if (data->flags & DRILL_BON_DRILL_SPINNING) {
                data->flags &= ~DRILL_BON_DRILL_SPINNING;
                PlaySoundAt(SOUND_DRILL_BON_DRILL_STOP, &self->position.coordinates);
            }
            return;
        case 5:
            if ((signed char)self->animationStatus < 0) {
                data->status = 1;
                self->animation = 17;
                self->extraCollisionShapes = g_drillBonExtraCollisionShapes;
                self->phase++;
                self->velocity.y = 0;
                self->acceleration.y = 16;
                data->flags |= DRILL_BON_FALLING;
                self->airborne = 1;
            }
            break;
        case 6:
            self->velocity.y += self->acceleration.y;
            MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, 0);
            DrillBon_MoveWithCollision(self);
            if (data->contact & DRILL_BON_CONTACT_LANDED) {
                if (self->subPhase == 0) {
                    self->velocity.y = -(self->velocity.y / 2);
                    self->subPhase = 1;
                    self->animation = 19;
                    self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self) + 133;
                    self->collisionShape = &g_drillBonBuriedCollisionShape;
                    return;
                }
                data->flags &= ~DRILL_BON_FALLING;
                self->phase++;
                {
                    uint16_t cell = GetMapCellAt(&self->position.coordinates)->attribute;
                    if ((cell & 0x4000) != 0 && ((cell & 0x1f) - 5U) < 4U) {
                        data->status |= DRILL_BON_SINKING;
                    }
                }
            }
            break;
        case 7:
            if (data->status & DRILL_BON_SINKING) {
                floorHeight = GetEntityFloorHeight((EntityBody *)self);
                if (floorHeight + 64 < self->position.components.y.parts.units) {
                    data->timer = 30;
                    self->phase++;
                    return;
                }
                data->flags |= DRILL_BON_BURNING;
                if ((g_frameCounter & 7) == 0) {
                    spawnPoint[0] = self->position.components.x.parts.units;
                    spawnPoint[1] = floorHeight;
                    spawnPoint[2] = self->position.components.z.parts.units;
                    SpawnFlameTrail((EntityBody *)self, 1, spawnPoint);
                }
                self->position.components.y.parts.units += 2;
                if (AddEntityLife(self, -2) != 0) {
                    self->step = 2;
                    self->phase = 0;
                }
            } else if ((signed char)self->animationStatus < 0) {
                data->timer = 30;
                self->phase++;
                return;
            }
            break;
        case 8:
            if (data->status & DRILL_BON_SINKING) {
                floorHeight = GetEntityFloorHeight((EntityBody *)self);
                if (floorHeight + 64 < self->position.components.y.parts.units) {
                    if (data->timer == 0) {
                        self->step = 4;
                        self->phase = 0;
                        self->subPhase = 0;
                        self->spawn.settings.spawnSetting2 = 1;
                    } else {
                        data->timer--;
                    }
                } else {
                    self->position.components.y.parts.units += 2;
                }
                if ((g_frameCounter & 7) == 0) {
                    spawnPoint[0] = self->position.components.x.parts.units;
                    spawnPoint[1] = floorHeight;
                    spawnPoint[2] = self->position.components.z.parts.units;
                    SpawnFlameTrail((EntityBody *)self, 1, spawnPoint);
                }
                if (AddEntityLife(self, -2) != 0) {
                    self->step = 2;
                    self->phase = 0;
                }
            } else {
                if (data->timer == 0) {
                    self->step = 4;
                    self->phase = 0;
                    self->subPhase = 0;
                    self->spawn.settings.spawnSetting2 = 1;
                } else {
                    data->timer--;
                }
            }
            break;
    }
}
