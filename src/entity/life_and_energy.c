#include "player_struct.h"
#include "gameplay_state.h"
#include "life_and_energy.h"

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
