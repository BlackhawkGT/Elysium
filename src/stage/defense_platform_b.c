#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "camera.h"
#include "controller.h"
#include "defense_platform_ab_loading.h"
#include "defense_platform_spawner_controls.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effect_functions.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "entity_variant_dispatch.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "machine_hit_state_callbacks.h"
#include "main_disc.h"
#include "main_resource_bits.h"
#include "manda_ruins_stage.h"
#include "map_streams.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "minimap_runtime_state.h"
#include "nino_stage_loading.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sera.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "stage_spawn_spots.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "zimmerman_actor_spawn.h"
#include "zimmerman_glyde_gun.h"
#include "zimmerman_spawn_tables.h"

extern SmallEntityFunc g_defensePlatformBSpawnerVariants[];

extern SmallEntityFunc g_defensePlatformBSpawnerStates[];

/* 0x800FA11C */
void SpawnMessageTriggerVariant0(uint16_t setting)
{
    SmallEntity *smallEntity;
    smallEntity = CreateSmallEntity();
    if (smallEntity != 0) {
        smallEntity->flags = 1;
        smallEntity->type = 0x1b;
        smallEntity->variant = 0;
        smallEntity->spawn.values.spawnValue = setting;
        smallEntity->spawn.settings.spawnSetting3 = 0x7f;
        smallEntity->extra.gameFlag = -1;
    }
}

/* 0x800F96EC */
void DefensePlatformBSpawner_WaitForThreeBirdbotsGone(SmallEntity *self, void *data)
{
    int isGameFlagSet;
    if ((IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_B_BIRDBOT_SLOT_1_FREE) +
             IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_B_BIRDBOT_SLOT_2_FREE) +
             IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_B_BIRDBOT_SLOT_3_FREE) +
             IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_B_BIRDBOT_SLOT_4_FREE) <
         3) &&
        (isGameFlagSet = IsGameFlagSet(0x680), isGameFlagSet == 0)) {
        return;
    }
    SetGameFlag(0x680);
    self->step = 1;
    ENTITY_RESET_PHASE(self);
}

