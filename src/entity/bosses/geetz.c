#include "actor_animation_status.h"
#include "actor_state_dispatch.h"
#include "angles.h"
#include "balfura_geetz_gatz_data.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_battle_projectile_calls.h"
#include "geetz_battle_state_calls.h"
#include "geetz_calls.h"
#include "geetz_flight_points.h"
#include "geetz_sulphur_states.h"
#include "geetz_sulphur_update.h"
#include "geetz_wingtip_trail_work.h"
#include "geetz_work.h"
#include "hit_record.h"
#include "johnny_defense_platform_data.h"
#include "johnny_defense_platform_dispatch.h"
#include "math_macros.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "servbot_mole.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "tron_story.h"
#include "weapon_functions.h"
#include "wolfon.h"
#include "wolfon_lunge.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"

extern ActorFunc g_geetzSulphurBottomVariant3States[];

extern ActorFunc g_geetzSulphurBottomVariant1States[];

extern ActorFunc g_geetzSulphurBottomVariant2States[];

/* 0x800F9438 */
GeetzFlightPoint g_geetzFlightPoints[2][6] = {
    {
        { 2432, -2408, 0, 0, { 128, 1024, 256, 0 } },
        { -1536, -2560, 0, 0, { 128, 3072, 0, 0 } },
        { 2528, -1920, 0, 0, { 3840, 1024, 256, 0 } },
        { -1648, -1792, 0, 0, { 3840, 3072, 3072, 0 } },
        { 2432, -2920, 0, 0, { 128, 1024, 256, 0 } },
        { -1568, -2944, 0, 0, { 256, 3072, 0, 0 } },
    },
    {
        { -1696, -1408, 0, 0, { 3968, 3072, 3840, 0 } },
        { 2432, -1344, 0, 0, { 3968, 1024, 0, 0 } },
        { -1648, -3120, 0, 0, { 256, 3072, 1792, 0 } },
        { 2416, -3104, 0, 0, { 256, 1024, 3072, 0 } },
        { -1696, -1920, 0, 0, { 3968, 3072, 3840, 0 } },
        { 2192, -1536, 0, 0, { 3840, 1024, 0, 0 } },
    },
};

extern ActorSceneFunc g_geetzSulphurBottomVariants[];

/* 0x800EC65C */
void GeetzBattle_SpawnWingtipTrails(Actor *self)
{
    GeetzSideParts *parts;
    Model *model;
    parts = BALFURA_BOSS_DATA(self)->sideParts;
    model = CreateStageModel();
    if (model != 0) {
        model->flags = 1;
        model->type = 0x52;
        model->spawnFlags |= 6;
        model->variant = 0;
        model->spawn.wingtip = &parts->points[0];
    }
    model = CreateStageModel();
    if (model != 0) {
        model->flags = 1;
        model->type = 0x52;
        model->variant = 0;
        model->spawnFlags |= 6;
        model->spawn.wingtip = &parts->points[1];
    }
}

/* 0x800ED2F4 */
void Geetz_SulphurBottom_Variant2_Init(Actor *self)
{
    uint8_t oldFlags;
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    oldFlags = self->flags;
    self->rotation.pitch = 192;
    self->velocity.y = 1536;
    self->flags = oldFlags | ENTITY_DRAWN_OFF_SCREEN;
    self->rotation.roll = 0;
    self->velocity.x = 0;
    self->velocity.z = 4096;
    *(uint32_t *)&self->acceleration = 0;
    *(uint32_t *)&self->acceleration.z = 0;
    self->life = 512;
    self->animation = 0;
    SetPrimaryAnimationFrameAndUpdate(self, 0, 0);
    self->state++;
}

/* 0x800ED980 */
void Geetz_SulphurBottom_Variant3_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_DRAWN_OFF_SCREEN;
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->acceleration = 0;
    *(uint32_t *)&self->acceleration.z = 0;
    self->animation = 7;
    SetPrimaryAnimationFrameAndUpdate(self, 7, 0);
    self->state++;
}

/* 0x800ED244 */
void Geetz_SpawnPartSmoke(EntityBody *owner, uint8_t statsRow)
{
    Model *model;
    model = CreateStageModel();
    if (model != 0) {
        model->flags = 1;
        model->type = 3;
        model->variant = 0x1d;
        model->statsRow = statsRow;
        model->position.components.x.parts.units = 0;
        model->position.components.y.parts.units = 0;
        model->position.components.z.parts.units = 0;
        model->spawnFlags |= 2;
        model->spawn.spawnSettings = 0;
        FLYING_SMOKE_DATA(model)->owner = owner;
    }
}

