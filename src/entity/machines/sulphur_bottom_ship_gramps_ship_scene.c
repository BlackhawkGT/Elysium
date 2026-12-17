#include "frame_counter.h"
#include "ps1_libgte.h"
#include "sulphur_bottom_scene_steps.h"
#include "sulphur_bottom_ship_variants.h"
#include "angles.h"
#include "animation_playback.h"
#include "callbacks_entity.h"
#include "collision_shape.h"
#include "drache_ships.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "machine_functions.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_views.h"
#include "random.h"
#include "render_data.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "ship_smoke_work.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"

/* 0x800E8C68 */
void UpdateSulphurBottomShip_GrampsShipScene(Actor *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_sulphurBottomShipGrampsShipSceneVariants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        self->velocity.x += self->acceleration.x;
        self->velocity.y += self->acceleration.y;
        self->velocity.z += self->acceleration.z;
        MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, 0, 0);
            return;
        }
        StepPrimaryAnimation(self);
    }
}

/* 0x800E8D7C */
void SulphurBottomShip_GrampsShipScene_CruiseThenStop(Actor *self, EventScene *scene)
{
    int attached;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_sulphurBottomShipGrampsShipSceneCollisionShape;
            ZeroWordRange(&self->data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            self->scale.z = 2048;
            self->scale.y = 2048;
            self->scale.x = 2048;
            self->velocity.z = -47;
            break;
        case 1:
            if (scene->cueTime == 386) {
                self->state = 2;
                self->velocity.z = 0;
                return;
            }
            break;
        case 2:
            break;
    }
}

/* 0x800E9258 */
void UpdateSulphurBottomShip_DeckScene(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_sulphurBottomShipDeckSceneStates[self->state](self, &g_eventScene);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
        return;
    }
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
}

/* 0x800E9390 */
void SulphurBottomShip_AfterForbiddenIsland_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE | ENTITY_NO_FOG | ENTITY_DRAWN_OFF_SCREEN;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->velocity.z = 0;
    self->velocity.y = 0;
    self->velocity.x = 0;
    self->acceleration.z = 0;
    self->acceleration.y = 0;
    self->acceleration.x = 0;
    self->turnSpeed = 0;
    self->pitchSpeed = 0;
    self->turnAcceleration = 0;
    self->pitchAcceleration = 0;
    self->scale.z = 512;
    self->scale.y = 512;
    self->scale.x = 512;
    SulphurBottomShip_RunSceneStepAndAnimate(self);
    ENTITY_START_STATE(self, 1);
}

/* 0x800E932C */
void SulphurBottomShip_DeckScene_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->flags |= ENTITY_VISIBLE | ENTITY_NO_FOG | ENTITY_DRAWN_OFF_SCREEN;
    self->animation = 0;
    self->scale.z = 12288;
    self->scale.y = 12288;
    self->scale.x = 12288;
    self->velocity.z = 0;
    self->velocity.y = 0;
    self->velocity.x = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&SCENE_ACTOR_DATA(self)->faceData.swaps.partSwaps = 0;
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
}

/* 0x800E8FA4 */
void SulphurBottomShip_GrampsShipScene_StayStillLarge(Actor *self)
{
    int attached;
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_sulphurBottomShipGrampsShipSceneCollisionShape;
        ZeroWordRange(&self->data, &self->data.words[7]);
        ENTITY_START_STATE(self, 1);
        self->animation = 0;
        self->previousAnimation = ANIMATION_NONE;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->acceleration.z = 0;
        self->acceleration.y = 0;
        self->acceleration.x = 0;
        self->scale.z = 2048;
        self->scale.y = 2048;
        self->scale.x = 2048;
    }
}

/* 0x800E9044 */
void SulphurBottomShip_GrampsShipScene_StayStill(Actor *self)
{
    int attached;
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_sulphurBottomShipGrampsShipSceneCollisionShape;
        ZeroWordRange(&self->data, &self->data.words[7]);
        ENTITY_START_STATE(self, 1);
        self->animation = 0;
        self->previousAnimation = ANIMATION_NONE;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->acceleration.z = 0;
        self->acceleration.y = 0;
        self->acceleration.x = 0;
        self->scale.z = 512;
        self->scale.y = 512;
        self->scale.x = 512;
    }
}

