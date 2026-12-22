#include "angles.h"
#include "encounter_enemy_update.h"
#include "encounter_geometry.h"
#include "encounter_projection.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "formation_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "random.h"
#include "ps1_libgte.h"
#include "spawn_track.h"
#include "stage_event_reset.h"
#include "struct_copies.h"
#include <INLINE_C.H>

/* 0x800DB334 */
int IsSpawnLeftBehind(unsigned char *entity, SpawnTrack *entry, unsigned limit, int reset)
{
    EntityBody *player;
    unsigned flags = entity[1] & ~ENGINE_OUT_OF_VIEW;
    int x, z;
    unsigned distance;
    int angle;

    entity[1] = flags;
    gte_ldv0(&g_spawnProjectionWork.position);
    gte_rtps();
    gte_stsxy(&g_spawnProjectionWork.screen);
    player = &g_playerEntity;
    x = g_spawnProjectionWork.position.x - player->position.components.x.parts.units;
    z = g_spawnProjectionWork.position.z - player->position.components.z.parts.units;
    distance = x * x + z * z;
    if (g_spawnScreenPoint.x >= 320 || g_spawnScreenPoint.y >= 240) {
        entity[1] = flags | ENGINE_OUT_OF_VIEW;
        if (!(flags & ENGINE_ALWAYS_IN_VIEW)) {
            switch (entry->poolAndKind & 0xC) {
                case 0:
                    if (distance > limit) {
                        if (--entry->stageFlagData.framesLeft == 0) {
                            return -1;
                        }
                        return 0;
                    }
                    break;
                case 4:
                    if (distance > limit) {
                        angle =
                            GetHeadingTo(&((EntityBody *)entity)->position.coordinates, &player->position.coordinates);
                        angle = ShortestAngleDelta12(player->rotation.heading, angle);
                        if ((unsigned)(angle + ANGLE_90) <= ANGLE_180) {
                            return 0;
                        }
                        if (--entry->stageFlagData.framesLeft == 0) {
                            return -1;
                        }
                        return 0;
                    }
                    break;
            }
        }
    } else if (!(flags & ENGINE_ALWAYS_IN_VIEW) && distance > 13312 * 13312) {
        if (--entry->stageFlagData.framesLeft == 0) {
            return -1;
        }
        return 0;
    }
    entry->stageFlagData.framesLeft = reset;
    return 0;
}

