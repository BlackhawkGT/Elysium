#include "angles.h"
#include "colors.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player_status_trail_work.h"
#include "player_struct.h"
#include "random.h"

/* 0x800D7174 */
void PlayerStatusTrails_Init(Model *self, PlayerStatusTrailWork *trail)
{
    Player *player = &g_player;
    uint16_t status;
    signed char part;
    uint32_t random;

    trail->head = 0;
    trail->count = 0;
    switch (self->variant) {
        case 0:
        case 1:
            trail->verticalStep = (NEXT_RANDOM2() & 0xf) + 8;
            trail->heading = NEXT_RANDOM2() & 0xf00;
            trail->x[0] = self->position.components.x.parts.units;
            trail->y[0] = self->position.components.y.parts.units;
            trail->z[0] = self->position.components.z.parts.units;
            trail->width = 4;
            if (self->variant != 0) {
                trail->pageUv = 0xe1000220;
                trail->colorStep = 0x20202;
            } else {
                trail->pageUv = 0xe1000240;
                trail->colorStep = 0x20202;
            }
            self->state++;
            break;
        case 2:
            trail->verticalStep = (NEXT_RANDOM2() & 1) + 10;
            part = self->spawn.settings.spawnSetting;
            random = NEXT_RANDOM2();
            trail->heading = (part * 2 + (random & 3)) * 0x100 & ANGLE_MASK;
            trail->x[0] = player->partPositions[(signed char)self->spawn.settings.spawnSetting].x;
            trail->y[0] = player->partPositions[(signed char)self->spawn.settings.spawnSetting].y;
            trail->z[0] = player->partPositions[(signed char)self->spawn.settings.spawnSetting].z;
            trail->pageUv = 0xe1000220;
            trail->colorStep = 0x808;
            trail->width = 3;
            status = player->status;
            if ((status & (PLAYER_FREEZING | PLAYER_BURNING | PLAYER_ON_FREEZING_FLOOR | PLAYER_ON_HOT_FLOOR)) == 0) {
                player->tint = PLAYER_STATUS_TRAIL_BASE_COLOR + trail->count * 0x808 - trail->count * 0x80000;
            }
            if ((status & (PLAYER_BUSTER_WEAKENED | PLAYER_ON_WEAKENING_FLOOR)) == 0) {
                self->state += 2;
                break;
            }
            self->state++;
            break;
    }
    DrawPlayerStatusTrails(self, trail);
}

/* 0x800D73B0 */
void PlayerStatusTrails_FollowWhileActive(Model *self, PlayerStatusTrailWork *trail)
{
    Player *player = &g_player;
    int newest;

    trail->count++;
    if (trail->count > 16) {
        trail->count = 16;
    }
    trail->head = (trail->head + 1) & 0xf;
    newest = trail->head;
    switch (self->variant) {
        case 0:
        case 1:
            trail->x[newest] = self->position.components.x.parts.units;
            trail->y[newest] = self->position.components.y.parts.units;
            trail->z[newest] = self->position.components.z.parts.units;
            if (self->subPhase != 0) {
                self->state++;
            }
            break;
        case 2:
            if (self->position.components.x.value != 0 || self->position.components.z.value != 0) {
                int i;
                for (i = 0; i < trail->count; i++) {
                    trail->x[i] += self->position.components.x.parts.units;
                    trail->z[i] += self->position.components.z.parts.units;
                }
                FIObjectPlaced(self); /* frame interpolation */
                self->position.components.x.value = 0;
                self->position.components.z.value = 0;
            }
            trail->x[newest] = player->partPositions[(signed char)self->spawn.settings.spawnSetting].x;
            trail->y[newest] = player->partPositions[(signed char)self->spawn.settings.spawnSetting].y;
            trail->z[newest] = player->partPositions[(signed char)self->spawn.settings.spawnSetting].z;
            if ((player->status &
                 (PLAYER_FREEZING | PLAYER_BURNING | PLAYER_ON_FREEZING_FLOOR | PLAYER_ON_HOT_FLOOR)) == 0) {
                player->tint = PLAYER_STATUS_TRAIL_BASE_COLOR + trail->count * 0x808 - trail->count * 0x80000;
            }
            if ((player->status & (PLAYER_BUSTER_WEAKENED | PLAYER_ON_WEAKENING_FLOOR)) == 0 && player->life >= 0 &&
                player->action != 0xe && player->action != 0xf) {
                self->state++;
            }
            break;
    }
    DrawPlayerStatusTrails(self, trail);
}

/* 0x800D75D4 */
void PlayerStatusTrails_FadeOut(Model *self, PlayerStatusTrailWork *trail)
{
    Player *player = &g_player;
    switch (self->variant) {
        case 0:
        case 1:
            if (--trail->count < 0) {
                player->eyeFrame = 0;
                player->mouthFrame = 0;
                RemoveModel(self);
                return;
            }
            break;
        case 2:
            if (--trail->count < 0 || (player->status & (PLAYER_BUSTER_WEAKENED | PLAYER_ON_WEAKENING_FLOOR)) != 0) {
                player->status &= (PLAYER_STATUSES | PLAYER_FLOOR_STATUSES | PLAYER_FREEZING_EFFECT_SHOWN |
                                   PLAYER_BURNING_EFFECT_SHOWN | PLAYER_NUMB_EFFECT_SHOWN);
                player->eyeFrame = 0;
                player->mouthFrame = 0;
                RemoveModel(self);
                return;
            }
            /* Each step of the count adds 8 to red and green and takes 8 from blue. */
            player->tint = PLAYER_STATUS_TRAIL_BASE_COLOR + trail->count * 0x808 - trail->count * 0x80000;
            break;
    }
    DrawPlayerStatusTrails(self, trail);
}

extern PlayerStatusTrailFunc g_playerStatusTrailsStates[];

/* 0x800D7138 */
void UpdatePlayerStatusTrails(Model *self)
{
    g_playerStatusTrailsStates[self->state](self, (PlayerStatusTrailWork *)&self->rotation);
}
