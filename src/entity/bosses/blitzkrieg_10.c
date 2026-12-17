#include "blitzkrieg_calls.h"
#include "struct_copies.h"
#include "blitzkrieg.h"
#include "boss_functions.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_helpers.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "machine_functions.h"
#include "model_state_views.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "servbot_mole.h"
#include "stage_data.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "math_macros.h"

/* 0x800F5598 */
void ServbotMole_ShakeAndTurnToPlayer(Actor *self)
{
    int d;
    switch (self->phase) {
        case 0:
            self->turnSpeed = 48;
            g_servbotMoleData->timer = 20;
            self->subPhase = 0;
            self->phase++;
        case 1:
            self->position.components.y.value = GetEntityFloorHeight(self) << 16;
            if (++self->subPhase & 1)
                self->position.components.y.value += 0x40000;
            d = ABS(TurnEntityToward((struct EntityBody *)self, g_servbotMoleData->headingToPlayer, self->turnSpeed) <=
                    self->turnSpeed);
            if (g_servbotMoleData->timer != 0)
                g_servbotMoleData->timer--;
            if (d <= self->turnSpeed && g_servbotMoleData->timer == 0) {
                self->position.components.y.value = GetEntityFloorHeight(self) << 16;
                if (GetEntityFloorHeight((EntityBody *)&g_player) < 0) {
                    self->step = 7;
                } else {
                    self->step = 6;
                }
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    SpawnAnimatedSpriteAtRandomGroundSpot(self);
}

/* ABS evaluates its argument twice, so the turn call runs twice. */
/* 0x800F0C34 */
void Blitzkrieg_StartBurrowFight(Actor *self)
{
    switch (self->phase) {
        case 0:
            g_blitzkriegData->statusData.status |= BLITZKRIEG_HIT_SHAPES_OFF;
            self->phase++;
            Blitzkrieg_SpawnMessageTrigger(0x65);
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (0 > g_playerPosZ.parts.units) {
                    g_blitzkriegData->moveHeading = 2048;
                } else {
                    g_blitzkriegData->moveHeading = 0;
                }
                self->animation = 0xd;
                self->phase += 2;
                return;
            }
            break;
        case 2:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 0xd;
                self->phase++;
                return;
            }
            break;
        case 3:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (ABS(TurnEntityToward((struct EntityBody *)self, (uint16_t)g_blitzkriegData->moveHeading,
                                         self->turnSpeed)) < self->turnSpeed) {
                    g_blitzkriegData->statusData.status &= ~BLITZKRIEG_HIT_SHAPES_OFF;
                    g_blitzkriegData->motionKind = 0;
                    self->step = 1;
                    ENTITY_RESET_PHASE(self);
                }
            }
    }
}
