#include "frame_counter.h"
#include "gemeinschaft_train_scenes.h"
#include "message_ids.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "gemeinschaft_janfoden.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "servbot_mole.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "player_struct.h"
#include "machine_functions.h"
#include "random.h"
#include "math_macros.h"
#include "angles.h"
#include "pose.h"
#include "entity_model_parts.h"
#include "player.h"
#include "models_misc.h"
#include "actor_animation_status.h"
#include "save_state_views.h"
#include "birdbot_model_parts.h"
#include "character_functions.h"
#include "drill_bon.h"
#include "scene_entity_functions.h"
#include "birdbot_actions.h"
#include "birdbot_update_states.h"
#include "reaverbot_functions.h"
#include "sound_names.h"
#include "audio_functions.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "life_and_energy.h"
#include "model_part_transform_views.h"
void Gemeinschaft_CalincaTundra_SpawnServbot();


/* 0x800EF184 */
void Gemeinschaft_CalincaTundra_SpawnGlydeCar(Actor *self)
{
    GemeinschaftData *data = GEMEINSCHAFT_DATA(self);
    EntityPosition savedPosition;
    EntityPosition *position;
    Actor *glydeCar;
    glydeCar = CreateActor();
    if (glydeCar != 0) {
        glydeCar->spawnFlags |= 2;
        glydeCar->flags = 1;
        position = &self->position.coordinates;
        glydeCar->type = 0x7b;
        glydeCar->subtype = 0;
        glydeCar->variant = 0;
        glydeCar->statsRow = 0;
        glydeCar->rotation.roll = 0;
        glydeCar->rotation.pitch = 0;
        glydeCar->rotation.heading = self->rotation.heading;
        savedPosition = *position;
        MoveEntityLocal((struct EntityBody *)self, 0, 0, 26880);
        glydeCar->position.components.x.value = self->position.components.x.value;
        glydeCar->position.components.y.value = self->position.components.y.value;
        glydeCar->position.components.z.value = self->position.components.z.value;
        *position = savedPosition;
        data->carrier = (uint8_t *)glydeCar;
    }
    self->step = 1;
}

/* 0x800EF4D4 */
void Gemeinschaft_CalincaTundra_AdvanceAndSendServbots(Actor *self)
{
    signed char i;
    GemeinschaftData *data = GEMEINSCHAFT_DATA(self);
    short activeCount;
    uint32_t liveActors;
    activeCount = 0;
    if (GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates) < 2048 &&
        (short)(data->statusData.status & GEMEINSCHAFT_PLAYER_NEAR_SOUND_PLAYED) == 0) {
        PlaySoundPanned(0x27c, 0, 0);
        data->statusData.status |= GEMEINSCHAFT_PLAYER_NEAR_SOUND_PLAYED;
    }
    if (IsGameFlagSet(0x582) == 0 && (g_frameCounter & 0x3f) == 0) {
        i = 0;
        liveActors = g_actorLiveMask >> 16;
        do {
            if ((liveActors & 1 << i) != 0)
                activeCount++;
            i++;
        } while (i < 16);
        if (activeCount < 3)
            Gemeinschaft_CalincaTundra_SpawnServbot(self, 0);
    }
    if (self->velocity.z > -640)
        self->velocity.z -= self->acceleration.z;
    else
        self->velocity.z = -640;
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
}

/* 0x800EF274 */
void Gemeinschaft_CalincaTundra_PushGlydeCarAhead(Actor *self)
{
    GemeinschaftData *data = GEMEINSCHAFT_DATA(self);
    EntityPosition savedPosition;
    if (self->velocity.z > -640) {
        self->velocity.z -= self->acceleration.z;
    } else {
        self->velocity.z = -640;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    savedPosition = self->position.coordinates;
    MoveEntityLocal((struct EntityBody *)self, 0, 0, 26880);
    ((Actor *)data->carrier)->position.coordinates = self->position.coordinates;
    self->position.coordinates = savedPosition;
}

/* 0x800EACA8 */
void Gemeinschaft_TrainScenes_Init(Actor *self, void *data, EventScene *scene)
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
    self->collisionShape = &g_gemeinschaftTrainScenesCollisionShape;
    self->previousAnimation = 0xff;
    ENTITY_START_STATE(self, 1);
    Gemeinschaft_TrainScenes_RunAction(self, data, scene);
}

