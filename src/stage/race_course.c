#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "camera_orbit.h"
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
#include "game_bin_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_status.h"
#include "gameplay_state.h"
#include "gpu_primitives.h"
#include "item_ids.h"
#include "items.h"
#include "libgpu.h"
#include "long_vector_views.h"
#include "main_disc.h"
#include "main_draw_commands.h"
#include "main_functions.h"
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_video.h"
#include "main_video_task.h"
#include "map_piece.h"
#include "map_piece_views.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "menus.h"
#include "message_data.h"
#include "message_functions.h"
#include "message_ids.h"
#include "model_animation.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "player_weapon_aim_views.h"
#include "race_countdown.h"
#include "race_course_callbacks.h"
#include "race_sprites.h"
#include "race_state.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "screen_fade_state.h"
#include "shop_tables.h"
#include "sound_names.h"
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

/* 0x800E7DB4 */
void RaceCourse_RunRace(SmallEntity *self)
{
    RaceState *current;
    RaceState *race;
    if (g_currentRace->freezeFrames) {
        --g_currentRace->freezeFrames;
        if (!g_currentRace->blinkTimer) {
            g_currentRace->blinkTimer = 8;
            PlaySoundPanned(SOUND_RACE_FREEZE_TICK, 0, 0);
        } else
            --g_currentRace->blinkTimer;
    } else if (g_currentRace->time < 0xffffff00u) {
        current = g_currentRace;
        current->time += 32;
        current->time =
            (current->time & ~RACE_TIME_ROLL_DIGIT_MASK) | g_raceTimeRollDigits[current->rollRow][current->rollStep];
        if (++current->rollStep >= 3) {
            g_currentRace->rollRow = NEXT_RANDOM2() & 15;
            g_currentRace->rollStep = 0;
        }
    }
    if (!self->phase) {
        UpdateRaceCheckpoint(self);
        if (g_currentRace->checkpoint == 4) {
            SetGameFlag(FLAG_SELECT_MENU_DISABLED);
            PlaySoundPanned(SOUND_RACE_END, 0, 0);
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 819, 0);
            race = g_currentRace;
            if (!race->freezeFrames)
                race->time = ((race->time >> 4) / 6 * 96) | (race->time & 15);
            self->step = 3;
            ENTITY_RESET_PHASE(self);
            return;
        }
        if (g_currentRace->checkpoint == -2) {
            SetGameFlag(FLAG_SELECT_MENU_DISABLED);
            PlaySoundPanned(SOUND_RACE_END, 0, 0);
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 819, 0);
            self->step = 4;
            ENTITY_RESET_PHASE(self);
            return;
        }
        if (g_currentRace->time >= RACE_TIME_LIMIT) {
            SetGameFlag(FLAG_SELECT_MENU_DISABLED);
            g_currentRace->time = RACE_TIME_LIMIT;
            PlaySoundPanned(SOUND_RACE_END, 0, 0);
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 819, 0);
            self->step = 4;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* 0x800E9C34 */
/* Each random row supplies three successive low time digits. */
uint8_t g_raceTimeRollDigits[16][3] = {
    { 4, 7, 0 }, { 3, 7, 0 }, { 3, 6, 0 }, { 2, 5, 0 }, { 2, 7, 0 }, { 5, 7, 0 }, { 4, 8, 0 }, { 4, 6, 0 },
    { 2, 6, 0 }, { 1, 5, 0 }, { 4, 9, 0 }, { 5, 9, 0 }, { 4, 7, 0 }, { 2, 5, 0 }, { 4, 8, 0 }, { 1, 5, 0 },
};

/* 0x800E88F4 */
void StartScrollingSprite(SmallEntity *self)
{
    uint8_t flags;
    ZeroWordRange(&self->data.words[0], &self->data.words[1]);
    flags = self->flags;
    ENTITY_START_STATE(self, 1);
    self->flags = flags & ~ENTITY_VISIBLE;
    DrawScrollingSpriteWhenVisible(self);
}

/* 0x800E8B44 */
void StartRaceCountdown(SmallEntity *self)
{
    uint8_t flags;
    ZeroWordRange(&self->data.words[0], &self->data.words[1]);
    g_raceCountdown->textureU = 0x20;
    g_raceCountdown->textureV = 0;
    g_raceCountdown->tint = 0x7D80;
    flags = self->flags;
    self->position.x = 112;
    self->flags = flags & ~ENTITY_VISIBLE;
    self->extra.heading = -640;
    ENTITY_START_STATE(self, 1);
    PlayCountdownSprite(self);
}

