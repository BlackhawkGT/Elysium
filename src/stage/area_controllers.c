#include "frame_counter.h"
#include "angles.h"
#include "area_marker_lists.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "bal_kacche_spawn_lists.h"
#include "bal_kacche_trigger.h"
#include "callbacks.h"
#include "camera.h"
#include "collision_cell_tests.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "encounters.h"
#include "entity.h"
#include "entity_allocation_views.h"
#include "entity_allocators.h"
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
#include "kito_village_state.h"
#include "listed_actor_spawn.h"
#include "main_functions.h"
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
#include "race_state.h"
#include "random.h"
#include "saul_kada_group_triggers.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "shop_tables.h"
#include "stage_controller_tables.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_spawner_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "units.h"
#include "wave_fight_controller.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_map.h"
#include "world_units.h"
#include "hit_spheres.h"
#include "small_stage_work.h"
#include "map_cell_surface_point.h"
#include "hover_gustaff.h"
#include "drill_bon.h"
#include "main_resource_bits.h"
#include "main_tables.h"

/* 0x800F6D50 */
void SpawnSaulKadaWojigaironAt(short *spot)
{
    short component;
    Actor *actor;
    actor = CreateActor();
    if (actor != 0) {
        actor->flags = 1;
        actor->type = 0x45;
        actor->subtype = 2;
        actor->spawnFlags |= 2;
        component = *spot;
        actor->previousPosition.x.value = component * 65536;
        actor->position.components.x.value = component * 65536;
        component = spot[1];
        actor->previousPosition.y.value = component * 65536;
        actor->position.components.y.value = component * 65536;
        component = spot[2];
        actor->previousPosition.z.value = component * 65536;
        actor->position.components.z.value = component * 65536;
        actor->variant = 1;
        actor->previousRotation.pitch = 0;
        actor->rotation.pitch = 0;
        actor->previousRotation.roll = 0;
        actor->rotation.roll = 0;
        component = spot[3];
        actor->previousRotation.heading = component;
        actor->rotation.heading = component;
    }
}

/* 0x800FA52C */
signed char MatchListedMapPieceSide(SmallEntity *entity, MapPiece *piece)
{
    uint8_t *pieces;
    signed char count;
    signed char i;
    char def;
    pieces = g_lavaSmokeMapPieceLists[(signed char)entity->spawn.settings.spawnSetting];
    count = (signed char)*pieces++;
    for (i = 0; i < count; i++) {
        if (piece->def == *pieces) {
            def = *pieces;
            if (def == 0x40) {
                return 1;
            }
            if (def == 0x41) {
                return 2;
            }
            if (def == 0x42)
                return 3;
            return 0;
        }
        pieces++;
    }
    return -1;
}

signed char MatchListedMapPieceSide_SaulKadaRuinsB(SmallEntity *entity, MapPiece *piece)
{
    uint8_t *pieces;
    signed char count;
    signed char i;
    char def;
    pieces = g_saulKadaRuinsBLavaSmokeMapPieceLists[(signed char)entity->spawn.settings.spawnSetting];
    count = (signed char)*pieces++;
    for (i = 0; i < count; i++) {
        if (piece->def == *pieces) {
            def = *pieces;
            if (def == 0x40) {
                return 1;
            }
            if (def == 0x41) {
                return 2;
            }
            if (def == 0x42)
                return 3;
            return 0;
        }
        pieces++;
    }
    return -1;
}

/* 0x800F3230 */
signed char MatchListedMapPieceSide_SaulKadaRuins(void *unused, MapPiece *piece)
{
    uint8_t *pieces;
    signed char count;
    signed char i;
    char def;
    /* This stage uses the first list directly. */
    pieces = g_lavaSmokeMapPieces1;
    count = (signed char)*pieces++;
    for (i = 0; i < count; i++) {
        if (piece->def == *pieces) {
            def = *pieces;
            if (def == 0x40) {
                return 1;
            }
            if (def == 0x41) {
                return 2;
            }
            if (def == 0x42)
                return 3;
            return 0;
        }
        pieces++;
    }
    return -1;
}

/* 0x800FA930 */
void UpdateLockedDoorPaletteFades(SmallEntity *self)
{
    unsigned int i;
    Unit *unit;
    uint8_t *unitHandles;
    unitHandles = (uint8_t *)self + offsetof(SmallEntity, position);
    if (self->state == 0) {
        i = 15;
        do {
            unitHandles[i] = 0;
        } while (i-- > 0);
        self->state++;
    }
    i = 15;
    do {
        if (IsGameFlagSet(i + FLAG_ALL_DOORS_LOCKED) != 0) {
            if (unitHandles[i] == 0) {
                unit = CreateCommonUnit();
                if (unit != 0) {
                    unit->flags = 1;
                    unit->type = 2;
                    unit->variant = 1;
                    unit->spawn.settings.spawnSetting = self->spawn.settings.spawnSetting + (char)i;
                    unit->spawn.settings.spawnSetting2 = (char)i;
                    unitHandles[i] = unit->index;
                }
            }
        } else if (unitHandles[i] != 0) {
            ((EntityHeader *)GetEntityByHandle(unitHandles[i]))->state = 2;
            unitHandles[i] = 0;
        }
    } while (i-- > 0);
}

