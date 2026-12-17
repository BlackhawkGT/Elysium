#include "callbacks_entity.h"
#include "entity.h"
#include "face_animation.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "state_tables.h"
#include "yuna_stage1c_scene.h"

/* 0x800ECB40 */
void YunaBody_Stage1C_Variant0_HopForwardOnCue2(Actor *self)
{
    uint8_t oldFlags;
    switch (g_eventSceneFrame) {
        case 0:
            *(uint16_t *)&g_yunaBodyMotionTrack->motionCueIndicesData.animationStart = 0;
            self->animation = 2;
            self->velocity.z = -256;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->phase = 0;
            break;
        case 5:
            self->velocity.y = -1024;
            self->acceleration.y = 192;
            self->airborne = 1;
            self->phase++;
            break;
        case 30:
            oldFlags = self->flags;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->airborne = 0;
            self->flags = oldFlags & ~ENTITY_VISIBLE;
            break;
    }
    self->velocity.y += self->acceleration.y;
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    StepYunaBodyMotionScript(g_yunaBodyStage1CVariant0EyeCues, g_yunaBodyStage1CVariant0MouthCues);
}

/* 0x800ECC3C */
void StepYunaBodyMotionScript(FaceCue *primaryCues, FaceCue *secondaryCues)
{
    FaceCue *primaryCue;
    FaceCue *cue;
    int i;
    FaceCue *cues[2];
    primaryCue = primaryCues + g_yunaBodyMotionTrack->motionCueIndicesData.animation.animationFlags;
    cues[0] = primaryCue;
    cues[1] = secondaryCues + g_yunaBodyMotionTrack->motionCueIndicesData.animation.animationFrame;
    i = 0;
    do {
        cue = cues[i];
        if (cue->frame != FACE_CUES_END && cue->frame == g_eventSceneFrame) {
            if (i != 0) {
                SetMouthAnimation(g_yunaBodyMotionTrack, cue->animation, cue->step);
            } else {
                SetEyeAnimation(g_yunaBodyMotionTrack, cues[0]->animation, cues[0]->step);
            }
            g_yunaBodyMotionTrack->motionCueIndicesData.motionCueIndices[i]++;
        }
        i++;
    } while (i < 2);
}
