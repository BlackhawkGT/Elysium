#include "frame_counter.h"
#include "tanks.h"
#include "angles.h"
#include "bonne_tank_scene_steps.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_helpers.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "machine_functions.h"
#include "menu_data.h"
#include "models_misc.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "bonne_tank_timing.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"

/* 0x800EE748 */
void BonneTank_SpawnRisingSmokeFromPart(Actor *self)
{
    Model *smoke;
    PartPosition *partPosition;
    if ((g_frameCounter & 0xf) == 0 && (int32_t)(0x15a200U << (NEXT_RANDOM2() & 0x1f)) < 0) {
        smoke = CreateStageModel();
        if (smoke != 0) {
            smoke->flags = 1;
            smoke->type = 3;
            smoke->variant = 7;
            smoke->spawnFlags |= 2;
            partPosition = GetModelPartPosition(self, 1);
            smoke->position.components.x.value = (int)partPosition->x << 16;
            smoke->position.components.y.parts.units = partPosition->y - 32;
            smoke->position.components.z.value = (int)partPosition->z << 16;
            smoke->spawn.settings.spawnSetting = 0;
            smoke->spawn.settings.spawnSetting2 = 0;
            smoke->spawn.values.spawnValue2 = 1;
        }
    }
}

/* 0x800EE55C */
void BonneTank_RunVariant3Scene(Actor *self)
{
    g_bonneTankVariant3SceneSteps[self->step](self, &g_eventScene);
    BonneTank_SpawnRisingSmokeFromPart(self);
}

/* 0x800EE5AC */
void BonneTank_PlayVariant3Cues(Actor *self, EventScene *scene)
{
    BonneTankData *data = BONNE_TANK_DATA(self);
    if (self->phase == 0) {
        if (scene->actorTimeData.data.voiceScene.voiceStarted == 0) {
            return;
        }
        self->phase++;
    }
    switch (scene->cueTime) {
        case 415:
            self->animation = 3;
            data->hitData.cue.sceneCueByte = 1;
            data->hitData.cue.unusedCueByte = 0;
            data->hitData.cue.cueTime = 0;
            return;
        case 480:
        case 520:
            self->previousAnimation = ANIMATION_NONE;
            return;
        case 597:
            data->hitData.cue.sceneCueByte = 0;
    }
}

