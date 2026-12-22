#include "effect_functions.h"
#include "ripple_spark_drawing.h"
#include "state_tables.h"

void SpawnExplosionClusterSet0(SmallEntity *source);
void SpawnExplosionClusterSet1(SmallEntity *source);
void SpawnExplosionClusterSet2(SmallEntity *source);
void SpawnExplosionClusterSet3(SmallEntity *source);

/* 0x800FA4A0 in DAT/ST2502T.BIN */
SmallEntityFunc g_crumbleDustExplosionClusterSpawners[] = {
    SpawnExplosionClusterSet0,
    SpawnExplosionClusterSet1,
    SpawnExplosionClusterSet2,
    SpawnExplosionClusterSet3,
};
