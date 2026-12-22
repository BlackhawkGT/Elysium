#include "state_tables.h"

void BusterCannonBurst_Init(Model *self, signed char *sparks);
void BusterCannonBurst_ExpandAndFlare(Model *self, signed char *sparks);
void BusterCannonBurst_FadeFlare(Model *self, signed char *sparks);

/* 0x8010B7F4 in COMMON/PL00R03.BIN */
void (*g_busterCannonBurstStates[])(Model *self, signed char *sparks) = {
    BusterCannonBurst_Init,
    BusterCannonBurst_ExpandAndFlare,
    BusterCannonBurst_FadeFlare,
};