/* 0x800EF338 */
void Gemeinschaft_CalincaTundra_AdvanceAndLaunchFromHatch(Actor *self)
{
    GemeinschaftData *data = GEMEINSCHAFT_DATA(self);
    uint8_t found;
    signed char i;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    found = 0;
    if ((signed char)data->waitTimer == 0) {
        if ((data->statusData.status & GEMEINSCHAFT_HATCH_SOUND_PLAYED) != 0) {
            if ((data->statusData.status & GEMEINSCHAFT_HATCH_SECOND_SOUND_PLAYED) == 0) {
                PlaySoundPanned(0x291, 0, 0);
                data->statusData.status |= GEMEINSCHAFT_HATCH_SECOND_SOUND_PLAYED;
            }
        } else {
            PlaySoundPanned(0x290, 0, 0);
            data->waitTimer = 40;
            data->statusData.status |= GEMEINSCHAFT_HATCH_SOUND_PLAYED;
        }
    } else {
        data->waitTimer--;
    }
    i = 0;
    do {
        if ((signed char)g_models[i].flags != 0 && g_models[i].type == 0x24) {
            found = 1;
            i = 64;
        }
        i++;
    } while (i < 64);
    if (data->timer == 0) {
        if (!found) {
            data->statusData.status |= GEMEINSCHAFT_SPAWN_REQUESTED;
        }
    } else {
        data->timer--;
    }
    if (self->velocity.z > -640) {
        self->velocity.z -= self->acceleration.z;
    } else {
        self->velocity.z = -640;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
}

extern void (*g_gemeinschaftCalincaTundraSteps[])(Actor *self);

/* 0x800EF128 */
void Gemeinschaft_CalincaTundra_RunStep(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    int isGameFlagSet;

    isGameFlagSet = IsGameFlagSet(0x585);
    if (isGameFlagSet != 0) {
        Gemeinschaft_CalincaTundra_TakeHit(self);
    }
    g_gemeinschaftCalincaTundraSteps[self->step](self);
}

/* 0x800F56EC */
void ServbotMole_ChargeAtPlayer(Actor *self)
{
    EntityPosition target;
    switch (self->phase) {
        case 0: {
            EntityPosition *position = &self->position.coordinates;
            PlaySoundAt(SOUND_SERVBOT_MOLE_LUNGE, position);
            PlaySoundAt(g_servbotMoleVoices[NEXT_RANDOM2() & 3] + 0x2ff, position);
            self->turnSpeed = 48;
            self->velocity.z = 0;
            self->acceleration.x = 0;
            self->acceleration.z = -20;
            if ((self->engineFlags & ENGINE_OUT_OF_VIEW) != 0) {
                NEXT_RANDOM2();
                target.x.value = g_player.position.components.x.value + ((g_randomSeed & 0x1ff) - 256) * 0x10000;
                target.y.value = g_player.position.components.y.value;
                target.z.value = g_player.position.components.z.value + ((g_randomSeed >> 9 & 0x1ff) - 256) * 0x10000;
            } else {
                target.x.value = g_player.position.components.x.value;
                target.y.value = g_player.position.components.y.value;
                target.z.value = g_player.position.components.z.value;
            }
            self->rotation.heading = GetHeadingTo(&target, &self->position.coordinates);
            self->phase++;
        }
        case 1:
            self->velocity.z += self->acceleration.z;
            if (self->velocity.z != 0 && self->velocity.z > -512) {
                self->velocity.z = -512;
            }
            MoveEntityByRotation((struct EntityBody *)self, 0, 0, self->velocity.z);
            if (ABS(ShortestAngleDelta12(self->rotation.heading, g_servbotMoleData->headingToPlayer)) > 1024) {
                if (--g_servbotMoleData->timer == 0) {
                    self->acceleration.z = 52;
                    self->phase++;
                }
            } else {
                g_servbotMoleData->timer = 15;
            }
            break;
        case 2:
            self->velocity.z += self->acceleration.z;
            if (self->velocity.z != 0) {
                if (self->velocity.z < 0) {
                    self->velocity.z = 0;
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                }
            }
            MoveEntityByRotation((struct EntityBody *)self, 0, 0, self->velocity.z);
            break;
    }
    if (ServbotMole_StickToFloor(self, 2) == 2) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        ReflectAnglesOnCollision(&self->rotation, self->mapCollision);
        self->rotation.heading += ANGLE_180;
        self->step = 8;
        ENTITY_RESET_PHASE(self);
        if ((g_servbotMoleData->statusData.status & 4) == 0 && AddEntityLife(self, -24) != 0) {
            g_servbotMoleData->statusData.status |= 3;
            self->step = 9;
            ENTITY_RESET_PHASE(self);
        }
    } else if ((g_servbotMoleData->hit.flags & HIT_TOUCH) != 0) {
        g_servbotMoleData->statusData.status |= 3;
        self->step = 9;
        ENTITY_RESET_PHASE(self);
    }
    SpawnAnimatedSpriteAtRandomGroundSpot(self);
}

