#include "game_globals.h"
#include "player_struct.h"
#include "event_scene_views.h"
#include "flag_names.h"
#include "game_task_loop.h"
#include "minimap_runtime_state.h"
#include "main_workspaces.h"
#include "scene_dat_tables.h"
#include "scene_map_setup.h"
#include "gameplay_state.h"
#include "game_functions.h"
#include "main_state_words.h"
#include "scene_audio_listener.h"
#include "message_progress.h"
#include "scene_equipment_files.h"

/* 0x80020E24 */
void SetAudioListener(void *position, void *rotation, unsigned char format)
{
    g_audioListenerPos = position;
    g_audioListenerRot = rotation;
    g_audioState.listenerFormat = format;
}

/* 0x800BA358 */
void AdvanceRegionChangeCounters(void)
{
    SaveGameplayState *progress = &g_saveGameplayState;
    int i;
    uint8_t current = progress->current.region;
    if (current == progress->lastCountedRegion)
        return;
    if (progress->current.location.bytes.stage <= 7)
        return;
    progress->lastCountedRegion = current;
    for (i = 0; i < 8; ++i) {
        int count = progress->regionChanges.counters[i];
        if (count != 0 && count < 255)
            ++progress->regionChanges.counters[i];
    }
}

/* 0x800BA2AC */
void InitializeSceneMapState(void)
{
    GameplayState *gameplay = &g_gameplayState;
    uint8_t region;

    gameplay->stageAreaCount = g_stageAreaCounts[gameplay->location.bytes.stage];
    region = g_stageRegions[gameplay->location.bytes.stage];
    if (region != 0xff)
        gameplay->region = region;
    AdvanceRegionChangeCounters();
    PrepareMapData();
    InitializeInteractionRenderState();
    g_stageSetups[gameplay->location.bytes.stage]();
    SelectActorRenderBuffer();
    ResetStageEventState(0);
}

/* 0x800BA6E8 */
void ChooseStageFiles(int stage)
{
    g_stageFileChoosers[stage]();
}

/* 0x800BA538 */
void QueueStageFiles(int stage)
{
    ChooseStageFiles(stage);
    QueueDiscFile(g_stageFiles[stage]);
}

/* 0x800BA5F0 */
void RefreshSceneDatSelection(void)
{
    Player *player = &g_player;
    GameplayState *gameplay = &g_gameplayState;
    int file;
    int weapon;
    if (player->bodyKind == 0) {
        file = g_equipmentModelFiles[(signed char)player->helmet][player->shoes];
    } else {
        file = g_bodyModelFiles[player->bodyKind - 1];
    }
    if (gameplay->loadedBodyFile != file) {
        gameplay->loadedBodyFile = file;
        QueueDiscFile(file);
    }
    if (player->bodyKind == 0) {
        weapon = player->equippedSpecialWeapon;
        if (weapon >= 3) {
            file = g_specialWeaponFiles[weapon - 3];
            if (gameplay->loadedSpecialWeaponFile != file) {
                gameplay->loadedSpecialWeaponFile = file;
                QueueDiscFile(file);
            }
        }
    }
}

/* 0x800DBF20 */
SceneVoidCallback g_stageFileChoosers[93] = {
    LeaveStageFilesUnchanged, LeaveStageFilesUnchanged,    LeaveStageFilesUnchanged,  LeaveStageFilesUnchanged,
    LeaveStageFilesUnchanged, LeaveStageFilesUnchanged,    LeaveStageFilesUnchanged,  LeaveStageFilesUnchanged,
    LeaveStageFilesUnchanged, LeaveStageFilesUnchanged,    LeaveStageFilesUnchanged,  LeaveStageFilesUnchanged,
    LeaveStageFilesUnchanged, ChooseCalincaTundraAFiles,   ChooseCalincaTundraBFiles, LeaveStageFilesUnchanged,
    ChooseIcefieldAFiles,     ChooseIcefieldBFiles,        LeaveStageFilesUnchanged,  ChooseMandaRuinsBFiles,
    LeaveStageFilesUnchanged, LeaveStageFilesUnchanged,    LeaveStageFilesUnchanged,  ChooseNinoShipDockFiles,
    ChooseNinoRoofFiles,      ChooseDefensePlatformCFiles, ChooseRuminoaAFiles,       ChooseRuminoaBFiles,
    LeaveStageFilesUnchanged, ChooseIcefieldCFiles,        LeaveStageFilesUnchanged,  ChooseCalbaniaBaseFrontFiles,
    ChooseKitoVillageFiles,   LeaveStageFilesUnchanged,    LeaveStageFilesUnchanged,  LeaveStageFilesUnchanged,
    LeaveStageFilesUnchanged, ChoosePokteVillageFiles,     ChooseSaulKadaRuinsAFiles, ChooseSaulKadaRuinsBFiles,
    LeaveStageFilesUnchanged, ChooseKimotomaAFiles,        LeaveStageFilesUnchanged,  LeaveStageFilesUnchanged,
    LeaveStageFilesUnchanged, LeaveStageFilesUnchanged,    LeaveStageFilesUnchanged,  LeaveStageFilesUnchanged,
    ChooseGlydesBaseAFiles,   LeaveStageFilesUnchanged,    LeaveStageFilesUnchanged,  ChooseSaulKadaRuinsDFiles,
    LeaveStageFilesUnchanged, ChooseNinoRuinsAFiles,       LeaveStageFilesUnchanged,  LeaveStageFilesUnchanged,
    LeaveStageFilesUnchanged, ChooseStage39Files,          LeaveStageFilesUnchanged,  LeaveStageFilesUnchanged,
    ChooseKimotomaFFiles,     LeaveStageFilesUnchanged,    LeaveStageFilesUnchanged,  LeaveStageFilesUnchanged,
    LeaveStageFilesUnchanged, LeaveStageFilesUnchanged,    LeaveStageFilesUnchanged,  LeaveStageFilesUnchanged,
    LeaveStageFilesUnchanged, LeaveStageFilesUnchanged,    LeaveStageFilesUnchanged,  LeaveStageFilesUnchanged,
    LeaveStageFilesUnchanged, LeaveStageFilesUnchanged,    LeaveStageFilesUnchanged,  LeaveStageFilesUnchanged,
    LeaveStageFilesUnchanged, LeaveStageFilesUnchanged,    LeaveStageFilesUnchanged,  LeaveStageFilesUnchanged,
    LeaveStageFilesUnchanged, LeaveStageFilesUnchanged,    LeaveStageFilesUnchanged,  ChooseFilesByStoryFlags,
    LeaveStageFilesUnchanged, LeaveStageFilesUnchanged,    LeaveStageFilesUnchanged,  LeaveStageFilesUnchanged,
    LeaveStageFilesUnchanged, LeaveStageFilesUnchanged,    LeaveStageFilesUnchanged,  LeaveStageFilesUnchanged,
    LeaveStageFilesUnchanged,
};
