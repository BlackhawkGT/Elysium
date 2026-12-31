#include "angles.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "drill_bon_steps.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_shadows.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "glyde_car_core.h"
#include "hit_record.h"
#include "jagd_krabbe.h"
#include "jagd_krabbe_scene_states.h"
#include "jagd_krabbe_tables.h"
#include "jagd_krabbe_turning.h"
#include "jagd_krabbe_variant2.h"
#include "math_macros.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_group.h"
#include "models_misc.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "sera.h"
#include "shop_menu.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "townsperson.h"
#include "tron_story.h"
#include "units.h"
#include "weapon_functions.h"
#include "wojigairon_attack_tables.h"
#include "world_functions.h"
#include "world_units.h"
#include "zimmerman_glyde_gun.h"

void JagdKrabbe_LobShotAtPlayer(Actor *self);
void JagdKrabbe_MoveWithBounce(Actor *self);

void JagdKrabbe_SpawnDustPuffPair(Actor *self);
void JagdKrabbe_TakeDamage(Actor *self);

/* 0x800EC0F0 */
void JagdKrabbe_SlamClaws(Actor *self)
{
    uint8_t phase;
    PartPosition *leg;
    int angleLeft;
    ShortVector footSpot;
    JagdKrabbeData *data = JAGD_KRABBE_DATA(self);

    if ((data->battleData.battle.status & JAGD_KRABBE_DEFEATED) != 0) {
        data->battleData.battle.timer = 15;
        self->animation = 36;
        self->spawn.settings.spawnSetting4 = 0;
        self->step = 1;
        return;
    }
    if ((data->battleData.battle.status & JAGD_KRABBE_HURT) != 0) {
        JagdKrabbe_PlaySoundOutsideMessage(self, SOUND_JAGD_KRABBE_HURT);
        data->battleData.battle.timer = 15;
        self->animation = 13;
        self->spawn.settings.spawnSetting4 = 0;
        self->step = 8;
        return;
    }
    phase = self->phase;
    switch (phase) {
        case 0:
            if (ABS(JagdKrabbe_TurnTowardAngle(self, (int)data->battleData.battle.playerHeading, 256, 4)) < 16) {
                PlaySoundAt(SOUND_JAGD_KRABBE_SLAM_WINDUP, &self->position.coordinates);
                JagdKrabbe_PlaySoundOutsideMessage(self, SOUND_JAGD_KRABBE_SLAM_VOICE);
                self->animation = 14;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                return;
            }
            JagdKrabbe_SpawnDustPuffPair(self);
            break;
        case 1:
            if ((self->animationEvents & 1) != 0) {
                PlaySoundAt(SOUND_JAGD_KRABBE_SLAM, &self->position.coordinates);
                StartCameraShakeAt(8192, 1024, 256, 4096, &self->position.coordinates);
                if ((data->battleData.battle.status & JAGD_KRABBE_LEFT_CLAW_LOST) == 0) {
                    leg = GetModelPartPosition(self, 3);
                    footSpot.x = leg->x;
                    footSpot.y = self->position.components.y.parts.units;
                    footSpot.z = leg->z;
                    JagdKrabbe_SpawnSlamBlast(self, &footSpot);
                }
                if ((data->battleData.battle.status & JAGD_KRABBE_RIGHT_CLAW_LOST) == 0) {
                    leg = GetModelPartPosition(self, 7);
                    footSpot.x = leg->x;
                    footSpot.y = self->position.components.y.parts.units;
                    footSpot.z = leg->z;
                    JagdKrabbe_SpawnSlamBlast(self, &footSpot);
                }
                self->phase++;
                return;
            }
            break;
        case 2:
            if (((*(signed char *)&*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0)) {
                data->battleData.battle.timer = 30;
                self->animation = 6;
                self->spawn.settings.spawnSetting4 = 0;
                self->step = 0;
                self->phase = 0;
                return;
            }
            break;
    }
}

/* 0x800ECA24 */
void JagdKrabbe_LobShots(Actor *self)
{
    uint8_t phase;
    JagdKrabbeData *data = JAGD_KRABBE_DATA(self);
    if ((data->battleData.battle.status & JAGD_KRABBE_DEFEATED) != 0) {
        data->battleData.battle.timer = 15;
        self->animation = 36;
        self->spawn.settings.spawnSetting4 = 0;
        self->step = 1;
        return;
    }
    if ((data->battleData.battle.status & JAGD_KRABBE_HURT) != 0) {
        JagdKrabbe_PlaySoundOutsideMessage(self, SOUND_JAGD_KRABBE_HURT);
        data->battleData.battle.timer = 15;
        self->animation = 13;
        self->spawn.settings.spawnSetting4 = 0;
        self->step = 8;
        return;
    }
    if (data->battleData.battle.playerDistance < 3576) {
        self->animation = 15;
        self->spawn.settings.spawnSetting4 = 0;
        self->phase = 2;
    }
    phase = self->phase;
    switch (phase) {
        case 0:
            JagdKrabbe_TurnTowardSavedAngle(self);
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                JagdKrabbe_PlaySoundOutsideMessage(self, SOUND_JAGD_KRABBE_ATTACK_VOICE);
                data->battleData.battle.timer = 120;
                self->animation = 12;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
            }
            break;
        case 1:
            JagdKrabbe_TurnTowardSavedAngle(self);
            if ((data->battleData.battle.timer & 3) == 0) {
                PlaySoundAt(SOUND_JAGD_KRABBE_LOB_SHOT, 0);
                JagdKrabbe_LobShotAtPlayer(self);
            }
            data->battleData.battle.timer--;
            if (data->battleData.battle.timer == 0) {
                self->animation = 15;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                return;
            }
            break;
        case 2:
            if ((((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0))) {
                data->battleData.battle.timer = 30;
                self->animation = 6;
                self->spawn.settings.spawnSetting4 = 0;
                self->step = 0;
                self->phase = 0;
                return;
            }
            break;
    }
}

/* 0x800EE5A4 */
void JagdKrabbe_PokteArrival_Init(Actor *self, JagdKrabbeData *data, EventScene *scene)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->collisionShape = &g_jagdKrabbePokteCollisionShape;
    self->animation = 6;
    self->previousAnimation = ANIMATION_NONE;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->acceleration = 0;
    *(uint32_t *)&self->acceleration.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    *(uint32_t *)&self->pitchAcceleration = 0;
    self->airborne = 1;
    data->battleData.scene.flags = 0;
    data->battleData.scene.sceneFlags |= JAGD_KRABBE_SCENE_CASTS_SHADOW;
    ENTITY_START_STATE(self, 1);
    JagdKrabbe_RunAction(self, data, scene);
}

/* 0x800EE128 */
void JagdKrabbe_SpawnDustPuffPair(Actor *self)
{
    short *spawnCount;
    JagdKrabbeExtra *extra;
    short spot[4];
    extra = JAGD_KRABBE_DATA(self)->battleData.battle.extra;
    spot[0] = -704;
    spot[1] = 0;
    spot[2] = 0;
    SpawnDustPuffAtRotatedOffset(self, 4, self->rotation.heading, spot);
    spot[0] = 704;
    spot[1] = 0;
    spot[2] = 0;
    SpawnDustPuffAtRotatedOffset(self, 4, self->rotation.heading, spot);
    spawnCount = &extra->spawnTurn;
    *spawnCount += 1;
}

/* 0x800EEC20 */
void JagdKrabbe_Variant2_Init(Actor *self, EventScene *scene)
{
    JagdKrabbeData *data;
    int attached;
    uint32_t partIndex;
    ModelPartGroup *partGroup;
    uint32_t group;
    data = (JagdKrabbeData *)&self->data;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(data, &self->data.words[7]);
    ENTITY_START_STATE(self, 1);
    self->collisionShape = &g_jagdKrabbeVariant2CollisionShape;
    self->animation = 36;
    self->previousAnimation = ANIMATION_NONE;
    self->velocity.y = 0;
    data->battleData.scene.flags |= 2;
    data->battleData.scene.sceneFlags = 0;
    data->battleData.scene.baseHeight = self->position.components.y.parts.units + 64;
    self->tint = 0;
    group = 0;
    do {
        partGroup = GetModelPartGroup(self, group);
        partIndex = 0;
        do {
            partGroup->positions[partIndex].blend = 0x4210;
            partIndex++;
        } while (partIndex < 4);
        group++;
    } while (group < 3);
    partGroup = GetModelPartGroup(self, 3);
    partGroup->positions[0].blend = 0x4210;
    if ((self->spawn.settings.spawnSetting & 1) != 0) {
        *(signed char *)&self->parts[1].display |= PART_HIDDEN;
        *(signed char *)&self->parts[2].display |= PART_HIDDEN;
        *(signed char *)&self->parts[3].display |= PART_HIDDEN;
        *(signed char *)&self->parts[4].display |= PART_HIDDEN;
    }
    if ((self->spawn.settings.spawnSetting & 2) != 0) {
        *(signed char *)&self->parts[5].display |= PART_HIDDEN;
        *(signed char *)&self->parts[6].display |= PART_HIDDEN;
        *(signed char *)&self->parts[7].display |= PART_HIDDEN;
        *(signed char *)&self->parts[8].display |= PART_HIDDEN;
    }
}

/* 0x800ED0F4 */
void JagdKrabbe_TurnTowardSavedAngle(Actor *self)
{
    JagdKrabbe_TurnTowardAngleSlowly(self, (int)JAGD_KRABBE_DATA(self)->battleData.battle.playerHeading);
}

/* 0x800EE440 */
void JagdKrabbe_PlaySoundOutsideMessage(Actor *self, int sound)
{
    int messageBoxStatus;
    if (((JAGD_KRABBE_DATA(self)->battleData.battle.status &
          (JAGD_KRABBE_SAY_HALF_LIFE_LINE | JAGD_KRABBE_SAY_THIRD_LIFE_LINE | JAGD_KRABBE_UNDER_QUARTER_LIFE)) != 0) &&
        (messageBoxStatus = GetMessageBoxStatus(4), messageBoxStatus != 0)) {
        return;
    }
    PlaySoundAt(sound, 0);
}

