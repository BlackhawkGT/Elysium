#include "angles.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "common_unit_work.h"
#include "controller.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "face_animation.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "jagd_krabbe.h"
#include "main_tables.h"
#include "map_piece.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_state_views.h"
#include "player_hit_views.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "random.h"
#include "render_data.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "sera.h"
#include "servbot.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "player_struct.h"
#include "servbot_pokte_callbacks.h"
#include "townsperson_idle.h"
#include "servbot_helpers.h"
#include "servbot_blinks.h"
#include "servbot_tundra_motion.h"
#include "walk_routes.h"
#include "servbot_route_callbacks.h"
#include "servbot_cutscene.h"
#include "player.h"
#include "servbot_tundra_dispatch.h"
#include "servbot_thrower_callbacks.h"
#include "servbot_sulphur_bottom.h"
#include "servbot_ending.h"
#include "actor_state_views.h"
#include "controller_views.h"
#include "stage_event_state.h"
#include "hit_record.h"
#include "game_records.h"
#include "actor_animation_status.h"
#include "stage_functions.h"
#include "entity_dispatch.h"
#include "reaverbot_functions.h"
#include "sound_names.h"
#include "character_attack_tables.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "model_part_transform_views.h"
#include "zimmerman_glyde_gun.h"

/* 0x800EB9A4 */
void UpdateServbot_Thrower(Actor *self)
{
    ServbotThrowerData *hitData;
    self->previousAnimation = self->animation;
    hitData = SERVBOT_THROWER_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_servbotThrowerStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
        }
        hitData->hit.x = self->previousPosition.x.parts.units;
        hitData->hit.z = self->previousPosition.z.parts.units;
        hitData->hit.flags = 0;
        AddHitSphere(&GetModelPartPosition(self, 0)->x, &hitData->hit, ((uint32_t)self->index << 24 | 0x408008),
                     0x20000);
        AddShadow((EntityBody *)self, 48, 256, 0);
    }
}

/* 0x800EBC68 */
void UpdateServbot_CalincaTundra(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_servbotCalincaTundraStates[self->state](self);
    if (self->animation == self->previousAnimation) {
        if (self->variant != 0) {
            StepPrimaryAnimation(self);
            return;
        }
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
    }
}

/* 0x800EB698 */
void Servbot_CheckFacingNearby(Actor *self, ServbotData *data)
{
    int value;
    uint32_t heading;
    short selfPosition[4];
    short partnerPosition[4];
    GetEntityPositionSnapped((uint32_t)self->index, selfPosition);
    GetEntityPositionSnapped((uint32_t)data->lookTarget, partnerPosition);
    value = GetDistanceXZShort(selfPosition, partnerPosition);
    if (value < 512) {
        heading = GetHeadingToShort(partnerPosition, selfPosition);
        value = ShortestAngleDelta12((int)self->rotation.heading, (int)heading);
        if (value + 256U < 512) {
            data->lookMode = 5;
        }
    }
}

/* 0x800ECE24 */
uint32_t BounceServbot(Actor *self, uint32_t heading)
{
    if ((SERVBOT_DATA(self)->contact & SERVBOT_CONTACT_BOUNCE) != 0) {
        PlaySoundAt(SOUND_BODY_THUD, &self->position.coordinates);
        self->velocity.y = (short)(-(int)self->velocity.y >> 1);
        self->velocity.z >>= 1;
        self->rotation.pitch = 0;
        self->airborne = 1;
        return 1;
    }
    if ((SERVBOT_DATA(self)->contact & SERVBOT_CONTACT_WALL) != 0) {
        PlaySoundAt(SOUND_BODY_THUD, &self->position.coordinates);
    }
    MovePositionAtHeading(&self->position.coordinates, heading, 0, (int)self->velocity.y, (int)self->velocity.z);
    self->velocity.y += self->acceleration.y;
    return 0;
}

/* 0x800ED06C */
void Servbot_CalincaTundra_Variant1_FallOff(Actor *self)
{
    ServbotPerchedData *data = SERVBOT_PERCHED_DATA(self);
    if (self->phase == 0) {
        Servbot_CalincaTundra_CollideAndFollowFloor(self);
        if (data->floorContact & 4) {
            self->velocity.y = -self->velocity.y >> 1;
            self->velocity.z >>= 1;
            self->phase++;
        } else if (self->position.components.y.parts.units > 0) {
            self->velocity.y = -self->velocity.y >> 1;
            self->velocity.z >>= 1;
            self->phase++;
        }
        MovePositionAtHeading(&self->position.coordinates, self->rotation.heading + ANGLE_180, 0, self->velocity.y,
                              self->velocity.z);
        self->velocity.y += self->acceleration.y;
        if (self->velocity.y > 896) {
            self->velocity.y = 896;
        }
    } else if (self->phase == 1) {
        Servbot_CalincaTundra_CollideAndFollowFloor(self);
        if (data->floorContact & 4) {
            self->animation = 17;
            self->phase++;
            data->leaveTimer = 60;
            return;
        }
        if (self->position.components.y.parts.units > 0) {
            self->animation = 17;
            self->phase++;
            data->leaveTimer = 60;
        }
        MovePositionAtHeading(&self->position.coordinates, self->rotation.heading + ANGLE_180, 0, self->velocity.y,
                              self->velocity.z);
        self->velocity.y += self->acceleration.y;
        if (self->velocity.y > 896) {
            self->velocity.y = 896;
        }
    } else if (IsOffScreenAndFar(&self->position.coordinates, 512) != 0) {
        if (--data->leaveTimer < 0) {
            self->state = 2;
        }
    }
}

/* 0x800EC168 */
void Servbot_TalkToPlayer(Actor *self)
{
    uint8_t phase;
    short playerPosition[4];
    ServbotData *data = SERVBOT_DATA(self);
    phase = self->phase;
    switch (phase) {
        case 0:
            data->behavior = 3;
            self->animation = 0;
            g_dialogueEvent.npcAnimation = 0xff;
            if ((self->spawn.settings.spawnSetting2 & 0x20) == 0) {
                data->lookMode = 1;
            } else {
                data->lookMode = 2;
            }
            data->goalTilt = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            GetEntityPositionSnapped(0, playerPosition);
            SetHeadTurnTowardPoint(self, (PokteQuizTrioData *)data, playerPosition);
            if (g_dialogueEvent.active == 0) {
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            data->lookHoldTimer = 60;
            self->step = 3;
            ENTITY_RESET_PHASE(self);
            break;
    }
}

/* 0x800EC004 */
void Servbot_Cutscene_Variant0Script(Actor *self, EventScene *scene)
{
    int cueTime;
    switch (self->step) {
        case 0:
            cueTime = scene->cueTime;
            if (cueTime > 76) {
                self->animation = 0;
                self->step++;
            } else if (cueTime > 5) {
                MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
            }
            break;
        case 1:
            if (scene->cue == 4) {
                if ((signed char)self->spawn.settings.spawnSetting != 0) {
                    if (scene->cueTime == 5) {
                        self->animation = 26;
                    } else if (scene->cueTime == 100) {
                        SetEyesFrame(self, 2);
                        self->step++;
                        self->animation = 29;
                    }
                    if (scene->cueTime > 5 && scene->cueTime < 100) {
                        Servbot_AnimateBlink(self);
                    }
                } else {
                    self->step++;
                }
            }
            break;
        case 2:
            if (scene->cueTime == 340) {
                self->animation = 27;
                SetEyesFrame(self, 6);
                self->step++;
            }
            break;
        case 3:
            if (scene->cue == 5) {
                if (scene->cueTime == 1) {
                    SetEyesFrame(self, 2);
                }
                if (scene->cueTime == 90) {
                    self->animation = 28;
                }
            }
            break;
    }
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    }
}

/* 0x800ED188 */
void Servbot_InitMotion(Actor *self)
{
    self->velocity.x = 0;
    self->velocity.y = 0;
    self->velocity.z = 0;
    self->turnSpeed = 0;
    switch (self->spawn.settings.spawnSetting2 & 7) {
        case 0:
        case 1:
        case 2:
        case 3:
            self->animation = 1;
            self->velocity.z = -48;
            self->turnSpeed = 24;
            return;
        case 4:
        case 5:
        case 6:
        case 7:
            self->animation = 2;
            self->velocity.z = -128;
            self->turnSpeed = 48;
    }
    return;
}

