#include "angles.h"
#include "area_marker_lists.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "bal_kacche_spawn_lists.h"
#include "bal_kacche_trigger.h"
#include "calbania_base_front_stage.h"
#include "callbacks.h"
#include "camera.h"
#include "collision_cell_tests.h"
#include "controller.h"
#include "counted_spawn_views.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "drill_bon.h"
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
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "hit_spheres.h"
#include "hover_gustaff.h"
#include "item_ids.h"
#include "items.h"
#include "kito_village_state.h"
#include "listed_actor_spawn.h"
#include "listed_actor_spawns.h"
#include "main_disc.h"
#include "main_functions.h"
#include "main_resource_bits.h"
#include "main_tables.h"
#include "map_cell_surface_point.h"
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
#include "render_functions.h"
#include "saul_kada_group_triggers.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "sera.h"
#include "shop_tables.h"
#include "small_stage_work.h"
#include "spawner_initializers.h"
#include "stage_controller_tables.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_spawn_record_views.h"
#include "stage_spawn_spots.h"
#include "stage_spawner_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "units.h"
#include "wave_fight_controller.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_map.h"
#include "world_units.h"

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

/* 0x800F9940 */
uint8_t *SpawnCountedGlydeDrache(short *placement, int variant, int setting, int setting2, int setting3,
                                 short *targetSpot, int countingGroup)
{
    Model *model;
    model = CreateStageModel();
    if (model != 0) {
        model->spawnFlags |= 2;
        model->flags = 3;
        model->type = 0x1b;
        model->subtype = 0;
        model->variant = variant;
        model->spawn.settings.spawnSetting = setting;
        model->spawn.settings.spawnSetting2 = setting2;
        model->spawn.settings.spawnSetting3 = setting3;
        model->position.components.x.parts.units = *placement;
        model->position.components.y.parts.units = placement[1];
        model->position.components.z.parts.units = placement[2];
        model->rotation.heading = placement[3];
        model->travelHeadingData.targetX = *targetSpot;
        model->targetZData.targetZ = targetSpot[2];
        TrackCountingSpawn(model, countingGroup);
    }
    return (uint8_t *)model;
}

/* 0x800FED0C */
uint8_t *SpawnCountedFrongel(short *placement, uint8_t variant, int setting, int countingGroup)
{
    Actor *actor;
    actor = CreateActor();
    if (actor != 0) {
        actor->flags = 3;
        actor->type = 0x31;
        actor->subtype = 1;
        actor->variant = variant;
        actor->spawnFlags |= 2;
        actor->position.components.x.parts.units = *placement;
        actor->position.components.y.parts.units = placement[1];
        actor->position.components.z.parts.units = placement[2];
        actor->rotation.heading = placement[3];
        *(uint16_t *)&actor->spawn.settings.spawnSetting = setting;
        TrackCountingSpawn(actor, countingGroup);
    }
    return (uint8_t *)actor;
}

/* 0x800F9C08 */
uint8_t *SpawnCountedGlydeDracheAtPoint(int variant, int setting, struct SpawnSpot *point, int countingGroup)
{
    Model *model;
    model = CreateStageModel();
    if (model != 0) {
        model->flags = 3;
        model->type = 0x1b;
        model->subtype = 0;
        model->variant = (uint8_t)variant;
        model->spawnFlags |= 2;
        model->spawn.settings.spawnSetting = (uint8_t)setting;
        model->spawn.settings.spawnSetting2 = 0;
        model->position.components.x.value = point->x << 16;
        model->position.components.y.value = point->y << 16;
        model->position.components.z.value = point->z << 16;
        TrackCountingSpawn(model, countingGroup);
    }
    return (uint8_t *)model;
}

/* 0x800EEBD4 */
uint32_t PlaceActorAtYosyonkeEntrance(EntityBody *actor)
{
    uint32_t entrance;
    if (g_player.position.components.x.parts.units == 0 && g_player.position.components.z.parts.units == 2560) {
        entrance = 1;
        actor->position.components.x.parts.units = 0;
        actor->position.components.z.parts.units = 2432;
        actor->rotation.heading = 2048;
    } else if (g_player.position.components.x.parts.units == 2080 &&
               g_player.position.components.z.parts.units == 1536) {
        entrance = 2;
        actor->position.components.x.parts.units = 2224;
        actor->position.components.z.parts.units = 1536;
        actor->rotation.heading = 1024;
    } else if (g_player.position.components.x.parts.units == -1408 &&
               g_player.position.components.z.parts.units == 16) {
        entrance = 3;
        actor->position.components.x.parts.units = -1280;
        actor->position.components.z.parts.units = 16;
        actor->rotation.heading = 1024;
    } else if (g_player.position.components.x.parts.units == 1536 &&
               g_player.position.components.z.parts.units == -2736) {
        entrance = 4;
        actor->position.components.x.parts.units = 1536;
        actor->position.components.z.parts.units = -2560;
        actor->rotation.heading = 0;
    } else {
        entrance = 5;
        actor->position.components.x.parts.units = 144;
        actor->position.components.z.parts.units = -112;
        actor->rotation.heading = 1744;
    }
    return entrance;
}