/* 0x800EDC1C */
void JagdKrabbe_SpawnSlamBlast(void *self, ShortVector *position)
{
    SceneObject *effect;
    effect = CreateStageObject();
    if (effect != 0) {
        effect->flags = 1;
        effect->type = 3;
        effect->spawnFlags |= 2;
        effect->variant = 7;
        effect->spawn.settings.spawnSetting = 1;
        effect->spawn.settings.spawnSetting2 = 0;
        effect->position.components.x.parts.units = position->x;
        effect->position.components.y.parts.units = position->y;
        effect->position.components.z.parts.units = position->z;
    }
}

/* 0x800EE48C */
void UpdateJagdKrabbe_Variant1(Actor *self)
{
    JagdKrabbeData *data = JAGD_KRABBE_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_jagdKrabbeVariant1States[(uint32_t)self->state](self, data, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((self->animation != self->previousAnimation) ||
            ((data->battleData.scene.sceneFlags & JAGD_KRABBE_SCENE_HOLD_ANIMATION) != 0)) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              (uint32_t)JAGD_KRABBE_DATA(self)->battleData.scene.flags);
        } else {
            StepPrimaryAnimation(self);
        }
        if ((data->battleData.scene.sceneFlags & JAGD_KRABBE_SCENE_CASTS_SHADOW) != 0) {
            AddShadow((struct EntityBody *)self, 256, 256, 0);
        }
    }
}

/* 0x800ECBD8 */
void JagdKrabbe_RecoverFromHit(Actor *self)
{
    JagdKrabbeData *data = JAGD_KRABBE_DATA(self);
    if ((data->battleData.battle.status & JAGD_KRABBE_DEFEATED) != 0) {
        data->battleData.battle.timer = 15;
        self->animation = 36;
        self->spawn.settings.spawnSetting4 = 0;
        self->step = 1;
        return;
    }
    data->battleData.battle.timer--;
    if (data->battleData.battle.timer == 0) {
        data->battleData.battle.timer = 10;
        data->battleData.battle.status &= ~(JAGD_KRABBE_HURT | 0x2000 | JAGD_KRABBE_FIRE_BACKWARD);
        self->animation = 6;
        self->spawn.settings.spawnSetting4 = 0;
        self->step = 0;
        self->phase = 0;
    }
}

/* 0x800EE02C */
void JagdKrabbe_SpawnDustPuffAtNextAngle(Actor *self)
{
    short *spawnCount;
    JagdKrabbeExtra *extra;
    short spot[4];
    extra = JAGD_KRABBE_DATA(self)->battleData.battle.extra;
    spot[0] = 0;
    spot[1] = 0;
    spot[2] = 0;
    NEXT_RANDOM2();
    SpawnDustPuffAtRotatedOffset(self, 1, (extra->spawnTurn & 7) * 0x200 | (g_randomSeed & 0x1ff), spot);
    spawnCount = &extra->spawnTurn;
    *spawnCount += 1;
}

/* 0x800EE0B0 */
void JagdKrabbe_SpawnOffsetDustPuffAtNextAngle(Actor *self, short *spot)
{
    short *spawnCount;
    JagdKrabbeExtra *extra;
    extra = JAGD_KRABBE_DATA(self)->battleData.battle.extra;
    NEXT_RANDOM2();
    SpawnDustPuffAtRotatedOffset(self, 1, (extra->spawnTurn & 7) * 0x200 | (g_randomSeed & 0x1ff), spot);
    spawnCount = &extra->spawnTurn;
    *spawnCount += 1;
}

/* 0x800EE9DC */
void JagdKrabbe_PokteArrival_PlayAnimation31OnCue3(Actor *self, JagdKrabbeData *data, EventScene *scene)
{
    if (scene->actorTimeData.actor.actorTime == 0) {
        self->step = 0;
    }
    switch (self->step) {
        case 0:
            data->battleData.scene.sceneFlags &= ~JAGD_KRABBE_SCENE_HOLD_ANIMATION;
            self->animation = 31;
            self->step++;
            break;
        case 1:
            if ((((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0))) {
                self->animation = 6;
                self->step++;
                return;
            }
            break;
    }
}

/* 0x800EE284 */
void JagdKrabbe_SpawnExplosion(const void *self, PartPosition *position)
{
    Model *effect;
    effect = CreateCommonModel();
    if (effect != 0) {
        effect->flags = 1;
        effect->spawnFlags |= 2;
        effect->type = 7;
        effect->variant = 0;
        effect->position.components.x.parts.units = position->x;
        effect->position.components.y.parts.units = position->y;
        effect->position.components.z.parts.units = position->z;
        effect->spawn.values.spawnValue = 256;
        effect->spawn.values.spawnValue2 = 0;
    }
}

/* 0x800EEA58 */
void JagdKrabbe_SettleOnFloor(Actor *self, JagdKrabbeData *data, EventScene *scene)
{
    uint16_t floorHeight;
    int mapHit;
    if (scene->actorTimeData.actor.actorTime == 0) {
        self->animation = 6;
        mapHit = TestEntityMapCollision(self);
        if (mapHit != 0) {
            MoveEntityWithMapCollision((struct EntityBody *)self);
        }
        floorHeight = GetEntityFloorHeight(self);
        self->position.components.y.parts.units = floorHeight;
    }
}

/* 0x800EEAAC */
void JagdKrabbe_SettleOnFloor2(Actor *self, JagdKrabbeData *data, EventScene *scene)
{
    uint16_t floorHeight;
    int mapHit;
    if (scene->actorTimeData.actor.actorTime == 0) {
        self->animation = 6;
        mapHit = TestEntityMapCollision(self);
        if (mapHit != 0) {
            MoveEntityWithMapCollision((struct EntityBody *)self);
        }
        floorHeight = GetEntityFloorHeight(self);
        self->position.components.y.parts.units = floorHeight;
    }
}

/* 0x800EBC20 */
void JagdKrabbe_WaitAndSetDefeatedFlag(Actor *self)
{
    Player *player = &g_player;
    JagdKrabbeData *data = JAGD_KRABBE_DATA(self);
    if (data->battleData.battle.timer == 5) {
        PlaySoundAt(SOUND_JAGD_KRABBE_DEFEAT_VOICE, 0);
    }
    data->battleData.battle.timer--;
    if ((data->battleData.battle.timer == 0) && (0 <= player->life)) {
        SetGameFlag(FLAG_JAGD_KRABBE_DEFEATED);
    }
}

/* 0x800EC364 */
/* The Japanese version requires a closer heading before the attack. */
void JagdKrabbe_FireShotsAtPlayer(Actor *self)
{
    JagdKrabbeData *data = JAGD_KRABBE_DATA(self);
    int angleLeft;
    if ((data->battleData.battle.status & JAGD_KRABBE_DEFEATED) != 0) {
        data->battleData.battle.timer = 15;
        self->animation = 36;
        self->spawn.settings.spawnSetting4 = 0;
        self->step = 1;
        return;
    }
    if ((data->battleData.battle.status & JAGD_KRABBE_HURT) != 0) {
        JagdKrabbe_PlaySoundOutsideMessage(self, SOUND_JAGD_KRABBE_HURT);
        data->battleData.battle.timer = 15;
        self->animation = 13;
        self->spawn.settings.spawnSetting4 = 0;
        self->step = 8;
        return;
    }
    angleLeft = JagdKrabbe_TurnTowardAngle(self, (int)data->battleData.battle.playerHeading, 256, 4);
    switch (self->phase) {
        case 0:
            if (abs(angleLeft) < JAGD_KRABBE_ATTACK_TURN_RANGE) {
                data->battleData.battle.timer = 30;
                self->turnSpeed = 0;
                self->turnAcceleration = 4;
                self->animation = 10;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                return;
            }
            JagdKrabbe_SpawnDustPuffPair(self);
            break;
        case 1:
            if ((data->battleData.battle.timer & 1) != 0) {
                self->moveHeading = (self->moveHeading == 64) ? -64 : 64;
                FireJagdKrabbeShot(self);
            }
            data->battleData.battle.timer--;
            if (data->battleData.battle.timer == 0) {
                self->animation = 9;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                return;
            }
            break;
        case 2:
            if ((((signed char)self->animationStatus & ANIMATION_FINISHED) != 0)) {
                data->battleData.battle.timer = 5;
                self->animation = 6;
                self->spawn.settings.spawnSetting4 = 0;
                self->step = 0;
                self->phase = 0;
                return;
            }
            break;
    }
}

/* 0x800EC518 */
/* Turns its back to the player first. The Japanese version turns closer before it fires. */
void JagdKrabbe_TurnAwayAndFireShots(Actor *self)
{
    JagdKrabbeData *data = JAGD_KRABBE_DATA(self);
    int angleLeft;
    if ((data->battleData.battle.status & JAGD_KRABBE_DEFEATED) != 0) {
        data->battleData.battle.timer = 15;
        self->animation = 36;
        self->spawn.settings.spawnSetting4 = 0;
        self->step = 1;
        return;
    }
    if ((data->battleData.battle.status & JAGD_KRABBE_HURT) != 0) {
        JagdKrabbe_PlaySoundOutsideMessage(self, SOUND_JAGD_KRABBE_HURT);
        data->battleData.battle.timer = 15;
        self->animation = 13;
        self->spawn.settings.spawnSetting4 = 0;
        self->step = 8;
        return;
    }
    angleLeft =
        JagdKrabbe_TurnTowardAngle(self, data->battleData.battle.playerHeading + ANGLE_180 & ANGLE_MASK, 256, 4);
    switch (self->phase) {
        case 0:
            if (abs(angleLeft) < JAGD_KRABBE_ATTACK_TURN_RANGE) {
                data->battleData.battle.timer = 30;
                self->turnSpeed = 0;
                self->turnAcceleration = 4;
                self->animation = 12;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                return;
            }
            JagdKrabbe_SpawnDustPuffPair(self);
            break;
        case 1:
            if ((data->battleData.battle.timer & 1) != 0) {
                self->moveHeading = (self->moveHeading == 64) ? -64 : 64;
                FireJagdKrabbeShot(self);
            }
            data->battleData.battle.timer--;
            if (data->battleData.battle.timer == 0) {
                self->animation = 15;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                return;
            }
            break;
        case 2:
            if ((((signed char)self->animationStatus & ANIMATION_FINISHED) != 0)) {
                data->battleData.battle.timer = 5;
                data->battleData.battle.status &= ~JAGD_KRABBE_FIRE_BACKWARD;
                self->animation = 6;
                self->spawn.settings.spawnSetting4 = 0;
                self->step = 0;
                self->phase = 0;
                return;
            }
            break;
    }
}

/* 0x800EEB00 */
void UpdateJagdKrabbe_Variant2(Actor *self)
{
    JagdKrabbeData *data = JAGD_KRABBE_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    if (self->state == 0) {
        JagdKrabbe_Variant2_Init(self, &g_eventScene);
    } else {
        JagdKrabbe_Variant2_ExplodeAndRemove(self, &g_eventScene);
    }
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((self->animation != self->previousAnimation) || ((data->battleData.scene.flags & 1) != 0)) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, (uint32_t)data->battleData.scene.sceneFlags);
        } else {
            StepPrimaryAnimation(self);
        }
        if ((data->battleData.scene.flags & 2) != 0) {
            AddShadow((struct EntityBody *)self, 256, 256, 0);
        }
    }
}

