#include "game_globals.h"
#include "spawner_operations.h"

static inline int HasMoreSpawners(int remaining)
{
    return remaining != 0;
}

/* 0x80046A24 */
void ForgetAllReleasedSpawns(void)
{
    Spawner *record = g_spawners.groups;
    int remaining = 2;
    do {
        if (record->flagData.bytes.flags != 0) {
            ForgetReleasedSpawns(record);
        }
        record++;
    } while (HasMoreSpawners(remaining--));
}
