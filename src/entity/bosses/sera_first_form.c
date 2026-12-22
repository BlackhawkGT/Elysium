#include "angles.h"
#include "audio_functions.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_shadows.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "jagd_krabbe.h"
#include "math_macros.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "render_data.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "sera_first_form_calls.h"
#include "sera_first_form_faces.h"
#include "sera_first_form_scene_tables.h"
#include "sera_first_form_states.h"
#include "sera_light_trail_spawns.h"
#include "sera_scene_update.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "zimmerman_glyde_gun.h"

void SeraFirstForm_SpawnRandomUnit(Actor *self, uintptr_t scene);

/* 0x800EC658 */
void SeraFirstForm_SpawnSparkRingVariant4(Actor *self, EventScene *scene)
{
    Model *spawned = CreateStageModel();
    if (spawned != 0) {
        spawned->flags = 1;
        spawned->type = 0x65;
        spawned->variant = 4;
        spawned->statsRow = 2;
        spawned->spawnFlags |= SPAWN_LATE_UPDATE;
        spawned->position = self->position;
        spawned->spawn.settings.spawnSetting = 0;
        spawned->spawn.settings.spawnSetting2 = scene->cueTime >> 4;
        spawned->spawn.settings.spawnSetting3 = 0x20;
        spawned->spawn.settings.spawnSetting4 = 64;
    }
}

/* 0x800EB91C */
void SeraFirstForm_RunScene(Actor *self, EventScene *scene)
{
    SeraFirstFormData *data;
    uint8_t *model;
    short bobSpeed;

    data = (SeraFirstFormData *)&self->data;
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_seraFirstFormRunSceneCollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            self->animation = 48;
            ENTITY_START_STATE(self, 1);
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.x = 0;
            self->acceleration.y = 1;
            self->velocity.y = 0;
            data->lifeStage = 0;
            data->attacksLeft &= 0xfd;
            InitializeDualMotionTrack(data, g_seraFirstFormRunSceneEyeAnimations,
                                      g_seraFirstFormRunSceneMouthAnimations);
            HoldEyes(self, data, 0);
            HoldMouth(self, data, 0);
        case 1:
            if (data->sceneStarted == 0) {
                data->lifeStage = 0;
                self->previousAnimation = ANIMATION_NONE;
            } else if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                data->sceneStarted = 0;
            }
            switch (scene->cueTime) {
                case 11:
                case 31:
                case 71:
                case 111:
                case 161:
                case 181:
                case 311:
                case 521:
                case 611:
                case 651:
                case 671:
                case 811:
                case 861:
                case 921:
                case 981:
                    data->sceneStarted = 1;
                    break;
                case 100:
                    SetMouthAnimation(data, 1, 0);
                    break;
                case 150:
                    SetEyeAnimation(data, 1, 0);
                    SetMouthAnimation(data, 0, 0);
                    break;
                case 160:
                    SetMouthAnimation(data, 1, 0);
                    break;

                case 300:
                    SetMouthAnimation(data, 0, 0);
                    break;
                case 310:
                    SetMouthAnimation(data, 1, 0);
                    break;

                case 470:
                    SetMouthAnimation(data, 0, 0);
                    break;
            }
            SeraFirstForm_SpawnRandomUnit(self, (uintptr_t)scene);
            SeraFirstForm_SpawnTimedSeraLightTrail(self, scene);
            SeraFirstForm_SpawnTimedSpark(self, (struct EventScene *)&g_eventSceneFlags);
            if (scene->cue == 1) {
                self->state = 2;
            }
            break;
        case 2:
            switch (scene->cueTime) {
                case 1:
                    self->animation = 49;
                    self->phase = 1;
                    break;
                case 250:
                    model = CreateCommonModel();
                    if (model != 0) {
                        model[0] = 1;
                        model[4] = 7;
                        model[3] |= 1;
                        model[6] = 3;
                        *(WorldPoint *)&((Model *)model)->position.coordinates = *(WorldPoint *)&self->position;
                        ((Model *)model)->spawn.values.spawnValue = 256;
                        ((Model *)model)->spawn.values.spawnValue2 = 0;
                    }
                    break;
                case 350:
                    SeraFirstForm_BeginSequenceMotion(self, data);
                    self->step = 1;
                    break;
            }
            SeraFirstForm_SpawnSmallEntityRing(self, scene);
            SeraFirstForm_SpawnSparkRingsPeriodically(self, scene);
            if (self->step != 0 && SeraFirstForm_Variant2_FadeOutParts(self, data) != 0) {
                self->state = 3;
            }
            break;
    }
    if (self->phase == 0) {
        bobSpeed = self->velocity.y;
        if ((bobSpeed < 0 ? -bobSpeed : bobSpeed) > 8) {
            self->acceleration.y = -self->acceleration.y;
        }
        self->velocity.y += self->acceleration.y;
        self->position.components.y.parts.units -= self->acceleration.y;
    }
}

/* 0x800EAEC0 */
void SeraFirstForm_StartQuake(Actor *self)
{
    EntityPosition *position;
    SceneObject *spawned;
    position = &self->position.coordinates;
    StartCameraShakeAt(8192, 512, 256, 8192, position);
    StartVibrationFromPoint(0x401, 0x10220e0, 256, 8192, position);
    spawned = CreateStageObject();
    if (spawned != 0) {
        spawned->spawnFlags |= 2;
        spawned->flags = 1;
        spawned->type = 3;
        spawned->variant = 0x83;
        spawned->position.coordinates = *position;
        spawned->spawn.settings.spawnSetting = 2;
        spawned->spawn.settings.spawnSetting2 = 0;
    }
}

/* 0x800E98B0 */
void SeraFirstForm_Hover(Actor *self, SeraFirstFormData *data)
{
    int damageResult;
    switch (self->phase) {
        case 0:
            self->animation = 0;
            self->animationPose = 0;
            self->phase++;
            break;
        case 1:
            self->position.components.y.value =
                ((uint32_t)(uint16_t)-64 -
                 ((int)(short)*(rcossin_tbl + ((self->animationFrame * 4096) / 70 & 0xfffU) * 2 + 1) >> 7))
                << 16;
            if (self->animationFrame == 0) {
                self->step = 2;
                if (data->attacksLeft != 0) {
                    self->phase = 0;
                } else {
                    ENTITY_RESET_PHASE(self);
                }
            }
            break;
    }
    damageResult = SeraFirstForm_TakeDamage(self, data);
    if (damageResult != 0) {
        if (damageResult < 0) {
            ENTITY_START_STATE(self, 2);
            data->hitSpheresData.hitSpheres |= SERA_DRAW_SHADOW;
            return;
        }
    }
    data->hitSpheresData.hitSpheres |= (SERA_DRAW_SHADOW | SERA_HIT_SPHERES_ON);
}

