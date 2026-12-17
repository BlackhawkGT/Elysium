#include "game_work_buffers.h"

/* 0x800B89A8 */
void ResetCollisionQueues(void)
{
    g_collisionProbeWrite = g_collisionProbeQueue;
    g_collisionBodyWrite = g_collisionBodyQueue;
}
