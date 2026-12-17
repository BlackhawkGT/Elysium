#include "attached_flame_work.h"
#include "cached_player_position.h"
#include "message_ids.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "engurbot_glyde_car.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "hover_gustaff.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_data.h"
#include "servbot_mole.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "sukaritt.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "zimmerman_glyde_gun.h"
#include "gemeinschaft_part_heading.h"
#include "audio_functions.h"
#include "drache_ships.h"
#include "drill_bon_steps.h"
#include "extending_beam_work_views.h"
#include "glyde_car_core.h"
#include "model_part_transform_views.h"
#include "player_position_words.h"
#include "player_views.h"
#include "rising_smoke_work_views.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "wojigairon_attack_tables.h"
#include "models_misc.h"
#include "player_struct.h"
#include "stage_shared_values.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "sound_names.h"

/* 0x800F39B0 */
int GemeinschaftGlydeCar_GetPart5HeadingToPlayer(Actor *self)
{
    struct {
        PaddedShortVector localPoint;
        PaddedShortVector worldPoint;
        EntityPosition position;
    } work;

    work.localPoint.x = 112;
    work.localPoint.y = 19;
    work.localPoint.z = 0;
    TransformPointByModelPart(self, 5, &work.localPoint, &work.worldPoint);
    work.position.x.value = (uint32_t)(int32_t)work.worldPoint.x << 16;
    work.position.y.value = (uint32_t)(int32_t)work.worldPoint.y << 16;
    work.position.z.value = (uint32_t)(int32_t)work.worldPoint.z << 16;
    return GetHeadingTo(&work.position, &g_player.position.coordinates);
}

/* 0x800F1738 */
void GemeinschaftGlydeCar_CalincaTundra_WaitForBattleStart(Actor *self)
{
    GemeinschaftGlydeCarParts *data;
    int battleStarted;
    data = GEMEINSCHAFT_GLYDE_CAR_DATA(self)->parts;
    battleStarted = IsGameFlagSet(FLAG_TRAIN_BATTLE_STARTED);
    if (battleStarted != 0) {
        self->phase = 0;
        self->step++;
        data->attackTimer = 90;
        self->spawn.settings.spawnSetting3 = 3;
    }
}

/* 0x800F1794 */
void GemeinschaftGlydeCar_CalincaTundra_LobShellVolleys(Actor *self)
{
    GemeinschaftGlydeCarParts *parts;
    uint16_t attacks;
    short timer;
    uint8_t c;
    GemeinschaftGlydeCarData *data = (GemeinschaftGlydeCarData *)&self->data;
    GemeinschaftGlydeCarVoice *voice;
    parts = data->parts;
    attacks = data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_AIMING;
    voice = GEMEINSCHAFT_GLYDE_CAR_VOICE(self);
    switch (self->phase) {
        case 0:
            timer = parts->attackTimer;
            if (timer != 0) {
                parts->attackTimer = timer - 1;
                return;
            }
            self->phase++;
            parts->attackTimer = 0;
            self->spawn.settings.spawnSetting = 0;
            self->spawn.settings.spawnSetting2 = 18;
            return;
        case 1:
            timer = parts->attackTimer;
            if (timer == 0) {
                if (*(signed char *)&self->spawn.settings.spawnSetting2 != 0) {
                    if ((signed char)self->spawn.settings.spawnSetting < 3) {
                        if ((voice->dialogueFlags & 1) == 0) {
                            PlaySoundPanned(0x28d, 0, 0);
                            voice->dialogueFlags |= 1;
                        }
                        data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_LOB_SHOT_REQUESTED;
                        parts->lobSetting = self->spawn.settings.spawnSetting;
                        self->spawn.settings.spawnSetting2--;
                        parts->attackTimer = 10;
                        self->spawn.settings.spawnSetting++;
                        return;
                    }
                    self->spawn.settings.spawnSetting = 0;
                    return;
                }
                self->phase++;
                return;
            }
            parts->attackTimer = timer - 1;
            return;
        case 2:
            if (g_objectLiveMask == 0) {
                data->statusData.status = attacks & ~GEMEINSCHAFT_GLYDE_CAR_RAISE_AREA_SIGNAL;
                self->phase = 3;
                return;
            }
            break;
        case 3:
            if (*(signed char *)&self->spawn.settings.spawnSetting3 != 0) {
                if (ReadAreaSignal(data->areaSignal, 0) != 0) {
                    parts->attackTimer = 120;
                    self->phase = 0;
                    data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_RAISE_AREA_SIGNAL;
                    if (--*(signed char *)&self->spawn.settings.spawnSetting3 == 2 && (voice->dialogueFlags & 2) == 0) {
                        PlaySoundPanned(0x28f, 0, 0);
                        voice->dialogueFlags |= 2;
                        return;
                    }
                }
            } else {
                self->step++;
                self->phase = 0;
                PlaySoundPanned(0x28e, 0, 0);
            }
            break;
    }
}

