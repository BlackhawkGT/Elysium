#include "area_transition.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "minimap_runtime_state.h"
#include "scalar_types.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "main_state_words.h"
#include "main_tables.h"
#include "main_video_task.h"

/* 0x800EF79C */
void Stage02Event_GoToArea2AndPlayVoice(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cuePhase) {
        case 0:
            scene->cuePhase++;
        case 1:
            if (scene->cueTime == 100) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
                BeginCurrentStreamFade(8);
                scene->flags |= EVENT_SKIP_LOCKED;
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if (g_screenFadeDirection == 0) {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 2;
                transition->area = 2;
                transition->posX = 0;
                transition->posY = 0;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeIn = 0xff;
                transition->fadeOut = 0xff;
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            if (IsCurrentStreamStopped() != 0) {
                QueueDiscFile(0x3F);
                scene->cuePhase++;
                return;
            }
            break;
        case 4:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                PlayVoiceClip(3);
                scene->cuePhase++;
                return;
            }
            break;
        case 5:
            if (IsCurrentStreamPlaying() != 0) {
                scene->flags &= ~EVENT_SKIP_LOCKED;
                scene->cuePhase = 0;
                StartScreenFade(FADE_IN_FROM_BLACK, 0);
                AdvanceEventSceneCue(1);
            }
    }
}
