#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "gatz_human_form.h"


/* 0x800EB4A0 */
void GatzHumanForm_Variant0_TalkOnCue1(Actor *self)
{
    int entityFloorHeight;
    switch (g_eventSceneFrame) {
        case 0:
            *(uint16_t *)&g_gatzHumanFormMotionTrack->motionCueIndicesData.animationStart = 0;
            break;
        case 1060:
            self->animation = 1;
            break;
        case 1470:
            self->animation = 2;
            break;
        case 1826:
            self->animation = 3;
            break;
    }
    entityFloorHeight = GetEntityFloorHeight(self);
    self->position.components.y.value = (int32_t)((uint32_t)entityFloorHeight << 16);
    GatzHumanForm_StepMotionScript(g_gatzHumanFormVariant0Cue1EyeCues, g_gatzHumanFormVariant0Cue1MouthCues);
}
