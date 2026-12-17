#include "main_player_cell_bounds.h"
#include "player_struct.h"
#include "game_globals.h"

/* 0x800468B8 */
uint32_t IsPlayerInCellRectangle(uint32_t originX, uint32_t originZ, uint32_t width, uint32_t height)
{
    Player *player = &g_player;
    uint32_t x = (uint32_t)(player->position.coordinates.x.parts.units >> 9) - originX;
    uint32_t z = (uint32_t)(player->position.coordinates.z.parts.units >> 9) - originZ;
    if (x < width && z < height) {
        return 1;
    }
    return 0;
}
