#include "frame_counter.h"
#include "machine_master_callbacks.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "collision_shape.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flutter_scene_effects.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "machine_functions.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "player.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_data.h"
#include "sera.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "state_tables.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "zimmerman_glyde_gun.h"
#include "bola_calls.h"
#include "bola_shared_fade.h"
#include "boss_functions.h"
#include "drill_bon.h"
#include "entity_helpers.h"
#include "entity_variant_dispatch.h"
#include "small_actors.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"

/* 0x800E89F4 */
void Flutter_NinoArrival_FlyForward(Actor *self)
{
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -128);
}

/* 0x800E8A1C */
void Flutter_NinoArrival_FlyForwardTurning(Actor *self)
{
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -64);
    self->rotation.heading += 2;
}

/* 0x800E82E0 */
void Flutter_ForbiddenIslandFlight_FlyForward(Actor *self, void *data)
{
    if ((signed char)self->spawn.settings.spawnSetting == 0) {
        MoveEntityLocal((struct EntityBody *)self, 0, 0, -32);
    }
}

/* 0x800EC570 */
void Flutter_OpeningPart2_Variant0(Actor *self)
{
    FlutterSceneData *data;
    int attached;
    data = (FlutterSceneData *)&self->data;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_flutterOpeningPart2CollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            self->airborne = 1;
            data->bobCount = 0;
            data->restY = self->position.components.y.parts.units;
            break;
        case 1:
            self->position.components.y.parts.units =
                (short)(((int)g_sinTable64[((uint8_t)data->bobCount >> 2) & 0x3f] * 32) >> 12) + data->restY;
            data->bobCount++;
            break;
    }
}

/* 0x800EC64C */
void Flutter_OpeningPart2_Variant1(Actor *self, EventScene *scene)
{
    int attached;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_flutterOpeningPart2CollisionShape;
            ZeroWordRange(&self->data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            self->airborne = 1;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            break;
        case 1:
            if (scene->cueTime == 81) {
                self->acceleration.y = -64;
                ENTITY_START_STATE(self, 2);
            }
            break;
        case 2:
            if (self->velocity.y <= -1280) {
                self->acceleration.y = 0;
                ENTITY_START_STATE(self, 3);
            }
            break;
    }
    if (self->acceleration.y != 0) {
        self->velocity.y += self->acceleration.y;
    }
    if (self->velocity.y != 0) {
        MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
    }
}

/* 0x800E7948 */
void Flutter_TalkScenes_SpawnCutsceneBattleEffect(FlutterSceneEffectSpot *spot, uint32_t settings)
{
    Unit *effect;
    effect = CreateStageUnit();
    if (effect != 0) {
        effect->flags = 3;
        effect->type = 0xf;
        effect->variant = 5;
        effect->position.x = spot->x;
        effect->position.y = spot->y;
        effect->position.z = spot->z;
        effect->extra.heading = 2048;
        effect->spawn.settings.spawnSetting = 0;
        effect->spawn.settings.spawnSetting2 = 0x20;
        effect->spawn.settings.spawnSetting3 = (uint8_t)(settings >> 7) & 1;
        effect->spawn.settings.spawnSetting4 = (uint8_t)settings & 0xf;
    }
}

