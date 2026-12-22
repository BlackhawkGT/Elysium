#include "angles.h"
#include "bola_calls.h"
#include "bola_shared_fade.h"
#include "bonne_tank_scene_steps.h"
#include "bonne_tank_timing.h"
#include "boss_functions.h"
#include "character_functions.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_helpers.h"
#include "entity_model_parts.h"
#include "entity_variant_dispatch.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "machine_functions.h"
#include "map_piece.h"
#include "map_piece_views.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

uint8_t g_leopordoTurnSpeeds[16] = {
    16, 24, 16, 32, 16, 24, 16, 32, 16, 24, 16, 32, 16, 24, 16, 32,
};

CollisionShape g_bonneTankSceneCollisionShape = { -32, 32, -160, 0, -32, 32 };

uint8_t g_bonneTankFirstAnimations[8] = {
    0, 0, 0, 2, 4, 6, 0, 0,
};

extern ActorFunc g_bonneTankStates[];

extern ActorFunc g_bonneTankSceneVariants[];

extern ActorSceneFunc g_bonneTankVariant4SceneSteps[];

extern ActorSceneFunc g_bonneTankSceneSteps[];

extern ActorSceneFunc g_bonneTankVariant5SceneSteps[];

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
int TurnTurretAndCheckAligned(Actor *self)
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
void Leopordo_TurnToPlayerAfterDelay(Actor *self)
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
                    data->turnSpeed = g_leopordoTurnSpeeds[g_randomSeed & 0xf];
                    ENTITY_START_PHASE(self, 2);
                }
            } else {
                NEXT_RANDOM2();
                data->turnDelay = g_leopordoTurnDelays[g_randomSeed & 0xf];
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

/* 0x800EE434 */
void BonneTank_RunVariant(Actor *self)
{
    ENTITY_HANDLER(self, g_bonneTankSceneVariants, variant)(self);
}

/* 0x800EE644 */
void BonneTank_RunVariant4Scene(Actor *self)
{
    g_bonneTankVariant4SceneSteps[self->step](self, &g_eventScene);
    BonneTank_SpawnRisingSmokeFromPart(self);
}

/* 0x800EE470 */
void BonneTank_RunSceneStep(Actor *self)
{
    g_bonneTankSceneSteps[self->step](self, &g_eventScene);
}

/* 0x800EE6F0 */
void BonneTank_RunStateAndSpawnRisingSmoke(Actor *self)
{
    g_bonneTankVariant5SceneSteps[self->step](self, &g_eventScene);
    BonneTank_SpawnRisingSmokeFromPart(self);
}
