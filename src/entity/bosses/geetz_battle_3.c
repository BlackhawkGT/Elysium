#include "frame_counter.h"
#include "balfura_geetz_gatz_data.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "models_misc.h"
#include "player_record.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_animation_functions.h"

/* 0x800EC3A0 */
void GeetzBattle_SpawnRisingSmokeRandomlyEvery10Frames(Actor *self)
{
    GeetzSideParts *linkedData;
    linkedData = BALFURA_BOSS_DATA(self)->sideParts;
    linkedData->smokeTimer--;
    if (linkedData->smokeTimer == 0) {
        uint32_t seed;
        seed = NEXT_RANDOM2();
        Geetz_SpawnRisingSmoke((EntityBody *)self, (seed & 0xf) % 13, 0x19);
        linkedData->smokeTimer = 10;
    }
}

/* 0x800EDA08 */
void Geetz_SulphurBottom_Variant3_FlyOffOnCue2(Actor *self)
{
    EventScene *scene = &g_eventScene;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    switch (scene->timeline->cue) {
        case 2:
            if (scene->cueTime == 1) {
                self->animation = 7;
                self->previousAnimation = 0;
            }
            if (scene->cueTime == 101) {
                self->animation = 21;
            }
            if (scene->cueTime == 191) {
                PlaySoundAt(0x2a9, 0);
                PlaySoundAt(0x2a8, 0);
                self->animation = 22;
                self->velocity.z = 1536;
            }
            break;
    }
    if ((g_frameCounter & 3) == 0) {
        NEXT_RANDOM2();
        Geetz_SpawnRisingSmoke((EntityBody *)self, (g_randomSeed & 0xf) % 13, 0x19);
    }
    self->velocity.z += self->acceleration.z;
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -self->velocity.z);
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        return;
    }
    StepPrimaryAnimation(self);
}
