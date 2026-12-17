#include "player_struct.h"
#include "angles.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"
#include "player_views.h"
#include "game_player_animation.h"

/* 0x801031B0 */
void SaulKadaRuinsEvent44_TurnPlayerAndWait(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->phase == 0) {
        player->rotation.heading = 2304;
        scene->phase++;
    }
    if (scene->cueTime == 92) {
        AdvanceEventSceneCue(1);
        scene->phase = 0;
    }
}

/* 0x800F7EC4 */
void MandaEvent1C_ListenThenPlayerSpeaks(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
            HoldPlayerEyes(&scene->playerFace, 0x1a);
            player->holdAnimation = 1;
            return;
        default:
            return;
        case 10:
            scene->actorTimeData.actor.speaker = 2;
            return;
        case 62:
            break;
        case 77:
            SetMouthAnimation(&scene->playerFace, 2, 0);
            scene->actorTimeData.actor.speaker = 4;
            return;
        case 89:
            HoldPlayerMouth(&scene->playerFace, 0x1b);
            return;
        case 101:
            SetMouthAnimation(&scene->playerFace, 2, 0);
            return;
        case 121:
            HoldPlayerMouth(&scene->playerFace, 0x1b);
    }
    scene->actorTimeData.actor.speaker = 0;
}

/* 0x800FBEC0 */
void NinoEvent34_HoldPlayerPose(void)
{
    PlayerValues *player = PLAYER_DATA(&g_player);
    RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
    player->scene.eyesHeld = 0x14;
}

/* 0x80102018 */
void SaulKadaRuinsEvent42_HoldPlayerAnimation82(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->cueTime == 120) {
        RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
        player->holdAnimation = 1;
        AdvanceEventSceneCue(1);
    }
}

/* 0x80102068 */
void SaulKadaRuinsEvent42_PlayerSpeaksBriefly(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 120:
            player->holdAnimation = 0;
            return;
        case 128:
            player->holdAnimation = 1;
            return;
        case 138:
            SetEyeAnimation(&scene->playerFace, 1, 0);
            SetMouthAnimation(&scene->playerFace, 1, 0);
            return;
        case 156:
            SetMouthAnimation(&scene->playerFace, 0, 0);
    }
}
