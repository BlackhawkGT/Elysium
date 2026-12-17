#include "frame_counter.h"
#include "scalar_types.h"
#include "entity.h"
#include "entity_stats.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "wojigairon.h"
#include "wojigairon_attack_tables.h"
#include "wojigairon_movement.h"
#include "entity_helpers.h"
#include "character_attack_tables.h"
#include "actor_animation_status.h"
#include "player_struct.h"
#include "struct_copies.h"
#include "flag_names.h"
#include "random.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "model_part_transform_views.h"

/* 0x800EA134 */
void Wojigairon_StompTowardPlayerReleasingOrbs(Actor *self)
{
    EntityStats *stats;
    SceneObject *orb = 0;
    WojigaironData *data;
    EntityPosition spot;
    PaddedShortVector off;
    PaddedShortVector out;
    signed char n;
    int heading;
    data = WOJIGAIRON_DATA(self);
    if (self->statsRow == 2) {
        stats = &g_entityStats[self->type][g_wojigaironStompTowardPlayerReleasingOrbsStatsRows[self->statsRow] * 2 + 1];
    } else if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON)) {
        stats = &g_entityStats[self->type][g_wojigaironStompTowardPlayerReleasingOrbsStatsRows[self->statsRow] * 2];
    } else {
        stats = &g_entityStats[self->type][g_wojigaironStompTowardPlayerReleasingOrbsStatsRows[self->statsRow] * 2 + 1];
    }
    switch (self->phase) {
        case 0:
            if (self->animationEvents & 1) {
                data->timer = 4;
                data->status |= WOJIGAIRON_HOLD_ANIMATION;
                self->phase++;
                break;
            }
            if (IsInCellArea(&g_player.position.coordinates, g_wojigaironStompTowardPlayerReleasingOrbsAlertCells)) {
                if ((self->animationEvents & 2) == 0) {
                    if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 3072) {
                        if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80)) {
                            if (Wojigairon_SetAnimationFromContact(self, 5, 0) == 0) {
                                self->phase = 13;
                                self->subPhase = 0;
                                self->spawn.settings.spawnSetting = 2;
                                self->spawn.settings.spawnSetting2 = self->animation;
                                self->spawn.settings.spawnSetting4 = 0;
                                self->spawn.settings.spawnSetting3 = 0;
                                data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                                break;
                            }
                        } else if (Wojigairon_SetAnimationFromContact(self, 5, 0) == 0) {
                            self->phase = 4;
                            self->subPhase = 0;
                            self->spawn.settings.spawnSetting = 9;
                            self->spawn.settings.spawnSetting2 = 0x2b;
                            self->spawn.settings.spawnSetting3 = 0;
                            self->spawn.settings.spawnSetting4 = 0;
                            data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                            break;
                        }
                    }
                    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                    TurnEntityToward((EntityBody *)self, heading, 8);
                    MoveEntityLocal((EntityBody *)self, 0, 0, -676);
                }
            } else {
                spot = PickPointForPlayerArea();
                if ((self->animationEvents & 2) == 0) {
                    if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 3072) {
                        if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80)) {
                            if (Wojigairon_SetAnimationFromContact(self, 5, 0) == 0) {
                                self->phase = 13;
                                self->subPhase = 0;
                                self->spawn.settings.spawnSetting = 2;
                                self->spawn.settings.spawnSetting2 = self->animation;
                                self->spawn.settings.spawnSetting4 = 0;
                                self->spawn.settings.spawnSetting3 = 0;
                                data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                                break;
                            }
                        } else if (Wojigairon_SetAnimationFromContact(self, 5, 0) == 0) {
                            self->phase = 4;
                            self->subPhase = 0;
                            self->spawn.settings.spawnSetting = 9;
                            self->spawn.settings.spawnSetting2 = 0x2b;
                            self->spawn.settings.spawnSetting3 = 0;
                            self->spawn.settings.spawnSetting4 = 0;
                            data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                            break;
                        }
                    }
                    if (GetDistanceXZ(&spot, &self->position.coordinates) < 768) {
                        if (Wojigairon_SetAnimationFromContact(self, 5, 0) == 0) {
                            self->phase = 13;
                            self->spawn.settings.spawnSetting = 10;
                            self->spawn.settings.spawnSetting2 = 0xb;
                            self->spawn.settings.spawnSetting4 = 0;
                            data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                            break;
                        }
                    } else {
                        heading = GetHeadingTo(&spot, &self->position.coordinates);
                        TurnEntityToward((EntityBody *)self, heading, 16);
                        MoveEntityLocal((EntityBody *)self, 0, 0, -676);
                    }
                }
            }
            data->shotCount = 0;
            for (n = 0; n < 32; n++) {
                if ((signed char)g_objects[n].flags != 0 && g_objects[n].type == 0x1a)
                    data->shotCount++;
            }
            if ((g_frameCounter & 0x3f) == 0 && (signed char)data->shotCount < 8) {
                PlaySoundAt(SOUND_WOJIGAIRON_ORB_LAUNCH, &self->position.coordinates);
                for (n = 0; n < 4; n++) {
                    orb = CreateStageObject();
                    if (orb != 0) {
                        uint32_t spreadSeed, pitchSeed, spread, speedSeed;
                        orb->flags = 1;
                        orb->type = 0x1a;
                        orb->variant = 0;
                        orb->spawnFlags |= 2;
                        if ((n & 2) == 0) {
                            off.x = -32;
                            off.y = -64;
                            off.z = -64;
                            TransformPointByModelPart(self, 13, &off, &out);
                        } else {
                            off.x = 32;
                            off.y = -64;
                            off.z = -64;
                            TransformPointByModelPart(self, 16, &off, &out);
                        }
                        orb->position.coordinates.x.parts.units = out.x;
                        orb->position.coordinates.y.parts.units = out.y;
                        orb->position.coordinates.z.parts.units = out.z;
                        spreadSeed = NEXT_RANDOM_SEED2(g_randomSeed);
                        pitchSeed = NEXT_RANDOM_SEED2(spreadSeed);
                        speedSeed = NEXT_RANDOM_SEED2(pitchSeed);
                        g_randomSeed = speedSeed;
                        orb->rotation.pitch = ((pitchSeed & 0x7fc0) >> 6) - 384;
                        spread = (spreadSeed & 0x1ff) * 2 - 512;
                        orb->rotation.heading = self->rotation.heading + spread;
                        orb->rotation.roll = 0;
                        orb->velocity.x = 0;
                        orb->velocity.y = 0;
                        orb->velocity.z = -(((speedSeed & 0xff0) >> 4) + 128);
                        orb->acceleration.z = 0;
                        orb->acceleration.y = 0;
                        orb->acceleration.x = 0;
                        orb->spawn.settings.spawnSetting = stats->shotDamage;
                    }
                }
            }
            break;
        case 1:
        case 8:
            if (data->timer == 0) {
                self->phase--;
                data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                break;
            }
            data->timer--;
            break;
        case 2:
            if ((uint32_t)GetDistance3D(&g_player.position.coordinates, &self->position.coordinates) < 3072) {
                if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80) == 0) {
                    if (ACTOR_ANIMATION_STATUS(self) < 0) {
                        self->phase = 9;
                        self->subPhase = 0;
                        self->animation = 0x2b;
                        data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                        data->animationStartFrame = 0;
                    }
                    break;
                }
                if (Wojigairon_SetAnimationFromContact(self, -1, 0) == 0) {
                    Wojigairon_ChooseNextAction(self);
                }
                break;
            } else if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80)) {
                self->phase = 6;
                break;
            }
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->phase = 9;
                self->subPhase = 0;
                self->animation = 0x2b;
                data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                data->animationStartFrame = 0;
            }
            break;
        case 13:
            if (self->animationEvents & 2)
                self->subPhase = 1;
            if (self->animationEvents & 0x10)
                self->subPhase = 0;
            if (self->subPhase == 0) {
                if (IsInCellArea(&g_player.position.coordinates,
                                 g_wojigaironStompTowardPlayerReleasingOrbsAlertCells)) {
                    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                    TurnEntityToward((EntityBody *)self, heading, 8);
                    MoveEntityLocal((EntityBody *)self, 0, 0, -676);
                } else {
                    spot = PickPointForPlayerArea();
                    heading = GetHeadingTo(&spot, &self->position.coordinates);
                    TurnEntityToward((EntityBody *)self, heading, 16);
                    MoveEntityLocal((EntityBody *)self, 0, 0, -676);
                }
            }
        case 4:
            if (ACTOR_ANIMATION_STATUS(self) >= 0)
                break;
            self->phase = self->spawn.settings.spawnSetting;
            if ((signed char)self->spawn.settings.spawnSetting4 != 0) {
                Wojigairon_SetAnimationAndMove(self, self->spawn.settings.spawnSetting2,
                                               -(signed char)self->spawn.settings.spawnSetting4 * 16,
                                               self->spawn.settings.spawnSetting3);
                break;
            }
            if ((signed char)self->spawn.settings.spawnSetting2 != self->animation) {
                self->animation = self->spawn.settings.spawnSetting2;
                data->animationStartFrame = self->spawn.settings.spawnSetting3;
            }
            break;
        case 6:
            Wojigairon_SpawnShotAtPlayer(self);
            if (IsInCellArea(&g_player.position.coordinates, g_wojigaironStompTowardPlayerReleasingOrbsAlertCells)) {
                if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80)) {
                    if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 3072) {
                        if (self->animation == 0x2c) {
                            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                                Wojigairon_ChooseNextAction(self);
                                break;
                            }
                        } else if (Wojigairon_SetAnimationFromContact(self, -1, 0) == 0) {
                            Wojigairon_ChooseNextAction(self);
                            break;
                        }
                    }
                } else if (ACTOR_ANIMATION_STATUS(self) < 0) {
                    self->phase = 9;
                    self->subPhase = 0;
                    self->animation = 0x2b;
                    data->animationStartFrame = 0;
                    data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                    break;
                }
                if (Wojigairon_SetAnimationFromContact(self, 6, 0) == 0) {
                    self->phase = 13;
                    self->subPhase = 1;
                    self->spawn.settings.spawnSetting = 0;
                    self->spawn.settings.spawnSetting2 = 2;
                    self->spawn.settings.spawnSetting3 = 15;
                    self->spawn.settings.spawnSetting4 = 0;
                    data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                }
                break;
            } else {
                if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80) &&
                    GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 3072 &&
                    Wojigairon_SetAnimationFromContact(self, -1, 0) == 0) {
                    Wojigairon_ChooseNextAction(self);
                    break;
                }
                spot = PickPointForPlayerArea();
                if (GetDistanceXZ(&spot, &self->position.coordinates) > 1536) {
                    if (Wojigairon_SetAnimationFromContact(self, 6, 0) == 0) {
                        self->phase = 13;
                        self->subPhase = 1;
                        self->spawn.settings.spawnSetting = 0;
                        self->spawn.settings.spawnSetting2 = 2;
                        self->spawn.settings.spawnSetting3 = 15;
                        self->spawn.settings.spawnSetting4 = 0;
                        data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                    }
                    break;
                }
                if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 3072) {
                    if (ACTOR_ANIMATION_STATUS(self) < 0) {
                        self->phase = 9;
                        self->subPhase = 0;
                        self->animation = 0x2b;
                        data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                        data->animationStartFrame = 0;
                    }
                    break;
                }
                if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80)) {
                    self->animation = 0x11;
                    data->animationStartFrame = 0;
                    self->step = 8;
                    self->phase = 0;
                    self->subPhase = 0;
                    break;
                }
                if (ACTOR_ANIMATION_STATUS(self) < 0) {
                    self->phase = 9;
                    self->subPhase = 0;
                    self->animation = 0x2b;
                    data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                    data->animationStartFrame = 0;
                }
                break;
            }
            break;
        case 7:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->phase = 6;
                data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                break;
            }
            MoveEntityLocal((EntityBody *)self, 0, 0, 162);
            break;
        case 9:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->phase = 10;
                self->subPhase = 0;
                if (Wojigairon_GetTurnStartFrame(self)) {
                    self->animation = 0x2d;
                    data->animationStartFrame = 0;
                } else {
                    self->animation = 0x2e;
                    data->animationStartFrame = 0;
                }
                break;
            }
            MoveEntityLocal((EntityBody *)self, 0, 0, -162);
            break;
        case 10:
            if (self->animationFrame == 26) {
                if (data->status & WOJIGAIRON_HOLD_ANIMATION) {
                    if (data->timer != 0) {
                        data->timer--;
                    } else {
                        data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                    }
                } else {
                    data->status |= WOJIGAIRON_HOLD_ANIMATION;
                    data->timer = 4;
                }
            } else {
                if ((self->animationEvents & 2) == 0) {
                    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                    TurnEntityToward((EntityBody *)self, heading, 20);
                }
                if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80)) {
                    if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 3072) {
                        if (ACTOR_ANIMATION_STATUS(self) < 0) {
                            self->phase = 11;
                            self->animation = 0x2c;
                            data->animationStartFrame = 0;
                            break;
                        }
                    } else if (ACTOR_ANIMATION_STATUS(self) < 0) {
                        self->phase = 7;
                        data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                        self->animation = 0x2c;
                        data->animationStartFrame = 0;
                    }
                }
            }
            data->shotCount = 0;
            for (n = 0; n < 32; n++) {
                if ((signed char)g_objects[n].flags != 0 && g_objects[n].type == 0x1a)
                    data->shotCount++;
            }
            if ((g_frameCounter & 0x3f) == 0 && (signed char)data->shotCount < 8) {
                PlaySoundAt(SOUND_WOJIGAIRON_ORB_LAUNCH, &self->position.coordinates);
                for (n = 0; n < 4; n++) {
                    orb = CreateStageObject();
                    if (orb != 0) {
                        uint32_t spreadSeed, pitchSeed, spread, speedSeed;
                        orb->flags = 1;
                        orb->type = 0x1a;
                        orb->variant = 0;
                        orb->spawnFlags |= 2;
                        if ((n & 2) == 0) {
                            off.x = -32;
                            off.y = -64;
                            off.z = -64;
                            TransformPointByModelPart(self, 13, &off, &out);
                        } else {
                            off.x = 32;
                            off.y = -64;
                            off.z = -64;
                            TransformPointByModelPart(self, 16, &off, &out);
                        }
                        orb->position.coordinates.x.parts.units = out.x;
                        orb->position.coordinates.y.parts.units = out.y;
                        orb->position.coordinates.z.parts.units = out.z;
                        spreadSeed = NEXT_RANDOM_SEED2(g_randomSeed);
                        pitchSeed = NEXT_RANDOM_SEED2(spreadSeed);
                        speedSeed = NEXT_RANDOM_SEED2(pitchSeed);
                        g_randomSeed = speedSeed;
                        orb->rotation.pitch = ((pitchSeed & 0x7fc0) >> 6) - 384;
                        spread = (spreadSeed & 0x1ff) * 2 - 512;
                        orb->rotation.heading = self->rotation.heading + spread;
                        orb->rotation.roll = 0;
                        orb->velocity.x = 0;
                        orb->velocity.y = 0;
                        orb->velocity.z = -(((speedSeed & 0xff0) >> 4) + 128);
                        orb->acceleration.z = 0;
                        orb->acceleration.y = 0;
                        orb->acceleration.x = 0;
                        orb->spawn.settings.spawnSetting = stats->shotDamage;
                    }
                }
            }
            break;
        case 11:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                Wojigairon_ChooseNextAction(self);
                break;
            }
            MoveEntityLocal((EntityBody *)self, 0, 0, 162);
            break;
    }
    if (self->phase != 11 && (data->status & WOJIGAIRON_LIFE_RAN_OUT) == 0 &&
        IsInCellArea(&self->position.coordinates, g_wojigaironStompTowardPlayerReleasingOrbsArenaCells) == 0) {
        self->position.coordinates = self->previousPosition;
    }
    if (self->animationEvents & 0x20) {
        StartCameraShakeAt(8192, 1024, 256, 4096, &self->position.coordinates);
        PlaySoundAt(SOUND_WOJIGAIRON_STOMP, orb != 0 ? &orb->position.coordinates : &g_emptyEntity.position.coordinates);
    }
    Wojigairon_AimPitchAtPlayer(self);
    Wojigairon_TurnHeadTowardPlayer(self);
}