/* 0x800EB290 */
void UpdateJagdKrabbe(Actor *self)
{
    PartPosition *part;
    int i;
    i = 0;
    do {
        part = GetModelPartPosition(self, i);
        part->blend = (uint32_t)(short)(signed char)self->spawn.settings.spawnSetting |
                      (uint32_t)(short)(signed char)self->spawn.settings.spawnSetting2 << 5 |
                      (uint32_t)(short)(signed char)self->spawn.settings.spawnSetting3 << 10;
        i++;
    } while (i < 13);
    g_jagdKrabbeStates[self->state](self);
    AddShadow((struct EntityBody *)self, 256, 256, 0);
}

/* 0x800EB4DC */
void JagdKrabbe_RunBattleSteps(Actor *self)
{
    EntityBody *player;
    JagdKrabbeExtra *extra;
    JagdKrabbeData *data;
    EntityPosition target;

    player = &g_playerEntity;
    data = (JagdKrabbeData *)&self->data;
    extra = data->battleData.battle.extra;
    target.x.value = player->position.components.x.value;
    target.y.value = player->position.components.y.value - WORLD_UNITS(128);
    target.z.value = player->position.components.z.value;
    self->previousAnimation = self->animation;
    *(WorldPoint *)&self->previousPosition = *(WorldPoint *)&self->position;
    SAVE_PREVIOUS_FACING(self);
    extra->previousMoveHeading = extra->moveHeading;
    if (extra->attackCooldown != 0) {
        extra->attackCooldown--;
    }
    data->battleData.battle.playerDistance = GetDistanceXZ(&target, &self->position.coordinates);
    data->battleData.battle.playerHeading = GetHeadingTo(&target, &self->position.coordinates);
    data->battleData.battle.playerPitch = ANGLE_180 - GetPitchTo(&target, &self->position.coordinates);
    if (self->life > (*(short *)&self->maxLife >> 1)) {
        extra->tauntTimer--;
        if (extra->tauntTimer == 0) {
            if (GetMessageBoxStatus(4) == 0) {
                extra->tauntTimer = 300;
                JagdKrabbe_SayRandomLine(self);
            } else {
                extra->tauntTimer = 1;
            }
        }
    } else if (GetMessageBoxStatus(4) == 0) {
        if ((data->battleData.battle.status & JAGD_KRABBE_SAY_HALF_LIFE_LINE) != 0) {
            data->battleData.battle.status &= ~JAGD_KRABBE_SAY_HALF_LIFE_LINE;
            OpenMessageBox(4, DIALOGUE_TEXT_TABLE, g_jagdKrabbeLine1.halves.text);
        }
        if ((data->battleData.battle.status & JAGD_KRABBE_SAY_THIRD_LIFE_LINE) != 0) {
            data->battleData.battle.status &= ~JAGD_KRABBE_SAY_THIRD_LIFE_LINE;
            OpenMessageBox(4, DIALOGUE_TEXT_TABLE, g_jagdKrabbeLine2.halves.text);
        }
        if ((data->battleData.battle.status & JAGD_KRABBE_SAY_SIXTH_LIFE_LINE) != 0) {
            data->battleData.battle.status &= ~JAGD_KRABBE_SAY_SIXTH_LIFE_LINE;
            OpenMessageBox(4, DIALOGUE_TEXT_TABLE, g_jagdKrabbeLine3.halves.text);
        }
    }
    g_jagdKrabbeBattleSteps[self->step](self);
    self->velocity.x += self->acceleration.x;
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    MovePositionAtHeading(&self->position.coordinates, extra->moveHeading, self->velocity.x, self->velocity.y,
                          self->velocity.z);
    if (self->position.components.z.parts.units >= 4096) {
        self->position.components.z.parts.units = 4096;
        if ((data->battleData.battle.status & JAGD_KRABBE_BOUNCES_OFF_WALLS) != 0) {
            extra->moveHeading += 2048;
        }
    } else if (self->position.components.z.parts.units <= -3584) {
        self->position.components.z.parts.units = -3584;
        if ((data->battleData.battle.status & JAGD_KRABBE_BOUNCES_OFF_WALLS) != 0) {
            extra->moveHeading += 2048;
        }
    }
    if (extra->moveHeading >= 2048) {
        extra->moveHeading -= 4096;
    }
    if (extra->moveHeading < -2048) {
        extra->moveHeading += 4096;
    }
    JagdKrabbe_MoveWithBounce(self);
    if ((data->battleData.battle.status & JAGD_KRABBE_ON_FLOOR) != 0) {
        self->position.components.y.parts.units = GetEntityFloorHeight(self);
    }
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, (signed char)self->spawn.settings.spawnSetting4);
    } else {
        StepPrimaryAnimation(self);
    }
    if ((data->battleData.battle.status & (JAGD_KRABBE_IGNORES_DAMAGE | JAGD_KRABBE_HURT)) == 0) {
        JagdKrabbe_TakeDamage(self);
    } else {
        extra->staggerDamage = 0;
    }
    JagdKrabbe_SetHitShapes(self);
}

/* 0x800ECC60 */
void JagdKrabbe_SpinAndSlideAtPlayer(Actor *self)
{
    JagdKrabbeExtra *extra;
    JagdKrabbeData *data;
    int floorHeight;
    int step;
    short dustSpot[3];
    data = (JagdKrabbeData *)&self->data;
    extra = data->battleData.battle.extra;
    switch (self->phase) {
        case 0:
            PlaySoundAt(SOUND_JAGD_KRABBE_SPIN_START, &self->position.coordinates);
            data->battleData.battle.timer = 14;
            data->battleData.battle.status &= ~JAGD_KRABBE_ON_FLOOR;
            self->velocity.y = -768;
            self->acceleration.y = 32;
            self->animation = 32;
            self->phase++;
            return;
        case 1:
            if (--data->battleData.battle.timer == 0) {
                self->velocity.y = 256;
                data->battleData.battle.timer = 600;
                extra->moveHeading = data->battleData.battle.playerHeading;
                extra->bouncesLeft = 3;
                self->turnSpeed = 0;
                self->turnAcceleration = 4;
                self->acceleration.y = 0;
                self->phase++;
                return;
            }
            break;
        case 2:
            floorHeight = GetEntityFloorHeight(self);
            if (self->position.components.y.parts.units > floorHeight - 128) {
                self->position.components.y.parts.units = floorHeight - 128;
            }
            self->turnSpeed += self->turnAcceleration;
            if (self->turnSpeed > 266) {
                self->turnSpeed = 266;
            }
            self->rotation.heading = (self->rotation.heading + self->turnSpeed) & ANGLE_MASK;
            if ((self->rotation.heading & 0x800) != (self->previousRotation.heading & 0x800)) {
                PlaySoundAt(SOUND_JAGD_KRABBE_SPIN, &self->position.coordinates);
            }
            if (data->battleData.battle.timer < 510) {
                if (self->velocity.z > -512) {
                    self->acceleration.z = -16;
                } else {
                    self->velocity.z = -512;
                    self->acceleration.z = 0;
                }
                for (step = 0; step < 2; step++) {
                    self->velocity.x += self->acceleration.x;
                    self->velocity.y += self->acceleration.y;
                    self->velocity.z += self->acceleration.z;
                    MovePositionAtHeading(&self->position.coordinates, extra->moveHeading, self->velocity.x,
                                          self->velocity.y, self->velocity.z);
                    JagdKrabbe_MoveWithBounce(self);
                    *(WorldPoint *)&self->previousPosition = *(WorldPoint *)&self->position;
                    SAVE_PREVIOUS_FACING(self);
                    if (self->velocity.z > -512) {
                        self->acceleration.z = -16;
                    } else {
                        self->velocity.z = -512;
                        self->acceleration.z = 0;
                    }
                }
                dustSpot[0] = 0;
                dustSpot[1] = 0;
                dustSpot[2] = -256;
                JagdKrabbe_SpawnOffsetDustPuffAtNextAngle(self, dustSpot);
            }
            if (--data->battleData.battle.timer == 0) {
                self->velocity.y = 0;
                self->animation = 31;
                self->acceleration.y = 16;
                self->phase++;
                return;
            }
            break;
        case 3:
            self->turnSpeed -= self->turnAcceleration;
            if (self->turnSpeed < 0) {
                self->turnSpeed = 0;
            }
            self->rotation.heading = (self->rotation.heading + self->turnSpeed) & ANGLE_MASK;
            if ((self->rotation.heading & 0x800) != (self->previousRotation.heading & 0x800)) {
                PlaySoundAt(SOUND_JAGD_KRABBE_SPIN, &self->position.coordinates);
            }
            if (self->velocity.z < 0) {
                self->acceleration.z = 16;
            } else {
                self->acceleration.z = 0;
                self->velocity.z = 0;
            }
            for (step = 0; step < 2; step++) {
                self->velocity.x += self->acceleration.x;
                self->velocity.y += self->acceleration.y;
                self->velocity.z += self->acceleration.z;
                MovePositionAtHeading(&self->position.coordinates, extra->moveHeading, self->velocity.x,
                                      self->velocity.y, self->velocity.z);
                JagdKrabbe_MoveWithBounce(self);
                *(WorldPoint *)&self->previousPosition = *(WorldPoint *)&self->position;
                SAVE_PREVIOUS_FACING(self);
                if (self->velocity.z < 0) {
                    self->acceleration.z = 16;
                } else {
                    self->acceleration.z = 0;
                    self->velocity.z = 0;
                }
            }
            floorHeight = GetEntityFloorHeight(self);
            if (self->position.components.y.parts.units >= floorHeight) {
                self->position.components.y.parts.units = floorHeight;
                self->acceleration.y = 0;
                self->velocity.y = 0;
            }
            if (self->turnSpeed == 0) {
                data->battleData.battle.timer = 15;
                data->battleData.battle.status =
                    (data->battleData.battle.status | JAGD_KRABBE_ON_FLOOR) &
                    ~(JAGD_KRABBE_ATTACKING | JAGD_KRABBE_BOUNCES_OFF_WALLS | JAGD_KRABBE_IGNORES_DAMAGE);
                extra->attackCooldown = 600;
                self->step = 0;
                self->phase = 0;
            }
            break;
    }
}

