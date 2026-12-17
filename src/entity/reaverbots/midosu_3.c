#include "angles.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "midosu.h"
#include "player_struct.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"

/* 0x800ECC0C */
void Midosu_LobShotsFromFloor(Actor *self)
{
    SceneObject *shot;
    MidosuData *data;
    EntityStats *stats;

    data = (MidosuData *)&self->data;
    switch (self->phase) {
        case 0:
            data->behaviorFlags = 0;
            self->animation = 8;
            data->animationFrame = 0;
            *(uint32_t *)&self->velocity = 0;
            self->velocity.z = 0;
            switch (self->statsRow) {
                case 0:
                    data->timer = (NEXT_RANDOM2() & 1) + 1;
                    break;
                case 1:
                    data->timer = (NEXT_RANDOM2() & 3) + 2;
                    break;
                case 2:
                    data->timer = 2;
                    break;
            }
            self->phase = 1;
        case 1:
            data->glow++;
            if (data->glow > 62) {
                data->glow = 62;
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                shot = CreateStageObject();
                if (shot != 0) {
                    PlaySoundAt(SOUND_MIDOSU_FLOOR_SHOT, &self->position.coordinates);
                    shot->flags = 1;
                    shot->type = 0x23;
                    shot->spawnFlags |= 2;
                    if (self->statsRow == 0) {
                        shot->variant = 0;
                        shot->velocity.z = -512;
                        shot->spawn.values.spawnValue = 0x100;
                        stats = g_entityStats[self->type];
                        shot->spawn.settings.spawnSetting3 = stats[self->statsRow].shotDamage;
                    } else {
                        shot->variant = 2;
                        shot->velocity.z = -(((NEXT_RANDOM2() >> 8) & 0xff) + 384);
                        *(uint16_t *)&shot->spawn.values.spawnValue = 0x100;
                        stats = g_entityStats[self->type];
                        shot->spawn.settings.spawnSetting3 = stats[self->statsRow].reputationCost;
                    }
                    shot->position.coordinates = self->position.coordinates;
                    shot->velocity.x = 0;
                    shot->velocity.y = -1024;
                    shot->position.components.y.parts.units -= 64;
                    shot->acceleration.y = 32;
                    shot->rotation.pitch = 0;
                    shot->rotation.heading = (NEXT_RANDOM2() & 0x7ff) + self->rotation.heading - ANGLE_90;
                    shot->rotation.roll = 0;
                }
                self->phase = 2;
            }
            break;
        case 2:
            data->glow--;
            if (data->glow < 34) {
                data->glow = 34;
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0 && data->glow == 34) {
                data->timer--;
                if (data->timer != 0) {
                    self->animation = 10;
                    self->previousAnimation = ANIMATION_NONE;
                    self->phase = 1;
                } else {
                    self->animation = 11;
                    self->phase = 3;
                }
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->glow = 32;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800EDEB4 */
void Midosu_NinoRuinsIntro_CircleAndGlow(Actor *self, EventScene *scene)
{
    MidosuData *data = (MidosuData *)&self->data;
    EntityPosition roomCenter;
    int distance;
    int veer;
    int heading;
    Player *player = &g_player;
    switch (self->state) {
        case 0:
            if (AttachEntityModelVariant(self, &self->variant) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_midosuVariant2CollisionShape;
            ZeroWordRange(&self->data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            data->hitData.bytes.flags &= ~MIDOSU_HOLD_ANIMATION;
            self->velocity.z = -128;
            self->headTurnData.typeWorkExtraWord = 0;
            self->headPitchData.startZ = 0;
            self->spawn.settings.spawnSetting4 = 1;
            if ((signed char)g_player.underwater == 1)
                SetPrimaryMotionModeBits(self, 1, 1);
            break;
        case 1:
            if (scene->step != 0)
                self->state++;
            break;
        case 2:
            if (self->step == 0) {
                heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, heading, 64);
                roomCenter.x.parts.units = 0;
                roomCenter.y.parts.units = 0;
                roomCenter.z.parts.units = 0;
                READ_ORIGINAL_STACK_FRACTIONS(roomCenter, 0x1F800390); /* original stack */
                roomCenter.y.parts.fraction = (uint16_t)ReadOriginalStack(0x1F800394); /* original stack */
                distance = GetDistanceXZ(&roomCenter, &self->position.coordinates);
                if (distance > 256)
                    veer = -256;
                else
                    veer = distance < 128 ? 256 : 0;
                heading = GetHeadingTo(&roomCenter, &self->position.coordinates);
                MovePositionAtHeading(&self->position.coordinates, heading + ANGLE_90 + veer, 0, 0, self->velocity.z);
                if (scene->cueTime == 200)
                    self->step = 1;
            }
            if (scene->cue == 2) {
                data->moveEvents = 32;
                ENTITY_START_STATE(self, 3);
            }
            break;
        case 3:
            switch (self->step) {
                case 0:
                    if (++data->moveEvents > 62) {
                        data->moveEvents = 62;
                        self->step = 1;
                    }
                    break;
                case 1:
                    if (--data->moveEvents < 32) {
                        data->moveEvents = 32;
                        self->step = 2;
                    }
                    break;
                case 2:
                    break;
            }
            self->tint = (uint16_t)((data->moveEvents >> 1) | 0x4200);
            if (scene->cue == 3)
                ENTITY_START_STATE(self, 4);
            break;
        case 4:
            break;
    }
}
