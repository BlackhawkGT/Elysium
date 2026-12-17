#include "game_task_loop.h"
#include "scene_geometry_packets.h"
#include "mission_banner.h"
#include "scene_functions.h"

/* 0x800390C0 */
void ResetSceneGeometryPacketArena(void)
{
    g_pulsingShapesEnd = g_pulsingShapes;
    g_queuedShadowsEnd = g_queuedShadows;
}

/* 0x8003B9C0 */
void HideMissionBanner(void)
{
    *(uint32_t *)&g_sceneSpriteRecord = 0;
}
