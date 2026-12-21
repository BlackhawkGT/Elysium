#include "game_functions.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "collision_shape.h"

void SaulKadaRuinsDoorKey_Init(Model *self);

/* 0x800F6994 in DAT/ST3302T.BIN */
ModelFunc g_saulKadaRuinsDoorKeyStates[] = {
    SaulKadaRuinsDoorKey_Init,
    SaulKadaRuinsDoorKey_WaitForPickup,
    RemoveModelState,
};

/* 0x800F6988 */
CollisionShape g_saulKadaRuinsDoorKeyCollisionShape = { -32, 32, -64, 64, -32, 32 };
