#include "player_struct.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "minimap_runtime_state.h"
#include "scalar_types.h"
#include "event_scene_views.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "game_player_animation.h"
#include "main_video_task.h"
#include "stage39_arrival_scene_steps.h"

/* 0x800EC94C */
void Stage39Event05_Part0Cue9(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->cueTime == 0) {
        EVENT_RESET_CUE_PHASES(scene);
    }
    switch (scene->cuePhase) {
        case 0:
            switch (scene->cueTime) {
                case 0:
                    RequestPlayerAnimation(0x92, 0, PLAYER_ANIMATION_RESTART);
                    SetEyeAnimation(&scene->playerFace, 0x13, 0);
                    SetMouthAnimation(&scene->playerFace, 0x12, 0);
                    FIObjectPlaced(&g_player); /* frame interpolation */
                    player->position.components.x.parts.units = 80;
                    player->rotation.heading = 96;
                    return;
                case 5:
                    RequestPlayerAnimation(0x93, 0, PLAYER_ANIMATION_RESTART);
                    return;
                case 30:
                    RequestPlayerAnimation(0x94, 0, PLAYER_ANIMATION_RESTART);
                    return;
                case 40:
                    RequestPlayerAnimation(0x95, 0, PLAYER_ANIMATION_RESTART);
                    SetEyeAnimation(&scene->playerFace, 0xc, 0);
                    return;
                case 80:
                    SetMouthAnimation(&scene->playerFace, 0x13, 0);
                    return;
                case 120:
                    SetMouthAnimation(&scene->playerFace, 0xd, 0);
                    return;
                case 200:
                    RequestPlayerAnimation(0x96, 0, PLAYER_ANIMATION_RESTART);
                    SetEyeAnimation(&scene->playerFace, 0xd, 0);
                    SetMouthAnimation(&scene->playerFace, 0x10, 0);
                    return;
                case 220:
                    RequestPlayerAnimation(0x97, 0, PLAYER_ANIMATION_RESTART);
                    SetMouthAnimation(&scene->playerFace, 10, 0);
                    return;
                case 224:
                    scene->cuePhase++;
                    return;
            }
            break;
        case 1:
            RequestPlayerAnimation(1, 4, PLAYER_ANIMATION_RESTART);
            player->rotation.heading += 2048;
            scene->cuePhase++;
        case 2:
            MoveEntityLocal((EntityBody *)player, 0, 0, -512);
            switch (scene->cueSubPhase) {
                case 0:
                    if (scene->cueTime == 250) {
                        StartScreenFade(FADE_OUT_TO_BLACK, 0);
                        scene->flags |= EVENT_SKIP_LOCKED;
                        scene->cueSubPhase++;
                        return;
                    }
                    break;
                case 1:
                    if (g_screenFadeDirection == 0) {
                        EVENT_RESET_CUE_PHASES(scene);
                        AdvanceEventSceneCue(1);
                        return;
                    }
                    break;
            }
            break;
    }
}
