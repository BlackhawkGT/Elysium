#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "race_state.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "world_functions.h"
#include "sound_names.h"
#include "audio_functions.h"
#include "main_resource_updates.h"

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
