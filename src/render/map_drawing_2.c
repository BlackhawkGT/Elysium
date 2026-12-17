#include "ps1_libgte.h"
#include "map_cell_drawing.h"
#include "entity_shadows.h"
#include "sine_cosine_table.h"
#include "angles.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "map_piece.h"
#include "packet_tags.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "sky_effects.h"
#include <INLINE_C.H>
#include "map_render_settings.h"
#include "gameplay_state.h"
#include "gameplay_state_views.h"
#include "stage_loading.h"
#include "map_render_state.h"
#include "render_functions.h"
#include "map_streams.h"
#include "scene_map_setup.h"

/* 0x8003C300 */
int TransformPlayerRenderVector(short *point, void *screenPosition)
{
    struct {
        SVECTOR scaled;
        uint32_t gteFlags;
    } work;

    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    work.scaled.x = (uint32_t)point[0] << g_mapScaleShift;
    work.scaled.y = (uint32_t)point[1] << g_mapScaleShift;
    work.scaled.z = (uint32_t)point[2] << g_mapScaleShift;
    gte_ldv0(&work.scaled);
    gte_rtps();
    gte_stflg(&work.gteFlags);
    gte_stsxy(screenPosition);
    if ((int)work.gteFlags < 0) {
        return -1;
    }
    return 0;
}

/* The packed cell table uses local row and column offsets. */
/* 0x80027708 */
void DrawMapCellsFacingX(uint32_t minX, uint32_t maxX, uint32_t minZ, uint32_t maxZ)
{
    int inNearRange;
    int cameraCell;
    int16_t cellPoint[4];
    int row;
    int col;
    int col0;
    int col1;
    int distance;
    int startSlope;
    int endSlope;
    if (((g_cameraState.rotation.angles.yaw - ANGLE_45) & 0x800) != 0) {
        startSlope = viewEdgeSlope1;
        endSlope = viewEdgeSlope2;
        distance = (g_cameraPosition.x + 256) / 512 - minX + 65;
    } else {
        startSlope = viewEdgeSlope2;
        endSlope = viewEdgeSlope1;
        distance = (g_cameraPosition.x + 256) / 512 - minX + 62;
    }
    cameraCell = (g_cameraPosition.z + 256) / 512;
    cellPoint[1] = ((((SinCosPair *)rcossin_tbl)[-g_cameraState.rotation.angles.pitch & ANGLE_MASK].s *
                     (g_mapVisibilityHeightScale + 1)) >>
                    4) +
                   g_cameraPosition.y;
    cellPoint[3] = 400;
    for (row = minX; (uint32_t)row <= maxX; row++, distance--) {
        col0 = ViewEdgeBound(distance, startSlope, cameraCell + 61); /* widescreen */
        col1 = ViewEdgeBound(distance, endSlope, cameraCell + 66); /* widescreen */
        if (col0 < minZ || col0 > maxZ) {
            col0 = minZ;
        }
        if (col1 < minZ || col1 > maxZ) {
            col1 = maxZ;
        }
        if (row >= nearMinX && row <= nearMaxX) {
            inNearRange = 1;
        } else {
            inNearRange = 0;
        }
        cellPoint[0] = (row << 9) - 0x7f00;
        for (col = col0; col <= col1; col++) {
            if (!inNearRange || col < nearMinZ || col > nearMaxZ) {
                cellPoint[2] = (col << 9) - 0x7f00;
                g_currentMapCell = &g_mapCells[g_mapCellCountX * (col - g_mapCellMinZ) + (row - g_mapCellMinX)];
                if (*(int16_t *)g_currentMapCell < 0) {
                    TestMapPrimitiveVisibility(row, col, *(int16_t *)g_currentMapCell, cellPoint);
                }
            }
        }
    }
}

