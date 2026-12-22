#include "effect_functions.h"
#include "entity.h"
#include "handler_tables.h"
#include "player_status_particle_work.h"
#include "player_status_spark_work.h"
#include "state_tables.h"

/* JP 0x800DD1C4; US 0x800DD42C */
uint8_t g_unusedPlayerStatusSparkBytes[4] = {
    3,
    6,
    10,
    13,
};

void PlayerStatusParticles_Init(Model *self, PlayerStatusParticleWork *data);
void PlayerStatusParticles_ShowStatus(Model *self, PlayerStatusParticleWork *data);
void PlayerStatusParticles_FadeOut(Model *self, PlayerStatusParticleWork *data);

/* 0x800DD194 */
PlayerStatusParticleFunc g_playerStatusParticlesStates[] = {
    PlayerStatusParticles_Init,
    PlayerStatusParticles_ShowStatus,
    PlayerStatusParticles_FadeOut,
};
