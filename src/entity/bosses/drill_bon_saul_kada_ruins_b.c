#include "boss_functions.h"
#include "character_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_helpers.h"
#include "event_scene.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hover_gustaff.h"
#include "scene_entity_functions.h"
#include "sound_names.h"
#include "state_tables.h"
#include "struct_copies.h"

/* 0x800EB69C */
void DrillBon_SaulKadaRuinsB_Variant1_CarryAndThrowTarget(Actor *self)
{
    EntityPosition target;
    short heading;
    int distanceLimit;
    int headingDelta;
    int targetHeading;
    HoverGustaffData *data = HOVER_GUSTAFF_DATA(self);
    if (data->statusData.bytes.statusLow & 0x10) {
        target.x.value = g_player.position.components.x.value;
        target.y.value = g_player.position.components.y.value;
        target.z.value = g_player.position.components.z.value;
    } else {
        target.x.value = 0xfc000000;
        target.y.value = 0xff000000;
        target.z.value = 0xfa000000;
    }
    switch (self->phase) {
        case 0:
            if ((signed char)self->animationStatus < 0) {
                data->statusData.bytes.statusLow |= 8;
                self->phase++;
                self->animation = 11;
                self->subPhase = 0;
                data->savedHeadingData.heading.savedHeading = self->rotation.heading;
            } else {
                if (self->animationFrame == 8) {
                    PlaySoundAt(SOUND_GRAB_TARGET, &self->position.coordinates);
                }
                if (self->animationFrame >= 8) {
                    data->statusData.bytes.statusLow |= HOVER_GUSTAFF_CARRYING_TARGET;
                }
            }
            self->velocity.y -= 20;
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            MoveEntityWithMapCollision((struct EntityBody *)self);
            break;
        case 1:
            if (data->statusData.bytes.statusLow & 0x20) {
                if (self->position.components.y.parts.units <= -512) {
                    self->velocity.y += 4;
                } else {
                    self->velocity.y = 0;
                    self->position.components.y.parts.units = -512;
                }
            } else if (self->position.components.y.parts.units <= -512) {
                if (self->velocity.y < 0) {
                    self->velocity.y += 20;
                } else {
                    self->velocity.y = 0;
                    data->statusData.bytes.statusLow |= 0x20;
                }
            } else {
                self->velocity.y -= 20;
            }
            heading = self->rotation.heading;
            self->rotation.heading = data->savedHeadingData.heading.savedHeading;
            if ((signed char)IsInFacingArc((struct EntityBody *)self, &target, 512) != 0) {
                self->rotation.heading = heading;
                targetHeading = GetHeadingTo(&target, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, targetHeading, 32);
                if (self->velocity.z < -320) {
                    self->velocity.z += 16;
                } else {
                    self->velocity.z = -320;
                }
                MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
                if ((signed char)IsInFacingArc((struct EntityBody *)self, &target, 64) != 0) {
                    distanceLimit = (data->statusData.bytes.statusLow & HOVER_GUSTAFF_CHASES_PLAYER) ? 2048 : 768;
                    if (GetDistanceXZ(&self->position.coordinates, &target) < distanceLimit) {
                        if (self->position.components.y.parts.units < -512) {
                            data->statusData.bytes.statusLow |= 0x20;
                        } else {
                            data->statusData.bytes.statusLow &= 0xdf;
                        }
                        self->phase++;
                    }
                }
            } else {
                targetHeading = GetHeadingTo(&target, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, targetHeading, 32);
                headingDelta = self->rotation.heading - data->savedHeadingData.heading.savedHeading;
                data->savedHeadingData.heading.savedHeading = self->rotation.heading;
                if (self->subPhase == 0) {
                    self->rotation.heading = heading;
                    if ((signed char)IsInFacingArc((struct EntityBody *)self, &target, 512) == 0) {
                        targetHeading = GetHeadingTo(&target, &self->position.coordinates);
                        TurnEntityToward((struct EntityBody *)self, targetHeading, 64);
                        heading = self->rotation.heading;
                        self->rotation.heading = data->savedHeadingData.heading.savedHeading;
                    } else {
                        self->subPhase++;
                        self->rotation.heading = data->savedHeadingData.heading.savedHeading;
                    }
                } else {
                    heading += headingDelta;
                    self->rotation.heading = heading;
                    self->rotation.heading = data->savedHeadingData.heading.savedHeading;
                }
                if (self->velocity.z < -320) {
                    self->velocity.z += 16;
                } else {
                    self->velocity.z = -320;
                }
                MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
                self->rotation.heading = heading;
            }
            break;
        case 2:
            if (data->statusData.bytes.statusLow & 0x20) {
                if (self->position.components.y.parts.units < -512) {
                    self->velocity.y += 4;
                } else {
                    self->velocity.y = 0;
                    self->position.components.y.parts.units = -512;
                    data->statusData.bytes.statusLow &= 0xdf;
                }
            } else if (self->position.components.y.parts.units > -512) {
                self->velocity.y -= 20;
            } else {
                self->velocity.y = 0;
                data->statusData.bytes.statusLow |= 0x20;
            }
            if (self->position.components.y.parts.units == -512) {
                if ((signed char)IsInFacingArc((struct EntityBody *)self, &target, 32) != 0) {
                    self->rotation.heading = GetHeadingTo(&target, &self->position.coordinates);
                    self->phase++;
                    self->animation = 12;
                    data->statusData.bytes.statusLow &= 0xdf;
                } else {
                    targetHeading = GetHeadingTo(&target, &self->position.coordinates);
                    TurnEntityToward((struct EntityBody *)self, targetHeading, 32);
                }
            } else {
                MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
            }
            break;
        case 3:
            if (self->animationFrame == 6) {
                if (data->statusData.bytes.statusLow & 0x10) {
                    g_actors[data->target].spawn.settings.spawnSetting4 = 0x30;
                    PlaySoundAt(0x230, &self->position.coordinates);
                } else {
                    g_actors[data->target].spawn.settings.spawnSetting4 = 0x10;
                }
                PlaySoundAt(SOUND_RELEASE_TARGET, &self->position.coordinates);
                data->statusData.bytes.statusLow &= 0xf7;
                self->phase++;
            }
            break;
        case 4:
            if ((signed char)self->animationStatus < 0) {
                self->animation = 0;
                self->step = 1;
                self->phase = 0;
            }
            break;
    }
    MoveEntityWithMapCollision((struct EntityBody *)self);
}

extern ActorSceneFunc g_drillBonSaulKadaRuinsBVariant2Variants[];

/* 0x800EC390 */
void DrillBon_SaulKadaRuinsB_Variant2_RunVariant(Actor *self, EventScene *scene)
{
    g_drillBonSaulKadaRuinsBVariant2Variants[self->variant](self, &g_eventScene);
}