/* 0x800FA4EC */
void WatchLinkedEntityCollision(SmallEntity *watcher)
{
    SmallEntityWatch *watch = &watcher->data.watch;
    EntityBody *entity;
    EntityBody *found;
    entity = watch->entity;
    if (watcher->state == 0) {
        found = GetEntityByHandle(*(signed char *)&watcher->spawn.settings.spawnSetting);
        watch->entity = found;
        watch->spawnFlag = watcher->spawn.settings.spawnSetting3 & 8;
        watcher->state++;
        entity = found;
    }
    if ((entity->flags & 1) != 0 && entity->type == *(signed char *)&watcher->spawn.settings.spawnSetting2 &&
        (entity->spawnFlags & 8) == watch->spawnFlag) {
        if ((signed char)entity->onEntity != 0)
            MoveRiderWithPlatform(entity, entity->groundEntity);
    } else {
        RemoveSmallEntity(watcher);
    }
}

/* 0x800EE2E0 */
int SpawnActorFromSpawnList(void *settings, void *placement)
{
    Actor *actor;
    actor = CreateActor();
    if (actor != 0) {
        CopySpawnSettings(actor, settings);
        PlaceSpawnedEntity(actor, placement, 0);
        return actor->index;
    }
    return 0;
}

typedef struct SaulKadaRuinsLavaSmokeData {
    int16_t timer;
} SaulKadaRuinsLavaSmokeData;
#define SAUL_KADA_RUINS_LAVA_SMOKE_DATA(e) ((SaulKadaRuinsLavaSmokeData *)&(e)->data)

/* 0x800F7A5C */
void SaulKadaRuinsLavaSmoke_Init(SmallEntity *self)
{
    self->state++;
    SAUL_KADA_RUINS_LAVA_SMOKE_DATA(self)->timer = 60;
}

/* 0x80100E50 */
uint8_t *SpawnListedActorUnlessFlag(FlaggedEntitySpawn *spawn)
{
    int isStageFlagSet;
    Actor *actor;
    isStageFlagSet = IsStageFlagSet(spawn->stageFlag);
    if (isStageFlagSet == 0) {
        actor = CreateActor();
        if (actor != 0) {
            actor->flags = spawn->flags;
            actor->spawnFlags |= 2;
            *(uint32_t *)&actor->type = *(uint32_t *)&spawn->type;
            actor->spawn.spawnSettings = *(uint32_t *)&spawn->settings;
            actor->position.components.x.value = (uint32_t)(int32_t)spawn->x << 16;
            actor->position.components.y.value = (uint32_t)(int32_t)spawn->y << 16;
            actor->position.components.z.value = (uint32_t)(int32_t)spawn->z << 16;
            actor->rotation.heading = spawn->heading;
            TrackCountingSpawn(actor, spawn->stageFlag);
        }
        return (uint8_t *)actor;
    }
    return (uint8_t *)-1;
}

/* 0x80100A70 */
void BalKaccheAreaTrigger_Init(SmallEntity *self)
{
    uint8_t areaSignal;
    BalKaccheTriggerData *data = BAL_KACCHE_TRIGGER(self);
    uint8_t *actor;
    signed char i;
    FlaggedEntitySpawn *spawn;
    i = 0;
    data->areaSignal = 0xff;
    spawn = g_balKaccheAreaTriggerSpawnLists[self->variant];
    if (0 < *(signed char *)&self->spawn.settings.spawnSetting) {
        do {
            actor = SpawnListedActorUnlessFlag(spawn);
            data->children[i] = actor;
            if (actor != (uint8_t *)-1 && data->areaSignal == 0xff) {
                areaSignal = FindAreaSignalForEntity(actor, 1);
                data->areaSignal = areaSignal;
            }
            spawn++;
            i++;
        } while (i < *(signed char *)&self->spawn.settings.spawnSetting);
    }
    self->step = 0;
    self->state++;
    data->activeChild = 0xff;
}