/* ABS evaluates its argument twice, so turning runs twice. */
/* 0x800EC6E4 */
void JagdKrabbe_JumpAtPlayer(Actor *self)
{
    uint32_t status;
    JagdKrabbeExtra *extra;
    int floorHeight;
    short dustSpot[4];
    JagdKrabbeData *data = JAGD_KRABBE_DATA(self);
    extra = data->battleData.battle.extra;
    switch (self->phase) {
        case 0:
            if (ABS(JagdKrabbe_TurnTowardAngle(self, (int)data->battleData.battle.playerHeading, 256, 4)) < 16) {
                JagdKrabbe_PlaySoundOutsideMessage(self, SOUND_JAGD_KRABBE_ATTACK_VOICE);
                self->animation = 28;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
            } else {
                JagdKrabbe_SpawnDustPuffPair(self);
            }
            return;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                PlaySoundAt(SOUND_JAGD_KRABBE_JUMP, 0);
                data->battleData.battle.status &= ~JAGD_KRABBE_ON_FLOOR;
                extra->moveHeading = data->battleData.battle.playerHeading;
                self->animation = 29;
                self->spawn.settings.spawnSetting4 = 0;
                self->velocity.x = 0;
                self->velocity.y = data->battleData.battle.jumpSpeed;
                status = data->battleData.battle.status;
                if ((status & JAGD_KRABBE_LONG_JUMP) != 0) {
                    data->battleData.battle.status = status & ~JAGD_KRABBE_LONG_JUMP;
                    self->velocity.z = -1408;
                    self->acceleration.y = 32;
                } else if ((status & JAGD_KRABBE_MEDIUM_JUMP) != 0) {
                    data->battleData.battle.status = status & ~JAGD_KRABBE_MEDIUM_JUMP;
                    self->velocity.z = -1152;
                    self->acceleration.y = 52;
                } else {
                    self->velocity.z = -896;
                    self->acceleration.y = 72;
                }
                self->airborne = 1;
                self->phase++;
                return;
            }
            break;
        case 2:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 30;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                return;
            }
            break;
        case 3:
            floorHeight = GetEntityFloorHeight(self);
            if ((int)self->position.components.y.parts.units >= floorHeight - 1024) {
                dustSpot[0] = 0;
                dustSpot[1] = 0;
                dustSpot[2] = -256;
                JagdKrabbe_SpawnOffsetDustPuffAtNextAngle(self, dustSpot);
            }
            if ((signed char)self->airborne == 0) {
                PlaySoundAt(SOUND_JAGD_KRABBE_LAND, 0);
                StartCameraShakeAt(8192, 1024, 256, 4096, &self->position.coordinates);
                data->battleData.battle.timer = 54;
                data->battleData.battle.status = (data->battleData.battle.status | JAGD_KRABBE_ON_FLOOR) &
                                                 ~(JAGD_KRABBE_NO_STAGGER_BUILDUP | JAGD_KRABBE_IGNORES_DAMAGE);
                *(uint32_t *)&self->velocity = 0;
                *(uint32_t *)&self->velocity.z = 0;
                self->acceleration.y = 0;
                self->animation = 31;
                if ((data->battleData.battle.status & JAGD_KRABBE_HURT) != 0) {
                    JagdKrabbe_PlaySoundOutsideMessage(self, SOUND_JAGD_KRABBE_HURT);
                    data->battleData.battle.timer = 15;
                    self->animation = 13;
                    self->spawn.settings.spawnSetting4 = 0;
                    self->step = 8;
                } else {
                    self->spawn.settings.spawnSetting4 = 0;
                    self->phase++;
                }
                return;
            }
            break;
        case 4:
            if ((data->battleData.battle.status & JAGD_KRABBE_HURT) != 0) {
                JagdKrabbe_PlaySoundOutsideMessage(self, SOUND_JAGD_KRABBE_HURT);
                data->battleData.battle.timer = 15;
                self->animation = 13;
                self->spawn.settings.spawnSetting4 = 0;
                self->step = 8;
                return;
            }
            if (38 < data->battleData.battle.timer) {
                dustSpot[0] = 0;
                dustSpot[1] = 0;
                dustSpot[2] = -256;
                JagdKrabbe_SpawnOffsetDustPuffAtNextAngle(self, dustSpot);
            }
            data->battleData.battle.timer--;
            if (data->battleData.battle.timer == 0) {
                data->battleData.battle.timer = 1;
                data->battleData.battle.status &= ~JAGD_KRABBE_ATTACKING;
                self->step = 0;
                self->phase = 0;
            }
    }
}

/* 0x800FA198 */
ActorFunc g_jagdKrabbeStates[2] = { JagdKrabbe_Init, JagdKrabbe_RunBattleSteps };

/* 0x800FA1E8 */
JagdKrabbeMessageLine g_jagdKrabbeLine1 = { 0x94 };

/* 0x800FA1EC */
JagdKrabbeMessageLine g_jagdKrabbeLine2 = { 0x95 };

/* ABS evaluates its argument twice, so this turns twice per frame. */
/* 0x800EBC9C */
void JagdKrabbe_SpinInPlaceAndFire(Actor *self)
{
    short playerHeading;
    short angle;
    JagdKrabbeData *data = (JagdKrabbeData *)&self->data;
    if ((data->battleData.battle.status & JAGD_KRABBE_DEFEATED) != 0) {
        data->battleData.battle.timer = 15;
        self->animation = 36;
        self->spawn.settings.spawnSetting4 = 0;
        self->step = 1;
        return;
    }
    switch (self->phase) {
        case 0:
            if (ABS(JagdKrabbe_TurnTowardAngle(self, (int)data->battleData.battle.playerHeading, 256, 4)) < 16) {
                PlaySoundAt(SOUND_JAGD_KRABBE_SPIN_START, &self->position.coordinates);
                data->battleData.battle.timer = 8;
                self->animation = 39;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
            } else {
                JagdKrabbe_SpawnDustPuffPair(self);
            }
            return;
        case 1:
            data->battleData.battle.timer--;
            if (data->battleData.battle.timer == 0) {
                JagdKrabbe_PlaySoundOutsideMessage(self, SOUND_JAGD_KRABBE_SPIN_VOICE);
                data->battleData.battle.timer = 75;
                self->turnSpeed = 0;
                self->turnAcceleration = 4;
                self->phase++;
                return;
            }
            break;
        case 2:
            JagdKrabbe_SpawnDustPuffAtNextAngle(self);
            self->turnSpeed += self->turnAcceleration;
            if (133 < self->turnSpeed) {
                self->turnSpeed = 133;
            }
            self->rotation.heading = (self->rotation.heading + self->turnSpeed) & ANGLE_MASK;
            if ((self->rotation.heading & 0x800) != (self->previousRotation.heading & 0x800)) {
                PlaySoundAt(SOUND_JAGD_KRABBE_SPIN, &self->position.coordinates);
            }
            data->battleData.battle.timer--;
            if (data->battleData.battle.timer == 0) {
                data->battleData.battle.timer = 120;
                self->phase++;
                return;
            }
            break;
        case 3:
            JagdKrabbe_SpawnDustPuffAtNextAngle(self);
            self->rotation.heading = (self->rotation.heading + self->turnSpeed) & ANGLE_MASK;
            if ((self->rotation.heading & 0x800) != (self->previousRotation.heading & 0x800)) {
                PlaySoundAt(SOUND_JAGD_KRABBE_SPIN, &self->position.coordinates);
            }
            angle = self->rotation.heading;
            if (ANGLE_180 <= angle) {
                angle -= ANGLE_360;
            }
            playerHeading = data->battleData.battle.playerHeading;
            if (ANGLE_180 <= playerHeading) {
                playerHeading -= ANGLE_360;
            }
            angle = (angle - playerHeading < 0) ? playerHeading - angle : angle - playerHeading;
            angle &= ANGLE_MASK;
            if (angle >= ANGLE_180) {
                angle = ANGLE_360 - angle;
            }
            if (angle >= 1664) {
                data->battleData.battle.status |= JAGD_KRABBE_FIRE_BACKWARD;
                self->moveHeading = -64;
                FireJagdKrabbeShot(self);
                self->moveHeading = 64;
                FireJagdKrabbeShot(self);
            } else if (angle <= 384) {
                data->battleData.battle.status &= ~JAGD_KRABBE_FIRE_BACKWARD;
                self->moveHeading = -64;
                FireJagdKrabbeShot(self);
                self->moveHeading = 64;
                FireJagdKrabbeShot(self);
            }
            data->battleData.battle.timer--;
            if (data->battleData.battle.timer == 0) {
                data->battleData.battle.status &= ~JAGD_KRABBE_FIRE_BACKWARD;
                self->phase++;
                return;
            }
            break;
        case 4:
            JagdKrabbe_SpawnDustPuffAtNextAngle(self);
            self->turnSpeed -= self->turnAcceleration;
            if (self->turnSpeed < 0) {
                self->turnSpeed = 0;
            }
            self->rotation.heading = (self->rotation.heading + self->turnSpeed) & ANGLE_MASK;
            if ((self->rotation.heading & 0x800) != (self->previousRotation.heading & 0x800)) {
                PlaySoundAt(SOUND_JAGD_KRABBE_SPIN, &self->position.coordinates);
            }
            if (self->turnSpeed == 0) {
                PlaySoundAt(SOUND_JAGD_KRABBE_SPIN_STOP, &self->position.coordinates);
                self->animation = 40;
                self->spawn.settings.spawnSetting4 = 0;
                data->battleData.battle.status = (data->battleData.battle.status | JAGD_KRABBE_ON_FLOOR) &
                                                 ~(JAGD_KRABBE_ATTACKING | JAGD_KRABBE_NO_STAGGER_BUILDUP);
                if ((data->battleData.battle.status & JAGD_KRABBE_HURT) != 0) {
                    JagdKrabbe_PlaySoundOutsideMessage(self, SOUND_JAGD_KRABBE_HURT);
                    data->battleData.battle.timer = 15;
                    self->animation = 13;
                    self->spawn.settings.spawnSetting4 = 0;
                    self->step = 8;
                } else {
                    data->battleData.battle.timer = 15;
                    self->phase++;
                }
                return;
            }
            break;
        case 5:
            if ((data->battleData.battle.status & JAGD_KRABBE_HURT) != 0) {
                JagdKrabbe_PlaySoundOutsideMessage(self, SOUND_JAGD_KRABBE_HURT);
                data->battleData.battle.timer = 15;
                self->animation = 13;
                self->spawn.settings.spawnSetting4 = 0;
                self->step = 8;
                return;
            }
            data->battleData.battle.timer--;
            if (data->battleData.battle.timer == 0) {
                data->battleData.battle.timer = 30;
                self->animation = 6;
                self->spawn.settings.spawnSetting4 = 0;
                self->step = 0;
                self->phase = 0;
            }
    }
}

