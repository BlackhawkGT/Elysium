#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "entity_helpers.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "frame_counter.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "player_record.h"
#include "player_struct.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "wojigairon.h"
#include "wojigairon_tables.h"
#include "wojigairon_movement.h"
#include "actor_animation_status.h"
#include "struct_copies.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "model_part_transform_views.h"

#define g_playerPosition (g_player.position.coordinates)

#define g_wojigaironLaunchHomingOrbsStatsRow2 (g_wojigaironLaunchHomingOrbsStatsRows[2])

typedef struct {
    short x, y, z, pad;
} PaddedPoint;

/* 0x800EFB68 */
void Wojigairon_SaulKadaWindows_Variant2_PaceUntilPlayerAtWindow(Actor *self)
{
    WojigaironData *data = (WojigaironData *)&self->data;

    switch (self->phase) {
        case 0:
        case 2:
            if (self->animationEvents & 1) {
                data->headHitData.windows.timer = 4;
                data->headHitData.windows.flags |= WOJIGAIRON_HOLD_ANIMATION;
                data->headHitData.windows.savedPhase = self->phase;
                self->phase = 1;
                break;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -178);
            if (self->phase == 0) {
                if (self->subPhase == 0) {
                    if (IsInCellArea(&self->position.coordinates, &g_wojigaironWindowAreas[self->subPhase]) != 0) {
                        if (data->headHitData.windows.enteredAlone == 0) {
                            if (IsInCellArea(&g_playerPosition, &g_wojigaironWindowAreas[self->subPhase]) != 0) {
                                self->phase = 2;
                            } else {
                                data->headHitData.windows.enteredAlone = 1;
                            }
                        } else {
                            self->phase = 2;
                        }
                    } else {
                        data->headHitData.windows.enteredAlone = 0;
                    }
                } else {
                    if (IsInCellArea(&self->position.coordinates, &g_wojigaironWindowAreas[self->subPhase]) != 0) {
                        if (data->headHitData.windows.enteredAlone == 0) {
                            if (IsInCellArea(&g_playerPosition, &g_wojigaironWindowAreas[self->subPhase]) != 0) {
                                self->phase = 2;
                            } else {
                                data->headHitData.windows.enteredAlone = 1;
                            }
                        } else {
                            self->phase = 2;
                        }
                    } else {
                        data->headHitData.windows.enteredAlone = 0;
                    }
                }
            } else if (data->headHitData.windows.enteredAlone == 0) {
                if (self->subPhase == 0) {
                    if (self->animationFrame == 59) {
                        self->animation = 64;
                        data->headHitData.windows.animationStartFrame = 0;
                        self->step = 1;
                        self->phase = 0;
                        StartCameraShakeAt(8192, 1024, 256, 4096, &self->position.coordinates);
                    }
                } else if (self->animationFrame == 12) {
                    self->animation = 67;
                    data->headHitData.windows.animationStartFrame = 0;
                    self->step = 1;
                    self->phase = 0;
                    StartCameraShakeAt(8192, 1024, 256, 4096, &self->position.coordinates);
                }
            } else {
                if (self->subPhase == 0) {
                    if (self->position.components.x.parts.units >= 4750) {
                        self->position.components.x.parts.units = 4750;
                        data->headHitData.windows.flags |= WOJIGAIRON_AT_TRACK_END;
                    }
                } else if (self->position.components.x.parts.units <= -3214) {
                    self->position.components.x.parts.units = -3214;
                    data->headHitData.windows.flags |= WOJIGAIRON_AT_TRACK_END;
                }
                if (data->headHitData.windows.flags & WOJIGAIRON_AT_TRACK_END) {
                    self->phase = 6;
                }
            }
            break;
        case 1:
            if (data->headHitData.windows.timer == 0) {
                self->phase = data->headHitData.windows.savedPhase--;
                data->headHitData.windows.flags &= ~WOJIGAIRON_HOLD_ANIMATION;
            } else {
                data->headHitData.windows.timer--;
            }
            break;
        case 3:
            if (self->subPhase == 0) {
                self->rotation.heading = (self->rotation.heading + 16) & ANGLE_MASK;
                if (self->rotation.heading == ANGLE_90) {
                    self->subPhase = 1;
                    self->phase = 7;
                }
            } else {
                self->rotation.heading = (self->rotation.heading - 16) & ANGLE_MASK;
                if (self->rotation.heading == ANGLE_270) {
                    self->subPhase = 0;
                    self->phase = 7;
                }
            }
            break;
        case 4:
            if (((uint32_t)Wojigairon_PickAnimationBySide(self, 0, 0) << 24) == 0) {
                Wojigairon_SaulKadaWindows_SetAnimationAndMove(self, 0xff, -1584, 0);
                self->phase = 5;
                self->spawn.settings.spawnSetting = 7;
                self->spawn.settings.spawnSetting2 = self->animation;
                self->spawn.settings.spawnSetting4 = 0;
                self->spawn.settings.spawnSetting3 = 0;
            }
            break;
        case 5:
            if ((signed char)self->animationStatus < 0) {
                self->phase = self->spawn.settings.spawnSetting;
                /* The distance setting is signed and counts 16-unit steps. */
                if (*(signed char *)&self->spawn.settings.spawnSetting4 != 0) {
                    Wojigairon_SaulKadaWindows_SetAnimationAndMove(
                        self, self->spawn.settings.spawnSetting2,
                        -(int)(signed char)self->spawn.settings.spawnSetting4 * 16, self->spawn.settings.spawnSetting3);
                } else if ((signed char)self->spawn.settings.spawnSetting2 != self->animation) {
                    self->animation = self->spawn.settings.spawnSetting2;
                    data->headHitData.windows.animationStartFrame = self->spawn.settings.spawnSetting3;
                }
            }
            break;
        case 6:
        case 7:
            if ((signed char)self->animationStatus < 0) {
                data->headHitData.windows.flags &= ~WOJIGAIRON_AT_TRACK_END;
                if (self->phase == 6) {
                    self->phase = 3;
                } else {
                    self->phase = 0;
                }
            }
            break;
        case 8:
            self->step = 1;
            self->phase = 0;
            break;
    }
    if (self->animationEvents & 0x20) {
        StartCameraShakeAt(8192, 1024, 256, 4096, &self->position.coordinates);
    }
}

