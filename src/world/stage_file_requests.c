#include "area_transition.h"
#include "entity.h"
#include "game_globals.h"
#include "world_disc_files.h"
#include "main_disc_file_requests.h"

/* 0x800BA578 */
void QueueSceneDatForMode(int index)
{
    Player *player = &g_player;
    if (*(signed char *)&g_areaTransition.placement != 0) {
        QueueDiscFile(g_playerBodySecondFiles[player->bodyKind]);
    }
    QueueDiscFile(g_stageSecondFiles[index]);
}