/* 0x800ED13C */
int JagdKrabbe_TurnTowardAngle(Actor *self, int targetAngle, int maxSpeed, int accelShift)
{
    int delta;
    int steps;
    int brakingAngle;
    delta = ShortestAngleDelta12(self->rotation.heading, targetAngle);
    if (self->turnSpeed < maxSpeed) {
        steps = self->turnSpeed >> accelShift;
        brakingAngle = (steps * (steps + 1) >> 1) * (1 << accelShift);
        if (ABS(delta) > brakingAngle) {
            ACTOR_DATA(self)->turning.turnAcceleration = 1 << accelShift;
        } else {
            ACTOR_DATA(self)->turning.turnAcceleration = -(1 << accelShift);
        }
    } else {
        ACTOR_DATA(self)->turning.turnAcceleration = 0;
    }
    if (delta != 0) {
        steps = self->turnSpeed += ACTOR_DATA(self)->turning.turnAcceleration;
        if (delta >= steps) {
            self->rotation.heading += steps;
        }
        if (delta <= -steps) {
            self->rotation.heading -= steps;
        }
        if (ABS(delta) < steps) {
            self->turnSpeed = ABS(delta);
            ACTOR_DATA(self)->turning.turnAcceleration = 0;
            self->rotation.heading = targetAngle;
        }
    } else {
        self->turnSpeed = 0;
        ACTOR_DATA(self)->turning.turnAcceleration = 0;
        self->rotation.heading = targetAngle;
    }
    return delta;
}

/* 0x800EB87C */
void JagdKrabbe_ChooseAttack(Actor *self)
{
    Player *player = &g_player;
    JagdKrabbeExtra *extra;
    int tries;
    int random;
    int roll;
    signed char attack;
    JagdKrabbeData *data;
    data = JAGD_KRABBE_DATA(self);
    extra = data->battleData.battle.extra;
    if (data->battleData.battle.status & JAGD_KRABBE_DEFEATED) {
        data->battleData.battle.timer = 15;
        self->animation = 36;
        self->spawn.settings.spawnSetting4 = 0;
        self->step = 1;
        return;
    }
    if (--data->battleData.battle.timer == 0) {
        data->battleData.battle.status &= ~JAGD_KRABBE_NO_STAGGER_BUILDUP;
        random = NEXT_RANDOM2() & 0xf;
        for (tries = 3; tries != 0; tries--) {
            if ((data->battleData.battle.status & JAGD_KRABBE_UNDER_QUARTER_LIFE) && extra->attackCooldown == 0) {
                attack = 5;
                break;
            }
            roll = random & 0xf;
            if (data->battleData.battle.playerDistance < 1536) {
                if (roll < 8) {
                    attack = 0;
                } else if (roll < 14) {
                    if ((data->battleData.battle.status & (JAGD_KRABBE_LEFT_CLAW_LOST | JAGD_KRABBE_RIGHT_CLAW_LOST)) ==
                        (JAGD_KRABBE_LEFT_CLAW_LOST | JAGD_KRABBE_RIGHT_CLAW_LOST)) {
                        attack = 2;
                        extra->lastAttack = -1;
                    } else {
                        attack = 1;
                    }
                } else {
                    attack = 2;
                    extra->lastAttack = -1;
                }
            } else if (data->battleData.battle.playerDistance < 3576) {
                if (roll < 1) {
                    attack = 0;
                } else if (roll < 13) {
                    attack = 2;
                    extra->lastAttack = -1;
                } else {
                    attack = 3;
                }
            } else if (roll < 4) {
                attack = 2;
                extra->lastAttack = -1;
            } else {
                attack = roll < 10 ? 3 : 4;
            }
            if (extra->lastAttack != attack) {
                break;
            }
            random >>= 4;
        }
        extra->lastAttack = attack;
        switch (attack) {
            case 0:
                PlaySoundAt(SOUND_JAGD_KRABBE_START_ATTACK, 0);
                data->battleData.battle.status =
                    (data->battleData.battle.status | (JAGD_KRABBE_NO_STAGGER_BUILDUP | JAGD_KRABBE_ATTACKING)) &
                    ~(JAGD_KRABBE_HURT | JAGD_KRABBE_TURN_AWAY_NEXT | JAGD_KRABBE_ON_FLOOR);
                self->acceleration.y = 0;
                self->velocity.y = 0;
                self->step = 2;
                self->phase = 0;
                return;
            case 1:
                PlaySoundAt(SOUND_JAGD_KRABBE_START_ATTACK, 0);
                data->battleData.battle.status &= ~JAGD_KRABBE_TURN_AWAY_NEXT;
                self->step = 3;
                self->phase = 0;
                return;
            case 2:
                PlaySoundAt(SOUND_JAGD_KRABBE_START_ATTACK, 0);
                if (!(data->battleData.battle.status & JAGD_KRABBE_TURN_AWAY_NEXT)) {
                    data->battleData.battle.status |= JAGD_KRABBE_TURN_AWAY_NEXT;
                    self->animation = 9;
                    self->spawn.settings.spawnSetting4 = 0;
                    self->step = 4;
                } else {
                    data->battleData.battle.status =
                        (data->battleData.battle.status & ~JAGD_KRABBE_TURN_AWAY_NEXT) | JAGD_KRABBE_FIRE_BACKWARD;
                    self->animation = 11;
                    self->spawn.settings.spawnSetting4 = 0;
                    self->step = 5;
                }
                self->phase = 0;
                return;
            case 3:
                PlaySoundAt(SOUND_JAGD_KRABBE_START_ATTACK, 0);
                data->battleData.battle.status =
                    (data->battleData.battle.status |
                     (JAGD_KRABBE_NO_STAGGER_BUILDUP | JAGD_KRABBE_IGNORES_DAMAGE | JAGD_KRABBE_ATTACKING)) &
                    ~(JAGD_KRABBE_HURT | JAGD_KRABBE_TURN_AWAY_NEXT);
                extra->moveHeading = data->battleData.battle.playerHeading;
                if (data->battleData.battle.playerDistance <= 3072) {
                    data->battleData.battle.jumpSpeed =
                        CalcArcSpeedY(&self->position.coordinates, &player->position.coordinates, 896, 72, -1);
                } else if (data->battleData.battle.playerDistance <= 6144) {
                    data->battleData.battle.status |= JAGD_KRABBE_MEDIUM_JUMP;
                    data->battleData.battle.jumpSpeed =
                        CalcArcSpeedY(&self->position.coordinates, &player->position.coordinates, 1152, 52, -1);
                } else {
                    data->battleData.battle.status |= JAGD_KRABBE_LONG_JUMP;
                    data->battleData.battle.jumpSpeed =
                        CalcArcSpeedY(&self->position.coordinates, &player->position.coordinates, 1408, 32, -1);
                }
                self->step = 6;
                self->phase = 0;
                return;
            case 4:
                data->battleData.battle.status &= ~JAGD_KRABBE_TURN_AWAY_NEXT;
                self->animation = 11;
                self->spawn.settings.spawnSetting4 = 0;
                self->step = 7;
                self->phase = 0;
                return;
            case 5:
                data->battleData.battle.status =
                    (data->battleData.battle.status |
                     (JAGD_KRABBE_IGNORES_DAMAGE | JAGD_KRABBE_BOUNCES_OFF_WALLS | JAGD_KRABBE_ATTACKING)) &
                    ~JAGD_KRABBE_HURT;
                self->animation = 32;
                self->step = 9;
                self->phase = 0;
                return;
        }
    } else {
        data->battleData.battle.status |= JAGD_KRABBE_NO_STAGGER_BUILDUP;
    }
}