/* 0x800EB37C */
void Wojigairon_SprayFlameAtPlayer(Actor *self)
{
    short partPoint[4];
    short muzzle[4];
    SceneObject *shot;
    uint32_t random;
    uint32_t seed;
    int pitchJitter;
    int headingJitter;
    short headTurn;
    WojigaironData *data = (WojigaironData *)&self->data;
    switch (self->phase) {
        case 0:
            if (*(signed char *)&self->animationStatus < 0) {
                self->animation = 18;
                data->animationStartFrame = 0;
                self->subPhase = 0;
                self->phase++;
                data->debrisRounds = 10;
                return;
            }
            break;
        case 1:
            if (*(signed char *)&self->animationStatus < 0) {
                if (data->debrisRounds != 0) {
                    data->debrisRounds--;
                } else {
                    self->animation = 19;
                    data->animationStartFrame = 0;
                    self->phase++;
                }
                return;
            }
            if ((signed char)data->debrisRounds < 6 &&
                ((uint32_t)Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80) << 24) == 0) {
                data->debrisRounds = 0;
            }
            Wojigairon_AimPitchAtPlayer(self);
            Wojigairon_TurnHeadTowardPlayer(self);
            if ((self->animationEvents & 0x10) != 0) {
                self->subPhase = 1;
            }
            if (self->subPhase != 0) {
                seed = g_randomSeed;
                random = NEXT_RANDOM_SEED2(seed);
                g_randomSeed = random;
                pitchJitter = g_wojigaironShotJitter[random & 3];
                g_randomSeed = NEXT_RANDOM_SEED2(random);
                headingJitter = g_wojigaironShotJitter[g_randomSeed & 3];
                shot = CreateStageObject();
                if (shot != 0) {
                    shot->flags = 1;
                    shot->type = 5;
                    shot->variant = 0;
                    shot->spawnFlags |= 2;
                    partPoint[0] = 0;
                    partPoint[1] = 0;
                    partPoint[2] = -128;
                    TransformPointByModelPart(self, 3, partPoint, muzzle);
                    shot->position.components.x.parts.units = muzzle[0];
                    shot->position.components.y.parts.units = muzzle[1];
                    shot->position.components.z.parts.units = muzzle[2];
                    shot->rotation.pitch = self->moveHeading + pitchJitter;
                    shot->rotation.heading = self->rotation.heading + data->headTurn + headingJitter;
                    shot->rotation.roll = self->rotation.roll;
                    if (self->statsRow != 0) {
                        shot->spawn.values.spawnValue =
                            g_entityStats[self->type][g_wojigaironSprayFlameAtPlayerStatsRows[self->statsRow] * 2 + 1]
                                .reputationCost;
                    } else if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON) == 0) {
                        shot->spawn.values.spawnValue =
                            g_entityStats[self->type][g_wojigaironSprayFlameAtPlayerStatsRows[self->statsRow] * 2]
                                .reputationCost;
                    } else {
                        shot->spawn.values.spawnValue =
                            g_entityStats[self->type][g_wojigaironSprayFlameAtPlayerStatsRows[self->statsRow] * 2 + 1]
                                .reputationCost;
                    }
                    shot->spawn.settings.spawnSetting3 = (g_frameCounter & 2) >> 1;
                    shot->spawn.settings.spawnSetting4 = 0x18;
                    shot->velocity.z = -1920;
                    shot->sizeGrowthData.sizeGrowth = 16;
                    shot->moveHeading = 96;
                    return;
                }
            }
            break;
        case 2:
            if (*(signed char *)&self->animationStatus < 0) {
                self->animation = 11;
                data->animationStartFrame = 0;
                self->phase++;
                return;
            }
            headTurn = data->headTurn;
            if (headTurn < 0) {
                headTurn += 8;
                data->headTurn = headTurn;
                if (headTurn >= 0) {
                    data->headTurn = 0;
                    return;
                }
            } else {
                data->headTurn = headTurn - 8;
                if ((short)(headTurn - 8) <= 0) {
                    data->headTurn = 0;
                    return;
                }
            }
            break;
        case 3:
            self->step = 5;
            self->phase = 2;
            self->subPhase = 0;
            data->headTurn = 0;
            break;
    }
}

