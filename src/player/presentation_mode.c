#include "game_macros.h"
#include "main_flow_functions.h"
#include "player_functions.h"

/* 0x800B0768 */
int EnsurePresentationMode(int mode)
{
    if (g_drawBufferIndex) {
        SetPrimPacketBank(mode);
        return 1;
    }
    return 0;
}
