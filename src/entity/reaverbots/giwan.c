#include "angles.h"
#include "audio_state.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"
#include "entity_sight_checks.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "giwan_action_steps.h"
#include "giwan_attack.h"
#include "giwan_children.h"
#include "giwan_controller_steps.h"
#include "giwan_kuruguru.h"
#include "giwan_movement.h"
#include "giwan_phase_dispatch.h"
#include "giwan_sight.h"
#include "giwan_update.h"
#include "hit_record.h"
#include "juraid.h"
#include "libgte.h"
#include "life_and_energy.h"
#include "long_vector_views.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "models_misc.h"
#include "models_props.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "rising_smoke_work_views.h"
#include "scalar_types.h"
#include "scene_event_helpers.h"
#include "scene_objects.h"
#include "sera.h"
#include "shop_menu.h"
#include "ps1_libc.h"
#include "ps1_libgte.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_map_positions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_glyde_gun.h"
#include <INLINE_C.H>
int Giwan_PickOpenDirection(Actor *self, int angleStep, int playerTolerance);


uint32_t Giwan_TakeDamage(Actor *self);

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

signed char g_giwanOpenDirectionSteps[7][4] = {
    /* 0 */ { 1, 1, 1, 1 },
    /* 1 */ { 0, 0, 0, 0 },
    /* 2 */ { 0, 1, 0, 1 },
    /* 3 */ { -1, -1, -1, -1 },
    /* 4 */ { -1, 1, -1, 1 },
    /* 5 */ { 0, -1, 0, -1 },
    /* 6 */ { 1, 0, -1, 0 },
};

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
            openHeading = Giwan_PickOpenDirection(self, 512, 0);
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
            turnAngle = Giwan_PickOpenDirection(self, (data->status & GIWAN_BLOCKED) != 0 ? 1024 : 512, 0);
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

/* 0x800EAAEC */
int Giwan_PickOpenDirection(Actor *self, int angleStep, int playerTolerance)
{
    signed char(*choices)[4];
    int openMask;
    int previousIndex;
    uint32_t random;
    uint32_t angle;
    uint32_t testAngle;
    uint32_t preferred;
    uint32_t choice;
    int i;
    int angleToPlayer;
    short pos[3];
    openMask = 7;
    angle = (uint16_t)self->rotation.heading & ANGLE_MASK;
    pos[0] = self->position.components.x.parts.units;
    pos[1] = self->position.components.y.parts.units - 100;
    pos[2] = self->position.components.z.parts.units;
    testAngle = angle - angleStep;
    i = 2;
    do {
        if (TestMapLineAhead(self, pos, testAngle, 375) < 0) {
            openMask ^= 1 << i;
        }
        testAngle += angleStep;
        previousIndex = i;
        i--;
    } while (previousIndex != 0);
    preferred = 0;
    if (playerTolerance != 0) {
        angleToPlayer = ShortestAngleDelta12(self->rotation.heading,
                                             GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates));
        preferred = 2;
        if (angleToPlayer < -playerTolerance) {
            preferred = 4;
        }
        if (angleToPlayer > playerTolerance) {
            preferred = 1;
        }
    }
    if (openMask != 0) {
        choice = preferred & openMask;
        if (choice != 0) {
            return angle + angleStep * (1 - (choice >> 1));
        }
        choices = g_giwanOpenDirectionSteps;
        openMask--;
        random = g_randomSeed = ((g_randomSeed << 1) + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
        return angle + angleStep * ((signed char *)choices)[(openMask << 2) + (random & 3)];
    }
    return angle + ANGLE_180;
}

/* 0x800ECED0 */
void Giwan_SetChildUnitsMode(Actor *self, uint8_t mode)
{
    uint8_t *unitId;
    Unit *unit;
    int unitsLeft;
    int previousCount;
    unitId = GIWAN_CHILD_UNITS_DATA(self)->unitIds;
    unitsLeft = 3;
    do {
        if (*unitId != 0) {
            unit = g_units + (*unitId - UNIT_FIRST_INDEX);
            if ((unit->flags & ENTITY_ACTIVE) != 0)
                unit->subPhase = mode;
        }
        unitId++;
        previousCount = unitsLeft;
        unitsLeft--;
    } while (previousCount != 0);
}