/* 0x800E893C */
void DrawScrollingSpriteWhenVisible(SmallEntity *sprite)
{
    if (!g_screenWipeActive)
        DrawScrollingSprite(sprite);
}

/* 0x800E9B58 */
void PlayCountdownSprite(SmallEntity *self)
{
    int delta;

    switch (self->phase) {
        case 0:
            delta = (COS_AT((g_raceCourseData->countdownSwingFrame << 8) & 0x3F00) * 5 >> 11) << 4;
            self->extra.heading += delta;
            g_raceCourseData->countdownSwingFrame++;
            if (self->extra.heading >> 4 >= 40) {
                g_raceCountdown->timer = 30;
                self->phase++;
            }
            break;
        case 1:
            if (--g_raceCountdown->timer == 0) {
                PlaySoundPanned(SOUND_RACE_COUNTDOWN, 0, 0);
                g_raceCountdown->timer = 30;
                g_raceCountdown->textureU = 0;
                g_raceCountdown->textureV = 0xA0;
                self->phase++;
            }
            break;
        case 2:
            if (--g_raceCountdown->timer == 0) {
                PlaySoundPanned(SOUND_RACE_COUNTDOWN, 0, 0);
                g_raceCountdown->timer = 30;
                g_raceCountdown->textureU = 0x60;
                g_raceCountdown->textureV = 0xA0;
                self->phase++;
            }
            break;
        case 3:
            if (--g_raceCountdown->timer == 0) {
                g_raceCountdown->timer = 30;
                PlaySoundPanned(SOUND_RACE_COUNTDOWN, 0, 0);
                g_raceCountdown->textureU = 0;
                g_raceCountdown->textureV = 0xD0;
                self->phase++;
            }
            break;
        case 4:
            if (--g_raceCountdown->timer == 0) {
                PlaySoundPanned(SOUND_RACE_START, 0, 0);
                g_raceCountdown->timer = 0;
                g_raceCountdown->tint = 0x7DC0;
                self->spawn.settings.spawnSetting = 1;
                self->phase++;
            }
            break;
        case 5:
            delta = (SIN_AT((g_raceCourseData->countdownSwingFrame << 8) & 0x3F00) * 5 >> 12) << 4;
            self->extra.heading -= delta;
            g_raceCourseData->countdownSwingFrame++;
            if (self->extra.heading >> 4 <= -40) {
                ENTITY_START_STATE(self, 2);
            }
            break;
    }
    self->position.y = self->extra.heading >> 4;
    if (!g_screenWipeActive) {
        DrawTintedSprite(self);
    }
}

/* 0x800E8F70 */
void StartPlayerOnSpecialCellCheck(SmallEntity *self)
{
    uint8_t flags;
    ZeroWordRange(&self->data.words[0], &self->data.words[1]);
    flags = self->flags;
    ENTITY_START_STATE(self, 1);
    self->flags = flags & ~ENTITY_VISIBLE;
    UpdatePlayerOnSpecialCellFlag(self);
}

/* 0x800E8FB8 */
void UpdatePlayerOnSpecialCellFlag(SmallEntity *self)
{
    uint32_t cell;

    cell = ((MapCellData *)GetMapCellAt(&g_player.position.coordinates))->lowHalf.piece;
    if ((cell & 0xc000) != 0xc000 || g_currentRace->checkpoint == 4) {
        g_playerStateBits &= ~PLAYER_ON_ELECTRIC_FLOOR;
        return;
    }
    cell &= 0x1f;
    if (cell >= g_raceSpecialCellKinds[g_currentRace->course][0] &&
        cell <= g_raceSpecialCellKinds[g_currentRace->course][1] && (signed char)g_player.airborne == 0 &&
        FindFloorHeightAt(&g_player.position.coordinates, 0, 0, 1) == g_player.position.components.y.parts.units) {
        g_playerStateBits |= PLAYER_ON_ELECTRIC_FLOOR;
        return;
    }
    g_playerStateBits &= ~PLAYER_ON_ELECTRIC_FLOOR;
}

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

/* 0x800E723C */
void PrepareStages59To5BArea(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xff, 0, 0);
    SetGameFlag(FLAG_IN_RACE);
    SetGameFlag(FLAG_SELECT_MENU_DISABLED);
    SetGameFlag(0x24e);
}

