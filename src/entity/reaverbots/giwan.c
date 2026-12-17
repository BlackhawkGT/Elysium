#include "frame_counter.h"
#include "audio_state.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_views.h"
#include "event_scene.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "giwan_kuruguru.h"
#include "menu_data.h"
#include "player_struct.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "giwan_phase_dispatch.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "fixed_point.h"
#include "giwan_controller_steps.h"
#include "models_props.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "struct_copies.h"
#include "wrapped_weapon_updates.h"
#include "drache_ships.h"
#include "giwan_children.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "rising_smoke_work_views.h"
#include "scene_event_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_spawn_record_views.h"
#include "units.h"
#include "giwan_sight.h"
#include "long_vector_views.h"
#include "zimmerman_glyde_gun.h"
#include "giwan_movement.h"
#include "hit_record.h"
#include "player_record.h"
#include "scene_objects.h"
#include "giwan_action_steps.h"
#include "giwan_update.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"
#include "model_part_transform_views.h"
int Giwan_PickOpenDirection();
uint32_t Giwan_TakeDamage();


/* 0x800EA44C */
void Giwan_Init(Actor *self)
{
    int life;
    uint32_t result;
    GiwanData *data = GIWAN_DATA(self);
    PartPosition *bodyPosition;
    result = AttachEntityModelVariant(self, &g_giwanModelVariants[self->statsRow]);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    life = (uint16_t)g_entityStats[self->type][self->statsRow].life << 2;
    self->collisionShape = &g_giwanCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->moveHeading = 0;
    self->mapCollision = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[7]);
    bodyPosition = GetModelPartPosition(self, 0);
    data->hit.x = bodyPosition->x;
    data->hit.z = bodyPosition->z;
    g_giwanFrontHitX = bodyPosition->x;
    g_giwanFrontHitZ = bodyPosition->z;
    data->lostSightTimer = 30;
    UpdateMotionVectorState(self);
    ShowTopLifeGauge((struct EntityBody *)self, 1, 1, 0x20a0ff);
    Giwan_MoveWithCollision(self);
    ENTITY_START_STATE(self, 1);
}

/* 0x800EAC78 */
void Giwan_WakeAndTurnToOpenDirection(Actor *self)
{
    uint8_t currentPhase;
    int openHeading;
    uint32_t lostSight;
    GiwanData *data = GIWAN_DATA(self);
    currentPhase = self->subPhase;
    switch (currentPhase) {
        case 0:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                break;
            }
            self->subPhase = 1;
            openHeading = Giwan_PickOpenDirection((uintptr_t)self, 512, 0);
            *(volatile short *)&data->targetHeading = (short)openHeading;
            self->turnSpeed = 16;
            self->animation = 0;
            Giwan_ClearVelocity(self);
            data->lostSightTimer = 30;
            data->status |= GIWAN_ALERTED;
        case 1:
            self->subPhase = 2;
            self->animation = 20;
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (self->life > 64) {
                    self->step = 3;
                    ENTITY_START_PHASE(self, 1);
                } else {
                    self->step = 1;
                    ENTITY_RESET_PHASE(self);
                }
            }
            break;
    }
    lostSight = Giwan_CountLostSight(self, 768);
    if (lostSight != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    if ((g_frameCounter & 4) != 0) {
        Giwan_SetChildUnitsMode(self, 0);
        return;
    }
    Giwan_SetChildUnitsMode(self, 3);
}

/* 0x800EA980 */
void Giwan_Turn(Actor *self)
{
    g_giwanTurnPhases[self->phase](self);
}

/* 0x800ECAB0 */
void Giwan_ClearVelocity(Actor *self)
{
    ACTOR_DATA(self)->velocity.xy = 0;
    ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
    *(uint32_t *)&self->acceleration = 0;
    *(uint32_t *)&self->acceleration.z = 0;
}

/* 0x800EA584 */
void Giwan_StartSteps(Actor *self)
{
    ENTITY_START_STATE(self, 2);
}

