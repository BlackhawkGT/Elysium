#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "camera.h"
#include "controller.h"
#include "defense_platform_ab_loading.h"
#include "defense_platform_spawner_controls.h"
#include "dialogue_event.h"
#include "effect_functions.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocation_views.h"
#include "entity_allocators.h"
#include "entity_descriptor_creation.h"
#include "entity_dispatch.h"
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
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_functions.h"
#include "main_resource_bits.h"
#include "manda_ruins_stage.h"
#include "map_piece.h"
#include "map_streams.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "minimap_runtime_state.h"
#include "nino_stage_loading.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "race_state.h"
#include "random.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "shop_menu.h"
#include "shop_tables.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "stage_spawner_data.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_map.h"
#include "world_units.h"
#include "zimmerman_glyde_gun.h"

extern SmallEntityFunc g_defensePlatformASpawnerVariant1Steps[];

extern SmallEntityFunc g_defensePlatformASpawnerStates[];

extern SmallEntityFunc g_defensePlatformASpawnerVariants[];

/* 0x800E74E0 */
void UpdateDefensePlatformA(void)
{
    StageEventState *state = &g_stageEventState;
    switch (state->step) {
        case 0:
            SetGameFlag(FLAG_ALL_DOORS_LOCKED);
            state->step = 1;
        case 1:
            if (DefensePlatformA_PlayBannerDialogue(state)) {
                state->step = 2;
            }
            break;
        case 2:
            if (IsGameFlagSet(FLAG_DEFENSE_PLATFORM_A_BATTLE_WON) && g_dialogueEvent.active == 0) {
                StartEventScene(EVENT_SCENE_NINO_35);
                ClearGameFlag(FLAG_PARABOLA_GUN_DESTROYED);
                state->step = 3;
            } else if (IsGameFlagSet(FLAG_PARABOLA_GUN_DESTROYED)) {
                BeginDialogueAtPosition(0, 0, 0xb, 0, MESSAGE_DEFENSE_PLATFORM_A_WARP_TO_STAGE_46);
                state->step = 3;
            }
            break;
        case 3:
            break;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800F8CC8 */
void DefensePlatformASpawner_Init(SmallEntity *self)
{
    SmallSpawnerData *spawnerData = (SmallSpawnerData *)&self->data;
    CountedSpawn *spawn;
    int i;
    int spawnCount;
    uint8_t *dst;
    ZeroWordRange(spawnerData, &self->data.words[1]);
    switch (self->variant) {
        case 0:
            dst = (uint8_t *)spawnerData;
            spawn = g_defensePlatformASpawns;
            i = 3;
            spawnCount = i;
            do {
                dst[spawnCount - i] = SpawnTrackedActor((struct FlaggedEntitySpawn *)spawn)[2];
                spawn++;
            } while (--i != 0);
            ((DefensePlatformSpawnerData *)dst)->defensePlatformA.platformIndex =
                SpawnTrackedActor((struct FlaggedEntitySpawn *)spawn)[2];
            ((DefensePlatformSpawnerData *)dst)->defensePlatformA.signalIndex = (uint8_t)FindAreaSignal(0x20, 0x2d, 1);
            break;
        case 1:
            SetStageFlag(STAGE_FLAG_DEFENSE_PLATFORM_A_DRACHE_SLOT_FREE(0));
            SetStageFlag(STAGE_FLAG_DEFENSE_PLATFORM_A_DRACHE_SLOT_FREE(1));
            SetStageFlag(STAGE_FLAG_DEFENSE_PLATFORM_A_DRACHE_SLOT_FREE(2));
            spawnerData->extra.shortTimer = 150;
            break;
        case 2:
            SetStageFlag(STAGE_FLAG_DEFENSE_PLATFORM_A_GATE_PILOT_SLOT_1_FREE);
            SetStageFlag(STAGE_FLAG_DEFENSE_PLATFORM_A_GATE_PILOT_SLOT_2_FREE);
            SetStageFlag(STAGE_FLAG_DEFENSE_PLATFORM_A_GATE_PILOT_SLOT_3_FREE);
            SetStageFlag(STAGE_FLAG_DEFENSE_PLATFORM_A_GUN_PILOT_SLOT_1_FREE);
            SetStageFlag(STAGE_FLAG_DEFENSE_PLATFORM_A_GUN_PILOT_SLOT_2_FREE);
            SetStageFlag(STAGE_FLAG_DEFENSE_PLATFORM_A_GUN_PILOT_SLOT_3_FREE);
            break;
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x800E71F8 */
void SetupDefensePlatformA(void)
{
    unsigned i;
    g_actorTypes = g_defensePlatformAActorTypes;
    g_modelTypes = g_defensePlatformAModelTypes;
    g_objectTypes = g_defensePlatformAObjectTypes;
    g_unitTypes = g_defensePlatformAUnitTypes;
    g_smallTypes = g_defensePlatformASmallTypes;
    g_stageSpawnTriggers = g_defensePlatformASpawnTriggers;
    g_stageSpawnGroups = g_defensePlatformASpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = g_defensePlatformAAreaSignals;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0x14);
    g_stageWalkRoutes = g_defensePlatformAWalkRoutes;
    g_stageEventScenes = g_defensePlatformAEventScenes;
    g_stageVoiceClips = g_defensePlatformAVoiceClips;
    g_stageVoiceClipsHigh = g_defensePlatformAVoiceClipsHigh;
    SetupStageAudio(MUSIC_NINO_ISLAND_DEFENSE_PLATFORM, 0);
    /* One full sine wave over 256 bytes, peaking at 51. */
    for (i = 0; i < 256; i++)
        ((uint8_t *)g_lightPattern)[i] = rcossin_tbl[(i * 16 & ANGLE_MASK) * 2] / 80;
    g_minimapDrawer = DrawMinimapNinoIsland;
    g_stageMapDrawer = DrawMapNinoIsland;
}

/* 0x800F8FFC */
void DefensePlatformASpawner_SpawnGlydeDracheNearPlayer(SmallEntity *self, int count)
{
    uint8_t *spawnSlots;
    SmallSpawnerData *data = SMALL_SPAWNER_DATA(self);
    DefensePlatformWave *wave;
    ShortVector *target;
    Model *model;
    uint32_t i;
    int j;
    uint32_t spotIndex;
    uint32_t stageFlag;
    ShortVector playerSpot;
    spawnSlots = (uint8_t *)&self->position;
    playerSpot.x = g_player.position.components.x.parts.units;
    playerSpot.y = g_player.position.components.y.parts.units;
    playerSpot.z = g_player.position.components.z.parts.units;
    if (playerSpot.x < -256) {
        playerSpot.x = -256;
    }
    NEXT_RANDOM2();
    j = g_randomSeed & 3;
    wave = &g_defensePlatformAGlydeWaves[data->extra.actors.waveRow];
    i = count;
    while (i-- > 0) {
        stageFlag = STAGE_FLAG_DEFENSE_PLATFORM_A_DRACHE_SLOT_FREE(i);
        if (IsStageFlagSet(stageFlag) != 0) {
            spotIndex = wave->spotIndices[i];
            if (spotIndex == 0) {
                model = (Model *)SpawnCountedGlydeDrache(g_defensePlatformGlydeDracheSpots[j], 0, 2, 2, 0,
                                                         &playerSpot.x, stageFlag);
                data->extra.actors.count = i + 1;
            } else {
                model = (Model *)SpawnCountedGlydeDrache(g_defensePlatformGlydeDracheSpots[j], 0, 1, 4, 0,
                                                         &g_defensePlatformASpawns[spotIndex - 1].spawn.x, stageFlag);
            }
            if (model != 0) {
                spawnSlots[i] = model->index;
                ClearStageFlag(stageFlag);
                j = (j + 1) & 3;
            } else {
                spawnSlots[i] = 0;
            }
        }
    }
    data->extra.shortTimer--;
    if (data->extra.shortTimer == 0) {
        j = data->extra.actors.waveRow;
        if (++j >= 5) {
            j = 1;
        }
        wave = &g_defensePlatformAGlydeWaves[data->extra.actors.waveRow];
        data->extra.actors.count = 0;
        i = count;
        while (i-- > 0) {
            if (spawnSlots[i] != 0) {
                model = &g_models[spawnSlots[i] - MODEL_FIRST_INDEX];
                spotIndex = wave->spotIndices[i];
                if (spotIndex == 0) {
                    model->spawn.settings.spawnSetting = 2;
                    data->extra.actors.count = i + 1;
                } else {
                    model->spawn.settings.spawnSetting = 1;
                    target = (ShortVector *)&g_defensePlatformASpawns[spotIndex - 1].spawn.x;
                    model->travelHeadingData.targetX = target->x;
                    model->targetZData.targetZ = target->z;
                }
            }
        }
        data->extra.actors.waveRow = j;
        data->extra.shortTimer = wave->waitFrames;
    }
    i = data->extra.actors.count;
    if (i-- > 0 && spawnSlots[i] != 0) {
        model = &g_models[spawnSlots[i] - MODEL_FIRST_INDEX];
        model->travelHeadingData.targetX = playerSpot.x;
        model->targetZData.targetZ = playerSpot.z;
    }
}

/* 0x800F943C */
void SpawnGlydeDracheWaveOnDefensePlatform(SmallEntity *spawner)
{
    int count;
    int target;
    int firstGroupCount;
    SmallSpawnerData *data = SMALL_SPAWNER_DATA(spawner);
    switch (spawner->step) {
        case 0:
            if (IsGameFlagSet(0x681) == 0) {
                return;
            }
            spawner->step = 1;
        case 1:
            firstGroupCount = IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_A_GATE_PILOT_SLOT_1_FREE) +
                              IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_A_GATE_PILOT_SLOT_2_FREE) +
                              IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_A_GATE_PILOT_SLOT_3_FREE);
            count = IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_A_GUN_PILOT_SLOT_1_FREE) +
                    IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_A_GUN_PILOT_SLOT_2_FREE) +
                    IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_A_GUN_PILOT_SLOT_3_FREE);
            if (firstGroupCount != 0 && firstGroupCount >= count) {
                NEXT_RANDOM2();
                target = g_defensePlatformGlydeDrachePatterns[data->extra.glyde.wave][g_randomSeed & 3];
                NEXT_RANDOM2();
                SpawnCountedGlydeDrache(g_defensePlatformGlydeDracheSpots[g_randomSeed & 3], 0x11, 1, 3, 0,
                                        g_defensePlatformGlydeDracheTargets[target],
                                        STAGE_FLAG_DEFENSE_PLATFORM_A_WAVE_DRACHE_GONE);
                ClearStageFlag(STAGE_FLAG_DEFENSE_PLATFORM_A_WAVE_DRACHE_GONE);
                spawner->step = 2;
            } else {
                if (count == 0) {
                    return;
                }
                count = 4;
                NEXT_RANDOM2();
                target = g_defensePlatformGlydeDrachePatterns[data->extra.glyde.wave][g_randomSeed & 3];
                if (IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_A_GUN_3_DESTROYED) == 0) {
                    count = 3;
                }
                if (IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_A_GUN_2_DESTROYED) == 0) {
                    count = 2;
                }
                if (IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_A_GUN_1_DESTROYED) == 0) {
                    count = 1;
                }
                NEXT_RANDOM2();
                SpawnCountedGlydeDrache(g_defensePlatformGlydeDracheSpots[g_randomSeed & 3], 0x11, 1, 3, count,
                                        g_defensePlatformGlydeDracheTargets[target],
                                        STAGE_FLAG_DEFENSE_PLATFORM_A_WAVE_DRACHE_GONE);
                ClearStageFlag(STAGE_FLAG_DEFENSE_PLATFORM_A_WAVE_DRACHE_GONE);
                spawner->step = 2;
            }
            break;
        case 2:
            if (IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_A_WAVE_DRACHE_GONE) == 0) {
                return;
            }
            spawner->step = 1;
            if (++data->extra.glyde.wave >= 8) {
                data->extra.glyde.wave = 7;
            }
            break;
    }
}