/* 0x800E74D4 */
void UpdateDefensePlatformB(void)
{
    StageEventState *state = &g_stageEventState;
    switch (state->step) {
        case 0:
            SetGameFlag(FLAG_ALL_DOORS_LOCKED);
            {
                uint16_t firstStep = 1;
                memcpy(&g_stageEventState, &firstStep, sizeof(firstStep));
            }
        case 1:
            if (DefensePlatformB_PlayBannerDialogue(state)) {
                state->step = 2;
            }
            break;
        case 2:
            if (IsGameFlagSet(FLAG_DEFENSE_PLATFORM_B_BATTLE_WON) && g_dialogueEvent.active == 0) {
                StartEventScene(EVENT_SCENE_NINO_34);
                ClearGameFlag(FLAG_ZIMMERMAN_SCENE_REQUESTED);
                ClearGameFlag(FLAG_PARABOLA_GUN_DESTROYED);
                state->step = 3;
            } else if (IsGameFlagSet(FLAG_PARABOLA_GUN_DESTROYED) && g_playerLife >= 0) {
                ResetMessageBox(4, 1);
                BeginDialogueAtPosition(0, 0, 0xb, 0, MESSAGE_DEFENSE_PLATFORM_B_WARP_TO_STAGE_46);
                state->step = 3;
            }
            break;
        case 3:
            break;
    }
    if (IsGameFlagSet(FLAG_ZIMMERMAN_SCENE_REQUESTED) && g_dialogueEvent.active == 0 && g_areaTransition.state == 0) {
        StartEventScene(EVENT_SCENE_NINO_33);
        return;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800F978C */
void SpawnZimmermanWaveAndWakeActor(SmallEntity *self)
{
    SmallSpawnerData *spawnerData;
    int flagCount;
    spawnerData = (SmallSpawnerData *)&self->data;
    if (SpawnZimmermanFromStageFlag(self, &g_zimmermanSpawnPlaces[SMALL_SPAWNER_DATA(self)->extra.actors.actorA],
                                    &g_zimmermanTargets[spawnerData->extra.actors.actorB],
                                    g_zimmermanFirstSpawn) != 0) {
        PickNextSpawnSpots(spawnerData);
    }
    if (self->phase != 0) {
        flagCount = IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_B_BIRDBOT_SLOT_1_FREE) +
                    IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_B_BIRDBOT_SLOT_2_FREE) +
                    IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_B_BIRDBOT_SLOT_3_FREE) +
                    IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_B_BIRDBOT_SLOT_4_FREE);
    } else {
        flagCount = 0;
        ENTITY_START_PHASE(self, 1);
        if (SpawnZimmermanFromStageFlag(self, &g_zimmermanSpawnPlaces[spawnerData->extra.actors.actorA],
                                        &g_zimmermanTargets[spawnerData->extra.actors.actorB],
                                        g_zimmermanNextSpawn) != 0) {
            PickNextSpawnSpots(spawnerData);
        }
    }
    if (flagCount == 4) {
        WakeListedActor((uint8_t *)spawnerData, 0);
        if (SpawnZimmermanFromStageFlag(self, &g_zimmermanSpawnPlaces[spawnerData->extra.actors.actorA],
                                        &g_zimmermanTargets[spawnerData->extra.actors.actorB],
                                        g_zimmermanNextSpawn) != 0) {
            PickNextSpawnSpots(spawnerData);
        }
    }
    if (IsGameFlagSet(0x681) != 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E71EC */
void SetupDefensePlatformB(void)
{
    unsigned i;
    g_actorTypes = g_defensePlatformBActorTypes;
    g_modelTypes = g_defensePlatformBModelTypes;
    g_objectTypes = g_defensePlatformBObjectTypes;
    g_unitTypes = g_defensePlatformBUnitTypes;
    g_smallTypes = g_defensePlatformBSmallTypes;
    g_stageSpawnTriggers = g_defensePlatformBSpawnTriggers;
    g_stageSpawnGroups = g_defensePlatformBSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = g_defensePlatformBAreaSignals;
    g_stageWalkRoutes = g_defensePlatformBWalkRoutes;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0x14);
    g_stageEventScenes = g_defensePlatformBEventScenes;
    g_stageVoiceClips = g_defensePlatformBVoiceClips;
    g_stageVoiceClipsHigh = g_defensePlatformBVoiceClipsHigh;
    SetupStageAudio(MUSIC_NINO_ISLAND_DEFENSE_PLATFORM, 0);
    for (i = 0; i < 256; ++i)
        ((uint8_t *)g_lightPattern)[i] = rcossin_tbl[(i * 16 & ANGLE_MASK) * 2] / 80;
    g_minimapDrawer = DrawMinimapNinoIsland;
    g_stageMapDrawer = DrawMapNinoIsland;
}

/* 0x800F9890 */
uint8_t *SpawnTrackedActor(FlaggedEntitySpawn *spawn)
{
    Actor *actor;
    actor = CreateActor();
    if (actor != 0) {
        actor->flags = spawn->flags;
        actor->spawnFlags |= 2;
        *(uint32_t *)&actor->type = *(uint32_t *)&spawn->type;
        actor->spawn.spawnSettings = *(uint32_t *)&spawn->settings;
        actor->position.components.x.value = (uint32_t)(int)spawn->x << 16;
        actor->position.components.y.value = (uint32_t)(int)spawn->y << 16;
        actor->position.components.z.value = (uint32_t)(int)spawn->z << 16;
        actor->rotation.heading = spawn->heading;
        TrackCountingSpawn(actor, spawn->stageFlag);
    }
    return (uint8_t *)actor;
}