/* 0x8005283C */
void DrillBonBattleSetup_SetupWaveFight(SmallEntity *self)
{
    Actor *entityActor;
    Model *entityModel;
    SmallEntity *entitySmallEntity;
    signed char liveCount;
    signed char i;
    signed char spot;
    uint32_t aliveActors;
    uint32_t seed;
    WaveFightControllerData *data = WAVE_FIGHT_DATA(self);
    liveCount = 0;
    data->voiceTimer = 60;
    entitySmallEntity = CreateSmallEntity();
    if (entitySmallEntity != 0) {
        entitySmallEntity->flags = 1;
        entitySmallEntity->type = 0x16;
        entitySmallEntity->subtype = 0;
        entitySmallEntity->variant = 4;
        entitySmallEntity->statsRow = 0;
        entitySmallEntity->spawn.settings.spawnSetting = 1;
    }
    entityModel = CreateStageModel();
    if (entityModel != 0) {
        entityModel->flags = 1;
        entityModel->spawnFlags |= 2;
        entityModel->type = 0x3b;
        entityModel->subtype = 0;
        entityModel->variant = 0;
        entityModel->statsRow = 0;
        entityModel->rotation.roll = 0;
        entityModel->rotation.pitch = 0;
        entityModel->rotation.heading = ANGLE_180;
        entityModel->position.components.x.value = -0x4000000;
        entityModel->position.components.y.value = -0x1000000;
        entityModel->position.components.z.value = -0x6000000;
        data->target = entityModel;
    }
    ShowTopLifeGauge((EntityBody *)entityModel, 1, 1, 0x2222aa);
    entityActor = CreateActor();
    if (entityActor != 0) {
        entityActor->flags = 1;
        entityActor->spawnFlags |= 2;
        entityActor->type = 0x48;
        entityActor->subtype = 1;
        entityActor->variant = 0;
        entityActor->statsRow = 0;
        entityActor->rotation.roll = 0;
        entityActor->rotation.pitch = 0;
        entityActor->rotation.heading = ANGLE_180;
        entityActor->position.components.x.value = -0x2000000;
        entityActor->position.components.y.value = -0x2000000;
        entityActor->position.components.z.value = 0;
        data->drillBon = entityActor;
    }
    entityActor = CreateActor();
    if (entityActor != 0) {
        entityActor->flags = 1;
        entityActor->spawnFlags |= 2;
        entityActor->type = 0x51;
        entityActor->subtype = 1;
        entityActor->variant = 0;
        entityActor->statsRow = 0;
        entityActor->rotation.roll = 0;
        entityActor->rotation.pitch = 0;
        entityActor->rotation.heading = ANGLE_180;
        entityActor->position.components.x.value = -0x4000000;
        entityActor->position.components.y.value = -0x2000000;
        entityActor->position.components.z.value = 0x2800000;
        data->hoverGustaff = entityActor;
    }
    aliveActors = g_actorLiveMask;
    for (i = 0; i < 32; i++) {
        if ((aliveActors & (1U << i)) != 0) {
            liveCount++;
        }
    }
    if (liveCount < 6) {
        for (i = 0; i < 6 - liveCount; i++) {
            seed = g_randomSeed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
            spot = (seed & 3) << 1;
            entityActor = CreateActor();
            if (entityActor != 0) {
                entityActor->flags = 1;
                entityActor->spawnFlags |= 2;
                entityActor->type = 0x64;
                entityActor->subtype = 0;
                entityActor->variant = 2;
                entityActor->statsRow = 0;
                entityActor->rotation.roll = 0;
                entityActor->rotation.pitch = 0;
                entityActor->rotation.heading = ANGLE_180;
                entityActor->position.components.x.value = (uint32_t)(int32_t)g_waveFightSpawnSpots[spot] << 16;
                entityActor->position.components.y.value = -0x3000000;
                entityActor->position.components.z.value = (uint32_t)(int32_t)g_waveFightSpawnSpots[spot + 1] << 16;
                entityActor->spawn.spawnSettings = 0;
            }
        }
    }
    data->drillBon->spawn.owner = (EntityBody *)data->hoverGustaff;
    data->hoverGustaff->spawn.owner = (EntityBody *)data->drillBon;
    self->state = 1;
    self->step = 0;
}