/* 0x800EBEC4 */
void GeetzBattle_FireFlameSpray(Actor *self)
{
    GeetzData *data = BALFURA_BOSS_DATA(self);
    SceneObject *object;
    PartPosition *modelPartPosition;
    PartPosition *part2Position;
    uint32_t heading;
    PaddedShortVector spawnPoint;
    PaddedShortVector point;

    object = CreateStageObject();
    if (object != 0) {
        modelPartPosition = GetModelPartPosition(self, 1);
        part2Position = GetModelPartPosition(self, 2);
        point.x = 0;
        point.y = 32;
        point.z = -128;
        TransformPointByModelPart(self, 2, &point, &spawnPoint);
        object->flags = 1;
        object->type = 5;
        object->variant = 1;
        object->spawnFlags |= 2;
        object->position.components.x.parts.units = (uint16_t)spawnPoint.x;
        object->position.components.y.parts.units = (uint16_t)spawnPoint.y;
        object->position.components.z.parts.units = (uint16_t)spawnPoint.z;
        object->rotation.pitch = 256;
        heading = GetHeadingToShort(&part2Position->x, &modelPartPosition->x);
        object->rotation.heading = (short)heading;
        object->rotation.roll = 0;
        object->spawn.values.spawnValue = (uint16_t)data->stats->hitRadiusData.hitRadius;
        object->spawn.settings.spawnSetting3 = 1;
        object->spawn.settings.spawnSetting4 = 0x28;
        object->velocity.z = -512;
        object->sizeGrowthData.sizeGrowth = 7;
        object->moveHeading = 32;
    }
}

/* 0x800EC4C8 */
void GeetzBattle_SpawnGroundShockwaveAtPoint(Actor *self, int side)
{
    GeetzData *data = BALFURA_BOSS_DATA(self);
    GeetzSideParts *parts;
    Model *spawnedModel;
    SceneObject *spawnedObject;
    parts = data->sideParts;
    spawnedModel = CreateStageModel();
    if (spawnedModel != 0) {
        spawnedModel->flags = 1;
        spawnedModel->type = 0x11;
        spawnedModel->variant = 0x10;
        spawnedModel->spawnFlags |= 2;
        spawnedModel->position.components.x.parts.units = parts->shockwavePoints[side].position.x;
        spawnedModel->position.components.y.parts.units = parts->shockwavePoints[side].position.y;
        spawnedModel->position.components.z.parts.units = parts->shockwavePoints[side].position.z;
        spawnedModel->spawn.values.spawnValue = 384;
        spawnedModel->spawn.settings.spawnSetting3 = 0x60;
        spawnedModel->spawn.settings.spawnSetting4 = data->stats->shotDamage;
    }
    spawnedModel = CreateCommonModel();
    if (spawnedModel != 0) {
        spawnedModel->flags = 1;
        spawnedModel->type = 7;
        spawnedModel->variant = 0x20;
        spawnedModel->spawnFlags |= 2;
        spawnedModel->position.components.x.parts.units = parts->shockwavePoints[side].position.x;
        spawnedModel->position.components.y.parts.units = parts->shockwavePoints[side].position.y;
        spawnedModel->position.components.z.parts.units = parts->shockwavePoints[side].position.z;
        spawnedModel->spawn.values.spawnValue = 192;
        spawnedModel->spawn.values.spawnValue2 = (uint16_t)data->stats->shotDamage;
    }
    spawnedObject = CreateStageObject();
    if (spawnedObject != 0) {
        spawnedObject->flags = 1;
        spawnedObject->type = 3;
        spawnedObject->variant = 0xe;
        spawnedObject->spawn.settings.spawnSetting = 0;
        spawnedObject->spawn.settings.spawnSetting2 = 0;
        spawnedObject->spawnFlags |= 2;
        spawnedObject->position.components.x.parts.units = parts->shockwavePoints[side].position.x;
        spawnedObject->position.components.y.parts.units = parts->shockwavePoints[side].position.y;
        spawnedObject->position.components.z.parts.units = parts->shockwavePoints[side].position.z;
    }
}

