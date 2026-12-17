#include "game_functions.h"
#include "machine_state_steps.h"
#include "state_tables.h"
#include "scalar_types.h"

void ParabolaGun_Variant1_Init(Actor *self);
void ParabolaGun_Variant1_RunVariant(Actor *self);

/* 0x801075E8 in DAT/ST1802T.BIN */
int16_t g_parabolaGunBlastX[8] = {
    100, -150, -100, 0, -100, -150, 100, 0,
};

/* 0x80107604 in DAT/ST1802T.BIN */
ActorFunc g_parabolaGunVariant1States[] = {
    ParabolaGun_Variant1_Init,
    ParabolaGun_Variant1_RunVariant,
};

/* 0x80107614 in DAT/ST1802T.BIN */
ActorFunc g_parabolaGunVariant1SceneVariants[] = {
    ParabolaGun_Variant1_AnimateOnCue, ParabolaGun_Variant1_RiseIntoPlace, DoNothing, DoNothing, DoNothing, DoNothing,
};

/* 0x8010760C */
uint8_t g_parabolaGunVariant1Animations[8] = {
    1, 0, 0, 1, 0, 0, 0, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_parabola_gun_data[] = {
    {"DAT/ST1802T.BIN", (void *)&g_parabolaGunBlastX, sizeof(g_parabolaGunBlastX)},
    {"DAT/ST1802T.BIN", (void *)&g_parabolaGunVariant1Animations, sizeof(g_parabolaGunVariant1Animations)},
    {"DAT/ST1802T.BIN", (void *)&g_parabolaGunVariant1SceneVariants, sizeof(g_parabolaGunVariant1SceneVariants)},
    {"DAT/ST1802T.BIN", (void *)&g_parabolaGunVariant1States, sizeof(g_parabolaGunVariant1States)},
    {"DAT/ST1804T.BIN", (void *)&g_parabolaGunBlastX, sizeof(g_parabolaGunBlastX)},
    {"DAT/ST1804T.BIN", (void *)&g_parabolaGunVariant1Animations, sizeof(g_parabolaGunVariant1Animations)},
    {"DAT/ST1804T.BIN", (void *)&g_parabolaGunVariant1SceneVariants, sizeof(g_parabolaGunVariant1SceneVariants)},
    {"DAT/ST1804T.BIN", (void *)&g_parabolaGunVariant1States, sizeof(g_parabolaGunVariant1States)},
    {"DAT/ST18T.BIN", (void *)&g_parabolaGunBlastX, sizeof(g_parabolaGunBlastX)},
    {"DAT/ST18T.BIN", (void *)&g_parabolaGunVariant1Animations, sizeof(g_parabolaGunVariant1Animations)},
    {"DAT/ST18T.BIN", (void *)&g_parabolaGunVariant1SceneVariants, sizeof(g_parabolaGunVariant1SceneVariants)},
    {"DAT/ST18T.BIN", (void *)&g_parabolaGunVariant1States, sizeof(g_parabolaGunVariant1States)},
    {0},
};
