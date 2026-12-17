#include "compact_scene_work.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "scalar_types.h"
#include "units.h"
#include "world_functions.h"
#include "player_struct.h"
#include "flag_names.h"
#include "icefield_c_stage.h"
int IsPlayerInRectangleArea(void);


/* 0x800F85E8 */
void MammooSpawner_SpawnOnTimer(SmallEntity *self)
{
    Actor *actor;
    MammooSpawnerWork *work = (MammooSpawnerWork *)&self->data;
    if (work->timer == g_mammooSpawnerSpawnDelays[work->delayIndex]) {
        if (IsPlayerInRectangleArea()) {
            work->timer = 0;
            ++work->delayIndex;
            if (g_mammooSpawnerSpawnDelays[work->delayIndex] == 65535)
                work->delayIndex = 0;
            actor = CreateActor();
            if (actor) {
                actor->flags = 1;
                actor->type = 0x34;
                actor->variant = 0;
                actor->subtype = 1;
                actor->spawnFlags |= SPAWN_STAGE_TYPE | 2;
                return;
            }
        }
    } else
        ++work->timer;
}

/* 0x800F86C4 */
int IsPlayerInRectangleArea(void)
{
    if ((unsigned)(g_player.position.components.z.parts.units - 1536) <= 1536 &&
        (unsigned)(g_player.position.components.x.parts.units - 4096) <= 7424)
        return 1;
    return 0;
}

/* 0x800FCED4 */
/* Delays are in frames; 65535 ends the list and restarts it. */
uint16_t g_mammooSpawnerSpawnDelays[11] = { 95, 80, 130, 95, 80, 130, 95, 80, 95, 145, 65535 };
