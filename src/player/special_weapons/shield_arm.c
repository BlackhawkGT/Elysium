#include "angles.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player_struct.h"
#include "random.h"
#include "scalar_types.h"
#include "shield_arm_shield.h"
#include "sound_names.h"
#include "weapon.h"
#include "wrapped_weapon_updates.h"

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

/* 0x8010A004 */
void UpdateShieldArmShield(Model *self)
{
    g_shieldArmShieldStates[self->state](self, (ShieldArmShieldWork *)&self->rotation);
}

/* 0x8010A040 */
void ShieldArmShield_Init(Model *self, ShieldArmShieldWork *data)
{
    unsigned int count;
    uint32_t random;
    count = 0;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    data->fields.shrinkTimer = 3;
    data->fields.frame = g_frameCounter & 0x1ff;
    data->fields.soundTimer = 21;
    do {
        random = NEXT_RANDOM_SEED2(g_randomSeed);
        data->fields.angles[count] = random & ANGLE_MASK;
        g_randomSeed = random;
        count++;
    } while (count < 48);
    DrawShieldArmShield(self, data);
    PlaySoundAtPlayer(SOUND_SHIELD_ARM_RAISE);
    self->state++;
}
