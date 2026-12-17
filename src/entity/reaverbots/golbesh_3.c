#include "angles.h"
#include "effects_small.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "golbesh_horokko.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "weapon_functions.h"

/* 0x800EB9A8 */
void Golbesh_PickAnimation(Actor *self)
{
    uint32_t mode = GOLBESH_DATA(self)->mode;
    self->animation = g_golbeshModeAnimations[(mode & 0x30) >> 4];
    self->spawn.settings.spawnSetting4 = g_golbeshModeStartFrames[(mode & 0x30) >> 4];
}

/* 0x800EB8D4 */
uint32_t Golbesh_RaiseGuardIfShotAt(Actor *self)
{
    Player *player = &g_player;
    int headingDelta;
    if ((GOLBESH_DATA(self)->mode & 0x40) == 0) {
        headingDelta = ShortestAngleDelta12((int)self->rotation.heading,
                                            player->rotation.heading - player->rotationOffset.heading);
        if ((ANGLE_180 <= headingDelta + 1024U) &&
            ((player->weaponFireFlags & (PLAYER_FIRING_SPECIAL | PLAYER_FIRING_MAIN)) != 0)) {
            self->step = 5;
            ENTITY_RESET_PHASE(self);
            return 1;
        }
    }
    return 0;
}