/* 0x800ED294 */
void JagdKrabbe_TakeDamage(Actor *self)
{
    JagdKrabbeData *jagdData;
    JagdKrabbeExtra *hitInfo;
    int damage;
    int i;
    short oldLife;
    short threshold;

    jagdData = JAGD_KRABBE_DATA(self);
    hitInfo = jagdData->battleData.battle.extra;
    damage = 0;
    if (hitInfo->bodyHit.flags & (HIT_FROM_PLAYER | HIT_KNOCKDOWN)) {
        damage = hitInfo->bodyHit.flags & HIT_DAMAGE;
    }
    if (damage == 0) {
        if (hitInfo->pendingDamage > 32) {
            damage = 32;
            hitInfo->pendingDamage -= 32;
        } else {
            damage = hitInfo->pendingDamage;
            hitInfo->pendingDamage = 0;
        }
    } else if (damage > 32) {
        damage = 32;
        hitInfo->pendingDamage = 0;
    } else {
        hitInfo->pendingDamage = 0;
    }
    oldLife = self->life;
    if (jagdData->battleData.battle.status & JAGD_KRABBE_NO_STAGGER_BUILDUP) {
        hitInfo->staggerDamage = 0;
    } else {
        hitInfo->staggerDamage += damage - 2;
        if (hitInfo->staggerDamage < 0) {
            hitInfo->staggerDamage = 0;
        }
    }
    if (damage != 0) {
        GetModelPartPosition(self, 0)->blend = ENTITY_TINT_FLASH;
        for (i = 9; i <= 12; i++) {
            GetModelPartPosition(self, i)->blend = ENTITY_TINT_FLASH;
        }
        if (hitInfo->staggerDamage > 128) {
            jagdData->battleData.battle.status |= JAGD_KRABBE_HURT;
            hitInfo->staggerDamage = 0;
            PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
        } else {
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        }
        if (AddEntityLife(self, -damage) != 0) {
            jagdData->battleData.battle.status |= JAGD_KRABBE_DEFEATED;
        } else {
            threshold = (int16_t)self->maxLife >> 1;
            if (self->life <= threshold && oldLife > threshold) {
                jagdData->battleData.battle.status |= JAGD_KRABBE_SAY_HALF_LIFE_LINE;
            }
            threshold = (int16_t)self->maxLife / 3;
            if (self->life <= threshold && oldLife > threshold) {
                jagdData->battleData.battle.status |= JAGD_KRABBE_SAY_THIRD_LIFE_LINE;
            }
            threshold = (int16_t)self->maxLife >> 2;
            if (self->life <= threshold && oldLife > threshold) {
                jagdData->battleData.battle.status |= JAGD_KRABBE_UNDER_QUARTER_LIFE;
            }
            threshold = (int16_t)self->maxLife / 6;
            if (self->life <= threshold && oldLife > threshold) {
                jagdData->battleData.battle.status |= JAGD_KRABBE_SAY_SIXTH_LIFE_LINE;
            }
        }
    }
    damage = 0;
    if (hitInfo->leftClawHit.flags & (HIT_FROM_PLAYER | HIT_KNOCKDOWN)) {
        damage = hitInfo->leftClawHit.flags & HIT_DAMAGE;
    }
    if (damage != 0 && hitInfo->leftClawLife > 0) {
        for (i = 1; i <= 4; i++) {
            GetModelPartPosition(self, i)->blend = ENTITY_TINT_FLASH;
        }
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        hitInfo->leftClawLife -= damage;
        if (hitInfo->leftClawLife <= 0) {
            jagdData->battleData.battle.status |= JAGD_KRABBE_LEFT_CLAW_LOST;
            for (i = 1; i <= 4; i++) {
                *(signed char *)&self->parts[i].display |= PART_HIDDEN;
                JagdKrabbe_SpawnExplosion(self, GetModelPartPosition(self, i));
            }
            if ((jagdData->battleData.battle.status & JAGD_KRABBE_RIGHT_CLAW_LOST) == 0) {
                JagdKrabbe_PlaySoundOutsideMessage(self, SOUND_JAGD_KRABBE_CLAW_LOST_VOICE);
            } else {
                JagdKrabbe_PlaySoundOutsideMessage(self, SOUND_JAGD_KRABBE_BOTH_CLAWS_LOST_VOICE);
            }
        }
    }
    damage = 0;
    if (hitInfo->rightClawHit.flags & (HIT_FROM_PLAYER | HIT_KNOCKDOWN)) {
        damage = hitInfo->rightClawHit.flags & HIT_DAMAGE;
    }
    if (damage != 0 && hitInfo->rightClawLife > 0) {
        for (i = 5; i <= 8; i++) {
            GetModelPartPosition(self, i)->blend = ENTITY_TINT_FLASH;
        }
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        hitInfo->rightClawLife -= damage;
        if (hitInfo->rightClawLife <= 0) {
            jagdData->battleData.battle.status |= JAGD_KRABBE_RIGHT_CLAW_LOST;
            for (i = 5; i <= 8; i++) {
                *(signed char *)&self->parts[i].display |= PART_HIDDEN;
                JagdKrabbe_SpawnExplosion(self, GetModelPartPosition(self, i));
            }
            if ((jagdData->battleData.battle.status & JAGD_KRABBE_LEFT_CLAW_LOST) == 0) {
                JagdKrabbe_PlaySoundOutsideMessage(self, SOUND_JAGD_KRABBE_CLAW_LOST_VOICE);
            } else {
                JagdKrabbe_PlaySoundOutsideMessage(self, SOUND_JAGD_KRABBE_BOTH_CLAWS_LOST_VOICE);
            }
        }
    }
}

/* 0x800ED728 */
void JagdKrabbe_SetHitShapes(Actor *self)
{
    JagdKrabbeData *data;
    JagdKrabbeExtra *hits;
    HitRecord *bodyHit;
    HitRecord *leftClawHit;
    HitRecord *rightClawHit;
    PartPosition *part;
    PartPosition *partEnd;
    uint8_t unused[16]; /* Dead code - this stack space is never used. */
    short center[3];
    uint32_t hitKind = 0x20000;
    uint32_t flags;
    uint32_t damage;
    uint32_t damageFlags;
    uint32_t warningFlag = HIT_NO_DANGER_WARNING;

    data = JAGD_KRABBE_DATA(self);
    hits = data->battleData.battle.extra;
    hits->bodyHit.flags = 0;
    hits->leftClawHit.flags = 0;
    hits->rightClawHit.flags = 0;
    hits->bodyHit.x = self->previousPosition.x.parts.units;
    hits->bodyHit.z = self->previousPosition.z.parts.units;
    part = GetModelPartPosition(self, 2);
    hits->leftClawHit.x = part->x;
    hits->leftClawHit.z = part->z;
    part = GetModelPartPosition(self, 6);
    hits->rightClawHit.x = part->x;
    hits->rightClawHit.z = part->z;
    bodyHit = &hits->bodyHit;
    leftClawHit = &hits->leftClawHit;
    rightClawHit = &hits->rightClawHit;
    flags = 0;
    if ((data->battleData.battle.status & JAGD_KRABBE_ATTACKING) == 0) {
        damage = data->battleData.battle.stats->contactDamage;
    } else {
        damage = data->battleData.battle.stats->secondAttackDamageData.secondAttackDamage;
        hitKind = 0xa0000;
    }
    if (data->battleData.battle.status & JAGD_KRABBE_IGNORES_DAMAGE) {
        hitKind &= ~0x20000;
        hitKind |= 0x200000;
    }
    part = GetModelPartPosition(self, 0);
    center[0] = part->x;
    center[1] = part->y;
    center[2] = part->z;
    flags = flags | hitKind | damage;
    AddHitSphere(center, bodyHit, self->index << 24 | (HIT_NO_LOCK_ON | 0x400050), flags);
    center[0] = part->x;
    center[1] = part->y + 180;
    center[2] = part->z;
    damageFlags = warningFlag | hitKind | damage;
    AddHitSphere(center, bodyHit, self->index << 24 | 0x400014, damageFlags);
    if ((data->battleData.battle.status & JAGD_KRABBE_LEFT_CLAW_LOST) == 0) {
        part = GetModelPartPosition(self, 2);
        partEnd = GetModelPartPosition(self, 3);
        AddHitCapsule(&part->x, 40, &partEnd->x, 45, leftClawHit, self->index << 24 | (HIT_NO_LOCK_ON | 0x401000),
                      damageFlags);
    }
    if ((data->battleData.battle.status & JAGD_KRABBE_RIGHT_CLAW_LOST) == 0) {
        part = GetModelPartPosition(self, 6);
        partEnd = GetModelPartPosition(self, 7);
        AddHitCapsule(&part->x, 40, &partEnd->x, 45, rightClawHit, self->index << 24 | (HIT_NO_LOCK_ON | 0x401000),
                      damageFlags);
    }
}