/* 0x800E8348 */
void RaceCourse_ShowInfoMessage(SmallEntity *course)
{
    switch (course->phase) {
        case 0:
            PlaySoundPanned(SOUND_MESSAGE_OPEN, 0, 0);
            ResetMessageBox(0, 1);
            OpenMessageBox(0, g_loadedMessages, (short)(g_raceCourseData->bestTimePlace + MESSAGE_RACE_RANKED_FIRST));
            ++course->phase;
            break;
        case 1:
            if (!GetMessageBoxStatus(0)) {
                course->step = 6;
                ENTITY_RESET_PHASE(course);
                return;
            }
    }
}

/* 0x800E7B48 */
void RaceCourse_StartRace(SmallEntity *race)
{
    switch (race->phase) {
        case 0:
            g_currentRace->startDelay = 30;
            ++race->phase;
            ResetMessageBox(1, 1);
            OpenMessageBox(1, g_loadedMessages, MESSAGE_RACE_TIMER);
            g_messageValue = g_currentRace->time;
            /* fall through */
        case 1:
            --g_currentRace->startDelay;
            if (!g_currentRace->startDelay)
                ++race->phase;
            break;
        case 2:
            g_currentRace->countdown = CreateSmallEntity();
            if (g_currentRace->countdown) {
                g_currentRace->countdown->flags = 1;
                g_currentRace->countdown->type = 0x29;
                g_currentRace->countdown->subtype = 2;
                g_currentRace->countdown->variant = 0;
                g_currentRace->countdown->statsRow = 0;
                g_currentRace->countdown->spawnFlags |= 4;
            }
            g_currentRace->specialCellCheck = CreateSmallEntity();
            if (g_currentRace->specialCellCheck) {
                g_currentRace->specialCellCheck->flags = 1;
                g_currentRace->specialCellCheck->type = 0x29;
                g_currentRace->specialCellCheck->subtype = 3;
                g_currentRace->specialCellCheck->variant = 0;
                g_currentRace->specialCellCheck->statsRow = 0;
                /* The original ORs in zero here. */
                g_currentRace->specialCellCheck->spawnFlags |= 0;
            }
            ++race->phase;
            break;
        case 3:
            if (*(signed char *)&g_currentRace->countdown->spawn.settings.spawnSetting) {
                uint8_t flags;
                Player *player;
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                player = &g_player;
                flags = player->flags;
                player->airborne = 0;
                player->flags = flags | ENTITY_ACTIVE | ENTITY_VISIBLE;
                PlaySoundAlways(MUSIC_CALBANIA_PLAINS_A);
                ClearGameFlag(FLAG_SELECT_MENU_DISABLED);
                race->step = 2;
                ENTITY_RESET_PHASE(race);
            }
            break;
    }
}

/* On stages 0x59 to 0x5B the stage's shared values hold the race state. */
/* 0x800E7284 */
void UpdateStage59To5B(void)
{
    SmallEntity *smallEntity;
    RaceSharedStorage *storage = (RaceSharedStorage *)&g_gameplayMemory.stage;

    switch (g_stageEventEntityTable.event.step) {
        case 0:
            ClearLastRace();
            storage->race.course = g_gameplayState.location.bytes.stage - 0x59;
            ResetSceneViewState();
            storage->race.speedDisplay = CreateSmallEntity();
            if (storage->race.speedDisplay != 0) {
                storage->race.speedDisplay->flags = ENTITY_ACTIVE;
                storage->race.speedDisplay->type = 0x29;
                storage->race.speedDisplay->subtype = 1;
                storage->race.speedDisplay->variant = 0;
                storage->race.speedDisplay->statsRow = 0;
                storage->race.speedDisplay->spawnFlags |= 4;
                storage->race.speedDisplay->position.x = 192;
                storage->race.speedDisplay->position.y = 184;
            }
            g_stageEventEntityTable.event.step++;
            break;
        case 1:
            if (TryStartPlayerEvent() != 0) {
                return;
            }
            smallEntity = CreateSmallEntity();
            if (smallEntity != 0) {
                smallEntity->flags = ENTITY_ACTIVE;
                smallEntity->type = 0x29;
                smallEntity->subtype = 0;
                smallEntity->variant = 0;
                smallEntity->statsRow = 0;
            }
            g_stageEventEntityTable.event.step++;
            break;
    }
}
