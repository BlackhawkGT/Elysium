#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "stage_52.h"
#include "sound_names.h"

/* 0x800E7398 */
void UpdateMotherZoneF(void)
{
    switch (g_stageEventStep) {
        case 0:
            ClearGameFlag(FLAG_MOTHER_ZONE_SERA_SECOND_FORM_DEFEATED);
            if (IsGameFlagSet(FLAG_MOTHER_ZONE_SCENE_75_REQUESTED)) {
                StartEventScene(EVENT_SCENE_MOTHER_ZONE_75);
                ClearGameFlag(FLAG_MOTHER_ZONE_SCENE_75_REQUESTED);
                return;
            }
            SpawnStageEntities(&g_motherZoneFSeraSecondForm, 1);
            PlaySoundAlways(MUSIC_SERA_SECOND_FORM_BATTLE);
            g_stageEventStep++;
            break;
        case 1:
            if (IsGameFlagSet(FLAG_MOTHER_ZONE_SERA_SECOND_FORM_DEFEATED)) {
                StartEventScene(EVENT_SCENE_MOTHER_ZONE_6D);
                g_stageEventStep++;
                return;
            }
            break;
    }
}

extern ActorFunc *g_motherZoneFActorTypes[];
extern ModelFunc *g_motherZoneFModelTypes[];
extern StagePaletteFade g_motherZoneFPaletteFades[];
extern GroupSpawn *g_motherZoneFSpawnGroups[];
extern SpawnTrigger *g_motherZoneFSpawnTriggers[];
extern UnitFunc g_motherZoneFUnitTypes[];
extern SceneObjectFunc g_motherZoneFObjectTypes[];
extern SmallEntityFunc g_motherZoneFSmallTypes[];

/* 0x800E7144 */
void SetupMotherZoneF(void)
{
    g_actorTypes = g_motherZoneFActorTypes;
    g_modelTypes = g_motherZoneFModelTypes;
    g_objectTypes = g_motherZoneFObjectTypes;
    g_unitTypes = g_motherZoneFUnitTypes;
    g_smallTypes = g_motherZoneFSmallTypes;
    g_stageSpawnTriggers = g_motherZoneFSpawnTriggers;
    g_stageSpawnGroups = g_motherZoneFSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = g_motherZoneFPaletteFades;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_motherZoneFEmptyEventScenes;
    g_stageVoiceClips = g_motherZoneFStageVoiceClipList;
    g_stageVoiceClipsHigh = g_motherZoneFEmptyVoiceClipsHigh;
    SetupStageAudio(MUSIC_NONE, 0);
}
