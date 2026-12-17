#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "main_draw_commands.h"
#include "race_sprites.h"
#include "race_course_callbacks.h"
#include "camera_orbit.h"
#include "race_countdown.h"
#include "stage_data.h"
#include "map_piece_views.h"
#include "player_struct.h"
#include "race_state.h"
#include "scene_data.h"
#include "sound_names.h"
#include "audio_functions.h"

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
