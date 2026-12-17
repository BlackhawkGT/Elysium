#include "entity.h"
#include "game_functions.h"
#include "yuna_arm_model.h"

/* 0x800EEABC */
void UpdateYunaArmModel(Model *self)
{
    if (self->state == 0) {
        if (AttachEntityModelDefault(self) == 0) {
            RemoveModel(self);
            return;
        }
        self->collisionShape = &g_yunaArmModelCollisionShape;
        ENTITY_START_STATE(self, 1);
        self->rotation.pitch = 0;
        self->rotation.roll = 80;
    }
}
