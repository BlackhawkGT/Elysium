#include "flag_names.h"
#include "game_functions.h"
#include "gameplay_state.h"
#include "life_and_energy.h"
#include "player_struct.h"
#include "position_math_functions.h"

/* 0x8004401C */
int AddEntityLife(void *object, int delta)
{
    EntityBody *entity = object;
    int16_t value;
    entity->life = (int16_t)((uint16_t)entity->life + (uint16_t)delta);
    value = entity->life;
    if (value < 0) {
        entity->life = -1;
        return -1;
    }
    if (value > (int16_t)entity->maxLife)
        entity->life = (int16_t)entity->maxLife;
    return 0;
}

/* 0x80044118 */
int AdjustSpecialWeaponReserve(Player *player, int delta)
{
    int value = (int32_t)((uint32_t)(int)player->specialWeaponReserve + (uint32_t)delta);
    if (value < 0) {
        player->specialWeaponReserve = 0;
        return -1;
    }
    if (value > player->specialWeaponMaxReserve)
        player->specialWeaponReserve = player->specialWeaponMaxReserve;
    else
        player->specialWeaponReserve = (int16_t)value;
    return 0;
}

/* 0x8004415C */
void CountEnemyDefeat(void)
{
    g_gameplayState.enemyDefeatCount++;
    g_gameplayState.secondEnemyDefeatCount++;
}

/* 0x8004406C */
uint32_t AdjustEntityLife(Player *player, int amount)
{
    short life;
    if (amount < 0) {
        if (g_gameplayPhase != 2 || IsGameFlagSet(FLAG_DAMAGE_OFF) != 0) {
            return 0;
        }
        g_lastDamage = -amount;
        g_lastDamageCopy = g_lastDamage;
    }
    if (player->life > 0 && amount < 0) {
        life = player->life + (short)amount;
        player->life = life;
        if (life < 0) {
            player->life = 0;
            return 1;
        }
        return 0;
    }
    return AddEntityLife(player, amount);
}

/* 0x80043E74 */
uint32_t AddZenny(int amount)
{
    GameplayState *gameplay = &g_gameplayState;
    if (gameplay->zenny < -amount) {
        return 0xffffffff;
    }
    gameplay->zenny += amount;
    if (gameplay->zenny > 9999999) {
        gameplay->zenny = 9999999;
    }
    return 0;
}

/* 0x80043EBC */
int AdjustReputation(int delta)
{
    GameplayState *gameplay = &g_gameplayState;
    int reputation;
    reputation = gameplay->reputation + delta;
    if (delta > 0) {
        if (reputation > 32767) {
            reputation = 32767;
        }
    } else if (reputation < -32767) {
        reputation = -32767;
    }
    gameplay->reputation = (short)reputation;
    switch (gameplay->reputationLevel) {
        case 0:
            if (reputation < 12288) {
                gameplay->reputationLevel = 1;
            }
            break;
        case 2:
            if (reputation > -12288) {
                gameplay->reputationLevel = 1;
            }
            break;
    }
    if (reputation > 16384) {
        gameplay->reputationLevel = 0;
    }
    if (reputation < -16384) {
        gameplay->reputationLevel = 2;
    }
    return gameplay->reputationLevel;
}

/* 0x80043F6C */
int AdjustUpgradeCostMeter(int delta)
{
    GameplayState *gameplay = &g_gameplayState;
    int meter;
    meter = gameplay->upgradeCostMeter + delta;
    if (delta > 0) {
        if (meter > 32767) {
            meter = 32767;
        }
    } else if (meter < -32767) {
        meter = -32767;
    }
    gameplay->upgradeCostMeter = (short)meter;
    switch (gameplay->upgradeCostLevel) {
        case 0:
            if (meter < 12288) {
                gameplay->upgradeCostLevel = 1;
            }
            break;
        case 2:
            if (meter > -12288) {
                gameplay->upgradeCostLevel = 1;
            }
            break;
    }
    if (meter > 16384) {
        gameplay->upgradeCostLevel = 0;
    }
    if (meter < -16384) {
        gameplay->upgradeCostLevel = 2;
    }
    return gameplay->upgradeCostLevel;
}