/* 0x800DAA8C */
void SpawnFormation(Spawner *spawner)
{
    EncounterFormation *formation;
    signed char *member; /* A negative member ends the list. */
    FormationSpot *spot;
    int trackKind;
    int x;
    int y;
    int z;
    EncounterEnemy *encounter;
    void *entity;
    short pause;
    FormationState *state;

    ((uint32_t *)&g_modelViewMatrix)[0] = 4096;
    ((uint32_t *)&g_modelViewMatrix)[1] = 0;
    ((uint32_t *)&g_modelViewMatrix)[2] = 4096;
    ((uint32_t *)&g_modelViewMatrix)[3] = 0;
    ((uint32_t *)&g_modelViewMatrix)[4] = 4096;
    ((uint32_t *)&g_modelViewMatrix)[5] = 0;
    ((uint32_t *)&g_modelViewMatrix)[6] = 0;
    ((uint32_t *)&g_modelViewMatrix)[7] = 0;
    RotMatrixY(spawner->heading - spawner->spawnHeading, &g_modelViewMatrix);
    state = &g_formationState;
    gte_SetRotMatrix(&g_modelViewMatrix);
    gte_SetTransMatrix(&g_modelViewMatrix);
    x = spawner->position.x;
    y = spawner->position.y;
    z = spawner->position.z;
    formation = state->currentFormation;
    member = (signed char *)state->formationMemberCursor;
    spot = state->formationSpotCursor;
    trackKind = (formation->selection.pick & 0xc) | spawner->flagData.bytes.kind;
    for (;;) {
        gte_ldv0(spot);
        gte_rt();
        gte_stlvnl(&g_encounterOffsets);
        spawnSpot.x = x + rotatedSpotX;
        spawnSpot.y = y;
        spawnSpot.z = z + rotatedSpotZ;
        spawnSpot.heading = (spawner->heading - spawner->spawnHeading + (spot->heading + ANGLE_180)) & ANGLE_MASK;
        encounter = g_stageEncounters->enemies + *member;
        if (IsSpawnSpotFree(spawnSpot.x, spawnSpot.z) == 0) {
            state->nextEncounterMusicMode = 2;
            switch (encounter->pool) {
                case 0x20:
                    entity = CreateActor();
                    if (entity != 0 && TrackSpawnedEntity(trackKind, entity, formation->leaveFrames) != 0) {
                        CopySpawnSettings(entity, encounter);
                        PlaceSpawnedEntity(entity, &spawnSpot, 0);
                        spawner->population.group.liveCount++;
                    }
                    break;
                case 0x60:
                    entity = CreateStageModel();
                    if (entity != 0 && TrackSpawnedEntity(trackKind, entity, formation->leaveFrames) != 0) {
                        CopySpawnSettings(entity, encounter);
                        PlaceSpawnedEntity(entity, &spawnSpot, 0);
                        spawner->population.group.liveCount++;
                    }
                    break;
                case 0xa0:
                    entity = CreateStageUnit();
                    if (entity == 0) {
                        break;
                    }
                    if (TrackSpawnedEntity(trackKind, entity, formation->leaveFrames) != 0) {
                        CopySpawnSettings(entity, encounter);
                        *(FormationSpot *)&((Unit *)entity)->position = spawnSpot;
                        spawner->population.group.liveCount++;
                    }
                    break;
                case 0xe0:
                    entity = CreateSmallEntity();
                    if (entity != 0 && TrackSpawnedEntity(trackKind, entity, formation->leaveFrames) != 0) {
                        CopySpawnSettings(entity, encounter);
                        *(FormationSpot *)&((SmallEntity *)entity)->position = spawnSpot;
                        spawner->population.group.liveCount++;
                    }
                    break;
            }
        }
        member++;
        if ((int16_t)spot->heading < 0 || *member < 0) {
            if (spawner->population.group.liveCount != 0) {
                spawner->flagData.bytes.stateData.stateAndStep = 4;
                return;
            }
            spawner->flagData.bytes.flags = 1;
            spawner->flagData.bytes.stateData.stateAndStep = 1;
            return;
        }
        spot++;
        if ((formation->selection.pick & 1) == 0) {
            pause = (g_formationPauses[state->formationTiming] >> (NEXT_RANDOM2() & 0x1e)) & 3;
            spawner->formationTimer = pause;
            if (pause != 0) {
                spawner->flagData.bytes.stateData.bytes.step = 2;
                state->formationMemberCursor = (char *)member;
                state->formationSpotCursor = spot;
                return;
            }
        }
    }
}

/* 0x800DD758 */
uint32_t g_formationPauses[8] = {
    0, 0x10810810, 0x63462472, 0xB6E6E6E6, 0xBAEEEEEE, 0x55555555, 0xAAAAAAAA, 0xFFFFFFFF
};