/* 0x800F1B44 */
void GemeinschaftGlydeCar_CalincaTundra_StartTalkAfterDelay(Actor *self)
{
    short timer;
    uint8_t phase;
    EntityBody *partner;
    GemeinschaftGlydeCarParts *data = GEMEINSCHAFT_GLYDE_CAR_DATA(self)->parts;
    phase = self->phase;
    partner = g_secondStageEntity.body;
    if (phase == 0) {
        timer = data->dialogueDelay;
        if (timer == 0) {
            self->phase = phase + 1;
            BeginDialogueWithEntity((EntityBody *)self, 0x12, 0, MESSAGE_CALINCA_TUNDRA_B_CAR_WARP_TO_STAGE_53);
            g_stageSharedValues.trainLife = (int)partner->life;
            return;
        }
        data->dialogueDelay = timer - 1;
    }
}

/* 0x800F3A20 */
void GemeinschaftGlydeCar_CalincaTundra_FireSideMissileBursts(Actor *self)
{
    GemeinschaftGlydeCarData *data = GEMEINSCHAFT_GLYDE_CAR_DATA(self);
    GemeinschaftGlydeCarParts *parts;
    parts = data->parts;
    GemeinschaftGlydeCar_AimAtPlayerSide(self, 0);
    GemeinschaftGlydeCar_AimAtPlayerSide(self, 1);
    if (parts->burstCount < 3) {
        if (parts->burstTimer == 0) {
            if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_PART1_GUN_GONE) == 0) {
                GemeinschaftGlydeCar_FireMissile(self, 2);
            }
            if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_PART3_GUN_GONE) == 0) {
                GemeinschaftGlydeCar_FireMissile(self, 4);
            }
            parts->burstTimer = 2;
            parts->burstCount++;
        } else {
            parts->burstTimer--;
        }
    } else {
        parts->burstTimer = 30;
        parts->burstCount = 0;
    }
}

/* 0x800F1EA8 */
void GemeinschaftGlydeCar_SpawnBeam(Actor *self)
{
    GemeinschaftGlydeCarData *data;
    EntityStats *stats;
    Model *model;
    ShortVector localPoint;
    ShortVector worldPoint;

    stats = g_entityStats[self->type];
    data = GEMEINSCHAFT_GLYDE_CAR_DATA(self);
    model = CreateStageModel();
    if (model != 0) {
        model->spawnFlags |= 2;
        model->flags = 1;
        model->type = 0x56;
        model->subtype = 0;
        model->variant = 0;
        model->statsRow = 0;
        model->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
        localPoint.x = 256;
        localPoint.y = 0;
        localPoint.z = 0;
        TransformPointByModelPart(self, 5, &localPoint, &worldPoint);
        model->position.components.x.value = (int)((uint32_t)(int)worldPoint.x << 16);
        model->position.components.y.value = (int)((uint32_t)(int)worldPoint.y << 16);
        model->position.components.z.value = (int)((uint32_t)(int)worldPoint.z << 16);
        model->rotation.pitch = -56;
        model->rotation.roll = 0;
        model->rotation.heading = self->rotation.heading + data->gunHeading;
        model->subPhase = stats->shotDamage;
        data->beam = model;
    }
}

