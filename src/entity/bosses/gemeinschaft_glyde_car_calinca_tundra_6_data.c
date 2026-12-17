#include "glyde_car_steps.h"
#include "state_tables.h"

void GemeinschaftGlydeCar_CalincaTundra_WaitForBattleStart(Actor *self);
void GemeinschaftGlydeCar_CalincaTundra_LobShellVolleys(Actor *self);
void GemeinschaftGlydeCar_CalincaTundra_FireCannonAndLobShells(Actor *self);
void GemeinschaftGlydeCar_CalincaTundra_StartTalkAfterDelay(Actor *self);

/* 0x800FD6D4 in DAT/ST0E01T.BIN */
ActorFunc g_glydeCarSteps[] = {
    GemeinschaftGlydeCar_CalincaTundra_WaitForBattleStart,
    GemeinschaftGlydeCar_CalincaTundra_LobShellVolleys,
    GemeinschaftGlydeCar_CalincaTundra_FireCannonAndLobShells,
    GemeinschaftGlydeCar_CalincaTundra_StartTalkAfterDelay,
};

/* 0x800FD6E4 in DAT/ST0E01T.BIN */
int16_t g_unusedGlydeCarDebrisTables[20] = {
    192, 176, -192, 176, 0, 176, 192, 176, 0, 1536, 1024, 512, 768, 352, 832, 256, 896, 224, 928, 400,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_gemeinschaft_glyde_car_calinca_tundra_6_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_glydeCarSteps, sizeof(g_glydeCarSteps)},
    {"DAT/ST0E01T.BIN", (void *)&g_unusedGlydeCarDebrisTables, sizeof(g_unusedGlydeCarDebrisTables)},
    {"DAT/ST0E02T.BIN", (void *)&g_glydeCarSteps, sizeof(g_glydeCarSteps)},
    {"DAT/ST0E02T.BIN", (void *)&g_unusedGlydeCarDebrisTables, sizeof(g_unusedGlydeCarDebrisTables)},
    {"DAT/ST0ET.BIN", (void *)&g_glydeCarSteps, sizeof(g_glydeCarSteps)},
    {"DAT/ST0ET.BIN", (void *)&g_unusedGlydeCarDebrisTables, sizeof(g_unusedGlydeCarDebrisTables)},
    {0},
};