/* 0x800ECD34 */
void Servbot_HopAndTurnAtWalls(Actor *self)
{
    ServbotData *data = SERVBOT_DATA(self);
    int landed;
    if ((((data->hit.flags & HIT_BODY) != 0) || (self->entityCollision != 0)) &&
        (self->rotation.heading = self->rotation.heading + ANGLE_180, 0 <= self->life)) {
        data->behavior |= 8;
    }
    landed = BounceServbot(self, (int)self->rotation.heading);
    if (landed != 0) {
        if (self->subPhase == 0) {
            MoveEntityLocal((EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            self->velocity.y += self->acceleration.y;
            self->subPhase++;
        } else {
            ENTITY_START_STATE(self, 1);
            self->step = 5;
            self->airborne = 0;
            data->behavior &= ~SERVBOT_BOUNCES;
        }
    }
    Servbot_MoveWithCollision(self);
}

/* 0x800EC330 */
void Servbot_CollapseOnBack(Actor *self)
{
    ServbotData *data = SERVBOT_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 5;
            SetEyesFrame(self, 6);
            PlaySoundAt(SOUND_BODY_THUD, &self->position.coordinates);
            if (self->life >= 0) {
                data->behavior = 0;
            } else {
                data->behavior = 0x38;
            }
            data->ledgeReaction = 2;
            ENTITY_START_PHASE(self, 1);
            return;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 6;
                ENTITY_START_PHASE(self, 2);
                return;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                ENTITY_START_PHASE(self, 3);
                self->headPitchData.timer = g_servbotFallWaitTimes[NEXT_RANDOM2() & 0xf];
                return;
            }
            break;
        case 3:
            self->headPitchData.timer--;
            if (self->headPitchData.timer == 0) {
                self->step = 7;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800E8658 */
void Servbot_Ending_StandThenWalk(Actor *self, struct EventScene *scene)
{
    switch (self->phase) {
        case 0:
            self->animation = 2;
            self->phase++;
            self->parts[8].display |= PART_HIDDEN;
            break;
        case 1:
            break;
        case 2:
            MoveEntityLocal((EntityBody *)self, 0, 0, -128);
            return;
    }
}

/* 0x800E86D8 */
void Servbot_Ending_TalkThenWalk(Actor *self, struct EventScene *scene)
{
    ServbotSceneTrackData *motionTracks = SERVBOT_SCENE_TRACK_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 4;
            self->phase++;
            SetEyeAnimation(motionTracks, 0, 0);
            motionTracks->cue = 0;
            self->parts[8].display |= PART_HIDDEN;
            self->parts[7].display &= ~PART_HIDDEN;
            self->parts[2].display &= ~PART_HIDDEN;
            break;
        case 1:
            break;
        case 2:
            MoveEntityLocal((EntityBody *)self, 0, 0, -48);
            break;
    }
    Servbot_Ending_PlayCuedMotion(self, g_servbotEndingTalkThenWalkMouthCues);
}

/* 0x800E85C4 */
void Servbot_Ending_PaceBackAndForth(Actor *self, struct EventScene *scene)
{
    switch (self->phase) {
        case 0:
            self->animation = 3;
            self->phase++;
            self->spawn.settings.spawnSetting3 = 60;
            break;
        case 1:
            if ((signed char)self->spawn.settings.spawnSetting3 != 0) {
                self->spawn.settings.spawnSetting3--;
            } else {
                self->rotation.heading += ANGLE_180;
                self->spawn.settings.spawnSetting3 = 60;
            }
            MoveEntityLocal((EntityBody *)self, 0, 0, -128);
            return;
    }
}

/* 0x800ECB20 */
void Servbot_BounceAndLand(Actor *self)
{
    int landed;
    ServbotData *data = SERVBOT_DATA(self);
    landed = BounceServbot(self, (int)self->rotation.heading);
    if (landed != 0) {
        if (self->subPhase == 0) {
            MoveEntityLocal((EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            self->velocity.y += self->acceleration.y;
            self->subPhase = 1;
            return;
        }
        self->airborne = 0;
        data->behavior &= ~SERVBOT_BOUNCES;
        self->step = 5;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EBBDC */
void Servbot_Thrower_RunStep(Actor *self)
{
    int damageResult;
    uint32_t mapPieceLife;
    if (0 <= (short)self->life) {
        damageResult = Servbot_Kimotoma_ApplyDamage(self);
        if (damageResult == 2) {
            AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                     self->position.components.y.parts.units, self->position.components.z.parts.units);
            SERVBOT_THROWER_DATA(self)->beaten = 1;
            ENTITY_START_STATE(self, 2);
            Servbot_Kimotoma_ReplaceWithNewActor(self);
            return;
        }
    }
    mapPieceLife = GetMapPieceLife(
        g_mapCells[(uint32_t)g_mapCellCountX *
                       ((self->position.components.z.parts.units + 0x8000 >> 9) - (uint32_t)g_mapCellMinZ) +
                   ((self->position.components.x.parts.units + 0x8000 >> 9) - (uint32_t)g_mapCellMinX)]
            .attribute);
    if ((short)mapPieceLife < 0) {
        SERVBOT_THROWER_DATA(self)->beaten = 0;
        ENTITY_START_STATE(self, 2);
        Servbot_Kimotoma_ReplaceWithNewActor(self);
        return;
    }
    g_servbotThrowerSteps[(uint8_t)self->step](self);
}

/* 0x800EBD0C */
void Servbot_WatchForPlayer(Actor *self)
{
    Player *player = &g_player;
    EntityPosition *selfPosition;
    EntityPosition *playerPosition;
    int angleToPlayer;
    int distanceXZ;
    uint32_t headingToPlayer;
    if (self->phase == 0) {
        SetEyesFrame(self, 0);
        self->animation = 0;
        self->phase++;
    }
    selfPosition = &self->position.coordinates;
    playerPosition = &player->position.coordinates;
    distanceXZ = GetDistanceXZ(selfPosition, playerPosition);
    if (distanceXZ <= 1536) {
        headingToPlayer = GetHeadingTo(playerPosition, selfPosition);
        angleToPlayer = ShortestAngleDelta12((int)self->rotation.heading, (int)headingToPlayer);
        if ((angleToPlayer + 512U <= ANGLE_90) && 0x857efe51U << (NEXT_RANDOM2() & 0x1f) != 0) {
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* 0x800EC8A0 */
void Servbot_FallOffLedge(Actor *self)
{
    ServbotData *data = SERVBOT_DATA(self);
    uint32_t random;
    switch (self->phase) {
        case 0:
            self->animation = 21;
            self->velocity.x = 0;
            self->velocity.y = -384;
            self->velocity.z = -128;
            self->airborne = 1;
            SetEyesFrame(self, (uint32_t)self->statsRow);
            data->behavior = 1;
            data->ledgeReaction = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            MoveEntityLocal((EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            self->velocity.y += 64;
            if ((signed char)self->airborne == 0) {
                random = NEXT_RANDOM2();
                if ((int32_t)(0x24249048U << (random & 0x1f)) < 0 || self->life < 0) {
                    self->animation = 23;
                    ENTITY_START_PHASE(self, 3);
                    SetEyesFrame(self, 6);
                    return;
                } else {
                    self->animation = 22;
                    ENTITY_START_PHASE(self, 2);
                    data->ledgeReaction = 2;
                    return;
                }
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                Servbot_ChooseInitialState(self);
                return;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->headPitchData.timer = g_servbotFallWaitTimes[NEXT_RANDOM2() & 0xf];
                ENTITY_START_PHASE(self, 4);
                return;
            }
            break;
        case 4:
            self->headPitchData.timer--;
            if (self->headPitchData.timer == 0) {
                self->step = 9;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EC2A4 */
void Servbot_Kimotoma_ReplaceWithNewActor(Actor *self)
{
    Actor *servbot;
    if (self->step == 0) {
        AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units, self->position.components.y.parts.units,
                                 self->position.components.z.parts.units);
        self->step++;
        PlaySoundAt(g_servbotReplaceSounds[(signed char)self->spawn.settings.spawnSetting],
                    &self->position.coordinates);
    }
    servbot = CreateActor();
    if (servbot != 0) {
        servbot->spawnFlags |= 2;
        servbot->flags = ENTITY_ACTIVE;
        servbot->type = 0xb;
        servbot->subtype = 0;
        servbot->position.coordinates = self->position.coordinates;
        if ((signed char)SERVBOT_THROWER_DATA(self)->beaten == 0) {
            servbot->variant = 0;
        } else {
            servbot->variant = 2;
            servbot->rotation.heading = self->rotation.heading;
            servbot->velocity.y = 0;
            servbot->velocity.z = -256;
        }
        RemoveActor(self);
    }
}

/* 0x800ECEF4 */
void Servbot_SteerByMode(Actor *self)
{
    ServbotData *data = SERVBOT_DATA(self);
    int angleDelta;
    EntityPosition targetFixed;
    short target[3];

    targetFixed.x.value = data->lookX * 65536;
    /* The z word takes lookX too, as in the original. */
    targetFixed.z.value = data->lookX * 65536;
    target[0] = data->lookX;
    target[2] = data->lookZ;
    switch (data->lookMode) {
        case 1:
            data->goalTilt = 0;
            data->goalTurn = 0;
            return;
        case 2:
            GetEntityPositionSnapped(0, target);
            SetHeadTurnTowardPoint(self, (PokteQuizTrioData *)data, target);
            Servbot_TiltTowardTargetHeight(self, data, target);
            return;
        case 3:
            data->goalTilt = 0;
            angleDelta =
                ShortestAngleDelta12(self->rotation.heading, GetHeadingTo(&targetFixed, &self->position.coordinates));
            if ((uint32_t)(angleDelta + 256) < ANGLE_45) {
                SetHeadTurnTowardPoint(self, (PokteQuizTrioData *)data, target);
            } else {
                data->goalTurn = 0;
            }
            break;
        case 4:
            target[1] = self->position.components.y.parts.units;
            Servbot_TiltTowardTargetHeight(self, data, target);
            angleDelta =
                ShortestAngleDelta12(self->rotation.heading, GetHeadingTo(&targetFixed, &self->position.coordinates));
            if ((uint32_t)(angleDelta + 256) < ANGLE_45) {
                SetHeadTurnTowardPoint(self, (PokteQuizTrioData *)data, target);
            } else {
                data->goalTurn = 0;
            }
            break;
        case 5:
            if (data->lookTarget != 0) {
                GetEntityPositionSnapped(data->lookTarget, target);
                SetHeadTurnTowardPoint(self, (PokteQuizTrioData *)data, target);
                Servbot_TiltTowardTargetHeight(self, data, target);
                return;
            }
            break;
        case 6:
            if (data->lookTarget != 0) {
                GetEntityPositionSnapped(data->lookTarget, target);
                target[1] = self->position.components.y.parts.units;
                SetHeadTurnTowardPoint(self, (PokteQuizTrioData *)data, target);
                Servbot_TiltTowardTargetHeight(self, data, target);
                return;
            }
            break;
        case 7:
            data->goalTilt = -12;
            data->goalTurn = 0;
            return;
        case 8:
            data->goalTilt = 12;
            data->goalTurn = 0;
            break;
    }
}

/* 0x800ECBF4 */
void Servbot_Carried(Actor *self)
{
    uint32_t release;
    LongVector orientation;
    ServbotData *data = SERVBOT_DATA(self);
    Player *player = &g_player;
    data->contact = 0;
    if (self->phase == 0) {
        self->phase = 1;
        if (self->life >= 0) {
            self->animation = 13;
            SetEyesFrame(self, 6);
        } else {
            self->animation = 14;
            SetEyesFrame(self, 6);
        }
    }
    PlaceLiftedEntity((EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            BuildOrientationFromVector(&orientation, 0, -256, -1024);
            self->velocity.x = 0;
            self->velocity.y = (short)orientation.y;
            self->velocity.z = (short)orientation.z;
            data->behavior = 0xf4;
        } else {
            self->velocity.y = -512;
            self->velocity.z = -256;
            data->behavior = 0x7c;
        }
        self->acceleration.y = 64;
        self->rotation.heading = player->rotation.heading;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((EntityBody *)self);
        data->ledgeReaction = 0;
        SetEyesFrame(self, 6);
        self->animation = 16;
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        Servbot_HopAndTurnAtWalls(self);
    }
}

/* 0x800EC690 */
void Servbot_FallForward(Actor *self)
{
    int landed;
    ServbotData *data = SERVBOT_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 9;
            SetEyesFrame(self, 6);
            data->behavior = SERVBOT_BOUNCES | SERVBOT_NO_HIT_REACTION | SERVBOT_IGNORES_HITS | SERVBOT_NO_TALK;
            data->ledgeReaction = 0;
            self->velocity.y = -384;
            self->velocity.z = 384;
            self->acceleration.y = 64;
            self->airborne = 1;
            ENTITY_START_PHASE(self, 1);
            self->rotation.heading = self->headTurnData.hitHeading + ANGLE_180;
        case 1:
            landed = BounceServbot(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->animation = 10;
                PlaySoundAt(SOUND_BODY_THUD, &self->position.coordinates);
                self->velocity.z = 0;
                self->airborne = 0;
                data->behavior &= ~(SERVBOT_IGNORES_HITS | SERVBOT_NO_HIT_REACTION | SERVBOT_BOUNCES);
                data->ledgeReaction = 2;
                ENTITY_START_PHASE(self, 2);
                break;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                ENTITY_START_PHASE(self, 3);
                self->headPitchData.timer = g_servbotBounceWaitTimes[NEXT_RANDOM2() & 0xf];
                break;
            }
            break;
        case 3:
            self->headPitchData.timer--;
            if (self->headPitchData.timer == 0) {
                self->step = 9;
                ENTITY_RESET_PHASE(self);
            }
    }
    MoveEntityLocal((EntityBody *)self, 0, 0, (int)self->velocity.z);
}

/* 0x800EC49C */
void Servbot_FallBackward(Actor *self)
{
    uint32_t landed;
    ServbotData *data = SERVBOT_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 5;
            SetEyesFrame(self, 6);
            data->behavior = SERVBOT_BOUNCES | SERVBOT_NO_HIT_REACTION | SERVBOT_IGNORES_HITS | SERVBOT_NO_TALK;
            data->ledgeReaction = 0;
            self->velocity.y = -384;
            self->velocity.z = -384;
            self->rotation.heading = self->headTurnData.hitHeading;
            self->acceleration.y = 64;
            self->airborne = 1;
            ENTITY_START_PHASE(self, 1);
        case 1:
            landed = BounceServbot(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->animation = 6;
                PlaySoundAt(SOUND_BODY_THUD, &self->position.coordinates);
                data->behavior &= ~(SERVBOT_IGNORES_HITS | SERVBOT_NO_HIT_REACTION | SERVBOT_BOUNCES);
                self->airborne = 0;
                data->ledgeReaction = 2;
                ENTITY_START_PHASE(self, 2);
                return;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                ENTITY_START_PHASE(self, 3);
                self->headPitchData.timer = g_servbotBounceWaitTimes[NEXT_RANDOM2() & 0xf];
                return;
            }
            break;
        case 3:
            self->headPitchData.timer--;
            if (self->headPitchData.timer == 0) {
                self->step = 7;
                ENTITY_RESET_PHASE(self);
            }
    }
}

extern ActorFunc g_servbotIdleBehaviors[];

/* 0x800EBD80 */
void Servbot_RunIdleBehavior(Actor *self)
{
    g_servbotIdleBehaviors[self->spawn.settings.spawnSetting2 & 7](self);
}

/* 0x800EC62C */
void Servbot_GetUpFromBack(Actor *self)
{
    ServbotData *data = SERVBOT_DATA(self);
    if (self->phase == 0) {
        self->animation = 7;
        data->behavior = 1;
        data->ledgeReaction = 2;
        self->phase = 1;
        return;
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        Servbot_ChooseInitialState(self);
    }
}

/* 0x800EC83C */
void Servbot_GetUpFromFront(Actor *self)
{
    ServbotData *data = SERVBOT_DATA(self);
    if (self->phase == 0) {
        self->animation = 11;
        data->behavior = 1;
        data->ledgeReaction = 2;
        self->phase = 1;
        return;
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        Servbot_ChooseInitialState(self);
    }
}

/* 0x800ECAA0 */
void Servbot_FallAfterBump(Actor *self)
{
    ServbotData *data = SERVBOT_DATA(self);
    if (self->phase == 0) {
        self->animation = 16;
        SetEyesFrame(self, 6);
        data->behavior |= SERVBOT_BOUNCES;
        data->ledgeReaction = 0;
        self->velocity.y = 64;
        self->acceleration.y = 64;
        self->velocity.z = 0;
        self->airborne = 1;
        ENTITY_START_PHASE(self, 1);
    }
    Servbot_BounceAndLand(self);
}

/* 0x800ED20C */
uint32_t Servbot_CalincaTundra_CollideAndFollowFloor(Actor *self)
{
    uint16_t entityFloorHeight;
    int mapContact;
    uint32_t collision;
    ServbotPerchedData *data = SERVBOT_PERCHED_DATA(self);
    collision = 0;
    mapContact = TestEntityMapCollision(self);
    if (mapContact < 0) {
        collision = MoveEntityWithMapCollision((EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL) != 0) {
            data->floorContact |= 1;
        }
    }
    entityFloorHeight = GetEntityFloorHeight(self);
    if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
        self->airborne = 0;
        self->position.components.y.parts.units = entityFloorHeight;
        data->floorContact |= 4;
    }
    return collision;
}

/* 0x800ED5BC */
uint32_t Servbot_MoveWithCollision(Actor *self)
{
    uint32_t mapContact;
    int floorY;
    uint32_t collision;
    ServbotData *data = SERVBOT_DATA(self);
    collision = 0;
    data->contact = 0;
    mapContact = TestEntityMapCollision(self);
    if ((mapContact & 0x20000000) != 0) {
        data->contact |= 8;
    }
    if ((int)mapContact < 0) {
        collision = MoveEntityWithMapCollision((EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL) != 0) {
            data->contact = 1;
        }
        if ((data->behavior & SERVBOT_BOUNCES) != 0) {
            floorY = ReflectAnglesOnCollision(&self->rotation, collision);
            if (floorY != 0) {
                data->contact |= SERVBOT_CONTACT_BOUNCE;
            }
        }
    }
    floorY = GetEntityFloorHeight(self);
    if ((signed char)self->airborne == 0) {
        if (16 < floorY - self->position.components.y.parts.units) {
            data->contact |= SERVBOT_CONTACT_LEDGE;
            return 1;
        }
        self->position.components.y.parts.units = (short)floorY;
        return 0;
    }
    if (((data->behavior & SERVBOT_BOUNCES) == 0) && ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0)) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)floorY;
        data->contact |= SERVBOT_CONTACT_BOUNCE;
    }
    return 0;
}

/* 0x800EE904 */
void Servbot_ChooseInitialState(Actor *self)
{
    if (((signed char)self->spawn.settings.spawnSetting2 & 0x80) == 0) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    } else {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    SetEyesFrame(self, (uint32_t)self->statsRow);
}

/* 0x800ED7C8 */
uint32_t Servbot_CheckHit(Actor *self)
{
    ServbotData *data = SERVBOT_DATA(self);

    if ((data->hit.flags & HIT_DAMAGE) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        self->headTurnData.hitHeading = data->hitHeading;
        return 1;
    }
    return 0;
}

/* 0x800EB208 */
void Servbot_SpawnDustPuffAt(uint16_t *position, int angle, uint8_t variant)
{
    Unit *unit;
    unit = CreateCommonUnit();
    if (unit != 0) {
        unit->type = 3;
        unit->flags |= ENTITY_ACTIVE;
        unit->subtype = 0;
        unit->variant = variant;
        unit->spawn.values.spawnValue = angle;
        unit->position.x = *position;
        unit->position.y = position[1];
        unit->position.z = position[2];
    }
}

/* 0x800EB728 */
void Servbot_StartRouteLeg(Actor *self)
{
    WalkRoutePoint *routePoint;
    ServbotData *data = SERVBOT_DATA(self);
    data->behavior = 4;
    routePoint = &g_stageWalkRoutes[(signed char)self->spawn.settings.spawnSetting][(signed char)data->routePoint];
    data->lookX = routePoint->x;
    data->lookZ = routePoint->z;
    Servbot_PickRandomTurn(self);
    ENTITY_START_PHASE(self, 1);
    Servbot_WalkToRoutePoint(self);
}

/* 0x800EB8F8 */
void Servbot_PickNextRoutePoint(Actor *self)
{
    PickServbotRouteNode(self);
    ENTITY_RESET_PHASE(self);
    MoveEntityLocal((EntityBody *)self, 0, 0, (int)self->velocity.z);
}

/* 0x800EC0B0 */
uint32_t Servbot_CollideAndFollowFloor(Actor *self)
{
    uint16_t entityFloorHeight;
    int mapContact;
    uint32_t collision;
    ServbotTundraData *data = SERVBOT_TUNDRA_DATA(self);

    collision = 0;
    mapContact = TestEntityMapCollision(self);
    if (mapContact < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL) != 0) {
            data->floorContact |= 1;
        }
    }
    entityFloorHeight = GetEntityFloorHeight(self);
    if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
        self->airborne = 0;
        self->position.components.y.parts.units = entityFloorHeight;
        data->floorContact |= 4;
    }
    return collision;
}

/* 0x800EC538 */
void Servbot_AnimateBlink(Actor *self)
{
    int blinkIndex;
    ServbotSceneData *data = SERVBOT_SCENE_DATA(self);

    if ((signed char)data->eyesSet == 0) {
        data->blinkTimer = 0;
        data->blinkStep = 0;
        data->eyesSet++;
    }
    blinkIndex = data->blinkStep;
    if ((signed char)data->blinkTimer == g_servbotBlinks[blinkIndex].duration) {
        if (g_servbotBlinks[blinkIndex].lastRow == 2) {
            data->blinkStep = 0;
        } else {
            data->blinkStep++;
        }
        data->blinkTimer = 0;
        SetEyesFrame(self, (int)g_servbotBlinks[data->blinkStep].frame);
        return;
    }
    data->blinkTimer++;
}

/* 0x800EBE18 */
void UpdateServbot_Cutscene(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_servbotCutsceneStates[self->state](self, &g_eventScene);
    if (((self->flags & ENTITY_ACTIVE) != 0) && ((self->flags & ENTITY_VISIBLE) != 0)) {
        AddShadow((EntityBody *)self, 48, 192, 0);
    }
}

/* 0x800EBEE8 */
void Servbot_Cutscene_Init(Actor *self)
{
    int attached;
    ServbotSceneData *data;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    if (self->variant == 0) {
        self->animation = 2;
    } else {
        self->animation = 4;
    }
    self->previousAnimation = 0xff;
    self->velocity.z = -256;
    data = SERVBOT_SCENE_DATA(self);
    self->velocity.x = 0;
    self->velocity.y = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    data->headTurn = 0;
    data->holdAnimation = 0;
    data->blinkTimer = 0;
    data->blinkStep = 0;
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
        return;
    }
    SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
}

/* 0x800EC1E4 */
void Servbot_Cutscene_Variant1Script(Actor *self, EventScene *scene)
{
    int openingTime;
    int cueTime;
    ServbotSceneData *data = SERVBOT_SCENE_DATA(self);
    switch (scene->cue) {
        case 1:
            openingTime = scene->cueTime;
            if (openingTime == 60) {
                self->animation = 0;
                self->rotation.heading = ANGLE_270;
            } else if (openingTime < 60) {
                MoveEntityLocal((EntityBody *)self, 0, 0, (int)self->velocity.z);
            } else if (openingTime > 100 && openingTime < 140) {
                data->headTurn--;
                Servbot_AnimateWithRootOffset(self);
            } else if (openingTime >= 140) {
                Servbot_AnimateWithRootOffset(self);
            }
            break;
        case 2:
            if (scene->cueTime == 1) {
                if ((signed char)self->spawn.settings.spawnSetting != 0) {
                    data->headTurn = -32;
                } else {
                    data->headTurn = 0;
                }
            }
            break;
        case 3:
            cueTime = scene->cueTime;
            if (cueTime < 1080) {
                if ((signed char)self->spawn.settings.spawnSetting != 0) {
                    if (cueTime > 302 && cueTime < 320) {
                        data->headTurn += 4;
                    } else if (cueTime > 500 && cueTime < 518) {
                        data->headTurn -= 4;
                    }
                    if (scene->cueTime > 530 && scene->cueTime < 680) {
                        Servbot_AnimateBlink(self);
                    }
                } else {
                    if (cueTime > 302 && cueTime < 306) {
                        data->headTurn -= 4;
                    } else if (cueTime > 500 && cueTime < 504) {
                        data->headTurn += 4;
                    }
                    if (scene->cueTime > 700 && scene->cueTime < 760) {
                        Servbot_AnimateBlink(self);
                    }
                }
                Servbot_AnimateWithRootOffset(self);
            } else if (cueTime == 1080) {
                data->holdAnimation = 0;
                self->velocity.z = -256;
                self->animation = 4;
                data->headTurn = 0;
                self->rotation.heading = ANGLE_270;
            } else {
                MoveEntityLocal((EntityBody *)self, 0, 0, (int)self->velocity.z);
            }
            if (scene->cueTime > 1050) {
                Servbot_AnimateBlink(self);
            }
            break;
        case 4:
            self->state = 2;
    }
    if (data->holdAnimation == 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
        }
    }
}

/* 0x800EBA54 */
void Servbot_TurnAwayFromWall(Actor *self)
{
    uint32_t collision;
    int angle;
    EntityPosition aheadPoint;
    ServbotData *data = SERVBOT_DATA(self);
    if (self->subPhase == 0) {
        data->behavior = 4;
        collision = self->entityCollision;
        if (collision == 0 && self->touchedEntity == 0) {
            collision = self->mapCollision;
            aheadPoint.z.value = 0;
            aheadPoint.x.value = 0;
            if ((collision & COLLISION_WALL_PLUS_X) != 0) {
                aheadPoint.x.value = -0x1000000;
            }
            if ((collision & COLLISION_WALL_MINUS_X) != 0) {
                aheadPoint.x.value = 0x1000000;
            }
            if ((collision & COLLISION_WALL_PLUS_Z) != 0) {
                aheadPoint.z.value = -0x1000000;
            }
            if ((collision & COLLISION_WALL_MINUS_Z) != 0) {
                aheadPoint.z.value = 0x1000000;
            }
        } else {
            aheadPoint.z.value = *(rcossin_tbl + (self->rotation.heading & ANGLE_MASK) * 2 + 1) << 12;
            aheadPoint.x.value = *(rcossin_tbl + (self->rotation.heading & ANGLE_MASK) * 2) << 12;
        }
        aheadPoint.x.value += self->position.components.x.value;
        aheadPoint.z.value += self->position.components.z.value;
        angle = ShortestAngleDelta12(self->rotation.heading, GetHeadingTo(&aheadPoint, &self->position.coordinates));
        self->turnSpeed = angle < 0 ? -48 : 48;
        self->subPhase++;
    }
    MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
    self->rotation.heading += self->turnSpeed;
    if ((data->contact & SERVBOT_CONTACT_WALL) == 0) {
        ENTITY_START_PHASE(self, 1);
    }
}

/* 0x800E846C */
void UpdateServbot_SulphurBottom(Actor *self)
{
    ServbotSulphurBottomData *data = SERVBOT_SULPHUR_BOTTOM_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_servbotSulphurBottomStates[(uint32_t)self->state](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if (data->playAnimation != 0) {
                StepPrimaryAnimation(self);
                return;
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
        }
    }
}

/* 0x800E856C */
void Servbot_SulphurBottom_Init(Actor *self, struct EventScene *scene)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 1;
    self->previousAnimation = ANIMATION_NONE;
    SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
    self->velocity.x = 0;
    self->velocity.y = 0;
    self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->collisionShape = 0;
    SERVBOT_SULPHUR_BOTTOM_DATA(self)->hit = 0;
    SERVBOT_SULPHUR_BOTTOM_DATA(self)->playAnimation = 0;
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
}