/* 0x800E8260 */
void Flutter_ForbiddenIslandFlight_Init(Actor *self, void *data)
{
    int setting;
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    setting = (signed char)self->spawn.settings.spawnSetting;
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    if (setting == 0) {
        self->scale.x = 64;
        self->scale.y = 64;
        self->scale.z = 64;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->animationPose = 0;
    ENTITY_SET_STATE(self, 1);
}

/* 0x800E88CC */
void Flutter_NinoArrival_Init(Actor *self)
{
    EntityStats *stats;
    int life;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    SetPrimaryAnimationFrameAndUpdate(self, 0, 0);
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = stats->life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->acceleration.y = -1;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_flutterNinoArrivalCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(&self->data, &self->data.words[7]);
    switch (self->variant) {
        case 0:
            break;
        case 1:
            self->scale.z = 160;
            self->scale.y = 160;
            self->scale.x = 160;
            break;
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x800E8A5C */
void Flutter_NinoArrival_SwayDownTrailingSmoke(Actor *self)
{
    uint32_t roll;
    int limit;
    switch (self->phase) {
        case 0:
            self->pitchAcceleration = 256;
            self->acceleration.x = 256;
            ENTITY_START_PHASE(self, 1);
        case 1:
            roll = self->rotation.roll & ANGLE_MASK;
            limit = (short)self->pitchAcceleration;
            self->rotation.roll += self->acceleration.x >> 4;
            if (roll < ANGLE_180) {
                self->acceleration.x -= 16;
            }
            if (roll > ANGLE_180) {
                self->acceleration.x += 16;
            }
            if (self->acceleration.x > limit) {
                self->acceleration.x = (short)limit;
            }
            if (self->acceleration.x < -limit) {
                self->acceleration.x = (short)-limit;
            }
            if ((short)((self->rotation.roll ^ self->previousRotation.roll) & 0x800) != 0) {
                self->pitchAcceleration = (short)self->pitchAcceleration - ((short)self->pitchAcceleration >> 2);
                if ((uint16_t)(self->pitchAcceleration + 64U) < 128) {
                    ENTITY_START_PHASE(self, 2);
                }
            }
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 128, -512);
    if ((g_frameCounter & 3) == 0) {
        Flutter_SpawnSmoke(&self->position.coordinates);
    }
}

/* 0x800E7594 */
void UpdateFlutter_TalkScenes(Actor *self)
{
    int *frames;
    EventScene *scene;
    Unit *effect;
    int frame;
    FlutterSceneEffectSpot spot;
    frames = (int *)&self->data;
    scene = &g_eventScene;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_flutterTalkScenesCollisionShape;
            ZeroWordRange(frames, &self->data.words[7]);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            self->airborne = 1;
            effect = CreateStageUnit();
            if (effect != 0) {
                effect->flags = 3;
                effect->type = 0xf;
                effect->variant = 4;
                effect->position.x = self->position.components.x.parts.units;
                effect->position.y = self->position.components.y.parts.units;
                effect->position.z = self->position.components.z.parts.units;
                effect->extra.heading = self->rotation.heading;
                effect->spawn.settings.spawnSetting = self->index;
                effect->spawn.settings.spawnSetting2 = 1;
                effect->spawn.settings.spawnSetting3 = 0;
                effect->spawn.settings.spawnSetting4 = 0;
            }
            if (scene->cue == 0) {
                ENTITY_START_STATE(self, 1);
                spot = g_flutterTalkScenesEffectSpots[0];
                spot.z = -512;
                Flutter_TalkScenes_SpawnCutsceneBattleEffect(&spot, 0);
            } else {
                ENTITY_START_STATE(self, 2);
                spot = g_flutterTalkScenesEffectSpots[0];
                spot.z = 1024;
                Flutter_TalkScenes_SpawnCutsceneBattleEffect(&spot, 0);
            }
            *(uint32_t *)&self->velocity = 0;
            *(uint32_t *)&self->velocity.z = 0;
            *(uint32_t *)&self->acceleration = 0;
            *(uint32_t *)&self->acceleration.z = 0;
            break;
        case 1:
            switch (self->step) {
                case 0:
                    if (scene->cueTime == 30) {
                        self->velocity.z = -1280;
                        self->acceleration.z = 0;
                        self->step++;
                    }
                    break;
                case 1:
                    if (self->position.components.z.parts.units <= 1792) {
                        self->acceleration.z = 32;
                        self->step++;
                    }
                    break;
                case 2:
                    if (self->velocity.z >= -640) {
                        self->acceleration.z = 0;
                        self->velocity.z = -640;
                        self->step++;
                    }
                    break;
                case 3:
                    if (scene->cue == 0 && scene->cueTime == 127) {
                        FIObjectPlaced(self); /* frame interpolation */
                        self->position.components.z.parts.units = 0;
                        self->acceleration.z = 0;
                        self->velocity.z = 0;
                    }
                    break;
            }
            self->velocity.z += self->acceleration.z;
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            break;
        case 2:
            self->position.components.z.parts.units -= 96;
            break;
    }
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, 0, 0);
        } else {
            StepPrimaryAnimation(self);
        }
        frame = *frames;
        if ((frame & 0x1f) == 0) {
            Flutter_TalkScenes_SpawnCutsceneBattleEffect(&g_flutterTalkScenesEffectSpots[(frame >> 5) & 7],
                                                         ((frame >> 4) & 0xf) | 0x80);
        }
        (*frames)++;
    }
}

/* 0x800E8BB8 */
void Flutter_SpawnSmoke(EntityPosition *spot)
{
    Model *smoke;
    smoke = CreateStageModel();
    if (smoke != 0) {
        smoke->flags = 1;
        smoke->type = 3;
        smoke->subtype = 0;
        smoke->variant = 2;
        smoke->spawnFlags |= 2;
        smoke->position.coordinates = *spot;
        smoke->spawn.settings.spawnSetting = 0;
        smoke->spawn.settings.spawnSetting2 = 0;
        smoke->spawn.values.spawnValue2 = 4;
    }
}

/* 0x800EC4A4 */
void UpdateFlutter_OpeningPart2(Actor *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_flutterOpeningPart2Variants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, 0, 0);
            return;
        }
        StepPrimaryAnimation(self);
    }
}

/* 0x800F5EF4 */
CollisionShape g_flutterOpeningPart2CollisionShape = { -768, 768, -952, 960, -800, 792 };

/* 0x800F2644 */
CollisionShape g_flutterNinoArrivalCollisionShape = { -32, 32, -180, 0, -32, 32 };

/* 0x800E8810 */
void UpdateFlutter_NinoArrival(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_flutterNinoArrivalStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        StepPrimaryAnimation(self);
    }
}

extern ActorFunc g_flutterNinoArrivalVariants[];

/* 0x800E89B8 */
void Flutter_NinoArrival_RunVariant(Actor *self)
{
    ENTITY_HANDLER(self, g_flutterNinoArrivalVariants, variant)(self);
}

extern ActorDataFunc g_flutterForbiddenIslandFlightStates[];

/* 0x800E8198 */
void UpdateFlutter_ForbiddenIslandFlight(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    g_flutterForbiddenIslandFlightStates[self->state](self, &self->data);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, (signed char)self->animationPose);
            return;
        }
        StepPrimaryAnimation(self);
    }
}
