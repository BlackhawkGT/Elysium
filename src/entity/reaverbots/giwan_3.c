#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "giwan_kuruguru.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"
#include "life_and_energy.h"

/* 0x800EBEA0 */
void Giwan_CollapseAndExplode(Actor *self)
{
    GiwanData *data = GIWAN_DATA(self);
    int rem;
    uint32_t random;
    PartPosition *partPosition;
    Model *explosion;
    EntityStats *stats;
    self->tint = ENTITY_TINT_NORMAL;
    switch (self->step) {
        case 0:
            self->step = 1;
        case 1:
            self->step = 2;
            self->animation = 13;
            GIWAN_DATA(self)->modeData.mode = 0;
            Giwan_ClearVelocity(self);
            MoveEntityLocal((struct EntityBody *)self, (int)self->velocity.x, (int)self->velocity.y,
                            (int)self->velocity.z);
            Giwan_MoveWithCollision(self);
            Giwan_SetChildUnitsMode(self, 0);
            CountEnemyDefeat();
            return;
        case 2:
            if ((signed char)self->animationEvents != 0) {
                PlaySoundAt(SOUND_GIWAN_COLLAPSE, &self->position.coordinates);
                StartCameraShakeAt(7680, 768, 512, 4096, &self->position.coordinates);
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 3;
                return;
            }
            break;
        case 3:
            self->step = 4;
            data->targetHeading = 14;
            data->extra.timer = 0;
        case 4:
            if (data->extra.timer++ % 3 == 0) {
                NEXT_RANDOM2();
                partPosition = GetModelPartPosition(self, g_randomSeed & 0xf);
                explosion = CreateCommonModel();
                if (explosion != 0) {
                    explosion->flags = 1;
                    explosion->type = 7;
                    explosion->variant = 0;
                    explosion->spawnFlags |= 2;
                    explosion->position.components.x.parts.units = partPosition->x;
                    explosion->position.components.y.parts.units = partPosition->y;
                    explosion->position.components.z.parts.units = partPosition->z;
                    random = NEXT_RANDOM2();
                    explosion->spawn.values.spawnValue = ((random & 3) << 4) + 0x80;
                    explosion->spawn.values.spawnValue2 = 1;
                    self->tint = 0x421f;
                }
                data->targetHeading--;
                if (data->targetHeading == 0) {
                    self->step = 5;
                    return;
                }
            }
            break;
        case 5:
            explosion = CreateCommonModel();
            if (explosion != 0) {
                explosion->flags = 1;
                explosion->type = 7;
                explosion->spawnFlags |= 2;
                explosion->variant = 1;
                explosion->position = self->position;
                explosion->spawn.values.spawnValue = 0x180;
                explosion->spawn.values.spawnValue2 = 4;
            }
            stats = g_entityStats[self->type];
            stats += self->statsRow;
            DropPickups(&self->position.coordinates, stats->dropTable);
            RemoveActor(self);
    }
}