/* 0x800ECCD4 */
void Giwan_SpawnChildUnits(Actor *self)
{
    int count;
    Unit *unit;
    int16_t *positions;
    uint8_t *unitIds;
    int previousIndex;
    GiwanChildUnitsData *data;
    data = GIWAN_CHILD_UNITS_DATA(self);
    positions = g_giwanUnitPositions;
    unitIds = data->unitIds;
    count = 3;
    do {
        unit = CreateStageUnit();
        if (unit != 0) {
            unit->flags = 1;
            unit->type = 6;
            unit->variant = 1;
            unit->spawnFlags |= 6;
            unit->phase = 6;
            unit->subPhase = 0;
            unit->spawn.owner = (EntityBody *)self;
            unit->position.x = positions[0];
            unit->position.y = positions[1];
            unit->position.z = positions[2];
            unit->extra.part = 1;
            *unitIds = unit->index;
            unitIds++;
            positions += 4;
        } else {
            data->unitIds[count] = 0;
        }
        previousIndex = count;
        count--;
    } while (previousIndex != 0);
}

/* 0x800EBBE4 */
int Giwan_CheckSeesPlayer(Actor *self, int halfAngle)
{
    int result;
    int flags;
    int distance;
    int sightState;
    Player *player = &PLAYER_DATA(&g_player)->player;
    flags = 0;
    result = 1;
    if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading,
                                        GetHeadingTo(&player->position.coordinates, &self->position.coordinates)) +
                   halfAngle) <= (uint32_t)(halfAngle * 2)) {
        result = 2;
        distance = GetDistanceXZ(&self->position.coordinates, &player->position.coordinates);
        if (distance < 5000) {
            result = 0;
            if (distance < 600) {
                flags = GIWAN_PLAYER_NEAR;
            }
            sightState = (signed char)self->spawn.settings.spawnSetting;
            if ((sightState & SIGHT_CHECK_STARTED) == 0) {
                StartSightCheckToPlayer(self, 2, GetModelPartPosition(self, 1), 0x1000020,
                                        &self->spawn.settings.spawnSetting, 8);
                flags |= GIWAN_SIGHT_PENDING;
            } else if ((sightState & SIGHT_CHECK_DONE) != 0) {
                if ((sightState & SIGHT_CHECK_BLOCKED) != 0) {
                    result = 3;
                }
                self->spawn.settings.spawnSetting = 0;
            } else {
                flags |= GIWAN_SIGHT_PENDING;
            }
        }
    }
    return result | flags;
}

