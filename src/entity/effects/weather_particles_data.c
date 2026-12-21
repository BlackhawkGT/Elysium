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
