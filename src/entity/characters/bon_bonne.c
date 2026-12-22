#include "bon_bonne.h"
#include "entity.h"
#include "entity_animation_functions.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hangekal.h"
#include "jagd_krabbe.h"
#include "player.h"
#include "scalar_types.h"
#include "small_actors.h"
#include "state_tables.h"
#include "struct_copies.h"

/* 0x800E8614 */
void BonBonne_StartAnimatingAtCueTime1339(Actor *self, EventScene *scene)
{
    BonBonneData *data = BON_BONNE_DATA(self);
    if (scene->cueTime == 1339) {
        data->started = 1;
    }
}

/* 0x800EDC64 */
void UpdateBonBonne(Actor *self)
{
    BonBonneData *data = BON_BONNE_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_bonBonneStates[self->state](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if (data->started != 0) {
                StepPrimaryAnimation(self);
                return;
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
    }
}

/* 0x800EDD64 */
void BonBonne_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    if (self->variant == 0) {
        self->animation = 1;
    } else {
        self->animation = 2;
    }
    self->previousAnimation = ANIMATION_NONE;
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    self->velocity.x = 0;
    self->velocity.y = 0;
    self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->collisionShape = 0;
    BON_BONNE_DATA(self)->hit = 0;
    BON_BONNE_DATA(self)->started = 0;
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
}

extern ActorSceneFunc g_bonBonneVariantScenes[];

/* 0x800EDE18 */
void BonBonne_RunVariantScene(Actor *self, EventScene *scene)
{
    g_bonBonneVariantScenes[self->variant](self, &g_eventScene);
}
