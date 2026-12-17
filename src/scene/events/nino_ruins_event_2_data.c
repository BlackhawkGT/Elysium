#include "world_map_selection.h"

void Stage01Event_PickYosyonke(EventScene *scene);
void Stage01Event_PickIcefield(EventScene *scene);
void Stage01Event_PickSulphurBottomDock(EventScene *scene);
void Stage01Event_PickPoktePlains(EventScene *scene);
void Stage01Event_PickNinoShipDock(EventScene *scene);
void Stage01Event_PickCalbania(EventScene *scene);
void Stage01Event_PickSaulKadaOrKimotoma(EventScene *scene);

/* 0x800E94FC */
/* Run when the player picks a destination, by its place in the open list. */
void (*g_worldMapDestinationRules[7])(EventScene *scene) = {
    Stage01Event_PickYosyonke,           Stage01Event_PickIcefield,     Stage01Event_PickSulphurBottomDock,
    Stage01Event_PickPoktePlains,        Stage01Event_PickNinoShipDock, Stage01Event_PickCalbania,
    Stage01Event_PickSaulKadaOrKimotoma,
};
