#include "actor_state_views.h"
#include "angles.h"
#include "bonne_tank_timing.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "leopordo_area_signal.h"
#include "leopordo_move_pattern.h"
#include "leopordo_steps.h"
#include "leopordo_variant.h"
#include "life_and_energy.h"
#include "machine_functions.h"
#include "map_piece_views.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "shop_menu.h"
#include "ps1_libgte.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800EEC64 */
FloorSpot Leopordo_GetCellFloorPosition(Actor *self, short *spot, int searchFloor)
{
    EntityPosition point;
    FloorSpot floor;
    BonneTankData *data = BONNE_TANK_DATA(self);
    int cellZ;
    int cellX;
    const uint8_t *cell;
    uint32_t attribute;
    data->moveEvents &= ~4;
    cellX = (spot[0] + 0x8100) >> 9;
    cellZ = (spot[2] + 0x8100) >> 9;
    cell = (const uint8_t *)&g_mapCells[g_mapCellCountX * (cellZ - g_mapCellMinZ) + (cellX - g_mapCellMinX)];
    attribute = ((const MapCell *)cell)->attribute;
    cell = ((const MapCellData *)cell)->cornerHeights.heights;
    floor.x = (cellX << 9) - 0x8000;
    floor.z = (cellZ << 9) - 0x8000;
    floor.needsFloorHeight = 0;
    floor.y = 0; /* original stack */
    if ((attribute & (MAP_ATTR_NOT_PIECE | MAP_ATTR_TWO_SIDED)) != MAP_ATTR_TWO_SIDED) {
        floor.y = -(cell[2] << 4);
    } else {
        if (searchFloor != 0) {
            /* The search point's height comes from floor.y before anything sets it. */
            point.x.parts.units = floor.x;
            point.y.parts.units = floor.y;
            point.z.parts.units = floor.z;
            floor.y =
                FindFloorHeightAt(&point, self->collisionShape,
                                  self->position.components.y.parts.units - self->previousPosition.y.parts.units, 2);
        } else {
            floor.needsFloorHeight = 1;
        }
        data->moveEvents |= 4;
    }
    ORIGINAL_STACK_FOR(WRITER_LEOPORDO_GROUND, 0x1F800300, ORIGINAL_STACK_HALVES(floor.y, ORIGINAL_STACK(0x1F800300))); /* original stack */
    return floor;
}

/* 0x800EE808 */
int Leopordo_GetGroundPitch(Actor *self, int searchFloor)
{
    uint32_t angle;
    int first;
    int second;
    int value;
    short spot[3];
    FloorSpot front;
    FloorSpot back;
    angle = self->rotation.heading;
    value = (angle >> 6) & 0x3f;
    spot[0] = (g_sinTable64[value] * -192 >> 12) + self->position.components.x.parts.units;
    spot[1] = self->position.components.y.parts.units;
    spot[2] = (g_cosTable64[value] * -192 >> 12) + self->position.components.z.parts.units;
    front = Leopordo_GetCellFloorPosition(self, spot, searchFloor);
    if ((front.needsFloorHeight & (searchFloor ^ 1)) != 0) {
        front.y = spot[1];
    }
    value = ((angle + ANGLE_180) >> 6) & 0x3f;
    spot[0] = (g_sinTable64[value] * -192 >> 12) + self->position.components.x.parts.units;
    spot[1] = self->position.components.y.parts.units;
    spot[2] = (g_cosTable64[value] * -192 >> 12) + self->position.components.z.parts.units;
    back = Leopordo_GetCellFloorPosition(self, spot, searchFloor);
    if ((back.needsFloorHeight & (searchFloor ^ 1)) != 0) {
        back.y = spot[1];
    }
    angle = 0;
    first = front.x - back.x;
    second = front.z - back.z;
    value = SquareRoot0(first * first + second * second);
    first = front.y;
    second = back.y;
    if (first > second) {
        angle = ratan2(first - second, value);
    }
    if (first < second) {
        angle = -ratan2(second - first, value);
    }
    angle &= 0xffff;
    if (front.needsFloorHeight != 0) {
        angle |= 0x80000000;
    }
    return angle;
}