/* The state table passes the boss's data to every state, even to this one, which doesn't use it. */
/* 0x800E982C */
void SeraFirstForm_PlayDefeatAnimation(Actor *self, SeraFirstFormData *data)
{
    switch (self->step) {
        case 0:
            self->animation = 15;
            self->animationPose = 0;
            self->step++;
            break;
        case 1:
            if (((*(signed char *)&self->animationStatus == -1))) {
                SetGameFlag(FLAG_MOTHER_ZONE_SERA_FIRST_FORM_DEFEATED);
                self->step++;
                return;
            }
            break;
    }
}

/* 0x800E9530 */
void SeraFirstForm_Init(Actor *self, SeraFirstFormData *data)
{
    int type;
    EntityStats *stats;
    int life;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    type = self->type;
    self->position.components.y.value = -0x600000;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->animationPose = 0;
    stats = EntityStatsOf(type);
    life = (uint16_t)stats->life << 6;
    self->life = life;
    self->maxLife = life;
    self->collisionShape = &g_seraFirstFormCollisionShape;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    data->hitSpheresData.hitSpheres = 0;
    data->attacksLeft = 0;
    data->lifeStage = 0;
    data->ringCount = 0;
    ENTITY_SET_STATE(self, 1);
    ENTITY_RESET_PHASE(self);
    ShowTopLifeGauge((struct EntityBody *)self, 1, 6, 0xffffff);
}

/* 0x800EB298 */
void SeraFirstForm_ActInCutscene(Actor *self, EventScene *scene)
{
    SeraFirstFormData *data;
    Unit *unit;

    data = (SeraFirstFormData *)&self->data;
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_seraFirstFormSceneCollisionShape;
            ZeroWordRange(&self->data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 32;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            data->riseSpeedData.animation.sceneAnimationFrame = 0;
            InitializeDualMotionTrack(data, g_seraFirstFormEyeAnimations, g_seraFirstFormMouthAnimations);
            HoldEyes(self, data, 0);
            HoldMouth(self, data, 0);
            unit = CreateStageUnit();
            if (unit != 0) {
                unit->flags = 3;
                unit->type = 0x1e;
                unit->spawnFlags |= 6;
                unit->variant = 2;
                unit->position.x = 0;
                unit->position.y = -16;
                unit->position.z = -512;
                unit->extra.heading = 0;
                unit->spawn.settings.spawnSetting = 0;
                unit->spawn.settings.spawnSetting2 = 0;
                unit->spawn.settings.spawnSetting3 = 0;
                unit->spawn.settings.spawnSetting4 = 0;
                data->unit = unit->index;
            }
        case 1:
            if (scene->cue == 1) {
                switch (scene->cueTime) {
                    case 57:
                        self->velocity.y = -32;
                        return;
                    case 329:
                        self->velocity.y = 0;
                        return;
                }
                return;
            }
            ENTITY_START_STATE(self, 2);
            return;
        case 2:
            if (scene->cue == 2) {
                return;
            }
            ENTITY_START_STATE(self, 3);
            return;
        case 3:
            if (scene->cue == 3) {
                switch (scene->cueTime) {
                    case 1:
                        return;
                    case 31:
                        unit = GetEntityByHandle(data->unit);
                        unit->spawn.settings.spawnSetting = 1;
                        return;
                    case 136:
                        SetMouthAnimation(data, 0, 0);
                        return;
                    case 181:
                        HoldMouth(self, data, 4);
                        return;
                    case 221:
                        SetEyeAnimation(data, 0, 0);
                        SetMouthAnimation(data, 0, 0);
                        return;
                    case 311:
                        HoldMouth(self, data, 4);
                        return;
                    case 371:
                        SetMouthAnimation(data, 0, 0);
                        return;
                    case 401:
                        HoldMouth(self, data, 4);
                        return;
                    case 451:
                        SetMouthAnimation(data, 0, 0);
                        return;
                    case 481:
                        HoldMouth(self, data, 4);
                        return;
                    case 538:
                        SetMouthAnimation(data, 0, 0);
                        return;
                    case 661:
                        HoldMouth(self, data, 4);
                        return;
                    case 701:
                        SetMouthAnimation(data, 0, 0);
                        return;
                    case 801:
                        HoldMouth(self, data, 4);
                        return;
                    case 851:
                        self->animation = 33;
                        data->riseSpeedData.animation.sceneAnimationFrame = 0;
                        SetMouthAnimation(data, 0, 0);
                        return;
                    case 1001:
                        HoldMouth(self, data, 4);
                        return;
                    case 1051:
                        self->animation = 34;
                        data->riseSpeedData.animation.sceneAnimationFrame = 0;
                        SetEyeAnimation(data, 1, 0);
                        SetMouthAnimation(data, 0, 0);
                        return;
                    case 1091:
                        self->animation = 35;
                        data->riseSpeedData.animation.sceneAnimationFrame = 0;
                        SetEyeAnimation(data, 2, 0);
                        HoldMouth(self, data, 4);
                        return;
                    case 1121:
                        SetMouthAnimation(data, 0, 0);
                        return;
                    case 1231:
                        HoldMouth(self, data, 4);
                        return;
                    case 1261:
                        SetMouthAnimation(data, 0, 0);
                        return;
                    case 1441:
                        HoldMouth(self, data, 4);
                        return;
                    case 1461:
                        SetEyeAnimation(data, 3, 0);
                        SetMouthAnimation(data, 0, 0);
                        return;
                    case 1531:
                        HoldMouth(self, data, 4);
                        return;
                    case 1561:
                        self->animation = 36;
                        data->riseSpeedData.animation.sceneAnimationFrame = 0;
                        SetEyeAnimation(data, 4, 0);
                        return;
                }
                return;
            }
            ENTITY_START_STATE(self, 4);
            return;
        case 4:
            if (scene->cue != 4) {
                return;
            }
            switch (scene->cueTime) {
                case 1:
                    SetMouthAnimation(data, 0, 0);
                    return;
                case 271:
                    HoldMouth(self, data, 4);
                    return;
                case 381:
                    SetEyeAnimation(data, 5, 0);
                    SetMouthAnimation(data, 0, 0);
                    return;
                case 411:
                    HoldMouth(self, data, 4);
                    return;
                case 451:
                    SetMouthAnimation(data, 0, 0);
                    return;
                case 481:
                    HoldMouth(self, data, 4);
                    return;
                case 531:
                    self->animation = 37;
                    data->riseSpeedData.animation.sceneAnimationFrame = 0;
                    SetMouthAnimation(data, 0, 0);
                    return;
                case 571:
                    HoldMouth(self, data, 4);
                    return;
            }
            break;
    }
}