/* 0x800ED390 */
void Geetz_SulphurBottom_Variant2_FlyAndShootOnCues(Actor *self)
{
    uint8_t oldFlags;
    EventScene *scene = &g_eventScene;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    switch (scene->timeline->cue) {
        case 0:
            break;
        case 1:
            if (scene->cueTime >= 96 && scene->cueTime < 128) {
                if ((1 & scene->cueTime) == 0) {
                    PlaySoundAt(SOUND_GEETZ_WING_SHOT, 0);
                }
                Geetz_SpawnObjectFromSidePart(self, scene->cueTime & 1);
            }
            break;
        case 2:
            if (scene->cueTime != 0) {
                if (scene->cueTime == 1) {
                    FIObjectPlaced(self); /* frame interpolation */
                    self->position.components.x.parts.units = 0;
                    self->position.components.y.parts.units = -2048;
                    self->position.components.z.parts.units = 2048;
                    self->rotation.pitch = 0;
                    self->velocity.y = 0;
                    self->velocity.z = 0;
                }
                if (scene->cueTime <= 24) {
                    Geetz_SpawnWingShot(self, scene->cueTime & 1);
                }
            }
            break;
        case 3:
            if (scene->cueTime == 0) {
                self->flags &= ~ENTITY_VISIBLE;
            }
            break;
        case 4:
            if (scene->cueTime != 0) {
                if (scene->cueTime == 1) {
                    oldFlags = self->flags;
                    FIObjectPlaced(self); /* frame interpolation */
                    self->position.components.x.parts.units = 0;
                    self->position.components.y.parts.units = -3584;
                    self->flags = oldFlags | ENTITY_VISIBLE;
                    FIObjectPlaced(self); /* frame interpolation */
                    self->position.components.z.parts.units = -8192;
                    self->rotation.pitch = ANGLE_45;
                    self->rotation.heading = ANGLE_180;
                    self->velocity.y = 2048;
                    self->velocity.z = 2048;
                    self->acceleration.y = -52;
                    self->life = 0;
                }
                if (self->velocity.y < 0) {
                    self->velocity.y = 0;
                    self->acceleration.y = 0;
                }
                if (self->rotation.pitch > 0) {
                    self->rotation.pitch -= 16;
                }
            }
    }
    self->velocity.x += self->acceleration.x;
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, -self->velocity.z);
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrame(self, (uint32_t)self->animation, 0);
    } else {
        AdvancePrimaryAnimationFrame(self);
    }
    g_poseParts[4].heading -= self->life;
    g_poseParts[5].heading += self->life;
    UpdateAnimationRootTransform(self);
}

/* 0x800EBA08 */
void GeetzBattle_SetHitShapes(Actor *self)
{
    GeetzData *data = BALFURA_BOSS_DATA(self);
    GeetzSideParts *hitData;
    PartPosition *partPosition;
    short capsuleEnd[4];
    short point[4];
    hitData = data->sideParts;
    hitData->hit.flags = 0;
    hitData->hit.x = self->previousPosition.x.parts.units;
    hitData->hit.z = self->previousPosition.z.parts.units;
    partPosition = GetModelPartPosition(self, 0);
    AddHitSphere(&partPosition->x, &hitData->hit, (uint32_t)self->index << 24 | 0x400014,
                 data->stats->contactDamage | (HIT_KNOCKDOWN | HIT_BODY));
    partPosition = GetModelPartPosition(self, 2);
    GetPointAlongModelPart(self, 2, 192, capsuleEnd);
    AddHitCapsule(&partPosition->x, 12, capsuleEnd, 6, &hitData->hit,
                  (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000),
                  data->stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_KNOCKDOWN | HIT_BODY));
    partPosition = GetModelPartPosition(self, 6);
    AddHitSphere(&partPosition->x, &hitData->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400010),
                 data->stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_KNOCKDOWN | HIT_BODY));
    partPosition = GetModelPartPosition(self, 7);
    AddHitSphere(&partPosition->x, &hitData->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400010),
                 data->stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_KNOCKDOWN | HIT_BODY));
    partPosition = GetModelPartPosition(self, 8);
    point[0] = -160;
    point[1] = 0;
    point[2] = 0;
    TransformPointByModelPart(self, 8, point, capsuleEnd);
    AddHitCapsule(&partPosition->x, 16, capsuleEnd, 16, &hitData->hit,
                  (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY),
                  data->stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_KNOCKDOWN | HIT_BODY));
    partPosition = GetModelPartPosition(self, 9);
    AddHitSphere(&partPosition->x, &hitData->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400010),
                 data->stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_KNOCKDOWN | HIT_BODY));
    partPosition = GetModelPartPosition(self, 10);
    AddHitSphere(&partPosition->x, &hitData->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400010),
                 data->stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_KNOCKDOWN | HIT_BODY));
    partPosition = GetModelPartPosition(self, 0xb);
    point[0] = 160;
    point[1] = 0;
    point[2] = 0;
    TransformPointByModelPart(self, 11, point, capsuleEnd);
    AddHitCapsule(&partPosition->x, 16, capsuleEnd, 16, &hitData->hit,
                  (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY),
                  data->stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_KNOCKDOWN | HIT_BODY));
    partPosition = GetModelPartPosition(self, 0xc);
    point[0] = 0;
    point[1] = 0;
    point[2] = 192;
    TransformPointByModelPart(self, 12, point, capsuleEnd);
    AddHitCapsule(&partPosition->x, 16, capsuleEnd, 14, &hitData->hit,
                  (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000),
                  data->stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_KNOCKDOWN | HIT_BODY));
    partPosition = GetModelPartPosition(self, 0xd);
    point[0] = 0;
    point[1] = 0;
    point[2] = 192;
    TransformPointByModelPart(self, 13, point, capsuleEnd);
    AddHitCapsule(&partPosition->x, 14, capsuleEnd, 12, &hitData->hit,
                  (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000),
                  data->stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_KNOCKDOWN | HIT_BODY));
    partPosition = GetModelPartPosition(self, 0xe);
    point[0] = 0;
    point[1] = 0;
    point[2] = 192;
    TransformPointByModelPart(self, 14, point, capsuleEnd);
    AddHitCapsule(&partPosition->x, 12, capsuleEnd, 10, &hitData->hit,
                  (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000),
                  data->stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_KNOCKDOWN | HIT_BODY));
    partPosition = GetModelPartPosition(self, 0xf);
    point[0] = 0;
    point[1] = 0;
    point[2] = 384;
    TransformPointByModelPart(self, 15, point, capsuleEnd);
    AddHitCapsule(&partPosition->x, 10, capsuleEnd, 6, &hitData->hit,
                  (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x402000),
                  data->stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_KNOCKDOWN | HIT_BODY));
    if ((data->statusData.status & GEETZ_TAIL_SWEEP) != 0) {
        partPosition = GetModelPartPosition(self, 0xf);
        AddHitSphere(&partPosition->x, &hitData->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400060),
                     data->stats->stunDamage | (HIT_NO_DANGER_WARNING | HIT_KNOCKDOWN | HIT_BODY));
    }
}

