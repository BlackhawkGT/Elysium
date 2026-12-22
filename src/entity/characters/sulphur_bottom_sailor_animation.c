#include "entity.h"
#include "game_globals.h"
#include "game_macros.h"
#include "sulphur_bottom_sailor_motion.h"

/* 0x800E853C */
void SulphurBottomSailor_SceneAnimation2(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        self->animation = 2;
    }
    StepSulphurBottomSailorMotionScript(g_sulphurBottomSailorPrimaryCues, g_sulphurBottomSailorSecondaryCues);
}