/* 0x800EF490 */
uint8_t *FireLeopordoShotAtPlayer(Actor *self, short pitchBias)
{
    LongVector muzzle;
    EntityRotation aim;
    SceneObject *shot;
    aim.pitch = self->rotation.pitch;
    aim.heading = self->rotation.heading + self->moveHeading;
    aim.roll = self->rotation.roll;
    muzzle = RotateVectorYXZ(&aim, 0, -4096, 3840);
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = 1;
        shot->type = 9;
        shot->variant = 0;
        shot->spawnFlags |= 2;
        shot->position.components.x.value = self->position.components.x.value + muzzle.x;
        shot->position.components.y.value = self->position.components.y.value - 0x1400000;
        shot->position.components.z.value = self->position.components.z.value + muzzle.z;
        shot->rotation.pitch =
            ANGLE_180 - pitchBias - GetPitchTo(&g_player.position.coordinates, &shot->position.coordinates);
        shot->rotation.heading = self->rotation.heading + self->moveHeading + ANGLE_180;
        shot->rotation.roll = 0;
        shot->spawn.values.spawnValue = 0x2d;
        shot->spawn.values.spawnValue2 = g_entityStats[self->type][self->variant].shotDamage;
    }
    return (uint8_t *)shot;
}

extern void (*g_leopordoStates[])(Actor *);

/* 0x800ED240 */
void UpdateLeopordo(Actor *self)
{
    LeopordoMovePatternData *data;
    EntityStats *stats;
    uint8_t status;
    uint32_t noLockOn;
    short hitCenter[3];
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    data = (LeopordoMovePatternData *)&self->data;
    g_leopordoStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) == 0) {
        return;
    }
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, self->animation, 0);
    }
    g_poseParts[1].heading += self->moveHeading;
    if ((data->actionFlags & TANK_RECOIL) != 0) {
        g_poseParts[0].pitch -= 16;
        data->actionFlags &= ~TANK_RECOIL;
    }
    UpdateAnimationRootTransform(self);
    if ((data->actionFlags & TANK_LOB_SHOT) != 0) {
        Leopordo_LobShotAtPlayer(self, data->moveSoundTimer);
    }
    if ((data->actionFlags & TANK_FIRE_SHOT) != 0) {
        FireLeopordoShotAtPlayer(self, data->timedMove);
    }
    data->actionFlags &= ~(TANK_LOB_SHOT | TANK_FIRE_SHOT);
    if ((self->flags & ENTITY_VISIBLE) == 0) {
        return;
    }
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    stats = g_entityStats[self->type] + self->variant;
    hitCenter[0] = self->position.components.x.parts.units;
    hitCenter[1] = self->position.components.y.parts.units - 128;
    hitCenter[2] = self->position.components.z.parts.units;
    status = data->actionFlags;
    noLockOn = ((status & TANK_NO_LOCK_ON) != 0) * HIT_NO_LOCK_ON;
    if ((status & TANK_NO_HIT_SPHERE) == 0) {
        if (self->life >= 0) {
            AddHitSphere(hitCenter, &data->hit,
                         (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) |
                             stats->hitStrength << 9 | 0x30,
                         HIT_BODY);
        } else {
            AddHitSphere(hitCenter, &data->hit,
                         (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) |
                             stats->hitStrength << 9 | 0x30,
                         HIT_TOUCH);
        }
        QueueCollisionProbe(self, 1, -1, stats->contactDamage | HIT_BODY);
    }
}

/* 0x800EF67C */
void SpawnTankTreadEffectsAt(int x, int y, int z)
{
    uint32_t zone;
    uint32_t seed;
    Unit *effect;
    EntityPosition point;
    point.x.parts.units = x;
    point.y.parts.units = y;
    point.z.parts.units = z;
    zone = GetMapCellZone(&point);
    if ((int)zone < 0) {
        zone = 1;
    }
    effect = CreateCommonUnit();
    if (effect != 0) {
        effect->flags = 3;
        effect->type = 0;
        effect->variant = 7;
        effect->spawnFlags |= 2;
        effect->position.x = x;
        effect->position.y = y;
        effect->position.z = z;
        effect->spawn.values.spawnValue = 160;
    }
    switch (zone) {
        case 0:
            effect = CreateStageUnit();
            if (effect != 0) {
                effect->flags = 1;
                effect->type = 1;
                effect->variant = 1;
                effect->spawnFlags |= 2;
                effect->position.x = x;
                effect->position.y = y;
                effect->position.z = z;
                seed = NEXT_RANDOM2();
                effect->extra.heading = (seed & 0x1f) << 7;
                *(uint32_t *)&effect->spawn.spawnSettings = 0xff409000;
            }
            break;
        case 1:
        case 4:
            effect = CreateCommonUnit();
            if (effect != 0) {
                effect->flags = 3;
                effect->type = 0;
                effect->variant = 6;
                effect->spawnFlags |= 2;
                effect->position.x = x;
                effect->position.y = y;
                effect->position.z = z;
                effect->spawn.values.spawnValue = 128;
                return;
            }
            break;
    }
}