/* 0x800F19E8 */
void GemeinschaftGlydeCar_CalincaTundra_FireCannonAndLobShells(Actor *self)
{
    GemeinschaftGlydeCarParts *parts;
    GemeinschaftGlydeCarData *data = (GemeinschaftGlydeCarData *)&self->data;
    parts = data->parts;
    data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_AIMING;
    if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_CANNON_ACTIVE) == 0) {
        data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_CANNON_FIRING;
    }
    if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_BELOW_HALF_LIFE) != 0) {
        data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_CANNON_ACTIVE;
    }
    if (IsGameFlagSet(0x582) != 0) {
        switch (self->phase) {
            case 0:
                if (parts->attackTimer != 0) {
                    parts->attackTimer--;
                } else {
                    self->phase = 1;
                    parts->attackTimer = 0;
                    self->spawn.settings.spawnSetting = 0;
                    self->spawn.settings.spawnSetting2 = 15;
                }
                break;
            case 1:
                if (parts->attackTimer == 0) {
                    if (*(signed char *)&self->spawn.settings.spawnSetting2 != 0) {
                        if ((signed char)self->spawn.settings.spawnSetting < 3) {
                            data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_LOB_SHOT_REQUESTED;
                            parts->lobSetting = self->spawn.settings.spawnSetting;
                            parts->attackTimer = 20;
                            self->spawn.settings.spawnSetting++;
                            self->spawn.settings.spawnSetting2--;
                        } else {
                            self->spawn.settings.spawnSetting = 0;
                        }
                    } else {
                        self->phase = 0;
                        parts->attackTimer = 40;
                    }
                } else {
                    parts->attackTimer--;
                }
                break;
        }
    } else {
        self->phase = 0;
        parts->attackTimer = 0;
    }
}

/* 0x800F224C */
void GemeinschaftGlydeCar_CalincaTundra_AimPart5AtPlayer(Actor *self)
{
    short turn;
    int angleToPlayer;
    uint32_t heading;
    struct {
        LongVector position;
        PaddedShortVector localPoint;
        PaddedShortVector part5Point;
    } points;
    GemeinschaftGlydeCarData *data = GEMEINSCHAFT_GLYDE_CAR_DATA(self);
    points.localPoint.x = 256;
    points.localPoint.y = 0;
    points.localPoint.z = 0;
    TransformPointByModelPart(self, 5, &points.localPoint, &points.part5Point);
    points.position.x = (int32_t)points.part5Point.x * 0x10000;
    points.position.y = (int32_t)points.part5Point.y * 0x10000;
    points.position.z = (int32_t)points.part5Point.z * 0x10000;
    heading = GetHeadingTo(&g_player.position.coordinates, (EntityPosition *)&points.position);
    angleToPlayer = ShortestAngleDelta12((int)self->rotation.heading + data->gunHeading, (int)(short)heading);
    turn = (short)angleToPlayer;
    if ((int)turn + 8U > 16) {
        if (turn > 8) {
            data->gunHeading += 8;
        } else {
            data->gunHeading -= 8;
        }
    } else {
        data->gunHeading += turn;
    }
    data->gunAim = data->gunHeading;
}

/* 0x800F2160 */
void GemeinschaftGlydeCar_CalincaTundra_AimPart6AtPlayer(Actor *self)
{
    short turn;
    int angleToPlayer;
    uint32_t heading;
    struct {
        LongVector turretPosition;
        PaddedShortVector localPoint;
        PaddedShortVector turretPoint;
    } points;
    GemeinschaftGlydeCarData *data = GEMEINSCHAFT_GLYDE_CAR_DATA(self);

    points.localPoint.x = -192;
    points.localPoint.y = -184;
    points.localPoint.z = 176;
    TransformPointByModelPart(self, 6, &points.localPoint, &points.turretPoint);
    points.turretPosition.x = (int32_t)points.turretPoint.x * 0x10000;
    points.turretPosition.y = (int32_t)points.turretPoint.y * 0x10000;
    points.turretPosition.z = (int32_t)points.turretPoint.z * 0x10000;
    heading = GetHeadingTo(&g_cachedPlayerPosition, (EntityPosition *)&points.turretPosition);
    angleToPlayer = ShortestAngleDelta12((int)self->rotation.heading + data->turretHeading, (int)(short)heading);
    turn = (short)angleToPlayer;
    if ((int)turn + 8U > 16) {
        if (turn > 8) {
            data->turretHeading += 8;
        } else {
            data->turretHeading -= 8;
        }
    } else {
        data->turretHeading += turn;
    }
}

