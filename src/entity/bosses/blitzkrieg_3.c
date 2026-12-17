#include "entity_stats.h"
#include "entity_views.h"
#include "blitzkrieg.h"
#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_helpers.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "random.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "servbot_mole.h"
#include "state_tables.h"
#include "zimmerman_glyde_gun.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"

/* 0x800EFB84 */
void Blitzkrieg_RunBurrowSteps(Actor *self)
{
    int damage;
    EntityPosition *playerPosition = &g_player.position.coordinates;
    g_blitzkriegData->playerDistance = (int)(GetDistanceXZ(&self->position.coordinates, playerPosition));
    g_blitzkriegData->headingToPlayer = (short)(GetHeadingTo(playerPosition, &self->position.coordinates));
    if (GetEntityFloorHeight(&g_player) < 0)
        g_blitzkriegData->statusData.status |= BLITZKRIEG_PLAYER_OFF_FLOOR;
    else
        g_blitzkriegData->statusData.status &= ~BLITZKRIEG_PLAYER_OFF_FLOOR;
    damage = Blitzkrieg_TakeDamage(self);
    if (damage == -1) {
        self->spawn.settings.spawnSetting3 = 2;
        g_blitzkriegData->statusData.status |= BLITZKRIEG_DEFEATED;
    } else if (damage != 0) {
        g_blitzkriegData->statusData.status |= BLITZKRIEG_HIT;
    }
    g_blitzkriegBurrowSteps[self->step](self);
    if ((g_blitzkriegData->statusData.status & (BLITZKRIEG_HIT_SHAPES_OFF | BLITZKRIEG_DEFEATED)) == 0) {
        AddBlitzkriegHitShapes((struct Actor *)self, (uint32_t)g_blitzkriegData->motionKind);
    } else {
        g_blitzkriegData->mainHit.flags = 0;
        g_blitzkriegData->chainHits[0].flags = 0;
        g_blitzkriegData->chainHits[1].flags = 0;
        g_blitzkriegData->chainHits[2].flags = 0;
    }
    if ((g_blitzkriegData->statusData.status & BLITZKRIEG_TAUNT_SHOWN) == 0) {
        g_blitzkriegData->tauntTimer--;
        if (g_blitzkriegData->tauntTimer == 0) {
            g_blitzkriegData->statusData.status |= BLITZKRIEG_TAUNT_SHOWN;
            Blitzkrieg_SpawnMessageTrigger(0x68);
        }
    }
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
        return;
    }
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
}

/* 0x800F0064 */
void Blitzkrieg_LaunchTwoMissiles(Actor *self)
{
    int i;
    int playerNear;
    switch (self->phase) {
        case 0:
            PlaySoundAt(SOUND_BLITZKRIEG_TWO_MISSILES_START, &self->position.coordinates);
            g_blitzkriegData->statusData.status |= BLITZKRIEG_CANNOT_STAGGER;
            self->animation = 1;
            self->phase++;
            for (i = 0; i < 2; i++) {
                g_blitzkriegData->heldObjects[i] = CreateStageObject();
                if (g_blitzkriegData->heldObjects[i] != 0) {
                    ((SceneObject *)g_blitzkriegData->heldObjects[i])->flags = 1;
                    ((SceneObject *)g_blitzkriegData->heldObjects[i])->type = 0x1f;
                    ((SceneObject *)g_blitzkriegData->heldObjects[i])->subtype = 1;
                    ((SceneObject *)g_blitzkriegData->heldObjects[i])->variant = 0;
                    ((SceneObject *)g_blitzkriegData->heldObjects[i])->statsRow = 0;
                    ((SceneObject *)g_blitzkriegData->heldObjects[i])->spawnFlags = 10;
                    ((SceneObject *)g_blitzkriegData->heldObjects[i])->spawn.settings.spawnSetting =
                        g_entityStats[self->type][self->statsRow].attackDamage;
                    ((SceneObject *)g_blitzkriegData->heldObjects[i])->spawn.settings.spawnSetting2 = i;
                    ((SceneObject *)g_blitzkriegData->heldObjects[i])->data.blitzkriegMissile.hitData.parent = self;
                }
            }
            return;
        case 1:
            if (self->animationFrame == 50) {
                PlaySoundAt(SOUND_BLITZKRIEG_MISSILE_RELEASE, &self->position.coordinates);
                ((SceneObject *)g_blitzkriegData->heldObjects[0])->spawn.settings.spawnSetting3 = 1;
                g_blitzkriegData->heldObjects[0] = 0;
                self->phase++;
                return;
            }
            break;
        case 2:
            if (self->animationFrame == 65) {
                PlaySoundAt(SOUND_BLITZKRIEG_MISSILE_RELEASE, &self->position.coordinates);
                ((SceneObject *)g_blitzkriegData->heldObjects[1])->spawn.settings.spawnSetting3 = 1;
                g_blitzkriegData->heldObjects[1] = 0;
                g_blitzkriegData->statusData.status &= ~BLITZKRIEG_CANNOT_STAGGER;
                self->phase++;
                return;
            }
            break;
        case 3:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                uint32_t seed = NEXT_RANDOM2();
                g_blitzkriegData->extra.timer = (seed & 0x1f) + 30;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            if ((((g_blitzkriegData->statusData.status & BLITZKRIEG_HIT) != 0) ||
                 (playerNear = Blitzkrieg_IsPlayerNearOrOffFloor(self), playerNear != 0)) &&
                (g_blitzkriegData->statusData.status = g_blitzkriegData->statusData.status & ~BLITZKRIEG_HIT,
                 (g_blitzkriegData->statusData.status & 4) != 0)) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
            }
    }
}