/* 0x800EABE4 */
uint32_t SeraFirstForm_FadeOutParts(Actor *self, SeraFirstFormData *data)
{
    int partDelay;
    PartPosition *part;
    int brightness;
    int color;
    signed char *nextDelay;
    int partIndex;
    int previousPart;
    int fadeTimer;
    fadeTimer = (int)data->timer;
    nextDelay = g_seraFirstFormPartFadeDelays;
    partIndex = 10;
    self->tint = 0;
    do {
        partDelay = *nextDelay;
        nextDelay++;
        part = GetModelPartPosition(self, 10 - partIndex);
        if (fadeTimer <= partDelay) {
            color = fadeTimer + 0x10;
            brightness = color - partDelay;
            if (brightness < 0) {
                brightness = 0;
            }
            color = (brightness | (brightness << 5)) | (brightness << 10);
        } else {
            color = ENTITY_TINT_NORMAL;
        }
        part->blend = color;
        previousPart = partIndex;
        partIndex--;
    } while (previousPart != 0);
    fadeTimer--;
    if (fadeTimer < 0) {
        self->flags &= ~ENTITY_VISIBLE;
        return 1;
    }
    data->timer = (short)fadeTimer;
    return 0;
}

/* 0x800EBDDC */
uint32_t SeraFirstForm_Variant2_FadeOutParts(Actor *self, SeraFirstFormData *data)
{
    int partDelay;
    PartPosition *part;
    int brightness;
    int color;
    signed char *nextDelay;
    int partIndex;
    int previousPart;
    int fadeTimer;
    fadeTimer = (int)data->riseSpeedData.riseSpeed;
    nextDelay = g_seraFirstFormCutscenePartFadeDelays;
    partIndex = 10;
    self->tint = 0;
    do {
        partDelay = *nextDelay;
        nextDelay++;
        part = GetModelPartPosition(self, 10 - partIndex);
        if (fadeTimer <= partDelay) {
            color = fadeTimer + 0x10;
            brightness = color - partDelay;
            if (brightness < 0) {
                brightness = 0;
            }
            color = (brightness | (brightness << 5)) | (brightness << 10);
        } else {
            color = ENTITY_TINT_NORMAL;
        }
        part->blend = color;
        previousPart = partIndex;
        partIndex--;
    } while (previousPart != 0);
    fadeTimer--;
    if (fadeTimer < 0) {
        self->flags &= ~ENTITY_VISIBLE;
        return 1;
    }
    data->riseSpeedData.riseSpeed = (short)fadeTimer;
    return 0;
}

/* 0x800EAD98 */
int SeraFirstForm_TakeDamage(Actor *self, SeraFirstFormData *hit)
{
    int damage;
    int result;
    uint16_t pendingDamage;
    damage = hit->hit.flags & HIT_DAMAGE;
    if ((hit->hit.flags & HIT_FROM_PLAYER) != 0 && damage != 0) {
        result = 1;
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if (damage > 32) {
            hit->ringCount = damage - 32;
            damage = 32;
        }
        if (AddEntityLife(self, -damage) != 0)
            result = -1;
    } else {
        pendingDamage = hit->ringCount;
        if (pendingDamage != 0) {
            result = 1;
            if (pendingDamage > 32) {
                hit->ringCount = pendingDamage - 32;
                damage = 32;
            } else {
                damage = hit->ringCount;
                hit->ringCount = 0;
            }
            if (AddEntityLife(self, -damage) != 0)
                result = -1;
        } else {
            result = 0;
        }
    }
    return result;
}

/* 0x800EC4DC */
void SeraFirstForm_SpawnSparkRingsPeriodically(Actor *self, EventScene *scene)
{
    Model *spawned;
    int cueStep;
    if ((g_frameCounter & 0xf) == 0) {
        spawned = CreateStageModel();
        if (spawned != 0) {
            spawned->flags = 1;
            spawned->type = 0x65;
            spawned->spawnFlags |= SPAWN_LATE_UPDATE;
            spawned->variant = (uint8_t)(scene->cueTime >> 4) & 3;
            spawned->statsRow = 0;
            spawned->position = self->position;
            spawned->spawn.settings.spawnSetting = (char)(scene->cueTime >> 4);
            spawned->spawn.settings.spawnSetting2 = (char)(scene->cueTime >> 4);
            spawned->spawn.settings.spawnSetting3 = (char)(scene->cueTime >> 3);
            spawned->spawn.settings.spawnSetting4 = 32;
        }
        if (260 <= scene->cueTime) {
            spawned = CreateStageModel();
            if (spawned != 0) {
                spawned->flags = 1;
                spawned->type = 0x65;
                spawned->spawnFlags |= SPAWN_LATE_UPDATE;
                spawned->variant = 0;
                spawned->statsRow = 1;
                spawned->position = self->position;
                spawned->spawn.settings.spawnSetting = 30 - (char)(scene->cueTime >> 4);
                cueStep = scene->cueTime >> 4;
                spawned->spawn.settings.spawnSetting3 = 0x3f;
                spawned->spawn.settings.spawnSetting4 = 32;
                spawned->spawn.settings.spawnSetting2 = (char)(cueStep % 3);
            }
        }
    }
}

/* 0x800EA86C */
void SeraFirstForm_FireExplodingShots(Actor *self, SeraFirstFormData *data)
{
    SceneObject *spawned;
    int damageResult;
    switch (self->phase) {
        case 0:
            self->animation = 10;
            self->animationPose = 0;
            self->phase++;
            SeraFirstForm_SpawnScatteredEffects(self);
            break;
        case 1:
            if (self->animationFrame > 24) {
                data->timer = 3;
                data->shotTimerData.shotTimer = 5;
                self->phase++;
                self->subPhase++;
            }
            SeraFirstForm_SpawnScatteredEffects(self);
            break;
        case 2:
            if (--data->timer == 0) {
                data->timer = 3;
                if (--data->shotTimerData.shotTimer == 0) {
                    (self->phase)++;
                }
                spawned = CreateStageObject();
                if (spawned != 0) {
                    spawned->flags = 1;
                    spawned->type = 0x2c;
                    spawned->subtype = 0;
                    spawned->variant = data->shotTimerData.shotTimerLow;
                    spawned->spawn.owner = (EntityBody *)self;
                    spawned->spawnFlags |= 2;
                }
            }
            SeraFirstForm_SpawnScatteredEffects(self);
            break;
        case 3:
            if (*(signed char *)&self->animationStatus == -1) {
                self->animation = 11;
                self->previousAnimation = ANIMATION_NONE;
                self->animationPose = 0;
                PlaySoundAt(0x2c6, &self->position.coordinates);
                self->phase++;
            }
            SeraFirstForm_SpawnScatteredEffects(self);
            break;
        case 4:
            if (*(signed char *)&self->animationStatus == -1) {
                self->animation = 12;
                self->previousAnimation = ANIMATION_NONE;
                self->animationPose = 0;
                self->phase++;
            }
            break;
        case 5:
            if (*(signed char *)&self->animationStatus == -1) {
                if (g_difficulty < 2) {
                    self->step = 0;
                } else {
                    self->step = 2;
                }
                ENTITY_RESET_PHASE(self);
            }
    }
    SeraFirstForm_TurnTowardPlayer(self, data, 128);
    damageResult = SeraFirstForm_TakeDamage(self, data);
    if (damageResult != 0) {
        if (damageResult < 0) {
            ENTITY_START_STATE(self, 2);
            data->hitSpheresData.hitSpheres |= SERA_DRAW_SHADOW;
            return;
        }
    }
    data->hitSpheresData.hitSpheres |= (SERA_DRAW_SHADOW | SERA_HIT_SPHERES_ON);
}

