#include "nino_defense_gun_states.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x80104B18 in DAT/ST15T.BIN */
uint8_t g_ninoDefenseGunLeadShifts[24] = {
    4, 4, 4, 4, 4, 4, 4, 4, 4, 0, 4, 0, 4, 4, 4, 0, 0, 4, 0, 4, 0, 4, 0, 4,
};

/* 0x80104B30 in DAT/ST15T.BIN */
uint8_t g_ninoDefenseGunFireTimes[48] = {
    30, 40, 30, 20, 30, 20, 30, 10, 30, 10, 30, 20, 30, 40, 30, 20, 30, 10, 30, 15, 30, 20, 30, 15,
    30, 15, 30, 20, 30, 15, 30, 15, 15, 10, 15, 10, 5,  10, 15, 10, 5,  10, 15, 10, 15, 10, 15, 10,
};

/* 0x80104B60 in DAT/ST15T.BIN */
NinoDefenseGunFiringData g_ninoDefenseGunFiringData = {
    { 45, 30, 45, 30, 60, 30, 45, 30, 45, 30, 60, 30, 45, 30, 45, 30, 60, 45, 60, 45, 60, 30, 60, 30,
      30, 60, 30, 60, 45, 60, 45, 60, 75, 45, 75, 60, 75, 60, 75, 60, 75, 60, 75, 60, 75, 45, 75, 60 },
    { { { 96, -1536 }, { 96, 1792 } }, { { 64, -768 }, { 64, 512 } } }
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_nino_defense_gun_5_data[] = {
    {"DAT/ST15T.BIN", (void *)&g_ninoDefenseGunFireTimes, sizeof(g_ninoDefenseGunFireTimes)},
    {"DAT/ST15T.BIN", (void *)&g_ninoDefenseGunFiringData, sizeof(g_ninoDefenseGunFiringData)},
    {"DAT/ST15T.BIN", (void *)&g_ninoDefenseGunLeadShifts, sizeof(g_ninoDefenseGunLeadShifts)},
    {"DAT/ST16T.BIN", (void *)&g_ninoDefenseGunFireTimes, sizeof(g_ninoDefenseGunFireTimes)},
    {"DAT/ST16T.BIN", (void *)&g_ninoDefenseGunFiringData, sizeof(g_ninoDefenseGunFiringData)},
    {"DAT/ST16T.BIN", (void *)&g_ninoDefenseGunLeadShifts, sizeof(g_ninoDefenseGunLeadShifts)},
    {0},
};