/* The first two data bytes precede the actor handles. */
/* 0x800F9A9C */
uint32_t SpawnZimmermanFromStageFlag(SmallEntity *spawner, SpawnSpot *place, SpawnSpot *target, uint8_t *spawn)
{
    int isStageFlagSet;
    Actor *actor;
    uint8_t *handles = SMALL_SPAWNER_DATA(spawner)->extra.actorIndices;
    isStageFlagSet = IsStageFlagSet(spawn[3]);
    if (isStageFlagSet != 0) {
        (handles + *spawn)[2] = 0;
        actor = CreateActor();
        if (actor != 0) {
            actor->flags = 1;
            actor->type = 0x49;
            actor->subtype = 0;
            actor->spawnFlags |= 2;
            actor->variant = spawn[1];
            actor->spawn.settings.spawnSetting = spawn[2];
            actor->spawn.settings.spawnSetting2 = 0;
            actor->spawn.settings.spawnSetting4 = spawner->spawn.settings.spawnSetting;
            actor->position.components.x.parts.units = place->x;
            actor->position.components.y.parts.units = place->y;
            actor->position.components.z.parts.units = place->z;
            actor->rotation.heading = place->a;
            actor->headPitchData.targetX = target->x;
            actor->headTurnData.targetZ = target->z;
            ClearStageFlag(spawn[3]);
            TrackCountingSpawn(actor, spawn[3]);
            (handles + *spawn)[2] = actor->index;
            return 1;
        }
    }
    return 0;
}

/* 0x800F9D9C */
void WakeListedActor(uint8_t *actorList, int index)
{
    uint32_t idx;
    Actor *actor;
    actorList += index;
    idx = actorList[2];
    if (idx != 0) {
        actor = g_actors + (idx - ACTOR_FIRST_INDEX);
        if ((actor->flags & ENTITY_ACTIVE) != 0 && (signed char)actor->spawn.settings.spawnSetting2 == 0) {
            actor->spawn.settings.spawnSetting2 = 1;
        }
    }
}

/* 0x800F9BE0 */
void SetListedActorVariantUnlessFlag(uint8_t *actorList, uint8_t *listing, uint8_t value)
{
    int isStageFlagSet;
    uint32_t actorIndex;
    Actor *actor;
    isStageFlagSet = IsStageFlagSet(listing[3]);
    if (isStageFlagSet == 0 && (actorIndex = (actorList + *listing)[2], actorIndex != 0)) {
        actor = g_actors + (actorIndex - ACTOR_FIRST_INDEX);
        actor->variant = value;
    }
}

/* 0x800F96B0 */
void DefensePlatformBSpawner_Variant1(SmallEntity *self)
{
    g_defensePlatformBSpawnerVariant1Steps[self->step](self, &self->data);
}

/* 0x800F9C6C */
Actor *SpawnZimmermanActor(SmallEntity *spawner, ZimmermanActorPlace *place, ShortVector *target, uint32_t setting)
{
    Actor *actor;

    actor = CreateActor();
    if (actor != 0) {
        actor->flags = 1;
        actor->subtype = 0;
        actor->variant = 0;
        actor->type = 0x49;
        actor->variant = setting;
        actor->spawn.settings.spawnSetting = setting >> 16;
        actor->spawn.settings.spawnSetting2 = 0;
        actor->spawnFlags |= 2;
        actor->spawn.settings.spawnSetting4 = spawner->spawn.settings.spawnSetting;
        actor->position.components.x.parts.units = place->x;
        actor->position.components.y.parts.units = place->y;
        actor->position.components.z.parts.units = place->z;
        actor->rotation.heading = place->heading;
        actor->headPitchData.targetX = target->x;
        actor->headTurnData.targetZ = target->z;
    }
    return actor;
}

