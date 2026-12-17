#include "map_piece.h"
#include "animation_pose_build.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "world_functions.h"
#include "scene_resource_allocators.h"


/* 0x800F0F78 */
void KimotomaC_ExplodeWhenPieceBroken(SmallEntity *spawner)
{
    unsigned cellIndex;
    switch (spawner->step) {
        case 0:
            cellIndex = g_mapCellCountX * (64 - g_mapCellMinZ) + 72;
            cellIndex -= g_mapCellMinX;
            if ((short)GetMapPieceLife(g_mapCells[cellIndex].attribute) < 0) {
                SetGameFlag(0x58A);
                SpawnExplosionAtShortPosition(g_kimotomaCExplosionSpot1);
                SpawnTriggerGroup(1);
                ++spawner->step;
            }
            break;
        case 1:
            SpawnExplosionAtShortPosition(g_kimotomaCExplosionSpot2);
            ++spawner->step;
            return;
        case 2:
            SpawnExplosionAtShortPosition(g_kimotomaCExplosionSpot3);
            RemoveSmallEntity(spawner);
            return;
    }
}

/* 0x800F41C4 */
/* Each spot is x, y, z and the explosion's spawn value. */
int16_t g_kimotomaCExplosionSpot1[4] = {
    4000,
    -128,
    576,
    384,
};

/* 0x800F41CC */
int16_t g_kimotomaCExplosionSpot2[4] = {
    3952,
    -96,
    256,
    128,
};

/* 0x800F41D4 */
int16_t g_kimotomaCExplosionSpot3[4] = {
    3920,
    -144,
    1040,
    224,
};