/* 0x800EC448 */
void Geetz_SpawnRisingSmoke(EntityBody *owner, unsigned int statsRow, unsigned int variant)
{
    Model *model;
    model = CreateStageModel();
    if (model != 0) {
        model->variant = variant;
        model->statsRow = statsRow;
        model->position.components.x.parts.units = 0;
        model->position.components.y.parts.units = 0;
        model->flags = 1;
        model->type = 3;
        model->spawnFlags |= 2;
        model->position.components.z.parts.units = 0;
        model->spawn.spawnSettings = 0xa0000;
        FLYING_SMOKE_DATA(model)->owner = owner;
    }
}

/* 0x800E9AA8 */
void GeetzBattle_RunFlightSteps(Actor *self)
{
    GeetzSideParts *parts;
    short timeLeft;
    ShortVector *work;
    struct {
        LongVector target;
        LongVector position;
    } points;
    Player *player = &g_player;
    GeetzData *data = (GeetzData *)&self->data;
    parts = data->sideParts;
    if ((data->statusData.status & GEETZ_LANDING) == 0) {
        points.target.x = player->position.coordinates.x.value;
        points.target.y = player->position.coordinates.y.value - WORLD_UNITS(128);
        points.target.z = player->position.coordinates.z.value;
    } else {
        points.target.x = 0;
        points.target.y = -720;
        points.target.z = 0;
    }
    points.position.x = self->position.coordinates.x.value;
    points.position.y = self->position.coordinates.y.value;
    points.position.z = self->position.coordinates.z.value;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = (uint32_t)(signed char)self->spawn.settings.spawnSetting |
                 ((uint32_t)(signed char)self->spawn.settings.spawnSetting2 << 5) |
                 ((uint32_t)(signed char)self->spawn.settings.spawnSetting3 << 10);
    data->distanceToTarget = GetDistance3D((EntityPosition *)&points.target, (EntityPosition *)&points.position);
    data->headingToTarget = GetHeadingTo((EntityPosition *)&points.target, (EntityPosition *)&points.position);
    data->pitchToTarget = ANGLE_180 - GetPitchTo((EntityPosition *)&points.target, (EntityPosition *)&points.position);
    points.target.y -= WORLD_UNITS(136);
    data->pitchToPlayer = ANGLE_180 - GetPitchTo((EntityPosition *)&points.target, (EntityPosition *)&points.position);
    if (ANGLE_180 <= data->headingToTarget) {
        data->headingToTarget -= ANGLE_360;
    }
    if (ANGLE_180 <= self->rotation.heading) {
        self->rotation.heading -= ANGLE_360;
    }
    if (self->rotation.heading < -ANGLE_180) {
        self->rotation.heading += ANGLE_360;
    }
    g_geetzBattleFlightSteps[self->step](self);
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    self->rotation.heading += self->pitchSpeed;
    MoveEntityByRotation((struct EntityBody *)self, 0, (int)self->velocity.y, -(int)self->velocity.z);
    GeetzBattle_ClampDistanceToPlayer(self);
    if (self->position.components.y.parts.units >= -800 &&
        (data->statusData.status & (GEETZ_LANDING | GEETZ_ON_GROUND)) == 0) {
        self->position.components.y.parts.units = -800;
    }
    if ((data->statusData.status & (GEETZ_WINGTIP_TRAILS_SPAWNED | GEETZ_WINGTIP_TRAILS_SHOWN)) != 0) {
        GeetzBattle_UpdateSidePartPoints(self);
    } else {
        if ((data->sidePartTimer != 0) &&
            (timeLeft = data->sidePartTimer - 1, data->sidePartTimer = timeLeft, timeLeft == 0)) {
            parts->points[0].removeTrail = 1;
            parts->points[1].removeTrail = 1;
        }
    }
    if ((data->statusData.status & (GEETZ_LANDING | GEETZ_ON_GROUND)) != 0) {
        AddShadow((struct EntityBody *)self, 256, 256, 0);
    }
    GeetzBattle_TakeDamage(self);
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrame(self, (uint32_t)self->animation, 0);
    } else {
        if ((data->statusData.status & GEETZ_HOLD_ANIMATION) == 0) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            ProcessPrimaryAnimationFrame(self);
        }
    }
    work = (ShortVector *)g_sharedWorkHalves;
    work->y += data->steer;
    g_poseParts[4].heading -= data->heightWobble;
    g_poseParts[5].heading += data->heightWobble;
    UpdateAnimationRootTransform(self);
    if ((data->statusData.status & GEETZ_BELOW_QUARTER_LIFE) != 0) {
        if ((data->statusData.status & GEETZ_ON_GROUND) == 0) {
            GeetzBattle_SpawnRisingSmokePairEvery10Frames(self);
        } else {
            GeetzBattle_SpawnRisingSmokeRandomlyEvery10Frames(self);
        }
    }
    GeetzBattle_SetHitShapes(self);
}

