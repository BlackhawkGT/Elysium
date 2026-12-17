#ifndef MML2_ZIMMERMAN_SPAWN_TABLES_H
#define MML2_ZIMMERMAN_SPAWN_TABLES_H
#include "game_globals.h"
#include "defense_platform_wave_tables.h"
typedef struct ZimmermanWaveSpawns {
    uint8_t first[4];
    uint8_t second[4];
    uint8_t next[4];
    uint8_t waveFirst[4];
} ZimmermanWaveSpawns;
extern ZimmermanWaveSpawns g_zimmermanWaveSpawns;
#define g_zimmermanFirstSpawn (g_zimmermanWaveSpawns.first)
#define g_zimmermanNextSpawn (g_zimmermanWaveSpawns.next)
#define g_zimmermanWaveFirstSpawn (g_zimmermanWaveSpawns.waveFirst)
#define g_zimmermanWaveSecondSpawn (g_zimmermanWaveSpawns.second)
#endif
