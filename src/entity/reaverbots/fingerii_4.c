#include "ps1_libc.h"
#include "angles.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fingerii.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800EE224 */
void Fingerii_RunVariantState_RiseAndWatchPlayer(Actor *self, FingeriiRisingData *data)
{
    short playerHeading;
    int headingDiff;
    uint32_t seed;
    switch (self->step) {
        case 0:
            if (self->phase == 0) {
                ENTITY_START_PHASE(self, 1);
                self->animation = 1;
                data->extra.timer = 0;
            }
            if (Fingerii_IsPlayerInBox(self, data, g_fingeriiActiveAreas[self->variant]) == 0) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
                break;
            }
            if (Fingerii_IsPlayerInZone(self, data, g_fingeriiAttackZones[self->variant]) != 0 &&
                ((g_attackClaimFlagsStorage.frames.current | g_attackClaimFlagsStorage.frames.previous) & 2) == 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                data->statusData.status |= FINGERII_GLOW;
            }
            break;
        case 1:
            if (self->phase == 0) {
                ENTITY_START_PHASE(self, 1);
                self->animation = 3;
                data->extra.timer = 0;
            }
            if (Fingerii_IsPlayerInBox(self, data, g_fingeriiActiveAreas[self->variant]) == 0) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
                data->statusData.status = data->statusData.status & ~FINGERII_GLOW | FINGERII_GLOW_OFF;
                return;
            }
            if (Fingerii_IsPlayerInZone(self, data, g_fingeriiAttackZones[self->variant]) == 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                data->statusData.status = data->statusData.status & ~FINGERII_GLOW | FINGERII_GLOW_OFF;
            }
            break;
        case 2:
            if (self->phase == 0) {
                ENTITY_START_PHASE(self, 1);
                self->animation = 0;
                data->extra.timer = 0;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -192);
            data->riseHeight += 12;
            if (data->riseHeight >= g_fingeriiRiseHeights[(signed char)self->spawn.settings.spawnSetting]) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
                data->statusData.status |= FINGERII_RISEN;
                break;
            }
            if (Fingerii_IsPlayerInZone(self, data, g_fingeriiAttackZones[self->variant]) != 0 &&
                ((g_attackClaimFlagsStorage.frames.current | g_attackClaimFlagsStorage.frames.previous) & 2) == 0) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
                data->statusData.status |= FINGERII_GLOW;
            }
            break;
        case 3:
            if (self->phase == 0) {
                ENTITY_START_PHASE(self, 1);
                self->animation = 0;
                data->extra.timer = 0;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -192);
            data->riseHeight += 12;
            if (data->riseHeight >= g_fingeriiRiseHeights[(signed char)self->spawn.settings.spawnSetting]) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
                data->statusData.status = data->statusData.status & ~FINGERII_GLOW | 0x8020;
                break;
            }
            if (Fingerii_IsPlayerInZone(self, data, g_fingeriiAttackZones[self->variant]) == 0) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
                data->statusData.status = data->statusData.status & ~FINGERII_GLOW | FINGERII_GLOW_OFF;
            }
            break;
        case 4:
            if (self->phase == 0) {
                ENTITY_START_PHASE(self, 1);
                self->animation = 1;
                seed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
                g_randomSeed = seed;
                data->extra.timer = seed & 0xff;
            }
            playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            data->targetHeading = playerHeading;
            headingDiff = (self->rotation.heading - playerHeading) & ANGLE_MASK;
            if (headingDiff > ANGLE_180) {
                headingDiff -= ANGLE_360;
            }
            if (abs(headingDiff) > 32) {
                TurnEntityTowardNoSnap((struct EntityBody *)self, playerHeading, 32);
                self->animation = 4;
            } else {
                self->rotation.heading = playerHeading;
                self->animation = 1;
            }
            data->extra.timer++;
            if (Fingerii_IsPlayerInZone(self, data, g_fingeriiAttackZones[self->variant]) != 0 &&
                ((g_attackClaimFlagsStorage.frames.current | g_attackClaimFlagsStorage.frames.previous) & 2) == 0) {
                self->step = 5;
                ENTITY_RESET_PHASE(self);
                data->statusData.status |= FINGERII_GLOW;
            }
            break;
        case 5:
            if (Fingerii_CheckPlayerLeftZone(self, data) != 0) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x80100BC4 */
int16_t g_fingeriiRiseHeights[2] = { 2560, 3072 };

/* 0x80100B84 */
int16_t g_fingeriiAttackZones[4][4] = {
    /* 0 */ { -1024, -1024, 1024, 1024 },
    /* 1 */ { -768, -768, 768, 768 },
    /* 2 */ { -240, -240, 240, 240 },
    /* 3 */ { -384, -512, 384, 512 },
};