extern uint8_t g_leopordoShotPauses[4];

/* 0x800EDE38 */
void Leopordo_SlowToStopAndChooseState(Actor *self)
{
    BonneTankData *data;
    uint32_t random;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    data = BONNE_TANK_DATA(self);
    switch (self->phase) {
        case 0:
            data->turretMode = 1;
            data->moveFlags = (data->moveFlags & 0x3e) | 1;
            self->acceleration.z = -8;
            data->actionFlags = 0;
            random = NEXT_RANDOM2();
            data->turnSide ^= random & 1;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (ApproachHorizontalSpeed((struct EntityBody *)self, 0) != 0) {
                self->velocity.z = 0;
                data->moveFlags &= ~(TANK_TOP_SPEED_CLIMBING | TANK_TOP_SPEED_DESCENDING);
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            if (data->turretMode == 0) {
                data->shotsLeft = 3;
                ENTITY_START_PHASE(self, 3);
            }
            break;
        case 3:
            switch (self->subPhase) {
                case 0:
                    data->turretMode = 0;
                    /* The lob mode shares the move-sound byte; the update reads it when it fires. */
                    data->moveSoundTimer =
                        GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates) <= 1600;
                    data->actionFlags |= TANK_LOB_SHOT;
                    data->targetHeading = self->rotation.heading + self->moveHeading;
                    data->turnSpeed = 4;
                    MovePositionAtHeading(&self->position.coordinates, data->targetHeading, 0, 0, 512);
                    self->subPhase = 1;
                    break;
                case 1:
                    MovePositionAtHeading(&self->position.coordinates, data->targetHeading, 0, 0, -128);
                    if (--data->turnSpeed == 0) {
                        data->turnSpeed = g_leopordoShotPauses[3 - (signed char)data->shotsLeft];
                        self->subPhase = 2;
                        data->turretMode = 7;
                    }
                    break;
                case 2:
                    if (--data->turnSpeed == 0) {
                        data->shotsLeft--;
                        if ((signed char)data->shotsLeft == 0) {
                            random = NEXT_RANDOM2();
                            data->sightDelay = g_leopordoSightDelays[random & 0xf];
                            Leopordo_ChooseStateByDistance(self);
                        } else {
                            self->subPhase = 0;
                        }
                    }
                    break;
            }
            break;
        case 4:
        case 5:
        case 6:
            break;
    }
    if (data->moveEvents & BONNE_TANK_TURRET_AT_LIMIT) {
        random = NEXT_RANDOM2();
        data->sightDelay = g_leopordoSightDelays[random & 0xf];
        Leopordo_ChooseStateByDistance(self);
    }
}

/* 0x800EEA30 */
int Leopordo_GetGroundRoll(Actor *self, int searchFloor)
{
    uint32_t angle;
    int first;
    int second;
    int value;
    short spot[3];
    FloorSpot firstSide;
    FloorSpot secondSide;
    angle = self->rotation.heading;
    value = ((angle + ANGLE_270) >> 6) & 0x3f;
    spot[0] = (g_sinTable64[value] * -192 >> 12) + self->position.components.x.parts.units;
    spot[1] = self->position.components.y.parts.units;
    spot[2] = (g_cosTable64[value] * -192 >> 12) + self->position.components.z.parts.units;
    firstSide = Leopordo_GetCellFloorPosition(self, spot, searchFloor);
    if ((firstSide.needsFloorHeight & (searchFloor ^ 1)) != 0) {
        firstSide.y = spot[1];
    }
    value = ((angle + ANGLE_90) >> 6) & 0x3f;
    spot[0] = (g_sinTable64[value] * -192 >> 12) + self->position.components.x.parts.units;
    spot[1] = self->position.components.y.parts.units;
    spot[2] = (g_cosTable64[value] * -192 >> 12) + self->position.components.z.parts.units;
    secondSide = Leopordo_GetCellFloorPosition(self, spot, searchFloor);
    if ((secondSide.needsFloorHeight & (searchFloor ^ 1)) != 0) {
        secondSide.y = spot[1];
    }
    angle = 0;
    first = firstSide.x - secondSide.x;
    second = firstSide.z - secondSide.z;
    value = SquareRoot0(first * first + second * second);
    first = firstSide.y;
    second = secondSide.y;
    if (first > second) {
        angle = ratan2(first - second, value);
    }
    if (first < second) {
        angle = -ratan2(second - first, value);
    }
    angle &= 0xffff;
    if ((firstSide.needsFloorHeight | secondSide.needsFloorHeight) != 0) {
        angle |= 0x80000000;
    }
    return angle;
}

