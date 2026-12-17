#include "game_bin_gameplay.h"

/* 0x800C0298 */
void IncrementSceneCommandCounter(void)
{
    g_gameplayState.sceneCommandCounter++;
}