/* 0x800F3AF0 */
void GemeinschaftGlydeCar_EmitCoreEffects(Actor *self)
{
    GemeinschaftGlydeCarData *data = GEMEINSCHAFT_GLYDE_CAR_DATA(self);
    GemeinschaftGlydeCarVoice *voice = GEMEINSCHAFT_GLYDE_CAR_VOICE(self);
    GemeinschaftGlydeCarParts *parts;
    Actor *spawnedActor;
    Model *spawnedModel;
    Unit *spawnedUnit;
    struct {
        short localPoint[4], corePoint[4];
    } points;
    signed char i;

    parts = data->parts;
    if (*(signed char *)&self->parts[6].display & PART_HIDDEN) {
        return;
    }
    data->coreEffectTimer--;
    if (data->coreEffectTimer & 1) {
        spawnedUnit = CreateCommonUnit();
        if (spawnedUnit != 0) {
            spawnedUnit->flags = 1;
            spawnedUnit->type = 0;
            spawnedUnit->subtype = 0;
            spawnedUnit->variant = 0;
            spawnedUnit->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
            points.localPoint[0] = 0;
            points.localPoint[1] = -112;
            points.localPoint[2] = -112;
            TransformPointByModelPart(self, 6, points.localPoint, points.corePoint);
            NEXT_RANDOM2();
            spawnedUnit->position.x = points.corePoint[0] + ((uint32_t)(((g_randomSeed & 0x1ff) - 256) * 384) >> 8);
            NEXT_RANDOM2();
            spawnedUnit->position.y = points.corePoint[1] + ((uint32_t)(((g_randomSeed & 0x1ff) - 256) * 384) >> 8);
            NEXT_RANDOM2();
            spawnedUnit->position.z = points.corePoint[2] + ((uint32_t)(((g_randomSeed & 0x1ff) - 256) * 384) >> 8);
            spawnedUnit->spawn.settings.spawnSetting = (NEXT_RANDOM2() & 0x7f) + 64;
        }
    }
    if (data->coreEffectTimer == 0) {
        self->parts[6].display |= PART_HIDDEN;
        for (i = 0; i < 3; i++) {
            if (parts->smoke[i] != (Model *)-1) {
                parts->smoke[i]->step = 2;
                parts->smoke[i] = (Model *)-1;
            }
        }
        spawnedModel = CreateCommonModel();
        if (spawnedModel != 0) {
            spawnedModel->flags = 1;
            spawnedModel->spawnFlags |= 2;
            spawnedModel->type = 7;
            spawnedModel->subtype = 0;
            spawnedModel->variant = 0;
            points.localPoint[0] = 0;
            points.localPoint[1] = -112;
            points.localPoint[2] = -112;
            TransformPointByModelPart(self, 6, points.localPoint, points.corePoint);
            spawnedModel->position.components.x.parts.units = points.corePoint[0];
            spawnedModel->position.components.y.parts.units = points.corePoint[1];
            spawnedModel->position.components.z.parts.units = points.corePoint[2];
            spawnedModel->spawn.values.spawnValue = 0xff;
            spawnedModel->spawn.values.spawnValue2 = 0;
        }
        PlaySoundPanned(SOUND_GLYDE_CAR_CORE_DESTROYED, 0, 0);
        voice->partLossFlags = 3;
        if (parts->partLife[5] < 0) {
            if (parts->partLife[2] >= 0) {
                self->life -= (uint16_t)parts->partLife[2];
                parts->partLife[2] = -1;
            }
            if (parts->partLife[3] >= 0) {
                self->life -= (uint16_t)parts->partLife[3];
                parts->partLife[3] = -1;
            }
            if (parts->partLife[4] >= 0) {
                self->life -= (uint16_t)parts->partLife[4];
                parts->partLife[4] = -1;
            }
        } else {
            self->life -= (uint16_t)parts->partLife[5];
        }
        spawnedModel = CreateStageModel();
        if (spawnedModel != 0) {
            spawnedModel->flags = 1;
            spawnedModel->type = 3;
            spawnedModel->subtype = 0;
            spawnedModel->variant = 0x15;
            spawnedModel->statsRow = 6;
            spawnedModel->position.components.x.value = 0;
            spawnedModel->position.components.y.value = 0xffc0;
            spawnedModel->position.components.z.value = 0;
            spawnedModel->spawn.settings.spawnSetting = 0;
            spawnedModel->spawn.settings.spawnSetting2 = 0;
            spawnedModel->spawn.values.spawnValue2 = 0;
            FLYING_SMOKE_DATA(spawnedModel)->owner = (EntityBody *)self;
        }
        for (i = 0; i < 4; i++) {
            spawnedActor = CreateActor();
            if (spawnedActor != 0) {
                spawnedActor->flags = 1;
                spawnedActor->type = 0x2d;
                spawnedActor->subtype = 0;
                spawnedActor->variant = 0x41;
                spawnedActor->statsRow = 6;
                spawnedActor->rotation.heading = g_glydeCarBirdbotHeadings[i];
                spawnedActor->spawnFlags |= 2;
                points.localPoint[0] = 0;
                points.localPoint[1] = -112;
                points.localPoint[2] = -112;
                TransformPointByModelPart(self, 6, points.localPoint, points.corePoint);
                spawnedActor->position.components.x.value = (points.corePoint[0] + g_glydeCarBirdbotSpots[i * 2]) << 16;
                spawnedActor->position.components.y.value = points.corePoint[1] << 16;
                spawnedActor->position.components.z.value = (points.corePoint[2] + g_glydeCarBirdbotSpots[i * 2 + 1])
                                                            << 16;
                spawnedActor->velocity.y = -g_glydeCarBirdbotLaunchSpeeds[i * 2];
                spawnedActor->velocity.z = -g_glydeCarBirdbotLaunchSpeeds[i * 2 + 1];
                spawnedActor->spawn.settings.spawnSetting = 0;
                spawnedActor->spawn.settings.spawnSetting2 = 0;
                *(short *)&spawnedActor->spawn.settings.spawnSetting3 = 0;
            }
        }
        PlaySoundAt(g_glydeCarCoreBlastSounds[NEXT_RANDOM2() & 3], &self->position.coordinates);
        data->statusData.status &= ~GEMEINSCHAFT_GLYDE_CAR_CORE_SMOKING;
    }
}

