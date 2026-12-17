#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hangekal.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "entity_dispatch.h"
#include "joe_steps.h"
#include "dialogue_event.h"
#include "player.h"
#include "entity_animation_functions.h"

/* 0x800F0D0C */
void Joe_WaitForExamine(Actor *self, JoeData *track)
{
    int examined;
    if ((track->talking & 1) == 0) {
        examined = IsPlayerExaminingEntity(self);
        if (examined != 0 && g_dialogueEvent.active == 0) {
            BeginDialogueWithEntity((EntityBody *)self, 0x12, 0, (uint16_t)self->spawn.settings.spawnSetting4);
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* 0x800F0CD0 */
void Joe_RunStep(Actor *self, JoeData *track)
{
    ENTITY_HANDLER(self, g_joeSteps, step)(self, track);
}

/* 0x800F0AC4 */
void UpdateJoe(Actor *self)
{
    uint16_t floorHeight;
    JoeData *track = JOE_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    track->previousPose = self->animationPose;
    g_joeStates[self->state](self, track);
    floorHeight = GetEntityFloorHeight(self);
    self->position.components.y.parts.units = floorHeight;
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->spawn.settings.spawnSetting2) {
            self->animation = self->spawn.settings.spawnSetting2;
        }
        AdvanceFaceAnimation(self, &track->face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, track->animationStartFrame);
        } else {
            StepPrimaryAnimation(self);
        }
        QueueCollisionProbe(self, 1, -1, 0);
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
}

/* 0x800F0BF0 */
void Joe_Init(Actor *self, JoeData *track)
{
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(JOE_DATA(self), &JOE_DATA(self)->spare[8]);
    self->animation = self->spawn.settings.spawnSetting2;
    self->collisionShape = &g_joeCollisionShape;
    self->extraCollisionShapes = g_joeExtraCollisionShapes;
    self->extraCollisionShapeCount = 1;
    self->previousAnimation = ANIMATION_NONE;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = 1;
    self->life = 1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    *(uint32_t *)&self->pitchAcceleration = 0;
    self->scale.z = 512;
    self->scale.y = 512;
    self->scale.x = 512;
    InitializeDualMotionTrack(track, 0, 0);
    *(volatile uint8_t *)&track->talking = 0;
    track->unused = 0;
    track->animationStartFrame = 0;
    track->previousPose = 0;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F0D78 */
void Joe_TalkToPlayer(Actor *self, JoeData *track)
{
    switch (self->phase) {
        case 0:
            track->talking |= 1;
            self->animation = 0;
            g_dialogueEvent.npcAnimation = ANIMATION_NONE;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (g_dialogueEvent.npcAnimation != ANIMATION_NONE) {
                self->animation = g_dialogueEvent.npcAnimation;
                g_dialogueEvent.npcAnimation = ANIMATION_NONE;
            } else {
                if (*(signed char *)&self->animationStatus == -1) {
                    self->animation = 0;
                }
            }
            if (g_dialogueEvent.active == 0) {
                self->animation = 0;
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            track->talking &= 0xfe;
            self->step = 0;
            ENTITY_RESET_PHASE(self);
            break;
    }
}

/* 0x800F108C */
void Joe_AllowTalkOnlyOnActorCue2(Actor *self, JoeData *track, EventScene *scene)
{
    track->talking &= 0xfe;
    switch (scene->actorTimeData.actor.actorCue) {
        case 2:
            break;
        default:
            track->talking |= 1;
    }
}

/* 0x80100EB8 */
CollisionShape g_joeCollisionShape = { -32, 32, -160, 0, -32, 32 };
