#include "beam_strip.h"
#include "camera_orbit.h"
#include "drill_bon_bomb_tether.h"
#include "entity.h"
#include "game_globals.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "units.h"
#include <INLINE_C.H>
#include "scene_objects.h"
#include "effect_functions.h"
#include "entity_allocators.h"

extern uint16_t g_beamStripUVs[24];
extern int16_t g_beamStripHeights[2];
#define BEAM_STRIP_PALETTE_BITS 0x7dd100

/* 0x800FF0D0 */
void DrillBonBombTether_SaulKadaRuinsC_Init(Unit *unit)
{
    unit->spawn.settings.spawnSetting = 0x60;
    unit->spawn.settings.spawnSetting2 = 0;
    ++unit->state;
}

/* 0x800FF0EC */
void DrillBonBombTether_SaulKadaRuinsC_DrawWhileAttached(Unit *unit)
{
    if (*(signed char *)&BEAM_UNIT_DATA(unit)->endpoints[0]->flags) {
        DrawBeamBetweenTwoUnits(unit);
        return;
    }
    DespawnUnit2(unit);
}

/* 0x800FF154 */
void DrawBeamBetweenTwoUnits(Unit *self)
{
    BeamStripWork *work = &g_beamStripWork;
    BeamUnitData *data = BEAM_UNIT_DATA(self);
    int halfWidth = 32;
    signed char i;
    int k;
    uint32_t *packet;
    uint32_t brightness;

    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    i = 0;
    do {
    nextStrip:
        work->corners[0].x = data->endpoints[1]->position.components.x.parts.units;
        k = i;
        work->corners[0].y =
            g_beamStripHeights[k] + (data->endpoints[1]->position.components.y.parts.units - halfWidth);
        work->corners[0].z = data->endpoints[1]->position.components.z.parts.units;
        work->corners[1].x = data->endpoints[0]->position.components.x.parts.units;
        work->corners[1].y =
            g_beamStripHeights[k] + (data->endpoints[0]->position.components.y.parts.units - halfWidth);
        work->corners[1].z = data->endpoints[0]->position.components.z.parts.units;
        work->corners[2].x = data->endpoints[1]->position.components.x.parts.units;
        work->corners[2].y =
            g_beamStripHeights[k] + (data->endpoints[1]->position.components.y.parts.units + halfWidth);
        work->corners[2].z = data->endpoints[1]->position.components.z.parts.units;
        gte_ldv3c(&work->corners[0]);
        gte_rtpt();
        work->corners[3].x = data->endpoints[0]->position.components.x.parts.units;
        work->corners[3].y =
            g_beamStripHeights[k] + (data->endpoints[0]->position.components.y.parts.units + halfWidth);
        work->corners[3].z = data->endpoints[0]->position.components.z.parts.units;
        gte_ldv0(&work->corners[3]);
        gte_stsxy3(&work->screenCorners[0], &work->screenCorners[1], &work->screenCorners[2]);
        gte_rtps();
        gte_stsxy(&work->screenCorners[3]);
        gte_avsz4();
        gte_stotz(&work->depth);
        if (work->depth > (int)g_drawDistance || work->depth <= 0) {
            i++;
            if (i < 2) {
                goto nextStrip;
            }
            return;
        }
        packet = g_nextPacket;
        g_nextPacket += 10;
        brightness = self->spawn.settings.spawnSetting;
        packet[1] = brightness << 16 | 0x2e000000 | brightness << 8 | brightness;
        CopyScreenPoint(&packet[2], &work->screenCorners[0]); /* frame interpolation */
        CopyScreenPoint(&packet[4], &work->screenCorners[1]); /* frame interpolation */
        CopyScreenPoint(&packet[6], &work->screenCorners[2]); /* frame interpolation */
        CopyScreenPoint(&packet[8], &work->screenCorners[3]); /* frame interpolation */
        if ((self->spawn.settings.spawnSetting2 & 1) == 0) {
            packet[3] = (g_beamStripUVs[k * 8] | g_beamStripUVs[k * 8 + 1] << 8) | BEAM_STRIP_PALETTE_BITS << 8;
            packet[5] = (g_beamStripUVs[k * 8 + 2] | g_beamStripUVs[k * 8 + 3] << 8) | 0x2f0000;
            packet[7] = g_beamStripUVs[k * 8 + 4] | g_beamStripUVs[k * 8 + 5] << 8;
            packet[9] = g_beamStripUVs[k * 8 + 6] | g_beamStripUVs[k * 8 + 7] << 8;
        } else {
            packet[3] = (g_beamStripUVs[(k + 1) * 8] | g_beamStripUVs[(k + 1) * 8 + 1] << 8) | BEAM_STRIP_PALETTE_BITS
                                                                                                   << 8;
            packet[5] = (g_beamStripUVs[(k + 1) * 8 + 2] | g_beamStripUVs[(k + 1) * 8 + 3] << 8) | 0x2f0000;
            packet[7] = g_beamStripUVs[(k + 1) * 8 + 4] | g_beamStripUVs[(k + 1) * 8 + 5] << 8;
            packet[9] = g_beamStripUVs[(k + 1) * 8 + 6] | g_beamStripUVs[(k + 1) * 8 + 7] << 8;
        }
        i++;
        packet[0] = PACKET_TAG(PACKET_AT(g_orderingTable[work->depth]), 9);
        g_orderingTable[work->depth] = PACKET_ADDRESS(packet);
    } while (i < 2);
    self->spawn.settings.spawnSetting2++;
}

extern UnitFunc g_drillBonBombTetherSaulKadaRuinsCStates[];

/* 0x800FF094 */
void UpdateDrillBonBombTether_SaulKadaRuinsC(Unit *self)
{
    g_drillBonBombTetherSaulKadaRuinsCStates[self->state](self);
}

/* 0x800FF558 */
void SpawnDrillBonBombTether(SceneObject *spawner)
{
    Unit *unit;
    DrillBonLaunchedArmData *settings = DRILL_BON_LAUNCHED_ARM_DATA(spawner);
    unit = CreateStageUnit();
    if (unit) {
        unit->flags = 1;
        unit->type = 0x15;
        BEAM_UNIT_DATA(unit)->endpoints[0] = (EntityBody *)settings->sidePieces[0];
        BEAM_UNIT_DATA(unit)->endpoints[1] = (EntityBody *)settings->sidePieces[1];
    }
}