/* 0x800E90E4 */
void SulphurBottomShip_GrampsShipScene_StayStillHuge(Actor *self)
{
    int attached;
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_sulphurBottomShipGrampsShipSceneCollisionShape;
        ZeroWordRange(&self->data, &self->data.words[7]);
        ENTITY_START_STATE(self, 1);
        self->animation = 0;
        self->previousAnimation = ANIMATION_NONE;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->acceleration.z = 0;
        self->acceleration.y = 0;
        self->acceleration.x = 0;
        self->scale.z = 10240;
        self->scale.y = 10240;
        self->scale.x = 10240;
    }
}

/* 0x800E9184 */
void SulphurBottomShip_GrampsShipScene_Variant5_StayStillHuge(Actor *self)
{
    int attached;
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_sulphurBottomShipGrampsShipSceneCollisionShape;
        ZeroWordRange(&self->data, &self->data.words[7]);
        ENTITY_START_STATE(self, 1);
        self->animation = 0;
        self->previousAnimation = ANIMATION_NONE;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->acceleration.z = 0;
        self->acceleration.y = 0;
        self->acceleration.x = 0;
        self->scale.z = 10240;
        self->scale.y = 10240;
        self->scale.x = 10240;
    }
}

/* 0x800EA234 */
void UpdateSulphurBottomShip_OpeningPart1(Actor *self)
{
    uint8_t *motion;
    int attached;
    motion = self->data.bytes;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    motion[1] = self->animationPose;
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        ZeroWordRange(motion, &self->data.words[7]);
        self->collisionShape = &g_sulphurBottomShipOpeningPart1CollisionShape;
        self->flags |= ENTITY_DRAWN_OFF_SCREEN;
        self->animation = 0;
        self->previousAnimation = ANIMATION_NONE;
        self->airborne = 0;
        *motion = 0;
        motion[1] = 0;
        motion[2] = 0;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->acceleration.z = 0;
        self->acceleration.y = 0;
        self->acceleration.x = 0;
        self->turnSpeed = 0;
        self->pitchSpeed = 0;
        self->turnAcceleration = 0;
        self->pitchAcceleration = 0;
        self->scale.z = 2048;
        self->scale.y = 2048;
        self->scale.x = 2048;
        ENTITY_START_STATE(self, 1);
    }
    g_sulphurBottomShipOpeningPart1Scenes[(signed char)self->spawn.settings.spawnSetting](self, motion, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, motion[2]);
            return;
        }
        if ((*motion & 1) != 0) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, (signed char)motion[1]);
            return;
        }
        StepPrimaryAnimation(self);
    }
}

/* 0x800E9564 */
void SulphurBottomShip_TurnMoveAndSpawnSmokePuff(Actor *self)
{
    switch (self->phase) {
        case 0:
            self->rotation.pitch = 256;
            self->velocity.z = -16;
            self->phase++;
        case 1:
            MoveEntityByRotation((struct EntityBody *)self, 0, 0, self->velocity.z);
            break;
    }
    if ((g_frameCounter & 3) == 0) {
        SulphurBottomShip_SpawnSmokePuffRandomly(self);
    }
}

/* 0x800EA3F0 */
void SulphurBottomShip_OpeningPart1_CruiseOnCues(Actor *self, void *motion, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorCue) {
        case 0:
            if (scene->actorTimeData.actor.actorTime == 0) {
                self->velocity.z = 0;
            }
        case 1:
            if (scene->actorTimeData.actor.actorTime == 0) {
                self->velocity.z = 64;
            }
            if (self->position.components.z.parts.units > 400) {
                if ((g_frameCounter & 1) == 0) {
                    self->rotation.heading++;
                }
            } else if (self->position.components.z.parts.units < -400) {
                if ((g_frameCounter & 3) == 0) {
                    self->rotation.heading++;
                }
            }
            break;
        case 2:
            if (scene->actorTimeData.actor.actorTime == 0) {
                self->rotation.heading = 0;
                self->position.components.x.value = 0;
                self->position.components.z.value = 0x7260000;
                self->velocity.z = 64;
            }
            break;
    }
    if (self->velocity.z != 0) {
        MoveEntityLocal((struct EntityBody *)self, 0, 0, -self->velocity.z);
    }
}