/* 0x800E9D8C */
void SeraFirstForm_TeleportAway(Actor *self, SeraFirstFormData *data)
{
    short floorHeight;
    uint32_t random;
    int spawnY;
    Model *spawnedModel;
    Unit *spawnedUnit;
    int i;
    switch (self->phase) {
        case 0:
            spawnedUnit = CreateStageUnit();
            if (spawnedUnit != 0) {
                spawnedUnit->flags = 1;
                spawnedUnit->type = 0x1a;
                spawnedUnit->spawnFlags |= 6;
                spawnedUnit->variant = 0;
                spawnedUnit->position.x = self->position.components.x.parts.units;
                floorHeight = GetEntityFloorHeight(self);
                spawnedUnit->position.y = floorHeight;
                spawnedUnit->position.z = self->position.components.z.parts.units;
                data->dropY = spawnedUnit->position.y;
            } else {
                data->dropY = self->position.components.x.parts.units;
            }
            SeraFirstForm_StartMotion18(self, data);
            PlaySoundAt(SOUND_SERA_TELEPORT_OUT, &self->position.coordinates);
            self->animation = 13;
            self->animationPose = 0;
            data->riseSpeedData.riseSpeed = 0;
            self->phase++;
            break;
        case 1:
            if (SeraFirstForm_FadeOutParts(self, data) != 0) {
                data->timer = 64;
                self->phase++;
            } else {
                self->position.components.y.value += data->riseSpeedData.riseSpeed * 4096;
                data->riseSpeedData.riseSpeed -= 16;
            }
            break;
        case 2:
            i = 0;
            do {
                spawnedModel = CreateStageModel();
                if (spawnedModel != 0) {
                    spawnedModel->flags = 1;
                    spawnedModel->type = 0x54;
                    spawnedModel->subtype = 0;
                    spawnedModel->spawnFlags |= 6;
                    spawnedModel->variant = 0;
                    spawnedModel->position.components.x.value = self->position.components.x.value;
                    spawnY = data->dropY - 64;
                    random = NEXT_RANDOM_SEED2(g_randomSeed);
                    spawnedModel->position.components.y.value = (uint32_t)(spawnY - (int)(random & 0x7f)) << 16;
                    g_randomSeed = random;
                    spawnedModel->position.components.z.value = self->position.components.z.value;
                }
                i++;
            } while (i < 4);
            self->phase++;
        case 3:
            if (--data->timer == 0) {
                self->step = 1;
                if (data->attacksLeft != 0) {
                    self->phase = 0;
                } else {
                    ENTITY_RESET_PHASE(self);
                }
            }
            break;
    }
    *(short *)&data->hitSpheresData.hitSpheres &= ~(SERA_DRAW_SHADOW | SERA_HIT_SPHERES_ON);
}

/* 0x800E9FDC */
void SeraFirstForm_FireHomingShots(Actor *self, SeraFirstFormData *data)
{
    Model *spawnedModel;
    SceneObject *spawnedObject;
    int value;
    switch (self->phase) {
        case 0:
            if (g_difficulty < 2) {
                data->timer = 2;
            } else if (g_difficulty < 3) {
                data->timer = 3;
            } else {
                data->timer = 4;
            }
            self->animation = 1;
            self->animationPose = 0;
            PlaySoundAt(SOUND_SERA_HOMING_SHOTS_START, &self->position.coordinates);
            self->phase++;
            break;
        case 1:
            if (*(signed char *)&self->animationStatus == -1) {
                data->timer--;
                if (data->timer != -1) {
                    value = 0;
                    do {
                        spawnedModel = CreateStageModel();
                        if (spawnedModel != 0) {
                            spawnedModel->flags = 1;
                            spawnedModel->type = 0x55;
                            spawnedModel->subtype = 0;
                            spawnedModel->variant = (char)value;
                            spawnedModel->spawnFlags |= 6;
                            spawnedModel->spawn.owner = (EntityBody *)self;
                        }
                        value++;
                    } while (value < 2);
                    PlaySoundAt(SOUND_SERA_SHOT_CHARGE, &self->position.coordinates);
                    data->shotTimerData.shotTimer = 32;
                    self->phase++;
                    self->subPhase++;
                } else {
                    self->animation = 3;
                    self->animationPose = 0;
                    self->phase = self->phase + 2;
                }
            }
            break;
        case 2:
            data->shotTimerData.shotTimer--;
            if (data->shotTimerData.shotTimer == 0) {
                value = 0;
                do {
                    spawnedObject = CreateStageObject();
                    if (spawnedObject != 0) {
                        spawnedObject->flags = 1;
                        spawnedObject->type = 0x27;
                        spawnedObject->subtype = 0;
                        spawnedObject->variant = (char)value;
                        spawnedObject->spawnFlags |= 2;
                        spawnedObject->spawn.owner = (EntityBody *)self;
                    }
                    value++;
                } while (value < 5);
                self->animation = 2;
                self->previousAnimation = ANIMATION_NONE;
                self->animationPose = 0;
                PlaySoundAt(SOUND_SERA_HOMING_SHOT_FIRE, &self->position.coordinates);
                self->phase--;
            }
            break;
        case 3:
            if (*(signed char *)&self->animationStatus == -1) {
                if (g_difficulty < 2) {
                    self->step = 0;
                } else {
                    self->step = 2;
                }
                ENTITY_RESET_PHASE(self);
            }
    }
    SeraFirstForm_TurnTowardPlayer(self, data, 64);
    value = SeraFirstForm_TakeDamage(self, data);
    if (value != 0) {
        if (value < 0) {
            ENTITY_START_STATE(self, 2);
            data->hitSpheresData.hitSpheres |= SERA_DRAW_SHADOW;
            return;
        }
    }
    data->hitSpheresData.hitSpheres |= (SERA_DRAW_SHADOW | SERA_HIT_SPHERES_ON);
}

