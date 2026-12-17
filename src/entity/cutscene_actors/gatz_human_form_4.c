#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "struct_copies.h"
#include "gatz_human_form.h"

/* 0x800EB43C */
void GatzHumanForm_Variant0_TalkOnCue0(Actor *self)
{
    int entityFloorHeight;
    if (g_eventSceneFrame == 0) {
        *(uint16_t *)&g_gatzHumanFormMotionTrack->motionCueIndicesData.animationStart = 0;
        self->animation = 0;
    }
    entityFloorHeight = GetEntityFloorHeight(self);
    self->position.components.y.value = (int32_t)((uint32_t)entityFloorHeight << 16);
    GatzHumanForm_StepMotionScript(g_gatzHumanFormVariant0EyeCues, g_gatzHumanFormVariant0MouthCues);
}
