#include "game_macros.h"
#include "entity.h"
#include "event_scene.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "message_ids.h"
#include "scalar_types.h"
#include "main_video_task.h"

/* 0x800EAD84 */
void SulphurBottomEvent64_AskToBringKeyBackAndFade(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            OpenMessageBox(0, g_loadedMessages, MESSAGE_SULPHUR_BOTTOM_B_BRING_KEYS_BACK);
            scene->cuePhase++;
            return;
        case 1:
            scene->entitiesData.headers[1]->spawn.settings.spawnSetting = 3;
            scene->cuePhase++;
            return;
        case 2:
            if (GetMessageBoxStatus(0) == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            if (g_screenFadeDirection == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800EAF0C */
void SulphurBottomEvent64_SeeYouOnFlutterAndFade(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            OpenMessageBox(0, g_loadedMessages, MESSAGE_SULPHUR_BOTTOM_B_SEE_YOU_ON_FLUTTER);
            scene->cuePhase++;
            return;
        case 1:
            scene->entitiesData.headers[0]->spawn.settings.spawnSetting = 3;
            scene->cuePhase++;
            return;
        case 2:
            if (GetMessageBoxStatus(0) == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            if (g_screenFadeDirection == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}