/* 0x800DAF68 */
int UpdateEncounterEnemies(Spawner *spawner)
{
    uint32_t i;
    uint32_t *usedMasks;
    uint32_t bit;
    uint32_t bits;
    SpawnTrack *track;
    uint8_t *entity;
    uint32_t index;
    int leaveDistanceSquared;
    int reset;
    EncounterFormation *formation;

    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    usedMasks = (uint32_t *)g_usedSpawnTracks;
    formation = g_formationState.currentFormation;
    leaveDistanceSquared = formation->leaveDistance;
    reset = formation->leaveFrames;
    leaveDistanceSquared *= leaveDistanceSquared;
    for (i = 0; i < 2; i++) {
        track = SPAWN_TRACK_GROUPS[i];
        bit = 0x80000000;
        bits = *usedMasks;
        while (bits != 0) {
            if ((int)bits < 0 && (track->poolAndKind & 3) == spawner->flagData.bytes.kind) {
                index = track->slot;
                switch (track->poolAndKind & 0xf0) {
                    case 0x20:
                        entity = (uint8_t *)(g_actors + index);
                        if ((int32_t)(g_actorLiveMask << index) < 0) {
                            g_spawnProjectionWork.position.x =
                                ((EntityBody *)entity)->position.components.x.parts.units;
                            g_spawnProjectionWork.position.y =
                                ((EntityBody *)entity)->position.components.y.parts.units;
                            g_spawnProjectionWork.position.z =
                                ((EntityBody *)entity)->position.components.z.parts.units;
                            if (IsSpawnLeftBehind(entity, track, leaveDistanceSquared, reset) == 0)
                                break;
                            RemoveActor(entity);
                        } else {
                            spawner->population.group.lostOne = 1;
                        }
                        *usedMasks ^= bit;
                        spawner->population.group.liveCount--;
                        break;
                    case 0x60:
                        entity = (uint8_t *)&g_models[index];
                        if ((int32_t)((uint32_t)g_modelLiveMasks[index >> 5] << (index & 0x1f)) < 0) {
                            g_spawnProjectionWork.position.x =
                                ((EntityBody *)entity)->position.components.x.parts.units;
                            g_spawnProjectionWork.position.y =
                                ((EntityBody *)entity)->position.components.y.parts.units;
                            g_spawnProjectionWork.position.z =
                                ((EntityBody *)entity)->position.components.z.parts.units;
                            if (IsSpawnLeftBehind(entity, track, leaveDistanceSquared, reset) == 0)
                                break;
                            RemoveModel(entity);
                        } else {
                            spawner->population.group.lostOne = 1;
                        }
                        *usedMasks ^= bit;
                        spawner->population.group.liveCount--;
                        break;
                    case 0xa0:
                        entity = (uint8_t *)(g_units + index);
                        if ((int32_t)(g_unitLiveMask[index >> 5] << (index & 0x1f)) < 0) {
                            g_spawnProjectionWork.position = ((UnitSpawnPosition *)entity)->spawn.position;
                            if (IsSpawnLeftBehind(entity, track, leaveDistanceSquared, reset) == 0)
                                break;
                            RemoveUnit(entity);
                        } else {
                            spawner->population.group.lostOne = 1;
                        }
                        *usedMasks ^= bit;
                        spawner->population.group.liveCount--;
                        break;
                    case 0xe0:
                        entity = (uint8_t *)(g_smallEntities + index);
                        if ((int32_t)(g_smallEntityLiveMask << index) < 0) {
                            g_spawnProjectionWork.position = ((SmallEntitySpawnPosition *)entity)->spawn.position;
                            if (IsSpawnLeftBehind(entity, track, leaveDistanceSquared, reset) == 0)
                                break;
                            RemoveSmallEntity(entity);
                        } else {
                            spawner->population.group.lostOne = 1;
                        }
                        *usedMasks ^= bit;
                        spawner->population.group.liveCount--;
                        break;
                }
            }
            bits <<= 1;
            bit >>= 1;
            track++;
        }
        usedMasks++;
    }
    return spawner->population.group.liveCount;
}

/* 0x800DB55C */
Formation *PickFormation(int index, int angle)
{
    StageEncounters *table = g_stageEncounters;
    FormationRange *range = &table->formationRanges[index];
    int formation = range->first;

    NEXT_RANDOM2();
    formation += (int)(g_randomSeed & 0xffff) % (int)range->count;
    /* Each formation has a layout for four facings. */
    return &(table->formations + formation * 4)[((unsigned int)(angle + ANGLE_45) >> 10) & 3];
}

