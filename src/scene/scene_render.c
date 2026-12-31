#include "game_task_loop.h"
#include "scene_geometry_packets.h"

/* 0x800390C0 */
void ResetSceneGeometryPacketArena(void)
{
    g_pulsingShapesEnd = g_pulsingShapes;
    g_queuedShadowsEnd = g_queuedShadows;
}
