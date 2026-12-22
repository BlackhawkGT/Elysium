#include "callbacks_entity.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_animation_functions.h"
#include "entity_dispatch.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "guildmaster_dock_dispatch.h"
#include "guildmaster_scene.h"
#include "player.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800E8F80 */
void Guildmaster_NinoArrival_PlayIntroAnimations(Actor *self)
{
    EventScene *scene = &g_eventScene;
    switch (self->phase) {
        case 0:
            self->animation = 3;
            GUILDMASTER_DATA(self)->holdAnimationAtDock = 0;
            if (scene->actorTimeData.data.stage46Event3C.voiceStarted != 0) {
                GUILDMASTER_DATA(self)->holdAnimation = 0;
                self->phase++;
            } else {
                GUILDMASTER_DATA(self)->holdAnimation = 1;
                return;
            }
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            self->animation = 4;
            ENTITY_START_PHASE(self, 2);
            break;
        case 2:
            if (scene->cue != 1) {
                return;
            }
            self->step = 2;
            ENTITY_RESET_PHASE(self);
            break;
    }
}

/* 0x800E9038 */
void Guildmaster_NinoArrival_WalkToCenter(Actor *self)
{
    EventScene *scene = &g_eventScene;
    int distanceXZ;
    EntityPosition target;
    target.z.value = 0;
    target.y.value = 0;
    target.x.value = 0;
    switch (self->phase) {
        case 0:
            self->animation = 1;
            self->rotation.heading = GetHeadingTo(&target, &self->position.coordinates);
            self->phase++;
        case 1:
            MoveEntityLocal((EntityBody *)self, 0, 0, -128);
            distanceXZ = GetDistanceXZ(&self->position.coordinates, &target);
            if (distanceXZ <= 64) {
                self->animation = 2;
                self->phase = 2;
            }
            break;
        case 2:
            if (scene->cue != 2) {
                return;
            }
            self->step = 2;
            ENTITY_RESET_PHASE(self);
            return;
    }
}

/* 0x800F100C */
void Guildmaster_FlyingShipDockScene_WalkInThenBlinkOnCues(Actor *self)
{
    EventScene *scene = &g_eventScene;
    GuildmasterSceneData *data = GUILDMASTER_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 1;
            data->timer = 136;
            data->holdAnimation = 0;
            if ((uint8_t)scene->actorTimeData.actor.actorTime != 0) {
                data->holdAnimationAtDock = 0;
                self->phase++;
            } else {
                data->holdAnimationAtDock = 1;
                return;
            }
        case 1:
            MoveEntityLocal((EntityBody *)self, 0, 0, -240);
            if (--data->timer == 0) {
                self->animation = 2;
                self->phase++;
            }
            break;
        case 2:
            if (self->animationFrame < 14) {
                MoveEntityLocal((EntityBody *)self, 0, 0, -240);
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->timer = 0;
                data->holdAnimation = 1;
                self->phase++;
            }
            break;
        case 3:
            switch (scene->cueTime) {
                case 128:
                    data->holdAnimation = 0;
                    break;
                case 156:
                    data->holdAnimation = 1;
                    break;
                case 242:
                    data->holdAnimation = 0;
                    break;
                case 256:
                    data->holdAnimation = 1;
                    break;
                case 392:
                    data->holdAnimation = 0;
                    break;
                case 408:
                    data->holdAnimation = 1;
                    break;
                case 432:
                    data->holdAnimation = 0;
                    self->phase++;
                    break;
            }
            if (data->holdAnimation != 0) {
                if (data->timer % 3 == 0) {
                    ToggleGuildmasterParts(self);
                }
                data->timer++;
            } else {
                data->timer = 0;
            }
            break;
    }
}

/* 0x800F1278 */
void Guildmaster_BlinkPartsOnCue(Actor *self)
{
    EventScene *scene = &g_eventScene;
    GuildmasterSceneData *data = GUILDMASTER_DATA(self);
    if (scene->cue == 4) {
        switch (self->phase) {
            case 0:
                if (scene->cueTime == 25) {
                    data->timer = 0;
                    self->phase++;
                }
                break;
            case 1:
                if (data->timer % 3 == 0) {
                    ToggleGuildmasterParts(self);
                }
                data->timer++;
                if (scene->cueTime == 250) {
                    self->phase++;
                    return;
                }
                break;
        }
    }
}

/* 0x800F0EBC */
void Guildmaster_FlyingShipDockScene_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    if (self->variant == 0) {
        self->animation = 1;
    } else {
        self->animation = 0;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = 1;
    self->life = 1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_guildmasterFlyingShipDockSceneCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->parts[17].display |= PART_HIDDEN;
    self->parts[1].display &= ~PART_HIDDEN;
    SetEyesFrame(self, 0);
    ZeroWordRange(&self->data, &self->data.words[7]);
    ENTITY_START_STATE(self, 1);
}

