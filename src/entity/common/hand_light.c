#include "game_globals.h"
#include "player_record.h"
#include "player_struct.h"

/* 0x8010ACB0 */
void AddMachineGunArmBulletGlowSprite(void *self, void *data)
{
    int z;
    uint32_t *light = g_nextEffectPacket;
    uint32_t handPosition = *(uint32_t *)&g_playerBodyPoints[4];
    light[1] = 0xf00090ff;
    light[3] = 0x22000000;
    light[2] = handPosition;
    z = g_playerBodyPoints[4].packed.z;
    light[4] = 0x20000 | z;
    light[5] = 0x200000;
    light[0] = 0x4000;
    light += 6;
    g_nextEffectPacket = light;
}
