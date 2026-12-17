#include "state_tables.h"

void Data_FlutterFire_HopAroundPlayer(Actor *self);
void Data_FlutterFire_Variant1_Smolder(Actor *self);

/* 0x800EF44C */
ActorFunc g_dataFlutterFireVariant0Steps[] = {
    Data_FlutterFire_HopAroundPlayer,
};

/* 0x800EF450 */
ActorFunc g_dataFlutterFireVariant1Steps[] = {
    Data_FlutterFire_Variant1_Smolder,
};

/* 0x800EF454 */
ActorFunc *g_dataFlutterFireVariantSteps[2] = {
    g_dataFlutterFireVariant0Steps,
    g_dataFlutterFireVariant1Steps,
};
