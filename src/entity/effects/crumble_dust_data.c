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
