#include "game_functions.h"
#include "microphone.h"
#include "model_state_views.h"

/* 0x800EDF60 */
void UpdateMicrophone_Stage02(Model *self)
{
    if (self->state == 0) {
        if (AttachEntityModelVariant(self, &self->variant) == 0) {
            RemoveModel(self);
            return;
        }
        ZeroWordRange(&self->data, &self->data.words[3]);
        self->collisionShape = &g_microphoneStage02CollisionShape;
        self->airborne = 0;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        MODEL_STATE_WORD(self) = 1;
    }
}

/* 0x800EEB28 */
void UpdateMicrophone_Stage03(Model *self)
{
    if (self->state == 0) {
        if (AttachEntityModelDefault(self) == 0) {
            RemoveModel(self);
            return;
        }
        self->collisionShape = g_microphoneStage03CollisionShape;
        self->airborne = 0;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        MODEL_STATE_WORD(self) = 1;
    }
}
