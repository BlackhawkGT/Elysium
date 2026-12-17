#include "audio_data.h"
#include "encounter_steps.h"
#include "angles.h"
#include "camera.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "formation_state.h"
#include "encounter_geometry.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "spawners.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"
#include "main_resource_update_values.h"
#include "main_resource_updates.h"
#include "spawner_runtime.h"

/* 0x800DA510 */
void ResetEncounterSpawner(Spawner *encounter)
{
    encounter->flagData.bytes.stateData.stateAndStep = 1;
    encounter->chanceLevel = 0;
    encounter->chanceStep = 0;
    g_formationState.encounterMusicMode = 1;
    g_formationState.nextEncounterMusicMode = 0;
    g_formationState.battleMusicRequested = 0;
}

/* 0x800DA57C */
void CountEncounterSteps(Spawner *encounter)
{
    Player *player = &g_player;
    if (!(g_spawnerFlags & SPAWNER_ENCOUNTERS_OFF)) {
        int x = player->position.components.x.parts.units >> 9;
        int z = player->position.components.z.parts.units >> 9;
        if ((signed char)encounter->lastCell[0] != x || (signed char)encounter->lastCell[1] != z) {
            unsigned chances;
            ++encounter->stepCount;
            if (encounter->stepCount == g_encounterStepThresholds[encounter->chanceStep])
                ++encounter->chanceStep;
            chances = g_encounterChances[encounter->chanceLevel + encounter->chanceStep];
            NEXT_RANDOM2();
            if ((int)(chances << (g_randomSeed & 31)) < 0) {
                encounter->position.x = player->position.components.x.parts.units;
                encounter->position.y = player->position.components.y.parts.units;
                encounter->position.z = player->position.components.z.parts.units;
                encounter->pitch = player->rotation.pitch;
                encounter->heading = player->rotation.heading;
                encounter->spawnHeading = player->rotationOffset.heading;
                encounter->flagData.bytes.stateData.stateAndStep = 3;
            }
        }
        encounter->lastCell[0] = x;
        encounter->lastCell[1] = z;
    }
}

/* 0x800DA92C */
void StartEncounter(Spawner *encounter)
{
    FormationState *state = &g_formationState;
    Formation *formation;
    int x, y, z;
    encounter->flagData.bytes.flags = 0x81;
    encounter->flagData.bytes.stateData.bytes.step = 1;
    formation = PrepareRandomEncounter(encounter);
    x = encounter->position.x;
    z = encounter->position.z;
    y = encounter->position.y;
    if (IsSpawnSpotFree(x + g_encounterOffsets.x.word, z + g_encounterOffsets.z.word)) {
        int delta = (((encounter->spawnHeading <= 2048) - 1) & -2048) + 1024;
        encounter->spawnHeading += delta;
        formation = PrepareRandomEncounter(encounter);
        if (IsSpawnSpotFree(x + g_encounterOffsets.x.word, z + g_encounterOffsets.z.word)) {
            encounter->spawnHeading += delta;
            formation = PrepareRandomEncounter(encounter);
        }
    }
    encounter->position.x = g_encounterOffsets.x.lowHalf + (short)x;
    encounter->position.y = (short)y + g_encounterOffsets.y.lowHalf;
    encounter->position.z = (short)z + g_encounterOffsets.z.lowHalf;
    encounter->population.group.liveCount = 0;
    encounter->population.group.lostOne = 0;
    state->formationTiming = formation->pauseRow;
    state->unusedFormationSetting = formation->unusedSetting;
    SpawnFormation(encounter);
}

/* 0x800DAEC8 */
void FinishEncounter(Spawner *encounter)
{
    Player *player = &g_player;
    encounter->position.x = player->position.components.x.parts.units;
    encounter->position.y = player->position.components.y.parts.units;
    encounter->position.z = player->position.components.z.parts.units;
    if (!UpdateEncounterEnemies(encounter)) {
        encounter->flagData.bytes.flags = 1;
        encounter->flagData.bytes.stateData.stateAndStep = 1;
        if (!encounter->population.group.lostOne) {
            if (encounter->chanceLevel < 6)
                ++encounter->chanceLevel;
        } else if (encounter->chanceLevel > 0)
            --encounter->chanceLevel;
        g_formationState.nextEncounterMusicMode = 1;
    }
}

/* 0x800DAEA0 */
void WaitForNextFormation(Spawner *encounter)
{
    --encounter->formationTimer;
    if (!encounter->formationTimer)
        encounter->flagData.bytes.stateData.bytes.step = 1;
}

/* 0x800DA538 */
void StartEncounterSteps(Spawner *encounter)
{
    Player *player = &g_player;
    encounter->stepCount = 0;
    encounter->chanceStep = 0;
    encounter->formationTimer = 0;
    encounter->lastCell[0] = player->position.components.x.parts.units >> 9;
    encounter->lastCell[1] = player->position.components.z.parts.units >> 9;
    encounter->flagData.bytes.stateData.stateAndStep = 2;
}

/* 0x800DA6B4 */
void RunEncounter(Spawner *encounter)
{
    g_encounterSteps[encounter->flagData.bytes.stateData.bytes.step](encounter);
    UpdateEncounterEnemies(encounter);
}

/* 0x800DA3DC */
void UpdateEncounterSpawner(Spawner *encounter)
{
    FormationState *state = &g_formationState;
    g_encounterSpawnerStates[encounter->flagData.bytes.stateData.bytes.state](encounter);
    if (!(g_audioState.playbackFlags & 2)) {
        if (state->nextEncounterMusicMode) {
            switch ((state->encounterMusicMode << 4) | state->nextEncounterMusicMode) {
                case 0x11:
                    state->battleMusicRequested = 0;
                    break;
                case 0x12:
                    state->battleMusicRequested = 1;
                    FadeAudioChannelsToLevel(1, 0x3fff, 0, 0);
                    break;
                case 0x21:
                    state->battleMusicRequested = 0;
                    RestoreAudioChannelLevels(1, 273, 0);
                    FadeOutAudioChannels(AUDIO_CHANNEL_BATTLE_MUSIC, 273, 0);
                    break;
            }
            state->encounterMusicMode = state->nextEncounterMusicMode;
            state->nextEncounterMusicMode = 0;
        }
        if (state->battleMusicRequested && !PlaySoundAlways(g_audioState.battleMusicSound))
            state->battleMusicRequested = 0;
    }
}
