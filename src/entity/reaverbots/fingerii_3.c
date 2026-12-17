#include "ps1_libc.h"
#include "angles.h"
#include "effects_small.h"
#include "entity.h"
#include "fingerii.h"
#include "fingerii_abandoned_mine.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_spawn_helpers.h"
#include "servbot_mole.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_glyde_gun.h"

/* 0x800EDB9C */
void Fingerii_RunVariantState_AdvanceWhenPlayerNear(Actor *self, FingeriiRisingData *data)
{
    short heading;
    int turnAngle;
    switch (self->step) {
        case 0:
            if (self->phase == 0) {
                ENTITY_START_PHASE(self, 1);
                self->animation = 1;
                data->extra.timer = NEXT_RANDOM2() & 0xff;
            }
            data->extra.timer++;
            if (Fingerii_IsPlayerInZone(self, data, g_fingeriiAttackZones[self->variant]) != 0 &&
                ((g_attackClaimFlagsStorage.frames.current | g_attackClaimFlagsStorage.frames.previous) & 2) == 0) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
                data->statusData.status |= FINGERII_GLOW;
                return;
            }
            if (Fingerii_IsPlayerInBox(self, data, g_fingeriiActiveAreas[self->variant]) != 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                return;
            }
            if (Fingerii_GetDistanceToPlayer(self) < 1536 && (data->extra.timer & 0x1f) == 0) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
        case 1:
            if (self->phase == 0) {
                ENTITY_START_PHASE(self, 1);
                self->animation = 0;
                data->extra.timer = 0;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -192);
            data->riseHeight += 12;
            if (Fingerii_IsPlayerInZone(self, data, g_fingeriiAttackZones[self->variant]) != 0 &&
                ((g_attackClaimFlagsStorage.frames.current | g_attackClaimFlagsStorage.frames.previous) & 2) == 0) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
                data->statusData.status |= FINGERII_GLOW;
                return;
            }
            if (Fingerii_IsPlayerInBox(self, data, g_fingeriiActiveAreas[self->variant]) == 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            if (data->riseHeight >= g_fingeriiRiseHeights[(signed char)self->spawn.settings.spawnSetting]) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
                data->statusData.status |= FINGERII_RISEN;
                return;
            }
            break;
        case 2:
            if (self->phase == 0) {
                ENTITY_START_PHASE(self, 1);
                self->animation = 1;
                data->extra.timer = NEXT_RANDOM2() & 0xff;
            }
            heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            data->targetHeading = heading;
            turnAngle = (self->rotation.heading - heading) & ANGLE_MASK;
            if (turnAngle > ANGLE_180) {
                turnAngle -= ANGLE_360;
            }
            if (abs(turnAngle) > 32) {
                TurnEntityTowardNoSnap((struct EntityBody *)self, heading, 32);
                self->animation = 4;
            } else {
                self->rotation.heading = heading;
                self->animation = 1;
            }
            data->extra.timer++;
            if (Fingerii_IsPlayerInZone(self, data, g_fingeriiAttackZones[self->variant]) != 0 &&
                ((g_attackClaimFlagsStorage.frames.current | g_attackClaimFlagsStorage.frames.previous) & 2) == 0) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
                data->statusData.status |= FINGERII_GLOW;
                return;
            }
            if (Fingerii_GetDistanceToPlayer(self) < 1536 && (data->extra.timer & 0x1f) == 0) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
        case 3:
            if (Fingerii_CheckPlayerLeftZone(self, data) != 0) {
                self->step = data->statusData.bytes.high >> 6 & 2;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
        case 4:
            if (Fingerii_CountDownWatchTimer(self, data) != 0) {
                self->step = data->statusData.bytes.high >> 6 & 2;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
        default:
            if (Fingerii_PlayAnimation7(self, data) != 0) {
                self->step = data->statusData.bytes.high >> 6 & 2;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x80100BA4 */
int16_t g_fingeriiActiveAreas[4][4] = {
    /* 0 */ { -512, -512, 512, 512 },
    /* 1 */ { -256, 0, 256, 3072 },
    /* 2 */ { -512, -512, 512, 512 },
    /* 3 */ { -2560, -512, 2560, 1280 },
};
