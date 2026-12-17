#include "libgpu.h"
#include "message_data.h"
#include "message_ids.h"
#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocation_views.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "gpu_primitives.h"
#include "item_ids.h"
#include "items.h"
#include "long_vector_views.h"
#include "main_disc.h"
#include "main_functions.h"
#include "main_state_words.h"
#include "main_video.h"
#include "map_piece.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "menus.h"
#include "message_functions.h"
#include "model_animation.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "player_weapon_aim_views.h"
#include "race_state.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "screen_fade_state.h"
#include "shop_tables.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "sulphur_bottom_deck_effect_data.h"
#include "units.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_map.h"
#include "world_map_views.h"
#include "world_units.h"
#include "race_countdown.h"
#include "race_sprites.h"
#include "game_bin_functions.h"
#include "game_player_status.h"

/* 0x800E8520 */
void RaceCourse_Exit(SmallEntity *race)
{
    switch (race->phase) {
        case 0: {
            AreaDoorSpot *spot;
            RestorePlayerEquipment();
            spot = (AreaDoorSpot *)&g_workPoint;
            spot->x = 256;
            spot->y = -320;
            spot->z = -488;
            spot->heading = 0;
            StartAreaTransitionWithFade(0x3c, 1, spot);
            race->phase++;
            break;
        }
        case 1:
            ClearGameFlag(FLAG_IN_RACE);
            ClearGameFlag(FLAG_SELECT_MENU_DISABLED);
            ClearGameFlag(0x24e);
            race->phase++;
            break;
        case 2:
            if (g_areaTransition.state == 0) {
                Player *player;
                ClearGameFlag(FLAG_IN_RACE);
                ClearGameFlag(FLAG_SELECT_MENU_DISABLED);
                player = &g_player;
                player->holdAnimation = 0;
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                player->flags |= ENTITY_ACTIVE | ENTITY_VISIBLE;
                return;
            }
            break;
    }
}

/* 0x800E81DC */
void RaceCourse_TimeUpOrWrongWay(SmallEntity *race)
{
    switch (race->phase) {
        case 0:
            ResetSceneViewState();
            ResetMessageBox(0, 1);
            if (g_currentRace->time == RACE_TIME_LIMIT) {
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_RACE_TIME_UP);
                race->phase++;
                return;
            }
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_RACE_WRONG_WAY);
            if (g_currentRace->freezeFrames == 0) {
                NEXT_RANDOM2();
                g_currentRace->time = (g_currentRace->time & ~RACE_TIME_ROLL_DIGIT_MASK) | g_randomSeed % 10;
            }
            race->phase++;
            break;
        case 1:
            if (!TryStartPlayerEvent()) {
                race->phase++;
                return;
            }
            break;
        case 2:
            if (!GetMessageBoxStatus(0)) {
                race->step = 6;
                ENTITY_RESET_PHASE(race);
                return;
            }
            break;
    }
}

/* 0x800E8968 */
void DrawScrollingSprite(SmallEntity *sprite)
{
    uint32_t *ot;
    uint32_t *packet;
    int speed;
    int shownSpeed;
    struct {
        short x, y;
    } pos;
    Player *player;
    ot = &g_currentDrawBuffer->orderingTable[2];
    packet = g_nextPacket;
    setDrawTPage(packet, 1, 1, 0x36);
    *packet = PACKET_TAG(packet + 2, 1);
    packet += 2;
    packet[1] = 0x64808080;
    packet[2] = *(uint32_t *)&sprite->position;
    packet[3] = 0x7dc85800;
    packet[4] = 0x280070;
    packet[0] = PACKET_TAG(packet + 5, 4);
    packet += 5;
    player = &g_player;
    if ((player->status & PLAYER_ON_ELECTRIC_FLOOR) != 0) {
        speed = -(player->velocity.z + 64 >> 2);
    } else {
        speed = -(player->velocity.z + 64);
    }
    shownSpeed = g_raceSpeedDisplay->speed;
    if (shownSpeed >= speed + 50) {
        speed = shownSpeed - 50;
    } else if (shownSpeed + 50 <= speed) {
        speed = shownSpeed + 50;
    }
    if (speed > 0) {
        pos.x = sprite->position.x + 8;
        pos.y = sprite->position.y + 2;
        packet[1] = 0x64808080;
        packet[2] = *(uint32_t *)&pos;
        packet[3] = 0x7d488000;
        packet[4] = speed / 10 | 0x200000;
        packet[0] = PACKET_TAG(packet + 5, 4);
        packet += 5;
    } else {
        speed = 0;
    }
    g_raceSpeedDisplay->speed = speed;
    if (DrawRaceSpeedUI(sprite, sprite->position.x, sprite->position.y, speed / 10)) /* native UI */
        return; /* native UI */
    packet[-5] = *ot | 0x4000000;
    *ot = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
}

/* 0x800E8EB0 */
void DrawTintedSprite(SmallEntity *sprite)
{
    uint32_t *ot;
    uint32_t *packet;
    uint32_t position;
    RaceCountdownSprite *countdown;
    ot = &g_currentDrawBuffer->orderingTable[2];
    packet = g_nextPacket;
    setDrawTPage(packet, 1, 1, 0x36);
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet += 2;
    PRIM_RGBC((SPRT *)packet) = GPU_SPRITE_COLOR | 0x808080;
    position = *(uint32_t *)&sprite->position;
    countdown = g_raceCountdown;
    PRIM_XY((SPRT *)packet, 0) = position;
    PRIM_UV((SPRT *)packet) =
        ((uint32_t)countdown->tint << 16 | (uint32_t)countdown->textureV << 8) | countdown->textureU;
    PRIM_WH((SPRT *)packet) = GPU_WH(0x60, 0x28);
    ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
    if (DrawRaceCountdownUI(sprite, sprite->position.x, sprite->position.y, PRIM_UV((SPRT *)packet))) /* native UI */
        return; /* native UI */
    packet += GPU_PACKET_WORDS(SPRT);
    ((SPRT *)(packet - GPU_PACKET_WORDS(SPRT)))->tag = *ot | 0x4000000;
    *ot = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
}

/* 0x800E884C */
int InsertBestTime(void *unused)
{
    SavedHighScoreData *courseTimes = g_highScores + g_currentRace->course * 3;
    int index;
    int count;
    for (index = 0; index < 3; ++index) {
        if (courseTimes[index].values.score > g_currentRace->time) {
            count = 2;
            if (index != count) {
                SavedHighScoreData *moved = courseTimes + 2;
                do {
                    uint32_t first = moved[-1].words[0];
                    uint32_t second = moved[-1].words[1];
                    SavedHighScoreData *previous = moved - 1;
                    uint32_t *destination = moved->words;
                    destination[0] = first;
                    destination[1] = second;
                    destination[2] = previous->words[2];
                    moved = previous;
                } while (--count != index);
            }
            courseTimes[index].values.score = g_currentRace->time;
            break;
        }
    }
    return (uint8_t)index;
}