/* 0x800F9160 */
void DefensePlatformBSpawner_Init(SmallEntity *self)
{
    SmallSpawnerData *spawnerData = SMALL_SPAWNER_DATA(self);
    Actor *actor;
    Model *model;
    SmallEntity *smallEntity;
    FlaggedEntitySpawn *spawn;
    SpawnSpot *spot;
    DefensePlatformBCrateIds *crates;
    unsigned i;

    ZeroWordRange(spawnerData, &self->data.words[1]);
    switch (self->variant) {
        case 0:
            spawn = g_defensePlatformBSpawns;
            i = 2;
            do {
                spawnerData->extra.actorIndices[2 - i] = SpawnTrackedActor(spawn)[2];
                spawn++;
            } while (--i != 0);
            spawnerData->extra.actors.waveRow = SpawnTrackedActor(spawn)[2];
            smallEntity = CreateSmallEntity();
            if (smallEntity != 0) {
                smallEntity->flags = 1;
                smallEntity->type = 0xa;
                smallEntity->variant = 1;
                smallEntity->spawnFlags |= 2;
                smallEntity->spawn.settings.spawnSetting2 = spawnerData->extra.actors.waveRow;
            }
            break;
        case 1:
            smallEntity = CreateSmallEntity();
            self->spawn.settings.spawnSetting = 0;
            if (smallEntity != 0) {
                smallEntity->flags = 1;
                smallEntity->type = 0xa;
                smallEntity->spawnFlags |= 2;
                smallEntity->variant = 2;
                self->spawn.settings.spawnSetting = smallEntity->index;
                actor = &g_actors[(signed char)self->spawn.settings.spawnSetting2 - ACTOR_FIRST_INDEX];
                actor->spawn.settings.spawnSetting3 = smallEntity->index;
            }
            spawnerData->extra.actors.actorA = NEXT_RANDOM2() & 3;
            spawnerData->extra.actors.actorB = NEXT_RANDOM2() & 3;
            i = 2;
            do {
                SetStageFlag(g_defensePlatformBWaveFlags[i]);
            } while (i-- > 0);
            spawn = g_defensePlatformBWaveSpawns;
            for (i = 4; i != 0; i--) {
                actor = (Actor *)SpawnTrackedActor(spawn);
                if (actor != 0) {
                    actor->headPitchData.targetX = 1600;
                    actor->headTurnData.targetZ = 512;
                    actor->spawn.settings.spawnSetting4 = spawn->stageFlag;
                }
                spawn++;
            }
            break;
        case 2:
            crates = &((DefensePlatformBSpawnerData *)self)->models.crates;
            ZeroWordRange(crates, &self->data.words[1]);
            spot = g_defensePlatformBCrateSpots;
            for (i = 4; i != 0; i--, spot++) {
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = 3;
                    model->type = 0x25;
                    model->subtype = 0;
                    model->variant = 0;
                    model->spawn.spawnSettings = 0;
                    model->spawnFlags |= 2;
                    model->position.components.x.parts.units = spot->x;
                    model->position.components.y.parts.units = spot->y;
                    model->position.components.z.parts.units = spot->z;
                    model->rotation.heading = spot->a;
                    crates->modelIds[4 - i] = model->index;
                }
            }
            actor = CreateActor();
            if (actor != 0) {
                actor->flags = 1;
                actor->type = 0x44;
                actor->subtype = 0;
                actor->variant = 0;
                actor->spawnFlags |= 2;
                actor->position.components.x.parts.units = 1792;
                actor->position.components.y.parts.units = -2944;
                actor->position.components.z.parts.units = 1344;
                actor->rotation.heading = ANGLE_90;
                actor->spawn.settings.spawnSetting2 = self->index;
                self->spawn.settings.spawnSetting2 = actor->index;
            } else {
                self->spawn.settings.spawnSetting2 = 0;
            }
            model = CreateStageModel();
            if (model != 0) {
                model->flags = 3;
                model->type = 1;
                model->subtype = 0;
                model->variant = 2;
                model->spawnFlags |= 2;
                model->position.components.x.parts.units = 1472;
                model->position.components.y.parts.units = 0xf698;
                model->position.components.z.parts.units = 1680;
                model->rotation.heading = ANGLE_90;
                model->spawn.settings.spawnSetting = self->index;
                self->spawn.settings.spawnSetting = model->index;
            } else {
                self->spawn.settings.spawnSetting = 0;
            }
            break;
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x800F9F34 */
void RunDefensePlatformTimeline(SmallEntity *self)
{
    int32_t *timer;

    timer = (int32_t *)&SMALL_SPAWNER_DATA(self)->extra.timer;
    if (g_playerLife >= 0 && IsGameFlagSet(FLAG_PARABOLA_GUN_DESTROYED) == 0) {
        switch (self->step) {
            case 0:
                if (IsGameFlagSet(0x680) != 0) {
                    *timer = 900;
                    self->step = 1;
                } else if (*timer >= 900) {
                    SetGameFlag(0x680);
                    self->step = 1;
                }
                (*timer)++;
                break;
            case 1:
                switch (*timer) {
                    case 2700:
                        SetGameFlag(0x681);
                        break;
                    case 3150:
                        SpawnMessageTriggerVariant0(MESSAGE_DEFENSE_PLATFORM_B_KEEP_GOING);
                        break;
                    case 3600:
                        SetGameFlag(0x682);
                        SpawnMessageTriggerVariant0(MESSAGE_DEFENSE_PLATFORM_B_CANNON_REPAIRED);
                        break;
                    case 4500:
                        self->step = 2;
                        SpawnMessageTriggerVariant0(MESSAGE_DEFENSE_PLATFORM_B_PULL_THE_LEVER);
                        break;
                }
                (*timer)++;
                break;
            case 2:
                break;
        }
    }
}

/* 0x800F953C */
void DefensePlatformBSpawner_RunVariant(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_defensePlatformBSpawnerVariants, variant)(self);
}

