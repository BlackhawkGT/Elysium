#include "callbacks.h"
#include "handler_tables.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "flutter_fire.h"

void UpdateFlutterE_Deck(StageEventState *state);
void UpdateFlutterE_LivingRoom(StageEventState *state);
void UpdateFlutterE_Kitchen(StageEventState *state);

/* 0x800EF1E4 */
StageAreaUpdate g_flutterEAreaScripts[] = {
    UpdateFlutterE_Deck,
    UpdateFlutterE_LivingRoom,
    UpdateFlutterE_Kitchen,
};

/* 0x800F0E5C */
FlutterFireState *g_flutterFireCounters = 0;
