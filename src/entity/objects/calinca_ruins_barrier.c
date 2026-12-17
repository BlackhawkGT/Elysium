#include "collision_shape.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "small_actors.h"
#include "calinca_barrier_states.h"
#include "player.h"
#include "sound_names.h"
#include "entity_animation_functions.h"

/* 0x800F43BC */
void CalincaRuinsBarrier_Init(Actor *self)
{
    int attached;
    CalincaRuinsBarrierData *data = (CalincaRuinsBarrierData *)&self->data;
    attached = AttachEntityModelVariant(self, &self->spawn.settings.spawnSetting);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->scale.x = 512;
    self->scale.y = 512;
    self->scale.z = 512;
    self->collisionShape = &g_calincaRuinsBarrierCollisionShape;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->homeX = self->position.components.x.parts.units;
    data->homeZ = self->position.components.z.parts.units;
    *(uint32_t *)data = 0;
    data->timer = 15;
    ENTITY_START_STATE(self, 1);
    SetPrimaryMotionModeBits(self, 1, 0);
}

/* 0x800F4474 */
void CalincaRuinsBarrier_BlockOrVanish(Actor *self)
{
    CalincaRuinsBarrierData *data;
    uint8_t frame;
    int size;
    data = (CalincaRuinsBarrierData *)&self->data;
    SetPackedMotionTrackFields(self->faceTextures, (signed char)self->spawn.settings.spawnSetting2, 0, 0);
    frame = ++self->spawn.settings.spawnSetting2;
    if ((signed char)frame >= 64) {
        self->spawn.settings.spawnSetting2 = 0;
    }
    QueueCollisionProbe(self, 1, 0, 0);
    if (self->variant != 0) {
        switch (self->phase) {
            case 0:
                if (--data->timer == 0) {
                    self->headPitchData.size = 512;
                    self->phase++;
                    PlaySoundAt(SOUND_CALINCA_RUINS_BARRIER_VANISH, &self->position.coordinates);
                }
                break;
            case 1:
                self->headPitchData.size -= 16;
                size = self->headPitchData.size;
                if (size <= 0) {
                    size = 0;
                    self->phase++;
                    self->headPitchData.size = 512;
                    data->timer = 16;
                }
                self->scale.y = size;
                break;
            case 2:
                self->headPitchData.size -= 128;
                size = self->headPitchData.size;
                if (size <= 0) {
                    size = 0;
                    ENTITY_START_STATE(self, 3);
                }
                self->scale.x = size;
                self->scale.z = size;
                break;
        }
    }
}

/* 0x800F42B0 */
void UpdateCalincaRuinsBarrier(Actor *self)
{
    int flagSet;
    if (self->variant == 0) {
        flagSet = IsGameFlagSet(g_calincaRuinsBarrierHideFlags[(signed char)self->spawn.settings.spawnSetting]);
        if (flagSet != 0) {
            RemoveActor(self);
            return;
        }
    }
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    g_calincaRuinsBarrierStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
            return;
        }
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    }
}

/* 0x800F45EC */
void ClearCollisionLinksAndRemove(Actor *self)
{
    ClearCollisionLinksForOwner(self);
    RemoveActor(self);
}
