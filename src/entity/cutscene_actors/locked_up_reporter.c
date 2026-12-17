#include "audio_state.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "jagd_krabbe.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "barrell_scene.h"
#include "bola_calls.h"
#include "bola_shared_fade.h"
#include "boss_functions.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity_helpers.h"
#include "player.h"
#include "reporter_scene_callbacks.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "reaverbot_functions.h"
#include "entity_animation_functions.h"

/* 0x800EB144 */
void LockedUpReporter_Stage03_Update(Actor *self, EventScene *scene)
{
    int partMode;
    int attached;
    SceneActorData *data = (SceneActorData *)&self->data;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_lockedUpReporterStage03CollisionShape;
            ZeroWordRange(&self->data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 1;
            self->previousAnimation = ANIMATION_NONE;
            data->motionCueIndicesData.animation.animationFrame = 0;
            self->subPhase = 3;
            data->partMode = 12;
            break;
        case 1:
            if (scene->cue == 4) {
                switch (scene->cueTime) {
                    case 41:
                        self->subPhase = 1;
                        break;
                    case 51:
                        self->animation = 2;
                        data->motionCueIndicesData.animation.animationFrame = 0;
                        break;
                    case 65:
                        self->parts[5].display |= PART_HIDDEN;
                        self->parts[13].display &= ~PART_HIDDEN;
                        break;
                    case 101:
                        self->subPhase = 3;
                        data->partMode = 1;
                }
            }
            break;
    }
    partMode = self->subPhase;
    switch (partMode) {
        case 0:
            break;
        case 1:
            self->subPhase = 2;
            data->partCycleStep = 0;
            data->previousCycleStep = 0;
            LockedUpReporter_ShowPartForMode(self, g_lockedUpReporterPartCycle[0]);
            break;
        case 2:
            data->previousCycleStep = data->partCycleStep;
            data->partCycleStep++;
            if (g_lockedUpReporterPartCycle[data->partCycleStep] == 0xff) {
                data->partCycleStep = 0;
            }
            if (g_lockedUpReporterPartCycle[data->partCycleStep] !=
                g_lockedUpReporterPartCycle[data->previousCycleStep]) {
                LockedUpReporter_ShowPartForMode(self, g_lockedUpReporterPartCycle[data->partCycleStep]);
                return;
            }
            break;
        case 3:
            LockedUpReporter_ShowPartForMode(self, data->partMode);
            self->subPhase = 0;
            break;
    }
}

/* 0x800EB34C */
void LockedUpReporter_ShowPartForMode(Actor *self, int mode)
{
    if (mode == 1) {
        self->parts[1].display &= ~PART_HIDDEN;
        *(signed char *)&self->parts[11].display |= PART_HIDDEN;
        *(signed char *)&self->parts[12].display |= PART_HIDDEN;
    } else {
        *(signed char *)&self->parts[1].display |= PART_HIDDEN;
        self->parts[11].display &= ~PART_HIDDEN;
        *(signed char *)&self->parts[12].display |= PART_HIDDEN;
    }
}

extern void (*g_lockedUpReporterVariants[])(Actor *self, EventScene *scene);

/* 0x800EAFA4 */
void UpdateLockedUpReporter(Actor *self)
{
    int frame;
    int floorHeight;
    uint32_t animation;
    short shadowCenter[3];
    SceneActorData *data = SCENE_ACTOR_DATA(self);

    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_lockedUpReporterVariants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) == 0) {
        return;
    }
    if ((data->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_ON_FLOOR) != 0) {
        floorHeight = GetEntityFloorHeight(self);
        self->position.components.y.parts.units = floorHeight;
    }
    if (self->animation != self->previousAnimation ||
        (data->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_HOLD_ANIMATION) != 0) {
        animation = self->animation;
        if ((data->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_HOLD_ANIMATION) != 0) {
            frame = data->heldFrame;
        } else {
            frame = data->motionCueIndicesData.animation.animationFrame;
        }
        SetPrimaryAnimationFrameAndUpdate(self, animation, frame);
    } else {
        StepPrimaryAnimation(self);
    }
    if ((data->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_DRAW_SHADOW) != 0) {
        shadowCenter[0] =
            self->position.components.x.parts.units + (short)(signed char)data->shadowXData.key.primaryKey;
        shadowCenter[1] =
            self->position.components.y.parts.units + (short)(signed char)data->shadowXData.key.secondaryKey;
        shadowCenter[2] = self->position.components.z.parts.units + (short)(signed char)data->shadowXData.key.cuePlayed;
        AddShadowAt((struct EntityBody *)self, shadowCenter, data->shadowWidth, data->shadowDepth,
                    (short)(signed char)data->shadowXData.shadow.shadowSize);
    }
}