/* 0x800F9D48 */
void PickNextSpawnSpots(SmallSpawnerData *spots)
{
    uint32_t random;
    random = NEXT_RANDOM_SEED2(g_randomSeed);
    g_randomSeed = random;
    spots->extra.actors.actorA = ((uint8_t)random & 1) + 1 + spots->extra.actors.actorA & 3;
    spots->extra.actors.actorB = spots->extra.actors.actorB + 1 & 3;
}

/* 0x800FFE8C */
void SpawnInmiiAt(SpawnSpot *placement)
{
    Actor *actor;
    actor = CreateActor();
    if (actor != 0) {
        actor->flags = 3;
        actor->type = 0x1b;
        actor->subtype = 0;
        actor->variant = 0;
        actor->spawnFlags |= 2;
        actor->position.components.x.value = placement->x << 16;
        actor->position.components.y.value = placement->y << 16;
        actor->position.components.z.value = placement->z << 16;
        actor->rotation.heading = placement->a;
    }
}

/* 0x800FB9C4 */
void SpawnCountedListedActor(SmallEntity *self)
{
    SmallSpawnerData *data = SMALL_SPAWNER_DATA(self);
    Actor *actor;
    int i;
    i = 1;
    do {
        i--;
        actor = CreateActor();
        if (actor != 0) {
            actor->flags = g_calbaniaBaseFrontActorSpawns[i].spawn.flags;
            actor->spawnFlags |= g_calbaniaBaseFrontActorSpawns[i].spawn.spawnFlags;
            ((ActorAllocationData *)actor)->initialization.typeWord =
                COUNTED_SPAWN_TYPE_WORD(g_calbaniaBaseFrontActorSpawns, i);
            actor->spawn.spawnSettings = COUNTED_SPAWN_SETTINGS_WORD(g_calbaniaBaseFrontActorSpawns, i);
            actor->position.components.x.parts.units = g_calbaniaBaseFrontActorSpawns[i].spawn.x;
            actor->position.components.y.parts.units = g_calbaniaBaseFrontActorSpawns[i].spawn.y;
            actor->position.components.z.parts.units = g_calbaniaBaseFrontActorSpawns[i].spawn.z;
            actor->rotation.heading = g_calbaniaBaseFrontActorSpawns[i].spawn.heading;
            actor->spawn.settings.spawnSetting = 0;
            actor->spawn.settings.spawnSetting3 = data->extra.actors.actorA;
            actor->spawn.settings.spawnSetting4 = data->extra.actors.actorB;
            TrackCountingSpawn(actor, g_calbaniaBaseFrontActorSpawns[i].stageFlag);
        }
    } while (i != 0);
}

/* 0x800FD108 */
Actor *SpawnPlacedActor(FlaggedEntitySpawn *spawn, signed char untracked)
{
    Actor *actor;
    actor = CreateActor();
    if (actor != 0) {
        actor->flags = spawn->flags;
        actor->spawnFlags |= 2;
        ((ActorAllocationData *)actor)->initialization.typeWord = ((FlaggedEntitySpawnWords *)spawn)->words.typeWord;
        actor->spawn.spawnSettings = ((FlaggedEntitySpawnWords *)spawn)->words.spawnSettings;
        actor->position.components.x.value = spawn->x * 65536;
        actor->position.components.y.value = spawn->y * 65536;
        actor->position.components.z.value = spawn->z * 65536;
        actor->rotation.heading = spawn->heading;
        if (untracked == 0) {
            TrackCountingSpawn(actor, spawn->stageFlag);
        }
    }
    return actor;
}