/* 0x80052B70 */
void KeepSixActorsSpawned(SmallEntity *spawner)
{
    signed char liveCount;
    signed char spot;
    uint32_t aliveActors;
    signed char i;
    Actor *koni;
    int life;
    Actor *hoverGustaff;
    DrillBonData *drillData;
    HoverGustaffData *hoverData;
    /* Frames the player may go without attacking before the voice hint plays. */
    int voiceDelay = 1800;

    WaveFightControllerData *data = WAVE_FIGHT_DATA(spawner);
    liveCount = 0;
    if (data->target->life > 0) {
        aliveActors = g_actorLiveMask;
        for (i = 0; i < 32; i++) {
            if (aliveActors & (1U << i)) {
                liveCount++;
            }
        }
        if (liveCount < 6) {
            for (i = 0; i < 6 - liveCount; i++) {
                spot = NEXT_RANDOM2() & 3;
                spot <<= 1;
                koni = CreateActor();
                if (koni != 0) {
                    koni->flags = 1;
                    koni->type = 0x64;
                    koni->spawnFlags |= 2;
                    koni->subtype = 0;
                    koni->variant = 2;
                    koni->statsRow = 0;
                    koni->rotation.roll = 0;
                    koni->rotation.pitch = 0;
                    koni->rotation.heading = ANGLE_180;
                    koni->position.components.x.value = g_keptActorSpawnSpots[spot] << 16;
                    koni->position.components.y.value = -0x3000000;
                    koni->position.components.z.value = g_keptActorSpawnSpots[spot + 1] << 16;
                    koni->spawn.spawnSettings = 0;
                }
            }
        }
        life = data->drillBon->life;
        if (life < 0 || (hoverGustaff = data->hoverGustaff)->life < 0) {
            if (IsGameFlagSet(FLAG_WAVE_FIGHT_MACHINE_DOWN) == 0) {
                if (data->hoverGustaff->life < 0) {
                    if (IsCurrentStreamStopped() != 0) {
                        PlayVoiceClip(0x803a);
                        SetGameFlag(FLAG_WAVE_FIGHT_MACHINE_DOWN);
                    }
                } else {
                    PlaySoundPanned(0x230, 0, 0);
                    SetGameFlag(FLAG_WAVE_FIGHT_MACHINE_DOWN);
                }
            } else if (GetMessageBoxStatus(2) == 0) {
                drillData = DRILL_BON_DATA(data->drillBon);
                drillData->heightData.target.flyFlags |= DRILL_BON_CHASES_PLAYER;
                hoverData = HOVER_GUSTAFF_DATA(data->hoverGustaff);
                hoverData->statusData.bytes.statusLow |= HOVER_GUSTAFF_CHASES_PLAYER;
            }
        } else if ((life < (short)data->drillBon->maxLife / 2 ||
                    hoverGustaff->life < (short)hoverGustaff->maxLife / 2) &&
                   IsGameFlagSet(FLAG_WAVE_FIGHT_MACHINE_AT_HALF_LIFE) == 0 && GetMessageBoxStatus(2) == 0) {
            SetGameFlag(FLAG_WAVE_FIGHT_MACHINE_AT_HALF_LIFE);
        }
        if (((g_player.weaponFireFlags | g_player.carryFlags) & 0xc0) != 0) {
            data->voiceTimer = 0;
            data->voiceFlags &= ~WAVE_FIGHT_IDLE_LINE_PLAYED;
            if (data->drillBon->life >= 0) {
                drillData = DRILL_BON_DATA(data->drillBon);
                drillData->heightData.target.flyFlags &= ~DRILL_BON_CHASES_PLAYER;
            }
            if (data->hoverGustaff->life >= 0) {
                hoverData = HOVER_GUSTAFF_DATA(data->hoverGustaff);
                hoverData->statusData.bytes.statusLow &= ~HOVER_GUSTAFF_CHASES_PLAYER;
            }
        } else if (data->voiceTimer > voiceDelay) {
            if (spawner->step == 0) {
                if (GetMessageBoxStatus(2) == 0 && IsCurrentStreamStopped() != 0) {
                    if (data->voiceFlags & WAVE_FIGHT_IDLE_LINE_PLAYED) {
                        PlayVoiceClip(0x8038);
                    } else {
                        PlayVoiceClip(0x8037);
                    }
                    data->voiceFlags |= WAVE_FIGHT_IDLE_LINE_PLAYED;
                    spawner->step++;
                }
            } else if (GetMessageBoxStatus(2) == 0) {
                drillData = DRILL_BON_DATA(data->drillBon);
                drillData->heightData.target.flyFlags |= DRILL_BON_CHASES_PLAYER;
                hoverData = HOVER_GUSTAFF_DATA(data->hoverGustaff);
                hoverData->statusData.bytes.statusLow |= HOVER_GUSTAFF_CHASES_PLAYER;
                data->voiceTimer = 0;
                spawner->step = 0;
            }
        } else {
            data->voiceTimer++;
        }
    } else if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED) == 0) {
        SetGameFlag(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON);
        spawner->state = 2;
    }
}

/* 0x800FA4C4 */
void UpdateGunTurretDamageSmoke(SmallEntity *self)
{
    short *step = self->data.halves;
    Model *createdModel;
    Unit *createdUnit;
    int frameCount;
    if (self->state == 0) {
        frameCount = self->spawn.values.spawnValue;
        step[0] = (step[0] - self->position.x) / frameCount;
        step[1] = (step[1] - self->position.y) / frameCount;
        step[2] = (step[2] - self->position.z) / frameCount;
        self->state = 1;
    }
    createdUnit = CreateCommonUnit();
    if (createdUnit != 0) {
        createdUnit->flags = 3;
        createdUnit->type = 0;
        createdUnit->spawnFlags |= 2;
        createdUnit->variant = 8;
        createdUnit->position.x = (uint32_t)(int32_t)self->position.x << g_mapScaleShift;
        createdUnit->position.y = (uint32_t)(int32_t)self->position.y << g_mapScaleShift;
        createdUnit->position.z = (uint32_t)(int32_t)self->position.z << g_mapScaleShift;
        createdUnit->spawn.values.spawnValue = 0x80;
    }
    self->position.x += step[0];
    self->position.y += step[1];
    self->position.z += step[2];
    self->spawn.values.spawnValue--;
    if (self->spawn.values.spawnValue == 0) {
        if (self->spawn.values.spawnValue2 != -1) {
            createdModel = CreateCommonModel();
            if (createdModel != 0) {
                createdModel->flags = 1;
                createdModel->type = 7;
                createdModel->subtype = 0;
                createdModel->variant = 0;
                createdModel->spawnFlags |= 2;
                createdModel->position.components.x.parts.units = self->position.x;
                createdModel->position.components.y.parts.units = self->position.y;
                createdModel->position.components.z.parts.units = self->position.z;
                createdModel->spawn.values.spawnValue = 0xc0;
                createdModel->spawn.values.spawnValue2 = 4;
            }
            SetGameFlag((uint32_t) * (uint16_t *)&self->spawn.values.spawnValue2);
        }
        RemoveSmallEntity(self);
    }
}