uint16_t g_glydeCarBirdbotHeadings[4] = {
    0,
    1536,
    1024,
    512,
};

/* 0x800FD764 */
int16_t g_glydeCarBirdbotLaunchSpeeds[8] = { 768, 352, 832, 256, 896, 224, 928, 400 };

/* 0x800F2524 */
void GemeinschaftGlydeCar_CalincaTundra_TakeDamage(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    GemeinschaftGlydeCarData *data;
    GemeinschaftGlydeCarParts *parts;
    Model *smoke;
    uint8_t hitPart;
    int died = 0;
    GemeinschaftGlydeCarVoice *voice;
    short quarterLife, bodyLife;
    signed char i;

    data = GEMEINSCHAFT_GLYDE_CAR_DATA(self);
    parts = data->parts;
    voice = GEMEINSCHAFT_GLYDE_CAR_VOICE(self);
    if (voice->hurtCooldown != 0) {
        voice->hurtCooldown--;
    }
    if (data->hitCooldown != 0) {
        data->hitCooldown--;
    }
    hitPart = 0;
    if (parts->hits[0].flags & HIT_FROM_PLAYER) {
        hitPart = 1;
    } else if (parts->hits[1].flags & HIT_FROM_PLAYER) {
        hitPart = 2;
    } else if (parts->hits[2].flags & HIT_FROM_PLAYER) {
        hitPart = 3;
    }
    if (hitPart != 0) {
        self->tint = 0;
        GetModelPartPosition(self, 7)->blend = 0x7fff;
        if (data->hitCooldown == 0) {
            if (hitPart == 1) {
                died = AddEntityLife(self, -(parts->hits[0].flags & HIT_DAMAGE));
            } else if (hitPart == 2) {
                died = AddEntityLife(self, -(parts->hits[1].flags & HIT_DAMAGE));
            } else {
                died = AddEntityLife(self, -(parts->hits[2].flags & HIT_DAMAGE));
            }
            data->hitCooldown = 4;
            if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_CANNON_ACTIVE) == 0 && voice->hurtCooldown == 0) {
                voice->hurtCooldown = 120;
                if ((NEXT_RANDOM2() & 1) == 0) {
                    PlaySoundPanned(g_glydeCarHurtVoices[NEXT_RANDOM2() & 7], 0, 0);
                }
            }
        }
        if (died != 0) {
            data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_DESTROYED;
            parts->wreckFrames = 60;
            self->step = 3;
            self->phase = 0;
            parts->dialogueDelay = 150;
            if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_PART1_GUN_GONE) == 0) {
                data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_PART1_GUN_GONE;
                parts->sideBurnFrames[0] = 45;
                parts->partLife[0] = -1;
            }
            if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_PART3_GUN_GONE) == 0) {
                data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_PART3_GUN_GONE;
                parts->sideBurnFrames[1] = 45;
                parts->partLife[1] = -1;
            }
            if (data->beam != (Model *)-1) {
                data->beam->state = 2;
                QueueAudioCommand5();
                PlaySoundAt(SOUND_EXTENDING_BEAM_CUT_OFF, &data->beam->position.coordinates);
            }
            if (data->muzzleGlow != (Unit *)-1) {
                data->muzzleGlow->phase = 1;
            }
        } else {
            quarterLife = (short)self->maxLife / 4;
            if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_BELOW_THREE_QUARTERS_LIFE) == 0) {
                if (self->life < quarterLife * 3) {
                    data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_BELOW_THREE_QUARTERS_LIFE;
                    smoke = CreateStageModel();
                    if (smoke != 0) {
                        smoke->flags = 1;
                        smoke->type = 3;
                        smoke->subtype = 0;
                        smoke->variant = 0x14;
                        smoke->statsRow = 7;
                        smoke->position.components.x.value = 0xee0000;
                        smoke->position.components.y.value = -0x2ae0000;
                        smoke->position.components.z.value = -WORLD_UNITS(133);
                        smoke->spawn.settings.spawnSetting = 0;
                        smoke->spawn.settings.spawnSetting2 = 0;
                        smoke->spawn.values.spawnValue2 = 0;
                        FLYING_SMOKE_DATA(smoke)->owner = (EntityBody *)self;
                    }
                }
            }
            if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_BELOW_HALF_LIFE) == 0) {
                if (self->life < quarterLife * 2) {
                    data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_BELOW_HALF_LIFE;
                    smoke = CreateStageModel();
                    if (smoke != 0) {
                        smoke->flags = 1;
                        smoke->type = 3;
                        smoke->subtype = 0;
                        smoke->variant = 0x14;
                        smoke->statsRow = 7;
                        smoke->position.components.x.value = 0x1d0000;
                        smoke->position.components.y.value = -0x2ae0000;
                        smoke->position.components.z.value = 0x1030000;
                        smoke->spawn.settings.spawnSetting = 0;
                        smoke->spawn.settings.spawnSetting2 = 0;
                        smoke->spawn.values.spawnValue2 = 0;
                        FLYING_SMOKE_DATA(smoke)->owner = (EntityBody *)self;
                    }
                }
            }
            if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_BELOW_QUARTER_LIFE) == 0 &&
                self->life < quarterLife) {
                data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_BELOW_QUARTER_LIFE;
                smoke = CreateStageModel();
                if (smoke != 0) {
                    smoke->flags = 1;
                    smoke->type = 3;
                    smoke->subtype = 0;
                    smoke->variant = 0x14;
                    smoke->statsRow = 7;
                    smoke->position.components.x.value = 0x1d0000;
                    smoke->position.components.y.value = -0x2ae0000;
                    smoke->position.components.z.value = 0;
                    smoke->spawn.settings.spawnSetting = 0;
                    smoke->spawn.settings.spawnSetting2 = 0;
                    smoke->spawn.values.spawnValue2 = 0;
                    FLYING_SMOKE_DATA(smoke)->owner = (EntityBody *)self;
                }
            }
        }
    }
    if (parts->hits[1].flags & HIT_FROM_PLAYER) {
        bodyLife = self->life;
        self->life = parts->partLife[0];
        if (AddEntityLife(self, -(parts->hits[1].flags & HIT_DAMAGE)) != 0) {
            data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_PART1_GUN_GONE;
            parts->sideBurnFrames[0] = 45;
            PlaySoundPanned(SOUND_GLYDE_CAR_GUN_DESTROYED, 0, 0);
            voice->partLossFlags = 3;
        }
        parts->partLife[0] = self->life;
        self->life = bodyLife;
        if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_CANNON_ACTIVE) == 0 && voice->hurtCooldown == 0) {
            voice->hurtCooldown = 120;
            if ((NEXT_RANDOM2() & 1) == 0) {
                PlaySoundPanned(g_glydeCarHurtVoices[NEXT_RANDOM2() & 7], 0, 0);
            }
        }
        self->tint = 0;
        GetModelPartPosition(self, 1)->blend = 0x7fff;
    }
    if (parts->hits[2].flags & HIT_FROM_PLAYER) {
        bodyLife = self->life;
        self->life = parts->partLife[1];
        if (AddEntityLife(self, -(parts->hits[2].flags & HIT_DAMAGE)) != 0) {
            data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_PART3_GUN_GONE;
            parts->sideBurnFrames[1] = 45;
            PlaySoundPanned(SOUND_GLYDE_CAR_GUN_DESTROYED, 0, 0);
            voice->partLossFlags = 3;
        }
        parts->partLife[1] = self->life;
        self->life = bodyLife;
        if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_CANNON_ACTIVE) == 0 && voice->hurtCooldown == 0) {
            voice->hurtCooldown = 120;
            if ((NEXT_RANDOM2() & 1) == 0) {
                PlaySoundPanned(g_glydeCarHurtVoices[NEXT_RANDOM2() & 7], 0, 0);
            }
        }
        self->tint = 0;
        GetModelPartPosition(self, 3)->blend = 0x7fff;
    }
    if (parts->hits[3].flags & HIT_FROM_PLAYER) {
        bodyLife = self->life;
        self->life = parts->partLife[2];
        if (AddEntityLife(self, -(parts->hits[3].flags & HIT_DAMAGE)) != 0) {
            smoke = CreateStageModel();
            if (smoke != 0) {
                parts->smoke[0] = smoke;
                smoke->flags = 1;
                smoke->type = 3;
                smoke->subtype = 0;
                smoke->variant = 0x14;
                smoke->statsRow = 6;
                smoke->position.components.x.value = 0xc00000;
                smoke->position.components.y.value = -0xb80000;
                smoke->position.components.z.value = 0xf00000;
                smoke->spawn.settings.spawnSetting = 0;
                smoke->spawn.settings.spawnSetting2 = 0;
                smoke->spawn.values.spawnValue2 = 0;
                FLYING_SMOKE_DATA(smoke)->owner = (EntityBody *)self;
            }
            data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_GUN_0_GONE;
        }
        parts->partLife[2] = self->life;
        self->life = bodyLife;
        if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_CANNON_ACTIVE) == 0 && voice->hurtCooldown == 0) {
            voice->hurtCooldown = 120;
            if ((NEXT_RANDOM2() & 1) == 0) {
                PlaySoundPanned(g_glydeCarHurtVoices[NEXT_RANDOM2() & 7], 0, 0);
            }
        }
        self->tint = 0;
        GetModelPartPosition(self, 6)->blend = 0x7fff;
    }
    if (parts->hits[4].flags & HIT_FROM_PLAYER) {
        bodyLife = self->life;
        self->life = parts->partLife[3];
        if (AddEntityLife(self, -(parts->hits[4].flags & HIT_DAMAGE)) != 0) {
            smoke = CreateStageModel();
            if (smoke != 0) {
                parts->smoke[1] = smoke;
                smoke->flags = 1;
                smoke->type = 3;
                smoke->subtype = 0;
                smoke->variant = 0x14;
                smoke->statsRow = 6;
                smoke->position.components.x.value = 0;
                smoke->position.components.y.value = -0xb80000;
                smoke->position.components.z.value = 0xf00000;
                smoke->spawn.settings.spawnSetting = 0;
                smoke->spawn.settings.spawnSetting2 = 0;
                smoke->spawn.values.spawnValue2 = 0;
                FLYING_SMOKE_DATA(smoke)->owner = (EntityBody *)self;
            }
            data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_GUN_1_GONE;
        }
        parts->partLife[3] = self->life;
        self->life = bodyLife;
        if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_CANNON_ACTIVE) == 0 && voice->hurtCooldown == 0) {
            voice->hurtCooldown = 120;
            if ((NEXT_RANDOM2() & 1) == 0) {
                PlaySoundPanned(g_glydeCarHurtVoices[NEXT_RANDOM2() & 7], 0, 0);
            }
        }
        self->tint = 0;
        GetModelPartPosition(self, 6)->blend = 0x7fff;
    }
    if (parts->hits[5].flags & HIT_FROM_PLAYER) {
        bodyLife = self->life;
        self->life = parts->partLife[4];
        if (AddEntityLife(self, -(parts->hits[5].flags & HIT_DAMAGE)) != 0) {
            smoke = CreateStageModel();
            if (smoke != 0) {
                parts->smoke[2] = smoke;
                smoke->flags = 1;
                smoke->type = 3;
                smoke->subtype = 0;
                smoke->variant = 0x14;
                smoke->statsRow = 6;
                smoke->position.components.x.value = -0xc00000;
                smoke->position.components.y.value = -0xc00000;
                smoke->position.components.z.value = 0xf00000;
                smoke->spawn.settings.spawnSetting = 0;
                smoke->spawn.settings.spawnSetting2 = 0;
                smoke->spawn.values.spawnValue2 = 0;
                FLYING_SMOKE_DATA(smoke)->owner = (EntityBody *)self;
            }
            data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_GUN_2_GONE;
        }
        parts->partLife[4] = self->life;
        self->life = bodyLife;
        if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_CANNON_ACTIVE) == 0 && voice->hurtCooldown == 0) {
            voice->hurtCooldown = 120;
            if ((NEXT_RANDOM2() & 1) == 0) {
                PlaySoundPanned(g_glydeCarHurtVoices[NEXT_RANDOM2() & 7], 0, 0);
            }
        }
        self->tint = 0;
        GetModelPartPosition(self, 6)->blend = 0x7fff;
    }
    if (parts->hits[6].flags & HIT_FROM_PLAYER) {
        bodyLife = self->life;
        self->life = parts->partLife[5];
        if (AddEntityLife(self, -(parts->hits[6].flags & HIT_DAMAGE)) != 0) {
            data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_CORE_SMOKING | GEMEINSCHAFT_GLYDE_CAR_GUN_0_GONE |
                                       GEMEINSCHAFT_GLYDE_CAR_GUN_1_GONE | GEMEINSCHAFT_GLYDE_CAR_GUN_2_GONE |
                                       GEMEINSCHAFT_GLYDE_CAR_GUNS_GONE;
            data->coreEffectTimer = 90;
            for (i = 2; i < 5; i++) {
                parts->partLife[i] = -1;
            }
        }
        parts->partLife[5] = self->life;
        self->life = bodyLife;
        self->tint = 0;
        GetModelPartPosition(self, 6)->blend = 0x7fff;
        return;
    }
    if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_GUNS_GONE) != 0) {
        return;
    }
    if ((data->statusData.status &
         (GEMEINSCHAFT_GLYDE_CAR_GUN_0_GONE | GEMEINSCHAFT_GLYDE_CAR_GUN_1_GONE | GEMEINSCHAFT_GLYDE_CAR_GUN_2_GONE)) ==
        (GEMEINSCHAFT_GLYDE_CAR_GUN_0_GONE | GEMEINSCHAFT_GLYDE_CAR_GUN_1_GONE | GEMEINSCHAFT_GLYDE_CAR_GUN_2_GONE)) {
        data->coreEffectTimer = 90;
        data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_CORE_SMOKING | GEMEINSCHAFT_GLYDE_CAR_GUNS_GONE;
    }
}