/* 0x800E95F4 */
void SulphurBottomShip_SceneRiseAndSlow(Actor *self)
{
    uint16_t *stateWords;
    uint32_t phase;
    switch (self->phase) {
        case 0:
            self->rotation.pitch = 24;
            self->velocity.y = 896;
            self->acceleration.y = -4;
            self->scale.z = 10240;
            self->scale.y = 10240;
            self->scale.x = 10240;
            self->phase++;
        case 1:
            self->velocity.y += self->acceleration.y;
            if (self->velocity.y < 0) {
                self->velocity.y = 0;
                *(uint16_t *)g_sulphurBottomShipData = 0;
                self->phase++;
            }
            MoveEntityByRotation((struct EntityBody *)self, 0, self->velocity.y, 0);
            ((uint16_t *)g_sulphurBottomShipData)[1] = self->position.components.y.parts.units;
            break;
        case 2:
            stateWords = (uint16_t *)g_sulphurBottomShipData;
            phase = stateWords[0] + 1;
            stateWords[0] = phase;
            self->position.components.y.value = ((uint32_t)(int32_t)rcossin_tbl[(phase << 4) & 0x1ff0] << 7) +
                                                ((uint32_t)(int32_t)((int16_t *)stateWords)[1] << 16);
            break;
    }
}

/* 0x800E8E54 */
void SulphurBottomShip_GrampsShipScene_SpeedOffThenReappear(Actor *self, EventScene *scene)
{
    int attached;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
            } else {
                self->collisionShape = &g_sulphurBottomShipGrampsShipSceneCollisionShape;
                ZeroWordRange(&self->data, &self->data.words[7]);
                ENTITY_START_STATE(self, 1);
                self->previousAnimation = ANIMATION_NONE;
                self->animation = 0;
                self->velocity.z = 0;
                self->velocity.y = 0;
                self->velocity.x = 0;
                self->acceleration.z = 0;
                self->acceleration.y = 0;
                self->acceleration.x = 0;
                self->scale.z = 2048;
                self->scale.y = 2048;
                self->scale.x = 2048;
            }
            return;
        case 1:
            if (scene->cueTime == 33) {
                self->velocity.z = -64;
                self->state++;
                self->acceleration.z = -4;
                return;
            }
            break;
        case 2:
            if (scene->cueTime == 71) {
                self->acceleration.z = 0;
                self->state++;
                return;
            }
            break;
        case 3:
            if (scene->cueTime == 91) {
                FIObjectPlaced(self); /* frame interpolation */
                self->position.components.x.value = 0;
                self->state++;
                FIObjectPlaced(self); /* frame interpolation */
                self->position.components.y.value = -0x2800000;
                self->position.components.z.value = -0x8000000;
                self->rotation.heading = ANGLE_180;
                self->scale.z = 512;
                self->scale.y = 512;
                self->scale.x = 512;
                self->velocity.z = -80;
            }
            break;
        case 4:
            return;
    }
}

/* 0x800E9434 */
void SulphurBottomShip_RunSceneStepAndAnimate(Actor *self)
{
    g_sulphurBottomShipAfterForbiddenIslandSceneSteps[self->variant]
                                                     [(signed char)g_eventScene.actorTimeData.actor.actorCue](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
        return;
    }
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
}

/* 0x800E94DC */
void SulphurBottomShip_MoveAndSpawnSmokePuff(Actor *self)
{
    switch (self->phase) {
        case 0:
            self->velocity.z = -192;
            self->phase++;
        case 1:
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            break;
    }
    if ((g_frameCounter & 1) != 0) {
        SulphurBottomShip_SpawnSmokePuffRandomly(self);
    }
}

/* 0x800E971C */
void SulphurBottomShip_SceneSaveHeight(Actor *self)
{
    if (self->phase == 0) {
        uint16_t *stateWords = (uint16_t *)g_sulphurBottomShipData;
        *stateWords = 0;
        stateWords[1] = self->position.components.y.parts.units;
        self->phase++;
    }
}