/* 0x800E8388 */
void UpdateServbot_Ending(Actor *self)
{
    ServbotSceneTrackData *motionTracks = SERVBOT_SCENE_TRACK_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_servbotEndingStates[self->state](self, &g_eventScene);
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, (uint32_t)self->animation, 0);
    }
    UpdateAnimationRootTransform(self);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
    AdvanceFaceAnimation(self, &motionTracks->face);
}

/* 0x800EC268 */
void Servbot_WatchPlayer(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    int distanceToPlayer;
    int angleToPlayer;
    uint32_t headingToPlayer;
    ServbotData *data = SERVBOT_DATA(self);
    Player *player = &g_player;
    if (self->phase == 0) {
        self->animation = 0;
        data->lookMode = 2;
        data->behavior = 0;
        ENTITY_START_PHASE(self, 1);
    }
    if (data->lookHoldTimer != 0) {
        data->lookHoldTimer = 60;
    }
    distanceToPlayer = GetEntityDistance((struct EntityBody *)self, (struct EntityBody *)player);
    headingToPlayer = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
    angleToPlayer = ShortestAngleDelta12((int)self->rotation.heading, (int)headingToPlayer);
    if ((384 < distanceToPlayer) || (1280 < angleToPlayer + 640U)) {
        data->lookHoldTimer = 0;
        Servbot_ChooseInitialState(self);
    }
}