/* 0x800EE144 */
void Leopordo_PlayAnimationThenChooseState(Actor *self)
{
    BonneTankData *data = BONNE_TANK_DATA(self);
    uint32_t random;
    if (self->phase == 0) {
        data->actionFlags = TANK_NO_RIDING | TANK_IGNORES_DAMAGE;
        data->moveFlags &= ~0xc1;
        random = NEXT_RANDOM2();
        data->turnSide ^= random & 1;
        *(volatile uint8_t *)(&self->animation) = 1;
        ENTITY_START_PHASE(self, 1);
    } else {
        if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
            NEXT_RANDOM2();
            data->sightDelay = g_leopordoSightDelays[g_randomSeed & 0xf];
            Leopordo_ChooseStateByDistance(self);
        }
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
}

/* 0x800EF1E4 */
SceneObject *Leopordo_LobShotAtPlayer(Actor *self, int mode)
{
    EntityPosition pos;
    LongVector muzzle;
    EntityRotation ang;
    SceneObject *shot;
    Unit *launchEffect;
    int aimBits;
    uint32_t seed;
    ang.pitch = self->rotation.pitch;
    ang.heading = self->rotation.heading + self->moveHeading;
    ang.roll = self->rotation.roll;
    muzzle = RotateVectorYXZ(&ang, 0, -4096, -3584);
    pos = g_player.position.coordinates;
    pos.y.parts.units -= 90;
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = 1;
        shot->type = 7;
        shot->variant = 0;
        shot->spawnFlags |= 2;
        shot->position.components.x.value = self->position.components.x.value + muzzle.x;
        shot->position.components.y.value = self->position.components.y.value + muzzle.y;
        shot->position.components.z.value = self->position.components.z.value + muzzle.z;
        shot->rotation.pitch = 0;
        shot->rotation.heading = self->rotation.heading + self->moveHeading;
        shot->rotation.roll = 0;
        if (mode == 0) {
            aimBits = IsOffScreenAndFar(&self->position.coordinates, 0) ? 0 : 0x1552900;
            seed = NEXT_RANDOM2();
            if ((int32_t)((uint32_t)aimBits << (seed & 0x1f)) >= 0) {
                seed = NEXT_RANDOM2();
                pos.x.parts.units += ((int)(seed & 0xf) - 8) * 128;
                seed = NEXT_RANDOM2();
                pos.z.parts.units += ((int)(seed & 0xf) - 8) * 128;
            }
            shot->velocity.x = 0;
            shot->velocity.y = CalcArcSpeedY(&shot->position.coordinates, &pos, 1536, 48, 6000);
            shot->velocity.z = -1536;
        } else {
            shot->velocity.x = 0;
            shot->velocity.y = -256;
            shot->velocity.z = -1024;
        }
        shot->acceleration.y = 48;
        shot->moveHeading = 32;
        shot->spawn.values.spawnValue = g_entityStats[self->type]->attackDamage;
        shot->spawn.values.spawnValue2 = 0xad;
        launchEffect = CreateCommonUnit();
        if (launchEffect != 0) {
            launchEffect->flags = 3;
            launchEffect->type = 0;
            launchEffect->variant = 3;
            launchEffect->spawnFlags |= 2;
            launchEffect->position.x = shot->position.components.x.parts.units;
            launchEffect->position.y = shot->position.components.y.parts.units;
            launchEffect->position.z = shot->position.components.z.parts.units;
            launchEffect->spawn.values.spawnValue = 192;
        }
    }
    return shot;
}

/* 0x800EE240 */
void Leopordo_SettleAndCheckRider(Actor *self)
{
    int playerOnTop;
    BonneTankData *data = BONNE_TANK_DATA(self);
    switch (self->phase) {
        case 0:
            BONNE_TANK_DATA(self)->moveFlags = (BONNE_TANK_DATA(self)->moveFlags & 0x3e) | 1;
            data->actionFlags = TANK_NO_RIDING;
            data->turretMode = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            self->velocity.z += 8;
            if (self->velocity.z >= 0) {
                ENTITY_START_PHASE(self, 2);
                self->velocity.z = 0;
            }
            break;
        case 2:
            break;
    }
    playerOnTop = IsPlayerStandingOnEntity(self);
    if (playerOnTop == 0) {
        NEXT_RANDOM2();
        data->sightDelay = g_leopordoSightDelays[g_randomSeed & 0xf];
        Leopordo_ChooseStateByDistance(self);
    }
}

/* 0x800EDC80 */
void Leopordo_ChooseStateByDistance(Actor *self)
{
    int distanceToPlayer;
    distanceToPlayer = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    if (distanceToPlayer > 6000) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        return;
    }
    if (distanceToPlayer > 1600) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
        return;
    }
    self->step = 2;
    ENTITY_RESET_PHASE(self);
}

