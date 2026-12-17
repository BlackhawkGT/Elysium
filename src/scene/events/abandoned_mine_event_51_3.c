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
#include "player.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "abandoned_mine_scene_steps.h"

/* 0x800FE2CC */
void AbandonedMineEvent51_StopAndTurnPlayer(EventScene *scene)
{
    int result;
    EntityBody *player = (EntityBody *)&g_player;
    switch (scene->phase) {
        case 0:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                scene->phase++;
                return;
            }
            break;
        case 1:
            if (scene->cueTime == 20) {
                RequestPlayerAnimation(3, 0, PLAYER_ANIMATION_RESTART);
                scene->actorTimeData.data.abandonedMine.bodyHeading = 1920;
                scene->actorTimeData.data.abandonedMine.lookHeading = 1920;
                scene->actorTimeData.data.abandonedMine.speed = 128;
                scene->phase++;
                return;
            }
            break;
        case 2:
            if (scene->cueTime == 23) {
                scene->phase++;
                return;
            }
            break;
        case 3:
            result = TurnEntityToward(player, scene->actorTimeData.data.abandonedMine.bodyHeading, 128);
            if (result == 0) {
                ReleasePlayerFromEvent();
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                scene->phase = 0;
                AdvanceEventSceneCue(1);
            }
    }
}