/* 0x800EA29C */
void SeraFirstForm_DashAttack(Actor *self, SeraFirstFormData *data)
{
    Model *spawnedModel;
    SceneObject *spawnedObject;
    int value;
    switch (self->phase) {
        case 0:
            spawnedObject = CreateStageObject();
            if (spawnedObject != 0) {
                spawnedObject->flags = 1;
                spawnedObject->type = 0x2d;
                spawnedObject->subtype = 0;
                spawnedObject->variant = 0;
                spawnedObject->spawn.owner = (EntityBody *)self;
                spawnedObject->spawnFlags |= 2;
            }
            value = 0;
            do {
                spawnedModel = CreateStageModel();
                if (spawnedModel != 0) {
                    spawnedModel->flags = 1;
                    spawnedModel->type = 0x57;
                    spawnedModel->subtype = 0;
                    spawnedModel->variant = 0;
                    spawnedModel->spawn.owner = (EntityBody *)self;
                    spawnedModel->spawnFlags |= 2;
                }
                value++;
            } while (value < 4);
            self->animation = 7;
            self->animationPose = 0;
            PlaySoundAt(0x2ba, &self->position.coordinates);
            PlaySoundAt(0x2c2, &self->position.coordinates);
            self->velocity.y = 96;
            self->phase++;
            self->subPhase++;
            break;
        case 1:
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
            SeraFirstForm_TurnTowardPlayer(self, data, 64);
            if (*(signed char *)&self->animationStatus == -1) {
                PlaySoundAt(SOUND_SERA_DASH, &self->position.coordinates);
                self->velocity.z = -2048;
                self->phase++;
            }
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            value = TestEntityMapCollision((struct EntityBody *)self);
            if (value < 0) {
                MoveEntityWithMapCollision((struct EntityBody *)self);
                self->animation = 6;
                self->animationPose = 0;
                self->velocity.y = -160;
                self->phase++;
                self->subPhase = 0;
            }
            break;
        case 3:
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
            if (*(signed char *)&self->animationStatus == -1) {
                if (g_difficulty < 2) {
                    self->step = 0;
                } else {
                    self->step = 2;
                }
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    value = SeraFirstForm_TakeDamage(self, data);
    if (value != 0) {
        if (value < 0) {
            ENTITY_START_STATE(self, 2);
            data->hitSpheresData.hitSpheres |= SERA_DRAW_SHADOW;
        } else {
            data->hitSpheresData.hitSpheres |= (SERA_DRAW_SHADOW | SERA_HIT_SPHERES_ON);
        }
    } else {
        data->hitSpheresData.hitSpheres |= (SERA_DRAW_SHADOW | SERA_HIT_SPHERES_ON);
    }
}

/* 0x800EA524 */
void SeraFirstForm_SlamWithCirclingOrbs(Actor *self, SeraFirstFormData *data)
{
    int ignoreDamage;
    SceneObject *spawned;
    int i;
    ignoreDamage = 0;
    switch (self->phase) {
        case 0:
            self->animation = 8;
            self->animationPose = 0;
            data->timer = 24;
            self->phase++;
            self->subPhase++;
            break;
        case 1:
            data->timer = (short)(*(uint32_t *)&data->timer) - 1;
            if ((short)(*(uint32_t *)&data->timer) != 0)
                break;
            i = 0;
            do {
                spawned = CreateStageObject();
                if (spawned != 0) {
                    spawned->flags = 1;
                    spawned->type = 0x25;
                    spawned->subtype = 0;
                    spawned->variant = (char)i;
                    spawned->spawnFlags |= 2;
                    spawned->spawn.owner = (EntityBody *)self;
                }
                i++;
            } while (i < 8);
            PlaySoundAt(SOUND_SERA_ORBS_APPEAR, &self->position.coordinates);
            self->phase++;
            break;
        case 2:
            if (*(signed char *)&self->animationStatus != -1)
                break;
            self->velocity.y = -384;
            self->animation = 16;
            self->animationPose = 0;
            PlaySoundAt(SOUND_SERA_SLAM_JUMP, &self->position.coordinates);
            self->phase++;
            break;
        case 3:
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
            if (*(signed char *)&self->animationStatus == -1) {
                self->velocity.y = 1024;
                self->phase++;
            }
            ignoreDamage = 1;
            break;
        case 4:
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
            if (0 < self->position.components.y.value) {
                self->position.components.y.value = 0;
                self->animation = 17;
                self->animationPose = 0;
                SeraFirstForm_StartQuake(self);
                PlaySoundAt(SOUND_SERA_SLAM, &self->position.coordinates);
                self->phase++;
            }
            ignoreDamage = 1;
            break;
        case 5:
            if (*(signed char *)&self->animationStatus == -1) {
                data->timer = 8;
                self->phase++;
            }
            ignoreDamage = 1;
            break;
        case 6:
            data->timer = (short)(*(uint32_t *)&data->timer) - 1;
            if ((short)(*(uint32_t *)&data->timer) == 0) {
                self->velocity.y = -128;
                self->animation = 18;
                self->animationPose = 0;
                self->phase++;
            }
            ignoreDamage = 1;
            break;
        case 7:
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
            if (self->position.components.y.value < -0x600000) {
                self->position.components.y.value = -0x600000;
                self->phase++;
            }
            break;
        case 8:
            if (*(signed char *)&self->animationStatus == -1) {
                if (g_difficulty < 2) {
                    self->step = 0;
                } else {
                    self->step = 2;
                }
                data->attacksLeft--;
                if (data->attacksLeft != 0) {
                    self->phase = 0;
                } else {
                    ENTITY_RESET_PHASE(self);
                }
            }
    }
    SeraFirstForm_TurnTowardPlayer(self, data, 64);
    if (!ignoreDamage) {
        i = SeraFirstForm_TakeDamage((struct Actor *)self, data);
        if (i != 0) {
            if (i < 0) {
                ENTITY_START_STATE(self, 2);
                data->hitSpheresData.hitSpheres |= SERA_DRAW_SHADOW;
                return;
            }
        }
    }
    data->hitSpheresData.hitSpheres |= (SERA_DRAW_SHADOW | SERA_HIT_SPHERES_ON);
}

/* 0x800E99D4 */
void SeraFirstForm_TeleportInAndChooseAttack(Actor *self, SeraFirstFormData *data)
{
    Player *player = &g_player;
    Unit *spawned;
    uint32_t distance;

    switch (self->phase) {
        case 0:
            if (data->attacksLeft != 0) {
                NEXT_RANDOM2();
                self->position.components.x.value = ((g_randomSeed & 0x3ff) - 512) << 16;
                NEXT_RANDOM2();
                self->position.components.z.value = ((g_randomSeed & 0x3ff) - 512) << 16;
            } else {
                NEXT_RANDOM2();
                self->position.components.x.value = ((g_randomSeed & 0x7ff) - 1024) << 16;
                NEXT_RANDOM2();
                self->position.components.z.value = ((g_randomSeed & 0x7ff) - 1024) << 16;
            }
            spawned = CreateStageUnit();
            if (spawned != 0) {
                spawned->flags = 1;
                spawned->spawnFlags |= 6;
                spawned->type = 0x1a;
                spawned->variant = 0;
                spawned->position.x = self->position.components.x.parts.units;
                spawned->position.y = GetEntityFloorHeight(self);
                spawned->position.z = self->position.components.z.parts.units;
            }
            PlaySoundAt(SOUND_SERA_TELEPORT_IN, &self->position.coordinates);
            data->timer = 16;
            self->phase++;
            break;
        case 1:
            if (--data->timer != 0) {
                break;
            }
            SeraFirstForm_StartMotion18(self, data);
            self->animation = 14;
            self->animationPose = 0;
            self->position.components.y.value = -0x18c0000;
            self->rotation.heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            data->riseSpeedData.riseSpeed = 384;
            self->phase++;
        case 2:
            if (SeraFirstForm_FadeInParts(self, data) != 0) {
                if (data->attacksLeft != 0) {
                    self->step = 5;
                    self->phase = 0;
                } else if (self->life < (*(short *)&self->maxLife * (3 - (signed char)data->lifeStage)) >> 2) {
                    SeraFirstForm_SpawnFogFader(self);
                    PlaySoundAt(0x2c5, &self->position.coordinates);
                    PlaySoundAt(0x2bf, &self->position.coordinates);
                    self->step = 5;
                    if (g_difficulty < 2) {
                        data->attacksLeft = 1;
                    } else {
                        if (g_difficulty < 3) {
                            data->attacksLeft = 2;
                        } else {
                            data->attacksLeft = 3;
                        }
                    }
                    data->lifeStage++;
                    ENTITY_RESET_PHASE(self);
                } else {
                    NEXT_RANDOM2();
                    if (g_randomSeed & 3) {
                        distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
                        NEXT_RANDOM2();
                        if (distance < (g_randomSeed & 0x3ff) + 1024) {
                            self->step = 6;
                        } else {
                            self->step = 4;
                        }
                    } else {
                        self->step = 3;
                    }
                    ENTITY_RESET_PHASE(self);
                }
                data->ringCount = 0;
            } else {
                self->position.components.y.value += data->riseSpeedData.riseSpeed * 4096;
                data->riseSpeedData.riseSpeed -= 16;
            }
            break;
    }
    *(short *)&data->hitSpheresData.hitSpheres &= ~(SERA_DRAW_SHADOW | SERA_HIT_SPHERES_ON);
}

/* 0x800EBDA0 */
void SeraFirstForm_BeginSequenceMotion(Actor *self, SeraFirstFormData *data)
{
    self->flags |= ENTITY_VISIBLE;
    data->riseSpeedData.riseSpeed = 48;
    SetPrimaryMotionModeBits(self, 1, 1);
}

/* 0x800EAAB8 */
void SeraFirstForm_StartMotion18(Actor *self, SeraFirstFormData *data)
{
    self->flags |= ENTITY_VISIBLE;
    data->timer = 24;
    SetPrimaryMotionModeBits(self, 1, 1);
}

/* 0x800EAE70 */
void SeraFirstForm_SpawnFogFader(Actor *self)
{
    SmallEntity *spawned;
    spawned = CreateSmallEntity();
    if (spawned != 0) {
        spawned->flags = 1;
        spawned->type = 0x26;
        spawned->spawnFlags |= 2;
        spawned->variant = 0;
        spawned->spawn.owner = (EntityBody *)self;
    }
}

/* 0x800EACCC */
void SeraFirstForm_TurnTowardPlayer(Actor *self, SeraFirstFormData *data, int maxTurn)
{
    int turn;
    uint32_t heading;
    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    /* ABS evaluates its argument twice, so the turn is read twice. */
    if (maxTurn > ABS(turn = ShortestAngleDelta12(heading, self->rotation.heading))) {
        self->rotation.heading = (short)heading;
        return;
    }
    if (0 < turn) {
        self->rotation.heading -= (short)maxTurn;
        return;
    }
    self->rotation.heading += (short)maxTurn;
}

/* 0x800EBEC4 */
/* Each light trail spawn gives its cue time as a signed byte. */
void SeraFirstForm_SpawnTimedSeraLightTrail(Actor *self, EventScene *scene)
{
    SeraFirstFormData *data;
    Model *spawned;
    data = (SeraFirstFormData *)&self->data;
    if (scene->cueTime == (signed char)SERA_LIGHT_TRAIL_SPAWN(data->lightTrailStep).time * 10) {
        spawned = CreateStageModel();
        if (spawned != 0) {
            spawned->flags = 1;
            spawned->type = 0x5f;
            spawned->spawnFlags |= SPAWN_LATE_UPDATE;
            spawned->spawn.settings.spawnSetting = self->index;
            spawned->spawn.settings.spawnSetting2 = SERA_LIGHT_TRAIL_SPAWN(data->lightTrailStep).setting2;
            spawned->spawn.settings.spawnSetting3 = SERA_LIGHT_TRAIL_SPAWN(data->lightTrailStep).setting3;
            spawned->spawn.settings.spawnSetting4 = SERA_LIGHT_TRAIL_SPAWN(data->lightTrailStep).setting4;
        }
        data->lightTrailStep += 4;
    }
}

/* 0x800EB0C0 */
void UpdateSeraFirstForm_Variant1(Actor *self)
{
    uint16_t floorHeight;
    ShortVector shadowPosition;

    SeraSceneData *data = (SeraSceneData *)&self->data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_seraFirstFormCutsceneActors[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (((self->velocity.x != 0) || (self->velocity.y != 0)) || (self->velocity.z != 0)) {
            MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, (int)self->velocity.z);
        }
        if ((data->flags & 4) != 0) {
            floorHeight = GetEntityFloorHeight((EntityBody *)self);
            self->position.components.y.parts.units = floorHeight;
        }
        AdvanceFaceAnimation(self, &data->face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, data->animationFrame);
        } else {
            if ((data->flags & 9) != 0) {
                ProcessPrimaryAnimationFrame(self);
                UpdateAnimationRootTransform(self);
            } else {
                StepPrimaryAnimation(self);
            }
        }
        if ((data->flags & 2) != 0) {
            shadowPosition.x =
                self->position.components.x.parts.units + (short)(signed char)data->startYData.shadow.xOffset;
            shadowPosition.y =
                self->position.components.y.parts.units + (short)(signed char)data->startYData.shadow.yOffset;
            shadowPosition.z =
                self->position.components.z.parts.units + (short)(signed char)data->startYData.shadow.zOffset;
            AddShadowAt((struct EntityBody *)self, &shadowPosition.x, data->shadowWidth, data->shadowDepth,
                        (short)(signed char)data->startYData.shadow.shadowSize);
        }
    }
}

