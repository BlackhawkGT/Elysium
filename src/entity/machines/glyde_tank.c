#include "frame_counter.h"
#include "ps1_libgte.h"
#include "position_math_functions.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "glyde_tank_attack_timer.h"
#include "glyde_tank_movement.h"
#include "glyde_tank_player_target.h"
#include "glyde_tank_target_cells.h"
#include "glydes_base_tank.h"
#include "leopordo_steps.h"
#include "machine_functions.h"
#include "machine_hit_state_callbacks.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "rising_smoke_work_views.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_map_setup.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800EFAE4 */
void GlydeTank_PlayMoveSound(Actor *self, GlydeTankData *data)
{
    if (self->velocity.z != 0) {
        if (data->moveSoundTimer == 0) {
            PlaySoundAt(SOUND_TANK_ENGINE, &self->position.coordinates);
            data->moveSoundTimer = 20;
        } else {
            data->moveSoundTimer--;
        }
    } else {
        data->moveSoundTimer = 0;
    }
}

/* 0x800EE2A8 */
void GlydeTank_CheckTargetAhead(Actor *self, int distance)
{
    EntityBody *target;
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    int angleDiff;
    uint32_t heading;
    if (distance < 5000) {
        GlydeTank_FindNearestTarget(self, &target);
        heading = GetHeadingTo(&target->position.coordinates, &self->position.coordinates);
        angleDiff = ShortestAngleDelta12(self->rotation.heading + self->moveHeading, heading);
        if (angleDiff + 512U <= ANGLE_90 && data->attackStage == 0) {
            data->attackStage = 1;
        }
    }
}

