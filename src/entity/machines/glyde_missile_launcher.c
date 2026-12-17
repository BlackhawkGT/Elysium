#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "menu_data.h"
#include "models_misc.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_views.h"
#include "struct_copies.h"
#include "player.h"
#include "glyde_missile_launcher_states.h"
#include "main_resource_bits.h"

/* 0x800F6900 */
void GlydeMissileLauncher_Init(Model *self)
{
    uint8_t oldFlags;
    int value;
    int previousValue;
    uint32_t random;
    MissileLauncherData *data = (MissileLauncherData *)&self->data;
    value = AttachEntityModelDefault(self);
    if (value == 0) {
        RemoveModel(self);
        return;
    }
    oldFlags = self->flags;
    self->maxLife = 1;
    self->life = 1;
    self->flags = oldFlags | ENTITY_DRAWN_OFF_SCREEN;
    *(uint32_t *)&self->velocity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->acceleration.y = -2;
    self->collisionShape = &g_glydeMissileLauncherCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    ZeroWordRange(data, &data->unusedTail[4]);
    data->wave = g_glydeMissileLauncherWaves;
    random = NEXT_RANDOM2();
    data->nextVariant = random & 7;
    ENTITY_START_STATE(self, 1);
    value = 7;
    do {
        SetStageFlag(value + 0x18);
        previousValue = value;
        value--;
    } while (previousValue != 0);
}

/* 0x800F6854 */
void UpdateGlydeMissileLauncher(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->tint = ENTITY_TINT_NORMAL;
    g_glydeMissileLauncherStates[self->state](self);
    if (self->flags & ENTITY_ACTIVE) {
        self->wasOnEntity = self->onEntity;
    }
}

GlydeMissileWave g_glydeMissileLauncherWaves[12] = {
    { 4, 20, 150 },
    { 5, 20, 150 },
    { 6, 20, 240 },
    { 5, 22, 150 },
    { 6, 22, 150 },
    { 7, 22, 240 },
    { 8, 24, 150 },
    { 8, 24, 150 },
    { 8, 24, 240 },
    { 8, 24, 120 },
    { 8, 24, 120 },
    /* The top bit sends the launcher back to wave 9 after this wait. */
    { 8, 24, 0x8000 | 180 },
};

/* 0x80107B54 */
CollisionShape g_glydeMissileLauncherCollisionShape = { -200, 200, -200, 200, -200, 200 };