/* 0x800F9124 */
void UpdateDefensePlatformBSpawner(SmallEntity *self)
{
    g_defensePlatformBSpawnerStates[self->state](self);
}

/* 0x800E7370 */
void EnterDefensePlatformB_Area(int mode)
{
    LoadMapRenderHeader(&g_defensePlatformBMapTileTextures, g_defensePlatformBAreaFogLevels,
                        &g_defensePlatformBAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_defensePlatformBStageBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_defensePlatformBBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_defensePlatformBAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_defensePlatformBAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareNinoIslandArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_defensePlatformBAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}

/* 0x800F9E04 */
void CountLiveModelsAndSpawnWave(SmallEntity *spawner)
{
    uint16_t *modelIndex;
    int liveCount;
    int i;
    int previous;
    int flagSet;
    Actor *actor;
    modelIndex = (uint16_t *)&spawner->position;
    liveCount = 0;
    i = 3;
    do {
        if (*modelIndex != 0) {
            if (((g_models + (*modelIndex - MODEL_FIRST_INDEX))->flags & ENTITY_ACTIVE) == 0) {
                *modelIndex = 0;
            } else {
                liveCount++;
            }
        }
        modelIndex++;
        previous = i;
        i--;
    } while (previous != 0);
    spawner->subPhase = liveCount;
    flagSet = IsGameFlagSet(0x683);
    if (flagSet == 0 && liveCount == 0) {
        SpawnMessageTriggerVariant0(MESSAGE_DEFENSE_PLATFORM_B_CONTAINERS_DESTROYED);
        SetGameFlag(0x683);
    }
    actor = g_actors + (*(signed char *)&spawner->spawn.settings.spawnSetting2 - ACTOR_FIRST_INDEX);
    if (*(signed char *)&spawner->spawn.settings.spawnSetting3 != 0 &&
        *(signed char *)&actor->spawn.settings.spawnSetting == 0) {
        actor->spawn.settings.spawnSetting = 1;
        spawner->spawn.settings.spawnSetting3 = 0;
    }
    spawner->spawn.settings.spawnSetting4 = (liveCount < 4 && *(signed char *)&actor->spawn.settings.spawnSetting == 0);
}

/* 0x800F991C */
void SpawnZimmermanWaveAndSetActorVariant(SmallEntity *spawner, void *data)
{
    SmallSpawnerData *spotIndices = (SmallSpawnerData *)&spawner->data;
    int spawned;
    int result;
    int flagSet;
    spawned = 0;
    if (spawner->phase == 0) {
        SetListedActorVariantUnlessFlag((uint8_t *)spotIndices, g_zimmermanFirstSpawn, 2);
        ENTITY_START_PHASE(spawner, 1);
    }
    if (SpawnZimmermanFromStageFlag(spawner, &g_zimmermanSpawnPlaces[spotIndices->extra.actors.actorA],
                                    &g_zimmermanTargets[spotIndices->extra.actors.actorB],
                                    g_zimmermanWaveFirstSpawn) != 0) {
        PickNextSpawnSpots(spotIndices);
        spotIndices->timer2Data.group.groupStatus = 1;
        spawned = 1;
    }
    flagSet = IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_B_BIRDBOT_SLOT_1_FREE);
    if (flagSet != 0 && (flagSet = IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_B_BIRDBOT_SLOT_2_FREE), flagSet != 0) &&
        spawned == 0) {
        result = SpawnZimmermanFromStageFlag(spawner, &g_zimmermanSpawnPlaces[spotIndices->extra.actors.actorA],
                                             &g_zimmermanTargets[spotIndices->extra.actors.actorB],
                                             g_zimmermanWaveSecondSpawn);
        if (result == 0) {
            return;
        }
        PickNextSpawnSpots(spotIndices);
        return;
    }
    result = IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_B_BIRDBOT_SLOT_3_FREE);
    if (result != 0 && (result = IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_B_BIRDBOT_SLOT_4_FREE), result != 0) &&
        (result =
             SpawnZimmermanFromStageFlag(spawner, &g_zimmermanSpawnPlaces[spotIndices->extra.actors.actorA],
                                         &g_zimmermanTargets[spotIndices->extra.actors.actorB], g_zimmermanNextSpawn),
         result != 0)) {
        PickNextSpawnSpots(spotIndices);
    }
}