/* 0x800EC318 */
void Giwan_SetHitShapes(Actor *self)
{
    uint32_t armHitKind;
    uint32_t armDamage;
    ModelPartMatrixCopy matrix;
    LongVector rotated;
    PaddedShortVector point;
    EntityStats *stats;
    GiwanData *data;
    uint32_t bodyDamage;
    uint32_t bodyHitKind;
    PartPosition *cur;
    PartPosition *partPosition;
    int i;
    bodyHitKind = HIT_BODY;
    stats = &g_entityStats[self->type][self->statsRow];
    data = GIWAN_DATA(self);
    data->hit.flags = 0;
    g_giwanFrontHit = 0;
    bodyDamage = stats->contactDamage;
    if (data->status & GIWAN_STRIKING) {
        armHitKind = HIT_ATTACK | HIT_KNOCKDOWN;
        armDamage = stats->attackDamage;
    } else {
        armHitKind = HIT_BODY;
        armDamage = bodyDamage;
    }
    if (self->life < 0) {
        bodyHitKind = armHitKind = HIT_TOUCH;
    }
    partPosition = GetModelPartPosition(self, 0);
    AddHitSphere(&partPosition->x, &data->hit, self->index << 24 | 0x40002d, bodyHitKind | bodyDamage);
    partPosition = GetModelPartPosition(self, 0xc);
    AddHitSphere(&partPosition->x, &data->hit, self->index << 24 | (HIT_NO_LOCK_ON | 0x400014),
                 bodyHitKind | HIT_NO_DANGER_WARNING | bodyDamage);
    partPosition = GetModelPartPosition(self, 0xf);
    AddHitSphere(&partPosition->x, &data->hit, self->index << 24 | (HIT_NO_LOCK_ON | 0x400014),
                 bodyHitKind | HIT_NO_DANGER_WARNING | bodyDamage);
    cur = GetModelPartPosition(self, 2);
    for (i = 3; i < 5; i++) {
        partPosition = cur;
        cur = GetModelPartPosition(self, i);
        AddHitCapsule(&partPosition->x, 18, &cur->x, 18, &data->hit, self->index << 24 | (HIT_NO_LOCK_ON | 0x401000),
                      bodyHitKind | HIT_NO_DANGER_WARNING | bodyDamage);
    }
    partPosition = cur;
    cur = GetModelPartPosition(self, i);
    AddHitCapsule(&partPosition->x, 18, &cur->x, 18, &data->hit, self->index << 24 | (HIT_NO_LOCK_ON | 0x401000),
                  HIT_NO_DANGER_WARNING | armHitKind | armDamage);
    cur = GetModelPartPosition(self, 6);
    for (i = 7; i < 9; i++) {
        partPosition = cur;
        cur = GetModelPartPosition(self, i);
        AddHitCapsule(&partPosition->x, 18, &cur->x, 18, &data->hit, self->index << 24 | (HIT_NO_LOCK_ON | 0x401000),
                      bodyHitKind | HIT_NO_DANGER_WARNING | bodyDamage);
    }
    partPosition = cur;
    cur = GetModelPartPosition(self, i);
    AddHitCapsule(&partPosition->x, 18, &cur->x, 18, &data->hit, self->index << 24 | (HIT_NO_LOCK_ON | 0x401000),
                  HIT_NO_DANGER_WARNING | armHitKind | armDamage);
    data->status &= ~GIWAN_STRIKING;
    partPosition = GetModelPartPosition(self, 0);
    data->hit.x = partPosition->x;
    data->hit.z = partPosition->z;
    partPosition = GetModelPartPosition(self, 0);
    matrix.copy.v[0] = 4096;
    matrix.copy.v[1] = 0;
    matrix.copy.v[2] = 4096;
    matrix.copy.v[3] = 0;
    matrix.copy.v[4] = 4096;
    matrix.copy.v[5] = 0;
    matrix.copy.v[6] = 0;
    matrix.copy.v[7] = 0;
    RotMatrixY(self->rotation.heading, &matrix.matrix);
    gte_SetRotMatrix(&matrix.matrix);
    gte_SetTransMatrix(&matrix.matrix);
    point.x = 0;
    point.y = 128;
    point.z = 100;
    gte_ldv0(&point);
    gte_rt();
    gte_stlvnl(&rotated);
    point.x = partPosition->x + (short)rotated.x;
    point.y = partPosition->y + (short)rotated.y;
    point.z = partPosition->z + (short)rotated.z;
    AddHitSphere(&point.x, &g_giwanFrontHitRecord.record,
                 self->index << 24 | (HIT_NO_LOCK_ON | HIT_RECORD_ATTACKER_DIRECTION | 0x400014),
                 bodyHitKind | HIT_NO_DANGER_WARNING | bodyDamage);
    g_giwanFrontHitX = point.x;
    g_giwanFrontHitZ = point.z;
}