/* 0x800EB24C */
void Giwan_ScaleParts(Actor *self, int scale)
{
    int partIndex;
    uint8_t value[4];
    value[0] = scale;
    value[1] = 64;
    value[2] = scale;
    for (partIndex = 2; partIndex <= 9; partIndex++) {
        SetModelPartScale(self, partIndex, (uint32_t *)value);
    }
}

/* 0x800EC1C8 */
void Giwan_ResetTrackAngle(Actor *self)
{
    GIWAN_DATA(self)->trackAngle = 0;
}

/* 0x800EC18C */
void Giwan_RunCurrentMode(Actor *self)
{
    g_giwanTrackingModes[GIWAN_DATA(self)->modeData.bytes.modeLow](self);
}

/* 0x800EC1D0 */
void Giwan_SwingTrackAngle(Actor *self)
{
    signed char swingPhase;
    signed char trackAngle;
    GiwanData *data = GIWAN_DATA(self);
    switch (data->modeData.bytes.swingPhase) {
        case 0:
        case 2:
        case 4:
            trackAngle = data->trackAngle + 8;
            data->trackAngle = trackAngle;
            if (32 < trackAngle) {
                data->trackAngle = 32;
                data->modeData.bytes.swingPhase++;
                return;
            }
            break;
        case 1:
        case 3:
        case 5:
            trackAngle = (data->trackAngle -= 8);
            if (trackAngle < -32) {
                data->trackAngle = -32;
                data->modeData.bytes.swingPhase++;
                return;
            }
            break;
        case 6:
            swingPhase = data->trackAngle + 8;
            data->trackAngle = swingPhase;
            if (0 < swingPhase) {
                data->trackAngle = 0;
                data->modeData.mode = 0;
            }
    }
}

/* 0x800EC298 */
void Giwan_TrackPlayerAngle(Actor *self)
{
    signed char trackAngle;
    int angleToPlayer;
    uint32_t playerHeading;
    GiwanData *data = GIWAN_DATA(self);
    playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    angleToPlayer = ShortestAngleDelta12((int)self->rotation.heading, (int)playerHeading);
    trackAngle = (signed char)(angleToPlayer >> 4);
    data->trackAngle = trackAngle;
    if (32 < trackAngle) {
        data->trackAngle = 32;
    }
    if (data->trackAngle < -32) {
        data->trackAngle = -32;
    }
}

/* 0x800ECF2C */
void Giwan_RemoveChildUnits(Actor *self)
{
    GiwanData *data = GIWAN_DATA(self);
    uint8_t *unitId;
    int unitsLeft;
    int previousCount;
    Unit *unit;
    unitId = (uint8_t *)&data->units;
    unitsLeft = 3;
    do {
        if (*unitId != 0) {
            unit = g_units + (*unitId - UNIT_FIRST_INDEX);
            if ((unit->flags & ENTITY_ACTIVE) != 0) {
                RemoveUnit(unit);
            }
        }
        unitId++;
        previousCount = unitsLeft;
        unitsLeft--;
    } while (previousCount != 0);
    data->units = 0;
}