/* 0x800EE4D0 */
void BonneTank_WaitForCue4(Actor *self, EventScene *scene)
{
    if (scene->cue == 4) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EE4F0 */
void BonneTank_PlayCueFaces(Actor *self, EventScene *scene)
{
    int cueTime;
    cueTime = scene->cueTime;
    switch (cueTime) {
        case 1:
            self->animation = 1;
            SetEyesFrame(self, 8);
            break;
        case 4:
            SetEyesFrame(self, 9);
            return;
        case 7:
            SetEyesFrame(self, 10);
            return;
    }
}

/* 0x800EF334 */
int BonneTank_TurnAndCheckAligned(Actor *self)
{
    int turretHeading, targetHeading;
    self->moveHeading += BONNE_TANK_DATA(self)->turretTurnSpeed;
    turretHeading = self->rotation.heading + self->moveHeading;
    targetHeading = self->headPitchData.targetHeading;
    return (unsigned)(ShortestAngleDelta12(turretHeading, targetHeading) + 64) <= 128;
}

/* 0x800EE694 */
void BonneTank_PlayVariant4Cues(Actor *self, EventScene *scene)
{
    if (self->phase == 0) {
        if (scene->actorTimeData.data.voiceScene.voiceStarted == 0) {
            return;
        }
        self->phase++;
    }
    switch (scene->cueTime) {
        case 620:
            self->animation = 5;
            break;
        case 700:
            self->previousAnimation = ANIMATION_NONE;
            return;
    }
}

/* 0x800EDCDC */
uint32_t BonneTank_CanSeePlayer(Actor *self, int distanceToPlayer)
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

/* 0x800EE370 */
void BonneTank_Init(Actor *self)
{
    uint8_t *end;
    int variant;
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    end = (uint8_t *)&self->data.words[7];
    self->animation = g_bonneTankFirstAnimations[self->variant];
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = 1;
    self->life = 1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->collisionShape = &g_bonneTankSceneCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(&self->data, end);
    variant = self->variant;
    if (variant < 6) {
        if (variant >= 3) {
            SetEyesFrame(self, 6);
        }
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x800ED900 */
void BonneTank_TurnToPlayerAfterDelay(Actor *self)
{
    int result;
    uint32_t headingToPlayer;
    BonneTankData *data = BONNE_TANK_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 0;
            data->moveFlags = data->moveFlags & 0x3e | 1;
            self->velocity.z = 0;
            data->actionFlags = 0;
            data->turretMode = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            result = ShortestAngleDelta12(self->rotation.heading, headingToPlayer);
            if (result + 768U >= 1536) {
                if (--data->turnDelay == 0) {
                    data->targetHeading = headingToPlayer;
                    NEXT_RANDOM2();
                    data->turnSpeed = g_bonneTankTurnSpeeds[g_randomSeed & 0xf];
                    ENTITY_START_PHASE(self, 2);
                }
            } else {
                NEXT_RANDOM2();
                data->turnDelay = g_bonneTankTurnDelays[g_randomSeed & 0xf];
            }
            break;
        case 2:
            result = TurnAndMoveTowardHeading(self, 0, data->turnSpeed);
            if (result != 0) {
                ENTITY_START_PHASE(self, 1);
            }
            break;
    }
}

/* 0x800F040C */
void RemoveActorState(Actor *self)
{
    RemoveActor(self);
}

/* 0x800EC604 */
void DrillBon_RemoveActorState(Actor *self)
{
    RemoveActor(self);
}

/* 0x800F0F58 */
void DrillBon_Variant2_RemoveActor(Actor *self)
{
    RemoveActor(self);
}

/* 0x800F5820 */
void Galgalfummi_RemoveActorState(Actor *self)
{
    RemoveActor(self);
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

/* 0x800EE020 */
void HoverGustaff_RemoveActorState(Actor *self)
{
    RemoveActor(self);
}

/* 0x800F03E0 */
void Mammoo_RemoveActorState(Actor *self)
{
    RemoveActor(self);
}

/* 0x800F4EF8 */
void Mammoo_Variant3_RemoveActor(Actor *self)
{
    RemoveActor(self);
}

/* 0x800ED1EC */
void Servbot_CalincaTundra_RemoveActorState(Actor *self)
{
    RemoveActor(self);
}

/* 0x800ED088 */
void Wojigairon_RemoveActorState(Actor *self)
{
    RemoveActor(self);
}

/* 0x800ECC40 */
void Wojigairon_Variant1_RemoveActor(Actor *self)
{
    RemoveActor(self);
}

/* 0x800ECFA8 */
void Wolfon_RemoveActorState(Actor *self)
{
    RemoveActor(self);
}

/* 0x800EDDAC */
uint32_t BonneTank_SpotPlayerInFront(Actor *self, int distanceToPlayer)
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

/* 0x800ED808 */
void BonneTank_ResetWithRandomTiming(Actor *self)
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
    turnDelay = g_bonneTankTurnDelays[g_randomSeed & 0xf];
    data->moveMode = 1;
    data->turnDelay = turnDelay;
    data->turnSide = NEXT_RANDOM2() & 1;
    data->shootingState = 0;
    data->moveFlags &= ~0xc1;
}

uint8_t g_bonneTankTurnSpeeds[16] = {
    16, 24, 16, 32, 16, 24, 16, 32, 16, 24, 16, 32, 16, 24, 16, 32,
};

CollisionShape g_bonneTankSceneCollisionShape = { -32, 32, -160, 0, -32, 32 };

uint8_t g_bonneTankFirstAnimations[8] = {
    0, 0, 0, 2, 4, 6, 0, 0,
};

#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player.h"
#include "state_tables.h"
#include "struct_copies.h"

extern ActorFunc g_bonneTankStates[];

/* 0x800EE270 */
void UpdateBonneTank(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[32];
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_bonneTankStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        if ((self->flags & ENTITY_VISIBLE) != 0) {
            AddShadow((struct EntityBody *)self, 64, 352, 0);
        }
    }
}

#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "map_piece.h"
#include "map_piece_views.h"
#include "tanks.h"
#include "bola_calls.h"
#include "bola_shared_fade.h"
#include "boss_functions.h"
#include "collision_shape.h"
#include "entity_variant_dispatch.h"
#include "scene_entity_functions.h"
#include "character_functions.h"

/* 0x800EEC64 */
FloorSpot BonneTank_GetCellFloorPosition(Actor *self, short *spot, int searchFloor)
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

extern ActorFunc g_bonneTankSceneVariants[];

/* 0x800EE434 */
void BonneTank_RunVariant(Actor *self)
{
    ENTITY_HANDLER(self, g_bonneTankSceneVariants, variant)(self);
}

extern ActorSceneFunc g_bonneTankVariant4SceneSteps[];

/* 0x800EE644 */
void BonneTank_RunVariant4Scene(Actor *self)
{
    g_bonneTankVariant4SceneSteps[self->step](self, &g_eventScene);
    BonneTank_SpawnRisingSmokeFromPart(self);
}

extern ActorSceneFunc g_bonneTankSceneSteps[];

/* 0x800EE470 */
void BonneTank_RunSceneStep(Actor *self)
{
    g_bonneTankSceneSteps[self->step](self, &g_eventScene);
}

extern ActorSceneFunc g_bonneTankVariant5SceneSteps[];

/* 0x800EE6F0 */
void BonneTank_RunStateAndSpawnRisingSmoke(Actor *self)
{
    g_bonneTankVariant5SceneSteps[self->step](self, &g_eventScene);
    BonneTank_SpawnRisingSmokeFromPart(self);
}