/* 0x800DA700 */
Formation *PrepareRandomEncounter(Spawner *spawner)
{
    EncounterFormation *encounter = PickRandomEncounter();
    Formation *formation;
    uint16_t offset;
    Player *player;

    g_formationState.formationMemberCursor = (char *)encounter->members;
    g_formationState.currentFormation = encounter;
    formation = PickFormation(encounter->selection.pick >> 4, spawner->spawnHeading);
    g_formationState.formationSpotCursor = formation->spots;
    ((uint32_t *)&g_modelViewMatrix)[0] = 4096;
    ((uint32_t *)&g_modelViewMatrix)[1] = 0;
    ((uint32_t *)&g_modelViewMatrix)[2] = 4096;
    ((uint32_t *)&g_modelViewMatrix)[3] = 0;
    ((uint32_t *)&g_modelViewMatrix)[4] = 4096;
    ((uint32_t *)&g_modelViewMatrix)[5] = 0;
    ((uint32_t *)&g_modelViewMatrix)[6] = 0;
    ((uint32_t *)&g_modelViewMatrix)[7] = 0;
    switch (encounter->selection.pick & 3) {
        case 0:
            RotMatrixY(spawner->heading - spawner->spawnHeading, &g_modelViewMatrix);
            gte_SetRotMatrix(&g_modelViewMatrix);
            gte_SetTransMatrix(&g_modelViewMatrix);
            break;
        case 1:
            player = &g_player;
            g_workPoint.parts = *(ResidualVector *)&player->rotation;
            if (g_workPoint.parts.x > 0)
                g_workPoint.parts.x = 0;
            g_workPoint.parts.x -= 224;
            RotMatrixYXZ_gte((SVECTOR *)&g_workPoint.parts, &g_modelViewMatrix);
            gte_SetRotMatrix(&g_modelViewMatrix);
            gte_SetTransMatrix(&g_modelViewMatrix);
            break;
    }
    offset = encounter->offset;
    g_workPoint.result.x = 0;
    g_workPoint.parts.z = -offset;
    gte_ldv0(&g_workPoint.parts);
    gte_rt();
    gte_stlvnl(&g_encounterOffsets);
    return formation;
}