/* 0x800ECBB4 */
void Giwan_SmokeWhenHurt(Actor *self)
{
    PartPosition *partPosition;
    if (self->life <= 64) {
        g_randomSeed = ((g_randomSeed << 1) + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
        if (((0x180 >> (g_randomSeed & 0xf)) & 1) != 0) {
            g_randomSeed = ((g_randomSeed << 1) + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
            partPosition = GetModelPartPosition(self, (uint32_t)g_giwanSmokeParts[g_randomSeed & 3]);
            Giwan_SpawnSmoke(partPosition);
        }
    }
}

/* 0x800ECB38 */
void Giwan_SpawnSmoke(const PartPosition *position)
{
    Model *smoke;
    smoke = CreateStageModel();
    if (smoke != 0) {
        smoke->flags = 1;
        smoke->spawnFlags |= 2;
        smoke->type = 3;
        smoke->variant = 0;
        smoke->position.components.x.parts.units = position->x;
        smoke->position.components.y.parts.units = position->y;
        smoke->position.components.z.parts.units = position->z;
        smoke->spawn.settings.spawnSetting = 0;
        smoke->spawn.settings.spawnSetting2 = 0;
        smoke->spawn.values.spawnValue2 = 0xf;
    }
}

/* 0x800ECC54 */
void Giwan_SpawnExplosionBlast(uint8_t kind, int positionX, int positionY, int positionZ)
{
    SceneObject *object;
    object = CreateStageObject();
    if (object != 0) {
        object->flags = 1;
        object->type = 3;
        object->variant = kind;
        object->spawn.settings.spawnSetting2 = 0;
        object->position.components.x.parts.units = positionX;
        object->position.components.y.parts.units = positionY;
        object->position.components.z.parts.units = positionZ;
        object->spawnFlags |= 2;
    }
}

/* 0x800EB38C */
void Giwan_PickTurnTowardPlayer(Actor *self)
{
    int angleToPlayer;
    unsigned playerHeading;
    GiwanData *data = GIWAN_DATA(self);
    playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    angleToPlayer = ShortestAngleDelta12((int)self->rotation.heading, (int)playerHeading);
    if (angleToPlayer + 256U < ANGLE_45) {
        ENTITY_START_PHASE(self, 2);
    } else if (angleToPlayer > 0) {
        ENTITY_START_PHASE(self, 3);
    } else {
        ENTITY_START_PHASE(self, 4);
    }
    data->status |= GIWAN_ALERTED;
    Giwan_ClearVelocity(self);
    g_giwanTurnTowardPlayerPhases[self->phase](self);
}

/* 0x800EB8F0 */
void Giwan_PauseFourFrames(Actor *self)
{
    GiwanData *data = GIWAN_DATA(self);
    if (self->subPhase == 0) {
        self->subPhase = 1;
        data->extra.timer = 4;
    }
    data->status |= GIWAN_HOLD_ANIMATION;
    data->extra.timer--;
    if (data->extra.timer == 0) {
        ENTITY_START_PHASE(self, 6);
    }
}

/* 0x800EB940 */
void Giwan_ReactToHit(Actor *self)
{
    GiwanData *data = GIWAN_DATA(self);
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        data->status |= GIWAN_RESET_LOST_SIGHT;
        g_randomSeed = ((g_randomSeed << 1) + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
        data->hitCooldown = g_giwanHitCooldowns[g_randomSeed & 0xf];
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EBD0C */
void Giwan_CountDownLostSight(Actor *self, int sightRange)
{
    signed char lostSightTimer;
    uint32_t sight;
    GiwanData *data = GIWAN_DATA(self);
    sight = Giwan_CheckSeesPlayer(self, sightRange);
    if ((sight & 0xf) == 0) {
        lostSightTimer = data->lostSightTimer - 1;
        data->lostSightTimer = lostSightTimer;
        if (lostSightTimer == 0) {
            *(volatile signed char *)&data->lostSightTimer = 0;
            self->step = 3;
            ENTITY_RESET_PHASE(self);
            return;
        }
    } else {
        data->lostSightTimer = 30;
    }
}

/* 0x800EBD78 */
uint32_t Giwan_CountLostSight(Actor *self, int sightRange)
{
    signed char lostSightTimer;
    uint32_t sight;
    GiwanData *data = GIWAN_DATA(self);
    sight = Giwan_CheckSeesPlayer(self, sightRange);
    if ((sight & 0xf) == 0) {
        lostSightTimer = data->lostSightTimer - 1;
        data->lostSightTimer = lostSightTimer;
        if (lostSightTimer == 0) {
            data->lostSightTimer = 0;
            return 1;
        }
    } else {
        data->lostSightTimer = 30;
    }
    return 0;
}

/* 0x800EBDD8 */
uint32_t Giwan_CheckSightWhileChasing(Actor *self, int sightRange)
{
    signed char lostSightTimer;
    uint32_t sight;
    GiwanData *data = GIWAN_DATA(self);
    sight = Giwan_CheckSeesPlayer(self, sightRange);
    if (((sight & GIWAN_PLAYER_NEAR) != 0) && (data->hitCooldown == 0)) {
        self->step = 5;
        *(volatile uint16_t *)(&self->phase) = 0;
        data->status &= ~GIWAN_SKIP_ATTACK_PAUSE;
        return 1;
    }
    if (64 < self->life) {
        if ((sight & 0x4f) != 0) {
            lostSightTimer = data->lostSightTimer - 1;
            data->lostSightTimer = lostSightTimer;
            if (lostSightTimer == 0) {
                self->step = 2;
                ENTITY_START_PHASE(self, 1);
                return 0xffffffff;
            }
        } else {
            data->lostSightTimer = 60;
        }
    }
    return 0;
}

/* 0x800EA590 */
void Giwan_RunStep(Actor *self)
{
    int result;
    GiwanData *data = GIWAN_DATA(self);
    short *velocityZ = (short *)&self->velocity.z;
    self->tint = ENTITY_TINT_NORMAL;
    if (self->moveHeading != 0) {
        self->moveHeading--;
    }
    if (((data->status & GIWAN_NO_DAMAGE) == 0) && (result = Giwan_TakeDamage(self), result != 0)) {
        return;
    }
    g_giwanActionSteps[self->step](self);
    MoveEntityLocal((struct EntityBody *)self, (int)self->velocity.x, (int)self->velocity.y, (int)*velocityZ);
    self->velocity.y += self->acceleration.y;
    *velocityZ += self->acceleration.z;
    if (data->hitCooldown != 0) {
        data->hitCooldown--;
    }
    result = Giwan_MoveWithCollision(self);
    if ((result != 0) && ((data->wallHits & GIWAN_HIT_WALL) != 0)) {
        data->status |= GIWAN_BLOCKED;
    }
}

/* 0x800EA698 */
void Giwan_WalkForward(Actor *self)
{
    GiwanData *data = GIWAN_DATA(self);
    if (self->phase == 0) {
        ENTITY_START_PHASE(self, 1);
        self->animation = 2;
        Giwan_ClearVelocity(self);
        self->velocity.z = -128;
        *(uint32_t *)&self->pitchSpeed = 0;
        data->extra.timer = 3;
        data->status &= ~(GIWAN_BLOCKED | GIWAN_ALERTED | GIWAN_TURNING_TO_PLAYER);
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        data->extra.timer--;
    }
    if ((data->extra.timer == 0) || ((data->status & GIWAN_BLOCKED) != 0)) {
        Giwan_ClearVelocity(self);
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    Giwan_CountDownLostSight(self, 512);
}

/* 0x800EC784 */
void Giwan_AddAttackHitSphere(Actor *self, short *center, uint32_t radius)
{
    radius = (int)radius >> 2 | 0x680000;
    AddHitSphere(center, HIT_RECORD_DATA(self), (uint32_t)self->index << 24 | radius,
                 g_entityStats[self->type][self->statsRow].attackDamage |
                     (HIT_NO_DANGER_WARNING | HIT_ATTACK | HIT_KNOCKDOWN));
}

/* 0x800EC894 */
uint32_t Giwan_StrikeMapPiece(Actor *self, short *strikePoint, uint32_t damage, int line)
{
    uint32_t piece;
    int result;
    int life;
    EntityPosition start;
    result = 0;
    piece = GetEntityCollisionGroup(self->index);
    start.x.value = (int)*strikePoint << 16;
    start.y.value = (int)strikePoint[1] << 16;
    start.z.value = (int)strikePoint[2] << 16;
    piece = TestLineMapCollision(&start, &start, g_giwanStrikeLines[line], piece);
    if ((int)piece < 0) {
        QueueMapPieceHit(piece, damage | 0x30000);
        life = GetMapPieceLife(piece);
        if (life > 0) {
            if ((int)(short)life > (int)damage) {
                result = 1;
            }
        } else {
            result = -1;
        }
    }
    return result;
}

/* 0x800EA76C */
void Giwan_ChasePlayer(Actor *self)
{
    unsigned int flags;
    uint32_t playerHeading;
    Player *player = &g_player;
    GiwanData *data = GIWAN_DATA(self);
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            self->animation = 3;
            Giwan_ClearVelocity(self);
            self->velocity.z = -384;
            flags = data->status;
            if ((flags & GIWAN_RESET_LOST_SIGHT) != 0) {
                data->lostSightTimer = 60;
                flags &= ~GIWAN_RESET_LOST_SIGHT;
            }
            flags |= GIWAN_ALERTED;
            flags &= ~GIWAN_BLOCKED;
            GIWAN_DATA(self)->modeData.mode = 2;
            data->status = flags;
            Giwan_SetChildUnitsMode(self, 0);
        case 1:
            ENTITY_START_PHASE(self, 2);
            g_randomSeed = ((g_randomSeed << 1) + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
            data->extra.timer = (uint16_t)(uint8_t)g_giwanChaseLoopCounts[g_randomSeed & 7];
        case 2:
            playerHeading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, playerHeading, 32);
            if ((((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) && --data->extra.timer == 0) {
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 3:
            ENTITY_START_PHASE(self, 3);
            g_randomSeed = ((g_randomSeed << 1) + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
            data->extra.timer = (uint16_t)(uint8_t)g_giwanPauseLoopCounts[g_randomSeed & 7];
        case 4:
            if ((((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) && --data->extra.timer == 0) {
                ENTITY_START_PHASE(self, 1);
            }
    }
    Giwan_CheckSightWhileChasing(self, 768);
    if ((data->status & GIWAN_BLOCKED) != 0) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EA9BC */
void Giwan_TurnToOpenDirection(Actor *self)
{
    int angle;
    int turnAngle;
    GiwanData *data = GIWAN_DATA(self);
    switch (self->subPhase) {
        case 0:
            self->subPhase = 1;
            turnAngle = Giwan_PickOpenDirection((uintptr_t)self, (data->status & GIWAN_BLOCKED) != 0 ? 1024 : 512, 0);
            data->targetHeading = (short)turnAngle;
            self->turnSpeed = 24;
            self->animation = 1;
            Giwan_ClearVelocity(self);
            data->status &= ~(GIWAN_ALERTED | GIWAN_TURNING_TO_PLAYER);
        case 1:
            self->subPhase = 2;
            data->modeData.mode = 1;
        case 2:
            if (data->modeData.bytes.modeLow == 0) {
                self->subPhase = 3;
                Giwan_CountDownLostSight(self, 768);
                return;
            }
            break;
        case 3:
            self->subPhase = 4;
            self->animation = 2;
        case 4:
            angle = data->targetHeading;
            turnAngle = (int)self->turnSpeed;
            angle = TurnEntityTowardNoSnap((struct EntityBody *)self, angle, turnAngle);
            angle += turnAngle;
            turnAngle *= 2;
            turnAngle = (uint32_t)turnAngle < (uint32_t)angle;
            if (turnAngle == 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
    Giwan_CountDownLostSight(self, 768);
}

/* 0x800EADC0 */
void Giwan_TurnTowardPlayer(Actor *self)
{
    uint32_t stillTurning;
    GiwanData *data = GIWAN_DATA(self);
    switch (self->subPhase) {
        case 0:
            self->subPhase = 1;
            self->animation = 1;
            data->modeData.mode = 1;
            Giwan_ClearVelocity(self);
            data->status |= GIWAN_TURNING_TO_PLAYER;
        case 1:
            stillTurning = Giwan_GetTurnTowardPlayer(self, 768);
            if ((stillTurning == 0) || (data->modeData.bytes.modeLow == 0)) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    if ((g_frameCounter & 4) != 0) {
        Giwan_SetChildUnitsMode(self, 0);
    } else {
        Giwan_SetChildUnitsMode(self, 3);
    }
}

/* 0x800EAED0 */
void Giwan_CallUnits(Actor *self)
{
    GiwanData *data = GIWAN_DATA(self);
    switch (self->subPhase) {
        case 0:
            self->subPhase = 1;
            *(volatile uint8_t *)(&self->animation) = 0xb;
            data->modeData.mode = 2;
            Giwan_ClearVelocity(self);
            if (data->units == 0) {
                Giwan_SpawnChildUnits(self);
            }
            data->status |= GIWAN_ALERTED | GIWAN_RESET_LOST_SIGHT;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800EA29C */
void UpdateGiwan(Actor *self)
{
    GiwanData *data = GIWAN_DATA(self);
    EntityPosition *position;
    uint16_t *sharedWork;
    if ((data->status & GIWAN_HOLD_ANIMATION) == 0) {
        self->previousAnimation = self->animation;
    }
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    data->status &= ~GIWAN_HOLD_ANIMATION;
    g_giwanStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        Giwan_RunCurrentMode(self);
        if ((data->status & GIWAN_HOLD_ANIMATION) == 0) {
            if (self->animation == self->previousAnimation) {
                AdvancePrimaryAnimationFrame(self);
            } else {
                SetPrimaryAnimationFrame(self, (uint32_t)self->animation, (uint32_t)data->animationFrame);
                data->animationFrame = 0;
            }
            sharedWork = *g_sharedWorkHalves;
            sharedWork[1] += (int)((uint32_t)(uint8_t)data->trackAngle << 24) >> 20;
            UpdateAnimationRootTransform(self);
        }
        Giwan_SetHitShapes(self);
        Giwan_SmokeWhenHurt(self);
        AddShadow((struct EntityBody *)self, 192, 352, 0);
        if (((signed char)self->animationEvents & 0x80) != 0) {
            position = &self->position.coordinates;
            PlaySoundAt(SOUND_GIWAN_STEP, position);
            StartCameraShakeAt(2560, 512, 256, 2048, position);
        }
    }
}

/* 0x800ECAC4 */
void Giwan_ResetScale(Actor *self)
{
    self->scale.z = 512;
    self->scale.y = 512;
    self->scale.x = 512;
}

/* 0x80100AA4 */
uint8_t g_giwanChaseLoopCounts[8] = { 3, 4, 3, 5, 3, 5, 3, 4 };

/* 0x80100AAC */
uint8_t g_giwanPauseLoopCounts[8] = { 1, 2, 1, 2, 2, 1, 3, 1 };

/* 0x80100AF8 */
uint8_t g_giwanHitCooldowns[16] = { 30, 30, 30, 30, 60, 30, 60, 30, 60, 30, 60, 30, 30, 30, 30, 30 };

/* 0x80100B38 */
uint8_t g_giwanSmokeParts[4] = { 0, 1, 1, 0 };

/* 0x80100A64 */
CollisionShape g_giwanCollisionShape = { -250, 250, -300, 0, -250, 250 };

/* 0x800ECAD8 */
uint32_t Giwan_GetTurnTowardPlayer(Actor *self, uint32_t tolerance)
{
    int angleToPlayer;
    uint32_t playerHeading;
    playerHeading = GetHeadingTo(&g_playerEntity.position.coordinates, &self->position.coordinates);
    angleToPlayer = ShortestAngleDelta12((int)self->rotation.heading, (int)playerHeading);
    if (angleToPlayer + tolerance <= tolerance * 2) {
        return 0;
    }
    return tolerance;
}

/* 0x800EC7F4 */
int Giwan_MoveWithCollision(Actor *self)
{
    uint16_t floorHeight;
    int collision;
    uint32_t moveResult;
    GiwanData *data = GIWAN_DATA(self);
    data->wallHits = 0;
    collision = TestEntityMapCollision((EntityBody *)self);
    if (collision < 0) {
        if ((int32_t)(self->mapCollision = moveResult = MoveEntityWithMapCollision((EntityBody *)self)) < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((moveResult & COLLISION_WALL) != 0) {
            data->wallHits |= GIWAN_HIT_WALL;
        }
    }
    floorHeight = GetEntityFloorHeight((EntityBody *)self);
    self->position.components.y.parts.units = floorHeight;
    return collision;
}

/* 0x800EB210 */
void Giwan_Attack(Actor *self)
{
    g_giwanTurnTowardPlayerPhases[self->phase](self);
}