/* 0x800EB324 */
void GeetzBattle_TurnYawToward(Actor *self, short target, short speed)
{
    StepAngleToward(&self->rotation.heading, target, speed);
}

/* 0x800EB354 */
void GeetzBattle_TurnPitchToward(Actor *self, short target, short speed)
{
    StepAngleToward((short *)&self->rotation, target, speed);
}

/* 0x800EB384 */
void GeetzBattle_TurnRollToward(Actor *self, short target, short speed)
{
    StepAngleToward(&self->rotation.roll, target, speed);
}

/* 0x800EB1BC */
void GeetzBattle_FireFromSideParts(Actor *self)
{
    char step;
    uint16_t timeLeft;
    GeetzSideParts *parts;
    GeetzData *data = BALFURA_BOSS_DATA(self);
    step = self->phase;
    parts = BALFURA_BOSS_DATA(self)->sideParts;
    switch ((uint8_t)step) {
        case 0:
            data->timer = 60;
            self->phase++;
            break;
        case 1:
            data->timer--;
            if (52 <= data->timer) {
                data->heightWobble += 64;
                parts->shotSpread += 64;
            }
            timeLeft = data->timer;
            if (32 < (short)timeLeft) {
                return;
            }
            if (12 < (short)timeLeft) {
                if ((timeLeft & 1) == 0) {
                    PlaySoundAt(SOUND_GEETZ_WING_SHOT, 0);
                }
                GeetzBattle_SpawnObjectFromSidePart(self, *(uint16_t *)&data->timer & 1);
            }
            if (data->timer < 16) {
                data->heightWobble -= 32;
            }
            if (data->timer == 0) {
                self->phase++;
                break;
            }
            parts->shotSpread -= 16;
            return;
        case 2:
            data->statusData.status &= ~GEETZ_FIRE_FROM_SIDE_PARTS;
            break;
    }
}

/* 0x800EA640 */
void GeetzBattle_BankAndTurnToTarget(Actor *self)
{
    GeetzData *data = BALFURA_BOSS_DATA(self);
    short headingDiff;
    headingDiff = 1024;
    if ((data->statusData.status & GEETZ_POSITIVE_BANK) == 0) {
        headingDiff = -1024;
    }
    GeetzBattle_TurnRollToward(self, headingDiff, 64);
    GeetzBattle_TurnPitchToward(self, data->goalPitch, 4);
    if ((data->statusData.status & (GEETZ_WINGTIP_TRAILS_SPAWNED | GEETZ_WINGTIP_TRAILS_SHOWN)) == 0 &&
        self->rotation.roll == headingDiff) {
        GeetzBattle_SpawnWingtipTrails(self);
        data->statusData.status |= GEETZ_WINGTIP_TRAILS_SPAWNED;
    }
    if ((data->statusData.status & GEETZ_HOLD_ANIMATION) == 0 && self->animationFrame == 14) {
        data->statusData.status |= GEETZ_HOLD_ANIMATION | GEETZ_WIDE_TURN;
    }
    headingDiff = self->rotation.heading - data->headingToTarget;
    if (headingDiff >= ANGLE_180) {
        headingDiff -= ANGLE_360;
    }
    if (headingDiff < -ANGLE_180) {
        headingDiff += ANGLE_360;
    }
    if ((headingDiff < 0 ? -headingDiff : headingDiff) < 64) {
        data->statusData.status &=
            ~(GEETZ_HOLD_ANIMATION | GEETZ_POSITIVE_BANK | GEETZ_WIDE_TURN | GEETZ_WINGTIP_TRAILS_SPAWNED);
        self->velocity.z = 3072;
        self->pitchSpeed = 0;
        self->step = 0;
    }
}