/* 0x8002C5E0 */
void SetMapPieceDetailLevels(void)
{
    int z;
    int x;
    int x0;
    int x1;
    int z1;
    int z0;
    short spot[4];
    short cell;

    x0 = g_mapCellMinX;
    x1 = g_mapCellMaxX;
    z0 = g_mapCellMinZ;
    z1 = g_mapCellMaxZ;
    spot[1] = ((((SinCosPair *)rcossin_tbl)[-g_cameraState.rotation.angles.pitch & ANGLE_MASK].s *
                (g_mapVisibilityHeightScale + 1)) >>
               4) +
              g_cameraPosition.y;
    spot[3] = 800;
    for (z = z0; z <= z1; z++) {
        spot[2] = (z << 9) - 0x7f00;
        for (x = x0; x <= x1; x++) {
            spot[0] = (x << 9) - 0x7f00;
            g_currentMapCell = &g_mapCells[g_mapCellCountX * (z - g_mapCellMinZ) + (x - g_mapCellMinX)];
            cell = *(short *)g_currentMapCell;
            if (cell < 0 && (cell & MAP_ATTR_NOT_PIECE) == 0) {
                SetMapPieceDetailLevel(x, z, cell, spot);
            }
        }
    }
}

/* 0x8002680C */
void LoadMapRenderHeader(void *tileUvs, void *fogLevels, MapRenderSettings *settings)
{
    g_saveGameplayState.stageRenderSettings = settings;
    g_mapCellBytes = (uint8_t *)(g_mapData + g_mapData[g_gameplayState.location.bytes.area + 2]);
    g_mapCellMinX = *g_mapCellBytes;
    g_mapCellMinZ = g_mapCellBytes[1];
    g_mapCellMaxX = g_mapCellBytes[2];
    g_mapCellMaxZ = g_mapCellBytes[3];
    g_mapCellCountX = g_mapCellMaxX - g_mapCellMinX + 1;
    g_mapCellCountZ = g_mapCellMaxZ - g_mapCellMinZ + 1;
    g_mapCellBytes += 4;
    g_currentMapCell = g_mapCells;
    g_mapTileUvs = tileUvs;
    g_mapFogLevels = fogLevels;
    SetFarColor(settings->fogColor[0], settings->fogColor[1], settings->fogColor[2]);
    SetFogNear(settings->fogNear, 384);
    g_mapScaleShift = settings->scaleShift;
    g_mapVisibilityHeightScale = settings->visibilityHeightScale;
    g_mapFlags = settings->flags;
    g_drawDistances[0] = settings->drawDistances[0];
    g_drawDistances[1] = settings->drawDistances[1];
    g_drawDistances[2] = settings->drawDistances[2];
    g_drawDistance = g_drawDistances[g_mapScaleShift];
    g_nearDrawDistance = settings->nearDraw;
    g_pointDrawDistances[0] = settings->pointDrawDistances[0];
    g_pointDrawDistances[1] = settings->pointDrawDistances[1];
    g_pointDrawDistances[2] = settings->pointDrawDistances[2];
    g_pointDrawDistance = g_pointDrawDistances[g_mapScaleShift];
    g_lightPatternDistance = settings->lightDistance;
    g_lightPatternSpeedX = settings->lightSpeedX;
    g_lightPatternSpeedZ = settings->lightSpeedZ;
    g_nearTileDistance = settings->nearTiles;
    g_highDetailDistance = settings->highDetail;
    g_mediumDetailDistance = settings->mediumDetail;
    g_mapSplitDistance = settings->splitDistance << g_mapScaleShift;
    g_animatedValueSequences = 0;
    g_animatedValueSequenceCount = 0;
    g_mapTileColorAdjust = IgnoreMapTileColor;
}

/* 0x8002676C */
void PrepareMapData(void)
{
    g_mapData = (int *)(g_mapBufferIndex != 0 ? g_mapFileBuffer1 : g_mapFileBuffer0);
    g_mapPieceDefs = (uint32_t *)(g_mapData + g_mapData[0]);
    g_mapPieces = (MapPieceList *)(g_mapData + g_mapData[1]);
    g_lightPatternDistance = 1;
    g_lightPatternScrollX = 0;
    g_lightPatternScrollZ = 0;
    ZeroWordRange(g_lightPattern, &g_lightPattern[63]);
    g_stageMapDrawer = 0;
    g_minimapDrawer = 0;
}