/* 0x800F8F80 */
void DefensePlatformASpawner_Variant1(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_defensePlatformASpawnerVariant1Steps, step)(self);
}

/* 0x800F8C8C */
void UpdateDefensePlatformASpawner(SmallEntity *self)
{
    g_defensePlatformASpawnerStates[self->state](self);
}

/* 0x800F8E0C */
void DefensePlatformASpawner_RunVariant(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_defensePlatformASpawnerVariants, variant)(self);
}

/* 0x800E737C */
void EnterDefensePlatformA_Area(int mode)
{
    LoadMapRenderHeader(&g_defensePlatformAMapTileTextures, g_defensePlatformAAreaFogLevels,
                        &g_defensePlatformAAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_defensePlatformAStageBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_defensePlatformABackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_defensePlatformAAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_defensePlatformAAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareNinoIslandArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_defensePlatformAAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}

/* 0x800F9710 */
void DefensePlatformASpawner_Variant3(SmallEntity *self)
{
    SmallEntity *smallEntity;
    SmallSpawnerData *spawnerData = SMALL_SPAWNER_DATA(self);
    switch (self->step) {
        case 0:
            spawnerData->extra.timer = 1050;
            self->step = 1;
        case 1:
            if (--spawnerData->extra.timer == 0) {
                SetGameFlag(0x680);
                self->step = 2;
                return;
            }
            break;
        case 2:
            if (IsGameFlagSet(0x681)) {
                spawnerData->extra.timer = 2700;
                self->step = 3;
                return;
            }
            break;
        case 3:
            if (spawnerData->extra.timer == 450 && (smallEntity = CreateSmallEntity()) != 0) {
                /* Small entity type 0x1b is the message trigger. */
                smallEntity->flags = ENTITY_ACTIVE;
                smallEntity->type = 0x1b;
                smallEntity->variant = 0;
                smallEntity->spawn.values.spawnValue = 0x11;
                smallEntity->spawn.settings.spawnSetting3 = 0x7f;
                smallEntity->extra.gameFlag = -1;
            }
            if (--spawnerData->extra.timer == 0) {
                smallEntity = CreateSmallEntity();
                if (smallEntity != 0) {
                    smallEntity->flags = ENTITY_ACTIVE;
                    smallEntity->type = 0x1b;
                    smallEntity->variant = 0;
                    smallEntity->spawn.values.spawnValue = 0x13;
                    smallEntity->spawn.settings.spawnSetting3 = 0x7f;
                    smallEntity->extra.gameFlag = -1;
                }
                spawnerData->extra.timer = 90;
                self->step = 4;
                return;
            }
            break;
        case 4:
            if (--spawnerData->extra.timer == 0) {
                SetGameFlag(FLAG_DEFENSE_PLATFORM_A_BATTLE_WON);
                self->step = 5;
            }
    }
}

/* 0x800F9314 */
void DefensePlatformASpawner_Variant1_WaitForDrachesDefeated(SmallEntity *self)
{
    Model *model;
    uint8_t *spawnSlots = (uint8_t *)&self->position;
    if (self->phase == 0) {
        if (IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_A_DRACHE_SLOT_FREE(1)) == 0) {
            model = &g_models[spawnSlots[1] - MODEL_FIRST_INDEX];
            model->spawn.settings.spawnSetting |= 0x80;
        }
        if (IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_A_DRACHE_SLOT_FREE(2)) == 0) {
            model = &g_models[spawnSlots[2] - MODEL_FIRST_INDEX];
            model->spawn.settings.spawnSetting |= 0x80;
        }
        ENTITY_START_PHASE(self, 1);
    }
    if (IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_A_DRACHE_SLOT_FREE(1)) != 0 &&
        IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_A_DRACHE_SLOT_FREE(2)) != 0) {
        spawnSlots[1] = 0;
        spawnSlots[2] = 0;
        SetGameFlag(0x681);
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F8FBC */
void DefensePlatformASpawner_Variant1_KeepThreeDrache(SmallEntity *self)
{
    DefensePlatformASpawner_SpawnGlydeDracheNearPlayer(self, 3);
    if (IsGameFlagSet(0x680)) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F941C */
void DefensePlatformASpawner_Variant1_KeepOneDrache(SmallEntity *self)
{
    DefensePlatformASpawner_SpawnGlydeDracheNearPlayer(self, 1);
}

/* 0x800E75F4 */
int DefensePlatformA_PlayBannerDialogue(StageEventState *state)
{
    switch (state->subStep) {
        case 0:
            ShowMissionBanner(84, 48, 1);
            BeginDialogueAtPosition(0, 0, 8, 0, MESSAGE_DEFENSE_PLATFORM_A_MISSION);
            state->subStep++;
            break;
        case 1:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_TOGGLE_UPDATE);
            state->subStep++;
            break;
        case 2:
            if (g_dialogueEvent.active == 0) {
                state->subStep++;
                HideMissionBanner();
                g_playerControlLock = 0;
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_ENABLE_UPDATE);
                return 1;
            }
            break;
        case 3:
            return 1;
    }
    return 0;
}

