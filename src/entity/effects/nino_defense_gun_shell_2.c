/* Object type 0x11 is the Nino defense gun's shell. */
#include "entity.h"
#include "game_functions.h"
#include "nino_defense_gun_shell.h"
#include "scene_objects.h"

/* 0x800F1FB0 */
void UpdateNinoDefenseGunShell(SceneObject *self)
{
    int mapHit;
    switch ((int)g_ninoDefenseGunShellStates[self->state](self, HIT_RECORD_DATA(self))) {
        case 0:
            mapHit = TestEntityMapCollision(self);
            if (mapHit < 0) {
                QueueMapPieceHit(mapHit, (uint16_t)self->spawn.values.spawnValue2);
                MoveEntityWithMapCollision((EntityBody *)self);
                NinoDefenseGunShell_RemoveAfterFlight(self, 0);
            }
            break;
        case 1:
            NinoDefenseGunShell_RemoveOnHit(self, 0);
            break;
        case 2:
            NinoDefenseGunShell_RemoveAfterFlight(self, 1);
            break;
        case 3:
            RemoveObject(self);
            break;
    }
}