/* 0x800EBDC0 */
void Servbot_WaitForPlayerInFront(Actor *self)
{
    uint8_t phase;
    int value;
    int angleToPlayer;
    uint32_t headingToPlayer;
    ServbotData *data = SERVBOT_DATA(self);
    Player *player = &g_player;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    phase = self->phase;
    switch (phase) {
        case 0:
            self->animation = 0;
            data->behavior = 2;
            ENTITY_START_PHASE(self, 1);
        case 1:
            data->lookMode = 1;
            value = GetEntityDistance((EntityBody *)self, (struct EntityBody *)player);
            if (value < 256) {
                headingToPlayer = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
                value = ShortestAngleDelta12((int)self->rotation.heading, (int)headingToPlayer);
                if (value + 512U < 1024) {
                    ENTITY_START_PHASE(self, 2);
                    break;
                }
            }
            if (data->lookTarget != 0) {
                Servbot_CheckFacingNearby(self, data);
            }
            break;
        case 2:
            data->lookMode = 2;
            value = GetEntityDistance((EntityBody *)self, (struct EntityBody *)player);
            headingToPlayer = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            angleToPlayer = ShortestAngleDelta12((int)self->rotation.heading, (int)headingToPlayer);
            if ((384 < value) || (1280 < angleToPlayer + 640U)) {
                data->lookHoldTimer = 0;
                ENTITY_START_PHASE(self, 1);
            }
            break;
    }
    if ((signed char)data->lookHoldTimer != 0) {
        data->lookHoldTimer = 60;
    }
}

