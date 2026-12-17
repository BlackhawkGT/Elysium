#include "angles.h"
#include "message_ids.h"
#include "random.h"
#include "struct_copies.h"
#include "effects_small.h"
#include "entity.h"
#include "manda_ruins_b_steps.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "defense_platform_spawner_controls.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player.h"
#include "calinca_tundra_stage.h"
#include "map_piece.h"
#include "player_struct.h"
#include "stage_functions.h"
#include "flag_names.h"
#include "main_resource_bits.h"
#include "main_resource_slots.h"

/* 0x800FE9A4 */
void SpawnFrongelGroup(SmallSpawnerData *group, int spawnSetting)
{
    Actor *actor;
    unsigned i;
    short *spot;
    spot = g_mandaRuinsBFrongelSpots[group->timer2Data.signals.signal][0];
    i = 3;
    do {
        actor = SpawnFrongel(spot[0], spot[1], spawnSetting, i);
        if (actor != 0) {
            group->extra.actorIndices[i] = actor->index + -0x1f;
        }
        spot += 2;
    } while (i-- > 0);
}

/* 0x800FEA34 */
void SpawnMissingFrongelGroup(SmallSpawnerData *group, int spawnSetting)
{
    uint32_t present;
    Actor *actor;
    unsigned i;
    short *spot;
    spot = g_mandaRuinsBFrongelSpots[group->timer2Data.signals.signal][0];
    present = group->timer2Data.signals.waitTimer;
    i = 3;
    do {
        if ((present >> i & 1) == 0) {
            actor = SpawnFrongel(spot[0], spot[1], spawnSetting, i);
            if (actor != 0) {
                group->extra.actorIndices[i] = actor->index + -0x1f;
            }
        }
        spot += 2;
    } while (i-- > 0);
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

/* 0x800FEF40 */
void MandaRuinsBSpawner_SpawnFrongelsAroundPlayer(SmallEntity *self)
{
    SmallSpawnerData *data = SMALL_SPAWNER_DATA(self);
    Player *player = &g_player;
    uint32_t nextSeed;
    Actor *actor;
    int x;
    int z;
    int angle;
    LongVector rotated;
    switch (self->phase) {
        case 0:
            data->timer2Data.signals.signal = 6;
            ENTITY_START_PHASE(self, 1);
            SetGameFlag(FLAG_MANDA_RUINS_B_FRONGEL_AMBUSH_DONE);
        case 1:
            x = player->position.components.x.value;
            z = player->position.components.z.value;
            angle = player->rotation.heading - 256;
            nextSeed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
            angle += nextSeed & 0x1ff;
            g_randomSeed = (nextSeed * 2 + (nextSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
            RotateVectorY(&rotated, angle, 0, 0, -g_mandaRuinsBSpawnDistances[g_randomSeed & 0xf]);
            x += rotated.x;
            z += rotated.z;
            if (x < -0x3000000) {
                x = -0x3000000;
            }
            if (x > 0x5000000) {
                x = 0x5000000;
            }
            if (z < -0x4000000) {
                z = -0x4000000;
            }
            if (z > 0x4000000) {
                z = 0x4000000;
            }
            actor = CreateActor();
            if (actor != 0) {
                actor->flags = 3;
                actor->type = 0x31;
                actor->subtype = 1;
                actor->variant = 0x10;
                actor->position.components.x.value = x;
                actor->spawnFlags |= 2;
                actor->position.components.y.value = -0x4800000;
                actor->position.components.z.value = z;
                nextSeed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
                g_randomSeed = nextSeed;
                actor->rotation.heading = nextSeed & ANGLE_MASK;
                TrackCountingSpawn(actor, 0x3f - data->timer2Data.signals.signal);
            }
            data->timer2Data.signals.waitTimer =
                ((g_randomSeed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR) & 1) + 1;
            ENTITY_START_PHASE(self, 2);
            if (--data->timer2Data.signals.signal == 0) {
                ENTITY_START_PHASE(self, 3);
                return;
            }
        case 2:
            if (--data->timer2Data.signals.waitTimer == 0) {
                ENTITY_START_PHASE(self, 1);
            }
    }
    if (GetTriggerGroup() < 0) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EEA1C */
void SpawnRollInCalincaTundra(SmallEntity *spawner)
{
    Actor *roll;
    ZeroWordRange(&spawner->data, &spawner->data.words[1]);
    if (g_storyProgress != 0 || IsGameFlagSet(0x5e2) != 0) {
        int cellIndex = g_mapCellCountX * (59 - g_mapCellMinZ) + 89;
        SetMapPieceState(g_mapCells[cellIndex - g_mapCellMinX].attribute, 1);
    } else if (IsGameFlagSet(0x5e1) != 0) {
        int cellIndex = g_mapCellCountX * (59 - g_mapCellMinZ) + 89;
        SetMapPieceState(g_mapCells[cellIndex - g_mapCellMinX].attribute, 1);
        SpawnAndPlaceActor(&g_calincaRollSettings, &g_calincaRollSettings.x, &roll);
        if (g_player.position.components.x.parts.units == 13824 &&
            g_player.position.components.z.parts.units == -4864) {
            if (IsGameFlagSet(FLAG_ROLL_KNOCKED_OUT_IN_THIS_STORY_PART) != 0) {
                NEXT_RANDOM2();
                switch (g_randomSeed & 3) {
                    case 0:
                        roll->position.components.x.parts.units = -512;
                        roll->position.components.z.parts.units = -3328;
                        roll->rotation.heading = 3328;
                        break;
                    case 1:
                        roll->position.components.x.parts.units = 5735;
                        roll->position.components.z.parts.units = -4867;
                        roll->rotation.heading = 1328;
                        break;
                    case 2:
                        roll->position.components.x.parts.units = 6912;
                        roll->position.components.z.parts.units = -1792;
                        roll->rotation.heading = 0;
                        break;
                    case 3:
                        roll->position.components.x.parts.units = -7680;
                        roll->position.components.z.parts.units = -6912;
                        roll->rotation.heading = ANGLE_225;
                        break;
                }
            } else {
                roll->position.components.x.parts.units = 13680;
                roll->position.components.z.parts.units = -4864;
                roll->rotation.heading = ANGLE_270;
                BeginDialogueWithEntity((EntityBody *)roll, 0, 0, MESSAGE_CALINCA_TUNDRA_A_LETS_HURRY);
            }
        } else if (g_player.position.components.x.parts.units == 12288 &&
                   g_player.position.components.z.parts.units == -2304) {
            roll->position.components.x.parts.units = 12160;
            roll->position.components.z.parts.units = -2304;
            roll->rotation.heading = ANGLE_270;
        }
    }
    ENTITY_START_STATE(spawner, 1);
    SetSpawnerKindsEnabled(2, 0);
    SwitchEncountersByPlayerX(spawner);
}
