#include "galgalfummi_scene_calls.h"
#include "entity.h"
#include "galgalfummi.h"
#include "game_functions.h"
#include "random.h"
#include "struct_copies.h"
#include "entity_animation_functions.h"
#include "galgalfummi_step_calls.h"

/* 0x800F5110 */
void Galgalfummi_AnimateAndSpawnModels(Actor *self)
{
    uint8_t shade;
    uint8_t *data = self->data.bytes;
    *(WorldPoint *)&self->previousPosition = *(WorldPoint *)&self->position;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    self->tint = self->phase | 0x4200;
    if (--((GalgalfummiExplodingData *)data)->puffTimer == 0) {
        shade = ++self->phase;
        if (shade > 31) {
            self->phase = 31;
        }
        if (((GalgalfummiExplodingData *)data)->burnTimeLeft > 30) {
            ((GalgalfummiExplodingData *)data)->puffTimer = (NEXT_RANDOM2() & 7) + 6;
        } else {
            ((GalgalfummiExplodingData *)data)->puffTimer = 4;
        }
        Galgalfummi_SpawnExplosionRandomly(self);
    }
    if (--((GalgalfummiExplodingData *)data)->burnTimeLeft == 2) {
        Galgalfummi_SpawnShockwave(self);
    }
    if (((GalgalfummiExplodingData *)data)->burnTimeLeft == 0) {
        Galgalfummi_SpawnLargeShockwave(self);
        self->state++;
    }
    self->velocity.x += self->acceleration.x;
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, self->velocity.x, self->velocity.y,
                          self->velocity.z);
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, (signed char)self->spawn.settings.spawnSetting4);
        return;
    }
    StepPrimaryAnimation(self);
}
