#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "guildmaster_scene.h"
#include "player.h"
#include "scene_actors.h"
#include "struct_copies.h"
#include "entity_animation_functions.h"

extern ActorFunc g_guildmasterFlyingShipDockSceneStates[];

/* 0x800F0D9C */
void UpdateGuildmaster_FlyingShipDockScene(Actor *self)
{
    GuildmasterSceneData *data = GUILDMASTER_DATA(self);
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_guildmasterFlyingShipDockSceneStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if (data->holdAnimationAtDock == 0) {
                StepPrimaryAnimation(self);
            } else {
                ProcessPrimaryAnimationFrame(self);
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
}
