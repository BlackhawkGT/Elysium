#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "angles.h"
#include "actor_animation_status.h"
#include "math_macros.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "sera_second_form.h"
#include "sera_second_form_calls.h"


/* 0x800EB310 */
void SeraSecondFormScene_SpawnSparks(Actor *self, EventScene *scene)
{
    uint32_t selfX;
    Model *spawned;
    int cueStep;
    int cueTime;
    spawned = CreateStageModel();
    if (spawned != 0) {
        spawned->flags = 1;
        spawned->type = 0x64;
        spawned->spawnFlags |= SPAWN_LATE_UPDATE;
        cueTime = scene->cueTime;
        spawned->statsRow = 1;
        spawned->variant = (uint8_t)(cueTime >> 4) & 3;
        selfX = self->position.components.x.value;
        spawned->position.components.y.value = 0;
        spawned->position.components.x.value = selfX;
        spawned->position.components.z.value = self->position.components.z.value;
        spawned->spawn.settings.spawnSetting = 30 - (char)(scene->cueTime >> 4);
        cueStep = scene->cueTime >> 4;
        spawned->spawn.settings.spawnSetting3 = 0x3f;
        spawned->spawn.settings.spawnSetting4 = 100;
        spawned->spawn.settings.spawnSetting2 = (char)(cueStep % 3);
    }
}

/* 0x800E8E04 */
void SeraSecondForm_ChooseAttack(Actor *self, SeraSecondFormData *data)
{
    int damageResult;
    SeraSecondForm_TurnTowardPlayer(self, 32);
    switch (self->phase) {
        case 0:
            self->animation = 0;
            self->animationPose = 0;
            self->phase++;
            break;
        case 1:
            if (self->animationFrame == 0) {
                self->phase++;
            }
            break;
        case 2:
            if (self->rotation.heading == GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates)) {
                self->phase++;
            }
            break;
        case 3:
            if (self->life < (short)(*(short *)&self->maxLife >> 1) && data->attackCooldown == 0) {
                self->step = 10;
                ENTITY_RESET_PHASE(self);
            } else {
                if (GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates) < 3072 &&
                    data->attackCooldown == 0 && (NEXT_RANDOM2() & 3) == 0) {
                    self->step = (NEXT_RANDOM2() & 1) + 4;
                } else {
                    switch (NEXT_RANDOM2() & 7) {
                        case 0:
                        case 4:
                            self->step = 7;
                            break;
                        case 1:
                            self->step = 3;
                            break;
                        case 2:
                        case 3:
                        case 6:
                            self->step = 1;
                            break;
                        case 5:
                            if (self->life < (short)(*(short *)&self->maxLife >> 1)) {
                                self->step = 9;
                            } else {
                                self->step = 3;
                            }
                            break;
                        case 7:
                            self->step = 9;
                            break;
                    }
                }
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    damageResult = SeraSecondForm_TakeDamage(self, data);
    if (damageResult != 0) {
        if (damageResult < 0) {
            ENTITY_START_STATE(self, 2);
            data->hitSpheresData.hitSpheres |= SERA_DRAW_SHADOW;
            return;
        }
    }
    data->hitSpheresData.hitSpheres |= SERA_DRAW_SHADOW | SERA_HIT_SPHERES_ON;
}

/* 0x800EAABC */
void SeraSecondForm_ShakeCameraAndSpawnFloorExplosions(Actor *self)
{
    int i;
    int part;
    int j;
    int heading;
    SceneObject *spawned;
    PartPosition *partPosition;
    StartCameraShakeAt(8192, 256, 256, 8192, &self->position.coordinates);
    StartVibrationFromPoint(0x401, 0x10220e0, 256, 8192, &self->position.coordinates);
    for (i = 0; i < 2; i++) {
        part = (i + 1) * 3;
        if (FindFloorHeightAt(&self->position.coordinates, &g_seraSecondFormFloorTestShape, 0,
                              GetEntityCollisionGroup(self->index)) > 0) {
            spawned = CreateStageObject();
            if (spawned != 0) {
                spawned->flags = 1;
                spawned->type = 3;
                spawned->variant = 0x84;
                spawned->spawnFlags |= 2;
                spawned->spawn.settings.spawnSetting = 0;
                spawned->spawn.settings.spawnSetting2 = 0;
                partPosition = GetModelPartPosition(self, part);
                spawned->position.components.x.value = partPosition->x * 0x10000;
                spawned->position.components.y.value = 0;
                spawned->position.components.z.value = partPosition->z * 0x10000;
            }
            NEXT_RANDOM2();
            heading = (g_randomSeed & 0x3f) - 32;
            for (j = 0; j < 3; j++) {
                spawned = CreateStageObject();
                if (spawned != 0) {
                    spawned->flags = 1;
                    spawned->type = 0x32;
                    spawned->variant = i << 4 | j;
                    spawned->spawnFlags |= 2;
                    spawned->position = self->position;
                    spawned->rotation.heading = heading;
                    spawned->spawn.owner = (EntityBody *)self;
                }
            }
        }
    }
}