/* 0x800F7210 */
void UpdateDefenseAreaLineTrigger(SmallEntity *self)
{
    uint16_t *data = (uint16_t *)self->data.halves;
    Model *model;
    int i;
    int alongHeading;
    uint32_t heading;
    ShortVector playerPoint;
    switch (self->state) {
        case 0:
            alongHeading = -3200;
            self->state++;
            data[0] = self->variant * 256 + 1024;
            for (i = 0; i < 6; i++) {
                model = CreateStageModel();
                if (model == 0)
                    break;
                model->flags = 1;
                model->type = 0x56;
                model->variant = 2;
                model->position.components.x.parts.units = self->position.x;
                model->position.components.y.parts.units = self->position.y;
                model->position.components.z.parts.units = self->position.z;
                model->rotation.pitch = ANGLE_270;
                model->rotation.heading = 0;
                model->rotation.roll = 0;
                MovePositionAtHeading(&model->position.coordinates, (uint32_t)data[0], 0, 0, alongHeading);
                alongHeading += 1280;
            }
            break;
        case 1:
            break;
        default:
            return;
    }
    playerPoint.x = g_playerEntity.position.components.x.parts.units;
    playerPoint.y = g_playerEntity.position.components.y.parts.units;
    playerPoint.z = g_playerEntity.position.components.z.parts.units;
    heading = GetHeadingToShort(&playerPoint.x, &self->position.x);
    i = ShortestAngleDelta12(heading, data[0]);
    if (GetDistanceXZShort(&playerPoint.x, &self->position.x) < 512 && ((i ^ data[1]) & 0x800) != 0) {
        ClearGameFlag(FLAG_LOW_GRAVITY);
        ClearGameFlag(FLAG_STANDARD_GRAVITY);
        SetGameFlag(FLAG_HIGH_GRAVITY);
        PlaySound(0x2bf);
    }
    data[1] = (short)i;
}

/* 0x800FA16C */
void SaulKadaRuinsLavaSmoke_SpawnAroundPlayer(SmallEntity *self)
{
    ResidualVector spot;
    EntityPosition floorPoint;
    MapCell *cell;
    Model *model;
    signed char side;
    uint16_t angle;
    int cellKind;
    MapPiece *piece;
    SaulKadaRuinsLavaSmokeData *data = SAUL_KADA_RUINS_LAVA_SMOKE_DATA(self);

    if (CheckPlayerFellBelowHeight(&g_player, g_saulKadaRuinsLavaSmokeFallHeights[self->variant]) != 0 &&
        (g_frameCounter & 7) == 0) {
        SpawnFlameTrail((EntityBody *)&g_player, 0, &spot.x);
    }
    if (data->timer == 0) {
        data->timer = (NEXT_RANDOM2() & 0x3f) + 40;
        angle = g_cameraState.rotation.angles.yaw + g_saulKadaRuinsLavaSmokeSpawnHeadings[NEXT_RANDOM2() & 3];
        spot = MakeHeadingVectorXZ(angle & ANGLE_MASK, g_saulKadaRuinsLavaSmokeSpawnDistances[NEXT_RANDOM2() & 3]);
        spot.y = g_player.position.components.y.parts.units;
        spot.x = g_player.position.components.x.parts.units + spot.x;
        spot.z = g_player.position.components.z.parts.units + spot.z;
        floorPoint.x.parts.units = spot.x;
        floorPoint.y.parts.units = spot.y;
        floorPoint.z.parts.units = spot.z;
        spot.y = FindFloorHeightAt(&floorPoint, &g_saulKadaRuinsLavaSmokeFloorTestShape, 0, 0xffff);
        cell = GetMapCellAtPoint(&spot.x);
        if (((cell != 0 ? *(int16_t *)&cell->attribute : 3) & 0x4000) != 0) {
            cellKind = (cell != 0 ? *(int16_t *)&cell->attribute : 3) & 0x1f;
            if (cellKind >= 5 && cellKind <= 8) {
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 0x2e;
                    model->spawnFlags |= 2;
                    model->position.components.x.parts.units = (spot.x >> 9) * 512 + 256;
                    model->position.components.y.parts.units = spot.y;
                    model->position.components.z.parts.units = (spot.z >> 9) * 512 + 256;
                }
            }
        } else {
            piece = &g_mapPieces->pieces[(cell != 0 ? *(int16_t *)&cell->attribute : 3) & MAP_ATTR_PIECE_MASK];
            side = MatchListedMapPieceSide(self, piece);
            if (side >= 0) {
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 0x2e;
                    model->spawnFlags |= 2;
                    if (side == 1) {
                        model->position.components.x.parts.units = spot.x;
                        model->position.components.y.parts.units = spot.y;
                        spot.z = spot.z / 1024 * 1024 + (short)((spot.z & 0x1ff) + 512);
                        model->position.components.z.parts.units = spot.z;
                    } else if (side == 2) {
                        spot.x = spot.x / 1024 * 1024 - (short)((spot.x & 0x1ff) + 512);
                        model->position.components.x.parts.units = spot.x;
                        model->position.components.y.parts.units = spot.y;
                        model->position.components.z.parts.units = spot.z;
                    } else if (side == 3) {
                        model->position.components.x.parts.units = spot.x;
                        model->position.components.y.parts.units = spot.y;
                        spot.z = spot.z / 1024 * 1024 - (short)((spot.z & 0x1ff) + 512);
                        model->position.components.z.parts.units = spot.z;
                    } else {
                        model->position.components.x.parts.units = spot.x;
                        model->position.components.y.parts.units = spot.y;
                        model->position.components.z.parts.units = spot.z;
                    }
                }
            }
        }
    } else {
        data->timer--;
    }
}