/* 0x800EB5B8 */
void Servbot_WalkRoute(Actor *self)
{
    int value;
    uint32_t heading;
    ServbotData *data = SERVBOT_DATA(self);
    Player *player = &g_player;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    data->ledgeReaction = 1;
    g_servbotRouteSteps[self->phase](self);
    if (data->lookTarget != 0) {
        Servbot_CheckFacingNearby(self, data);
    } else {
        if (data->lookMode == 5) {
            Servbot_PickRandomTurn(self);
        }
    }
    value = GetEntityDistance((EntityBody *)self, (struct EntityBody *)player);
    if (value < 256) {
        heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
        value = ShortestAngleDelta12((int)self->rotation.heading, (int)heading);
        if (value + 512U < 1024) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* 0x800EC5E4 */
void Servbot_CalincaTundra_Variant1_RunStep(Actor *self)
{
    ServbotPerchedData *data = SERVBOT_PERCHED_DATA(self);
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    data->floorContact = 0;
    self->tint = ENTITY_TINT_NORMAL;
    g_servbotCalincaTundraVariant1Steps[self->step](self);
}

/* 0x800F1F28 */
FaceCue g_servbotEndingTalkThenWalkMouthCues[3] = {
    /* 0 */ { 870, 1, 0 },
    /* 1 */ { 970, 2, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x801067B8 */
ServbotBlink g_servbotBlinks[8] = {
    /* 0 */ { 2, 3, 0, 0 },
    /* 1 */ { 8, 3, 0, 0 },
    /* 2 */ { 9, 3, 0, 0 },
    /* 3 */ { 8, 3, 0, 0 },
    /* 4 */ { 2, 3, 0, 0 },
    /* 5 */ { 9, 3, 0, 0 },
    /* 6 */ { 2, 3, 0, 0 },
    /* 7 */ { 8, 3, 2, 0 },
};

/* 0x800F455C */
signed char g_servbotFallWaitTimes[16] = {
    15, 30, 15, 30, 15, 15, 30, 15, 15, 30, 45, 15, 15, 30, 15, 30,
};

/* 0x800F456C */
signed char g_servbotBounceWaitTimes[16] = {
    45, 30, 45, 30, 45, 15, 30, 45, 45, 30, 45, 15, 45, 30, 45, 30,
};

/* 0x800F0D6C */
ActorFunc g_servbotThrowerStates[3] = {
    Servbot_Thrower_Init,
    Servbot_Thrower_RunStep,
    Servbot_Kimotoma_ReplaceWithNewActor,
};

/* 0x800EC4B0 */
void Servbot_AnimateWithRootOffset(Actor *self)
{
    ServbotSceneData *data = SERVBOT_SCENE_DATA(self);
    uint16_t *work;
    data->holdAnimation = 1;
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrame(self, (uint32_t)self->animation, 0);
    } else {
        AdvancePrimaryAnimationFrame(self);
    }
    work = *g_sharedWorkHalves;
    /* The head turn is a signed byte holding 1/16 of the angle. */
    work[1] = ((int32_t)((uint32_t)(uint8_t)data->headTurn << 24) >> 20) + work[1];
    UpdateAnimationRootTransform(self);
}

/* 0x800ED35C */
void Servbot_Animate(Actor *self)
{
    ServbotData *data = SERVBOT_DATA(self);
    uint16_t *work;
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrame(self, (uint32_t)self->animation, 0);
    } else {
        AdvancePrimaryAnimationFrame(self);
    }
    work = *g_sharedWorkHalves;
    work[0] = ((int32_t)((uint32_t)(uint8_t)data->headTilt << 24) >> 20) + work[0];
    work[1] = ((int32_t)((uint32_t)(uint8_t)data->headTurn << 24) >> 20) + work[1];
    UpdateAnimationRootTransform(self);
}

/* 0x800E87CC */
void Servbot_Ending_PlayCuedMotion(Actor *self, FaceCue *cues)
{
    FaceCue *cue;
    ServbotSceneTrackData *motionTracks = SERVBOT_SCENE_TRACK_DATA(self);
    cue = cues + (uint32_t)motionTracks->cue;
    if (cue->frame == FACE_CUES_END) {
        return;
    }
    if (cue->frame != g_eventSceneFrame) {
        return;
    }
    SetEyeAnimation(motionTracks, (uint32_t)cue->animation, (uint32_t)cue->step);
    motionTracks->cue++;
}

/* 0x800EC11C */
void Servbot_HoldStill(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    ServbotData *data = SERVBOT_DATA(self);
    if (self->phase == 0) {
        self->animation = 0;
        data->behavior = 2;
        data->lookMode = 1;
        ENTITY_START_PHASE(self, 1);
    }
    if ((signed char)data->lookHoldTimer != 0) {
        data->lookHoldTimer = 60;
    }
}

/* 0x800EBF14 */
void Servbot_IdleRandomly(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    ServbotData *data = SERVBOT_DATA(self);

    switch (self->phase) {
        case 0:
            self->animation = 0;
            data->behavior = 2;
            data->lookMode = g_servbotIdleLookModes[NEXT_RANDOM2() & 7];
            data->lookX = g_servbotIdleLookTimes[NEXT_RANDOM2() & 7];
            ENTITY_START_PHASE(self, 1);
        case 1:
            self->phase = 2;
            self->headTurnData.headTurn = g_servbotIdleHeadTurns[NEXT_RANDOM2() & 3];
            self->headPitchData.timer = 16;
        case 2:
            self->phase = 3;
            break;
        case 3:
            if ((signed char)self->animationStatus != 0) {
                self->headTurnData.headTurn = (uint16_t)self->headTurnData.headTurn * 2;
                self->headPitchData.timer--;
                if (self->headPitchData.timer == 0) {
                    self->phase = 1;
                } else {
                    self->phase = 2;
                }
            }
    }
    data->lookX--;
    if (data->lookX == 0) {
        data->lookMode = g_servbotIdleLookModes[NEXT_RANDOM2() & 7];
        data->lookX = g_servbotIdleLookTimes[NEXT_RANDOM2() & 7];
    }
}

/* 0x800EBE88 */
void Servbot_BounceThenDisappear(Actor *self)
{
    ServbotTundraData *data = SERVBOT_TUNDRA_DATA(self);
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];

    data->floorContact = 0;
    if (self->variant == 0) {
        self->tint = ENTITY_TINT_NORMAL;
    } else {
        self->tint = 0x190c;
    }
    if (self->variant != 0) {
        if (self->phase == 0) {
            Servbot_CollideAndFollowFloor(self);
            if ((data->floorContact & 4) != 0) {
                self->velocity.y = -self->velocity.y >> 1;
                self->velocity.z >>= 1;
                self->phase++;
            } else if (self->position.components.y.parts.units > 0) {
                self->velocity.y = -self->velocity.y >> 1;
                self->velocity.z >>= 1;
                self->phase++;
            }
            MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += self->acceleration.y;
            if (self->velocity.y > 896) {
                self->velocity.y = 896;
            }
            return;
        } else if (self->phase == 1) {
            Servbot_CollideAndFollowFloor(self);
            if ((data->floorContact & 4) != 0) {
                self->animation = 17;
                self->phase++;
                data->leaveTimer = 60;
                return;
            }
            if (self->position.components.y.parts.units > 0) {
                self->animation = 17;
                self->phase++;
                data->leaveTimer = 60;
            }
            MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += self->acceleration.y;
            if (self->velocity.y > 896) {
                self->velocity.y = 896;
            }
            return;
        }
        if (IsOffScreenAndFar(&self->position.coordinates, 512) == 0) {
            return;
        }
        if (--data->leaveTimer < 0) {
            self->state = 2;
        }
    } else {
        if (data->look > 2 && data->look < 7) {
            if (data->soundDelay == 0) {
                if (data->soundPlayed == 0) {
                    PlaySoundAt(g_servbotBounceSounds[data->look], &self->position.coordinates);
                    data->soundPlayed = 1;
                }
            } else {
                --data->soundDelay;
            }
        }
    }
}

/* 0x800EB7A0 */
void Servbot_WalkToRoutePoint(Actor *self)
{
    ServbotData *data = SERVBOT_DATA(self);
    EntityPosition waypoint;
    int heading;
    int distance;

    if (self->subPhase == 0) {
        Servbot_InitMotion(self);
        data->behavior = 4;
        self->subPhase = 1;
    }
    waypoint.x.value = data->lookX << 16;
    waypoint.z.value = data->lookZ << 16;
    heading = GetHeadingTo(&waypoint, &self->position.coordinates);
    TurnEntityTowardNoSnap(self, heading, self->turnSpeed);
    MoveEntityLocal(self, 0, 0, self->velocity.z);
    distance = waypoint.x.parts.units - self->position.components.x.parts.units;
    if ((uint32_t)(distance + 128) < 256) {
        distance = waypoint.z.parts.units - self->position.components.z.parts.units;
        if ((uint32_t)(distance + 128) < 256) {
            if ((0x5500aa << (NEXT_RANDOM2() & 0x1f)) >= 0 || (self->spawn.settings.spawnSetting2 & 0x10) == 0) {
                ENTITY_START_PHASE(self, 2);
            } else {
                PickServbotRouteNode(self);
                ENTITY_START_PHASE(self, 4);
                return;
            }
        }
    }
    if ((data->contact & SERVBOT_CONTACT_WALL) != 0) {
        ENTITY_START_PHASE(self, 3);
    }
}

/* 0x800EBBE4 */
void Servbot_PauseAndWatchPlayer(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    ServbotData *data = SERVBOT_DATA(self);
    Player *player = &g_player;
    int value;
    int angleToPlayer;
    uint32_t headingToPlayer;
    switch (self->subPhase) {
        case 0:
            self->animation = 0;
            data->behavior = 2;
            self->subPhase = 1;
            self->headPitchData.timer = g_servbotWaitTimes[NEXT_RANDOM2() & 0xf];
        case 1:
            data->lookMode = 1;
            value = GetEntityDistance(self, (EntityBody *)player);
            if (value < 256) {
                headingToPlayer = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
                value = ShortestAngleDelta12(self->rotation.heading, headingToPlayer);
                if (value + 512U < 1024) {
                    self->subPhase = 2;
                }
            }
            break;
        case 2:
            data->lookMode = 2;
            value = GetEntityDistance(self, (EntityBody *)player);
            headingToPlayer = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            angleToPlayer = ShortestAngleDelta12(self->rotation.heading, headingToPlayer);
            if (value > 384 || angleToPlayer + 640U > 1280) {
                data->lookHoldTimer = 0;
                self->subPhase = 1;
            }
            break;
    }
    if ((signed char)data->lookHoldTimer != 0) {
        data->lookHoldTimer = 60;
    }
    if (--self->headPitchData.timer == 0) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EC62C */
void Servbot_CalincaTundra_Variant1_ThrowBombOnR1(Actor *self)
{
    EntityPosition target;
    PaddedShortVector handPoint;
    PaddedShortVector handPosition;
    EntityStats *stats;
    ServbotPerchedData *data;
    SceneObject *bomb;
    signed char frame;
    data = SERVBOT_PERCHED_DATA(self);
    stats = g_entityStats[g_stageEventState.entities[0].header->type];
    if (g_controller1Pressed & PAD_R1) {
        if (data->status & SERVBOT_PERCHED_HOLD_ANIMATION) {
            data->status &= ~SERVBOT_PERCHED_HOLD_ANIMATION;
        } else {
            data->status |= SERVBOT_PERCHED_HOLD_ANIMATION;
            self->animation = 12;
            self->previousAnimation = ANIMATION_NONE;
            bomb = CreateStageObject();
            if (bomb != 0) {
                bomb->flags = ENTITY_ACTIVE;
                bomb->type = 0x24;
                bomb->variant = 0;
                bomb->spawnFlags |= 2;
                handPoint.x = 34;
                handPoint.y = 106;
                handPoint.z = 0;
                TransformPointByModelPart(self, 2, &handPoint, &handPosition);
                bomb->position.components.x.value = handPosition.x << 16;
                bomb->position.components.y.value = handPosition.y << 16;
                bomb->position.components.z.value = handPosition.z << 16;
                target = g_player.position.coordinates;
                target.x.parts.units += (NEXT_RANDOM2() & 0x7f) - 63;
                target.z.parts.units += (NEXT_RANDOM2() & 0x7f) - 63;
                bomb->rotation.pitch = 0;
                bomb->rotation.heading = self->rotation.heading;
                bomb->rotation.roll = 0;
                bomb->velocity.x = 0;
                bomb->acceleration.y = 0;
                bomb->velocity.z = 0;
                bomb->velocity.y = 0;
                bomb->spawn.settings.spawnSetting = stats->contactDamage;
                self->spawn.owner = (EntityBody *)bomb;
            }
        }
    }
    frame = self->animationFrame;
    if (frame == 11) {
        if (self->spawn.owner != 0) {
            bomb = (SceneObject *)self->spawn.owner;
            target = g_player.position.coordinates;
            target.x.parts.units += (NEXT_RANDOM2() & 0x7f) - 63;
            target.z.parts.units += (NEXT_RANDOM2() & 0x7f) - 63;
            bomb->velocity.x = 0;
            bomb->velocity.y = CalcArcSpeedY(&bomb->position.coordinates, &target, 1536, 64, -1);
            bomb->velocity.z = -1536;
            bomb->acceleration.y = 64;
        }
    } else {
        if (self->spawn.owner != 0 && frame < 11) {
            bomb = (SceneObject *)self->spawn.owner;
            handPoint.x = 34;
            handPoint.y = 106;
            handPoint.z = 0;
            TransformPointByModelPart(self, 2, &handPoint, &handPosition);
            bomb->position.components.x.value = handPosition.x << 16;
            bomb->position.components.y.value = handPosition.y << 16;
            bomb->position.components.z.value = handPosition.z << 16;
        }
    }
}

/* 0x800EC790 */
void UpdateServbot(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    EntityStats *stats;
    uint32_t flags;
    ServbotData *data;
    self->previousAnimation = self->animation;
    data = SERVBOT_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    flags = self->entityCollision;
    if (((flags & COLLISION_WALL) != 0) || (self->touchedEntity != 0)) {
        data->contact |= 0x21;
    }
    g_servbotStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        Servbot_Animate(self);
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        stats = g_entityStats[self->type];
        if ((data->behavior & SERVBOT_CARRIED_HIT_SPHERE) == 0 && self->state != 2) {
            AddHitSphere(
                &GetModelPartPosition(self, 0)->x, &data->hit,
                (uint32_t)self->index << 24 |
                    (((uint32_t)stats->hitStrength << 9 | (HIT_RECORD_ATTACKER_DIRECTION | 0x500000)) & 0x00ffffffu) |
                    8,
                HIT_NO_DANGER_WARNING | HIT_BODY);
        } else {
            AddHitSphere(&GetModelPartPosition(self, 0)->x, &data->hit,
                         (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_RECORD_ATTACKER_DIRECTION | 0x20000c),
                         stats->stunDamage | HIT_FROM_PLAYER);
        }
        AddShadow((struct EntityBody *)self, 48, 352, 0);
        flags = data->behavior;
        if ((flags & SERVBOT_SOLID_BODY) != 0) {
            QueueCollisionBody(self);
            return;
        }
        self->entityCollision = 0;
    }
}

/* 0x800EC16C */
void UpdateServbot_CalincaTundra_Variant1(Actor *self)
{
    ServbotPerchedData *data;
    EntityBody *bomb;
    EntityPosition *position;
    PaddedShortVector handPoint;
    PaddedShortVector point;
    data = SERVBOT_PERCHED_DATA(self);
    position = &self->position.coordinates;
    self->previousAnimation = self->animation;
    self->previousPosition = *position;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if (IsGameFlagSet(0x582) == 0) {
        if ((data->hit.flags & HIT_FROM_PLAYER) != 0) {
            self->step = 2;
            self->airborne = 1;
            self->velocity.y = -512;
            self->velocity.z = -256;
            self->acceleration.y = 64;
            self->phase = 0;
            self->animation = 16;
            data->status |= SERVBOT_PERCHED_KNOCKED_OFF;

            if ((data->status & SERVBOT_PERCHED_HOLDING_BOMB) != 0) {
                bomb = self->spawn.owner;
                bomb->state = 2;
            }
            PlaySoundAt(g_servbotCrySounds[NEXT_RANDOM2() & 3], position);
        }
    } else if ((data->status & SERVBOT_PERCHED_KNOCKED_OFF) == 0) {
        data->status |= SERVBOT_PERCHED_KNOCKED_OFF;
        self->step = 2;
        self->airborne = 1;
        self->velocity.y = -512;
        self->velocity.z = -256;
        self->acceleration.y = 64;
        self->phase = 0;
        self->animation = 16;
        if ((data->status & SERVBOT_PERCHED_HOLDING_BOMB) != 0) {
            bomb = self->spawn.owner;
            bomb->state = 2;
        }
        PlaySoundAt(g_servbotCrySounds[NEXT_RANDOM2() & 3], position);
    }

    g_servbotCalincaTundraVariant1States[self->state](self);
    if (self->animation == self->previousAnimation) {
        if ((data->status & SERVBOT_PERCHED_HOLD_ANIMATION) == 0) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            ProcessPrimaryAnimationFrame(self);
        }
    } else {
        SetPrimaryAnimationFrame(self, self->animation, 0);
    }
    UpdateAnimationRootTransform(self);
    if ((data->status & SERVBOT_PERCHED_HOLDING_BOMB) != 0 && (bomb = self->spawn.owner, bomb != NO_OWNER) &&
        self->animationFrame < 11) {
        handPoint.x = 17;
        handPoint.y = 53;
        handPoint.z = 0;
        TransformPointByModelPart(self, 2, &handPoint, &point);
        bomb->position.components.x.value = point.x << 16;
        bomb->position.components.y.value = point.y << 16;
        bomb->position.components.z.value = point.z << 16;
    }
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    if ((data->status & SERVBOT_PERCHED_KNOCKED_OFF) == 0) {
        point.x = self->position.components.x.parts.units;
        point.y = self->position.components.y.parts.units - 48;
        point.z = self->position.components.z.parts.units;
        AddHitSphere(&point.x, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x40020c), (HIT_BODY | 1));
        point.x = self->position.components.x.parts.units;
        point.y = self->position.components.y.parts.units - 128;
        point.z = self->position.components.z.parts.units;
        AddHitSphere(&point.x, &data->hit, (uint32_t)self->index << 24 | 0x40020c, (HIT_BODY | 1));
    }
}

