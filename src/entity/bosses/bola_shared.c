#include "boss_functions.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "bola_kon.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "player_record.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "sound_names.h"
#include "entity_animation_functions.h"
#include "bola_calls.h"

typedef union BolaRiseData {
    BolaData object;
    struct {
        uint8_t _00[5];
        uint8_t ringCount;
        uint8_t _06[26];
    } rings;
} BolaRiseData;

typedef union BolaMotionData {
    Actor object;
    struct {
        uint8_t _00[offsetof(Actor, rotation.pitch)];
        EntityFacing current;
        EntityFacing previous;
    } motion;
} BolaMotionData;

#define FADE_RING_FRAMES 0x8212c0U

/* 0x800F1EE8 */
void BolaShared_MandaRuinsC_RiseAndFadeOut(Actor *self)
{
    BolaRiseData *data = (BolaRiseData *)&self->data;
    uint32_t done;
    EventScene *scene = &g_eventScene;
    self->previousPosition = self->position.coordinates;
    ((BolaMotionData *)self)->motion.previous = ((BolaMotionData *)self)->motion.current;
    self->previousAnimation = self->animation;
    switch (self->step) {
        case 0:
            if (self->position.components.y.parts.units < -296) {
                self->velocity.y = 64;
            } else {
                self->acceleration.y = -4;
                self->step++;
            }
            break;
        case 1:
            if (self->velocity.y == 0) {
                self->acceleration.y = 0;
                self->step++;
            }
            break;
        case 2:
            if ((scene->cue == 3) && (scene->cueTime == 290)) {
                self->animation = 25;
                self->step++;
            }
            break;
        case 3:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 24;
                self->step++;
            }
            break;
        case 4:
            if (scene->cueTime == 750) {
                self->animation = 26;
                self->step++;
            }
            break;
        case 5:
            if ((scene->cue == 4) && (scene->cueTime == 30)) {
                PlaySoundAt(SOUND_BOLA_APPEAR, &self->position.coordinates);
                BolaShared_BeginFadeOutParts(self, &data->object);
                data->rings.ringCount = 0;
                self->step++;
            }
            break;
        case 6:
            /* The fade-out sequence tests levels 26 through 0 before leaving this state. */
            if ((int32_t)(FADE_RING_FRAMES << data->object.hitData.level.partLevel) < 0) {
                SpawnDustPuffRingScaled(self, (uint16_t)data->rings.ringCount << 8, 0xf);
                data->rings.ringCount++;
            }
            done = BolaShared_MandaRuinsC_FadeOutParts(self, &data->object);
            if (done != 0) {
                self->step = 0;
                self->state++;
            }
    }
    self->velocity.x += self->acceleration.x;
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, (int)self->velocity.x,
                          (int)self->velocity.y, (int)self->velocity.z);
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, (int)(signed char)self->spawn.settings.spawnSetting4);
    } else {
        StepPrimaryAnimation(self);
    }
}
