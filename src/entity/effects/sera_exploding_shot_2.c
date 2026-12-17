#include "game_functions.h"
#include "sera_exploding_shot.h"

/* 0x800F1ACC */
void UpdateSeraExplodingShot(SceneObject *self)
{
    ExplodingShotData *data = (ExplodingShotData *)&self->data;
    int result = g_seraExplodingShotStates[self->state](self, data);
    int collision;
    switch (result) {
        case 0:
            collision = TestEntityMapCollision((EntityBody *)self);
            if (collision < 0) {
                QueueMapPieceHit(collision, data->attack << 4);
                MoveEntityWithMapCollision((EntityBody *)self);
                SeraExplodingShot_SpawnGroundShockwaveAndRemove(self, data);
                return;
            }
            if (!(self->variant & 0x80))
                QueueCollisionBody(self);
            break;
        case 1:
            SeraExplodingShot_SpawnGroundShockwaveAndRemove(self, data);
            return;
        case 2:
            RemoveObject(self);
            return;
    }
}

SeraExplodingShotStateFunc g_seraExplodingShotStates[3] = {
    SeraExplodingShot_Init,
    SeraExplodingShot_ChargeWhileAiming,
    SeraExplodingShot_FlyAtTarget,
};