void SaulKadaRuinsLavaSmoke_SaulKadaRuinsB_SpawnAroundPlayer(SmallEntity *self)
{
    ResidualVector spot;
    EntityPosition floorPoint;
    MapCell *cell;
    Model *model;
    signed char side;
    uint16_t angle;
    int cellKind;
    MapPiece *piece;
    SaulKadaRuinsLavaSmokeData *data = SAUL_KADA_RUINS_LAVA_SMOKE_DATA(self);

    if (CheckPlayerFellBelowHeight(&g_player, g_saulKadaRuinsLavaSmokeFallHeights[self->variant]) != 0 &&
        (g_frameCounter & 7) == 0) {
        SpawnFlameTrail((EntityBody *)&g_player, 0, &spot.x);
    }
    if (data->timer == 0) {
        data->timer = (NEXT_RANDOM2() & 0x3f) + 40;
        angle = g_cameraState.rotation.angles.yaw + g_saulKadaRuinsLavaSmokeSpawnHeadings[NEXT_RANDOM2() & 3];
        spot = MakeHeadingVectorXZ(angle & ANGLE_MASK, g_saulKadaRuinsLavaSmokeSpawnDistances[NEXT_RANDOM2() & 3]);
        spot.y = g_player.position.components.y.parts.units;
        spot.x = g_player.position.components.x.parts.units + spot.x;
        spot.z = g_player.position.components.z.parts.units + spot.z;
        floorPoint.x.parts.units = spot.x;
        floorPoint.y.parts.units = spot.y;
        floorPoint.z.parts.units = spot.z;
        spot.y = FindFloorHeightAt(&floorPoint, &g_saulKadaRuinsLavaSmokeFloorTestShape, 0, 0xffff);
        cell = GetMapCellAtPoint(&spot.x);
        if (((cell != 0 ? *(int16_t *)&cell->attribute : 3) & 0x4000) != 0) {
            cellKind = (cell != 0 ? *(int16_t *)&cell->attribute : 3) & 0x1f;
            if (cellKind >= 5 && cellKind <= 8) {
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 0x2e;
                    model->spawnFlags |= 2;
                    model->position.components.x.parts.units = (spot.x >> 9) * 512 + 256;
                    model->position.components.y.parts.units = spot.y;
                    model->position.components.z.parts.units = (spot.z >> 9) * 512 + 256;
                }
            }
        } else {
            piece = &g_mapPieces->pieces[(cell != 0 ? *(int16_t *)&cell->attribute : 3) & MAP_ATTR_PIECE_MASK];
            side = MatchListedMapPieceSide_SaulKadaRuinsB(self, piece);
            if (side >= 0) {
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 0x2e;
                    model->spawnFlags |= 2;
                    if (side == 1) {
                        model->position.components.x.parts.units = spot.x;
                        model->position.components.y.parts.units = spot.y;
                        spot.z = spot.z / 1024 * 1024 + (short)((spot.z & 0x1ff) + 512);
                        model->position.components.z.parts.units = spot.z;
                    } else if (side == 2) {
                        spot.x = spot.x / 1024 * 1024 - (short)((spot.x & 0x1ff) + 512);
                        model->position.components.x.parts.units = spot.x;
                        model->position.components.y.parts.units = spot.y;
                        model->position.components.z.parts.units = spot.z;
                    } else if (side == 3) {
                        model->position.components.x.parts.units = spot.x;
                        model->position.components.y.parts.units = spot.y;
                        spot.z = spot.z / 1024 * 1024 - (short)((spot.z & 0x1ff) + 512);
                        model->position.components.z.parts.units = spot.z;
                    } else {
                        model->position.components.x.parts.units = spot.x;
                        model->position.components.y.parts.units = spot.y;
                        model->position.components.z.parts.units = spot.z;
                    }
                }
            }
        }
    } else {
        data->timer--;
    }
}