/* 0x800E975C */
void SulphurBottomShip_SpawnSmokePuffRandomly(Actor *self)
{
    Unit *effect;
    g_shipSmokeInput.x = -63;
    g_shipSmokeInput.y = (NEXT_RANDOM2() & 0x3f) - 31;
    g_shipSmokeInput.z = ((g_randomSeed >> 6) & 0x7f) + 64;
    RotMatrixYXZ_gte((SVECTOR *)&self->rotation, &g_modelViewMatrix);
    ApplyMatrixSV(&g_modelViewMatrix, &g_shipSmokeInput, &g_shipSmokeRotated);
    effect = CreateCommonUnit();
    if (effect != 0) {
        effect->flags = 1;
        effect->type = 0;
        effect->spawnFlags |= 5;
        effect->variant = 4;
        effect->position.x = (self->position.components.x.parts.units + g_shipSmokeRotated.x) << g_mapScaleShift;
        effect->position.y = (self->position.components.y.parts.units + g_shipSmokeRotated.y) << g_mapScaleShift;
        effect->position.z = (self->position.components.z.parts.units + g_shipSmokeRotated.z) << g_mapScaleShift;
        *(uint16_t *)&effect->spawn.values.spawnValue = ((g_randomSeed >> 13) & 0xf) + 128;
    }
    g_shipSmokeInput.x = 63;
    g_shipSmokeInput.y = (NEXT_RANDOM2() & 0x3f) - 31;
    g_shipSmokeInput.z = ((g_randomSeed >> 6) & 0x7f) + 64;
    RotMatrixYXZ_gte((SVECTOR *)&self->rotation, &g_modelViewMatrix);
    ApplyMatrixSV(&g_modelViewMatrix, &g_shipSmokeInput, &g_shipSmokeRotated);
    effect = CreateCommonUnit();
    if (effect != 0) {
        effect->flags = 1;
        effect->type = 0;
        effect->spawnFlags |= 5;
        effect->variant = 4;
        effect->position.x = (self->position.components.x.parts.units + g_shipSmokeRotated.x) << g_mapScaleShift;
        effect->position.y = (self->position.components.y.parts.units + g_shipSmokeRotated.y) << g_mapScaleShift;
        effect->position.z = (self->position.components.z.parts.units + g_shipSmokeRotated.z) << g_mapScaleShift;
        *(uint16_t *)&effect->spawn.values.spawnValue = ((g_randomSeed >> 13) & 0xf) + 128;
    }
}

#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "game_macros.h"
#include "drache_ships.h"
#include "glyde_drache_drops.h"
#include "random.h"
#include "angles.h"
#include "struct_copies.h"
#include "scene_actors.h"
#include "flag_names.h"
#include "machines_small.h"
#include "servbot_mole.h"
#include "sulphur_bottom_smoke.h"
#include "entity_shadows.h"
#include "effects_small.h"
#include "event_scene_views.h"
#include "scene_entity_functions.h"
#include "opening_character_calls.h"
#include "libgte.h"

/* 0x800E9224 */
void SulphurBottomShip_GrampsShipScene_FallTrailingSmoke(Actor *self)
{
    SulphurBottomSmokeData *frames;
    Unit *effect;
    frames = (SulphurBottomSmokeData *)&self->data;
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_sulphurBottomShipGrampsShipSceneCollisionShape;
            ZeroWordRange(frames, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            self->scale.z = 512;
            self->scale.y = 512;
            self->scale.x = 512;
            frames->frame.value = 0;
            break;
        case 1:
            ENTITY_START_STATE(self, 2);
            self->velocity.y = 64;
            self->velocity.z = -64;
            break;
        case 2:
            break;
    }
    if ((frames->frame.value & 3) == 0) {
        effect = CreateStageUnit();
        if (effect != 0) {
            effect->flags = 1;
            effect->type = 0xf;
            effect->variant = 10;
            effect->position.x = self->position.components.x.parts.units;
            effect->position.y = self->position.components.y.parts.units - 12;
            effect->position.z = self->position.components.z.parts.units - 88;
            if (frames->frame.value & 1) {
                effect->extra.heading =
                    ((frames->frame.halves.low * 0x20 & 0x1ff) - self->rotation.heading) & ANGLE_MASK;
            } else {
                effect->extra.heading =
                    (-self->rotation.heading - (frames->frame.halves.low * 0x20 & 0x1ff)) & ANGLE_MASK;
            }
            effect->spawn.settings.spawnSetting = 1;
            effect->spawn.settings.spawnSetting2 = 4;
            effect->spawn.settings.spawnSetting3 = 0;
            effect->spawn.settings.spawnSetting4 = 0;
        }
    }
    frames->frame.value++;
}

/* 0x800F5484 */
CollisionShape g_sulphurBottomShipGrampsShipSceneCollisionShape = { -32, 32, -32, 32, -32, 32 };

extern ActorFunc g_sulphurBottomShipAfterForbiddenIslandStates[];

/* 0x800E92EC */
void UpdateSulphurBottomShip_AfterForbiddenIsland(Actor *self)
{
    g_sulphurBottomShipData = (uint8_t *)&self->data;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_sulphurBottomShipAfterForbiddenIslandStates[self->state](self);
}