/* 0x800C0518 */
void *SpawnEntity(const EntitySpawn *source)
{
    void *result = 0;
    EntityBody *body;
    Unit *unit;
    uint32_t coordinate;
    switch (source->pool) {
        case 0x20:
            body = CreateActor();
            if (!body) {
                break;
            }
            body->flags |= source->flags;
            body->spawnFlags |= source->spawnFlags;
            *(uint32_t *)&body->type = *(const uint32_t *)&source->type;
            body->spawn.spawnSettings = *(const uint32_t *)&source->settings;
            coordinate = (uint32_t)source->x << 16;
            body->previousPosition.x.value = coordinate;
            body->position.components.x.value = coordinate;
            coordinate = (uint32_t)source->y << 16;
            body->previousPosition.y.value = coordinate;
            body->position.components.y.value = coordinate;
            coordinate = (uint32_t)source->z << 16;
            body->previousPosition.z.value = coordinate;
            body->position.components.z.value = coordinate;
            body->previousRotation.pitch = 0;
            body->rotation.pitch = 0;
            body->rotation.heading = body->previousRotation.heading = source->heading;
            body->previousRotation.roll = 0;
            body->rotation.roll = 0;
            result = body;
            break;
        case 0x60:
        case 0x61:
            if (source->spawnFlags & SPAWN_STAGE_TYPE) {
                body = CreateStageModel();
                if (!body) {
                    break;
                }
                body->flags |= source->flags;
                body->spawnFlags |= source->spawnFlags;
                *(uint32_t *)&body->type = *(const uint32_t *)&source->type;
                body->spawn.spawnSettings = *(const uint32_t *)&source->settings;
                coordinate = (uint32_t)source->x << 16;
                body->previousPosition.x.value = coordinate;
                body->position.components.x.value = coordinate;
                coordinate = (uint32_t)source->y << 16;
                body->previousPosition.y.value = coordinate;
                body->position.components.y.value = coordinate;
                coordinate = (uint32_t)source->z << 16;
                body->previousPosition.z.value = coordinate;
                body->position.components.z.value = coordinate;
                body->previousRotation.pitch = 0;
                body->rotation.pitch = 0;
                body->rotation.heading = body->previousRotation.heading = source->heading;
                body->previousRotation.roll = 0;
                body->rotation.roll = 0;
                result = body;
                break;
            }
            body = CreateCommonModel();
            if (!body) {
                break;
            }
            body->flags |= source->flags;
            body->spawnFlags |= source->spawnFlags;
            *(uint32_t *)&body->type = *(const uint32_t *)&source->type;
            body->spawn.spawnSettings = *(const uint32_t *)&source->settings;
            coordinate = (uint32_t)source->x << 16;
            body->previousPosition.x.value = coordinate;
            body->position.components.x.value = coordinate;
            coordinate = (uint32_t)source->y << 16;
            body->previousPosition.y.value = coordinate;
            body->position.components.y.value = coordinate;
            coordinate = (uint32_t)source->z << 16;
            body->previousPosition.z.value = coordinate;
            body->position.components.z.value = coordinate;
            body->previousRotation.pitch = 0;
            body->rotation.pitch = 0;
            body->rotation.heading = body->previousRotation.heading = source->heading;
            body->previousRotation.roll = 0;
            body->rotation.roll = 0;
            result = body;
            break;
        case 0xA0:
        case 0xA1:
            if (source->spawnFlags & SPAWN_STAGE_TYPE) {
                unit = CreateStageUnit();
                if (!unit) {
                    break;
                }
                unit->flags |= source->flags;
                unit->spawnFlags |= source->spawnFlags;
                *(uint32_t *)&unit->type = *(const uint32_t *)&source->type;
                unit->spawn.spawnSettings = *(const uint32_t *)&source->settings;
                unit->position.x = source->x;
                unit->position.y = source->y;
                unit->position.z = source->z;
                unit->extra.heading = source->heading;
                result = unit;
                break;
            }
            unit = CreateCommonUnit();
            if (!unit) {
                break;
            }
            unit->flags |= source->flags;
            unit->spawnFlags |= source->spawnFlags;
            *(uint32_t *)&unit->type = *(const uint32_t *)&source->type;
            unit->spawn.spawnSettings = *(const uint32_t *)&source->settings;
            unit->position.x = source->x;
            unit->position.y = source->y;
            unit->position.z = source->z;
            unit->extra.heading = source->heading;
            result = unit;
            break;
        case 0xE0:
            unit = CreateSmallEntity();
            if (!unit) {
                break;
            }
            unit->flags |= source->flags;
            unit->spawnFlags |= source->spawnFlags;
            *(uint32_t *)&unit->type = *(const uint32_t *)&source->type;
            unit->spawn.spawnSettings = *(const uint32_t *)&source->settings;
            unit->position.x = source->x;
            unit->position.y = source->y;
            unit->position.z = source->z;
            unit->extra.heading = source->heading;
            result = unit;
            break;
        case 0x40:
            body = CreateStageObject();
            if (!body) {
                break;
            }
            body->flags |= source->flags;
            body->spawnFlags |= source->spawnFlags;
            *(uint32_t *)&body->type = *(const uint32_t *)&source->type;
            body->spawn.spawnSettings = *(const uint32_t *)&source->settings;
            coordinate = (uint32_t)source->x << 16;
            body->previousPosition.x.value = coordinate;
            body->position.components.x.value = coordinate;
            coordinate = (uint32_t)source->y << 16;
            body->previousPosition.y.value = coordinate;
            body->position.components.y.value = coordinate;
            coordinate = (uint32_t)source->z << 16;
            body->previousPosition.z.value = coordinate;
            body->position.components.z.value = coordinate;
            body->previousRotation.pitch = 0;
            body->rotation.pitch = 0;
            body->rotation.heading = body->previousRotation.heading = source->heading;
            body->previousRotation.roll = 0;
            body->rotation.roll = 0;
            result = body;
            break;
    }
    return result;
}