/* 0x800F6034 */
void EnablePlayerDampeningByStage(void)
{
    GameplayState *state = &g_gameplayState;
    Player *player;

    switch (state->location.bytes.stage) {
        case 0x2D:
            if (state->location.bytes.area == 0) {
                player = &g_player;
                if (player->onEntity == 0) {
                    return;
                }
                if ((player->groundEntity->index & 0xF0) != 0x60 || player->groundEntity->type != 0x1F) {
                    return;
                }
                EnablePlayerDampening(player);
                return;
            }
            break;
        case 0x2E:
            EnablePlayerDampening(&g_player);
            return;
        case 0x2F:
            if (state->location.bytes.area == 7) {
                player = &g_player;
                if (player->onEntity == 0) {
                    return;
                }
                if ((player->groundEntity->index & 0xF0) != 0x60 || player->groundEntity->type != 0x1F) {
                    return;
                }
                EnablePlayerDampening(player);
                return;
            }
            break;
        default:
            return;
    }
    EnablePlayerDampening(&g_player);
}

/* 0x80101C98 */
void UpdateHitGroupMuteTimer(SmallEntity *self)
{
    uint32_t remaining = g_hitSphereCount;
    HitSphere *sphere = g_hitSpheres;
    uint32_t groups = self->variant;

    if ((int32_t)remaining >= 2) {
        while (remaining-- > 0) {
            uint32_t id = sphere->id;
            if (groups & (1 << ((id & HIT_CLASS_MASK) >> 21))) {
                id = (id & ~HIT_CLASS_MASK) | HIT_CLASS_MUTED;
                sphere->id = id;
            }
            sphere++;
        }
    }
    if (--self->spawn.values.spawnValue == 0) {
        RemoveSmallEntity(self);
    }
}

/* 0x800F5A7C */
void BalKaccheAreaTrigger_WatchCellArea(SmallEntity *self)
{
    BalKaccheTriggerData *data = BAL_KACCHE_TRIGGER(self);
    Actor *actor;
    signed char i;
    switch (self->step) {
        case 0:
            if (ReadAreaSignal(data->areaSignal, 0) == 0) {
                if (IsInCellArea(&g_player.position.coordinates, &g_balKaccheTriggerAreas[self->variant].start) == 0) {
                    return;
                }
                i = 0;
                while (i < *(signed char *)&self->spawn.settings.spawnSetting) {
                    actor = (Actor *)data->children[i];
                    if (actor != (Actor *)-1 && *(signed char *)&actor->flags != 0 && actor->type == 0x67) {
                        actor->spawn.settings.spawnSetting = 1;
                        data->activeChild = i;
                        i = self->spawn.settings.spawnSetting;
                        RaiseAreaSignal(data->areaSignal, 1);
                        self->step++;
                    }
                    i++;
                }
                return;
            }
            self->step++;
            break;
        case 1:
            if (*(signed char *)&self->spawn.settings.spawnSetting2 == 0 &&
                (IsInCellArea(&g_player.position.coordinates, &g_balKaccheTriggerAreas[self->variant].stayA) != 0 ||
                 IsInCellArea(&g_player.position.coordinates, &g_balKaccheTriggerAreas[self->variant].stayB) != 0)) {
                if (ReadAreaSignal(data->areaSignal, 0) != 0) {
                    ((Actor *)data->children[data->activeChild])->spawn.settings.spawnSetting = 2;
                    self->step = 2;
                    return;
                }
            } else if (ReadAreaSignal(data->areaSignal, 0) == 0) {
                i = 0;
                while (i < *(signed char *)&self->spawn.settings.spawnSetting) {
                    actor = (Actor *)data->children[i];
                    if (actor != (Actor *)-1 && *(signed char *)&actor->flags != 0 && actor->type == 0x67) {
                        actor->spawn.settings.spawnSetting = 1;
                        data->activeChild = i;
                        i = self->spawn.settings.spawnSetting;
                        RaiseAreaSignal(data->areaSignal, 1);
                    }
                    i++;
                }
                return;
            }
            break;
        case 2:
            if (ReadAreaSignal(data->areaSignal, 0) != 0) {
                return;
            }
            self->step = 0;
            break;
    }
}

/* 0x800EDDF4 */
void InitMapPieceLifeWatch(SmallEntity *spawner)
{
    short piece;
    short firstPiece;
    uint8_t *cell;
    int pieceId;
    WatchedMapPieceWork *data = WATCHED_MAP_PIECE_WORK(spawner);
    int endPiece;

    ZeroWordRange(&spawner->data, &spawner->data.words[1]);
    switch (g_currentStage) {
        case 0x21:
            piece = 6;
            firstPiece = 0;
            ENTITY_START_STATE(spawner, 1);
            spawner->variant = 0;
            break;
        case 0x22:
            piece = 7;
            firstPiece = 6;
            ENTITY_START_STATE(spawner, 1);
            spawner->variant = 1;
            break;
        default:
            ENTITY_START_STATE(spawner, 2);
            return;
    }
    if (piece-- != 0) {
        do {
            cell = g_watchedMapPieceCells[firstPiece + piece];
            endPiece = -1;
            pieceId =
                (short)g_mapCells[g_mapCellCountX * (cell[1] - g_mapCellMinZ) + (cell[0] - g_mapCellMinX)].attribute;
            data->life[piece] = GetMapPieceLife(pieceId);
        } while (--piece != endPiece);
    }
}

