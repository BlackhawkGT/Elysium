#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "boss_functions.h"
#include "entity_helpers.h"
#include "character_functions.h"

extern ActorSceneFunc g_drillBonSaulKadaRuinsBVariant2Variants[];

/* 0x800EC390 */
void DrillBon_SaulKadaRuinsB_Variant2_RunVariant(Actor *self, EventScene *scene)
{
    g_drillBonSaulKadaRuinsBVariant2Variants[self->variant](self, &g_eventScene);
}