/* 0x800F1368 */
void ToggleGuildmasterParts(Actor *self)
{
    uint8_t swapped;
    swapped = GUILDMASTER_DATA(self)->partsSwapped ^ 1;
    GUILDMASTER_DATA(self)->partsSwapped = swapped;
    if (swapped != 0) {
        self->parts[17].display &= ~PART_HIDDEN;
        self->parts[1].display |= PART_HIDDEN;
        return;
    }
    self->parts[17].display |= PART_HIDDEN;
    self->parts[1].display &= ~PART_HIDDEN;
}

/* 0x800E9198 */
/* This version keeps the toggle one byte after the dock scene's. */
void ToggleGuildmasterParts_NinoArrival(Actor *self)
{
    uint8_t swapped;
    swapped = GUILDMASTER_NINO_ARRIVAL_PARTS_SWAPPED(self) ^ 1;
    GUILDMASTER_NINO_ARRIVAL_PARTS_SWAPPED(self) = swapped;
    if (swapped != 0) {
        self->parts[17].display &= ~PART_HIDDEN;
        self->parts[1].display |= PART_HIDDEN;
        return;
    }
    self->parts[17].display |= PART_HIDDEN;
    self->parts[1].display &= ~PART_HIDDEN;
}

/* 0x800E9114 */
void Guildmaster_NinoArrival_PoseFacingCenter(Actor *self)
{
    EntityPosition target;
    target.z.value = 0;
    target.y.value = 0;
    target.x.value = 0;
    if (self->phase == 0) {
        self->animation = 5;
        self->rotation.heading = GetHeadingTo(&target, &self->position.coordinates);
        FIObjectPlaced(self); /* frame interpolation */
        self->position.components.x.parts.units = -72;
        self->position.components.z.parts.units = 24;
        self->parts[14].display |= PART_HIDDEN;
        self->parts[13].display &= ~PART_HIDDEN;
        self->phase++;
    }
}

/* 0x800E8E6C */
void Guildmaster_NinoArrival_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    *(signed char *)&self->parts[4].display |= PART_HIDDEN;
    *(signed char *)&self->parts[7].display |= PART_HIDDEN;
    self->animation = 3;
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = 1;
    self->life = 1;
    self->collisionShape = &g_guildmasterNinoArrivalCollisionShape;
    self->parts[14].display &= ~PART_HIDDEN;
    self->parts[15].display &= ~PART_HIDDEN;
    SetEyesFrame(self, 4);
    ZeroWordRange(&self->data, &self->data.words[7]);
    ENTITY_START_STATE(self, 1);
}

/* 0x800F0F90 */
void Guildmaster_FlyingShipDockScene_RunVariant(Actor *self)
{
    if (self->variant == 0) {
        Guildmaster_FlyingShipDockScene_RunState(self);
        return;
    }
    Guildmaster_BlinkPartsOnCue(self);
}

/* 0x800E8D4C */
void UpdateGuildmaster_NinoArrival(Actor *self)
{
    GuildmasterSceneData *data = GUILDMASTER_DATA(self);
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_guildmasterNinoArrivalStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if (data->holdAnimation == 0) {
                StepPrimaryAnimation(self);
            } else {
                ProcessPrimaryAnimationFrame(self);
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
}

/* 0x800F2670 */
CollisionShape g_guildmasterNinoArrivalCollisionShape = { -32, 32, -180, 0, -32, 32 };

void Guildmaster_NinoArrival_RunStep(Actor *self);

/* 0x800F267C */
ActorFunc g_guildmasterNinoArrivalStates[2] = {
    Guildmaster_NinoArrival_Init,
    Guildmaster_NinoArrival_RunStep,
};

extern ActorFunc g_guildmasterNinoArrivalSteps[];

/* 0x800E8F44 */
void Guildmaster_NinoArrival_RunStep(Actor *self)
{
    ENTITY_HANDLER(self, g_guildmasterNinoArrivalSteps, step)(self);
}

extern ActorFunc g_guildmasterFlyingShipDockSceneSteps[];

/* 0x800F0FD0 */
void Guildmaster_FlyingShipDockScene_RunState(Actor *self)
{
    ENTITY_HANDLER(self, g_guildmasterFlyingShipDockSceneSteps, step)(self);
}

extern ActorFunc g_guildmasterFlyingShipDockSceneStates[];

/* 0x800F0D9C */
void UpdateGuildmaster_FlyingShipDockScene(Actor *self)
{
    GuildmasterSceneData *data = GUILDMASTER_DATA(self);
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_guildmasterFlyingShipDockSceneStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if (data->holdAnimationAtDock == 0) {
                StepPrimaryAnimation(self);
            } else {
                ProcessPrimaryAnimationFrame(self);
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
}