/* 0x800EE650 */
void UpdateGemeinschaft_CalincaTundra(Actor *self)
{
    EntityStats *stats;
    GemeinschaftData *data = GEMEINSCHAFT_DATA(self);
    GemeinschaftParts *parts;
    Actor *secondActor;
    signed char i;
    PaddedShortVector point;
    PaddedShortVector center;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];

    stats = g_entityStats[self->type];
    secondActor = g_secondStageEntity.actor;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if (IsGameFlagSet(FLAG_CALINCA_TRAIN_DESTROYED)) {
        if (GetDistanceXZ(&self->position.coordinates, &secondActor->position.coordinates) > 10240) {
            self->state = 2;
            ((SmallEntity *)data->carrier)->state = 2;
        }
    }
    g_gemeinschaftCalincaTundraStates[self->state](self);
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, self->animation, 0);
    }
    g_poseParts[1].heading += data->headTurn;
    UpdateAnimationRootTransform(self);
    parts = data->parts;
    for (i = 0; i < 10; i++) {
        parts->hits[i].x = self->previousPosition.x.parts.units;
        parts->hits[i].z = self->previousPosition.z.parts.units;
        parts->hits[i].flags = 0;
    }
    QueueCollisionProbe(self, 1, 0, 0);
    if ((data->statusData.status & GEMEINSCHAFT_AIMING) != 0) {
        Gemeinschaft_CalincaTundra_AimAtPlayer(self);
    }
    if ((data->statusData.status & GEMEINSCHAFT_SPAWN_REQUESTED) != 0) {
        data->statusData.status &= ~GEMEINSCHAFT_SPAWN_REQUESTED;
        Gemeinschaft_SpawnModelIfFewActors(self);
    }
    if (IsGameFlagSet(FLAG_STAGE53_SCENE_61_SEEN)) {
        Gemeinschaft_CalincaTundra_UpdateDamagePhase(self);
    }
    if (IsGameFlagSet(FLAG_STAGE53_SCENE_61_SEEN)) {
        if ((data->statusData.status & GEMEINSCHAFT_BELOW_TWO_THIRDS_LIFE) == 0) {
            point.x = 81;
            point.y = -610;
            point.z = 1024;
            TransformPointByModelPart(self, 0, &point.x, &center.x);
            AddHitSphere(&center.x, &parts->hits[0],
                         ((uint32_t)parts->hitOwners[0]->index << 24) |
                             (((stats->hitStrength << 9) | HIT_CLASS_ENEMY) & 0x00ffffffu) | 0x1a,
                         stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_BODY));
            point.x = -104;
            point.y = -610;
            point.z = 1024;
            TransformPointByModelPart(self, 0, &point.x, &center.x);
            AddHitSphere(&center.x, &parts->hits[1],
                         ((uint32_t)parts->hitOwners[1]->index << 24) |
                             (((stats->hitStrength << 9) | HIT_CLASS_ENEMY) & 0x00ffffffu) | 0x1a,
                         stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_BODY));
        } else if (self->animation != 0) {
            point.x = 0;
            point.y = 0;
            point.z = 0;
            TransformPointByModelPart(self, 4, &point.x, &center.x);
            AddHitSphere(&center.x, &parts->hits[0],
                         ((uint32_t)parts->hitOwners[0]->index << 24) |
                             (((stats->hitStrength << 9) | HIT_CLASS_ENEMY) & 0x00ffffffu) | 0x1a,
                         stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_BODY));
        }
        if ((data->statusData.status & GEMEINSCHAFT_BELOW_THIRD_LIFE) == 0) {
            point.x = 0;
            point.y = -186;
            point.z = 0;
            TransformPointByModelPart(self, 1, &point.x, &center.x);
            AddHitSphere(&center.x, &parts->hits[2],
                         ((uint32_t)self->index << 24) | (((stats->hitStrength << 9) | HIT_CLASS_ENEMY) & 0x00ffffffu) |
                             0x28,
                         stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_BODY));
            point.x = 204;
            point.y = -340;
            point.z = -205;
            TransformPointByModelPart(self, 0, &point.x, &center.x);
            AddHitSphere(&center.x, &parts->hits[4],
                         ((uint32_t)self->index << 24) | (((stats->hitStrength << 9) | 0x480000) & 0x00ffffffu) | 0x1c,
                         stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_BODY));
            point.x = 204;
            point.y = -340;
            point.z = 8;
            TransformPointByModelPart(self, 0, &point.x, &center.x);
            AddHitSphere(&center.x, &parts->hits[5],
                         ((uint32_t)self->index << 24) | (((stats->hitStrength << 9) | 0x480000) & 0x00ffffffu) | 0x1c,
                         stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_BODY));
            point.x = 204;
            point.y = -340;
            point.z = 220;
            TransformPointByModelPart(self, 0, &point.x, &center.x);
            AddHitSphere(&center.x, &parts->hits[6],
                         ((uint32_t)self->index << 24) | (((stats->hitStrength << 9) | 0x480000) & 0x00ffffffu) | 0x1c,
                         stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_BODY));
            point.x = 204;
            point.y = -495;
            point.z = -205;
            TransformPointByModelPart(self, 0, &point.x, &center.x);
            AddHitSphere(&center.x, &parts->hits[7],
                         ((uint32_t)self->index << 24) | (((stats->hitStrength << 9) | 0x480000) & 0x00ffffffu) | 0x1c,
                         stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_BODY));
            point.x = 204;
            point.y = -495;
            point.z = 8;
            TransformPointByModelPart(self, 0, &point.x, &center.x);
            AddHitSphere(&center.x, &parts->hits[8],
                         ((uint32_t)self->index << 24) | (((stats->hitStrength << 9) | 0x480000) & 0x00ffffffu) | 0x1c,
                         stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_BODY));
            point.x = 204;
            point.y = -495;
            point.z = 220;
            TransformPointByModelPart(self, 0, &point.x, &center.x);
            AddHitSphere(&center.x, &parts->hits[9],
                         ((uint32_t)self->index << 24) | (((stats->hitStrength << 9) | 0x480000) & 0x00ffffffu) | 0x1c,
                         stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_BODY));
            point.x = 296;
            point.y = -677;
            point.z = -666;
            TransformPointByModelPart(self, 0, &point.x, &center.x);
            AddHitSphere(&center.x, &parts->hits[3],
                         ((uint32_t)self->index << 24) | (((stats->hitStrength << 9) | 0x480000) & 0x00ffffffu) | 0x24,
                         stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_BODY));
            point.x = 296;
            point.y = -677;
            point.z = -399;
            TransformPointByModelPart(self, 0, &point.x, &center.x);
            AddHitSphere(&center.x, &parts->hits[3],
                         ((uint32_t)self->index << 24) | (((stats->hitStrength << 9) | 0x480000) & 0x00ffffffu) | 0x24,
                         stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_BODY));
            point.x = 296;
            point.y = -429;
            point.z = -666;
            TransformPointByModelPart(self, 0, &point.x, &center.x);
            AddHitSphere(&center.x, &parts->hits[3],
                         ((uint32_t)self->index << 24) | (((stats->hitStrength << 9) | 0x480000) & 0x00ffffffu) | 0x24,
                         stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_BODY));
            point.x = 296;
            point.y = -429;
            point.z = -399;
            TransformPointByModelPart(self, 0, &point.x, &center.x);
            AddHitSphere(&center.x, &parts->hits[3],
                         ((uint32_t)self->index << 24) | (((stats->hitStrength << 9) | 0x480000) & 0x00ffffffu) | 0x24,
                         stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_BODY));
            point.x = 147;
            point.y = -708;
            point.z = -399;
            TransformPointByModelPart(self, 0, &point.x, &center.x);
            AddHitSphere(&center.x, &parts->hits[3],
                         ((uint32_t)self->index << 24) | (((stats->hitStrength << 9) | 0x480000) & 0x00ffffffu) | 0x15,
                         stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_BODY));
            point.x = 60;
            point.y = -708;
            point.z = -399;
            TransformPointByModelPart(self, 0, &point.x, &center.x);
            AddHitSphere(&center.x, &parts->hits[3],
                         ((uint32_t)self->index << 24) | (((stats->hitStrength << 9) | 0x480000) & 0x00ffffffu) | 0x15,
                         stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_BODY));
            point.x = -95;
            point.y = -708;
            point.z = -399;
            TransformPointByModelPart(self, 0, &point.x, &center.x);
            AddHitSphere(&center.x, &parts->hits[3],
                         ((uint32_t)self->index << 24) | (((stats->hitStrength << 9) | 0x480000) & 0x00ffffffu) | 0x24,
                         stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_BODY));
        }
    }
}