/* 0x800EE6B4 */
void JagdKrabbe_PokteArrival_DropAndLandOnCue2(Actor *self, JagdKrabbeData *data, EventScene *scene)
{
    Unit *dust;
    short floorHeight;
    int i;
    short angle;
    short radius;
    switch (self->step) {
        case 0:
            data->battleData.arrival.landingDust = 0;
            self->animation = 30;
            self->velocity.y = 0;
            self->step++;
            break;
        case 1:
            if (scene->actorTimeData.actor.actorTime == 15) {
                self->velocity.y = 64;
                self->step++;
            }
            break;
        case 2:
            if (self->velocity.y < 512) {
                self->velocity.y += 16;
            }
            self->position.components.y.parts.units += self->velocity.y;
            if (TestEntityMapCollision((EntityBody *)self) != 0) {
                MoveEntityWithMapCollision((struct EntityBody *)self);
            }
            floorHeight = GetEntityFloorHeight((EntityBody *)self);
            if (((self->position.components.y.parts.units - floorHeight) < 0
                     ? floorHeight - self->position.components.y.parts.units
                     : self->position.components.y.parts.units - floorHeight) < 64) {
                StartCameraShake(CAMERA_SHAKE_IF_STRONGER, 8192, 256);
                StartVibration(0x801, 0x10220c0);
                self->position.components.y.parts.units = floorHeight;
                self->step++;
                data->battleData.arrival.landingDust = 2;
            }
            break;
        case 3:
            if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                self->animation = 31;
                self->step++;
            }
            break;
        case 4:
            if ((signed char)self->animationPose == 8) {
                data->battleData.arrival.sceneFlags |= JAGD_KRABBE_SCENE_HOLD_ANIMATION;
            }
            break;
    }
    if (data->battleData.arrival.landingDust > 0) {
        for (i = 0; i < 3; i++) {
            dust = CreateCommonUnit();
            if (dust != 0) {
                dust->flags |= ENTITY_ACTIVE;
                dust->type = 3;
                dust->subtype = 0;
                dust->variant = 7;
                angle = (self->rotation.heading + 256 + (i << 8) + (NEXT_RANDOM2() & 0x3f)) & ANGLE_MASK;
                radius = (NEXT_RANDOM2() & 0x1f) + 496;
                *(uint16_t *)&dust->spawn.values.spawnValue = angle;
                angle = (angle >> 6) + (NEXT_RANDOM2() & 7);
                dust->position.x =
                    (g_sinTable64[angle & 0x3f] * radius >> 12) + self->position.components.x.parts.units;
                dust->position.y = -320 - (NEXT_RANDOM2() & 0xf);
                dust->position.z =
                    self->position.components.z.parts.units - (g_cosTable64[angle & 0x3f] * radius >> 12);
            }
        }
        data->battleData.arrival.landingDust--;
    }
}

/* 0x800EEDA0 */
void JagdKrabbe_Variant2_ExplodeAndRemove(Actor *self, EventScene *scene)
{
    Model *explosion;
    int16_t *spawnValues;
    JagdKrabbeData *data;
    ModelPartGroup *partGroup;
    int cueTime;
    int explode;
    int explosionPeriodMask;
    uint32_t i;
    data = JAGD_KRABBE_DATA(self);
    switch (self->step) {
        case 0:
            if (scene->cue == 0) {
                cueTime = scene->cueTime;
                explosionPeriodMask = 0x1f;
                if (cueTime < 24) {
                    explosionPeriodMask = 3;
                }
                explode = (explosionPeriodMask & cueTime) == 1;
                switch (cueTime) {
                    case 26:
                        if ((self->spawn.settings.spawnSetting & 1) == 0) {
                            data->battleData.defeat.partEffectActive[4] = 1;
                        } else {
                            explode = 1;
                        }
                        break;
                    case 34:
                        if ((self->spawn.settings.spawnSetting & 1) == 0) {
                            data->battleData.defeat.partEffectActive[3] = 1;
                        }
                        break;
                    case 42:
                        if ((self->spawn.settings.spawnSetting & 1) == 0) {
                            data->battleData.defeat.partEffectActive[2] = 1;
                        } else {
                            explode = 1;
                        }
                        break;
                    case 50:
                        if ((self->spawn.settings.spawnSetting & 1) == 0) {
                            data->battleData.defeat.partEffectActive[1] = 1;
                        }
                        break;
                    case 36:
                        if ((self->spawn.settings.spawnSetting & 2) == 0) {
                            data->battleData.defeat.partEffectActive[8] = 1;
                        } else {
                            explode = 1;
                        }
                        break;
                    case 44:
                        if ((self->spawn.settings.spawnSetting & 2) == 0) {
                            data->battleData.defeat.partEffectActive[7] = 1;
                        }
                        break;
                    case 52:
                        if ((self->spawn.settings.spawnSetting & 2) == 0) {
                            data->battleData.defeat.partEffectActive[6] = 1;
                        } else {
                            explode = 1;
                        }
                        break;
                    case 60:
                        if ((self->spawn.settings.spawnSetting & 2) == 0) {
                            data->battleData.defeat.partEffectActive[5] = 1;
                        }
                        break;
                    case 66:
                        data->battleData.defeat.partEffectActive[11] = 1;
                        break;
                    case 70:
                        data->battleData.defeat.partEffectActive[9] = 1;
                        break;
                    case 74:
                        data->battleData.defeat.partEffectActive[10] = 1;
                        break;
                    case 78:
                        data->battleData.defeat.partEffectActive[12] = 1;
                        break;
                }
                if (80 < scene->cueTime) {
                    self->velocity.y += 8;
                    self->rotation.pitch -= 32;
                }
                if (explode && (explosion = CreateCommonModel()) != 0) {
                    explosion->flags = 1;
                    explosion->spawnFlags |= 2;
                    explosion->type = 7;
                    explosion->variant = 0;
                    explosion->position = self->position;
                    explosion->position.components.x.parts.units += (NEXT_RANDOM2() & 0x1ff) - 256;
                    explosion->position.components.y.parts.units += (NEXT_RANDOM2() & 0x1ff) - 576;
                    explosion->position.components.z.parts.units += (NEXT_RANDOM2() & 0x1ff) - 256;
                    spawnValues = &explosion->spawn.values.spawnValue;
                    *spawnValues++ = (NEXT_RANDOM2() & 0x1f) + 0x40;
                    *spawnValues = 0;
                }
            } else if (scene->cue == 1) {
                self->velocity.y += 8;
                self->rotation.pitch -= 32;
                self->step = 1;
                self->phase = 0;
            }
            MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, 0);
            break;
        case 1:
            self->rotation.pitch -= 32;
            self->velocity.y = -256;
            MoveEntityLocal((EntityBody *)self, 0, -256, 0);
            if (scene->cueTime == 24) {
                explosion = CreateCommonModel();
                if (explosion != 0) {
                    explosion->flags = 1;
                    explosion->type = 7;
                    explosion->spawnFlags |= 2;
                    explosion->variant = 1;
                    explosion->position = self->position;
                    explosion->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self) - 64;
                    explosion->spawn.values.spawnValue = 368;
                    explosion->spawn.values.spawnValue2 = 0;
                }
                self->step = 2;
                self->phase = 0;
                self->subPhase = 0;
            }
            break;
        case 2:
            if (self->subPhase == 0) {
                StartVibration(0x1001, 0x10430e0);
                self->subPhase++;
            }
            self->rotation.pitch -= 32;
            self->phase++;
            partGroup = GetModelPartGroup(self, 0);
            partGroup->positions[0].blend = (self->phase * 4 + 0x10) | 0x4200;
            if (self->phase == 4) {
                RemoveActor(self);
                return;
            }
            break;
    }
    for (i = 1; i < 13; i++) {
        if (data->battleData.defeat.partEffectActive[i] != 0) {
            JagdKrabbe_SpawnPartEffects(self, i);
        }
    }
}

extern JagdKrabbeSceneAction g_jagdKrabbeActions[];

/* 0x800EE664 */
void JagdKrabbe_RunAction(Actor *self, JagdKrabbeData *track, EventScene *scene)
{
    JagdKrabbeSceneAction action;
    if (scene->actorTimeData.actor.actorPart != 0xff) {
        action = g_jagdKrabbeActions[scene->actorTimeData.actor.actorCue];
        if (action)
            action(self, track, scene);
    }
}

/* 0x800EDC98 */
void JagdKrabbe_LobShotAtPlayer(Actor *self)
{
    SceneObject *shell;
    PartPosition *body;
    Player *player;
    int random;
    EntityPosition target;
    JagdKrabbeData *data = (JagdKrabbeData *)&self->data;
    random = NEXT_RANDOM2();
    player = &g_player;
    shell = CreateStageObject();
    if (shell != 0) {
        body = GetModelPartPosition(self, 0);
        target.x.value = player->position.components.x.value;
        target.y.value = player->position.components.y.value + (random & 0x7f) * -0x10000;
        target.z.value = player->position.components.z.value;
        shell->flags = 1;
        shell->type = 7;
        shell->variant = 0;
        shell->spawnFlags |= 2;
        shell->position.components.x.parts.units = body->x;
        shell->position.components.y.parts.units = body->y;
        shell->position.components.z.parts.units = body->z;
        shell->velocity.x = 0;
        shell->velocity.y = (short)(CalcArcSpeedY(&shell->position.coordinates, &target, 768, 24, 0xffffffff));
        shell->velocity.z = -768;
        shell->acceleration.x = 0;
        shell->acceleration.y = 24;
        shell->acceleration.z = 0;
        shell->rotation.pitch = 0;
        shell->rotation.heading = ((random & 0x7f00) >> 8) + (data->battleData.battle.playerHeading) - 64;
        shell->rotation.roll = 0;
        shell->moveHeading = 64;
        shell->spawn.values.spawnValue = (uint16_t)data->battleData.battle.stats->reputationCost;
        shell->spawn.values.spawnValue2 = 0xffff;
    }
}

/* 0x800ED9C0 */
void JagdKrabbe_MoveWithBounce(Actor *self)
{
    JagdKrabbeData *data = (JagdKrabbeData *)&self->data;
    JagdKrabbeExtra *extra;
    int r;
    int mapHit;
    EntityPosition *position;
    EntityPosition testPoint;
    EntityRotation bounceAngles;
    int random;
    int collision;
    extra = data->battleData.battle.extra;
    r = GetEntityCollisionGroup(self->index);
    position = &self->position.coordinates;
    testPoint = *position;
    testPoint.y.value += self->velocity.y * 4096;
    mapHit = TestLineMapCollision(&testPoint, position, self->collisionShape, r);
    if (mapHit != 0) {
        QueueMapPieceHit(mapHit, 0x30200);
    }
    testPoint = *position;
    MovePositionAtHeading(position, extra->moveHeading, 0, 0, self->velocity.z << 4);
    mapHit = TestLineMapCollision(position, &testPoint, self->collisionShape, r);
    if (mapHit != 0) {
        QueueMapPieceHit(mapHit, 0x30200);
    }
    *position = testPoint;
    mapHit = TestEntityMapCollision((struct EntityBody *)self);
    if (mapHit < 0) {
        QueueMapPieceHit(mapHit, 0x30200);
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((data->battleData.battle.status & JAGD_KRABBE_BOUNCES_OFF_WALLS) != 0 &&
            (collision & COLLISION_WALL) != 0) {
            bounceAngles.pitch = 0;
            bounceAngles.heading = extra->moveHeading;
            bounceAngles.roll = 0;
            ReflectAnglesOnCollision(&bounceAngles, collision);
            if (0 == --extra->bouncesLeft) {
                random = NEXT_RANDOM2();
                extra->moveHeading = data->battleData.battle.playerHeading + (random & 0xff) - 128;
                extra->bouncesLeft = 3;
            } else {
                random = NEXT_RANDOM2();
                extra->moveHeading = bounceAngles.heading + (random & 0xff) - 128;
            }
        }
        if ((int)(0) > collision) {
            self->position.components.x.value = self->previousPosition.x.value;
            self->position.components.z.value = self->previousPosition.z.value;
            self->velocity.z = 0;
            self->velocity.x = 0;
            if ((signed char)self->airborne != 0) {
                self->airborne = 0;
                self->position.components.y.value = self->previousPosition.y.value;
                self->velocity.y = 0;
            }
        }
    }
}

