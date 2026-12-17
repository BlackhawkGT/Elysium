#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player_struct.h"
#include "race_state.h"
#include "scene_data.h"
#include "main_video_task.h"

/* 0x800E83F0 */
void WarpPlayerToSpawnPoint(SmallEntity *race)
{
    Player *player = &g_player;
    RaceState *currentRace;

    switch (race->phase) {
        case 0:
            /* The second argument is never passed. */
            ((void (*)())StartScreenFade)(FADE_OUT_TO_BLACK);
            race->phase++;
            break;
        case 1:
            if (g_screenFadeDirection == 0) {
                ControlEntityPools(POOLS_SPAWNED_MODELS, POOLS_REMOVE);
                currentRace = g_currentRace;
                *(uint32_t *)&player->rotationOffset = 0;
                *(uint32_t *)&player->rotationOffset.roll = 0;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = (uint32_t)g_raceCourseStarts[currentRace->course].x << 16;
                player->position.components.y.value = (uint32_t)g_raceCourseStarts[currentRace->course].y << 16;
                player->position.components.z.value = (uint32_t)g_raceCourseStarts[currentRace->course].z << 16;
                player->rotation.heading = g_raceCourseStarts[currentRace->course].heading;
                player->status &= ~PLAYER_ON_ELECTRIC_FLOOR;
                ResetMessageBox(1, 1);
                ((void (*)())StartScreenFade)(FADE_IN_FROM_BLACK);
                race->step = 0;
                ENTITY_RESET_PHASE(race);
            }
            break;
    }
}