/* 0x800EBEA0 */
void Giwan_CollapseAndExplode(Actor *self)
{
    GiwanData *data = GIWAN_DATA(self);
    int rem;
    uint32_t random;
    PartPosition *partPosition;
    Model *explosion;
    EntityStats *stats;
    self->tint = ENTITY_TINT_NORMAL;
    switch (self->step) {
        case 0:
            self->step = 1;
        case 1:
            self->step = 2;
            self->animation = 13;
            GIWAN_DATA(self)->modeData.mode = 0;
            Giwan_ClearVelocity(self);
            MoveEntityLocal((struct EntityBody *)self, (int)self->velocity.x, (int)self->velocity.y,
                            (int)self->velocity.z);
            Giwan_MoveWithCollision(self);
            Giwan_SetChildUnitsMode(self, 0);
            CountEnemyDefeat();
            return;
        case 2:
            if ((signed char)self->animationEvents != 0) {
                PlaySoundAt(SOUND_GIWAN_COLLAPSE, &self->position.coordinates);
                StartCameraShakeAt(7680, 768, 512, 4096, &self->position.coordinates);
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 3;
                return;
            }
            break;
        case 3:
            self->step = 4;
            data->targetHeading = 14;
            data->extra.timer = 0;
        case 4:
            if (data->extra.timer++ % 3 == 0) {
                NEXT_RANDOM2();
                partPosition = GetModelPartPosition(self, g_randomSeed & 0xf);
                explosion = CreateCommonModel();
                if (explosion != 0) {
                    explosion->flags = 1;
                    explosion->type = 7;
                    explosion->variant = 0;
                    explosion->spawnFlags |= 2;
                    explosion->position.components.x.parts.units = partPosition->x;
                    explosion->position.components.y.parts.units = partPosition->y;
                    explosion->position.components.z.parts.units = partPosition->z;
                    random = NEXT_RANDOM2();
                    explosion->spawn.values.spawnValue = ((random & 3) << 4) + 0x80;
                    explosion->spawn.values.spawnValue2 = 1;
                    self->tint = 0x421f;
                }
                data->targetHeading--;
                if (data->targetHeading == 0) {
                    self->step = 5;
                    return;
                }
            }
            break;
        case 5:
            explosion = CreateCommonModel();
            if (explosion != 0) {
                explosion->flags = 1;
                explosion->type = 7;
                explosion->spawnFlags |= 2;
                explosion->variant = 1;
                explosion->position = self->position;
                explosion->spawn.values.spawnValue = 0x180;
                explosion->spawn.values.spawnValue2 = 4;
            }
            stats = g_entityStats[self->type];
            stats += self->statsRow;
            DropPickups(&self->position.coordinates, stats->dropTable);
            RemoveActor(self);
    }
}