/* 0x800E9408 */
void UpdateSeraFirstForm(Actor *self)
{
    SeraFirstFormData *data = (SeraFirstFormData *)&self->data;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_seraFirstFormStates[self->state](self, data);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, (signed char)self->animationPose);
        } else {
            StepPrimaryAnimation(self);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0 && (data->hitSpheresData.hitSpheres & SERA_DRAW_SHADOW) != 0) {
        AddShadow((struct EntityBody *)self, 192, 256, 0);
    }
}

/* 0x800EB7A0 */
void UpdateSeraFirstForm_Variant2(Actor *self)
{
    uint16_t floorHeight;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    uint8_t *data = self->data.bytes;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_seraFirstFormVariant2Scenes[(uint32_t)self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        self->velocity.x += self->acceleration.x;
        self->velocity.z += self->acceleration.z;
        if ((self->velocity.x != 0) || (self->velocity.z != 0)) {
            MoveEntityLocal((struct EntityBody *)self, self->velocity.x, 0, self->velocity.z);
        }
        if ((*(uint8_t *)&((SeraFirstFormData *)data)->attacksLeft & 4) != 0) {
            floorHeight = GetEntityFloorHeight((EntityBody *)self);
            self->position.components.y.parts.units = floorHeight;
        }
        AdvanceFaceAnimation(self, (struct FaceMotion *)data);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, *(uint8_t *)&((SeraFirstFormData *)data)->lifeStage);
            return;
        }
        if ((*(uint8_t *)&((SeraFirstFormData *)data)->attacksLeft & 9) != 0) {
            ProcessPrimaryAnimationFrame(self);
            UpdateAnimationRootTransform(self);
            return;
        }
        StepPrimaryAnimation(self);
    }
}