/* 0x800EE170 */
void GlydeTank_StopWhileRidden(Actor *self)
{
    int result;
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    switch (self->phase) {
        case 0:
            GLYDE_TANK_DATA(self)->moveFlags = GLYDE_TANK_DATA(self)->moveFlags & 0x3e | 1;
            data->actionFlags = 0x51;
            ENTITY_START_PHASE(self, 1);
        case 1:
            self->velocity.z += 8;
            if (self->velocity.z >= 0) {
                ENTITY_START_PHASE(self, 2);
                self->velocity.z = 0;
            }
            GlydeTank_PlayMoveSound(self, data);
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            break;
        case 2:
            break;
    }
    if ((data->actionFlags & GLYDE_TANK_IGNORES_AREA_ZONES) == 0 &&
        (result = FindAreaZone(&self->position.coordinates)) != 0) {
        CollideEntityWithAreaZone((struct EntityBody *)self, result);
    }
    result = IsPlayerStandingOnEntity(self);
    if (result == 0) {
        NEXT_RANDOM2();
        data->fireTimer = g_glydeTankCooldownTimes[g_randomSeed & 7];
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

void GlydeTank_GlydesBase_State1_Step7(Actor *self)
{
    int result;
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    switch (self->phase) {
        case 0:
            GLYDE_TANK_DATA(self)->moveFlags = GLYDE_TANK_DATA(self)->moveFlags & 0x3e | 1;
            data->actionFlags = 0x51;
            ENTITY_START_PHASE(self, 1);
        case 1:
            self->velocity.z += 8;
            if (self->velocity.z >= 0) {
                ENTITY_START_PHASE(self, 2);
                self->velocity.z = 0;
            }
            GlydeTank_PlayMoveSound(self, data);
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            break;
        case 2:
            break;
    }
    if ((data->actionFlags & GLYDE_TANK_IGNORES_AREA_ZONES) == 0 &&
        (result = FindAreaZone(&self->position.coordinates)) != 0) {
        CollideEntityWithAreaZone((struct EntityBody *)self, result);
    }
    result = IsPlayerStandingOnEntity(self);
    if (result == 0) {
        NEXT_RANDOM2();
        data->fireTimer = g_glydesBaseAGlydeTankCooldownTimes[g_randomSeed & 7];
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EFB48 */
int GlydeTank_FindNearestTarget(Actor *self, EntityBody **target)
{
    int firstDistance;
    int secondDistance;
    int nearest;
    int distance;
    nearest = 32767;
    *target = (EntityBody *)&g_player;
    if (g_eventSceneFlags == 0) {
        distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
        nearest = distance;
    }
    if (IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED) == 0 &&
        (signed char)self->spawn.settings.spawnSetting3 != 0) {
        distance = GetDistanceXZ(
            &self->position.coordinates,
            &g_actors[(signed char)self->spawn.settings.spawnSetting3 - ACTOR_FIRST_INDEX].position.coordinates);
        firstDistance = distance;
        if (g_actors[(signed char)self->spawn.settings.spawnSetting3 - ACTOR_FIRST_INDEX].life < 0) {
            firstDistance = nearest;
        }
    } else {
        firstDistance = nearest;
    }
    if (IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED) == 0 &&
        (signed char)self->spawn.settings.spawnSetting4 != 0) {
        distance = GetDistanceXZ(
            &self->position.coordinates,
            &g_actors[(signed char)self->spawn.settings.spawnSetting4 - ACTOR_FIRST_INDEX].position.coordinates);
        secondDistance = distance;
        if (g_actors[(signed char)self->spawn.settings.spawnSetting4 - ACTOR_FIRST_INDEX].life < 0) {
            secondDistance = nearest;
        }
    } else {
        secondDistance = nearest;
    }
    if (nearest > firstDistance) {
        *target = (EntityBody *)&g_actors[(signed char)self->spawn.settings.spawnSetting3 - ACTOR_FIRST_INDEX];
        nearest = firstDistance;
    }
    if (nearest > secondDistance) {
        *target = (EntityBody *)&g_actors[(signed char)self->spawn.settings.spawnSetting4 - ACTOR_FIRST_INDEX];
        nearest = secondDistance;
    }
    return nearest;
}

/* 0x800EDF30 */
void GlydeTank_TurnQuarterFromTarget(Actor *self)
{
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    EntityBody *target;
    int distance;
    int angleDiff;
    short heading;
    distance = GlydeTank_FindNearestTarget(self, &target);
    if (self->phase == 0) {
        angleDiff = GetHeadingTo(&target->position.coordinates, &self->position.coordinates);
        heading = (uint16_t)self->rotation.heading;
        angleDiff = (heading & ANGLE_MASK) - (angleDiff & ANGLE_MASK);
        if (angleDiff + 2048U > ANGLE_360) {
            angleDiff = (-angleDiff ^ 0xfffU) + 1;
        }
        if (angleDiff > 0) {
            data->targetHeading = heading - ANGLE_90;
        } else {
            data->targetHeading = heading + ANGLE_90;
        }
        data->moveFlags = (data->moveFlags & 0x3e) | 1;
        self->acceleration.z = -8;
        data->actionFlags = 1;
        ENTITY_START_PHASE(self, 1);
    }
    if (TurnAndMoveTowardHeading(self, 160, 24) != 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    if (distance < 6000) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    GlydeTank_CheckTargetAhead(self, distance);
    if ((g_frameCounter & 3) == 0 && self->velocity.z <= -224) {
        GlydeTank_SpawnSmokePuffRing(self);
    }
    GlydeTank_PlayMoveSound(self, data);
}

/* 0x800EEDFC */
void GlydeTank_CheckPlayerAhead(Actor *self, int distance)
{
    EntityBody *target;
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    int angleDiff;
    uint32_t heading;
    if (distance < 5000) {
        GetDistanceToPlayerTarget(self, &target);
        heading = GetHeadingTo(&target->position.coordinates, &self->position.coordinates);
        angleDiff = ShortestAngleDelta12(self->rotation.heading + self->moveHeading, heading);
        if (angleDiff + 512U <= ANGLE_90 && data->attackStage == 0) {
            data->attackStage = 1;
        }
    }
}

/* 0x800EEA84 */
void GlydeTank_GlydesBase_TurnQuarterFromTarget(Actor *self)
{
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    EntityBody *target;
    int distance;
    int angleDiff;
    short heading;
    distance = GetDistanceToPlayerTarget(self, &target);
    if (self->phase == 0) {
        angleDiff = GetHeadingTo(&target->position.coordinates, &self->position.coordinates);
        heading = (uint16_t)self->rotation.heading;
        angleDiff = (heading & ANGLE_MASK) - (angleDiff & ANGLE_MASK);
        if (angleDiff + 2048U > ANGLE_360) {
            angleDiff = (-angleDiff ^ 0xfffU) + 1;
        }
        if (angleDiff > 0) {
            data->targetHeading = heading - ANGLE_90;
        } else {
            data->targetHeading = heading + ANGLE_90;
        }
        data->moveFlags = (data->moveFlags & 0x3e) | 1;
        self->acceleration.z = -8;
        data->actionFlags = 1;
        ENTITY_START_PHASE(self, 1);
    }
    if (TurnAndMoveTowardHeading(self, 160, 24) != 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    if (distance < 6000) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    GlydeTank_CheckPlayerAhead(self, distance);
    if ((g_frameCounter & 3) == 0 && self->velocity.z <= -224) {
        GlydeTank_SpawnSmokePuffRing(self);
    }
    GlydeTank_PlayMoveSound(self, data);
}

/* 0x800EE32C */
uint32_t GlydeTank_IsInsideBounds(const EntityPosition *position)
{
    return ((uint32_t)(position->z.parts.units <= 7680) << 1) | (uint32_t)(position->x.parts.units <= 8192);
}

/* 0x800EEF18 */
void GlydeTank_CountDownRandomTimer(Actor *self)
{
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    uint8_t cooldown;
    signed char current;
    switch (data->attackStage) {
        case 0:
            break;
        case 1:
            data->attackStage = 2;
            NEXT_RANDOM2();
            data->fireTimer = g_glydeTankBurstTimes[g_randomSeed & 7];
        case 2:
            if ((data->fireTimer & 3) == 0) {
                data->fireRequest = 1;
            }
            current = data->fireTimer - 1;
            data->fireTimer = current;
            if (current == 0) {
                NEXT_RANDOM2();
                cooldown = g_glydeTankCooldownTimes[g_randomSeed & 7];
                data->attackStage = 3;
                data->fireTimer = cooldown;
            }
            break;
        case 3:
            current = data->fireTimer - 1;
            data->fireTimer = current;
            if (current != 0) {
                return;
            }
            data->attackStage = 1;
            return;
    }
}

void GlydeTank_UpdateAimState(Actor *self)
{
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    uint8_t cooldown;
    signed char current;
    switch (data->attackStage) {
        case 0:
            break;
        case 1:
            data->attackStage = 2;
            NEXT_RANDOM2();
            data->fireTimer = g_glydesBaseAGlydeTankBurstTimes[g_randomSeed & 7];
        case 2:
            if ((data->fireTimer & 3) == 0) {
                data->fireRequest = 1;
            }
            current = data->fireTimer - 1;
            data->fireTimer = current;
            if (current == 0) {
                NEXT_RANDOM2();
                cooldown = g_glydesBaseAGlydeTankCooldownTimes[g_randomSeed & 7];
                data->attackStage = 3;
                data->fireTimer = cooldown;
            }
            break;
        case 3:
            current = data->fireTimer - 1;
            data->fireTimer = current;
            if (current != 0) {
                return;
            }
            data->attackStage = 1;
            return;
    }
}

/* 0x800EE348 */
uint32_t GlydeTank_PickCellFromTargetZone(Actor *self, EntityBody *target)
{
    uint8_t *cell;
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    cell = g_glydeTankQuadrantCells[GlydeTank_IsInsideBounds(&target->position.coordinates)];
    data->homeCellX = cell[0];
    data->homeCellZ = cell[1];
    return 1;
}

/* 0x800EE1F4 */
void GlydeTank_GlydesBase_WaitRandomTime(Actor *self)
{
    signed char remaining;
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    if (self->phase == 0) {
        self->phase++;
        GlydeTank_ResetSpeedsAndTimers(self);
        data->homeCellX = 32;
        data->homeCellZ = 30;
        return;
    }
    remaining = (signed char)data->waitTimer - 1;
    data->waitTimer = remaining;
    if (remaining == 0) {
        NEXT_RANDOM2();
        data->waitTimer = g_glydeTankWaitTimes[g_randomSeed & 0xf];
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EDFBC */
void GlydeTank_GlydesBase_Fight(Actor *self)
{
    int result;
    uint32_t nearby;
    Model *smoke;
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    if ((data->actionFlags & TANK_NO_RIDING) == 0) {
        result = IsPlayerStandingOnEntity(self);
        if (result != 0) {
            self->step = 7;
            ENTITY_RESET_PHASE(self);
        }
    }
    if ((data->actionFlags & TANK_IGNORES_DAMAGE) == 0) {
        result = TakeHitDamage(self);
        switch (result) {
            case 1:
                self->step = 6;
                ENTITY_RESET_PHASE(self);
                break;
            case 2:
                ENTITY_START_STATE(self, 2);
                GlydeTank_TryDefeatAndSetGameFlag(self);
                return;
        }
    }
    if (self->variant == 0) {
        nearby = FindEntityInNearbyCells((EntityBody *)self, &data->turnSide, 2);
        if (nearby != 0) {
            TurnAndMoveTowardHeading(self, 160, 24);
        }
    }
    g_glydesBaseTankSteps[self->step](self);
    GlydeTank_CollideWithAreaZone(self);
    GlydeTank_UpdateMovementPhase(self);
    GlydeTank_TurnTowardPlayer(self);
    GlydeTank_MoveAlongFloor(self);
    TurnTowardTargetAngles(self);
    if ((data->moveEvents & 5) != 0 && (data->actionFlags & GLYDE_TANK_IGNORES_BUMPS) == 0) {
        self->step = 5;
        ENTITY_RESET_PHASE(self);
    }
    if (self->life < (int16_t)self->maxLife >> 2 && (g_frameCounter & 7) == 0 &&
        (int32_t)(0x2bc40000U << (NEXT_RANDOM2() & 0xf)) < 0) {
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

/* 0x800EEA10 */
void GlydeTank_GlydesBase_ReverseToHomeCell(Actor *self)
{
    int arrived;
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    if (self->phase == 0) {
        data->actionFlags = 1;
        data->moveFlags &= ~0xc1;
        ENTITY_START_PHASE(self, 1);
    }
    GlydeTank_GlydesBase_ChasePlayer(self);
    arrived = GlydeTank_MoveToCellCenter(self, -1, 24);
    if (arrived != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EEBC4 */
void GlydeTank_State1_Step6(Actor *self)
{
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    if (self->phase == 0) {
        data->actionFlags = 0x48;
        data->moveFlags &= ~0xc1;
        data->turnSide ^= NEXT_RANDOM2() & 1;
        self->animation = 1;
        ENTITY_START_PHASE(self, 1);
    } else {
        if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
            NEXT_RANDOM2();
            data->fireTimer = g_glydeTankCooldownTimes[g_randomSeed & 7];
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
}

void GlydeTank_GlydesBase_Flinch(Actor *self)
{
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    if (self->phase == 0) {
        data->actionFlags = 0x48;
        data->moveFlags &= ~0xc1;
        data->turnSide ^= NEXT_RANDOM2() & 1;
        self->animation = 1;
        ENTITY_START_PHASE(self, 1);
    } else {
        if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
            NEXT_RANDOM2();
            data->fireTimer = g_glydesBaseAGlydeTankCooldownTimes[g_randomSeed & 7];
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
}

/* 0x800EE778 */
void GlydeTank_GlydesBase_RetreatFromTarget(Actor *self)
{
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    EntityPosition *position;
    int distance;
    int heading;
    EntityBody *target;
    EntityPosition center;
    GetDistanceToPlayerTarget(self, &target);
    if (self->phase == 0) {
        data->actionFlags = 0;
        data->moveFlags &= ~0xc1;
        ENTITY_START_PHASE(self, 1);
    }
    position = &self->position.coordinates;
    center.x.parts.units = 8192;
    center.z.parts.units = 7680;
    heading = GetHeadingTo(&target->position.coordinates, position);
    distance = GetDistanceXZ(&target->position.coordinates, position);
    if (distance < 768) {
        heading = -heading;
    } else if (distance < GetDistanceXZ(&center, position)) {
        heading += (ShortestAngleDelta12(heading, GetHeadingTo(&center, position)) > 0) ? 1024 : -1024;
        if ((signed char)self->spawn.settings.spawnSetting != 0) {
            heading += ANGLE_180;
        }
    } else {
        GlydeTank_PickCellFromTargetZone(self, target);
        GlydeTank_MoveToCellCenter(self, -1, 24);
    }
    TurnEntityToward((struct EntityBody *)self, heading, 24);
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    GlydeTank_GlydesBase_ChasePlayer(self);
    if (distance > 6000) {
        data->homeCellX = 32;
        data->homeCellZ = 30;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EE6A0 */
void GlydeTank_GlydesBase_ApproachTarget(Actor *self)
{
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    uint32_t heading;
    int distance;
    EntityBody *target;
    EntityPosition center;
    GetDistanceToPlayerTarget(self, &target);
    if (self->phase == 0) {
        data->actionFlags = 0;
        data->moveFlags &= ~0xc1;
        ENTITY_START_PHASE(self, 1);
    }
    /* This center is set, but the approach path never uses it. */
    center.x.parts.units = 8192;
    center.z.parts.units = 7680;
    heading = GetHeadingTo(&target->position.coordinates, &self->position.coordinates);
    distance = GetDistanceXZ(&target->position.coordinates, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, heading, 24);
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    GlydeTank_GlydesBase_ChasePlayer(self);
    if (distance < 4000) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EDEBC */
void GlydeTank_ReturnToHomeCell(Actor *self)
{
    int arrived;
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    if (self->phase == 0) {
        data->actionFlags = 1;
        data->moveFlags &= ~0xc1;
        ENTITY_START_PHASE(self, 1);
    }
    GlydeTank_ChaseNearestTarget(self);
    arrived = GlydeTank_MoveToCellCenter(self, -1, 24);
    if (arrived != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EDC24 */
void GlydeTank_CircleTarget(Actor *self)
{
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    EntityPosition *position;
    int distance;
    int heading;
    EntityBody *target;
    EntityPosition center;
    GlydeTank_FindNearestTarget(self, &target);
    if (self->phase == 0) {
        data->actionFlags = 0;
        data->moveFlags &= ~0xc1;
        ENTITY_START_PHASE(self, 1);
    }
    position = &self->position.coordinates;
    center.x.parts.units = 8192;
    center.z.parts.units = 7680;
    heading = GetHeadingTo(&target->position.coordinates, position);
    distance = GetDistanceXZ(&target->position.coordinates, position);
    if (distance < 768) {
        heading = -heading;
    } else if (distance < GetDistanceXZ(&center, position)) {
        heading += (ShortestAngleDelta12(heading, GetHeadingTo(&center, position)) > 0) ? 1024 : -1024;
        if ((signed char)self->spawn.settings.spawnSetting != 0) {
            heading += ANGLE_180;
        }
    } else {
        GlydeTank_PickCellFromTargetZone(self, target);
        GlydeTank_MoveToCellCenter(self, -1, 24);
    }
    TurnEntityToward((struct EntityBody *)self, heading, 24);
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    GlydeTank_ChaseNearestTarget(self);
    if (distance > 6000) {
        data->homeCellX = 32;
        data->homeCellZ = 30;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EDB4C */
void GlydeTank_ApproachTarget(Actor *self)
{
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    uint32_t heading;
    int distance;
    EntityBody *target;
    EntityPosition center;
    GlydeTank_FindNearestTarget(self, &target);
    if (self->phase == 0) {
        data->actionFlags = 0;
        data->moveFlags &= ~0xc1;
        ENTITY_START_PHASE(self, 1);
    }
    /* This center is set, but the approach path never uses it. */
    center.x.parts.units = 8192;
    center.z.parts.units = 7680;
    heading = GetHeadingTo(&target->position.coordinates, &self->position.coordinates);
    distance = GetDistanceXZ(&target->position.coordinates, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, heading, 24);
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    GlydeTank_ChaseNearestTarget(self);
    if (distance < 4000) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800ED5F8 */
void GlydeTank_Fight(Actor *self)
{
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    int result;
    uint32_t nearby;
    Model *smoke;
    if ((data->actionFlags & TANK_NO_RIDING) == 0) {
        result = IsPlayerStandingOnEntity(self);
        if (result != 0) {
            self->step = 7;
            ENTITY_RESET_PHASE(self);
        }
    }
    if ((data->actionFlags & TANK_IGNORES_DAMAGE) == 0) {
        result = TakeHitDamage(self);
        switch (result) {
            case 1:
                self->step = 6;
                ENTITY_RESET_PHASE(self);
                break;
            case 2:
                ENTITY_START_STATE(self, 2);
                GlydeTank_Defeated(self);
                return;
        }
    }
    nearby = FindEntityInNearbyCells((EntityBody *)self, &data->turnSide, 2);
    if (nearby != 0) {
        TurnAndMoveTowardHeading(self, 160, 24);
    }
    g_glydeTankSteps[self->step](self);
    GlydeTank_CollideWithAreaZone(self);
    GlydeTank_UpdateMovementPhase(self);
    GlydeTank_TurnTowardNearestTarget(self);
    GlydeTank_MoveAndFollowGround(self);
    TurnTowardTargetAngles(self);
    if ((data->moveEvents & 5) != 0 && (data->actionFlags & GLYDE_TANK_IGNORES_BUMPS) == 0) {
        self->step = 5;
        ENTITY_RESET_PHASE(self);
    }
    if (self->life < (int16_t)self->maxLife >> 2 && (g_frameCounter & 7) == 0 &&
        (int32_t)(0x2bc40000U << (NEXT_RANDOM2() & 0xf)) < 0) {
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

/* 0x800EE39C */
void GlydeTank_Defeated(Actor *self)
{
    if (self->step == 0) {
        GlydeTank_Defeat(self);
    } else {
        DoNothing(self);
    }
}

/* 0x800EEEF0 */
void GlydeTank_TryDefeatAndSetGameFlag(Actor *self)
{
    if (self->step == 0) {
        GlydeTank_DefeatAndSetGameFlag(self);
    } else {
        DoNothing(self);
    }
}

/* 0x800EF2F0 */
uint32_t GlydeTank_MoveAlongFloor(Actor *self)
{
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    short floorHeight;
    int collision;
    uint32_t moveResult;
    data->moveEvents &= ~1;
    collision = TestEntityMapCollision(self);
    if (collision < 0) {
        moveResult = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)moveResult < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((moveResult & 0xf00) != 0) {
            data->moveEvents |= 1;
        }
    }
    floorHeight = GetEntityFloorHeight(self);
    self->position.components.y.parts.units = floorHeight + 16;
    return 0;
}

/* 0x800EE2AC */
void GlydeTank_InitMotion(Actor *self)
{
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    uint8_t waitTime;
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
    data->fireTimer = g_glydeTankCooldownTimes[g_randomSeed & 7];
    NEXT_RANDOM2();
    waitTime = g_calbaniaBaseFrontGlydeTankWaitTimes[g_randomSeed & 0xf];
    data->moveMode = 1;
    data->waitTimer = waitTime;
    data->turnSide = NEXT_RANDOM2() & 1;
    data->attackStage = 0;
    data->moveFlags &= ~0xc1;
}

void GlydeTank_ResetSpeedsAndTimers(Actor *self)
{
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    uint8_t waitTime;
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
    data->fireTimer = g_glydesBaseAGlydeTankCooldownTimes[g_randomSeed & 7];
    NEXT_RANDOM2();
    waitTime = g_glydeTankWaitTimes[g_randomSeed & 0xf];
    data->moveMode = 1;
    data->waitTimer = waitTime;
    data->turnSide = NEXT_RANDOM2() & 1;
    data->attackStage = 0;
    data->moveFlags &= ~0xc1;
}

/* 0x80103484 */
ActorFunc g_glydeTankSteps[8] = { GlydeTank_SetHomeCell,       GlydeTank_FaceTargetUntilClose,
                                  GlydeTank_ApproachTarget,    GlydeTank_CircleTarget,
                                  GlydeTank_ReturnToHomeCell,  GlydeTank_TurnQuarterFromTarget,
                                  GlydeTank_State1_Step6, GlydeTank_StopWhileRidden };

#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "map_piece.h"
#include "map_piece_views.h"
#include "tanks.h"

/* 0x800EEC34 */
FloorSpot GlydeTank_GetCellFloorPosition(Actor *self, short *spot, int searchFloor)
{
    EntityPosition point;
    FloorSpot floor;
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    int cellZ;
    int cellX;
    const uint8_t *cell;
    uint32_t attribute;
    data->moveEvents &= ~2;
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
        data->moveEvents |= 2;
    }
    return floor;
}

/* 0x800EE7D8 */
int GlydeTank_GetGroundPitch(Actor *self, int searchFloor)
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
    spot[0] = (short)(g_sinTable64[value] * -192 >> 12) + self->position.components.x.parts.units;
    spot[1] = self->position.components.y.parts.units;
    spot[2] = (short)(g_cosTable64[value] * -192 >> 12) + self->position.components.z.parts.units;
    front = GlydeTank_GetCellFloorPosition(self, spot, searchFloor);
    if ((front.needsFloorHeight & (searchFloor ^ 1)) != 0) {
        front.y = spot[1];
    }
    value = ((angle + ANGLE_180) >> 6) & 0x3f;
    spot[0] = (short)(g_sinTable64[value] * -192 >> 12) + self->position.components.x.parts.units;
    spot[1] = self->position.components.y.parts.units;
    spot[2] = (short)(g_cosTable64[value] * -192 >> 12) + self->position.components.z.parts.units;
    back = GlydeTank_GetCellFloorPosition(self, spot, searchFloor);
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

/* 0x800EEA00 */
int GlydeTank_GetGroundRoll(Actor *self, int searchFloor)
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
    spot[0] = (short)(g_sinTable64[value] * -192 >> 12) + self->position.components.x.parts.units;
    spot[1] = self->position.components.y.parts.units;
    spot[2] = (short)(g_cosTable64[value] * -192 >> 12) + self->position.components.z.parts.units;
    firstSide = GlydeTank_GetCellFloorPosition(self, spot, searchFloor);
    if ((firstSide.needsFloorHeight & (searchFloor ^ 1)) != 0) {
        firstSide.y = spot[1];
    }
    value = ((angle + ANGLE_90) >> 6) & 0x3f;
    spot[0] = (short)(g_sinTable64[value] * -192 >> 12) + self->position.components.x.parts.units;
    spot[1] = self->position.components.y.parts.units;
    spot[2] = (short)(g_cosTable64[value] * -192 >> 12) + self->position.components.z.parts.units;
    secondSide = GlydeTank_GetCellFloorPosition(self, spot, searchFloor);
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

/* 0x800EF4B0 */
void GlydeTank_SpawnSmokePuffRing(Actor *self)
{
    const short *sine = g_sinTable64;
    int groundY = self->position.components.y.parts.units;
    const short *cosine = g_cosTable64;
    uint32_t angleIndex;
    angleIndex = ((uint32_t)(self->rotation.heading + ANGLE_315) >> 6) & 0x3f;
    SpawnTankTreadEffectsAt(self->position.components.x.parts.units + (sine[angleIndex] * -192 >> 12), groundY,
                            self->position.components.z.parts.units + (cosine[angleIndex] * -192 >> 12));
    angleIndex = ((uint32_t)(self->rotation.heading + ANGLE_270) >> 6) & 0x3f;
    groundY = self->position.components.y.parts.units;
    SpawnTankTreadEffectsAt(self->position.components.x.parts.units + (sine[angleIndex] * -192 >> 12), groundY,
                            self->position.components.z.parts.units + (cosine[angleIndex] * -192 >> 12));
    angleIndex = ((uint32_t)(self->rotation.heading + ANGLE_45) >> 6) & 0x3f;
    SpawnTankTreadEffectsAt(self->position.components.x.parts.units + (sine[angleIndex] * -192 >> 12), groundY,
                            self->position.components.z.parts.units + (cosine[angleIndex] * -192 >> 12));
    angleIndex = ((uint32_t)(self->rotation.heading + ANGLE_90) >> 6) & 0x3f;
    SpawnTankTreadEffectsAt(self->position.components.x.parts.units + (sine[angleIndex] * -192 >> 12), groundY,
                            self->position.components.z.parts.units + (cosine[angleIndex] * -192 >> 12));
}

/* 0x800ED204 */
void UpdateGlydeTank(Actor *self)
{
    GlydeTankData *data;
    EntityStats *stats;
    EntityBody *target;
    uint8_t status;
    /* One local holds the random spread, then the pitch bias, then the no-lock-on setting. */
    int value;
    short sphereCenter[3];
    self->previousAnimation = self->animation;
    data = GLYDE_TANK_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    data->fireRequest = 0;
    g_glydeTankStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) == 0) {
        return;
    }
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, self->animation, 0);
    }
    g_poseParts[1].heading += self->moveHeading;
    if ((data->actionFlags & 2) != 0) {
        g_poseParts[0].pitch -= 16;
        data->actionFlags &= ~2;
    }
    UpdateAnimationRootTransform(self);
    GlydeTank_FindNearestTarget(self, &target);
    if (data->fireRequest != 0) {
        value = NEXT_RANDOM2() & 0xf;
        if (IsOffScreenAndFar(&self->position.coordinates, 0) != 0) {
            value = (-(signed char)data->fireTimer >> 2) + 24;
            GlydeTank_SpawnObjectFromPart(self, target, value, 1);
        } else {
            value = ((value - (signed char)data->fireTimer) >> 2) + 16;
            GlydeTank_SpawnObjectFromPart(self, target, value, 0);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) == 0) {
        return;
    }
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    stats = g_entityStats[self->type];
    sphereCenter[0] = self->position.components.x.parts.units;
    sphereCenter[1] = self->position.components.y.parts.units - 128;
    sphereCenter[2] = self->position.components.z.parts.units;
    status = data->actionFlags;
    value = (status & TANK_NO_LOCK_ON) ? HIT_NO_LOCK_ON : 0;
    if ((status & TANK_NO_HIT_SPHERE) == 0) {
        if (self->life >= 0) {
            AddHitSphere(sphereCenter, &data->hit,
                         (uint32_t)self->index << 24 | HIT_CLASS_ENEMY | value | stats->hitStrength << 9 | 0x30,
                         HIT_BODY);
        } else {
            AddHitSphere(sphereCenter, &data->hit,
                         (uint32_t)self->index << 24 | HIT_CLASS_ENEMY | value | stats->hitStrength << 9 | 0x30,
                         HIT_TOUCH);
        }
        QueueCollisionProbe(self, 1, -1, stats->contactDamage | HIT_BODY);
    }
}

/* 0x800EDBC8 */
void UpdateGlydeTank_GlydesBase(Actor *self)
{
    GlydeTankData *data;
    EntityStats *stats;
    EntityBody *target;
    uint8_t status;
    /* One local holds the random spread, then the pitch bias, then the no-lock-on setting. */
    int value;
    short sphereCenter[3];
    self->previousAnimation = self->animation;
    data = GLYDE_TANK_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    data->fireRequest = 0;
    g_glydeTankGlydesBaseStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) == 0) {
        return;
    }
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, self->animation, 0);
    }
    g_poseParts[1].heading += self->moveHeading;
    if ((data->actionFlags & 2) != 0) {
        g_poseParts[0].pitch -= 16;
        data->actionFlags &= ~2;
    }
    UpdateAnimationRootTransform(self);
    GetDistanceToPlayerTarget(self, &target);
    if (data->fireRequest != 0) {
        value = NEXT_RANDOM2() & 0xf;
        if (IsOffScreenAndFar(&self->position.coordinates, 0) != 0) {
            value = (-(signed char)data->fireTimer >> 2) + 24;
            GlydeTank_SpawnObjectFromPart(self, target, value, 1);
        } else {
            value = ((value - (signed char)data->fireTimer) >> 2) + 16;
            GlydeTank_SpawnObjectFromPart(self, target, value, 0);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) == 0) {
        return;
    }
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    stats = g_entityStats[self->type];
    sphereCenter[0] = self->position.components.x.parts.units;
    sphereCenter[1] = self->position.components.y.parts.units - 128;
    sphereCenter[2] = self->position.components.z.parts.units;
    status = data->actionFlags;
    value = (status & TANK_NO_LOCK_ON) ? HIT_NO_LOCK_ON : 0;
    if ((status & TANK_NO_HIT_SPHERE) == 0) {
        if (self->life >= 0) {
            AddHitSphere(sphereCenter, &data->hit,
                         (uint32_t)self->index << 24 | HIT_CLASS_ENEMY | value | stats->hitStrength << 9 | 0x30,
                         HIT_BODY);
        } else {
            AddHitSphere(sphereCenter, &data->hit,
                         (uint32_t)self->index << 24 | HIT_CLASS_ENEMY | value | stats->hitStrength << 9 | 0x30,
                         HIT_TOUCH);
        }
        QueueCollisionProbe(self, 1, -1, stats->contactDamage | HIT_BODY);
    }
}