/* 0x800EC860 */
void UpdateGeetz_SulphurBottom(Actor *self)
{
    GeetzSulphurBottomData *data = GEETZ_SULPHUR_BOTTOM_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    data->previousPose = self->animationPose;
    if ((signed char)self->spawn.settings.spawnSetting == 0) {
        self->tint = ENTITY_TINT_NORMAL;
    } else {
        self->tint = ENTITY_TINT_HALF;
    }
    g_geetzSulphurBottomStates[self->state](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
            return;
        }
        if ((data->animationFlags & 1) == 0) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, (int)(signed char)data->previousPose);
            return;
        }
        StepPrimaryAnimation(self);
    }
}

/* 0x800E993C */
void GeetzBattle_Init(Actor *self)
{
    GeetzData *data;
    int maxLife;
    int baseLife;
    int attached;
    GeetzSideParts *parts;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_DRAWN_OFF_SCREEN;
    ZeroWordRange(&self->velocity, &self->entityCollision);
    ReserveModelPartGroups(self, 1);
    parts = GetModelPartGroup(self, 4);
    data = BALFURA_BOSS_DATA(self);
    data->sideParts = parts;
    ZeroWordRange(&data->stats, &self->data.words[7]);
    ZeroWordRange(parts, ((uint8_t *)parts + 0x7c));
    self->spawn.spawnSettings = 0x101010;
    self->velocity.z = 3072;
    data->stats = g_entityStats[self->type];
    parts->smokeTimer = 1;
    parts->lastTaunt = -1;
    baseLife = data->stats->life;
    maxLife = baseLife << 5;
    self->maxLife = maxLife;
    if (self->statsRow == 0) {
        self->life = maxLife;
        data->statusData.status |= GEETZ_ATTACK_CHOSEN | GEETZ_PLAIN_PASS | GEETZ_SKIP_NEXT_TAUNT;
    } else {
        self->life = baseLife << 4;
        data->statusData.status |= GEETZ_PAST_PLAYER | GEETZ_PLAIN_PASS | GEETZ_SKIP_NEXT_TAUNT;
    }
    ShowTopLifeGauge((struct EntityBody *)self, 1, 4, GEETZ_LIFE_GAUGE_COLOR);
    self->animation = 0;
    SetPrimaryAnimationFrameAndUpdate(self, 0, 0);
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
}

/* JP 0x800EA7AC; US 0x800EA820 */
void GeetzBattle_TauntThenClimbAndDive(Actor *self)
{
    short headingDiff;
    GeetzData *data = (GeetzData *)&self->data;
    if (self->phase <= 3) {
        GeetzBattle_TurnYawToward(self, data->headingToTarget, 8);
    }
    switch (self->phase) {
        case 0:
            GeetzBattle_TurnRollToward(self, 0, 32);
            if (self->rotation.roll == 0) {
                PlaySoundAt(0x2b0, 0);
                if (self->statsRow == 0 && GetMessageBoxStatus(4) == 0 &&
                    ((data->statusData.status & GEETZ_MESSAGE_0A_SHOWN) == 0 || (NEXT_RANDOM2() & 1) == 0)) {
                    data->statusData.status |= GEETZ_MESSAGE_0A_SHOWN;
                    OpenMessageBox(4, DIALOGUE_TEXT_TABLE, 0xa);
                }
                self->velocity.z = 0;
                self->animation = 13;
                self->phase++;
            } else {
                GeetzBattle_TurnPitchToward(self, data->pitchToPlayer, 128);
            }
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                PlaySoundAt(SOUND_GEETZ_CLIMB, 0);
                self->velocity.y = -1120;
                self->acceleration.y = 32;
                self->animation = 4;
                self->phase++;
                return;
            }
            break;
        case 2:
            GeetzBattle_TurnPitchToward(self, 192, 32);
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                PlaySoundAt(SOUND_GEETZ_DIVE, 0);
                self->velocity.z = 3072;
                self->animation = 0;
                self->acceleration.y = 0;
                self->velocity.y = 0;
                self->rotation.pitch += 448;
                self->phase++;
                return;
            }
            break;
        case 3:
            if ((data->statusData.status & GEETZ_FLINCHED) != 0) {
                self->animation = 5;
                self->previousAnimation = 0;
            }
            if (-1792 < self->position.components.y.parts.units) {
                self->phase++;
                return;
            }
            break;
        case 4:
            if ((data->statusData.status & GEETZ_FLINCHED) != 0) {
                self->animation = 5;
                self->previousAnimation = 0;
            }
            if (self->rotation.pitch > 0) {
                GeetzBattle_TurnYawToward(self, data->headingToTarget, 8);
                self->rotation.pitch -= 64;
            } else {
                self->rotation.pitch = 0;
            }
            headingDiff = self->rotation.heading - data->headingToTarget;
            if (ANGLE_180 <= headingDiff) {
                headingDiff -= ANGLE_360;
            }
            if (headingDiff < -ANGLE_180) {
                headingDiff += ANGLE_360;
            }
            if (ABS(headingDiff) >= 1024) {
                self->step = 0;
                data->statusData.status |= GEETZ_PAST_PLAYER;
            }
    }
}