/* 0x800EDF50 */
void SpawnAppleOnMapPieceLifeChange(SmallEntity *spawner)
{
    short piece;
    short firstPiece;
    Model *model;
    uint8_t x;
    uint8_t z;
    short life;
    int pieceId;
    uint32_t surface;
    short pos[3];
    WatchedMapPieceWork *data = WATCHED_MAP_PIECE_WORK(spawner);

    if (spawner->variant != 0) {
        piece = 7;
        firstPiece = 6;
    } else {
        piece = 6;
        firstPiece = 0;
    }
    while (piece-- != 0) {
        x = g_watchedMapPieceCells[firstPiece + piece][0];
        z = g_watchedMapPieceCells[firstPiece + piece][1];
        pieceId = (short)g_mapCells[g_mapCellCountX * (z - g_mapCellMinZ) + (x - g_mapCellMinX)].attribute;
        life = GetMapPieceLife(pieceId);
        if (life != data->life[piece]) {
            data->life[piece] = life;
            GetMapCellSurfacePoint(x, z, &surface, pos);
            model = CreateStageModel();
            if (model != 0) {
                model->flags = 3;
                model->type = 0xb;
                model->spawnFlags |= 2;
                model->position.components.x.value = pos[0] << 16;
                model->position.components.y.value = (pos[1] - 352) << 16;
                model->position.components.z.value = pos[2] << 16;
                model->rotation.roll = 0;
                model->rotation.heading = 0;
                model->rotation.pitch = 0;
                model->spawn.settings.spawnSetting = spawner->spawn.settings.spawnSetting;
            }
        }
    }
}

/* 0x800F5990 */
void UpdateEnemyRespawner(Model *self)
{
    ShortVector spot;
    ShortVector player;
    short enemyCount;
    signed char i;
    signed char liveCount = 0;
    EntitySpawn *spawn;
    Actor *actor;
    EnemyRespawnerWork *work = ENEMY_RESPAWNER_WORK(self);

    enemyCount = (signed char)self->spawn.settings.spawnSetting;
    switch (self->state) {
        case 0:
            self->state++;
            for (i = self->spawn.settings.spawnSetting3;
                 i < enemyCount + (signed char)self->spawn.settings.spawnSetting3; i++) {
                SetStageFlag(i + 0x14);
            }
            break;
        case 1:
            player.x = g_player.position.components.x.parts.units;
            player.z = g_player.position.components.z.parts.units;
            spawn = g_enemyRespawnerLists[self->variant];
            for (i = 15; i > 1; i--) {
                if (g_actorLiveMask & (ACTOR_LIVE_HIGH_HALF_BASE << i)) {
                    liveCount++;
                }
            }
            for (i = 0; i < enemyCount; spawn++, i++) {
                spot.x = spawn->x;
                spot.z = spawn->z;
                if (IsStageFlagSet((signed char)self->spawn.settings.spawnSetting3 + 1 + i) == 0 ||
                    IsStageFlagSet((signed char)self->spawn.settings.spawnSetting3 + 0x14 + i) != 0) {
                    if (IsStageFlagSet((signed char)self->spawn.settings.spawnSetting3 + 0x14 + i) != 0) {
                        if (IsStageFlagSet((signed char)self->spawn.settings.spawnSetting3 + 1 + i) != 0) {
                            ClearStageFlag((signed char)self->spawn.settings.spawnSetting3 + 1 + i);
                        }
                        if (liveCount < 8 && GetDistanceXZShort(&player.x, &spot.x) < 3100 &&
                            (actor = CreateActor()) != 0) {
                            actor->flags = spawn->flags;
                            actor->spawnFlags |= spawn->spawnFlags;
                            work->actorSlots[i] = actor->index;
                            work->removalTimers[i] = 150;
                            *(uint32_t *)&actor->type = *(uint32_t *)&spawn->type;
                            actor->spawn.spawnSettings = *(uint32_t *)spawn->settings;
                            actor->position.components.x.value = actor->previousPosition.x.value = spawn->x << 16;
                            actor->position.components.y.value = actor->previousPosition.y.value = spawn->y << 16;
                            actor->position.components.z.value = actor->previousPosition.z.value = spawn->z << 16;
                            actor->previousRotation.pitch = 0;
                            actor->rotation.pitch = 0;
                            actor->rotation.heading = actor->previousRotation.heading = spawn->heading;
                            actor->previousRotation.roll = 0;
                            actor->rotation.roll = 0;
                            TrackCountingSpawn(actor, (signed char)self->spawn.settings.spawnSetting3 + 1 + i);
                            ClearStageFlag((signed char)self->spawn.settings.spawnSetting3 + 0x14 + i);
                            liveCount++;
                        }
                    } else if (GetDistanceXZShort(&player.x, &spot.x) >= 3100) {
                        actor = &g_actors[work->actorSlots[i] - ACTOR_FIRST_INDEX];
                        actor->engineFlags |= ENGINE_OUT_OF_VIEW;
                        SetStageFlag((signed char)self->spawn.settings.spawnSetting3 + 0x14 + i);
                    }
                }
            }
            break;
    }
}