CollisionShape g_seraFirstFormCollisionShape = { -64, 64, -176, -128, -64, 64 };

/* 0x800FB09C */
ActorSceneFunc g_seraFirstFormCutsceneActors[1] = { SeraFirstForm_ActInCutscene };

CollisionShape g_seraFirstFormSceneCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800FB12C */
ActorSceneFunc g_seraFirstFormVariant2Scenes[1] = { SeraFirstForm_RunScene };

/* 0x800FB130 */
CollisionShape g_seraFirstFormRunSceneCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800FB0AC */
FaceStep g_seraFirstFormEyeAnimation0[2] = {
    { 3, 3, 0, 0 },
    { 2, 1, 1, 0 },
};

/* 0x800FB0B4 */
FaceStep g_seraFirstFormEyeAnimation1[4] = {
    { 2, 3, 0, 0 },
    { 3, 3, 0, 0 },
    { 5, 3, 0, 0 },
    { 4, 1, 1, 0 },
};

/* 0x800FB0C4 */
FaceStep g_seraFirstFormEyeAnimation2[2] = {
    { 5, 3, 0, 0 },
    { 3, 1, 1, 0 },
};

/* 0x800FB0CC */
FaceStep g_seraFirstFormEyeAnimation3[2] = {
    { 5, 3, 0, 0 },
    { 4, 1, 1, 0 },
};

/* 0x800FB0D4 */
FaceStep g_seraFirstFormEyeAnimation4[4] = {
    { 5, 3, 0, 0 },
    { 3, 3, 0, 0 },
    { 2, 3, 0, 0 },
    { 1, 1, 1, 0 },
};

/* 0x800FB0E4 */
FaceStep g_seraFirstFormEyeAnimation5[3] = {
    { 0, 3, 0, 0 },
    { 2, 3, 0, 0 },
    { 1, 1, 1, 0 },
};

/* 0x800FB108 */
FaceStep g_seraFirstFormMouthAnimation0[8] = {
    { 6, 4, 0, 0 }, { 4, 4, 0, 0 }, { 5, 4, 0, 0 }, { 4, 4, 0, 0 },
    { 6, 4, 0, 0 }, { 5, 4, 0, 0 }, { 6, 4, 0, 0 }, { 4, 4, 2, 0 },
};

/* 0x800FB13C */
FaceStep g_seraFirstFormRunSceneEyeAnimation0[1] = {
    { 7, 4, 1, 0 },
};

/* 0x800FB140 */
FaceStep g_seraFirstFormRunSceneEyeAnimation1[3] = {
    { 9, 4, 0, 0 },
    { 8, 4, 0, 0 },
    { 7, 4, 1, 0 },
};

/* 0x800FB154 */
FaceStep g_seraFirstFormRunSceneMouthAnimation0[1] = {
    { 9, 4, 1, 0 },
};

/* 0x800FB158 */
FaceStep g_seraFirstFormRunSceneMouthAnimation1[8] = {
    { 7, 4, 0, 0 }, { 8, 4, 0, 0 }, { 7, 4, 0, 0 }, { 9, 4, 0, 0 },
    { 8, 4, 0, 0 }, { 9, 4, 0, 0 }, { 7, 4, 0, 0 }, { 9, 4, 2, 0 },
};

/* Each spark spawn is four halfwords; the step moves four at a time. */
enum {
    SPARK_SPAWN_TIME,
    SPARK_SPAWN_PART,
    SPARK_SPAWN_VALUE,
    SPARK_SPAWN_VALUE2,
};

extern int16_t g_seraFirstFormSparkSpawns[];

/* 0x800EC3AC */
void SeraFirstForm_SpawnTimedSpark(Actor *self, EventScene *scene)
{
    SeraFirstFormData *data;
    Model *spawned;
    ShortVector origin;
    ShortVector spawnPoint;

    data = (SeraFirstFormData *)&self->data;
    if (scene->cueTime == g_seraFirstFormSparkSpawns[data->sparkStep + SPARK_SPAWN_TIME]) {
        origin.x = 0;
        origin.y = 0;
        origin.z = 0;
        TransformPointByModelPart(self, g_seraFirstFormSparkSpawns[data->sparkStep + SPARK_SPAWN_PART], &origin,
                                  &spawnPoint);
        spawned = CreateStageModel();
        if (spawned != 0) {
            spawned->flags = 1;
            spawned->type = 0x63;
            spawned->variant = 2;
            spawned->spawnFlags |= SPAWN_LATE_UPDATE;
            spawned->position.components.x.value = spawnPoint.x << 16;
            spawned->position.components.y.value = spawnPoint.y << 16;
            spawned->position.components.z.value = spawnPoint.z << 16;
            spawned->spawn.values.spawnValue = g_seraFirstFormSparkSpawns[data->sparkStep + SPARK_SPAWN_VALUE];
            spawned->spawn.values.spawnValue2 = g_seraFirstFormSparkSpawns[data->sparkStep + SPARK_SPAWN_VALUE2];
        }
        data->sparkStep += 4;
    }
}