/* 0x800F8E48 */
void DefensePlatformASpawner_Variant0(SmallEntity *spawner)
{
    DefensePlatformSpawnerData *data = DEFENSE_PLATFORM_SPAWNER_DATA(spawner);
    uint32_t platformSetting;
    Actor *platform;
    Actor *actor;
    unsigned i;
    int k;
    uint32_t flagsSet;
    platform = &g_actors[data->defensePlatformA.platformIndex - ACTOR_FIRST_INDEX];
    flagsSet = 0;
    platformSetting = 0;
    i = 2;
    do {
        k = i + 1;
        actor = &g_actors[data->defensePlatformA.actorIndices[i] - ACTOR_FIRST_INDEX];
        if (IsStageFlagSet(k) == 0) {
            if ((signed char)actor->spawn.settings.spawnSetting4 != 0) {
                platformSetting |= (1 << (((signed char)actor->spawn.settings.spawnSetting4 - 1) * 4)) << i;
            }
        } else {
            flagsSet |= 1 << i;
        }
    } while (i-- > 0);
    RaiseAreaSignal(data->defensePlatformA.signalIndex, flagsSet << 9);
    if ((platform->flags & ENTITY_ACTIVE) != 0 && platform->type == 0x3d) {
        platform->spawn.settings.spawnSetting = platformSetting;
    }
}