/* 0x800E763C */
int DefensePlatformB_PlayBannerDialogue(StageEventState *state)
{
    switch (state->subStep) {
        case 0:
            ShowMissionBanner(84, 48, 1);
            BeginDialogueAtPosition(0, 0, 8, 0, MESSAGE_DEFENSE_PLATFORM_B_MISSION);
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

/* 0x800F9578 */
void DefensePlatformBSpawner_Variant0(SmallEntity *spawner)
{
    DefensePlatformSpawnerData *data = DEFENSE_PLATFORM_SPAWNER_DATA(spawner);
    uint32_t platformSetting;
    Actor *platform;
    Actor *actor;
    unsigned i;
    int k;
    uint32_t flagsSet;
    platform = &g_actors[data->defensePlatformB.platformIndex - ACTOR_FIRST_INDEX];
    flagsSet = 0;
    platformSetting = 0;
    i = 1;
    do {
        k = i + 1;
        actor = &g_actors[data->defensePlatformB.actorIndices[i] - ACTOR_FIRST_INDEX];
        if (IsStageFlagSet(k) == 0) {
            if ((signed char)actor->spawn.settings.spawnSetting4 != 0) {
                platformSetting |= (1 << (((signed char)actor->spawn.settings.spawnSetting4 - 1) * 4)) << i;
            }
        } else {
            flagsSet |= 1 << i;
        }
    } while (i-- > 0);
    RaiseAreaSignal(data->defensePlatformB.signalIndex, flagsSet << 9);
    if ((platform->flags & ENTITY_ACTIVE) != 0 && platform->type == 0x3d) {
        platform->spawn.settings.spawnSetting = platformSetting;
    }
}
