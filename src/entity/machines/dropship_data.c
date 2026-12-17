#include "entity_helpers.h"
#include "game_functions.h"
#include "state_tables.h"
#include "collision_shape.h"

void Dropship_FlutterHangar_Init(Actor *self);

/* 0x800E8B4C - the dropship in the Flutter's hangar; UpdateRoll_FlutterRooms runs it as g_rollFlutterRoomsStates */
ActorFunc g_dropshipFlutterHangarStates[3] = {
    Dropship_FlutterHangar_Init,
    DoNothing,
    RemoveActorState,
};

void Dropship_ForbiddenIslandFlight_Init(Actor *self, int16_t *timer);
void Dropship_DoNothing(Actor *self, int16_t *timer);
void Dropship_ForbiddenIslandFlight_FallAway(Actor *self, int16_t *timer);
void Dropship_ForbiddenIslandFlight_Descend(Actor *self, int16_t *timer);
void Dropship_DoNothing2(Actor *self, int16_t *timer);
void Dropship_ForbiddenIslandFlight_ShakeThenRise(Actor *self, int16_t *timer);
void Dropship_ForbiddenIslandFlight_RiseAndStop(Actor *self, int16_t *timer);

/* 0x800EC99C */
void (*g_dropshipForbiddenIslandFlightStates[])(Actor *self, int16_t *timer) = {
    Dropship_ForbiddenIslandFlight_Init,        Dropship_DoNothing,  Dropship_ForbiddenIslandFlight_FallAway,
    Dropship_ForbiddenIslandFlight_Descend,     Dropship_DoNothing2, Dropship_ForbiddenIslandFlight_ShakeThenRise,
    Dropship_ForbiddenIslandFlight_RiseAndStop,
};

/* 0x800E8B34 */
CollisionShape g_dropshipFlutterHangarCollisionShape = { 0, 0, 0, 0, 0, 0 };

/* 0x800E8B40 */
CollisionCylinder g_dropshipFlutterHangarExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_dropship_data[] = {
    {"DAT/ST07T.BIN", (void *)&g_dropshipFlutterHangarCollisionShape, sizeof(g_dropshipFlutterHangarCollisionShape)},
    {"DAT/ST07T.BIN", (void *)&g_dropshipFlutterHangarExtraCollisionShapes, sizeof(g_dropshipFlutterHangarExtraCollisionShapes)},
    {"DAT/ST07T.BIN", (void *)&g_dropshipFlutterHangarStates, sizeof(g_dropshipFlutterHangarStates)},
    {0},
};
