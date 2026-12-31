#include "angles.h"
#include "controller.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "jakko.h"
#include "jakko_stage00.h"
#include "pose.h"
#include "random.h"

/* 0x800E9648 */
void Stage00Miniature_PickAnimationWithPad(Actor *self)
{
    self->spawn.values.spawnValue++;
    if ((self->spawn.values.spawnValue == 0x96) || (self->spawn.values.spawnValue == 0x9c)) {
        SetEyesFrame(self, 1);
    }
    if ((self->spawn.values.spawnValue == 0x97) || (self->spawn.values.spawnValue == 0x9b)) {
        SetEyesFrame(self, 2);
    }
    if (self->spawn.values.spawnValue == 0x98) {
        SetEyesFrame(self, 3);
    }
    if (self->spawn.values.spawnValue == 0x9d) {
        SetEyesFrame(self, 0);
        self->spawn.values.spawnValue = 0;
    }
    if ((*(uint16_t *)&g_controller1PressedLow8 & PAD_RIGHT) != 0) {
        if (self->animation < 17) {
            self->animation++;
        } else {
            self->animation = 0;
        }
    } else if ((*(uint16_t *)&g_controller1PressedLow8 & PAD_LEFT) != 0) {
        if (self->animation > 0) {
            self->animation -= 1;
        } else {
            self->animation = 17;
        }
    }
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
        return;
    }
    StepPrimaryAnimation(self);
}

/* 0x800E95BC */
void Stage00Miniature_CycleFaceTexture(Actor *self)
{
    SetPackedMotionTrackFields(self->faceTextures, (int)(signed char)self->spawn.settings.spawnSetting, 0, 0);
    self->spawn.settings.spawnSetting++;
    if ((signed char)self->spawn.settings.spawnSetting >= 0x40) {
        self->spawn.settings.spawnSetting = 0;
    }
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
        return;
    }
    StepPrimaryAnimation(self);
}

/* 0x800E94C8 */
void Stage00Miniature_ReactToHits(Actor *self)
{
    JakkoData *data;
    ShortVector position;
    data = (JakkoData *)&self->data;
    self->previousPosition = self->position.coordinates;
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        self->animation = 0;
    }
    if ((data->hit.flags & HIT_FROM_PLAYER) != 0) {
        self->animation = 1;
    }
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
    } else {
        StepPrimaryAnimation(self);
    }
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    AddHitSphere(&position.x, &data->hit, (uint32_t)self->index << 24 | 0x400030, HIT_ARMOR | 1);
}

/* 0x800E9324 */
void Stage00Miniature_PlayRandomAnimations(Actor *self)
{
    if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
        self->animation = NEXT_RANDOM2() % 6 + 1;
    }
    if (self->animation == 4 && (signed char)self->animationPose == 7) {
        switch (NEXT_RANDOM2() % 3) {
            case 0:
                self->parts[3].display &= ~PART_HIDDEN;
                *(signed char *)&self->parts[11].display |= PART_HIDDEN;
                *(signed char *)&self->parts[12].display |= PART_HIDDEN;
                break;
            case 1:
                *(signed char *)&self->parts[3].display |= PART_HIDDEN;
                self->parts[11].display &= ~PART_HIDDEN;
                *(signed char *)&self->parts[12].display |= PART_HIDDEN;
                break;
            case 2:
                *(signed char *)&self->parts[3].display |= PART_HIDDEN;
                *(signed char *)&self->parts[11].display |= PART_HIDDEN;
                self->parts[12].display &= ~PART_HIDDEN;
                break;
        }
    }
    if ((uint8_t)self->animation != (uint8_t)self->previousAnimation) {
        SetPrimaryAnimationFrameAndUpdate(self, (uint8_t)self->animation, 0);
    } else {
        StepPrimaryAnimation(self);
    }
}

/* 0x800E92E0 */
void Stage00Miniature_PlayAnimation(Actor *self)
{
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
        return;
    }
    StepPrimaryAnimation(self);
}

