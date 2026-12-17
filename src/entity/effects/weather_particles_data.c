#include "game_functions.h"
#include "state_tables.h"
#include "weather_particles.h"
#include "handler_tables.h"

void WeatherParticles_RemoveOffscreenParticles(Model *self);

/* 0x800F4A28 in DAT/ST08T.BIN */
ModelFunc g_weatherParticlesSteps[] = {
    WeatherParticles_AddScreenParticles,
    WeatherParticles_AddParticlesUntilFull,
    DoNothing,
    WeatherParticles_RemoveOffscreenParticles,
};

void WeatherParticles_Init(Model *self);
void WeatherParticles_MoveAndDraw(Model *self);

/* 0x800F4A20 in DAT/ST08T.BIN */
ModelFunc g_weatherParticlesStates[] = {
    WeatherParticles_Init,
    WeatherParticles_MoveAndDraw,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_weather_particles_data[] = {
    {"DAT/ST08T.BIN", (void *)&g_weatherParticlesStates, sizeof(g_weatherParticlesStates)},
    {"DAT/ST08T.BIN", (void *)&g_weatherParticlesSteps, sizeof(g_weatherParticlesSteps)},
    {"DAT/ST09T.BIN", (void *)&g_weatherParticlesStates, sizeof(g_weatherParticlesStates)},
    {"DAT/ST09T.BIN", (void *)&g_weatherParticlesSteps, sizeof(g_weatherParticlesSteps)},
    {"DAT/ST0BT.BIN", (void *)&g_weatherParticlesStates, sizeof(g_weatherParticlesStates)},
    {"DAT/ST0BT.BIN", (void *)&g_weatherParticlesSteps, sizeof(g_weatherParticlesSteps)},
    {"DAT/ST1CT.BIN", (void *)&g_weatherParticlesStates, sizeof(g_weatherParticlesStates)},
    {"DAT/ST1CT.BIN", (void *)&g_weatherParticlesSteps, sizeof(g_weatherParticlesSteps)},
    {"DAT/ST5AT.BIN", (void *)&g_weatherParticlesStates, sizeof(g_weatherParticlesStates)},
    {"DAT/ST5AT.BIN", (void *)&g_weatherParticlesSteps, sizeof(g_weatherParticlesSteps)},
    {0},
};
