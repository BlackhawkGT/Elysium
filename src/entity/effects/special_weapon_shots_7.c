#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "player_data.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "wrapped_weapon_updates.h"

/* 0x8010A160 */
void ShiningLaserEffect_FireWhileHeld(Effect *self, BladeArmBeamData *data)
{
    Player *player = &g_player;
    int cost;
    if ((short)(player->buttonsHeld & player->specialWeaponButton) != 0 &&
        (player->weaponFireFlags & PLAYER_FIRING_SPECIAL) != 0) {
        if (data->enabled != 0) {
            if ((signed char)player->weaponLevels[player->currentSpecialWeapon][1] >= 3) {
                player->specialWeaponFiring = 1;
            } else {
                cost = player->specialWeaponShotCost;
                player->specialWeaponEnergy -= cost;
                if (player->specialWeaponEnergy < cost) {
                    player->weaponFireFlags &= ~(PLAYER_SPECIAL_WEAPON_READY | PLAYER_QUEUED_SHOTS);
                    self->state++;
                } else {
                    player->specialWeaponFiring = 1;
                }
            }
        }
    } else {
        self->state++;
    }
    UpdatePlayerWeaponHitCapsule(self, data);
}