/* 0x800FA1C8 */
JagdKrabbeMessageLine g_jagdKrabbeLines[8] = { { 0x8c }, { 0x8d }, { 0x8e }, { 0x8f },
                                               { 0x90 }, { 0x91 }, { 0x92 }, { 0x93 } };

/* 0x800EE2FC */
void JagdKrabbe_SayRandomLine(Actor *self)
{
    JagdKrabbeData *data = JAGD_KRABBE_DATA(self);
    JagdKrabbeExtra *extra = data->battleData.battle.extra;
    uint32_t line;

    line = NEXT_RANDOM2() & 3;
    if ((data->battleData.battle.status & JAGD_KRABBE_SECOND_LINE_GROUP) == 0) {
        while ((extra->linesSaid >> line) & 1) {
            line++;
            line &= 3;
        }
        extra->linesSaid |= 1 << line;
        if ((extra->linesSaid & 0xf) == 0xf) {
            data->battleData.battle.status |= JAGD_KRABBE_SECOND_LINE_GROUP;
        }
    } else {
        while ((extra->linesSaid >> (line + 4)) & 1) {
            line++;
            line &= 3;
        }
        line += 4;
        extra->linesSaid |= 1 << line;
        if ((extra->linesSaid & 0xf0) == 0xf0) {
            data->battleData.battle.status &= ~JAGD_KRABBE_SECOND_LINE_GROUP;
            extra->linesSaid = 0;
        }
    }
    OpenMessageBox(4, DIALOGUE_TEXT_TABLE, g_jagdKrabbeLines[line].halves.text);
}

/* 0x800ED118 */
void JagdKrabbe_TurnTowardAngleSlowly(struct Actor *self, uint32_t targetAngle)
{
    JagdKrabbe_TurnTowardAngle(self, targetAngle, 128, 2);
}

/* 0x800EF27C */
void JagdKrabbe_SpawnPartEffects(Actor *self, uint32_t part)
{
    JagdKrabbeData *data = JAGD_KRABBE_DATA(self);
    PartPosition *partPoint;
    Model *effect;
    partPoint = &((ModelPartGroup *)GetModelPartGroup(self, part >> 2))->positions[part & 3];
    switch (data->battleData.defeat.partEffectActive[part]) {
        case 0:
            return;
        case 1:
            effect = CreateCommonModel();
            if (effect != 0) {
                effect->flags = 1;
                effect->type = 7;
                effect->variant = 0;
                effect->spawnFlags |= 2;
                effect->position.components.x.parts.units = (NEXT_RANDOM2() & 0x7f) + (uint16_t)-64 + partPoint->x;
                effect->position.components.y.parts.units = (NEXT_RANDOM2() & 0x7f) + (uint16_t)-64 + partPoint->y;
                effect->position.components.z.parts.units = (NEXT_RANDOM2() & 0x7f) + (uint16_t)-64 + partPoint->z;
                effect->spawn.values.spawnValue = (NEXT_RANDOM2() & 0x1f) + 96;
                effect->spawn.values.spawnValue2 = 0;
            }
            break;
        case 13:
            effect = CreateCommonModel();
            if (effect != 0) {
                effect->flags = 1;
                effect->type = 7;
                effect->variant = 0;
                effect->spawnFlags |= 2;
                effect->position.components.x.parts.units = partPoint->x;
                effect->position.components.y.parts.units = partPoint->y;
                effect->position.components.z.parts.units = partPoint->z;
                effect->spawn.values.spawnValue = (NEXT_RANDOM2() & 0x1f) + 144;
                effect->spawn.values.spawnValue2 = 0;
            }
            self->parts[part].display |= PART_HIDDEN;
            data->battleData.defeat.partEffectActive[part] = 0;
            return;
    }
    data->battleData.defeat.partEffectActive[part]++;
    partPoint->blend = (uint16_t)data->battleData.defeat.partEffectActive[part] + 0x12 | 0x4200;
}

typedef struct JagdKrabbePartGroup {
    EntityMatrix matrix;
    JagdKrabbeExtra extra;
} JagdKrabbePartGroup;

#define JAGD_KRABBE_LIFE_GAUGE_COLOR 0x009040a0u

/* 0x800EB340 */
void JagdKrabbe_Init(Actor *self)
{
    uint8_t *partGroup;
    JagdKrabbeExtra *extraData;
    JagdKrabbeData *data;
    EntityStats *stats;
    short startLife;
    short *life;
    CollisionShape *collisionShape;
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_DRAWN_OFF_SCREEN;
    ZeroWordRange(&self->velocity, &self->entityCollision);
    *(uint32_t *)&self->airborne = 0;
    self->groundEntity = 0;
    self->tint = 0;
    self->spawn.spawnSettings = 0x101010;
    partGroup = GetModelPartGroup(self, 3);
    data = JAGD_KRABBE_DATA(self);
    *(uint8_t **)&data->battleData.battle.extra = partGroup + 0x20;
    extraData = (JagdKrabbeExtra *)(partGroup + 0x20);
    ZeroWordRange(&data->battleData.battle.status, &self->data.words[7]);
    ZeroWordRange(extraData, &extraData->unusedTail[8]);
    self->collisionShape = &extraData->collisionBox;
    self->collisionShape->minZ = -256;
    ((JagdKrabbePartGroup *)partGroup)->extra.collisionBox.minX = -256;
    collisionShape = self->collisionShape;
    collisionShape->maxZ = 256;
    collisionShape->maxX = 256;
    self->collisionShape->minY = -512;
    self->collisionShape->maxY = 0;
    stats = g_entityStats[self->type];
    data->battleData.battle.stats = stats;
    startLife = (uint16_t)data->battleData.battle.stats->life << 5;
    life = &self->life;
    life[1] = startLife;
    life[0] = startLife;
    data->battleData.battle.timer = 30;
    data->battleData.battle.status |= JAGD_KRABBE_ON_FLOOR;
    extraData->leftClawLife = (uint16_t)data->battleData.battle.stats->stunDamage << 5;
    extraData->rightClawLife = (uint16_t)data->battleData.battle.stats->hitRadiusData.hitRadius << 5;
    extraData->lastAttack = -1;
    extraData->tauntTimer = 300;
    ShowTopLifeGauge((struct EntityBody *)self, 0, 5, JAGD_KRABBE_LIFE_GAUGE_COLOR);
    self->animation = 6;
    self->spawn.settings.spawnSetting4 = 0;
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    self->state = 1;
    self->step = 0;
}

/* 0x800EDDF8 */
void FireJagdKrabbeShot(Actor *self)
{
    SceneObject *shot;
    PartPosition *partPosition;
    EntityPosition *shotPosition;
    EntityPosition target;
    LongVector muzzle;
    EntityRotation aim;
    int sideOffset;
    JagdKrabbeData *data = JAGD_KRABBE_DATA(self);
    target.x.value = g_player.position.components.x.value;
    target.y.value = g_player.position.components.y.value - WORLD_UNITS(100);
    target.z.value = g_player.position.components.z.value;
    aim.pitch = self->rotation.pitch;
    aim.roll = self->rotation.roll;
    if ((data->battleData.battle.status & JAGD_KRABBE_FIRE_BACKWARD) == 0) {
        aim.heading = self->rotation.heading;
        muzzle = RotateVectorYXZ(&aim, self->moveHeading << 4, 0, -5120);
    } else {
        if (self->step != 5) {
            aim.heading = (self->rotation.heading + ANGLE_180) & ANGLE_MASK;
        } else {
            aim.heading =
                (((int16_t)((NEXT_RANDOM2() << 6) & 0xf800) >> 8) + self->rotation.heading + ANGLE_180) & ANGLE_MASK;
        }
        sideOffset = self->moveHeading << 4;
        muzzle = RotateVectorYXZ(&aim, (self->moveHeading << 5) + sideOffset, 0, -5120);
    }
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
        shot->type = 9;
        shot->variant = 3;
        shot->spawnFlags |= 2;
        shot->spawn.values.spawnValue = 0x40;
        shot->spawn.values.spawnValue2 = data->battleData.battle.stats->attackDamage;
        partPosition = GetModelPartPosition(self, 0);
        shot->position.components.x.value = (partPosition->x << 16) + muzzle.x;
        if ((data->battleData.battle.status & JAGD_KRABBE_FIRE_BACKWARD) == 0) {
            shot->position.components.y.value = (partPosition->y + 240 << 16) + muzzle.y;
        } else {
            shot->position.components.y.value = (partPosition->y - 192 << 16) + muzzle.y;
        }
        shot->position.components.z.value = (partPosition->z << 16) + muzzle.z;
        shotPosition = &shot->position.coordinates;
        aim.pitch = ANGLE_180 - GetPitchTo(&target, shotPosition);
        shot->rotation.pitch = aim.pitch;
        shot->rotation.heading = aim.heading;
        shot->rotation.roll = aim.roll;
    }
}