/* 0x800EEEA8 */
void Gemeinschaft_CalincaTundra_Init(Actor *self)
{
    int value;
    GemeinschaftParts *parts;
    SmallEntity *spawned;
    short life;
    signed char i;
    GemeinschaftData *data = GEMEINSCHAFT_DATA(self);

    value = AttachEntityModelDefault(self);
    if (value == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    self->animation = 0;
    self->previousAnimation = 0xff;
    value = IsGameFlagSet(FLAG_STAGE53_SCENE_61_SEEN);
    if (value != 0) {
        life = g_entityStats[self->type]->life << 6;
        self->maxLife = life;
        self->life = life;
        data->savedShape = g_entityStats[self->type]->stunDamage;
        ShowTopLifeGauge((EntityBody *)self, 0, 6, 0x2222aa);
    }
    self->collisionShape = 0;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 2;
    *(uint32_t *)&self->velocity.x = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->velocity.y = 0;
    self->acceleration.y = 64;
    self->acceleration.z = 16;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    ReserveModelPartGroups(self, 1);
    parts = data->parts = GetModelPartGroup(self, 3);
    self->state = 1;
    value = IsGameFlagSet(FLAG_STAGE53_SCENE_61_SEEN);
    if (value != 0) {
        self->step = 2;
        data->timer = 60;
        data->hitTimer = 0;
        parts->fireCooldown = 0;
        parts->chargeFrames = 0;
        parts->damagePhase = 0;
        parts->burnFrames = 90;
    } else {
        self->step = 0;
        data->hitTimer = 0;
        parts->fireCooldown = 0;
        parts->chargeFrames = 0;
        parts->damagePhase = 0;
    }
    self->phase = 0;
    data->unusedStartupWord = 0;
    data->statusData.status = 0;
    data->headTurn = 0;
    data->frameCount = 0;
    data->hitSoundTimer = 0;
    data->spawnCount = 0;
    data->waitTimer = 60;
    for (i = 0; i < 2; i++) {
        spawned = CreateSmallEntity();
        parts->hitOwners[i] = spawned;
        spawned->flags = 1;
        parts->hitOwners[i]->type = 0;
        parts->hitOwners[i]->spawnFlags |= SPAWN_LATE_UPDATE;
        parts->hitOwners[i]->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
        parts->hitOwners[i]->spawn.owner = (EntityBody *)self;
        ClearGameFlag(0x582);
    }
    for (i = 0; i < 10; i++) {
        parts->hits[i].flags = 0;
    }
    Gemeinschaft_CalincaTundra_RunStep(self);
}

/* 0x800EF758 */
void Gemeinschaft_CalincaTundra_SmokeAndStartDefeatTalk(Actor *self)
{
    GemeinschaftData *data = GEMEINSCHAFT_DATA(self);
    Model *spawnedModel;
    uint8_t *spawnSettings;
    Unit *spawnedUnit;
    ShortVector point;
    ShortVector partPosition;

    if ((g_frameCounter & 1) != 0) {
        spawnedUnit = CreateCommonUnit();
        if (spawnedUnit != 0) {
            spawnedUnit->flags = 1;
            spawnedUnit->type = 0;
            spawnedUnit->subtype = 0;
            spawnedUnit->variant = 0;
            spawnedUnit->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
            point.x = 204;
            point.y = -495;
            point.z = 8;
            TransformPointByModelPart(self, 0, &point, &partPosition);
            spawnedUnit->position.x = (short)((((NEXT_RANDOM2() & 0x1ff) - 256) * 384) >> 8) + partPosition.x;
            spawnedUnit->position.y = (short)((((NEXT_RANDOM2() & 0x1ff) - 256) * 384) >> 8) + partPosition.y;
            spawnedUnit->position.z = (short)((((NEXT_RANDOM2() & 0x1ff) - 256) * 384) >> 8) + partPosition.z;
            spawnedUnit->spawn.settings.spawnSetting = (NEXT_RANDOM2() & 0x7f) + 64;
        }
        spawnedModel = CreateStageModel();
        if (spawnedModel != 0) {
            spawnedModel->flags = 1;
            spawnedModel->type = 3;
            spawnedModel->subtype = 0;
            spawnedModel->variant = 0x15;
            spawnedModel->statsRow = 8;
            spawnedModel->position.components.x.value = ((int)(NEXT_RANDOM2() & 0x1ff) - 256) << 16;
            spawnedModel->position.components.y.value = (-256 - (int)(NEXT_RANDOM2() & 0x3f)) << 16;
            spawnedModel->position.components.z.value = ((NEXT_RANDOM2() & 0x1ff) - 256) << 16;
            spawnSettings = &spawnedModel->spawn.settings.spawnSetting;
            *spawnSettings++ = 0;
            *spawnSettings++ = 0;
            *(int16_t *)spawnSettings = 30;
            *(void **)&FLYING_SMOKE_DATA(spawnedModel)->owner = self;
        }
    }
    if (self->phase == 0) {
        self->animation = 2;
        self->phase++;
    } else if (self->phase == 1) {
        if (ACTOR_ANIMATION_STATUS(self) < 0) {
            self->animation = 3;
            self->phase++;
            data->timer = 30;
        }
    } else if (self->phase == 2) {
        if (data->timer != 0) {
            data->timer--;
        } else {
            BeginDialogueWithEntity((EntityBody *)self, 0x12, 0,
                                    MESSAGE_CALINCA_TUNDRA_B_GEMEINSCHAFT_WARP_TO_STAGE_53);
            self->phase = 3;
            CountEnemyDefeat();
        }
    }
    if (self->velocity.z > -640) {
        self->velocity.z -= self->acceleration.z;
    } else {
        self->velocity.z = -640;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
}

extern ActorDataSceneFunc g_gemeinschaftTrainScenesStates[];

/* 0x800EAB94 */
void UpdateGemeinschaft_TrainScenes(Actor *self)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_gemeinschaftTrainScenesStates[self->state](self, data, &g_eventScene);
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

extern ActorDataSceneFunc g_gemeinschaftTrainScenesActions[];

/* 0x800EAD3C */
void Gemeinschaft_TrainScenes_RunAction(Actor *self, void *data, EventScene *scene)
{
    if ((scene->actorTimeData.actor.actorPart != 0xff) &&
        (g_gemeinschaftTrainScenesActions[scene->actorTimeData.actor.actorCue] != 0)) {
        g_gemeinschaftTrainScenesActions[scene->actorTimeData.actor.actorCue](self, data, scene);
    }
}