/* 0x800E8E8C */
void Stage00Miniature_Init(Actor *self)
{
    signed char part11Display;
    signed char part3Display;
    int attached;
    switch (self->variant) {
        case 0:
            self->type = 9;
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                return;
            }
            self->type = 2;
            self->scale.z = 1024;
            self->scale.y = 1024;
            self->scale.x = 1024;
            SetPrimaryAnimationFrameAndUpdate(self, 0, 0);
            self->state++;
            break;
        case 1:
            self->type = 0xb;
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                return;
            }
            self->type = 2;
            self->scale.z = 1024;
            self->scale.y = 1024;
            self->scale.x = 1024;
            SetPrimaryAnimationFrameAndUpdate(self, 0xe, 0);
            SetEyesFrame(self, 3);
            self->state += 2;
            break;
        case 2:
            self->type = 0x60;
            self->flags |= ENTITY_DRAWN_OFF_SCREEN;
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                return;
            }
            self->type = 2;
            part3Display = self->parts[3].display;
            part11Display = self->parts[11].display;
            self->scale.z = 2048;
            self->scale.y = 2048;
            self->scale.x = 2048;
            self->mediumDetailDistance = 4095;
            self->lowDetailDistance = 4095;
            self->parts[3].display = part3Display & ~PART_HIDDEN;
            self->parts[11].display = part11Display | PART_HIDDEN;
            self->parts[12].display = (signed char)self->parts[12].display | PART_HIDDEN;
            SetPrimaryAnimationFrameAndUpdate(self, 1, 0);
            self->state += 3;
            break;
        case 3:
            self->type = 0x4f;
            self->flags |= ENTITY_DRAWN_OFF_SCREEN;
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                return;
            }
            self->type = 2;
            self->scale.z = 512;
            self->scale.y = 512;
            self->scale.x = 512;
            SetPrimaryAnimationFrameAndUpdate(self, 0, 0);
            self->state += 4;
            break;
        case 4:
            self->type = 0x52;
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                return;
            }
            self->type = 2;
            self->scale.z = 512;
            self->scale.y = 512;
            self->scale.x = 512;
            SetPrimaryMotionModeBits(self, 1, 0);
            SetPrimaryAnimationFrameAndUpdate(self, 0, 0);
            self->state += 5;
            break;
        case 5:
            self->type = 0x5d;
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                return;
            }
            self->type = 2;
            self->scale.z = 1024;
            self->scale.y = 1024;
            self->scale.x = 1024;
            self->animation = 15;
            SetPrimaryAnimationFrameAndUpdate(self, 0xf, 0);
            self->state += 6;
            break;
    }
    self->step = 0;
    self->spawn.settings.spawnSetting = 0;
    self->spawn.settings.spawnSetting2 = 0;
    self->spawn.settings.spawnSetting3 = 0;
    self->spawn.settings.spawnSetting4 = 0;
}

/* 0x800E9114 */
void Stage00Miniature_AimAtPlayer(Actor *self)
{
    PartPosition *partPosition;
    Stage00MiniatureData *data;
    EntityPosition target;
    EntityPosition partPoint;
    Player *player;
    player = &g_player;
    data = STAGE00_MINIATURE_DATA(self);
    partPosition = GetModelPartPosition(self, 1);
    target.x.value = player->position.components.x.value;
    target.y.value = player->position.components.y.value - 0x800000;
    target.z.value = player->position.components.z.value;
    partPoint.x.value = partPosition->x << 16;
    partPoint.y.value = partPosition->y << 16;
    partPoint.z.value = partPosition->z << 16;
    data->aimHeading = GetHeadingTo(&target, &partPoint);
    data->aimPitch = ANGLE_180 - GetPitchTo(&target, &partPoint);
    if (data->aimHeading >= ANGLE_180) {
        data->aimHeading -= ANGLE_360;
    }
    if (data->aimHeading < -ANGLE_45) {
        data->aimHeading = -ANGLE_45;
    }
    if (data->aimHeading >= ANGLE_45) {
        data->aimHeading = ANGLE_45;
    }
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrame(self, self->animation, 0);
    } else {
        AdvancePrimaryAnimationFrame(self);
    }
    g_poseParts[1].pitch += data->aimPitch;
    g_poseParts[1].heading += data->aimHeading;
    UpdateAnimationRootTransform(self);
    if ((++self->spawn.settings.spawnSetting & 0xf) == 0) {
        self->spawn.settings.spawnSetting2++;
        self->spawn.settings.spawnSetting2 = (signed char)self->spawn.settings.spawnSetting2 % 16;
        SetEyesFrame(self, (signed char)self->spawn.settings.spawnSetting2);
        SetMouthFrame(self, (signed char)self->spawn.settings.spawnSetting2);
    }
}

/* 0x800E8DD4 */
void UpdateStage00Miniature(Actor *self)
{
    uint16_t entityFloorHeight;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    if (self->variant != 3) {
        entityFloorHeight = GetEntityFloorHeight(self);
        self->position.components.y.parts.units = entityFloorHeight;
    }
    g_stage00MiniatureStates[self->state](self);
    AddShadow((struct EntityBody *)self, 96, 352, 0);
}