/* 0x800EC16C */
void SeraFirstForm_SpawnSmallEntityRing(Actor *self, EventScene *scene)
{
    int16_t ringCounter;
    int angle;
    SeraFirstFormData *data = (SeraFirstFormData *)&self->data;
    SmallEntity *spawned;

    if (scene->cueTime > 50) {
        data->ringCount++;
        ringCounter = data->ringCount;
        if ((ringCounter & ~0x1c) == 0) {
            angle = ((ringCounter >> 2) * ANGLE_45 + 128) & ANGLE_MASK;
            spawned = CreateSmallEntity();
            if (spawned != 0) {
                spawned->flags = 1;
                spawned->type = 0xf;
                spawned->variant = 3;
                spawned->spawnFlags |= SPAWN_LATE_UPDATE;
                spawned->position.x =
                    ((rcossin_tbl + 1)[angle * 2] * 0xc0 >> 12) + self->position.coordinates.x.parts.units;
                spawned->position.y = -1024;
                spawned->position.z = (rcossin_tbl[angle * 2] * 0xc0 >> 12) + self->position.coordinates.z.parts.units;
                spawned->extra.ownerIndex = self->index;
                *(uint16_t *)&spawned->spawn.values.spawnValue = 1024;
                spawned->spawn.settings.spawnSetting3 = 64 - (NEXT_RANDOM2() & 7);
                spawned->spawn.settings.spawnSetting4 = 26 - (NEXT_RANDOM2() & 7);
                spawned->step = NEXT_RANDOM2() & 0x3f;
                if (NEXT_RANDOM2() & 1) {
                    spawned->phase = (NEXT_RANDOM2() & 3) + 8;
                } else {
                    spawned->phase = -8 - (NEXT_RANDOM2() & 3);
                }
                spawned->subPhase = -56 - (short)data->ringCount;
            }
            StartCameraShake(CAMERA_SHAKE_FORCE, 256, 128);
            StartVibration(0x201, 0x205a0);
        }
    }
}

/* 0x800EAF78 */
void SeraFirstForm_SpawnScatteredEffects(Actor *self)
{
    Unit *spawned;
    int i;
    uint32_t randomX, randomY, randomZ;
    for (i = 0; i < 4; i++) {
        spawned = CreateStageUnit();
        if (spawned != 0) {
            spawned->flags = 1;
            spawned->type = 0x1d;
            spawned->variant = 0;
            spawned->spawnFlags |= 6;
            randomX = NEXT_RANDOM2();
            spawned->position.x =
                ((short)*(rcossin_tbl + (randomX & 0xfff) * 2 + 1) >> 5) + self->position.components.x.parts.units;
            randomY = NEXT_RANDOM2();
            spawned->position.y = self->position.components.y.parts.units - ((uint16_t)randomY & 0x7f);
            randomZ = NEXT_RANDOM2();
            spawned->position.z =
                ((short)rcossin_tbl[(randomZ & 0xfff) * 2] >> 5) + self->position.components.z.parts.units;
        }
    }
}

/* 0x800EBFB8 */
void SeraFirstForm_SpawnRandomUnit(Actor *self, uintptr_t scene)
{
    uint32_t r;
    short spot;
    Unit *spawned;
    NEXT_RANDOM2();
    if ((g_randomSeed & 3) == 0) {
        if (((EventScene *)scene)->cueTime < 550) {
            NEXT_RANDOM2();
            spot = (g_randomSeed >> 4 & 7) * 3;
            NEXT_RANDOM2();
            r = (g_randomSeed >> 8 & 0x1f) | 0x20;
        } else {
            NEXT_RANDOM2();
            spot = (g_randomSeed >> 4 & 7) * 3 + 24;
            NEXT_RANDOM2();
            r = (g_randomSeed >> 8 & 0x1f) + 0x10;
        }
        spawned = CreateStageUnit();
        if (spawned != 0) {
            PlaySoundPanned(0x2c8, 0, 123);
            spawned->flags = 1;
            spawned->type = 0x22;
            spawned->spawnFlags |= SPAWN_LATE_UPDATE;
            spawned->spawn.settings.spawnSetting = (uint8_t)spot;
            spawned->spawn.settings.spawnSetting2 = 0;
            spawned->spawn.settings.spawnSetting3 = (uint8_t)r;
            spawned->spawn.settings.spawnSetting4 = 0;
            spawned->position.x = g_seraRandomUnitSpots[spot];
            spawned->position.y = g_seraRandomUnitSpots[spot + 1];
            spawned->position.z = g_seraRandomUnitSpots[spot + 2];
            spawned->extra.ownerIndex = self->index;
        }
    }
}

/* 0x800EAAF4 */
uint32_t SeraFirstForm_FadeInParts(Actor *self, SeraFirstFormData *data)
{
    int partDelay;
    PartPosition *part;
    signed char *nextDelay;
    uint32_t partIndex;
    uint32_t brightness;
    int fadeTimer;
    fadeTimer = (int)data->timer;
    nextDelay = (signed char *)(&g_seraFirstFormPartFadeDelays);
    self->tint = 0;
    partIndex = 10;
    do {
        partDelay = *nextDelay;
        nextDelay++;
        part = GetModelPartPosition(self, 10 - partIndex);
        if (fadeTimer <= partDelay) {
            brightness = partDelay - fadeTimer;
            if (16 < (int)brightness) {
                brightness = 16;
            }
            part->blend = (brightness | (brightness << 5)) | (brightness << 10);
        } else {
            part->blend = 0;
        }
    } while (partIndex-- > 0);
    fadeTimer--;
    if (fadeTimer < 0) {
        SetPrimaryMotionModeBits(self, 0, 1);
        return 1;
    }
    data->timer = (short)fadeTimer;
    return 0;
}

/* 0x800E9608 */
void SeraFirstForm_Fight(Actor *self, SeraFirstFormData *data)
{
    EntityStats *stats;
    uint32_t hitKind;
    PartPosition *spherePosition;
    PaddedShortVector partPoint;
    data->hitSpheresData.hitSpheres = 0;
    g_seraFirstFormFightSteps[self->step](self, data);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        data->hit.flags = 0;
        if ((data->hitSpheresData.hitSpheres & SERA_HIT_SPHERES_ON) != 0) {
            hitKind = HIT_TOUCH;
            if (self->life >= 0) {
                hitKind = HIT_BODY;
            }
            stats = g_entityStats[self->type];
            spherePosition = GetModelPartPosition(self, 0);
            AddHitSphere(&spherePosition->x, &data->hit,
                         (uint32_t)self->index << 24 | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x18,
                         hitKind | stats->contactDamage);
            partPoint.x = 0;
            partPoint.y = 104;
            partPoint.z = 0;
            TransformPointByModelPart(self, 8, &partPoint, spherePosition);
            AddHitSphere(&spherePosition->x, &data->hit,
                         (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9 |
                             0x18,
                         hitKind | stats->contactDamage);
            partPoint.x = 104;
            partPoint.y = 192;
            partPoint.z = 0;
            TransformPointByModelPart(self, 9, &partPoint, spherePosition);
            AddHitSphere(&spherePosition->x, &data->hit,
                         (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9 |
                             0xc,
                         hitKind | stats->contactDamage);
            partPoint.x = -104;
            partPoint.y = 192;
            partPoint.z = 0;
            TransformPointByModelPart(self, 10, &partPoint, spherePosition);
            AddHitSphere(&spherePosition->x, &data->hit,
                         (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9 |
                             0xc,
                         hitKind | stats->contactDamage);
        }
    }
}
