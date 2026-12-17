#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "shield_arm_shield.h"
#include "weapon.h"
#include "wrapped_weapon_updates.h"
#include "sound_names.h"

/* 0x8010A0F4 */
void ShieldArmShield_Hold(Model *self, ShieldArmShieldWork *state)
{
    Player *player = &g_player;
    int cost;
    state->fields.frame = (state->fields.frame + 1) & 255;
    if (state->fields.shrinkTimer)
        --state->fields.shrinkTimer;
    if (player->specialWeaponActive) {
        if (*(signed char *)&player->weaponLevels[player->currentSpecialWeapon][STAT_ENERGY] >= 3)
            goto hold;
        cost = player->specialWeaponShotCost;
        player->specialWeaponEnergy -= cost;
        if ((int)player->specialWeaponEnergy >= cost)
            goto hold;
    }
    RemoveModel(self);
    return;
hold:
    DrawShieldArmShield(self, state);
    --state->fields.soundTimer;
    if (!state->fields.soundTimer) {
        PlaySoundAtPlayer(SOUND_SHIELD_ARM_HOLD);
        state->fields.soundTimer = 10;
        return;
    }
}