/* 0x800EC17C */
void Servbot_Thrower_ReactRandomly(Actor *self)
{
    uint32_t random;
    switch (self->phase) {
        case 0:
            self->subPhase = NEXT_RANDOM2() & 1;
            self->animation = g_servbotReactAnimations[self->subPhase * 2];
            self->phase++;
            random = NEXT_RANDOM2();
            SetEyesFrame(self, random & 1 ? 4 : 6);
            AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                     self->position.components.y.parts.units, self->position.components.z.parts.units);
            break;
        case 1:
            if (ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) {
                self->animation = g_servbotReactAnimations[self->subPhase * 2 + 1];
                self->phase++;
            }
            break;
        /* Any number above 1 compiles the same here. */
        case 2:
            break;
    }
}

/* 0x800ECAD8 */
void Servbot_CalincaTundra_Variant1_JumpAndThrowBomb(Actor *self)
{
    EntityBody *platform, *targetEntity, *bomb;
    ServbotPerchedData *data;
    EntityStats *stats;
    EntityPosition throwTarget;
    PaddedShortVector perchSpot, perchPosition;
    short heading;
    data = SERVBOT_PERCHED_DATA(self);
    platform = g_stageEventState.entities[0].body;
    targetEntity = g_stageEventState.entities[1].body;
    stats = g_entityStats[platform->type];
    throwTarget = targetEntity->position.coordinates;
    throwTarget.y.parts.units = -1664;
    MovePositionAtHeading(&throwTarget, targetEntity->rotation.heading, 1024, 0, -16384);
    if (self->phase == 0) {
        heading = GetHeadingTo(&throwTarget, &self->position.coordinates);
        TurnEntityToward((EntityBody *)self, heading, 32);
        if ((signed char)IsInFacingArc((EntityBody *)self, &throwTarget, 32)) {
            self->animation = 12;
            self->phase++;
            data->timer = 15;
            self->velocity.y = -640;
            self->acceleration.y = 64;
            data->status |= SERVBOT_PERCHED_HOLD_ANIMATION;
            self->spawn.owner = NO_OWNER;
            bomb = CreateStageObject();
            if (bomb != 0) {
                bomb->flags = ENTITY_ACTIVE;
                bomb->type = 0x24;
                bomb->variant = 0;
                bomb->spawnFlags |= 2;
                data->status |= SERVBOT_PERCHED_HOLDING_BOMB;
                bomb->rotation.pitch = 0;
                bomb->rotation.heading = self->rotation.heading;
                bomb->rotation.roll = 0;
                bomb->velocity.x = 0;
                bomb->acceleration.y = 0;
                bomb->velocity.z = 0;
                bomb->velocity.y = 0;
                bomb->spawn.settings.spawnSetting = stats->contactDamage;
                bomb->spawn.settings.spawnSetting2 = 1;
                self->spawn.owner = bomb;
            }
        }
    } else if (self->phase == 1) {
        if ((signed char)self->animationStatus < 0) {
            self->position.components.x.value = data->perchX * 65536;
            self->position.components.y.value = data->perchY * 65536;
            self->position.components.z.value = data->perchZ * 65536;
            MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, 0);
            self->velocity.y += self->acceleration.y;
            data->perchX = self->position.components.x.parts.units;
            data->perchY = self->position.components.y.parts.units;
            data->perchZ = self->position.components.z.parts.units;
        } else {
            if (data->timer != 0) {
                if (--data->timer == 0)
                    data->status &= ~SERVBOT_PERCHED_HOLD_ANIMATION;
            } else {
                if (self->animationFrame == 6)
                    data->status |= SERVBOT_PERCHED_HOLD_ANIMATION;
                self->position.components.x.value = data->perchX * 65536;
                self->position.components.y.value = data->perchY * 65536;
                self->position.components.z.value = data->perchZ * 65536;
                MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, 0);
                self->velocity.y += self->acceleration.y;
                data->perchX = self->position.components.x.parts.units;
                data->perchY = self->position.components.y.parts.units;
                data->perchZ = self->position.components.z.parts.units;
                if (self->velocity.y >= 0)
                    data->status &= ~SERVBOT_PERCHED_HOLD_ANIMATION;
            }
            if (self->animationFrame == 12) {
                bomb = self->spawn.owner;
                if (bomb != NO_OWNER) {
                    throwTarget.x.parts.units += (NEXT_RANDOM2() & 0x7f) - 63;
                    throwTarget.z.parts.units += (NEXT_RANDOM2() & 0x7f) - 63;
                    bomb->velocity.x = 0;
                    bomb->velocity.y = CalcArcSpeedY(&bomb->position.coordinates, &throwTarget, 1536, 64, -1);
                    bomb->velocity.z = -1536;
                    bomb->acceleration.y = 64;
                    bomb->subPhase = 1;
                }
                PlaySoundAt(g_servbotThrowSounds[NEXT_RANDOM2() & 3], &self->position.coordinates);
                data->status &= ~SERVBOT_PERCHED_HOLDING_BOMB;
            }
        }
        platform = g_stageEventState.entities[0].body;
        perchSpot.x = g_servbotPerchSpots[self->variant].x;
        perchSpot.y = g_servbotPerchSpots[self->variant].y;
        perchSpot.z = g_servbotPerchSpots[self->variant].z;
        TransformPointByModelPart(platform, 2, &perchSpot, &perchPosition);
        if (perchPosition.y + data->perchY > perchPosition.y) {
            data->perchY = 0;
            self->phase++;
        }
    } else {
        if (self->subPhase == 0) {
            if (TurnEntityToward((EntityBody *)self, platform->rotation.heading, 32) == 0) {
                data->timer = self->pitchSpeed;
                self->animation = 1;
                self->step = 0;
                self->phase = 0;
            }
        } else {
            if (TurnEntityToward((EntityBody *)self, platform->rotation.heading + ANGLE_180, 20) == 0) {
                data->timer = self->pitchSpeed;
                self->animation = 1;
                self->step = 0;
                self->phase = 0;
            }
        }
    }
    platform = g_stageEventState.entities[0].body;
    perchSpot.x = g_servbotPerchSpots[self->variant].x;
    perchSpot.y = g_servbotPerchSpots[self->variant].y;
    perchSpot.z = g_servbotPerchSpots[self->variant].z;
    TransformPointByModelPart(platform, 2, &perchSpot, &perchPosition);
    self->position.components.x.value = (uint32_t)(perchPosition.x + data->perchX) << 16;
    self->position.components.y.value = (uint32_t)(perchPosition.y + data->perchY) << 16;
    self->position.components.z.value = (uint32_t)(perchPosition.z + data->perchZ) << 16;
}

extern ActorFunc g_servbotCarriedSteps[];

/* 0x800ECBB8 */
void Servbot_RunCarriedStep(Actor *self)
{
    ENTITY_HANDLER(self, g_servbotCarriedSteps, step)(self);
}
