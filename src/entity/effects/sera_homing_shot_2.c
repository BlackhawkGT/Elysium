#include "game_functions.h"
#include "sera_homing_shot_update.h"

/* 0x800F135C */
void UpdateSeraHomingShot(SceneObject *self)
{
    HomingShotData *shotData = (HomingShotData *)&self->data;
    int result = g_seraHomingShotStates[self->state](self, shotData);
    int collision;
    switch (result) {
        case 0:
            collision = TestEntityMapCollision((EntityBody *)self);
            if (collision < 0) {
                QueueMapPieceHit(collision, shotData->attack << 4);
                MoveEntityWithMapCollision((EntityBody *)self);
                SeraHomingShot_SpawnExplosionAndRemove(self);
                return;
            }
            if (!(self->variant & 0x80))
                QueueCollisionBody(self);
            break;
        case 1:
            SeraHomingShot_SpawnExplosionAndRemove(self);
            return;
        case 2:
            RemoveObject(self);
            return;
    }
}
