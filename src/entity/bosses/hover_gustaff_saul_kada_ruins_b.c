#include "audio_listener.h"
#include "callbacks_entity.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hangekal.h"
#include "hover_gustaff.h"
#include "menu_data.h"
#include "player_position_words.h"
#include "player_views.h"
#include "scalar_types.h"
#include "servbot_mole.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "sound_names.h"

/* 0x800ED1C8 */
void HoverGustaff_SaulKadaRuinsB_Variant1_CarryTargetAndDrop(Actor *self)
{
    HoverGustaffData *data = (HoverGustaffData *)&self->data;
    EntityPosition target;
    int heading;
    int targetHeading;
    int reach;
    int turn;
    if (data->statusData.bytes.statusLow & HOVER_GUSTAFF_CHASES_PLAYER) {
        target.x.value = g_player.position.components.x.value;
        target.y.value = g_player.position.components.y.value;
        target.z.value = g_player.position.components.z.value;
    } else {
        target.x.value = -0x4000000;
        target.y.value = -0x1000000;
        target.z.value = -0x6000000;
    }
    switch (self->phase) {
        case 0:
            if ((signed char)self->animationStatus < 0) {
                data->statusData.bytes.statusLow |= HOVER_GUSTAFF_CARRYING_TARGET;
                self->animation = 26;
                self->phase++;
                self->subPhase = 0;
            } else {
                if ((signed char)self->animationFrame == 8)
                    PlaySoundAt(SOUND_GRAB_TARGET, &self->position.coordinates);
                if ((signed char)self->animationFrame >= 8)
                    data->statusData.bytes.statusLow |= HOVER_GUSTAFF_CARRYING_TARGET;
            }
            if (self->velocity.z < -320)
                self->velocity.z += 4;
            else
                self->velocity.z = -320;
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            MoveEntityWithMapCollision((struct EntityBody *)self);
            break;
        case 1:
            heading = self->rotation.heading;
            self->rotation.heading = data->savedHeadingData.heading.savedHeading;
            if ((signed char)IsInFacingArc((struct EntityBody *)self, &target, 512) != 0) {
                self->rotation.heading = heading;
                targetHeading = GetHeadingTo(&target, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, targetHeading, 32);
                if (self->velocity.z > -320)
                    self->velocity.z -= 4;
                else
                    self->velocity.z = -320;
                MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
                if ((signed char)IsInFacingArc((struct EntityBody *)self, &target, 64) != 0) {
                    reach = (data->statusData.bytes.statusLow & HOVER_GUSTAFF_CHASES_PLAYER) ? 2048 : 768;
                    if (GetDistanceXZ(&self->position.coordinates, &target) < reach)
                        self->phase++;
                }
            } else {
                targetHeading = GetHeadingTo(&target, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, targetHeading, 32);
                turn = self->rotation.heading - data->savedHeadingData.heading.savedHeading;
                data->savedHeadingData.heading.savedHeading = *(uint16_t *)&self->rotation.heading;
                if (self->subPhase == 0) {
                    self->rotation.heading = heading;
                    if ((signed char)IsInFacingArc((struct EntityBody *)self, &target, 512) == 0) {
                        targetHeading = GetHeadingTo(&target, &self->position.coordinates);
                        TurnEntityToward((struct EntityBody *)self, targetHeading, 64);
                        heading = self->rotation.heading;
                        self->rotation.heading = data->savedHeadingData.heading.savedHeading;
                    } else {
                        self->subPhase = 1;
                        self->rotation.heading = data->savedHeadingData.heading.savedHeading;
                    }
                } else {
                    self->rotation.heading = heading + turn;
                    heading = (int16_t)(heading + turn);
                    self->rotation.heading = data->savedHeadingData.heading.savedHeading;
                }
                if (self->velocity.z > -320)
                    self->velocity.z -= 4;
                else
                    self->velocity.z = -320;
                MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
                self->rotation.heading = heading;
            }
            break;
        case 2:
            if ((signed char)IsInFacingArc((struct EntityBody *)self, &target, 32) != 0) {
                self->rotation.heading = GetHeadingTo(&target, &self->position.coordinates);
                self->phase++;
                self->animation = 27;
            } else {
                targetHeading = GetHeadingTo(&target, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, targetHeading, 32);
            }
            break;
        case 3:
            if ((signed char)self->animationFrame == 11) {
                if (data->statusData.bytes.statusLow & HOVER_GUSTAFF_CHASES_PLAYER)
                    g_actors[data->target].spawn.settings.spawnSetting4 = 0x30;
                else
                    g_actors[data->target].spawn.settings.spawnSetting4 = 0x10;
                PlaySoundAt(SOUND_RELEASE_TARGET, &self->position.coordinates);
                data->statusData.bytes.statusLow &= ~HOVER_GUSTAFF_CARRYING_TARGET;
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
