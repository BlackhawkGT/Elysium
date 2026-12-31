#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "camera.h"
#include "controller.h"
#include "drache_ships.h"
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
#include "hit_sphere.h"
#include "hit_spheres.h"
#include "item_ids.h"
#include "items.h"
#include "kimotoma_e_placement.h"
#include "kimotoma_e_stage.h"
#include "kimotoma_e_stage_flags.h"
#include "kimotoma_stage_loading.h"
#include "long_vector_views.h"
#include "main_disc.h"
#include "main_resource_bits.h"
#include "main_resource_update_values.h"
#include "main_resource_updates.h"
#include "map_cell_grid.h"
#include "map_piece.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_runners.h"
#include "scene_functions.h"
#include "sera.h"
#include "shop_scene_steps.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "weapon_functions.h"
#include "weapon_shot_hit_spheres.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800F85BC */
void InitializeKimotomaESpawner(SmallEntity *self)
{
    ZeroWordRange(&self->data, &self->data.words[1]);
    switch (self->variant) {
        case 0:
            if (IsGameFlagSet(FLAG_KIMOTOMA_E_SCENE_5C_SEEN) != 0) {
                RemoveSmallEntity(self);
                return;
            }
            break;
        case 1:
            self->position.x = (self->position.x & ~0x1ff) + 256;
            self->position.z = (self->position.z & ~0x1ff) + 256;
            switch (*(signed char *)&self->spawn.settings.spawnSetting) {
                case 1:
                    MarkOpenMapCell(self->position.x, self->position.z);
                    break;
                case 2:
                    KimotomaE_SpawnGroundShockwaveAndOpenCell(self);
                    RemoveSmallEntity(self);
                    return;
            }
            break;
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x800E7B0C */
void SetKimotomaEMapPieces(void)
{
    SetMapPieceState(g_mapCells[g_mapCellCountX * (59 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute, 1);
    SetMapPieceState(g_mapCells[g_mapCellCountX * (59 - g_mapCellMinZ) + (60 - g_mapCellMinX)].attribute, 1);
    SetMapPieceState(g_mapCells[g_mapCellCountX * (59 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 1);
    SetMapPieceState(g_mapCells[g_mapCellCountX * (62 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute, 1);
    SetMapPieceState(g_mapCells[g_mapCellCountX * (62 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 1);
    SetMapPieceState(g_mapCells[g_mapCellCountX * (66 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute, 1);
    SetMapPieceState(g_mapCells[g_mapCellCountX * (66 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 1);
}

/* 0x800E733C */
void SetupKimotomaE(void)
{
    int mode;
    g_actorTypes = g_kimotomaEActorTypes;
    g_modelTypes = g_kimotomaEModelTypes;
    g_objectTypes = g_kimotomaEObjectTypes;
    g_unitTypes = g_kimotomaEUnitTypes;
    g_smallTypes = g_kimotomaESmallTypes;
    g_stageSpawnTriggers = g_kimotomaESpawnTriggers;
    g_stageSpawnGroups = g_kimotomaESpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(5);
    g_stageWalkRoutes = g_kimotomaEWalkRoutes;
    g_stageEventScenes = g_kimotomaEEventScenes;
    g_stageEventScene08 = RunShopScene;
    g_stageVoiceClips = g_kimotomaEVoiceClips;
    g_stageVoiceClipsHigh = g_kimotomaEVoiceClipsHigh;
    SetupStageAudio(MUSIC_NONE, 0);
    if (g_currentArea == 0)
        mode = IsGameFlagSet(FLAG_KIMOTOMA_E_AREA0_ENEMIES_DEFEATED) == 0 ? 1 : 2;
    else
        mode = 0;
    SetStageAudioParameters(MUSIC_KIMOTOMA_CRISIS, 0xFE, 2, mode);
    g_minimapDrawer = DrawMinimapOutdoor;
    g_stageMapDrawer = DrawMapSaulKadaIsland;
}

/* 0x800E749C */
void EnterKimotomaE_Area(int mode)
{
    LoadMapRenderHeader(&g_kimotomaEMapTileTextures, g_kimotomaEFogLevels,
                        &g_kimotomaEAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_kimotomaEBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_kimotomaEBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_kimotomaEAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_kimotomaEAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareKimotomaArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_kimotomaEAreaDoors[g_gameplayState.location.bytes.area];
    if (g_gameplayState.location.bytes.area == 0)
        SelectSpecialWeaponMode(1);
    else
        SelectSpecialWeaponMode(0);
}

/* 0x800E7A88 */
void SetMapCellType9IfEmpty(short x, short z)
{
    uint16_t *mapCell;
    mapCell = (uint16_t *)GetMapCellAtXZ(x, z);
    if (mapCell != 0 && (*(short *)mapCell & 0xc000) == 0xc000 && (*mapCell & 0x1f) == 0) {
        SetMapCellAttributes(x + 0x8000 >> 9, z + 0x8000 >> 9, 9, 0xffffffff);
    }
}

/* 0x800E7D34 */
void KimotomaE_MarkCellsForSetFlags(void)
{
    int i;
    int previousCount;
    int cellMask;
    GroupSpawn *group;
    uint16_t *flag;
    flag = g_kimotomaEGroupFlags;
    i = 10;
    group = g_stageSpawnGroups[2];
    cellMask = ~0x1ff;
    do {
        if (IsGameFlagSet(*flag) != 0) {
            SetMapCellType9IfEmpty((group->x & cellMask) + 0x100, (group->z & cellMask) + 0x100);
        }
        flag += 2;
        group++;
        previousCount = i;
        i--;
    } while (previousCount != 0);
}

/* 0x800F8A58 */
void KimotomaE_SpawnGroundShockwaveAndOpenCell(SmallEntity *entity)
{
    short x = (entity->position.x & ~0x1FF) + 256, z = (entity->position.z & ~0x1FF) + 256;
    Model *model = CreateStageModel();
    if (model) {
        SceneObject *object;
        model->flags = ENTITY_ACTIVE;
        model->type = 0x11;
        model->variant = 0;
        model->spawnFlags |= 6;
        model->position.components.x.parts.units = entity->position.x;
        model->position.components.y.parts.units = entity->position.y;
        model->position.components.z.parts.units = entity->position.z;
        model->spawn.values.spawnValue = 0x100;
        *(signed char *)&model->spawn.settings.spawnSetting3 = -0x80;
        model->spawn.settings.spawnSetting4 = 8;
        object = CreateStageObject();
        if (object) {
            object->flags = ENTITY_ACTIVE;
            object->type = 3;
            object->variant = 8;
            object->spawn.settings.spawnSetting = 1;
            object->spawn.settings.spawnSetting2 = 0;
            object->spawnFlags |= 2;
            object->position = model->position;
        }
        MarkOpenMapCell(x, z);
    }
}

/* 0x800E7DDC */
void UpdateKimotomaE_Area1(StageEventState *state)
{
    int flagSet;
    switch (state->step) {
        case 0:
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            SpawnStageEntities(g_kimotomaEArea1Crowd, 6);
            SetGameFlag(0x5ce);
            flagSet = IsGameFlagSet(0x59e);
            if (flagSet == 0) {
                SpawnStageEntities(g_kimotomaEArea1Crowd + 6, 1);
                SpawnStageEntities(g_kimotomaEArea1Crowd + 7, 2);
            }
            FadeAudioChannelsToLevel(4, 546, 0, 0);
            state->step++;
            /* fall through */
        case 1:
            flagSet = IsGameFlagSet(ITEM_FLAG_BASE + ITEM_RED_BONNE_KEY);
            if (flagSet != 0) {
                SetGameFlag(0x59e);
                SetGameFlag(0x5d0);
                SetGameFlag(0x5d1);
            }
            break;
    }
    flagSet = IsGameFlagSet(FLAG_SHOP_REQUESTED);
    if (flagSet != 0) {
        SetupEventScene(EVENT_SCENE_SHOP);
    }
}

/* 0x800E76B4 */
void UpdateKimotomaE_Area0(StageEventState *state)
{
    Player *player = &g_player;
    int flagSet;
    int isStageFlagSet;
    int result;
    unsigned count;
    uint16_t *flagPair;
    int distance;
    EntityPosition spot;
    switch (state->step) {
        case 0:
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            SpawnStageEntities(&g_kimotomaEArea0Spawns.messageTrigger, 1);
            SpawnStageEntities(&g_kimotomaEArea0Spawns.spawner, 1);
            flagPair = g_kimotomaEDefeatFlags;
            count = 17;
            do {
                flagSet = IsGameFlagSet(flagPair[1]);
                if (flagSet != 0) {
                    SetStageFlag(*flagPair);
                }
                flagPair += 2;
            } while (count-- > 0);
            KimotomaE_MarkCellsForSetFlags();
            SpawnCountingGroup(0);
            if (IsGameFlagSet(FLAG_KIMOTOMA_E_SCENE_5C_SEEN) == 0) {
                SpawnTriggerGroup(1);
            } else {
                SpawnTriggerGroup(2);
            }
            result = IsGameFlagSet(FLAG_KIMOTOMA_E_AREA0_ENEMIES_DEFEATED);
            if (result == 0) {
                RestoreAudioChannelLevels(4, 546, 0);
            }
            result = IsGameFlagSet(FLAG_KIMOTOMA_E_SCENE_5C_SEEN);
            if (result != 0) {
                SetKimotomaEMapPieces();
            } else {
                result = IsGameFlagSet(0x5a0);
                if (result == 0) {
                    result = IsGameFlagSet(0x5a8);
                    if (result == 0) {
                        SpawnStageEntities(g_kimotomaEArea0Spawns.truckEntities, 1);
                        SpawnStageEntities(&g_kimotomaEArea0Spawns.truckMessageTrigger, 1);
                    } else {
                        SpawnStageEntities(g_kimotomaEArea0Spawns.truckEntities, 2);
                    }
                }
            }
            result = IsGameFlagSet(FLAG_KIMOTOMA_E_AREA0_TALK_DONE);
            if (result != 0) {
                state->step = 2;
                break;
            }
            SetGameFlag(FLAG_KIMOTOMA_E_AREA0_TALK_DONE);
            state->step++;
            break;
        case 1:
            result = Kimotoma_PlayDialogue(state);
            if (result != 0) {
                state->step++;
            }
            break;
        case 2:
            result = IsStageFlagSet(STAGE_FLAG_KIMOTOMA_E_LEOPORDO_1_DESTROYED);
            flagSet = IsStageFlagSet(STAGE_FLAG_KIMOTOMA_E_LEOPORDO_2_DESTROYED);
            isStageFlagSet = IsStageFlagSet(STAGE_FLAG_KIMOTOMA_E_LEOPORDO_3_DESTROYED);
            if (result != 0) {
                SetGameFlag(0x5a0);
                SetGameFlag(0x5ce);
                break;
            }
            if ((flagSet != 0) || (isStageFlagSet != 0)) {
                SetGameFlag(0x5ce);
            }
            result = IsGameFlagSet(0x5a8);
            if (result == 0 || IsGameFlagSet(0x5a0) != 0 || IsGameFlagSet(FLAG_KIMOTOMA_E_SCENE_5C_SEEN) != 0 ||
                player->position.components.x.value <= 0)
                break;
            spot.x.value = 0x6200000;
            spot.y.value = 0;
            spot.z.value = 0xa000000;
            distance = GetDistanceXZ(&player->position.coordinates, &spot);
            if (distance > 1024)
                break;
            CopyKimotomaEStageFlags();
            SetGameFlag(FLAG_KIMOTOMA_E_SCENE_5C_SEEN);
            SetGameFlag(0x5ce);
            SetGameFlag(0x5cf);
            StartEventScene(EVENT_SCENE_SAUL_KADA_5C);
            state->step++;
            break;
        case 3:
            flagPair = &g_kimotomaEClearedFlags;
            count = 10;
            do {
                SetStageFlag(*flagPair);
                SetGameFlag(flagPair[1]);
                flagPair += 2;
            } while (count-- > 0);
            KimotomaE_MarkCellsForSetFlags();
            SpawnCountingGroup(0);
            SpawnCountingGroup(2);
            SetKimotomaEMapPieces();
            state->step++;
            break;
    }
    result = IsGameFlagSet(FLAG_KIMOTOMA_E_AREA0_ENEMIES_DEFEATED);
    if (result == 0 && GetCountingGroupAlive() == 0) {
        SetGameFlag(FLAG_KIMOTOMA_E_AREA0_ENEMIES_DEFEATED);
        FadeAudioChannelsToLevel(4, 273, 0, 0);
    }
    result = IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED);
    if (result != 0) {
        CopyKimotomaEStageFlags();
    }
}

/* 0x800F8764 */
void KimotomaE_SpawnGlowWallAt(int16_t *position, unsigned value)
{
    Model *model = CreateStageModel();
    if (model) {
        model->flags = ENTITY_ACTIVE;
        model->type = 0x1c;
        model->subtype = 0;
        model->variant = 0;
        model->spawnFlags |= SPAWN_LATE_UPDATE;
        model->position.components.x.parts.units = position[0];
        model->position.components.y.parts.units = position[1];
        model->position.components.z.parts.units = position[2];
        model->rotation.heading = ANGLE_270;
        model->spawn.values.spawnValue = value;
    }
}

/* 0x800F86CC */
void KimotomaE_RunSpawnerKind_SpawnGlowWallsInTurn(SmallEntity *spawner)
{
    int16_t *timer = &SMALL_SPAWNER_DATA(spawner)->extra.shortTimer;
    if (!spawner->step) {
        ++spawner->step;
        *timer = 120;
    }
    switch (*timer) {
        case 120:
            KimotomaE_SpawnGlowWallAt(g_kimotomaEGlowWallFirstSpot, 30);
            break;
        case 60:
            KimotomaE_SpawnGlowWallAt(g_kimotomaEGlowWallSecondSpot, 30);
            break;
    }
    --*timer;
    if (!*timer)
        spawner->step = 0;
}

/* 0x800F87EC */
void KimotomaE_RunSpawnerKind_OpenCellWhenSteppedOnOrHit(SmallEntity *spawner)
{
    uint16_t spawnX;
    Model *model;
    int cellZ;
    int cellX;
    int playerCellX;
    int playerCellZ;
    HitSphere *hitSphere;
    uint32_t id;
    uint32_t remaining;
    uint32_t previousCount;
    Player *player = &g_player;
    playerCellX = player->position.components.x.parts.units >> 9;
    playerCellZ = player->position.components.z.parts.units >> 9;
    cellX = spawner->position.x >> 9;
    cellZ = spawner->position.z >> 9;
    if (KIMOTOMA_E_CELL_SPAWNER_DATA(spawner)->modelSpawned == 0) {
        if (playerCellX - cellX + 1U <= 2 && playerCellZ - cellZ + 1U <= 2 &&
            (model = CreateStageModel(), model != 0)) {
            model->flags = ENTITY_ACTIVE;
            model->type = 0xf;
            model->variant = 0;
            model->spawnFlags |= 2;
            spawnX = spawner->position.x;
            model->position.components.x.parts.units = spawnX;
            model->position.components.y.parts.units = 0;
            model->position.components.z.parts.units = spawner->position.z;
            model->spawn.owner = (EntityBody *)spawner;
            KIMOTOMA_E_CELL_SPAWNER_DATA(spawner)->modelSpawned = 1;
        }
    } else if (playerCellX - cellX + 1U > 2 || playerCellZ - cellZ + 1U > 2) {
        KIMOTOMA_E_CELL_SPAWNER_DATA(spawner)->modelSpawned = 0;
    }
    if (playerCellX == cellX && playerCellZ == cellZ && *(signed char *)&player->airborne == 0 &&
        player->position.components.y.parts.units > spawner->position.y - 16) {
        KimotomaE_SpawnGroundShockwaveAndOpenCell(spawner);
        RemoveSmallEntity(spawner);
        return;
    }
    remaining = g_hitSphereCount;
    hitSphere = g_hitSpheres;
    for (;;) {
        previousCount = remaining;
        remaining--;
        if (previousCount == 0)
            break;
        id = hitSphere->id;
        if ((id & HIT_CLASS_MASK) == HIT_CLASS_ENEMY ||
            ((id & HIT_CLASS_MASK) == HIT_CLASS_PLAYER_ATTACK && (hitSphere->attack & HIT_HEAVY) != 0)) {
            int hitX = hitSphere->x >> 9;
            int hitZ = hitSphere->z >> 9;
            int hitY = hitSphere->y;
            if (hitX == cellX && hitZ == cellZ && hitY + (hitSphere->shape & 0x1ff) * 4 >= spawner->position.y) {
                HitRecord *hit;
                KimotomaE_SpawnGroundShockwaveAndOpenCell(spawner);
                /* The sphere ID's low 19 bits hold the word address of its HitRecord. */
                hit = (HitRecord *)((uintptr_t)HitRecordAt(id & 0x7ffff));
                hit->flags |= HIT_BODY;
                RemoveSmallEntity(spawner);
                return;
            }
        }
        hitSphere++;
    }
}

extern SmallEntityFunc g_kimotomaESpawnerStates[];

/* 0x800F8580 */
void UpdateKimotomaESpawner(SmallEntity *self)
{
    g_kimotomaESpawnerStates[self->state](self);
}

extern SmallEntityFunc g_kimotomaESpawnerVariants[];

/* 0x800F8690 */
void KimotomaE_RunSpawnerKind(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_kimotomaESpawnerVariants, variant)(self);
}

/* 0x800E7A28 */
void CopyKimotomaEStageFlags(void)
{
    uint16_t *flagPair;
    uint32_t remaining;
    flagPair = g_kimotomaEDefeatFlags;
    remaining = 17;
    do {
        if (IsStageFlagSet(flagPair[0]) != 0) {
            SetGameFlag(flagPair[1]);
        }
        flagPair += 2;
    } while (remaining-- > 0);
}
