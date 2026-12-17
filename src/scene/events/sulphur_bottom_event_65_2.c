#include "entity.h"
#include "event_scene.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "message_ids.h"
#include "scalar_types.h"
#include "main_video_task.h"
#include "nino_sulphur_scene_steps.h"

/* 0x800EB52C */
void SulphurBottomEvent65_TalkAboutNinoDefensesAndFade(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            OpenMessageBox(0, g_loadedMessages, MESSAGE_SULPHUR_BOTTOM_B_NINO_SABOTAGED);
            scene->cuePhase++;
            return;
        case 1:
            scene->entitiesData.bodies[1]->spawn.settings.spawnSetting = 3;
            scene->cuePhase++;
            return;
        case 2:
            if (GetMessageBoxStatus(0) == 0) {
                StartScreenFade(0x12, 0);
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
