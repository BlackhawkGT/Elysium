#include "main_resource_slots.h"
#include "spawner_runtime.h"

/* 0x800469DC */
void SetSpawnerKindsEnabled(uint32_t flags, int clear)
{
    uint32_t mask = flags << 8;

    if (clear == 0) {
        g_spawnerFlags |= mask;
        return;
    }
    g_spawnerFlags &= ~mask;
}
