#include "effect_functions.h"
#include "ripple_spark_drawing.h"
#include "state_tables.h"

void CrumbleDust_DoNothing(SmallEntity *self);
void MotherZoneC_WhiteOutAfterWojigairon(SmallEntity *self);
void CrumbleDust_DoNothing2(SmallEntity *self);
void CrumbleDust_DoNothing3(SmallEntity *self);
void CrumbleDust_DoNothing4(SmallEntity *self);
void CrumbleDust_DoNothing5(SmallEntity *self);

/* 0x800F2694 */
SmallEntityFunc g_motherZoneCSpawnerVariants[] = {
    CrumbleDust_DoNothing,  MotherZoneC_WhiteOutAfterWojigairon,
    CrumbleDust_DoNothing2, CrumbleDust_DoNothing3,
    CrumbleDust_DoNothing4, CrumbleDust_DoNothing5,
};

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

void CrumbleDust_DoNothing6(SmallEntity *self);
void CrumbleDust_DoNothing7(SmallEntity *self);
void CrumbleDust_DoNothing8(SmallEntity *self);
void CrumbleDust_DoNothing9(SmallEntity *self);

/* 0x800FF6E8 */
SmallEntityFunc g_kimotomaCavernsCrumbleDustVariants[] = {
    CrumbleDust_DoNothing,  CrumbleDust_DoNothing2, CrumbleDust_DoNothing3,
    CrumbleDust_DoNothing4, CrumbleDust_DoNothing5, CrumbleDust_DoNothing6,
    CrumbleDust_DoNothing7, CrumbleDust_DoNothing8, CrumbleDust_DoNothing9,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_crumble_dust_data[] = {
    {"DAT/ST2502T.BIN", (void *)&g_crumbleDustExplosionClusterSpawners, sizeof(g_crumbleDustExplosionClusterSpawners)},
    {"DAT/ST25T.BIN", (void *)&g_crumbleDustExplosionClusterSpawners, sizeof(g_crumbleDustExplosionClusterSpawners)},
    {"DAT/ST2AT.BIN", (void *)&g_crumbleDustExplosionClusterSpawners, sizeof(g_crumbleDustExplosionClusterSpawners)},
    {"DAT/ST2BT.BIN", (void *)&g_crumbleDustExplosionClusterSpawners, sizeof(g_crumbleDustExplosionClusterSpawners)},
    {"DAT/ST3001T.BIN", (void *)&g_crumbleDustExplosionClusterSpawners, sizeof(g_crumbleDustExplosionClusterSpawners)},
    {"DAT/ST30T.BIN", (void *)&g_crumbleDustExplosionClusterSpawners, sizeof(g_crumbleDustExplosionClusterSpawners)},
    {"DAT/ST31T.BIN", (void *)&g_crumbleDustExplosionClusterSpawners, sizeof(g_crumbleDustExplosionClusterSpawners)},
    {"DAT/ST36T.BIN", (void *)&g_crumbleDustExplosionClusterSpawners, sizeof(g_crumbleDustExplosionClusterSpawners)},
    {"DAT/ST37T.BIN", (void *)&g_crumbleDustExplosionClusterSpawners, sizeof(g_crumbleDustExplosionClusterSpawners)},
    {"DAT/ST38T.BIN", (void *)&g_crumbleDustExplosionClusterSpawners, sizeof(g_crumbleDustExplosionClusterSpawners)},
    {"DAT/ST45T.BIN", (void *)&g_motherZoneCSpawnerVariants, sizeof(g_motherZoneCSpawnerVariants)},
    {"DAT/ST4DT.BIN", (void *)&g_crumbleDustExplosionClusterSpawners, sizeof(g_crumbleDustExplosionClusterSpawners)},
    {"DAT/ST4ET.BIN", (void *)&g_crumbleDustExplosionClusterSpawners, sizeof(g_crumbleDustExplosionClusterSpawners)},
    {"DAT/ST50T.BIN", (void *)&g_kimotomaCavernsCrumbleDustVariants, sizeof(g_kimotomaCavernsCrumbleDustVariants)},
    {0},
};