signed char g_wojigaironShotJitter[4] = {
    0,
    -32,
    0,
    32,
};

CellArea g_wojigaironWindowAreas[2] = {
    { 4, -3, 2, 6 },
    { -4, -3, 2, 6 },
};

int16_t g_wojigaironWindowTurnByFrame[48] = {
    32, 32, 32, 32, 32, 27, 36, 78, 46, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32,
    32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32,
};

/* 0x800E9B7C */
void Wojigairon_LaunchHomingOrbs(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    EntityStats *stats;
    SceneObject *shot;
    WojigaironData *data;
    struct {
        PaddedShortVector partPoint;
        PaddedShortVector spot;
    } points;
    uint32_t spreadSeed, pitchSeed, spread, speedSeed;
    signed char i;
    data = WOJIGAIRON_DATA(self);
    if (self->statsRow == 2) {
        stats = &g_entityStats[self->type][g_wojigaironLaunchHomingOrbsStatsRows[self->statsRow] * 2 + 1];
    } else if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON)) {
        stats = &g_entityStats[self->type][g_wojigaironLaunchHomingOrbsStatsRows[self->statsRow] * 2];
    } else {
        stats = &g_entityStats[self->type][g_wojigaironLaunchHomingOrbsStatsRows[self->statsRow] * 2 + 1];
    }
    switch (self->phase) {
        case 0:
            self->animation = 33;
            data->animationStartFrame = 0;
            self->phase++;
            data->timer = 30;
            break;
        case 1:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                if (data->timer == 0) {
                    self->animation = 34;
                    data->animationStartFrame = 0;
                    self->subPhase = 0;
                    self->phase++;
                    data->timer = 10;
                } else {
                    data->timer--;
                    Wojigairon_EaseRotationToZero(self);
                    return;
                }
            }
            break;
        case 2:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                if (self->subPhase == 0) {
                    PlaySoundAt(SOUND_WOJIGAIRON_ORB_LAUNCH, &self->position.coordinates);
                    for (i = 0; i < 4; i++) {
                        shot = CreateStageObject();
                        if (shot != 0) {
                            shot->flags = 1;
                            shot->type = 0x1a;
                            shot->variant = 0;
                            shot->spawnFlags |= 2;
                            if (!(i & 2)) {
                                points.partPoint.x = -32;
                                points.partPoint.y = -64;
                                points.partPoint.z = -64;
                                TransformPointByModelPart(self, 13, &points.partPoint, &points.spot);
                            } else {
                                points.partPoint.x = 32;
                                points.partPoint.y = -64;
                                points.partPoint.z = -64;
                                TransformPointByModelPart(self, 16, &points.partPoint, &points.spot);
                            }
                            shot->position.coordinates.x.parts.units = points.spot.x;
                            shot->position.coordinates.y.parts.units = points.spot.y;
                            shot->position.coordinates.z.parts.units = points.spot.z;
                            spreadSeed = NEXT_RANDOM_SEED2(g_randomSeed);
                            pitchSeed = NEXT_RANDOM_SEED2(spreadSeed);
                            speedSeed = NEXT_RANDOM_SEED2(pitchSeed);
                            g_randomSeed = speedSeed;
                            shot->rotation.pitch = ((pitchSeed & 0x7fc0) >> 6) - 384;
                            spread = (spreadSeed & 0x1ff) * 2 - 512;
                            shot->rotation.heading = self->rotation.heading + spread;
                            shot->rotation.roll = 0;
                            shot->velocity.x = 0;
                            shot->velocity.y = 0;
                            shot->velocity.z = -(((speedSeed & 0xff0) >> 4) + 128);
                            shot->acceleration.z = 0;
                            shot->acceleration.y = 0;
                            shot->acceleration.x = 0;
                            shot->spawn.settings.spawnSetting = stats->shotDamage;
                        }
                    }
                    self->subPhase++;
                }
                if (data->timer == 0) {
                    self->animation = 35;
                    data->animationStartFrame = 0;
                    self->phase++;
                } else {
                    data->timer--;
                }
            }
            break;
        case 3:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->animation = 0;
                data->animationStartFrame = 0;
                self->step = 0;
                self->phase = 6;
                self->subPhase = 0;
            }
            break;
    }
    Wojigairon_EaseRotationToZero(self);
}
