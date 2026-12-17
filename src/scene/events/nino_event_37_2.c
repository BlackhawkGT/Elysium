#include "event_scene.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player.h"
#include "player_struct.h"
#include "event_scene_views.h"
#include "runtime_startup.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "player_functions.h"
#include "flag_names.h"
#include "main_disc.h"

/* 0x800FB884 */
void NinoEvent37_PlayVoiceAndChangeArea(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cuePhase) {
        case 0:
            if (IsCurrentStreamStopped() != 0) {
                QueueDiscFile(0x8e);
                scene->cuePhase++;
                return;
            }
            break;
        case 1:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0 && scene->cueTime > 60) {
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            PlayVoiceClip(9);
            scene->cuePhase++;
            return;
        case 3:
            if (IsCurrentStreamPlaying() != 0) {
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x18;
                transition->area = 4;
                transition->posX = 0;
                transition->posY = 0;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeIn = 0xff;
                transition->fadeOut = 0xff;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}