/* 0x800F7560 */
void SpawnAttachedUnderwaterBubbles(Player *parent)
{
    uint16_t parentHeading;
    Model *model;
    uint32_t backHeading;
    uint32_t random;
    model = CreateStageModel();
    if (model != 0) {
        model->flags = 1;
        model->spawnFlags |= 5;
        model->type = 0x48;
        model->variant = 0x80;
        model->position.attachment.source.point = &parent->partPositions[1].x;
        backHeading = parent->rotation.heading - ANGLE_180 & ANGLE_MASK;
        model->position.attachment.xOffset =
            (short)(((int)(short)rcossin_tbl[(backHeading & ANGLE_MASK) * 2] << 5) >> 12);
        model->position.attachment.yOffset = 0xfff8;
        model->position.attachment.zOffset =
            (short)(((int)(short)*(rcossin_tbl + (backHeading & ANGLE_MASK) * 2 + 1) << 5) >> 12);
        model->rotation.pitch = 0;
        parentHeading = parent->rotation.heading;
        model->spawn.settings.spawnSetting = 7;
        random = ((g_randomSeed << 1) + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
        g_randomSeed = random;
        model->spawn.settings.spawnSetting2 = (random & 0xf) + 16;
        model->rotation.roll = 0;
        model->rotation.heading = parentHeading;
        model->velocity.z = 0;
        random = ((g_randomSeed << 1) + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
        g_randomSeed = random;
        model->spawn.settings.spawnSetting3 = (random & 3) + 2;
    }
}

/* 0x800FF8B4 */
void ResetSpawnerAndStart(SmallEntity *spawner)
{
    ZeroWordRange(&spawner->data.words[0], &spawner->data.words[1]);
    ENTITY_START_STATE(spawner, 1);
}

/* 0x800FE8E0 */
void *SpawnFrongel(int spawnX, int spawnZ, int spawnSetting, int spawnSetting2)
{
    Actor *actor;
    unsigned random;
    actor = CreateActor();
    if (actor != 0) {
        actor->flags = 1;
        actor->type = 0x31;
        actor->subtype = 0;
        actor->variant = 0;
        actor->spawn.settings.spawnSetting = spawnSetting;
        actor->spawn.settings.spawnSetting2 = spawnSetting2;
        actor->position.components.x.parts.units = spawnX;
        actor->spawnFlags |= 2;
        actor->position.components.y.parts.units = -1152;
        actor->position.components.z.parts.units = spawnZ;
        random = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
        g_randomSeed = random;
        actor->rotation.heading = (short)((random & 0x1f) << 7);
    }
    return actor;
}

/* 0x800FFB9C */
void SpawnCountedJakkoKind2(SpawnSpot *position, uint32_t stageFlag)
{
    Actor *actor;
    actor = CreateActor();
    if (actor != 0) {
        actor->flags = 3;
        actor->type = 3;
        actor->variant = 1;
        actor->statsRow = 1;
        actor->subtype = 0;
        actor->spawn.settings.spawnSetting2 = 0;
        actor->spawn.settings.spawnSetting3 = 2;
        actor->spawnFlags |= 2;
        actor->position.components.x.parts.units = position->x;
        actor->position.components.y.parts.units = -2560;
        actor->position.components.z.parts.units = position->z;
        ClearStageFlag(stageFlag);
        TrackCountingSpawn(actor, stageFlag);
    }
}

/* 0x800FBBF4 */
void SpawnActorsByAliveCount(SmallEntity *spawner)
{
    int aliveCount;
    int spawnCount;
    SmallSpawnerData *data = SMALL_SPAWNER_DATA(spawner);
    Actor *actor;

    aliveCount = GetCountingGroupAlive();
    if (aliveCount == 0) {
        spawnCount = 3;
    } else if (aliveCount < 3 || IsStageFlagSet(STAGE_FLAG_CALBANIA_BASE_FRONT_TANK_1_DESTROYED) != 0) {
        spawnCount = 2;
    } else {
        spawnCount = 1;
    }
    if (spawnCount - 1 != 0) {
        do {
            spawnCount--;
            actor = CreateActor();
            if (actor != 0) {
                actor->flags = g_calbaniaBaseFrontActorSpawns[spawnCount].spawn.flags;
                actor->spawnFlags |= g_calbaniaBaseFrontActorSpawns[spawnCount].spawn.spawnFlags;
                ((ActorAllocationData *)actor)->initialization.typeWord =
                    COUNTED_SPAWN_TYPE_WORD(g_calbaniaBaseFrontActorSpawns, spawnCount);
                actor->spawn.spawnSettings = COUNTED_SPAWN_SETTINGS_WORD(g_calbaniaBaseFrontActorSpawns, spawnCount);
                actor->position.components.x.parts.units = g_calbaniaBaseFrontActorSpawns[spawnCount].spawn.x;
                actor->position.components.y.parts.units = g_calbaniaBaseFrontActorSpawns[spawnCount].spawn.y;
                actor->position.components.z.parts.units = g_calbaniaBaseFrontActorSpawns[spawnCount].spawn.z;
                actor->rotation.heading = g_calbaniaBaseFrontActorSpawns[spawnCount].spawn.heading;
                actor->spawn.settings.spawnSetting = spawnCount & 1;
                actor->spawn.settings.spawnSetting3 = data->extra.actors.actorA;
                actor->spawn.settings.spawnSetting4 = data->extra.actors.actorB;
                TrackCountingSpawn(actor, g_calbaniaBaseFrontActorSpawns[spawnCount].stageFlag);
            }
        } while (spawnCount != 1);
    }
}

/* 0x800FFADC */
void SpawnCountedJakkoKind6(SpawnSpot *position, uint32_t stageFlag)
{
    Actor *actor;
    actor = CreateActor();
    if (actor != 0) {
        actor->flags = 3;
        actor->type = 3;
        actor->variant = 1;
        actor->statsRow = 1;
        actor->spawn.settings.spawnSetting2 = 1;
        actor->subtype = 0;
        actor->spawn.settings.spawnSetting3 = 6;
        actor->spawnFlags |= 2;
        actor->position.components.x.parts.units = position->x;
        actor->position.components.y.parts.units = -1376;
        actor->position.components.z.parts.units = position->z;
        ClearStageFlag(stageFlag);
        TrackCountingSpawn(actor, stageFlag);
    }
}

/* 0x800FB8C0 */
void SpawnTwoListedActors(SmallEntity *spawner)
{
    Actor *actor;
    uint32_t i;
    uint8_t *handle;
    i = 2;
    handle = &SMALL_SPAWNER_DATA(spawner)->extra.actorIndices[2];
    do {
        handle--;
        i--;
        actor = CreateActor();
        if (actor != 0) {
            actor->flags = g_calbaniaBaseFrontTwoActorSpawns[i].flags;
            actor->spawnFlags |= g_calbaniaBaseFrontTwoActorSpawns[i].spawnFlags;
            ((ActorAllocationData *)actor)->initialization.typeWord =
                LISTED_ACTOR_TYPE_WORD(g_calbaniaBaseFrontTwoActorSpawns, i);
            actor->spawn.spawnSettings = LISTED_ACTOR_SETTINGS_WORD(g_calbaniaBaseFrontTwoActorSpawns, i);
            actor->position.components.x.parts.units = g_calbaniaBaseFrontTwoActorSpawns[i].x;
            actor->position.components.y.parts.units = g_calbaniaBaseFrontTwoActorSpawns[i].y;
            actor->position.components.z.parts.units = g_calbaniaBaseFrontTwoActorSpawns[i].z;
            actor->rotation.heading = g_calbaniaBaseFrontTwoActorSpawns[i].heading;
            *handle = actor->index;
        } else {
            *handle = 0;
        }
    } while (i != 0);
}

/* 0x800FBADC */
void SpawnSixListedActors(SmallEntity *spawner)
{
    SmallSpawnerData *data = SMALL_SPAWNER_DATA(spawner);
    Actor *actor;
    int i;
    i = 6;
    do {
        i--;
        actor = CreateActor();
        if (actor != 0) {
            actor->flags = g_calbaniaBaseFrontLaterActorSpawns[i].spawn.flags;
            actor->spawnFlags |= g_calbaniaBaseFrontLaterActorSpawns[i].spawn.spawnFlags;
            ((ActorAllocationData *)actor)->initialization.typeWord =
                LISTED_COUNTED_ACTOR_TYPE_WORD(g_calbaniaBaseFrontLaterActorSpawns, i);
            actor->spawn.spawnSettings = LISTED_COUNTED_ACTOR_SETTINGS_WORD(g_calbaniaBaseFrontLaterActorSpawns, i);
            actor->position.components.x.parts.units = g_calbaniaBaseFrontLaterActorSpawns[i].spawn.x;
            actor->position.components.y.parts.units = g_calbaniaBaseFrontLaterActorSpawns[i].spawn.y;
            actor->position.components.z.parts.units = g_calbaniaBaseFrontLaterActorSpawns[i].spawn.z;
            actor->rotation.heading = g_calbaniaBaseFrontLaterActorSpawns[i].spawn.heading;
            actor->spawn.settings.spawnSetting3 = data->extra.actors.actorA;
            actor->spawn.settings.spawnSetting4 = data->extra.actors.actorB;
            TrackCountingSpawn(actor, g_calbaniaBaseFrontLaterActorSpawns[i].stageFlag);
        }
    } while (i != 0);
}

/* 0x80101984 */
void MirumijeeAmbushSpawner_SpawnActorByPlayerAngle(SmallEntity *self)
{
    short *spot;
    int angle;
    int count;
    int i;
    int halfWidth;
    int halfDepth;
    Actor *actor;

    spot = (short *)&self->data;
    if (self->variant == 0) {
        spot[0] = (short)(g_player.position.components.x.value >> 16);
        spot[1] = self->position.y;
        spot[2] = (short)(g_player.position.components.z.value >> 16);
        i = GetHeadingToShort(spot, &self->position.x);
        angle = (signed char)self->spawn.settings.spawnSetting * 16;
        i = (angle - i) & ANGLE_MASK;
        if (i < 3072 && i > 1024) {
            goto spawn;
        }
        return;
    } else {
        i = g_player.position.components.x.parts.units - self->position.x;
        count = g_player.position.components.z.parts.units - self->position.z;
        halfWidth = self->spawn.settings.spawnSetting3 << 8;
        halfDepth = self->spawn.settings.spawnSetting4 << 8;
        if ((uint32_t)(i + halfWidth) >= (uint32_t)(halfWidth * 2)) {
            return;
        }
        if ((uint32_t)(count + halfDepth) >= (uint32_t)(halfDepth * 2)) {
            return;
        }
        spot[0] = self->position.x;
        spot[1] = self->position.y;
        spot[2] = self->position.z;
        angle = GetHeadingToShort(spot, &self->position.x);
    }
spawn:
    self->state++;
    MoveShortPositionAtHeading(spot, angle + ANGLE_180, 0, 0, -12288);
    count = (signed char)self->spawn.settings.spawnSetting2;
    if (count == 0) {
        count = 4;
    }
    for (i = 0; i < count; i++) {
        actor = CreateActor();
        if (actor != 0) {
            actor->flags = 3;
            actor->type = 0x2a;
            actor->subtype = 0;
            actor->variant = 2;
            actor->statsRow = 0;
            actor->spawnFlags |= 2;
            actor->position.components.x.value = spot[0] << 16;
            actor->position.components.y.value = spot[1] << 16;
            actor->position.components.z.value = spot[2] << 16;
            actor->rotation.heading = angle;
        }
    }
}

/* 0x80101968 */
void MirumijeeAmbushSpawner_Init(SmallEntity *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];

    self->phase = 0;
    ++self->state;
}

extern SmallEntityFunc g_mirumijeeAmbushSpawnerStates[];
extern SmallEntityFunc g_stageSmallEntityStates[];
extern SmallEntityFunc g_kimotomaCavernsStageSmallEntityStates[];
extern SmallEntityFunc g_saulKadaRuinsLavaSmokeStates[];
extern SmallEntityFunc g_saulKadaRuinsBSaulKadaRuinsLavaSmokeStates[];
extern SmallEntityFunc g_drillBonBattleSetupStates[];

/* 0x80100A34 */
void UpdateBalKaccheAreaTrigger(SmallEntity *self)
{
    g_stageSmallEntityStates[self->state](self);
}

void UpdateBalKaccheAreaTrigger_KimotomaCaverns(SmallEntity *self)
{
    g_kimotomaCavernsStageSmallEntityStates[self->state](self);
}

/* 0x80052800 */
void UpdateDrillBonBattleSetup(SmallEntity *self)
{
    g_drillBonBattleSetupStates[self->state](self);
}

/* 0x8010192C */
void UpdateMirumijeeAmbushSpawner(SmallEntity *self)
{
    g_mirumijeeAmbushSpawnerStates[self->state](self);
}

/* 0x800FA118 */
void UpdateSaulKadaRuinsLavaSmoke(SmallEntity *self)
{
    g_saulKadaRuinsLavaSmokeStates[self->state](self);
}

void UpdateSaulKadaRuinsLavaSmoke_SaulKadaRuinsB(SmallEntity *self)
{
    g_saulKadaRuinsBSaulKadaRuinsLavaSmokeStates[self->state](self);
}

/* 0x800EF3B0 */
void Spawner_DoNothing(SmallEntity *self)
{
}

/* 0x800EF508 */
void Spawner_DoNothing2(SmallEntity *self)
{
}

/* 0x800EF510 */
void Spawner_DoNothing3(SmallEntity *self)
{
}

/* 0x800EF518 */
void Spawner_DoNothing4(SmallEntity *self)
{
}

/* 0x800EF520 */
void Spawner_DoNothing5(SmallEntity *self)
{
}

/* 0x800FB128 */
void Spawner_DoNothing6(SmallEntity *self)
{
}

/* 0x800FB130 */
void Spawner_DoNothing7(SmallEntity *self)
{
}

/* 0x800FB138 */
void Spawner_DoNothing8(SmallEntity *self)
{
}

/* 0x800FB140 */
void Spawner_DoNothing9(SmallEntity *self)
{
}
