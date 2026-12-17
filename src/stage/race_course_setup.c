#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gauges.h"
#include "message_functions.h"
#include "player_views.h"
#include "race_state.h"
#include "scene_data.h"
#include "stage_data.h"
#include "stage_functions.h"
#include "scalar_types.h"
#include "area_transition.h"
#include "area_door.h"

/* 0x800E7768 */
void ResetPlayerAndGaugesForStages59To5B(SmallEntity *self)
{
    Player *player = &g_player;
    RaceState *race;
    int gaugeIndex;

    if (!self->phase) {
        ResetAllMessageBoxes(1);
        SetGameFlag(FLAG_IN_RACE);
        SetGameFlag(FLAG_SELECT_MENU_DISABLED);
        SetGameFlag(0x24E);
        ZeroWordRange(&self->data.words[0], &self->data.words[1]);
        self->flags &= ~ENTITY_VISIBLE;
        for (gaugeIndex = 0; gaugeIndex < GAUGE_COUNT; gaugeIndex++) {
            GAUGE_DATA(&g_gauges[gaugeIndex])->signedFlags.flags &= ~GAUGE_DRAW;
        }
        race = g_currentRace;
        *(uint32_t *)&player->rotationOffset = 0;
        *(uint32_t *)&player->rotationOffset.roll = 0;
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position.components.x.value = (int)g_raceCourseStarts[race->course].x << 16;
        player->position.components.y.value = (int)g_raceCourseStarts[race->course].y << 16;
        player->position.components.z.value = (int)g_raceCourseStarts[race->course].z << 16;
        player->rotation.heading = g_raceCourseStarts[race->course].heading;
        ((SmallEntityStateWords *)self)->steps.word = 1;
        RaceCourse_RunStep(self);
    }
}

/* 0x800E9754 */
void StartAreaTransitionWithFade(uint8_t stage, uint8_t area, const AreaDoorSpot *position)
{
    /* The second argument is never passed. */
    ((void (*)())StartScreenFade)(FADE_OUT_TO_BLACK);
    g_areaTransition.state = 2;
    g_areaTransition.placement = 0;
    g_areaTransition.doorId = 0;
    g_areaTransition.doorParam = 0;
    g_areaTransition.stage = stage;
    g_areaTransition.area = area;
    *(AreaDoorSpot *)&g_areaTransition.posX = *position;
    g_areaTransition.fadeIn = 0xFF;
    g_areaTransition.fadeOut = 2;
}
