#include "common_unit_work.h"
#include "entity.h"
#include "entity_allocators.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "nino_ruins_bubbles.h"
#include "player.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "underwater_bubbles.h"

/* 0x800F0890 */
void UnderwaterBubbles_Init(Model *self, PuffCloud *puffs)
{
    int i;
    self->flags &= ~ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    for (i = 7; i >= 0; i--) {
        puffs->positions[i].life = 0;
    }
    puffs->spawned = 0;
    puffs->alive = 0;
    DrawUnderwaterBubbles(self, puffs);
    self->state++;
}

/* 0x800F0900 */
void UnderwaterBubbles_DrawUntilGone(Model *self, PuffCloud *puffs)
{
    if (puffs->alive)
        DrawUnderwaterBubbles(self, puffs);
    else
        RemoveModel(self);
}

/* 0x800F0854 */
void UpdateUnderwaterBubbles(Model *self)
{
    g_underwaterBubblesStates[self->state](self, &((UnderwaterBubbleModel *)self)->bubbles.cloud);
}

/* 0x800F6BF0 */
void SpawnUnderwaterBubblesFromPlacement(BubblePlacement *placement)
{
    Model *model = CreateStageModel();
    if (model) {
        model->flags = 1;
        model->spawnFlags |= 6;
        model->type = 0x48;
        model->subtype = 0;
        model->variant = 0;
        model->position.components.x.parts.units = placement->x;
        model->position.components.y.parts.units = placement->y;
        model->position.components.z.parts.units = placement->z;
        model->rotation.pitch = 0;
        model->rotation.heading = placement->heading;
        model->rotation.roll = 0;
        model->velocity.z = -(unsigned short)placement->speed;
        model->spawn.settings.spawnSetting = placement->setting;
        model->spawn.settings.spawnSetting2 = ((uint8_t)NEXT_RANDOM2() & 15) + 16;
        model->spawn.settings.spawnSetting3 = ((uint8_t)NEXT_RANDOM2() & 3) + 4;
    }
}
