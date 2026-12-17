#include "game_task_loop.h"
#include "game_globals.h"
#include "game_player_animation.h"
#include "scene_spawn_state.h"
#include "main_task_dispatch.h"

/* 0x800B09C8 */
void RestorePlayerTransientState(void)
{
    PlayerTransientStateData *state = (PlayerTransientStateData *)&g_player;
    Player *player = &state->player;
    SavedPlayerState *saved = &g_savedPlayerState;

    player->status = 0;
    player->statusTimers[0] = 0;
    player->statusTimers[1] = 0;
    player->statusTimers[2] = 0;
    player->statusTimers[3] = 0;
    player->invincible = 0;
    player->invincibleTimer = 0;
    player->maxLife = saved->maxLife;
    player->currentSpecialWeapon = saved->specialWeapon;
    player->equippedSpecialWeapon = saved->equippedSpecialWeapon;
    player->helmet = saved->helmet;
    player->shoes = saved->shoes;
    player->armor = saved->armor;
    player->armorStrength = saved->strengthLevel;
    state->ratings.values = saved->ratings;
}

/* 0x800AE730 */
void GameplayTaskLoop(void)
{
    GameplayState *gameplay = &g_gameplayState;

    for (;;) {
        if (gameplay->stateData.bytes.state > 0) {
            UpdateRecordedInputPlayback();
        }
        g_gameplayStates[gameplay->stateData.bytes.state](gameplay);
        FreeRemovedEntities();
        UpdateGameplayTaskControl();
        WaitTaskFrames(1);
    }
}

/* 0x800B03BC */
void ApplySceneSpawnState(GameplayState *gameplay)
{
    Player *player = &g_player;
    AreaTransition *transition = &g_areaTransition;
    if ((signed char)transition->placement == 0) {
        player->wasAirborne = 0;
        player->airborne = 0;
        player->position.components.x.value = player->previousPosition.x.value = transition->posX << 16;
        player->position.components.y.value = player->previousPosition.y.value = transition->posY << 16;
        player->position.components.z.value = player->previousPosition.z.value = transition->posZ << 16;
        player->rotation.heading = player->previousRotation.heading = *(uint16_t *)&transition->angle;
        if ((player->status & PLAYER_STATUS_EFFECTS_SHOWN) != 0) {
            player->status = player->status & PLAYER_STATUSES | PLAYER_EFFECTS_CONTINUE;
        } else {
            player->status &= PLAYER_STATUSES;
        }
        gameplay->location.bytes.stage = transition->stage;
        gameplay->location.bytes.area = transition->area;
        if (gameplay->storyProgress != gameplay->sceneCommandCounter) {
            ClearGameFlagGroup(FLAG_GROUP_STORY_PART);
            gameplay->storyProgress = gameplay->sceneCommandCounter;
        }
    }
}
