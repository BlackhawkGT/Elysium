#include "defense_platform_loading.h"
#include "flag_names.h"
#include "sound_names.h"
#include "game_functions.h"


/* 0x800E7494 */
void SetupDefensePlatformC(void)
{
    int music;
    g_actorTypes = g_defensePlatformCActorTypes;
    g_modelTypes = g_defensePlatformCModelTypes;
    g_objectTypes = g_defensePlatformCObjectTypes;
    g_unitTypes = g_defensePlatformCUnitTypes;
    g_smallTypes = g_defensePlatformCSmallTypes;
    g_stageSpawnTriggers = g_defensePlatformCSpawnTriggers;
    g_stageSpawnGroups = g_defensePlatformCSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageWalkRoutes = g_defensePlatformCWalkRoutes;
    g_stageEventScenes = g_defensePlatformCEventScenes;
    g_stageEventScene30 = RunDefensePlatformCState;
    g_stageVoiceClips = g_defensePlatformCVoiceClips;
    g_stageVoiceClipsHigh = g_defensePlatformCVoiceClipsHigh;
    music = MUSIC_NINO_ISLAND;
    if (g_gameplayState.location.bytes.area <= 1u) {
        switch (g_gameplayState.storyProgress) {
            case 6:
                if (!IsGameFlagSet(FLAG_NINO_BATTLE_OVER) &&
                    (IsGameFlagSet(FLAG_NINO_BATTLE_STARTED) || (IsGameFlagSet(0x580) && IsGameFlagSet(0x581))))
                    music = MUSIC_NINO_ISLAND_BATTLE;
                break;
            case 9:
                if (IsGameFlagSet(FLAG_NINO_SECOND_BATTLE_STARTED) && !IsGameFlagSet(FLAG_NINO_ROOF_COUNTER_FULL))
                    music = MUSIC_NINO_ISLAND_BATTLE;
                break;
        }
        SetupStageAudio(music, 0);
    } else
        SetupStageAudio(MUSIC_NONE, 0);
    g_minimapDrawer = DrawMinimapNinoIsland;
    g_stageMapDrawer = DrawMapNinoIsland;
}