/* 0x800ED928 */
void UpdateGeetz_SulphurBottom_Variant3(Actor *self)
{
    g_geetzSulphurBottomVariant3States[self->state](self);
    AddShadow((struct EntityBody *)self, 256, 256, 0);
}

/* 0x800E9900 */
void UpdateGeetz_SulphurBottom_Variant1(Actor *self)
{
    g_geetzSulphurBottomVariant1States[self->state](self);
}

/* 0x800ED2B8 */
void UpdateGeetz_SulphurBottom_Variant2(Actor *self)
{
    g_geetzSulphurBottomVariant2States[self->state](self);
}

/* 0x800ED650 */
void Geetz_SpawnObjectFromSidePart(Actor *self, int otherWing)
{
    SceneObject *projectile;
    short spread;
    uint32_t seed;
    uint32_t pitchSeed;
    struct {
        PaddedShortVector wingPoint;
        PaddedShortVector wingTip;
    } points;

    projectile = CreateStageObject();
    if (projectile != 0) {
        seed = NEXT_RANDOM2();
        spread = 16 - ((uint16_t)seed & 7);
        if (otherWing == 0) {
            points.wingTip.x = -192;
            points.wingTip.y = 24;
            points.wingTip.z = -192;
            TransformPointByModelPart(self, 4, &points.wingTip, &points.wingPoint);
        } else {
            points.wingTip.x = 192;
            points.wingTip.y = 24;
            points.wingTip.z = -192;
            TransformPointByModelPart(self, 5, &points.wingTip, &points.wingPoint);
            spread = -spread;
        }
        projectile->flags = 1;
        projectile->type = 0x30;
        projectile->variant = 1;
        projectile->spawnFlags |= 2;
        projectile->position.components.x.parts.units = (uint16_t)points.wingPoint.x;
        projectile->position.components.y.parts.units = (uint16_t)points.wingPoint.y;
        projectile->position.components.z.parts.units = (uint16_t)points.wingPoint.z;
        pitchSeed = NEXT_RANDOM2();
        projectile->rotation.pitch = ((uint16_t)(pitchSeed >> 16) & 0xf) + 224;
        projectile->rotation.heading = self->rotation.heading + spread;
        projectile->rotation.roll = 0;
        projectile->velocity.x = 0;
        projectile->velocity.y = 0;
        projectile->velocity.z = 6144;
        projectile->spawn.spawnSettings = 0;
    }
}

/* 0x800ED7D0 */
void Geetz_SpawnWingShot(Actor *self, int otherWing)
{
    SceneObject *projectile;
    short spread;
    uint32_t seed;
    uint32_t pitchSeed;
    ShortVector wingPoint;

    projectile = CreateStageObject();
    if (projectile != 0) {
        seed = NEXT_RANDOM2();
        spread = 16 - ((uint16_t)seed & 7);
        if (otherWing == 0) {
            GetPointAlongModelPart(self, 4, 192, &wingPoint);
        } else {
            GetPointAlongModelPart(self, 5, -192, &wingPoint);
            spread = -spread;
        }
        projectile->flags = 1;
        projectile->type = 0x30;
        projectile->variant = 0;
        projectile->spawnFlags |= 2;
        projectile->position.components.x.parts.units = (uint16_t)wingPoint.x;
        projectile->position.components.y.parts.units = (uint16_t)wingPoint.y;
        projectile->position.components.z.parts.units = (uint16_t)wingPoint.z;
        pitchSeed = NEXT_RANDOM2();
        projectile->rotation.pitch = 8 - ((uint16_t)(pitchSeed >> 16) & 0xf);
        projectile->rotation.heading = self->rotation.heading + spread;
        projectile->rotation.roll = 0;
        projectile->velocity.x = 0;
        projectile->velocity.y = 0;
        projectile->velocity.z = 4096;
        projectile->spawn.spawnSettings = 0;
    }
}

/* 0x800EC99C */
void Geetz_SulphurBottom_Init(Actor *self, EventScene *scene)
{
    GeetzSulphurBottomData *data;
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    self->velocity.x = 0;
    self->velocity.y = 0;
    self->velocity.z = 0;
    self->position.components.x.parts.units = g_geetzFlightPoints[self->variant][0].x;
    self->position.components.y.parts.units = g_geetzFlightPoints[self->variant][0].y;
    self->position.components.z.parts.units = g_geetzFlightPoints[self->variant][0].z;
    *(FlightRotation *)&self->rotation = g_geetzFlightPoints[self->variant][0].rot;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->collisionShape = 0;
    self->spawn.settings.spawnSetting = 0;

    data = (GeetzSulphurBottomData *)&self->data;
    *(uint32_t *)data = 0;
    data->flightPoint = 0;
    data->animationFlags = 1;
    data->previousPose = 0;
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
    Geetz_SulphurBottom_RunVariant(self, scene);
}