/* 0x800EAF84 */
void Giwan_RecallUnits(Actor *self)
{
    if (self->subPhase == 0) {
        self->subPhase = 1;
        self->animation = 12;
        Giwan_ClearVelocity(self);
        GIWAN_DATA(self)->status |= GIWAN_ALERTED;
        return;
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        if (GIWAN_DATA(self)->units != 0) {
            Giwan_RemoveChildUnits(self);
        }
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EB9BC */
uint32_t Giwan_SmashMapPieceWithShake(Actor *self, short *spot, int strikeLine)
{
    int smashed;
    smashed = Giwan_StrikeMapPiece(self, spot, 128, strikeLine);
    if ((0 < smashed) && ((self->animationEvents & 8) != 0)) {
        GIWAN_DATA(self)->status |= GIWAN_HOLD_ANIMATION;
        StartCameraShakeAtShortPosition(7680, 768, 512, 4096, spot);
        return 1;
    }
    return 0;
}

/* 0x800EC96C */
uint32_t Giwan_TakeDamage(Actor *self)
{
    GiwanData *data = GIWAN_DATA(self);
    uint32_t hit;
    uint32_t frontHit;
    int result;
    uint32_t damage;
    hit = data->hit.flags;
    frontHit = g_giwanFrontHit;
    damage = 0;
    if (self->moveHeading == 0) {
        if ((hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN)) != 0) {
            if ((hit & HIT_DAMAGE) != 0) {
                PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
                damage = 1;
            }
            if ((data->status & (GIWAN_ALERTED | GIWAN_TURNING_TO_PLAYER)) == 0) {
                self->step = 2;
                ENTITY_START_PHASE(self, 2);
                Giwan_ScaleParts(self, 64);
            }
        }
        if ((frontHit & 0xc0000) != 0) {
            result = ShortestAngleDelta12((int)self->rotation.heading, (int)g_giwanFrontHitRecord.heading);
            if (result + 1024U < 2048) {
                damage += frontHit & HIT_DAMAGE;
                PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
                self->step = 6;
                ENTITY_RESET_PHASE(self);
            }
        }
        if (damage != 0) {
            self->tint = ENTITY_TINT_FLASH;
            result = AddEntityLife(self, -damage);
            if (result != 0) {
                ENTITY_START_STATE(self, 3);
                return 0xffffffff;
            }
            if (((hit | frontHit) & 0x400000) != 0) {
                self->moveHeading = 20;
            }
        }
    }
    return 0;
}

/* 0x800EAE90 */
void Giwan_CallOrRecallUnits(Actor *self)
{
    if (self->phase == 0) {
        Giwan_CallUnits(self);
        return;
    }
    Giwan_RecallUnits(self);
}

/* 0x800EB638 */
void Giwan_StrikeWithAnimation7(Actor *self)
{
    GiwanData *data = GIWAN_DATA(self);
    int cues;
    PartPosition *modelPartPosition;
    uint32_t smashed;
    ShortVector strikePoint;
    cues = (signed char)self->animationEvents;
    if (self->subPhase == 0) {
        self->subPhase = 1;
        self->animation = 7;
    }
    modelPartPosition = GetModelPartPosition(self, 5);
    strikePoint.x = modelPartPosition->x;
    strikePoint.y = modelPartPosition->y + 150;
    strikePoint.z = modelPartPosition->z;
    if ((cues & 1) != 0) {
        Giwan_AddAttackHitSphere(self, &strikePoint.x, 180);
    }
    if ((cues & 2) != 0) {
        Giwan_SpawnExplosionBlast(0x81, modelPartPosition->x, self->position.components.y.parts.units + 16,
                                  modelPartPosition->z);
        PlaySoundAt(SOUND_GIWAN_STRIKE7_BLAST, &self->position.coordinates);
        StartCameraShakeAtShortPosition(7680, 768, 512, 4096, &strikePoint.x);
    }
    if ((cues & 4) != 0) {
        smashed = Giwan_SmashMapPieceWithShake(self, &strikePoint.x, 1);
        if (smashed != 0) {
            ENTITY_START_PHASE(self, 5);
            self->animation = 15;
            data->animationFrame = 65 - self->animationPose;
        }
    }
    Giwan_ReactToHit(self);
}

/* 0x800EB76C */
void Giwan_StrikeWithAnimation17(Actor *self)
{
    GiwanData *data = GIWAN_DATA(self);
    int cues;
    PartPosition *part5Position;
    PartPosition *part9Position;
    uint32_t smashedToo;
    uint32_t smashed;
    cues = (signed char)self->animationEvents;
    if (self->subPhase == 0) {
        self->subPhase = 1;
        data->targetHeading = 0;
        self->animation = 17;
    }
    part5Position = GetModelPartPosition(self, 5);
    part9Position = GetModelPartPosition(self, 9);
    if ((cues & 1) != 0) {
        Giwan_AddAttackHitSphere(self, &part9Position->x, 180);
        data->status |= GIWAN_STRIKING;
        if (data->targetHeading == 0) {
            PlaySoundAt(SOUND_GIWAN_STRIKE17, &self->position.coordinates);
            data->targetHeading = 1;
        }
    }
    if ((cues & 0x10) != 0) {
        Giwan_AddAttackHitSphere(self, &part5Position->x, 180);
    }
    if ((cues & 2) != 0) {
        Giwan_SpawnExplosionBlast(0x81, part9Position->x, self->position.components.y.parts.units + 16,
                                  part9Position->z);
        StartCameraShakeAtShortPosition(7680, 768, 512, 4096, &part9Position->x);
    }
    smashed = 0;
    if ((cues & 4) != 0) {
        smashed = Giwan_SmashMapPieceWithShake(self, &part9Position->x, 1);
    }
    if ((cues & 0x20) != 0) {
        smashedToo = Giwan_SmashMapPieceWithShake(self, &part5Position->x, 1);
        smashed |= smashedToo;
    }
    if (smashed != 0) {
        ENTITY_START_PHASE(self, 5);
        self->animation = 19;
        data->animationFrame = 36 - self->animationPose;
    }
    Giwan_ReactToHit(self);
}

/* 0x800EB2A8 */
void Giwan_ScalePartsAndPause(Actor *self)
{
    GiwanData *data = GIWAN_DATA(self);
    if (self->subPhase == 0) {
        if ((data->status & GIWAN_SKIP_ATTACK_PAUSE) == 0) {
            self->subPhase = 1;
            self->animation = 0;
            Giwan_ScaleParts(self, 64);
            Giwan_ClearVelocity(self);
            data->extra.timer = 30;
        } else {
            ENTITY_START_PHASE(self, 1);
            Giwan_PickTurnTowardPlayer(self);
            data->status &= ~GIWAN_SKIP_ATTACK_PAUSE;
            return;
        }
    }
    Giwan_ScaleParts(self, (data->extra.timer & 1) * 4 + 64);
    data->extra.timer--;
    if (data->extra.timer == 0) {
        Giwan_SetChildUnitsMode(self, 0);
        Giwan_ScaleParts(self, 64);
        ENTITY_START_PHASE(self, 1);
    }
}

/* 0x800EB00C */
void Giwan_AttackOrTurnFromWall(Actor *self)
{
    int flags;
    uint32_t actionChances;
    EntityPosition goal;
    GiwanData *data = GIWAN_DATA(self);
    if (self->phase == 0) {
        data->status |= GIWAN_ALERTED;
        flags = Giwan_CheckSeesPlayer(self, 768) & 0xf;
        if (flags != 0) {
            actionChances = 0xfd77;
            if ((unsigned)GetDistance3D(&self->position.coordinates, &g_player.position.coordinates) > 1000 ||
                flags < 2) {
                actionChances = 0x288;
            }
            if ((actionChances & 1u << (NEXT_RANDOM2() & 0xf)) == 0)
                goto turnAway;
        }
        if (data->hitCooldown == 0) {
            self->step = 5;
            ENTITY_RESET_PHASE(self);
            data->status |= GIWAN_SKIP_ATTACK_PAUSE;
            goto checkSight;
        }
    turnAway:
        flags = self->entityCollision;
        ENTITY_START_PHASE(self, 1);
        self->animation = 3;
        if (flags == 0) {
            flags = self->mapCollision;
        }
        goal.z.value = 0;
        goal.x.value = 0;
        if ((flags & 0x100) != 0) {
            goal.x.value = -0x1000000;
        }
        if ((flags & 0x200) != 0) {
            goal.x.value = 0x1000000;
        }
        if ((flags & 0x400) != 0) {
            goal.z.value = -0x1000000;
        }
        if ((flags & 0x800) != 0) {
            goal.z.value = 0x1000000;
        }
        goal.x.value += self->position.components.x.value;
        goal.z.value += self->position.components.z.value;
        if (ShortestAngleDelta12((int)self->rotation.heading, GetHeadingTo(&goal, &self->position.coordinates)) < 0) {
            self->turnSpeed = -32;
        } else {
            self->turnSpeed = 32;
        }
        data->modeData.mode = 2;
        data->lostSightTimer += 15;
    } else {
        self->rotation.heading += self->turnSpeed;
        if ((data->wallHits & GIWAN_HIT_WALL) == 0) {
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    }
checkSight:
    Giwan_CheckSightWhileChasing(self, 768);
}

/* 0x800EB430 */
void Giwan_StrikeWithAnimation6(Actor *self)
{
    PartPosition *part5Position;
    PartPosition *part9Position;
    int flags;
    struct {
        union {
            MATRIX matrix;
            struct {
                uint32_t firstRowXY;
                uint32_t firstRowZSecondRowX;
                uint32_t secondRowYZ;
                uint32_t thirdRowXY;
                uint32_t thirdRowZSpare;
            } rotationPairs;
        } transform;
        short strikePoint[4];
        int reach[4];
    } work;
    flags = (signed char)self->animationEvents;
    if (self->subPhase == 0) {
        self->subPhase = 1;
        self->animation = 6;
        flags = 0;
    }
    work.transform.rotationPairs.firstRowXY = 4096;
    work.transform.rotationPairs.firstRowZSecondRowX = 0;
    work.transform.rotationPairs.secondRowYZ = 4096;
    work.transform.rotationPairs.thirdRowXY = 0;
    work.transform.rotationPairs.thirdRowZSpare = 4096;
    work.transform.matrix.translation[0] = 0;
    work.transform.matrix.translation[1] = 0;
    work.transform.matrix.translation[2] = 0;
    RotMatrixY(self->rotation.heading, &work.transform.matrix);
    gte_SetRotMatrix(&work.transform.matrix);
    gte_SetTransMatrix(&work.transform.matrix);
    *(int *)work.strikePoint = 0;
    work.strikePoint[2] = -100;
    gte_ldv0(work.strikePoint);
    gte_rt();
    gte_stlvnl(work.reach);
    part5Position = GetModelPartPosition(self, 5);
    part9Position = GetModelPartPosition(self, 9);
    work.strikePoint[0] = (part5Position->x + part9Position->x) >> 1;
    work.strikePoint[1] = part5Position->y;
    work.strikePoint[2] = (part5Position->z + part9Position->z) >> 1;
    work.strikePoint[0] += (short)work.reach[0];
    work.strikePoint[1] += (short)work.reach[1];
    work.strikePoint[2] += (short)work.reach[2];
    if ((flags & 1) != 0) {
        Giwan_AddAttackHitSphere(self, work.strikePoint, 256);
    }
    if ((flags & 2) != 0) {
        Giwan_SpawnExplosionBlast(0x80, work.strikePoint[0], self->position.components.y.parts.units,
                                  work.strikePoint[2]);
        PlaySoundAt(SOUND_GIWAN_STRIKE6_BLAST, &self->position.coordinates);
        StartCameraShakeAtShortPosition(7680, 768, 512, 4096, work.strikePoint);
    }
    if ((flags & 4) != 0) {
        if (Giwan_SmashMapPieceWithShake(self, work.strikePoint, 0) != 0) {
            ENTITY_START_PHASE(self, 5);
            self->animation = 14;
        }
    }
    Giwan_ReactToHit(self);
}

/* 0x800EBA3C */
void Giwan_RecoilFromFrontHit(Actor *self)
{
    int turnLeft;
    uint32_t turnTowardPlayer;
    int turnRate;
    GiwanData *data = GIWAN_DATA(self);
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            data->status |= GIWAN_NO_DAMAGE;
            if ((data->status & GIWAN_ALERTED) == 0) {
                self->animation = 9;
            } else {
                self->animation = 10;
            }
            Giwan_ClearVelocity(self);
            data->modeData.mode = 0;
            Giwan_ScaleParts(self, 64);
            if (data->units == 0) {
                Giwan_SpawnChildUnits(self);
            }
            Giwan_SetChildUnitsMode(self, 0);
            return;
        case 1:
            if ((signed char)self->animationEvents != 0) {
                self->velocity.z = -96;
            } else {
                self->velocity.z = 0;
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                ENTITY_START_PHASE(self, 2);
                data->status &= ~GIWAN_NO_DAMAGE;
                return;
            }
            break;
        case 2:
            ENTITY_START_PHASE(self, 3);
            self->animation = 3;
            data->modeData.mode = 2;
            data->status |= GIWAN_ALERTED | GIWAN_RESET_LOST_SIGHT;
            data->targetHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            self->turnSpeed = 64;
        case 3:
            turnRate = (int)self->turnSpeed;
            turnLeft = TurnEntityToward((struct EntityBody *)self, (int)data->targetHeading, turnRate);
            if (((uint32_t)(turnLeft + turnRate) <= (uint32_t)(turnRate * 2)) ||
                (turnTowardPlayer = Giwan_GetTurnTowardPlayer(self, 768), turnTowardPlayer == 0)) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800ECDD0 */
void Giwan_UpdateChildUnitPositions(Actor *self)
{
    GiwanData *data;
    uint8_t *unitId;
    int16_t *position;
    Unit *unit;
    unsigned unitsLeft;
    unsigned previousCount;
    LongVector rotated;
    data = GIWAN_DATA(self);
    position = g_giwanUnitPositions;
    unitId = GIWAN_CHILD_UNITS_DATA(self)->unitIds;
    unitsLeft = 3;
    do {
        if (*unitId != 0) {
            unit = g_units + (*unitId - UNIT_FIRST_INDEX);
            if ((unit->flags & ENTITY_ACTIVE) != 0) {
                RotateVectorY(&rotated, data->trackAngle * 16, position[0] * 16, position[1] * 16, position[2] * 16);
                unit->position.x = rotated.x >> 16;
                unit->position.y = rotated.y >> 16;
                unit->position.z = rotated.z >> 16;
            }
        }
        position += 4;
        unitId++;
        previousCount = unitsLeft;
        unitsLeft--;
    } while (previousCount != 0);
}
