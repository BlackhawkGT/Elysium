#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "long_vector_views.h"
#include "menu_data.h"
#include "scalar_types.h"
#include "world_functions.h"
#include "kimotoma_e_stage.h"

/* 0x800F86CC */
void KimotomaE_RunSpawnerKind_SpawnGlowWallsInTurn(SmallEntity *spawner)
{
    int16_t *timer = &SMALL_SPAWNER_DATA(spawner)->extra.shortTimer;
    if (!spawner->step) {
        ++spawner->step;
        *timer = 120;
    }
    switch (*timer) {
        case 120:
            KimotomaE_SpawnGlowWallAt(g_kimotomaEGlowWallFirstSpot, 30);
            break;
        case 60:
            KimotomaE_SpawnGlowWallAt(g_kimotomaEGlowWallSecondSpot, 30);
            break;
    }
    --*timer;
    if (!*timer)
        spawner->step = 0;
}