/* 0x800EC1D0 */
void Wolfon_ZigzagAndPounce(Actor *self)
{
    EntityPosition *position;
    int moveDone;
    uint32_t headingToPlayer;
    uint32_t arcSpeedY;
    WolfonData *data = WOLFON_DATA(self);
    switch (self->phase) {
        case 0:
            headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            self->rotation.heading = (short)headingToPlayer - 288;
            self->velocity.x = 0;
            self->velocity.y = -160;
            self->velocity.z = -1024;
            self->acceleration.y = 256;
            self->phase++;
            data->sequenceStep = 0;
            Wolfon_RunMoveSequence(self, 0);
            return;
        case 1:
            moveDone = Wolfon_RunMoveSequence(self, 0);
            if (moveDone != 0) {
                headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                self->rotation.heading = (short)headingToPlayer + 288;
                self->velocity.x = 0;
                self->velocity.y = -160;
                self->velocity.z = -1024;
                self->acceleration.y = 256;
                self->phase++;
                data->sequenceStep = 0;
                return;
            }
            break;
        case 2:
            moveDone = Wolfon_RunMoveSequence(self, 0);
            if (moveDone != 0) {
                position = &self->position.coordinates;
                PlaySoundAt(SOUND_WOLFON_CHARGE, position);
                headingToPlayer = GetHeadingTo(&g_player.position.coordinates, position);
                self->rotation.heading = (short)headingToPlayer;
                self->velocity.x = 0;
                self->velocity.z = -2048;
                self->acceleration.y = 256;
                arcSpeedY = CalcArcSpeedY(position, &g_player.position.coordinates, 2048, 256, 1024);
                self->velocity.y = (uint16_t)arcSpeedY;
                if ((uint16_t)arcSpeedY < 64000) {
                    self->velocity.y = -256;
                }
                self->phase++;
                data->sequenceStep = 0;
                return;
            }
            break;
        case 3:
            moveDone = Wolfon_RunMoveSequence(self, 1);
            if (moveDone != 0) {
                self->animation = 32;
                self->velocity.z = -1024;
                self->phase++;
                data->timer = 30;
                data->sequenceStep = 0;
                return;
            }
            break;
        case 4:
            MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0, 0,
                                  (int)self->velocity.z);
            data->timer--;
            if (data->timer == 0) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EF5D4 */
int TurnAndMoveTowardHeading(Actor *self, int speed, int turnSpeed)
{
    BonneTankData *data = BONNE_TANK_DATA(self);
    int turnLeft;
    if (speed >= 0) {
        if (ApproachHorizontalSpeed((struct EntityBody *)self, speed) != 0) {
            self->velocity.z = -speed;
        }
    }
    turnLeft = TurnEntityToward((struct EntityBody *)self, data->targetHeading, turnSpeed);
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    if ((uint32_t)(turnLeft + turnSpeed) <= (uint32_t)(turnSpeed * 2)) {
        return -1;
    }
    return 0;
}

/* 0x800ECAEC */
void Geetz_SulphurBottom_RunVariant(Actor *self, EventScene *scene)
{
    g_geetzSulphurBottomVariants[self->variant](self, &g_eventScene);
}

/* 0x800ED630 */
void Geetz_RemoveActorState(Actor *self)
{
    RemoveActor(self);
}

/* 0x800EDBC4 */
void Geetz_SulphurBottom_Variant3_RemoveActor(Actor *self)
{
    RemoveActor(self);
}

/* 0x800EDA08 */
void Geetz_SulphurBottom_Variant3_FlyOffOnCue2(Actor *self)
{
    EventScene *scene = &g_eventScene;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    switch (scene->timeline->cue) {
        case 2:
            if (scene->cueTime == 1) {
                self->animation = 7;
                self->previousAnimation = 0;
            }
            if (scene->cueTime == 101) {
                self->animation = 21;
            }
            if (scene->cueTime == 191) {
                PlaySoundAt(0x2a9, 0);
                PlaySoundAt(0x2a8, 0);
                self->animation = 22;
                self->velocity.z = 1536;
            }
            break;
    }
    if ((g_frameCounter & 3) == 0) {
        NEXT_RANDOM2();
        Geetz_SpawnRisingSmoke((EntityBody *)self, (g_randomSeed & 0xf) % 13, 0x19);
    }
    self->velocity.z += self->acceleration.z;
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -self->velocity.z);
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        return;
    }
    StepPrimaryAnimation(self);
}
