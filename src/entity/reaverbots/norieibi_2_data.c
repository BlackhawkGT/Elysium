#include "collision_shape.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "norieibi_state1.h"
#include "state_tables.h"

void Norieibi_Variant1_SwimAround(Actor *self);
void Norieibi_Variant1_TurnAway(Actor *self);
void Norieibi_Variant1_DashAtPlayer(Actor *self);

/* 0x800FC57C */
ActorFunc g_norieibiVariant1SwimSteps[] = {
    Norieibi_Variant1_SwimAround,
    Norieibi_Variant1_TurnAway,
    Norieibi_Variant1_DashAtPlayer,
};

void Norieibi_Flop(Actor *self);
void Norieibi_Variant1_Flop(Actor *self);

/* 0x800FC53C in DAT/ST37T.BIN */
ActorFunc g_norieibiOutOfWaterSteps[1] = {
    Norieibi_Flop,
};

/* JP 0x800FC540; US 0x800FC6D4 in DAT/ST37T.BIN */
int16_t g_unusedNorieibiThrowData[16] = {
    40, -90, 0, 0, -60, -64, 60, 0, 90, -100, 0, 0, -100, -20, 60, 0,
};

/* 0x800FC588 */
ActorFunc g_norieibiVariant1OutOfWaterSteps[1] = {
    Norieibi_Variant1_Flop,
};

/* JP 0x800FC58C; US 0x800FC720 in DAT/ST37T.BIN */
int16_t g_unusedNorieibiVariant1ThrowData[16] = {
    40, -90, 0, 0, -60, -64, 60, 0, 90, -100, 0, 0, -100, -20, 60, 0,
};

#if MML2_REGION_US
/* 0x800FF528 in DAT/ST38T.BIN, after the US copy of the small Norieibi's tables. Nothing reads these numbers. */
int16_t g_unusedNorieibiVariant1ThrowDataCopy[16] = {
    40, -90, 0, 0, -60, -64, 60, 0, 90, -100, 0, 0, -100, -20, 60, 0,
};
#endif
