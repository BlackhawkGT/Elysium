#include "game_functions.h"
#include "sera_circling_orb.h"

/* 0x800F0ADC */
void UpdateSeraCirclingOrb(SceneObject *self)
{
    SeraCirclingOrbData *data = (SeraCirclingOrbData *)&self->data;
    int result = g_seraCirclingOrbStates[self->state](self, data);
    int collision;
    switch (result) {
        case 0:
            collision = TestEntityMapCollision((EntityBody *)self);
            if (collision < 0) {
                QueueMapPieceHit(collision, data->attack << 4);
                MoveEntityWithMapCollision((EntityBody *)self);
                SeraCirclingOrb_SpawnExplosionAndRemove(self);
                return;
            }
            if (!(self->variant & 0x80))
                QueueCollisionBody(self);
            break;
        case 1:
            SeraCirclingOrb_SpawnExplosionAndRemove(self);
            return;
        case 2:
            RemoveObject(self);
            return;
    }
}