/* 0x800ED808 */
void Leopordo_ResetWithRandomTiming(Actor *self)
{
    uint8_t turnDelay;
    BonneTankData *data = BONNE_TANK_DATA(self);
    self->animation = 0;
    self->velocity.x = 0;
    self->velocity.y = 0;
    self->velocity.z = 0;
    self->acceleration.x = 0;
    self->acceleration.z = -8;
    self->pitchSpeed = 4;
    self->pitchAcceleration = 2;
    self->turnSpeed = 8;
    self->turnAcceleration = 0;
    NEXT_RANDOM2();
    data->sightDelay = g_leopordoSightDelays[g_randomSeed & 0xf];
    NEXT_RANDOM2();
    turnDelay = g_leopordoTurnDelays[g_randomSeed & 0xf];
    data->moveMode = 1;
    data->turnDelay = turnDelay;
    data->turnSide = NEXT_RANDOM2() & 1;
    data->shootingState = 0;
    data->moveFlags &= ~0xc1;
}

/* 0x800EE328 */
void Leopordo_WaitForAreaSignal(Actor *self)
{
    BonneTankData *data = BONNE_TANK_DATA(self);
    if (self->phase == 0) {
        Leopordo_ResetWithRandomTiming(self);
        data->actionFlags |= TANK_NO_LOCK_ON;
        ENTITY_START_PHASE(self, 1);
    }
    if ((((g_attackClaimFlagsStorage.frames.current | g_attackClaimFlagsStorage.frames.previous) >>
          (signed char)self->spawn.settings.spawnSetting) &
         1) != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800ED6DC */
void Leopordo_RunStep(Actor *self)
{
    int result;
    BonneTankData *data = BONNE_TANK_DATA(self);
    if ((data->actionFlags & TANK_NO_RIDING) == 0) {
        result = IsPlayerStandingOnEntity(self);
        if (result != 0) {
            self->step = 6;
            ENTITY_RESET_PHASE(self);
        }
    }
    if ((data->actionFlags & TANK_IGNORES_DAMAGE) == 0) {
        result = TakeHitDamage(self);
        switch (result) {
            case 1:
                self->step = 5;
                ENTITY_RESET_PHASE(self);
                break;
            case 2:
                ENTITY_START_STATE(self, 2);
                Leopordo_DieOnce(self);
                return;
        }
    }
    g_leopordoSteps[self->step](self);
    Leopordo_TurnTowardPlayerByMode(self);
    Leopordo_MoveAndFollowGround(self);
    TurnTowardTargetAngles(self);
}

/* 0x800ED5C8 */
void Leopordo_RunVariantAndSmoke(Actor *self)
{
    Model *smoke;
    uint32_t random;
    g_leopordoVariants[self->variant](self);
    if (self->life < (short)self->maxLife >> 2 && (g_frameCounter & 7) == 0 &&
        (random = NEXT_RANDOM2(), (short)(0x2bc4 << ((uint8_t)random & 0xf)) < 0)) {
        smoke = CreateStageModel();
        if (smoke != 0) {
            smoke->flags = 1;
            smoke->type = 3;
            smoke->variant = 0;
            smoke->spawnFlags |= 2;
            smoke->position.components.x.value = self->position.components.x.value;
            smoke->position.components.y.value = self->position.components.y.value - WORLD_UNITS(128);
            smoke->position.components.z.value = self->position.components.z.value;
            smoke->spawn.settings.spawnSetting = 0;
            smoke->spawn.settings.spawnSetting2 = 0;
            smoke->spawn.values.spawnValue2 = 7;
        }
    }
}

/* 0x800ED4C8 */
void Leopordo_Init(Actor *self)
{
    if (AttachEntityModelVariant(self, &g_leopordoModels[self->variant]) == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = g_entityStats[self->type][self->variant].life << 2;
    self->life = self->maxLife;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->moveHeading = 0;
    self->collisionShape = g_leopordoCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->touchedEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    *(signed char *)&self->parts[2].display |= PART_HIDDEN;
    UpdateMotionVectorState(self);
    ENTITY_START_STATE(self, 1);
    *(signed char *)&self->parts[2].display |= PART_HIDDEN;
}

/* 0x800EE728 */
uint32_t Leopordo_MoveAndFollowGround(Actor *self)
{
    BonneTankData *data = BONNE_TANK_DATA(self);
    short entityFloorHeight;
    int mapContact;
    uint32_t result;
    data->moveEvents &= ~BONNE_TANK_HIT_WALL;
    g_originalStackWriter = WRITER_LEOPORDO_MOVE; /* original stack */
    mapContact = TestEntityMapCollision((EntityBody *)self);
    if (mapContact < 0) {
        result = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)result < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((result & 0xf00) != 0) {
            data->moveEvents |= BONNE_TANK_HIT_WALL;
        }
    }
    entityFloorHeight = GetEntityFloorHeight((EntityBody *)self);
    g_originalStackWriter = WRITER_LEOPORDO_GROUND; /* original stack */
    self->position.components.y.parts.units = entityFloorHeight + 16;
    if ((data->actionFlags & TANK_IGNORES_SLOPE) == 0) {
        result = Leopordo_GetGroundPitch(self, 0);
        data->groundPitch = result;
        result = Leopordo_GetGroundRoll(self, 0);
        data->groundRoll = result;
    } else {
        result = Leopordo_GetGroundPitch(self, 1);
        data->groundPitch = result;
    }
    g_originalStackWriter = 0; /* original stack */
    return 0;
}

/* 0x800EDA8C */
void Leopordo_IdleUntilPlayerNear(Actor *self)
{
    int distanceToPlayer;
    Player *player = &g_player;
    Leopordo_TurnToPlayerAfterDelay(self);
    distanceToPlayer = GetDistanceXZ(&self->position.coordinates, &player->position.coordinates);
    if (distanceToPlayer < 6000) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800ED7D0 */
void Leopordo_ResetAndIdleUntilPlayerNear(Actor *self)
{
    Leopordo_ResetWithRandomTiming(self);
    self->step = 1;
    ENTITY_RESET_PHASE(self);
    Leopordo_IdleUntilPlayerNear(self);
}

/* 0x800EDDAC */
uint32_t Leopordo_SpotPlayerInFront(Actor *self, int distanceToPlayer)
{
    int angleToPlayer;
    uint32_t headingToPlayer;
    BonneTankData *data = BONNE_TANK_DATA(self);
    if (distanceToPlayer < 2048) {
        headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
        angleToPlayer = ShortestAngleDelta12(self->rotation.heading + self->moveHeading + ANGLE_180, headingToPlayer);
        if (angleToPlayer + 512U <= ANGLE_90 && (signed char)data->shootingState == 0) {
            data->shootingState = 1;
            return 1;
        }
    }
    return 0;
}

/* 0x800EDB68 */
void Leopordo_IdleUntilPlayerLeaves(Actor *self)
{
    BonneTankData *data = BONNE_TANK_DATA(self);
    uint32_t random;
    Player *player = &g_player;
    int distanceToPlayer;
    if (self->phase == 0) {
        self->animation = 0;
        data->turretMode = 9;
        data->actionFlags = 0;
        data->moveFlags = (data->moveFlags & 0x3e) | 1;
        data->shootingState = 0;
        ENTITY_START_PHASE(self, 1);
    }
    distanceToPlayer = GetDistanceXZ(&self->position.coordinates, &player->position.coordinates);
    if (distanceToPlayer > 1800) {
        random = NEXT_RANDOM2();
        data->sightDelay = g_leopordoSightDelays[random & 0xf];
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    if ((data->moveEvents & BONNE_TANK_TURRET_AT_LIMIT) != 0) {
        data->shootingState = 0;
        data->turretMode = 8;
    }
    if (data->turretMode == 0) {
        data->turretMode = 9;
    }
    Leopordo_SpotPlayerInFront(self, distanceToPlayer);
    Leopordo_UpdateShooting(self);
}

/* 0x800EE3B0 */
void Leopordo_DieOnce(Actor *self)
{
    if (self->step == 0) {
        Leopordo_Die(self);
    } else {
        DoNothing(self);
    }
}

/* 0x800F1684 */
void Leopordo_Variant1_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = 1;
    self->life = 1;
    self->animation = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_leopordoVariant1CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->touchedEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    *(signed char *)&self->parts[2].display |= PART_HIDDEN;
    UpdateMotionVectorState(self);
    ENTITY_START_STATE(self, 1);
    *(signed char *)&self->parts[2].display |= PART_HIDDEN;
}

/* 0x800F948C */
ActorFunc g_leopordoVariants[1] = { Leopordo_RunStep };

/* 0x800FE814 */
CollisionShape g_leopordoVariant1CollisionShape = { -192, 192, -128, 0, -192, 192 };

extern ActorFunc g_leopordoVariant1States[2];

/* 0x800F1598 */
void UpdateLeopordo_Variant1(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_leopordoVariant1States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            SetPrimaryAnimationFrame(self, self->animation, 0);
        }
        UpdateAnimationRootTransform(self);
    }
}

/* 0x800EDCDC */
uint32_t Leopordo_CanSeePlayer(Actor *self, int distanceToPlayer)
{
    BonneTankData *data = BONNE_TANK_DATA(self);
    int result;
    uint32_t headingToPlayer;
    if (data->sightDelay == 0) {
        if (distanceToPlayer < 6000) {
            headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            result = ShortestAngleDelta12(self->rotation.heading, headingToPlayer);
            if (result + 1536U <= 3072) {
                result = IsOffScreenAndFar(&self->position.coordinates, 0);
                if (result == 0 || (int32_t)(0x15a400U << (NEXT_RANDOM2() & 0x1f)) < 0) {
                    return 1;
                }
            }
        }
    } else {
        data->sightDelay--;
    }
    return 0;
}

/* 0x800EDAE0 */
void Leopordo_WatchForPlayer(Actor *self)
{
    int distanceToPlayer;
    int canSee;
    Player *player = &g_player;
    Leopordo_TurnToPlayerAfterDelay(self);
    distanceToPlayer = GetDistanceXZ(&self->position.coordinates, &player->position.coordinates);
    canSee = Leopordo_CanSeePlayer(self, distanceToPlayer);
    if (canSee != 0) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
    if (distanceToPlayer < 1600) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
    if (distanceToPlayer > 6200) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EEE14 */
void Leopordo_TurnTowardPlayerByMode(Actor *self)
{
    BonneTankData *data = BONNE_TANK_DATA(self);
    Player *player = &g_player;
    int heading;
    signed char turnSpeed;
    int currentAngle;
    short turretAngle;
    switch ((uint8_t)data->turretMode) {
        case 1:
            self->headPitchData.targetHeading =
                GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            heading =
                ShortestAngleDelta12(self->rotation.heading + self->moveHeading, self->headPitchData.targetHeading);
            if (heading == 0) {
                data->turretMode = 0;
                break;
            }
            data->turretTurnSpeed = heading > 0 ? 16 : -16;
            data->turretTurnStep = heading > 0 ? 16 : -16;
            data->turretMode = 2;
        case 2:
            turnSpeed = data->turretTurnSpeed += data->turretTurnStep;
            if ((uint32_t)(turnSpeed + 64) > 128) {
                int clampedSpeed = -64;
                if (turnSpeed > 0) {
                    clampedSpeed = 64;
                }
                data->turretTurnSpeed = clampedSpeed;
            }
            if (TurnTurretAndCheckAligned(self) != 0) {
                data->turretMode = 3;
                data->turretTurnStep = -data->turretTurnStep;
            }
            break;
        case 3:
            self->moveHeading += data->turretTurnSpeed;
            turnSpeed = data->turretTurnSpeed += data->turretTurnStep;
            if ((uint32_t)(turnSpeed + 16) <= 32) {
                data->turretTurnSpeed = 0;
                data->turretMode = 5;
            }
            break;
        case 4:
            self->headPitchData.targetHeading =
                GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
        case 5:
            heading =
                ShortestAngleDelta12(self->rotation.heading + self->moveHeading, self->headPitchData.targetHeading);
            if (heading == 0) {
                data->turretMode = 0;
            } else {
                data->turretTurnSpeed = heading > 0 ? 32 : -32;
                data->turretMode = 6;
                case 6:
                    if (TurnTurretAndCheckAligned(self) != 0) {
                        data->turretTurnStep = self->headPitchData.targetHeading - self->rotation.heading;
                        data->turretMode = 0;
                    }
            }
            break;
        case 7:
            heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            currentAngle = ShortestAngleDelta12(self->rotation.heading + self->moveHeading, heading);
            if ((uint32_t)(currentAngle + 32) > 64) {
                if (currentAngle > 0) {
                    self->moveHeading += 32;
                } else {
                    self->moveHeading -= 32;
                }
            } else {
                self->moveHeading = ShortestAngleDelta12(self->rotation.heading, heading);
            }
            break;
        case 8:
            turretAngle = self->moveHeading;
            currentAngle = turretAngle;
            if ((uint32_t)(currentAngle + 64) > 128) {
                if (currentAngle > 0) {
                    turretAngle -= 64;
                    self->moveHeading = turretAngle;
                } else {
                    turretAngle += 64;
                    self->moveHeading = turretAngle;
                }
            } else {
                self->moveHeading = 0;
                data->turretMode = 0;
            }
            break;
        case 9:
            heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates) + ANGLE_180;
            currentAngle = ShortestAngleDelta12(self->rotation.heading + self->moveHeading, heading);
            if ((uint32_t)(currentAngle + 32) > 64) {
                if (currentAngle > 0) {
                    self->moveHeading += 32;
                } else {
                    self->moveHeading -= 32;
                }
            } else {
                self->moveHeading = ShortestAngleDelta12(self->rotation.heading, heading);
            }
            break;
    }
    data->moveEvents &= ~BONNE_TANK_TURRET_AT_LIMIT;
    if (self->moveHeading > ANGLE_135) {
        self->moveHeading = ANGLE_135;
        data->moveEvents |= BONNE_TANK_TURRET_AT_LIMIT;
    }
    if (self->moveHeading < -ANGLE_135) {
        self->moveHeading = -ANGLE_135;
        data->moveEvents |= BONNE_TANK_TURRET_AT_LIMIT;
    }
}

/* 0x800EF674 */
void Leopordo_UpdateShooting(Actor *self)
{
    LeopordoMovePatternData *data = (LeopordoMovePatternData *)&self->data;
    int patternStart = 0;
    int timing;
    int timedMove;
    signed char duration;
    uint32_t random;
    switch (data->shootingState) {
        case 0:
            break;
        case 1:
            data->shootingState = 2;
            data->shotsLeft = 0;
            data->sightDelay = g_leopordoMoveTimings[patternStart];
        case 2: {
            uint8_t nextDuration;
            if ((data->sightDelay & 3) == 0) {
                timing = (signed char)g_leopordoMoveTimings[patternStart + data->shotsLeft];
                if (IsOffScreenAndFar(&self->position.coordinates, 0) != 0) {
                    timedMove = (-data->sightDelay >> 2) + 8;
                } else {
                    timedMove = ((timing >> 1) - data->sightDelay) >> 2;
                }
                data->timedMove = timedMove;
                data->actionFlags |= TANK_FIRE_SHOT;
            }
            if (--data->sightDelay == 0) {
                nextDuration = g_leopordoMoveTimings[patternStart + ++data->shotsLeft];
                data->shootingState = 3;
                data->sightDelay = nextDuration;
            }
            break;
        }
        case 3:
            if (--data->sightDelay == 0) {
                duration = g_leopordoMoveTimings[patternStart + ++data->shotsLeft];
                data->sightDelay = duration;
                if (duration != 0) {
                    data->shootingState = 2;
                } else {
                    random = NEXT_RANDOM2();
                    duration = g_leopordoSightDelays[random & 0xf];
                    data->sightDelay = duration;
                    data->shootingState = 0;
                }
            }
            break;
    }
}

/* 0x800EE3F0 */
void Leopordo_Die(Actor *self)
{
    Actor *spawnedActor;
    Model *spawnedModel;
    unsigned i;
    BonneTankData *data = BONNE_TANK_DATA(self);
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            self->animation = 1;
            data->turnSpeed = 30;
            i = 1;
            do {
                spawnedModel = CreateCommonModel();
                if (spawnedModel != 0) {
                    spawnedModel->flags = 1;
                    spawnedModel->type = 8;
                    spawnedModel->variant = i;
                    spawnedModel->spawnFlags |= 2;
                    spawnedModel->position.components.x.parts.units = self->position.components.x.parts.units;
                    spawnedModel->position.components.y.parts.units = self->position.components.y.parts.units - 96;
                    spawnedModel->position.components.z.parts.units = self->position.components.z.parts.units;
                    spawnedModel->spawn.values.spawnValue = 192;
                    spawnedModel->spawn.values.spawnValue2 = 30;
                }
            } while (i-- > 0);
            CountEnemyDefeat();
            break;
        case 1:
            break;
        default:
            return;
    }
    if ((data->turnSpeed & 1) != 0) {
        self->tint = 0x4214;
    }
    if (data->turnSpeed < 15) {
        data->actionFlags |= TANK_NO_LOCK_ON;
    }
    if (--data->turnSpeed == 0) {
        ClearCollisionLinksForOwner(self);
        DropPickups(&self->position.coordinates, g_entityStats[self->type][self->variant].dropTable);
        spawnedActor = CreateActor();
        if (spawnedActor != 0) {
            spawnedActor->flags = 1;
            spawnedActor->type = 0xb;
            spawnedActor->subtype = 0;
            spawnedActor->variant = 0;
            spawnedActor->spawnFlags |= 2;
            spawnedActor->position.components.x.value = self->position.components.x.value;
            spawnedActor->position.components.z.value = self->position.components.z.value;
            spawnedActor->position.components.y.parts.units = self->position.components.y.parts.units - 200;
        }
        RemoveActor(self);
    }
}
