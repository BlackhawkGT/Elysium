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

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_flutter_e_2_data[] = {
    {"DAT/ST1ET.BIN", &g_flutterFireCounters, sizeof(g_flutterFireCounters)},
    {0},
};
