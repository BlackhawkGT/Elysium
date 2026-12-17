#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "spawn_track.h"
#include "spawners.h"

/* 0x800462E4 */
uint32_t UntrackSpawn(Actor *entity)
{
    uint32_t index;
    uint32_t pool;
    SpawnTrack *track;
    uint32_t mask;
    unsigned i;
    unsigned bitIndex;
    unsigned k;
    Spawner *spawner;

    pool = GetEntityPool(entity->index);
    index = entity->index - pool;
    track = g_spawnTracks;
    for (i = 0; i < 2; i++) {
        mask = g_usedSpawnTracks[i];
        for (bitIndex = 32; bitIndex-- > 0;) {
            if ((int32_t)mask < 0 && ((signed char)track->poolAndKind & 0xf0U) == pool && track->slot == index) {
                /* The loop never advances spawner, so only the first group is compared. */
                spawner = g_spawners.groups;
                for (k = 3; k-- > 0;) {
                    if (spawner->flagData.bytes.kind == (track->poolAndKind & 3U)) {
                        g_usedSpawnTracks[i] ^= 1u << bitIndex;
                        spawner->population.group.liveCount--;
                        return 0xffffffff;
                    }
                }
            }
            track++;
            mask <<= 1;
        }
    }
    return 0;
}