extern ActorDataSceneFunc g_gemeinschaftGlydeCarTrainScenesStates[];

/* 0x800EADBC */
void UpdateGemeinschaftGlydeCar_TrainScenes(Actor *self)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_gemeinschaftGlydeCarTrainScenesStates[self->state](self, data, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              data->motionCueIndicesData.animation.animationFrame);
        } else {
            if ((data->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_HOLD_ANIMATION) != 0) {
                ProcessPrimaryAnimationFrame(self);
            } else {
                StepPrimaryAnimation(self);
            }
        }
        AddShadow((struct EntityBody *)self, 48, 256, 0);
    }
}

extern CollisionShape g_gemeinschaftGlydeCarTrainScenesCollisionShape;

void GemeinschaftGlydeCar_TrainScenes_RunAction(Actor *self, void *data, EventScene *scene);

/* 0x800EAED0 */
void GemeinschaftGlydeCar_TrainScenes_Init(Actor *self, void *data, EventScene *scene)
{
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->animation = 0;
    self->airborne = 0;
    self->collisionShape = &g_gemeinschaftGlydeCarTrainScenesCollisionShape;
    self->previousAnimation = 0xff;
    ENTITY_START_STATE(self, 1);
    GemeinschaftGlydeCar_TrainScenes_RunAction(self, data, scene);
}

extern ActorDataSceneFunc g_gemeinschaftGlydeCarTrainScenesActions[];

/* 0x800EAF64 */
void GemeinschaftGlydeCar_TrainScenes_RunAction(Actor *self, void *data, EventScene *scene)
{
    if ((scene->actorTimeData.actor.actorPart != 0xff) &&
        (g_gemeinschaftGlydeCarTrainScenesActions[scene->actorTimeData.actor.actorCue] != 0)) {
        g_gemeinschaftGlydeCarTrainScenesActions[scene->actorTimeData.actor.actorCue](self, data, scene);
    }
}
