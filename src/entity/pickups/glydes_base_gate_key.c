#include "collision_shape.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "glyde_gate_key_work.h"
#include "message_ids.h"
#include "player.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "struct_copies.h"

/* 0x800FA24C */
void GlydesBaseGateKey_Init(Model *self)
{
    uint8_t oldFlags;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    oldFlags = self->flags;
    ENTITY_START_STATE(self, 1);
    self->collisionShape = &g_glydesBaseGateKeyCollisionShape;
    self->flags = oldFlags | ENTITY_VISIBLE;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    ZeroWordRange(&self->data, &self->data.words[3]);
    if (self->variant == 0) {
        self->airborne = 1;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        return;
    }
    self->position.components.y.parts.units -= 128;
    self->step = 3;
    self->velocity.x = 0;
    self->velocity.y = 0;
    self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.heading = 0;
    self->rotation.pitch = 0;
}

/* 0x800FA310 */
void GlydesBaseGateKey_HoverUntilPickedUp(Model *self)
{
    GlydesBaseGateKeyData *data;
    int speed;
    int distanceXZ;
    int floorHeight;
    data = (GlydesBaseGateKeyData *)&self->data;
    floorHeight = -32;
    if (self->airborne != 0) {
        speed = self->velocity.y;
        speed += 32;
        self->velocity.y = speed;
        MoveEntityLocal((struct EntityBody *)self, 0, (short)speed, self->velocity.z);
        if (self->position.components.y.parts.units > floorHeight) {
            if (g_currentStage == 0x30) {
                self->step = 1;
            }
            self->airborne = 0;
            self->position.components.y.parts.units = floorHeight;
        }
    } else {
        self->rotation.heading += 32;
    }
    switch ((uint8_t)self->step) {
        case 1:
            self->velocity.y = -512;
            self->step = 2;
            data->unusedRiseValue = 8;
            break;
        case 2:
            speed = self->velocity.y;
            speed += 64;
            self->velocity.y = speed;
            MoveEntityLocal((struct EntityBody *)self, 0, (short)speed, 0);
            if (self->velocity.y > 0) {
                self->step++;
                self->velocity.y = 0;
            }
            AddShadow((struct EntityBody *)self, 24, 256, 0);
            break;
        case 3:
            switch (self->phase) {
                case 0:
                    speed = self->velocity.y;
                    speed += 4;
                    self->velocity.y = (short)speed;
                    self->position.components.y.value += speed * 4096;
                    if (self->position.components.y.parts.units > -104) {
                        self->phase++;
                    }
                    break;
                case 1:
                    speed = self->velocity.y;
                    speed -= 4;
                    self->velocity.y = (short)speed;
                    self->position.components.y.value += speed * 4096;
                    if (self->position.components.y.parts.units < -104) {
                        self->phase = 0;
                    }
                    break;
            }
            if (self->variant != 0 && g_playerCarryFlags == 0) {
                distanceXZ = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
                if (distanceXZ < 50) {
                    self->state++;
                    SetGameFlag(g_glydeBaseItemFlags[*(signed char *)&self->spawn.settings.spawnSetting]);
                    BeginDialogueWithEntity((EntityBody *)self, 0x20001, 0,
                                            g_currentArea + MESSAGE_GLYDES_BASE_A_AREA_0_GATE_KEY_FOUND);
                }
            }
            AddShadow((struct EntityBody *)self, 24, 256, 0);
            break;
    }
}

extern void (*g_glydesBaseGateKeyStates[])(Model *self);

/* 0x800FA1C8 */
void UpdateGlydesBaseGateKey(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_glydesBaseGateKeyStates[self->state](self);
}