CollisionShape g_seraSecondFormFloorTestShape = { -32, 32, -224, 0, -32, 32 };

/* 0x800E96A8 */
void SeraSecondForm_CircleWithAfterimages(Actor *self, SeraSecondFormData *data)
{
    int reversed;
    int i;
    Actor *afterimage;
    EntityPosition center;
    reversed = self->step != 4;
    switch (self->phase) {
        case 0:
            center.x.value = 0;
            center.y.value = 0;
            center.z.value = 0;
            self->animation = reversed * 4 + 1;
            self->animationPose = 0;
            self->rotation.heading = GetHeadingTo(&center, &self->position.coordinates);
            self->turnSpeed = 0;
            for (i = 0; i < 3; i++) {
                afterimage = CreateActor();
                if (afterimage != 0) {
                    afterimage->flags = 7;
                    afterimage->type = 0x83;
                    afterimage->subtype = 2;
                    afterimage->variant = (reversed << 4) | (4 - i);
                    afterimage->spawnFlags |= 2;
                    afterimage->position.coordinates = self->position.coordinates;
                    COPY_FACING(afterimage->rotation, self->rotation);
                    afterimage->animation = self->animation;
                    afterimage->animationPose = self->animationPose;
                    data->afterimages[i] = (uint8_t *)afterimage;
                }
            }
            PlaySoundAt(0x2cf, &self->position.coordinates);
            SetPrimaryMotionModeBits(self, 1, 0);
            self->phase++;
            break;
        case 1:
            self->turnSpeed += 28;
            if (ACTOR_ANIMATION_STATUS(self) == -1) {
                self->animation = reversed * 4 + 2;
                self->animationPose = 0;
                self->phase++;
            }
            break;
        case 2:
            if (ACTOR_ANIMATION_STATUS(self) == -1) {
                self->animation = 3;
                self->animationPose = 0;
                data->timer = (NEXT_RANDOM2() & 0xf) + 32;
                self->phase++;
            }
            if ((ABS(self->rotation.heading - g_player.rotation.heading - ANGLE_180) & ANGLE_MASK) < self->turnSpeed) {
                PlaySoundAt(0x2cf, &self->position.coordinates);
            }
            break;
        case 3:
            if (--data->timer == 0) {
                self->animation = reversed * 4 + 4;
                self->animationPose = 0;
                self->phase++;
            }
            if ((ABS(self->rotation.heading - g_player.rotation.heading - ANGLE_180) & ANGLE_MASK) < self->turnSpeed) {
                PlaySoundAt(0x2cf, &self->position.coordinates);
            }
            break;
        case 4:
            self->turnSpeed -= 24;
            if (ACTOR_ANIMATION_STATUS(self) == -1) {
                data->timer = 3;
                self->phase++;
            }
            if ((ABS(self->rotation.heading - g_player.rotation.heading - ANGLE_180) & ANGLE_MASK) < self->turnSpeed) {
                PlaySoundAt(0x2cf, &self->position.coordinates);
            }
            break;
        case 5:
            if (--data->timer == 0) {
                SetPrimaryMotionModeBits(self, 0, 0);
                for (i = 0; i < 3; i++) {
                    RemoveActor(data->afterimages[i]);
                }
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    for (i = 2; i > 0; i--) {
        ((Actor *)data->afterimages[i])->rotation.heading = ((Actor *)data->afterimages[i - 1])->rotation.heading;
        ((Actor *)data->afterimages[i])->animation = ((Actor *)data->afterimages[i - 1])->animation;
        ((Actor *)data->afterimages[i])->animationPose = ((Actor *)data->afterimages[i - 1])->animationPose;
    }
    ((Actor *)data->afterimages[0])->rotation.heading = self->rotation.heading;
    ((Actor *)data->afterimages[0])->animation = self->animation;
    ((Actor *)data->afterimages[0])->animationPose = self->animationPose;
    if (reversed) {
        self->rotation.heading = (self->rotation.heading + self->turnSpeed) & ANGLE_MASK;
    } else {
        self->rotation.heading = (self->rotation.heading - self->turnSpeed) & ANGLE_MASK;
    }
    self->position.components.x.value = rcossin_tbl[(self->rotation.heading & ANGLE_MASK) * 2] * 0xc000;
    self->position.components.z.value = *(rcossin_tbl + (self->rotation.heading & ANGLE_MASK) * 2 + 1) * 0xc000;
}
