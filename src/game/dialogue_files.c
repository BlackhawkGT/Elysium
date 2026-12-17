#include "area_transition.h"
#include "game_dialogue_files.h"
#include "main_disc_file_requests.h"

/* 0x800BA4E4 */
void QueueStageDiscSeek(int selector)
{
    if (selector == 0) {
        QueueDiscSeek(g_stageFiles[g_areaTransition.stage]);
    } else {
        QueueDiscSeek(g_stageSecondFiles[g_areaTransition.stage]);
    }
}
