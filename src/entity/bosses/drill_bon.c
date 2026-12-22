#include "actor_animation_status.h"
#include "actor_state_views.h"
#include "angles.h"
#include "audio_functions.h"
#include "boss_functions.h"
#include "boss_master_tables.h"
#include "cached_player_position.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "drill_bon_arc.h"
#include "drill_bon_calls.h"
#include "drill_bon_roaming.h"
#include "drill_bon_saul_kada_scene_steps.h"
#include "drill_bon_scene_states.h"
#include "drill_bon_steps.h"
#include "drill_bon_work.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_helpers.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "glyde_drache_drops.h"
#include "hangekal.h"
#include "hit_record.h"
#include "hover_gustaff.h"
#include "hover_gustaff_state_calls.h"
#include "life_and_energy.h"
#include "machine_functions.h"
#include "machines_small.h"
#include "map_piece.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "models_props.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "render_data.h"
#include "save_state_views.h"
#include "save_summary.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "servbot_mole.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_glyde_gun.h"
#include "zimmerman_variant1_steps.h"
void SpawnSaulKadaRuinsDoorKeyAtHolderPart();


/* 0x800EAE1C */
void DrillBon_SaulKadaRuinsB_Variant1_WaitUntilHelpingTron(Actor *self)
{
    int helpingTron;
    helpingTron = IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_HELPING_TRON);
    if (helpingTron != 0) {
        self->step = 1;
        self->phase = 0;
    }
}

/* 0x800F0888 */
void DrillBon_Variant1_HoldItem(Actor *self)
{
    ShortVector point;
    ShortVector carryPoint;

    if (DRILL_BON_DATA(self)->hitData.carry.carrying != 0) {
        point.x = 0;
        point.y = 0;
        point.z = -32;
        TransformPointByModelPart(self, 3, &point, &carryPoint);
        DRILL_BON_DATA(self)->hitData.carry.carriedModel->position.components.x.value = (int)carryPoint.x << 16;
        DRILL_BON_DATA(self)->hitData.carry.carriedModel->position.components.y.value = (int)carryPoint.y << 16;
        DRILL_BON_DATA(self)->hitData.carry.carriedModel->position.components.z.value = (int)carryPoint.z << 16;
    }
}

/* 0x800F1050 */
void DrillBon_Variant3_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 15;
    self->previousAnimation = ANIMATION_NONE;
    self->flags |= ENTITY_VISIBLE;
    ACTOR_DATA(self)->velocity.xy = 0;
    ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_drillBonVariant3CollisionShape;
    self->state = 1;
    self->step = 0;
}

/* 0x800F003C */
void DrillBon_LaunchArm(Actor *self)
{
    EntityPosition target;
    struct {
        PaddedShortVector point;
        PaddedShortVector spawnPoint;
    } points;
    int r;
    DrillBonData *data = DRILL_BON_DATA(self);

    switch (self->phase) {
        case 0: {
            EntityPosition *playerPosition = &g_player.position;
            r = GetHeadingTo(playerPosition, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, r, 96);
            if ((signed char)IsInFacingArc((struct EntityBody *)self, playerPosition, 128)) {
                self->animation = 7;
                self->phase++;
                data->timer = 20;
                return;
            }
            DrillBon_HoverOverFloor(self);
            return;
        }
        case 1:
            if ((signed char)self->animationStatus < 0) {
                if (data->timer != 0) {
                    data->timer--;
                    return;
                }
                self->animation = 8;
                self->phase++;
                return;
            }
            if (self->animationFrame == 12) {
                points.point.x = -24;
                points.point.y = 93;
                points.point.z = -159;
                TransformPointByModelPart(self, 0, &points.point, &points.spawnPoint);
                SpawnDrillBonLaunchedArmWithSound(self, (short *)&points.spawnPoint,
                                                  (struct EntityRotation *)&self->rotation, 1);
                *(signed char *)&self->parts[2].display |= PART_HIDDEN;
                self->moveHeading = 1;
                *(signed char *)&self->parts[3].display |= PART_HIDDEN;
                *(signed char *)&self->parts[4].display |= PART_HIDDEN;
                *(signed char *)&self->parts[5].display |= PART_HIDDEN;
                return;
            }
            break;
        case 2:
            if ((signed char)self->animationStatus < 0) {
                self->animation = 6;
                self->phase++;
                return;
            }
            break;
        case 3:
        case 4:
            if ((signed char)self->animationStatus < 0) {
                if (self->phase == 3) {
                    self->animation = 2;
                }
                self->phase++;
                return;
            }
            break;
        case 5:
            if ((signed char)self->animationStatus < 0) {
                data->status |= DRILL_BON_ARM_LAUNCHED;
            }
            if (self->moveHeading == 0) {
                self->phase++;
                data->flags &= ~DRILL_BON_ALERTED;
                return;
            }
            {
                DrillBonRoamPoint *roamPoints;
                if (IsInCellArea(&self->position.coordinates, &g_drillBonRoamArea.bounds) == 0) {
                    data->roamPoint = 0;
                    self->headPitchData.roamPoint = 0;
                } else {
                    data->roamPoint = 1;
                    self->headPitchData.roamPoint = 1;
                }
                roamPoints = (DrillBonRoamPoint *)g_drillBonRoamArea.pos;
                target.x.parts.units = roamPoints[data->roamPoint].x;
                target.y.parts.units = roamPoints[data->roamPoint].y;
                target.z.parts.units = roamPoints[data->roamPoint].z;
                r = GetHeadingTo(&target, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, r, 32);
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -128);
            r = MoveEntityWithMapCollision((struct EntityBody *)self);
            if (r & 0xf00) {
                data->timer = self->rotation.heading;
                ReflectAnglesOnCollision(&self->rotation, r);
                {
                    int heading = self->rotation.heading;
                    self->rotation.heading = data->timer;
                    data->timer = heading;
                }
                self->phase++;
                return;
            }
            if (GetEntityFloorHeight((EntityBody *)self) - self->position.components.y.parts.units > 256) {
                self->phase++;
                return;
            }
            DrillBon_HoverOverFloor(self);
            return;
        case 6:
            self->animation = 1;
            data->status &= ~DRILL_BON_ARM_LAUNCHED;
            self->parts[2].display &= ~PART_HIDDEN;
            self->parts[3].display &= ~PART_HIDDEN;
            self->parts[4].display &= ~PART_HIDDEN;
            self->parts[5].display &= ~PART_HIDDEN;
            self->phase++;
            return;
        case 7:
            if ((signed char)self->animationStatus < 0) {
                self->animation = 0;
                data->hoverWave = 0;
                self->step = 0;
                self->phase = 0;
                self->subPhase = 0;
                data->heightData.heights.floorHeight = data->heightData.heights.previousFloorHeight =
                    self->position.components.y.parts.units;
            }
            break;
    }
}

/* 0x800F10CC */
void DrillBon_Variant3_DropKeyAndSink(Actor *self)
{
    uint16_t floorHeight;
    Model *model;
    uint32_t collision;
    signed char part;
    struct {
        PaddedShortVector point;
        PaddedShortVector spawnPoint;
    } points;

    switch (self->step) {
        case 0:
            self->step++;
            return;
        case 1:
            SpawnSaulKadaRuinsDoorKeyAtHolderPart(self);
            for (part = 0; part < 3; part = part + 1) {
                points.point.x = 0;
                points.point.y = 0;
                points.point.z = 0;
                TransformPointByModelPart(self, (uint32_t)g_drillBonVariant3EffectParts[part],
                                          ((uint16_t *)&points.point), &points.spawnPoint);
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 3;
                    model->variant = 8;
                    model->spawnFlags |= 2;
                    model->position.components.x.parts.units = (uint16_t)points.spawnPoint.x;
                    model->position.components.y.parts.units = (uint16_t)points.spawnPoint.y;
                    model->position.components.z.parts.units = (uint16_t)points.spawnPoint.z;
                    model->spawn.settings.spawnSetting = 0;
                    model->spawn.settings.spawnSetting2 = 0;
                    model->spawn.values.spawnValue2 = 0;
                }
            }
            self->velocity.y = 0;
            self->step++;
            self->acceleration.y = 64;
            return;
        case 2:
            if (*(signed char *)&self->spawn.settings.spawnSetting != 0) {
                self->position.components.y.parts.units += 6;
                collision = MoveEntityWithMapCollision((struct EntityBody *)self);
                if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
                    self->step++;
                    floorHeight = GetEntityFloorHeight((struct EntityBody *)self);
                    DRILL_BON_DATA(self)->hitData.landingHeight = floorHeight;
                    return;
                }
            }
            break;
        case 3:
            if ((g_frameCounter & 7) == 0) {
                points.point.x = self->position.components.x.parts.units;
                points.point.y = DRILL_BON_DATA(self)->hitData.landingHeight;
                points.point.z = self->position.components.z.parts.units;
                SpawnFlameTrail((EntityBody *)self, 1, &points.point.x);
            }
            self->position.components.y.parts.units += 6;
    }
}

/* 0x800EEBB8 */
void DrillBon_FallAfterThrow(Actor *self)
{
    uint32_t collision;
    DrillBonData *data = DRILL_BON_DATA(self);
    self->velocity.y += self->acceleration.y;
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    collision = DrillBon_MoveWithCollision(self);
    if ((data->contact & DRILL_BON_CONTACT_WALL) != 0) {
        ReflectAnglesOnCollision(&self->rotation, collision);
    }
    if ((data->contact & DRILL_BON_CONTACT_LANDED) != 0) {
        self->subPhase = 0;
        self->velocity.y = -1024;
        self->phase++;
        self->acceleration.y = 128;
        PlaySoundAt(SOUND_DRILL_BON_BOUNCE, &self->position.coordinates);
        if ((data->status & 2) != 0) {
            data->status = 1;
            self->animation = 20;
            self->parts[2].display &= ~PART_HIDDEN;
            return;
        }
        self->animation = 19;
    }
}

/* 0x800F0A48 */
void DrillBon_Variant2_Init(Actor *self)
{
    int variant;
    int attached;
    Model *carried;
    struct {
        PaddedShortVector point;
        PaddedShortVector carryPoint;
    } points;

    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    variant = self->variant;
    self->flags |= ENTITY_VISIBLE;
    if (variant == 0) {
        self->animation = 0;
    } else if (variant == 1) {
        self->animation = 0;
    } else {
        self->animation = 25;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->velocity.x = 0;
    self->velocity.y = -160;
    variant = self->variant;
    if (variant == 0) {
        self->velocity.z = -256;
    } else if (variant == 1) {
        self->velocity.z = -512;
    } else {
        self->velocity.z = -1024;
    }
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->collisionShape = 0;
    DRILL_BON_DATA(self)->hitData.hit.flags = 0;
    DRILL_BON_DATA(self)->hitData.animation.animating = 1;
    if (self->variant == 2) {
        carried = CreateStageModel();
        if (carried != 0) {
            carried->flags = 1;
            carried->type = 0x40;
            carried->subtype = 1;
            carried->variant = 0;
            carried->statsRow = 0;
            points.point.x = 0;
            points.point.y = 0;
            points.point.z = -32;
            TransformPointByModelPart(self, 3, &points.point, &points.carryPoint);
            carried->position.components.x.value = (int)points.carryPoint.x * 0x10000;
            carried->position.components.y.value = (int)points.carryPoint.y * 0x10000;
            carried->position.components.z.value = (int)points.carryPoint.z * 0x10000;
            carried->rotation.pitch = 0;
            carried->rotation.heading = 0;
            carried->rotation.roll = 0;
            carried->spawn.settings.spawnSetting = 0;
            RUINS_KEY_DATA(carried)->activity.scene.sceneHolder = (Model *)self;
        }
    }
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
}

/* 0x800ED9E8 */
void UpdateDrillBon(Actor *self)
{
    DrillBonData *data = (DrillBonData *)&self->data;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if ((data->flags & DRILL_BON_BURNING) != 0) {
        self->spawn.settings.spawnSetting = 0x1f;
        self->tint = 0x421f;
    } else {
        self->spawn.settings.spawnSetting = 0x10;
        self->tint = ENTITY_TINT_NORMAL;
    }
    g_drillBonStates[self->state](self);
    if (self->animation == self->previousAnimation) {
        if ((data->flags & 1) == 0) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            ProcessPrimaryAnimationFrame(self);
        }
    } else {
        SetPrimaryAnimationFrame(self, (uint32_t)self->animation, 0);
    }
    if ((data->flags & DRILL_BON_DRILL_SPINNING) != 0) {
        g_poseParts[0].heading += data->hoverWave;
        if (self->pitchSpeed == 0) {
            PlaySoundAt(SOUND_DRILL_BON_HOVER, &self->position.coordinates);
            self->pitchSpeed = 10;
        } else {
            self->pitchSpeed--;
        }
    }
    UpdateAnimationRootTransform(self);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 96, 192, 0);
    }
}

/* 0x800F0C08 */
void DrillBon_Variant2_DriveAndDescend(Actor *self, EventScene *scene)
{
    DrillBonData *data = (DrillBonData *)&self->data;
    switch (self->step) {
        case 0:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            if (scene->cue == 4) {
                self->velocity.z = -768;
                if (scene->cue == 4 && scene->cueTime == 10) {
                    self->step = 1;
                }
            }
            break;
        case 1:
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            data->hitData.hit.flags++;
            if (data->hitData.hit.flags < 90) {
                if (data->hitData.hit.flags > 44) {
                    self->rotation.heading -= 28;
                } else if (data->hitData.hit.flags > 7) {
                    self->rotation.heading += 16;
                }
            }
            if (scene->cue == 5 && scene->cueTime == 1) {
                FIObjectPlaced(self); /* frame interpolation */
                self->position.components.x.parts.units = 512;
                self->position.components.y.parts.units = -1408;
                self->position.components.z.parts.units = 2560;
                self->rotation.heading = 0;
                self->step = 2;
                data->hitData.hit.flags = 0;
            }
            break;
        case 2:
            self->position.components.y.parts.units += 12;
            data->hitData.hit.flags++;
            if (data->hitData.hit.flags > 28) {
                self->step = 3;
            }
            break;
    }
}

/* 0x800EE838 */
void DrillBon_Die(Actor *self)
{
    Model *puff;
    DrillBonData *data = DRILL_BON_DATA(self);
    struct {
        short point[4];
        short spawnPoint[4];
    } points;
    switch (self->phase) {
        case 0:
            if ((data->status & 1) != 0) {
                self->animation = 13;
                self->phase = 2;
                data->timer = 30;
                return;
            }
            self->animation = 14;
            self->phase++;
            break;
        case 1:
            if (*(signed char *)&self->animationStatus < 0) {
                self->animation = 15;
                self->phase++;
                data->timer = 30;
                return;
            }
            break;
        case 2:
            if ((*(signed char *)&self->animationStatus < 0) && (data->timer != 0)) {
                data->timer--;
                points.point[2] = 0;
                points.point[1] = 0;
                points.point[0] = 0;
                TransformPointByModelPart(self, 1, points.point, points.spawnPoint);
                puff = CreateCommonModel();
                if (puff != 0) {
                    puff->flags = 1;
                    puff->type = 7;
                    puff->variant = 0;
                    puff->spawnFlags |= 2;
                    puff->position.components.x.parts.units = (uint16_t)points.spawnPoint[0];
                    puff->position.components.y.parts.units = (uint16_t)points.spawnPoint[1];
                    puff->position.components.z.parts.units = (uint16_t)points.spawnPoint[2];
                    puff->spawn.values.spawnValue = 128;
                    puff->spawn.values.spawnValue2 = 0;
                }
                self->state = 2;
            }
            if ((g_frameCounter & 3) == 0) {
                points.point[2] = 0;
                points.point[1] = 0;
                points.point[0] = 0;
                NEXT_RANDOM2();
                TransformPointByModelPart(self, g_randomSeed & 7, points.point, ((uint16_t *)points.spawnPoint));
                puff = CreateCommonModel();
                if (puff != 0) {
                    puff->flags = 1;
                    puff->type = 8;
                    puff->variant = 0;
                    puff->spawnFlags |= 2;
                    puff->position.components.x.parts.units = (uint16_t)points.spawnPoint[0];
                    puff->position.components.y.parts.units = (uint16_t)points.spawnPoint[1];
                    puff->position.components.z.parts.units = (uint16_t)points.spawnPoint[2];
                    puff->spawn.values.spawnValue = 96;
                    puff->spawn.values.spawnValue2 = 40;
                    return;
                }
            }
            break;
    }
}

/* 0x800F0584 */
void DrillBon_HoverOverFloor(Actor *self)
{
    DrillBonData *data = DRILL_BON_DATA(self);
    short *height = &self->position.components.y.parts.units;
    short oldHeight;
    short hoverWave;
    oldHeight = *height;
    *height = data->heightData.heights.floorHeight;
    data->heightData.heights.floorHeight = GetEntityFloorHeight((EntityBody *)self) - 192;
    *height = data->heightData.heights.floorHeight - data->heightData.heights.previousFloorHeight + oldHeight;
    hoverWave = data->hoverWave + 204;
    data->hoverWave = hoverWave;
    data->heightData.heights.previousFloorHeight = data->heightData.heights.floorHeight;
    if (hoverWave > 0xfff) {
        data->hoverWave = 0;
        *height = data->heightData.heights.floorHeight;
    }
    data->hoverWave &= 0xfff;
    MoveEntityLocal((struct EntityBody *)self, 0, rcossin_tbl[(data->hoverWave & 0xfff) * 2] >> 6, 0);
}

/* 0x800EE188 */
void DrillBon_SetAirborne(Actor *self)
{
    self->step = 1;
    self->airborne = 1;
}

/* 0x800F0F78 */
void UpdateDrillBon_Variant3(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    g_drillBonVariant3States[self->state](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 96, 192, 0);
    }
}

/* 0x800F0648 */
void UpdateDrillBon_Variant1(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_drillBonVariant1States[self->state](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 128, 192, 0);
    }
}

/* 0x800F0924 */
void UpdateDrillBon_Variant2(Actor *self)
{
    DrillBonData *data;
    self->previousAnimation = self->animation;
    data = DRILL_BON_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_drillBonVariant2States[self->state](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if (data->hitData.animation.animating != 0) {
                StepPrimaryAnimation(self);
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 128, 192, 0);
    }
}

/* 0x800F0DA0 */
void DrillBon_Variant2_DriveAndTurn(Actor *self, struct EventScene *context)
{
    DrillBonData *data = (DrillBonData *)&self->data;
    if (self->step == 0) {
        MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
        data->hitData.hit.flags++;
        if ((data->hitData.hit.flags < 82) && (50 < data->hitData.hit.flags)) {
            self->rotation.heading += 16;
        }
        if (120 < (data->hitData.hit.flags)) {
            self->step++;
        }
    }
}

/* 0x800F0E2C */
void DrillBon_Variant2_SpinAndDriveOff(Actor *self, EventScene *scene)
{
    DrillBonData *data;
    data = (DrillBonData *)&self->data;
    switch (self->step) {
        case 0:
            if (scene->cueTime == 83) {
                data->hitData.animation.animating = 0;
                self->step++;
            }
            break;
        case 1:
            if ((scene->cue == 1) && (scene->cueTime == 10)) {
                data->hitData.animation.animating = 1;
                self->animation = 0;
                self->step++;
            }
            break;
        case 2:
            if (scene->cue == 4) {
                self->animation = 15;
                self->step++;
            }
            break;
        case 3:
            self->rotation.heading += 64;
            if (++data->hitData.hit.flags > 31) {
                data->hitData.hit.flags = 0;
                self->step++;
            }
            break;
        case 4:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            if (++data->hitData.hit.flags > 60) {
                data->hitData.hit.flags = 0;
                self->step++;
            }
            break;
        case 5:
            break;
    }
}

/* 0x800F0754 */
void DrillBon_Variant1_Init(Actor *self)
{
    int attached;
    Model *carried;
    struct {
        short point[4];
        short carryPoint[4];
    } vectors;
    DrillBonData *data;

    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    data = DRILL_BON_DATA(self);
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    ACTOR_DATA(self)->velocity.xy = 0;
    ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->collisionShape = 0;
    data->hitData.carry.carrying = 0;
    carried = CreateStageModel();
    if (carried != 0) {
        carried->flags = 1;
        carried->type = 0x40;
        carried->subtype = 0;
        carried->variant = 0;
        carried->statsRow = 0;
        vectors.point[0] = 0;
        vectors.point[1] = 0;
        vectors.point[2] = -32;
        TransformPointByModelPart(self, 3, vectors.point, vectors.carryPoint);
        carried->position.components.x.value = (int)vectors.carryPoint[0] << 16;
        carried->position.components.y.value = (int)vectors.carryPoint[1] << 16;
        carried->position.components.z.value = (int)vectors.carryPoint[2] << 16;
        carried->rotation.pitch = 0;
        carried->rotation.heading = 0;
        carried->rotation.roll = 0;
        carried->spawn.settings.spawnSetting = 0;
        data->hitData.carry.carriedModel = carried;
        data->hitData.carry.carrying = 1;
    }
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
}

/* 0x800EC3D0 */
void DrillBon_SaulKadaRuinsB_Variant2_TurnOnCues(Actor *self, EventScene *scene)
{
    uint8_t cue;
    cue = scene->cue;
    switch (cue) {
        case 2:
            if ((5 < scene->cueTime) && (scene->cueTime < 15)) {
                self->rotation.heading += 64;
            }
            break;
        case 4:
            if ((60 < scene->cueTime) && (scene->cueTime < 70)) {
                self->rotation.heading += 128;
                return;
            }
            break;
        case 10:
            if (((650 < scene->cueTime)) && ((scene->cueTime < 674))) {
                self->rotation.heading -= 64;
                return;
            }
            break;
    }
}

/* 0x800EC494 */
void DrillBon_SaulKadaRuinsB_Variant2_TurnAndDriveOff(Actor *self, EventScene *scene)
{
    switch (scene->cue) {
        case 2:
            if ((280 < scene->cueTime) && (scene->cueTime < 290)) {
                self->rotation.heading -= 64;
                return;
            }
            break;
        case 4:
            if ((10 < scene->cueTime) && (scene->cueTime < 30)) {
                self->rotation.heading -= 64;
                return;
            }
            break;
        case 6:
            if (scene->cueTime == 1) {
                FIObjectPlaced(self); /* frame interpolation */
                self->position.components.x.parts.units = -1024;
                self->position.components.z.parts.units = -768;
                self->rotation.heading = ANGLE_180;
                self->velocity.z = -256;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            return;
        case 7:
            self->state = 2;
    }
}

/* 0x800EC580 */
void DrillBon_SaulKadaRuinsB_Variant2_TurnAround(Actor *self, EventScene *scene)
{
    switch (scene->cue) {
        case 0:
            if ((25 < scene->cueTime) && (scene->cueTime < 50)) {
                self->rotation.heading += 64;
            }
            break;
        case 1:
            if (((self->step == 0)) && ((scene->cueTime == 1))) {
                self->rotation.heading = ANGLE_180;
                self->step++;
                return;
            }
            break;
    }
}

/* 0x800EC308 */
void DrillBon_SaulKadaRuinsB_Variant2_Init(Actor *self)
{
    uint8_t oldFlags;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    oldFlags = self->flags;
    self->previousAnimation = ANIMATION_NONE;
    self->velocity.y = -160;
    self->flags = oldFlags | ENTITY_VISIBLE;
    self->animation = 0;
    self->velocity.x = 0;
    self->velocity.z = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->collisionShape = 0;
    HOVER_GUSTAFF_DATA(self)->hit.flags = 0;
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
}

/* 0x800EB518 */
void DrillBon_SaulKadaRuinsB_Variant1_FlinchAndRecoverHeight(Actor *self)
{
    HoverGustaffData *data = HOVER_GUSTAFF_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 13;
            self->phase++;
            break;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                data->statusData.bytes.statusLow &= 0xfd;
                if (self->position.components.y.parts.units != -512) {
                    if (self->position.components.y.parts.units < -512) {
                        data->statusData.bytes.statusLow |= 0x20;
                    } else {
                        data->statusData.bytes.statusLow &= 0xdf;
                    }
                    self->animation = 0;
                    self->phase++;
                    return;
                }
                self->step = 1;
                self->phase = 0;
                self->animation = 0;
                return;
            }
            break;
        case 2:
            if ((data->statusData.bytes.statusLow & 0x20) != 0) {
                if (self->position.components.y.parts.units <= -512) {
                    self->velocity.y += 4;
                } else {
                    self->velocity.y = 0;
                    self->position.components.y.parts.units = -512;
                    self->step = 1;
                    self->phase = 0;
                }
            } else if (self->position.components.y.parts.units <= -512) {
                if (self->velocity.y < 0) {
                    self->velocity.y += 20;
                } else {
                    self->velocity.y = 0;
                    data->statusData.bytes.statusLow |= 0x20;
                }
            } else {
                self->velocity.y -= 20;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            MoveEntityWithMapCollision((struct EntityBody *)self);
            break;
    }
}

/* 0x800EECA0 */
void DrillBon_BounceAndLand(Actor *self)
{
    DrillBonData *data;
    EntityPosition *position;
    uint16_t cell;
    int result;
    PaddedShortVector spawnPoint;
    data = (DrillBonData *)&self->data;

    if (self->subPhase < 2) {
        self->velocity.y += self->acceleration.y;
        MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
        result = DrillBon_MoveWithCollision(self);
        if (data->contact & DRILL_BON_CONTACT_WALL) {
            ReflectAnglesOnCollision(&self->rotation, result);
        }
        if (data->contact & DRILL_BON_CONTACT_LANDED) {
            if (self->subPhase == 0) {
                self->velocity.y = -(self->velocity.y / 2);
                self->subPhase++;
                PlaySoundAt(SOUND_DRILL_BON_BOUNCE, &self->position.coordinates);
            } else {
                self->subPhase++;
                position = &self->position.coordinates;
                data->flags &= ~DRILL_BON_FALLING;
                cell = *(uint16_t *)&GetMapCellAt(position)->attribute;
                if ((cell & 0x4000) != 0 && ((cell & 0x1f) - 5U) < 4U) {
                    data->timer = 30;
                    data->status |= DRILL_BON_SINKING;
                    PlaySoundAt(SOUND_SINK_SPLASH, position);
                    PlaySoundAt(SOUND_DRILL_BON_HIT_FLOOR, position);
                } else {
                    PlaySoundAt(SOUND_DRILL_BON_BOUNCE, position);
                    PlaySoundAt(SOUND_DRILL_BON_HIT_FLOOR, position);
                }
            }
        }
    } else if (data->status & DRILL_BON_SINKING) {
        result = GetEntityFloorHeight(self);
        if (result + 64 < self->position.components.y.parts.units) {
            if (data->timer == 0) {
                self->extraCollisionShapes = g_drillBonExtraCollisionShapes;
                self->step = 4;
                self->phase = 1;
                self->subPhase = 0;
                if (self->moveHeading != 0) {
                    self->spawn.settings.spawnSetting2 = 1;
                } else {
                    self->spawn.settings.spawnSetting2 = 0;
                }
                self->animation = 21;
            } else {
                data->timer--;
            }
        } else {
            data->flags |= DRILL_BON_BURNING;
            self->position.components.y.parts.units += 2;
        }
        if ((g_frameCounter & 7) == 0) {
            spawnPoint.x = self->position.components.x.parts.units;
            spawnPoint.y = result;
            spawnPoint.z = self->position.components.z.parts.units;
            SpawnFlameTrail((EntityBody *)self, 1, &spawnPoint.x);
        }
        if (AddEntityLife(self, -2) != 0) {
            SetGameFlag(FLAG_DRILL_BON_FIGHT_OVER);
            SetGameFlag(FLAG_DRILL_BON_DEFEATED);
        }
    } else {
        if ((signed char)self->animationStatus < 0) {
            self->extraCollisionShapes = g_drillBonExtraCollisionShapes;
            self->step = 4;
            self->phase = 1;
            self->subPhase = 0;
            if (self->moveHeading != 0) {
                self->spawn.settings.spawnSetting2 = 1;
            } else {
                self->spawn.settings.spawnSetting2 = 0;
            }
            self->animation = 21;
        }
    }
}

/* 0x80106BD8 */
ActorFunc g_drillBonVariant3States[] = {
    DrillBon_Variant3_Init,
    DrillBon_Variant3_DropKeyAndSink,
    RemoveActorState,
};

/* 0x800F0484 */
uint32_t DrillBon_MoveWithCollision(Actor *self)
{
    int floorY;
    uint32_t collision;
    DrillBonData *data = DRILL_BON_DATA(self);
    collision = 0;
    if (TestEntityMapCollision((EntityBody *)self) < 0) {
        collision = MoveEntityWithMapCollision((EntityBody *)self);
        if ((int32_t)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL) != 0) {
            data->contact |= DRILL_BON_CONTACT_WALL;
        }
    }
    floorY = GetEntityFloorHeight((EntityBody *)self);
    if ((data->flags & DRILL_BON_FALLING) == 0) {
        if ((int32_t)((uint32_t)floorY - (uint32_t)self->position.components.y.parts.units) > 32) {
            data->contact |= 2;
            return collision;
        }
        self->position.components.y.parts.units = (short)floorY;
    } else if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)floorY;
        data->contact |= DRILL_BON_CONTACT_LANDED;
    }
    return collision;
}

/* 0x800EDCCC */
void DrillBon_RunStep(Actor *self)
{
    DrillBonData *data;
    EntityStats *stats;
    EntityPosition *position;
    short lifeBefore;
    uint8_t attack;
    uint32_t attackKind;
    short point[4];
    short center[4];
    signed char i;

    stats = g_entityStats[self->type] + self->subtype;
    data = (DrillBonData *)&self->data;
    data->contact = 0;
    if (data->hitData.hit.flags & HIT_FROM_PLAYER) {
        self->tint = ENTITY_TINT_FLASH;
        lifeBefore = self->life;
        if (AddEntityLife(self, -(data->hitData.hit.flags & HIT_DAMAGE)) != 0) {
            SetGameFlag(FLAG_DRILL_BON_FIGHT_OVER);
            SetGameFlag(FLAG_DRILL_BON_DEFEATED);
            CountEnemyDefeat();
        } else {
            data->damageTaken += (short)(lifeBefore - self->life);
            if (data->damageTaken > (short)stats->stunDamage && !(data->flags & DRILL_BON_ALERTED)) {
                data->damageTaken = 0;
                if (self->moveHeading == 0) {
                    data->flags |= DRILL_BON_ALERTED;
                }
            }
        }
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
    } else if (!(data->flags & DRILL_BON_LIFTED) && TryPlayerLiftEntity(self, 0) != 0) {
        position = &self->position.coordinates;
        data->flags |= DRILL_BON_LIFTED;
        PlaySoundAt(SOUND_DRILL_BON_LIFTED, position);
        if (data->flags & DRILL_BON_DRILL_SPINNING) {
            data->flags &= ~DRILL_BON_DRILL_SPINNING;
            PlaySoundAt(SOUND_DRILL_BON_DRILL_STOP, position);
        }
        self->step = 3;
        self->phase = 0;
        self->collisionShape = &g_drillBonBuriedCollisionShape;
        data->status &= ~(DRILL_BON_SINKING | DRILL_BON_ARM_LAUNCHED);
        for (i = 2; i < 6; i++) {
            self->parts[i].display &= ~PART_HIDDEN;
        }
        if (data->status & 1) {
            self->animation = 24;
        } else if (data->status & 2) {
            self->animation = 23;
        } else {
            self->animation = 22;
            self->parts[2].display &= ~PART_HIDDEN;
        }
    }
    g_drillBonSteps[self->step](self);
    if (data->flags & DRILL_BON_LIFTED) {
        attack = 0;
    } else {
        attack = stats->contactDamage;
    }
    data->hitData.hit.x = data->drillHit.x = self->previousPosition.x.parts.units;
    data->hitData.hit.z = data->drillHit.z = self->previousPosition.z.parts.units;
    data->drillHit.flags = 0;
    data->hitData.hit.flags = 0;
    attackKind = HIT_ARMOR;
    if ((data->status & DRILL_BON_ARM_LAUNCHED) == 0) {
        attackKind = HIT_BODY;
    }
    point[0] = 0;
    point[1] = 32;
    point[2] = -224;
    TransformPointByModelPart(self, 1, point, center);
    AddHitSphere(center, &data->hitData.hit,
                 ((uint32_t)self->index << 24 | (((uint32_t)stats->hitStrength << 9 | HIT_CLASS_ENEMY) & 0x00ffffffu)) |
                     0x19,
                 attackKind | attack);
    point[0] = 64;
    point[1] = -64;
    point[2] = 0;
    TransformPointByModelPart(self, 0, point, center);
    AddHitSphere(center, &data->hitData.hit,
                 ((uint32_t)self->index << 24 |
                  (((uint32_t)stats->hitStrength << 9 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00ffffffu)) |
                     0xf,
                 attackKind | attack);
    point[0] = -64;
    point[1] = -64;
    point[2] = 0;
    TransformPointByModelPart(self, 0, point, center);
    AddHitSphere(center, &data->hitData.hit,
                 ((uint32_t)self->index << 24 |
                  (((uint32_t)stats->hitStrength << 9 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00ffffffu)) |
                     0xf,
                 attackKind | attack);
    point[0] = 0;
    point[1] = -64;
    point[2] = 64;
    TransformPointByModelPart(self, 0, point, center);
    AddHitSphere(center, &data->hitData.hit,
                 ((uint32_t)self->index << 24 |
                  (((uint32_t)stats->hitStrength << 9 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00ffffffu)) |
                     0xf,
                 attackKind | attack);
    point[0] = 0;
    point[1] = -64;
    point[2] = -88;
    TransformPointByModelPart(self, 0, point, center);
    AddHitSphere(center, &data->hitData.hit,
                 ((uint32_t)self->index << 24 |
                  (((uint32_t)stats->hitStrength << 9 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00ffffffu)) |
                     0x19,
                 attackKind | attack);
    point[0] = 0;
    point[1] = -64;
    point[2] = 0;
    TransformPointByModelPart(self, 7, point, center);
    AddHitSphere(center, &data->drillHit,
                 ((uint32_t)self->index << 24 |
                  (((uint32_t)stats->hitStrength << 9 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00ffffffu)) |
                     0x28,
                 attack | HIT_ARMOR);
}

extern void (*g_drillBonSaulKadaRuinsBVariant1States[])(struct Actor *self);

/* 0x800EA714 */
void UpdateDrillBon_SaulKadaRuinsB_Variant1(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    PaddedShortVector point;
    PaddedShortVector carryPoint;
    HoverGustaffData *data;

    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    data = HOVER_GUSTAFF_DATA(self);
    g_drillBonSaulKadaRuinsBVariant1States[self->state](self);
    if (self->animation == self->previousAnimation) {
        if ((data->statusData.bytes.statusLow & 1) == 0) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            ProcessPrimaryAnimationFrame(self);
        }
    } else {
        SetPrimaryAnimationFrame(self, (uint32_t)self->animation, (uint32_t)data->statusData.bytes.animationFrame);
    }
    UpdateAnimationRootTransform(self);
    if ((data->statusData.bytes.statusLow & HOVER_GUSTAFF_CARRYING_TARGET) != 0) {
        point.x = 72;
        point.y = -80;
        point.z = -16;
        TransformPointByModelPart(self, 3, &point, &carryPoint);
        g_actors[data->target].position.components.x.value = (uint32_t)(int)carryPoint.x << 16;
        g_actors[data->target].position.components.y.value = (uint32_t)(int)carryPoint.y << 16;
        g_actors[data->target].position.components.z.value = (uint32_t)(int)carryPoint.z << 16;
        g_actors[data->target].rotation.heading = self->rotation.heading;
        g_actors[data->target].spawn.settings.spawnSetting4 = 4;
    }
}

/* 0x800EBCA0 */
uint8_t DrillBon_PickTarget(Actor *self)
{
    uint32_t fallbackDistance;
    uint32_t bestDistance;
    HoverGustaffData *partnerData;
    uint8_t fallbackKoni;
    Actor *partner;
    uint8_t bestKoni;
    uint8_t i;
    DrillBonData *data;
    uint32_t distance;
    fallbackDistance = 0;
    bestDistance = 0;
    fallbackKoni = 0xff;
    bestKoni = 0xff;
    data = DRILL_BON_DATA(self);
    partner = (Actor *)self->spawn.owner;
    partnerData = HOVER_GUSTAFF_DATA(partner);
    for (i = 0; i < 16; i++) {
        if ((signed char)g_actors[i].flags != 0 && g_actors[i].type == 0x64 &&
            (g_actors[i].spawn.settings.spawnSetting4 & 0xd) == 0) {
            distance = GetDistanceXZ(&self->position.coordinates, &g_actors[i].position.coordinates);
            if ((g_actors[i].spawn.settings.spawnSetting4 & 2) != 0 && bestDistance < distance) {
                if ((ReadAreaSignal(data->heightData.target.areaSignal, 0) & (1 << i)) == 0 ||
                    data->heightData.target.targetIndex == i) {
                    if ((*(uint32_t *)&partnerData->statusData & 0xc) != 0) {
                        bestDistance = distance;
                        bestKoni = i;
                    } else if (distance <
                               GetDistanceXZ(&partner->position.coordinates, &g_actors[i].position.coordinates)) {
                        bestDistance = distance;
                        bestKoni = i;
                    }
                }
            }
            if (fallbackDistance < distance) {
                if ((ReadAreaSignal(data->heightData.target.areaSignal, 0) & (1 << i)) == 0 ||
                    data->heightData.target.targetIndex == i) {
                    fallbackDistance = distance;
                    fallbackKoni = i;
                }
            }
        }
    }
    if (bestKoni != 0xff) {
        data->heightData.target.flyFlags |= DRILL_BON_PREFERRED_TARGET;
        return bestKoni;
    } else {
        data->heightData.target.flyFlags &= ~DRILL_BON_PREFERRED_TARGET;
        return fallbackKoni;
    }
}

extern ActorFunc g_drillBonThrownPhases[];

/* 0x800EEA68 */
void DrillBon_RunThrownPhase(Actor *self)
{
    g_drillBonThrownPhases[(uint32_t)self->phase](self);
}

extern Handler g_drillBonSaulKadaRuinsBVariant2States[];

/* 0x800EC1FC */
void UpdateDrillBon_SaulKadaRuinsB_Variant2(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_drillBonSaulKadaRuinsBVariant2States[self->state](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 128, 192, 0);
    }
}

/* 0x800EA958 */
void DrillBon_SaulKadaRuinsB_Variant1_Init(Actor *self)
{
    HoverGustaffData *data;
    data = (HoverGustaffData *)&self->data;
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    data->statusData.bytes.animationFrame = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = g_entityStats[self->type][self->subtype].life << 2;
    self->life = self->maxLife;
    self->collisionShape = &g_drillBonSaulKadaRuinsBVariant1CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    ACTOR_DATA(self)->velocity.xy = 0;
    ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 1;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    HOVER_GUSTAFF_DATA(self)->hit.flags = 0;
    data->secondHit.flags = 0;
    data->statusData.bytes.statusLow = 0;
    self->type = 0x64;
    data->areaSignal = FindAreaSignalForEntity(self, 0);
    self->type = 0x48;
    self->state = 1;
    self->step = 0;
    self->phase = 0;
    self->subPhase = 0;
}

/* 0x800EEAA4 */
void DrillBon_CarryUntilThrown(Actor *self)
{
    int liftedEntityRelease;
    LongVector throwVector;
    DrillBonData *data = DRILL_BON_DATA(self);
    Player *player = &g_player;
    if (self->extraCollisionShapes == g_drillBonExtraCollisionShapes) {
        PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
    } else {
        PlaceLiftedEntity((struct EntityBody *)self, 0, -64, 0);
    }
    liftedEntityRelease = GetLiftedEntityRelease(self);
    if (liftedEntityRelease != 0) {
        if (liftedEntityRelease == 1) {
            BuildOrientationFromVector(&throwVector, 0, -512, -1024);
            self->velocity.x = 0;
            self->velocity.y = (uint16_t)throwVector.y;
            self->velocity.z = (uint16_t)throwVector.z;
        } else {
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
        }
        self->acceleration.y = 64;
        self->rotation.heading = player->rotation.heading;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->airborne = 0;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->phase++;
        data->flags = (data->flags | DRILL_BON_FALLING) & 0x7f;
        self->airborne = 1;
        DrillBon_FallAfterThrow(self);
    }
}

/* 0x800EDB8C */
void DrillBon_Init(Actor *self)
{
    int life;
    uint32_t result;
    const EntityStats *stats;
    DrillBonData *data = (DrillBonData *)&self->data;
    result = AttachEntityModelDefault(self);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    stats = g_entityStats[self->type];
    life = stats[self->subtype].life << 5;
    self->collisionShape = &g_drillBonCollisionShape;
    self->extraCollisionShapes = g_drillBonExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    ACTOR_DATA(self)->velocity.xy = 0;
    ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->moveHeading = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    data->hitData.hit.flags = 0;
    self->maxLife = life;
    self->life = life;
    data->drillHit.flags = 0;
    data->flags = 0;
    data->roamPoint = 0;
    data->status = 1;
    data->damageTaken = 0;
    self->position.components.y.parts.units = GetEntityFloorHeight(self) - 192;
    data->heightData.heights.floorHeight = data->heightData.heights.previousFloorHeight =
        self->position.components.y.parts.units;
    self->state = 1;
    self->step = 0;
    self->phase = 0;
    self->subPhase = 0;
    self->spawn.settings.spawnSetting = 16;
    ShowTopLifeGauge((struct EntityBody *)self, 0, 4, 0x22aaaa);
}

/* 0x801008C4 */
CollisionShape g_drillBonSaulKadaRuinsBVariant1CollisionShape = { -80, 80, -320, 140, -80, 80 };

/* 0x801008D0 */
CollisionCylinder g_drillBonSaulKadaRuinsBVariant1ExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};

extern void (*g_drillBonSaulKadaRuinsBVariant1Steps[])(struct Actor *self);

/* 0x800EAA68 */
void DrillBon_SaulKadaRuinsB_Variant1_RunStep(Actor *self)
{
    EntityStats *stats;
    HoverGustaffData *data;
    HitRecord *secondHit;
    PaddedShortVector point;
    PaddedShortVector center;
    data = (HoverGustaffData *)&self->data;
    stats = g_entityStats[self->type] + self->subtype;
    if (self->life <= 0) {
        data->statusData.bytes.statusLow |= HOVER_GUSTAFF_CHASES_PLAYER;
    }
    if ((data->hit.flags & HIT_FROM_PLAYER) != 0 && (data->statusData.bytes.statusLow & 2) == 0) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if (AddEntityLife(self, -(int)(data->hit.flags & HIT_DAMAGE)) == 0) {
            if (self->step == 3) {
                g_actors[data->target].spawn.settings.spawnSetting4 &= 0xf3;
            }
            data->statusData.bytes.statusLow = data->statusData.bytes.statusLow & 0xd6 | 2;
            self->step = 2;
            self->phase = 0;
            PlaySoundPanned(0x22f, 0, 0);
        }
    }
    g_drillBonSaulKadaRuinsBVariant1Steps[self->step](self);
    data->hit.x = data->secondHit.x = self->previousPosition.x.parts.units;
    data->hit.z = data->secondHit.z = self->previousPosition.z.parts.units;
    secondHit = &data->secondHit;
    data->secondHit.flags = 0;
    data->hit.flags = 0;
    point.x = 0;
    point.y = 32;
    point.z = -224;
    TransformPointByModelPart(self, 1, &point, &center);
    AddHitSphere(&center.x, &data->hit,
                 (self->index << 24) | (((stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00FFFFFF) |
                     0x19,
                 stats->contactDamage | HIT_BODY);
    point.x = 64;
    point.y = -64;
    point.z = 0;
    TransformPointByModelPart(self, 0, &point, &center);
    AddHitSphere(&center.x, secondHit,
                 (self->index << 24) | (((stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00FFFFFF) |
                     0x0f,
                 stats->contactDamage | HIT_ARMOR);
    point.y = point.x = -64;
    point.z = 0;
    TransformPointByModelPart(self, 0, &point, &center);
    AddHitSphere(&center.x, secondHit,
                 (self->index << 24) | (((stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00FFFFFF) |
                     0x0f,
                 stats->contactDamage | HIT_ARMOR);
    point.x = 0;
    point.y = -64;
    point.z = 64;
    TransformPointByModelPart(self, 0, &point, &center);
    AddHitSphere(&center.x, secondHit,
                 (self->index << 24) | (((stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00FFFFFF) |
                     0x0f,
                 stats->contactDamage | HIT_ARMOR);
    point.x = 0;
    point.y = -64;
    point.z = -88;
    TransformPointByModelPart(self, 0, &point, &center);
    AddHitSphere(&center.x, secondHit,
                 (self->index << 24) | (((stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00FFFFFF) |
                     0x19,
                 stats->contactDamage | HIT_ARMOR);
    point.x = 0;
    point.y = -64;
    point.z = 0;
    TransformPointByModelPart(self, 7, &point, &center);
    AddHitSphere(&center.x, secondHit,
                 (self->index << 24) | (((stats->hitStrength << 9) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00FFFFFF) |
                     0x28,
                 stats->contactDamage | HIT_ARMOR);
}

/* 0x800EEF64 */
void DrillBon_RecoverFromFall(Actor *self)
{
    EntityPosition savedPosition;
    short floorHeight;
    DrillBonData *data = DRILL_BON_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 21;
            self->phase++;
            break;
        case 1:
            if (self->animationFrame > 2) {
                if (data->status & DRILL_BON_SINKING) {
                    self->velocity.y = 325;
                    self->acceleration.y = 23;
                } else {
                    self->velocity.y = 152;
                    self->acceleration.y = 8;
                }
                self->phase++;
            }
            break;
        case 2:
            self->velocity.y -= self->acceleration.y;
            MoveEntityLocal((EntityBody *)self, 0, -self->velocity.y, 0);
            savedPosition = self->position.coordinates;
            self->position.components.y.parts.units -= 512;
            floorHeight = GetEntityFloorHeight((EntityBody *)self);
            self->position.coordinates = savedPosition;
            if (self->position.components.y.parts.units < floorHeight - 59) {
                self->acceleration.y = 64;
                self->velocity.y = 512;
                self->phase++;
            }
            break;
        case 3:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                data->status &= ~DRILL_BON_SINKING;
                data->flags &= ~DRILL_BON_BURNING;
                self->position.components.y.parts.units -= 133;
                self->animation = 1;
                self->collisionShape = &g_drillBonCollisionShape;
                self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self) - 192;
                data->status = 1;
                self->phase++;
            }
            break;
        case 4:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                if ((signed char)self->spawn.settings.spawnSetting2 != 0) {
                    if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) > 1280) {
                        data->flags &= ~DRILL_BON_LIFTED;
                        data->hoverWave = 0;
                        self->step = 7;
                        self->phase = 0;
                        self->subPhase = 0;
                        data->heightData.heights.floorHeight = data->heightData.heights.previousFloorHeight =
                            self->position.components.y.parts.units;
                    } else {
                        data->flags &= ~(DRILL_BON_LIFTED | DRILL_BON_ALERTED);
                        self->animation = 0;
                        data->hoverWave = 0;
                        self->step = 0;
                        self->phase = 0;
                        self->subPhase = 0;
                        data->heightData.heights.floorHeight = data->heightData.heights.previousFloorHeight =
                            self->position.components.y.parts.units;
                    }
                } else {
                    data->flags &= ~DRILL_BON_LIFTED;
                    data->heightData.heights.floorHeight = data->heightData.heights.previousFloorHeight =
                        self->position.components.y.parts.units;
                    self->phase = 0;
                    self->subPhase = 0;
                    if ((int16_t)self->maxLife / 2 < self->life) {
                        self->step = 6;
                        data->status |= DRILL_BON_SKIP_ARM_LAUNCH;
                    } else {
                        self->step = 8;
                    }
                }
            }
            break;
    }
}

/* 0x800EF238 */
void DrillBon_ChargeWithDrill(Actor *self)
{
    DrillBonData *data;
    int floorHeight;
    short spawnPoint[3];
    uint16_t savedHeading;
    int heading;
    data = DRILL_BON_DATA(self);
    switch (self->phase) {
        case 0:
            heading = GetHeadingTo(&g_cachedPlayerPosition, &self->position.coordinates);
            TurnEntityToward((EntityBody *)self, (int16_t)heading, 96);
            if ((signed char)IsInFacingArc((EntityBody *)self, &g_cachedPlayerPosition, 128) &&
                self->position.components.y.parts.units == data->heightData.heights.floorHeight) {
                self->animation = 2;
                self->phase++;
                data->status = 2;
                return;
            }
            DrillBon_HoverOverFloor(self);
            return;
        case 1:
        case 2:
            if ((signed char)self->animationStatus < 0) {
                if (self->phase == 2) {
                    self->animation = 4;
                    self->extraCollisionShapes = &g_drillBonExtraCollisionShapes[1];
                    data->flags |= DRILL_BON_DRILL_SPINNING;
                    self->phase++;
                    self->subPhase = 0;
                    data->hoverWave = 1639;
                    data->timer = 5;
                    self->velocity.z = 0;
                    self->acceleration.z = -128;
                    return;
                }
                self->animation = 3;
                PlaySoundAt(SOUND_DRILL_BON_DRILL, &self->position.coordinates);
                self->pitchSpeed = 12;
                self->phase++;
                return;
            }
            break;
        case 3:
            if (data->timer != 4) {
                if (data->timer != 9) {
                    data->hoverWave -= 409;
                    data->timer++;
                } else {
                    data->hoverWave = 0;
                    data->timer = 0;
                }
            } else {
                data->hoverWave = 2048;
                data->timer++;
            }
            if ((signed char)IsInFacingArc((EntityBody *)self, &g_cachedPlayerPosition, 512) && self->subPhase == 0) {
                EntityPosition *position = &self->position.components;

                if (GetDistanceXZ(&g_cachedPlayerPosition, position) > 1024) {
                    heading = GetHeadingTo(&g_cachedPlayerPosition, position);
                    TurnEntityToward((EntityBody *)self, (int16_t)heading, 32);
                }
                if (self->velocity.z < -1024) {
                    self->velocity.z = -1024;
                } else {
                    self->velocity.z += self->acceleration.z;
                }
            } else {
                if (self->velocity.z > 0) {
                    self->phase++;
                    return;
                }
                if (self->subPhase == 0) {
                    self->acceleration.z = 20;
                    self->spawn.values.spawnValue2 = self->rotation.heading;
                    self->subPhase++;
                } else {
                    savedHeading = self->rotation.heading;
                    self->rotation.heading = self->spawn.values.spawnValue2;
                    self->spawn.values.spawnValue2 = savedHeading;
                }
                self->velocity.z += self->acceleration.z;
                {
                    EntityPosition *position = &self->position.components;
                    heading = GetHeadingTo(&g_cachedPlayerPosition, position);
                    TurnEntityToward((EntityBody *)self, (int16_t)heading, 16);
                    savedHeading = self->rotation.heading;
                    self->rotation.heading = self->spawn.values.spawnValue2;
                    heading = GetHeadingTo(&g_cachedPlayerPosition, position);
                    TurnEntityToward((EntityBody *)self, (int16_t)heading, 64);
                    self->spawn.values.spawnValue2 = self->rotation.heading;
                    self->rotation.heading = savedHeading;
                }
            }
            MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
            if (self->subPhase != 0) {
                savedHeading = self->rotation.heading;
                self->rotation.heading = self->spawn.values.spawnValue2;
                self->spawn.values.spawnValue2 = savedHeading;
            }
            MoveEntityWithMapCollision((EntityBody *)self);
            if (self->velocity.z == 0) {
                self->phase++;
            }
            self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self) - 192;
            return;
        case 4:
            if (data->cooldown != 0) {
                if (data->timer != 4) {
                    if (data->timer != 9) {
                        data->hoverWave -= 409;
                        data->timer++;
                    } else {
                        data->hoverWave = 0;
                        data->timer = 0;
                    }
                } else {
                    data->hoverWave = 2048;
                    data->timer++;
                }
                heading = GetHeadingTo(&g_cachedPlayerPosition, &self->position.coordinates);
                TurnEntityToward((EntityBody *)self, (int16_t)heading, 96);
                if ((signed char)IsInFacingArc((EntityBody *)self, &g_cachedPlayerPosition, 128)) {
                    self->phase = 3;
                    self->subPhase = 0;
                    self->velocity.z = 0;
                    self->acceleration.z = -128;
                    data->cooldown--;
                }
                return;
            }
            self->phase++;
            self->animation = 16;
            self->subPhase = 0;
            if (data->flags & DRILL_BON_DRILL_SPINNING) {
                data->flags &= ~DRILL_BON_DRILL_SPINNING;
                PlaySoundAt(SOUND_DRILL_BON_DRILL_STOP, &self->position.coordinates);
            }
            return;
        case 5:
            if ((signed char)self->animationStatus < 0) {
                data->status = 1;
                self->animation = 17;
                self->extraCollisionShapes = g_drillBonExtraCollisionShapes;
                self->phase++;
                self->velocity.y = 0;
                self->acceleration.y = 16;
                data->flags |= DRILL_BON_FALLING;
                self->airborne = 1;
            }
            break;
        case 6:
            self->velocity.y += self->acceleration.y;
            MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, 0);
            DrillBon_MoveWithCollision(self);
            if (data->contact & DRILL_BON_CONTACT_LANDED) {
                if (self->subPhase == 0) {
                    self->velocity.y = -(self->velocity.y / 2);
                    self->subPhase = 1;
                    self->animation = 19;
                    self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self) + 133;
                    self->collisionShape = &g_drillBonBuriedCollisionShape;
                    return;
                }
                data->flags &= ~DRILL_BON_FALLING;
                self->phase++;
                {
                    uint16_t cell = GetMapCellAt(&self->position.coordinates)->attribute;
                    if ((cell & 0x4000) != 0 && ((cell & 0x1f) - 5U) < 4U) {
                        data->status |= DRILL_BON_SINKING;
                    }
                }
            }
            break;
        case 7:
            if (data->status & DRILL_BON_SINKING) {
                floorHeight = GetEntityFloorHeight((EntityBody *)self);
                if (floorHeight + 64 < self->position.components.y.parts.units) {
                    data->timer = 30;
                    self->phase++;
                    return;
                }
                data->flags |= DRILL_BON_BURNING;
                if ((g_frameCounter & 7) == 0) {
                    spawnPoint[0] = self->position.components.x.parts.units;
                    spawnPoint[1] = floorHeight;
                    spawnPoint[2] = self->position.components.z.parts.units;
                    SpawnFlameTrail((EntityBody *)self, 1, spawnPoint);
                }
                self->position.components.y.parts.units += 2;
                if (AddEntityLife(self, -2) != 0) {
                    self->step = 2;
                    self->phase = 0;
                }
            } else if ((signed char)self->animationStatus < 0) {
                data->timer = 30;
                self->phase++;
                return;
            }
            break;
        case 8:
            if (data->status & DRILL_BON_SINKING) {
                floorHeight = GetEntityFloorHeight((EntityBody *)self);
                if (floorHeight + 64 < self->position.components.y.parts.units) {
                    if (data->timer == 0) {
                        self->step = 4;
                        self->phase = 0;
                        self->subPhase = 0;
                        self->spawn.settings.spawnSetting2 = 1;
                    } else {
                        data->timer--;
                    }
                } else {
                    self->position.components.y.parts.units += 2;
                }
                if ((g_frameCounter & 7) == 0) {
                    spawnPoint[0] = self->position.components.x.parts.units;
                    spawnPoint[1] = floorHeight;
                    spawnPoint[2] = self->position.components.z.parts.units;
                    SpawnFlameTrail((EntityBody *)self, 1, spawnPoint);
                }
                if (AddEntityLife(self, -2) != 0) {
                    self->step = 2;
                    self->phase = 0;
                }
            } else {
                if (data->timer == 0) {
                    self->step = 4;
                    self->phase = 0;
                    self->subPhase = 0;
                    self->spawn.settings.spawnSetting2 = 1;
                } else {
                    data->timer--;
                }
            }
            break;
    }
}

/* 0x800EC090 */
char DrillBon_ChaseTargetActor(Actor *self)
{
    DrillBonData *data = DRILL_BON_DATA(self);
    EntityPosition targetPosition;
    int heading;
    /* Only the low byte of the facing result is tested. */
    if ((uint32_t)IsInFacingArc((struct EntityBody *)self,
                                &g_actors[data->heightData.target.targetIndex].position.coordinates, 64)
            << 24 !=
        0) {
        self->rotation.heading = GetHeadingTo(&g_actors[data->heightData.target.targetIndex].position.coordinates,
                                              &self->position.coordinates);
        self->phase++;
        self->subPhase = 0;
        self->animation = 10;
        DrillBon_LaunchArcTowardActor(self);
        return 0;
    }
    targetPosition = g_actors[data->heightData.target.targetIndex].position.coordinates;
    heading = GetHeadingTo(&targetPosition, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, heading, 32);
    if (self->velocity.z < 0) {
        self->velocity.z += 4;
        MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
        MoveEntityWithMapCollision((struct EntityBody *)self);
    } else {
        self->velocity.z = 0;
    }
    return 1;
}

/* 0x800EE198 */
void DrillBon_RoamUntilAlerted(Actor *self)
{
    EntityPosition goal;
    DrillBonData *data;
    int collision, floorHeight, hoverHeight;
    short heading;

    data = (DrillBonData *)&self->data;
    READ_ORIGINAL_STACK_FRACTIONS(goal, 0x1F800358); /* original stack */
    if (IsInCellArea(&self->position.coordinates, &g_drillBonRoamPoint1Cells) == 0) {
        data->roamPoint = 0;
        self->headPitchData.roamPoint = 0;
    } else {
        data->roamPoint = 1;
        self->headPitchData.roamPoint = 1;
    }
    switch (self->phase) {
        case 0:
            if (data->flags & DRILL_BON_ALERTED) {
                if (GetEntityFloorHeight(self) - self->position.components.y.parts.units > 256) {
                    self->phase = 5;
                    self->velocity.y = 0;
                    self->acceleration.y = 24;
                } else if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 3072 &&
                           (data->status & DRILL_BON_ARM_LAUNCHED) == 0) {
                    if (self->life < *(short *)&self->maxLife / 2) {
                        self->step = 8;
                        self->phase = 0;
                        self->subPhase = 0;
                    } else {
                        self->step = 6;
                        self->phase = 0;
                        self->subPhase = 0;
                    }
                } else if ((data->flags & DRILL_BON_LOB_CHOSEN) == 0) {
                    self->step = 7;
                    self->phase = 0;
                    self->subPhase = 0;
                    data->flags |= DRILL_BON_LOB_CHOSEN;
                } else {
                    if (self->life < *(short *)&self->maxLife / 2) {
                        self->step = 8;
                        self->phase = 0;
                        self->subPhase = 0;
                    } else {
                        self->step = 6;
                        self->phase = 0;
                        self->subPhase = 0;
                    }
                }
            } else {
                goal.x.parts.units = g_drillBonGoalPoints[data->roamPoint].x;
                goal.y.parts.units = g_drillBonGoalPoints[data->roamPoint].y;
                goal.z.parts.units = g_drillBonGoalPoints[data->roamPoint].z;
                heading = GetHeadingTo(&goal, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, heading, 32);
                if ((data->flags & DRILL_BON_LEAVING_WALL) != 0 &&
                    (signed char)IsInFacingArc((struct EntityBody *)self, &goal, 128) != 0)
                    data->flags &= ~DRILL_BON_LEAVING_WALL;
                if ((signed char)IsInFacingArc((struct EntityBody *)self, &goal, 128) != 0 ||
                    (data->flags & DRILL_BON_LEAVING_WALL) != 0) {
                    MoveEntityLocal((struct EntityBody *)self, 0, 0, -256);
                    collision = MoveEntityWithMapCollision((struct EntityBody *)self);
                    if ((collision & COLLISION_WALL) != 0) {
                        data->timer = self->rotation.heading;
                        ReflectAnglesOnCollision(&self->rotation, collision);
                        heading = self->rotation.heading;
                        self->rotation.heading = data->timer;
                        data->timer = heading;
                        self->phase++;
                        break;
                    }
                    if (GetEntityFloorHeight(self) - self->position.components.y.parts.units > 256) {
                        self->phase = 5;
                        self->velocity.y = 0;
                        self->acceleration.y = 24;
                    } else {
                        DrillBon_HoverOverFloor(self);
                    }
                }
            }
            if ((signed char)IsInFacingArc((struct EntityBody *)self, &g_player.position.coordinates, 128) != 0 &&
                GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 4096 &&
                self->moveHeading == 0)
                data->flags |= DRILL_BON_ALERTED;
            break;
        case 1:
            goal = self->position.coordinates;
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -256);
            self->position.components.y.parts.units -= 512;
            if ((MoveEntityWithMapCollision((struct EntityBody *)self) &
                 (COLLISION_WALL | COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
                self->position.coordinates = goal;
                self->phase++;
            } else {
                self->position.coordinates = goal;
                self->phase = 3;
                self->velocity.y = 0;
                self->acceleration.y = 24;
            }
            break;
        case 2:
            if (TurnEntityToward((struct EntityBody *)self, data->timer, 32) == 0) {
                self->phase = 0;
                data->flags |= DRILL_BON_LEAVING_WALL;
            }
            break;
        case 3:
            if (self->velocity.y > 512)
                self->velocity.y = 512;
            else
                self->velocity.y += self->acceleration.y;
            MoveEntityLocal((struct EntityBody *)self, 0, -self->velocity.y, 0);
            goal = self->position.coordinates;
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -256);
            collision = MoveEntityWithMapCollision((struct EntityBody *)self);
            self->position.coordinates = goal;
            if ((collision & (COLLISION_WALL | COLLISION_FLOOR | COLLISION_CEILING)) == 0) {
                self->phase++;
                data->heightData.heights.floorHeight = data->heightData.heights.previousFloorHeight =
                    self->position.components.y.parts.units;
            }
            break;
        case 4:
            goal = self->position.coordinates;
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -256);
            floorHeight = GetEntityFloorHeight(self);
            hoverHeight = floorHeight - 192;
            if (self->position.components.y.parts.units > hoverHeight) {
                self->position.coordinates = goal;
                MoveEntityLocal((struct EntityBody *)self, 0, -self->velocity.y, 0);
                if (self->position.components.y.parts.units <= hoverHeight) {
                    self->position.components.y.parts.units = floorHeight - 192;
                    self->phase = 0;
                    data->heightData.heights.floorHeight = data->heightData.heights.previousFloorHeight =
                        self->position.components.y.parts.units;
                }
            } else {
                self->position.coordinates = goal;
                MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
                if (self->position.components.y.parts.units >= hoverHeight) {
                    self->position.components.y.parts.units = floorHeight - 192;
                    self->phase = 0;
                    data->heightData.heights.floorHeight = data->heightData.heights.previousFloorHeight =
                        self->position.components.y.parts.units;
                }
            }
            break;
        case 5:
            if (self->velocity.y > 512)
                self->velocity.y = 512;
            else
                self->velocity.y += self->acceleration.y;
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
            MoveEntityWithMapCollision((struct EntityBody *)self);
            floorHeight = GetEntityFloorHeight(self);
            if (self->position.components.y.parts.units > floorHeight - 192) {
                self->position.components.y.parts.units = floorHeight - 192;
                self->phase = 0;
                data->heightData.heights.floorHeight = data->heightData.heights.previousFloorHeight =
                    self->position.components.y.parts.units;
            }
            break;
    }
    if (data->roamPoint != 0) {
        goal.x.parts.units = g_drillBonGoalPoints[data->roamPoint].x;
        goal.y.parts.units = g_drillBonGoalPoints[data->roamPoint].y;
        goal.z.parts.units = g_drillBonGoalPoints[data->roamPoint].z;
        if (GetDistanceXZ(&goal, &self->position.coordinates) < 256) {
            SetGameFlag(FLAG_DRILL_BON_FIGHT_OVER);
            SetGameFlag(FLAG_DRILL_BON_REACHED_GOAL);
        }
    }
}

/* 0x800EF9F0 */
void DrillBon_LaunchArmAboveHalfLife(Actor *self)
{
    DrillBonData *data;
    int d;
    int heading;
    EntityPosition goal;
    PaddedShortVector muzzle;
    PaddedShortVector muzzlePosition;
    data = (DrillBonData *)&self->data;
    switch (self->phase) {
        case 0:
            d = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, d, 96);
            if ((signed char)IsInFacingArc((struct EntityBody *)self, &g_player.position.coordinates, 128) != 0) {
                self->animation = 5;
                self->phase++;
                data->timer = 20;
                return;
            }
            DrillBon_HoverOverFloor(self);
            return;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                if (data->timer != 0) {
                    data->timer--;
                    return;
                }
                self->animation = 6;
                self->phase++;
                return;
            }
            if (((signed char)self->animationFrame) == 12) {
                muzzle.x = -24;
                muzzle.y = 93;
                muzzle.z = -159;
                TransformPointByModelPart(self, 0, &muzzle, &muzzlePosition);
                SpawnDrillBonLaunchedArmWithSound(self, &muzzlePosition.x, (struct EntityRotation *)&self->rotation, 0);
                self->moveHeading = 1;
                *(signed char *)&self->parts[2].display |= PART_HIDDEN;
                *(signed char *)&self->parts[3].display |= PART_HIDDEN;
                return;
            }
            break;
        case 2:
            if ((signed char)self->animationStatus < 0) {
                self->animation = 6;
                self->phase++;
                return;
            }
            break;
        case 3:
        case 4:
            if ((signed char)self->animationStatus < 0) {
                if (self->phase == 3) {
                    if ((data->status & DRILL_BON_SKIP_ARM_LAUNCH) != 0) {
                        data->hoverWave = 0;
                        self->step = 5;
                        self->phase = 0;
                        self->subPhase = 0;
                        data->heightData.heights.floorHeight = data->heightData.heights.previousFloorHeight =
                            self->position.components.y.parts.units;
                        data->cooldown = 3;
                        self->parts[2].display &= ~PART_HIDDEN;
                        self->parts[3].display &= ~PART_HIDDEN;
                        return;
                    }
                    self->animation = 2;
                }
                self->phase++;
                return;
            }
            break;
        case 5:
            if ((signed char)self->animationStatus < 0) {
                data->status |= DRILL_BON_ARM_LAUNCHED;
            }
            if (self->moveHeading == 0) {
                self->phase++;
                data->flags &= ~DRILL_BON_ALERTED;
                return;
            }
            if (IsInCellArea(&self->position.coordinates, &g_drillBonArmLaunchRoamPoint1Cells) == 0) {
                data->roamPoint = 0;
                self->headPitchData.roamPoint = 0;
            } else {
                data->roamPoint = 1;
                self->headPitchData.roamPoint = 1;
            }
            goal.x.parts.units = g_drillBonArmLaunchGoalPoints[data->roamPoint].x;
            goal.y.parts.units = g_drillBonArmLaunchGoalPoints[data->roamPoint].y;
            goal.z.parts.units = g_drillBonArmLaunchGoalPoints[data->roamPoint].z;
            d = GetHeadingTo(&goal, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, d, 32);
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -128);
            d = MoveEntityWithMapCollision((struct EntityBody *)self);
            if ((d & 0xf00) != 0) {
                data->timer = self->rotation.heading;
                ReflectAnglesOnCollision(&self->rotation, d);
                heading = self->rotation.heading;
                self->rotation.heading = data->timer;
                data->timer = heading;
                self->phase++;
                return;
            }
            if (GetEntityFloorHeight(self) - self->position.components.y.parts.units > 256) {
                self->phase++;
                return;
            }
            DrillBon_HoverOverFloor(self);
            return;
        case 6:
            self->animation = 1;
            data->status &= ~DRILL_BON_ARM_LAUNCHED;
            self->parts[2].display &= ~PART_HIDDEN;
            self->parts[3].display &= ~PART_HIDDEN;
            self->phase++;
            return;
        case 7:
            if ((signed char)self->animationStatus < 0) {
                self->animation = 0;
                data->hoverWave = 0;
                self->step = 0;
                self->phase = 0;
                self->subPhase = 0;
                data->heightData.heights.floorHeight = data->heightData.heights.previousFloorHeight =
                    self->position.components.y.parts.units;
            }
            break;
    }
}

/* 0x800EFDDC */
void DrillBon_LobProjectiles(Actor *self)
{
    short hoverHeight;
    uint32_t facingPlayer;
    int floorHeight;
    uint32_t heading;
    int distanceXZ;
    DrillBonData *data = (DrillBonData *)&self->data;
    switch (self->phase) {
        case 0:
            floorHeight = GetEntityFloorHeight(self);
            if (256 < floorHeight - self->position.components.y.parts.units) {
                self->phase = 4;
                self->velocity.y = 0;
                self->acceleration.y = 24;
                return;
            }
            facingPlayer = IsInFacingArc((struct EntityBody *)self, &g_player.position.coordinates, 128);
            if ((signed char)facingPlayer != 0) {
                self->phase++;
                data->cooldown = 7;
                data->flags &= ~DRILL_BON_LOB_CHOSEN;
            } else {
                heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, heading, 96);
            }
            DrillBon_HoverOverFloor(self);
            return;
        case 1:
            self->animation = 9;
            PlaySoundAt(SOUND_DRILL_BON_LOB, &self->position.coordinates);
            self->phase++;
            return;
        case 2:
            if (*(signed char *)&self->animationStatus < 0) {
                if (data->cooldown != 0) {
                    distanceXZ = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
                    if ((int)distanceXZ > 3072)
                        LobDrillBonProjectileAtPlayer(self, 0);
                    else
                        LobDrillBonProjectileAtPlayer(self, 1);
                    data->cooldown--;
                    self->phase = 1;
                } else {
                    self->animation = 0;
                    self->phase++;
                    data->timer = 30;
                    data->flags &= ~DRILL_BON_ALERTED;
                }
                return;
            }
            break;
        case 3:
            if (data->timer != 0) {
                data->timer--;
            } else {
                data->hoverWave = 0;
                self->step = 0;
                self->phase = 0;
                self->subPhase = 0;
                data->heightData.heights.floorHeight = data->heightData.heights.previousFloorHeight =
                    *(uint16_t *)&self->position.components.y.parts.units;
            }
            return;
        case 4:
            if (self->velocity.y > 512) {
                self->velocity.y = 512;
            } else {
                self->velocity.y += self->acceleration.y;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
            MoveEntityWithMapCollision((struct EntityBody *)self);
            floorHeight = GetEntityFloorHeight(self);
            if ((int)self->position.components.y.parts.units > floorHeight - 192) {
                hoverHeight = (short)floorHeight - 192;
                self->position.components.y.parts.units = hoverHeight;
                self->phase = 0;
                data->heightData.heights.previousFloorHeight = hoverHeight;
                data->heightData.heights.floorHeight = hoverHeight;
            }
        case 5:
            break;
    }
}

CellArea g_drillBonRoamPoint1Cells = { -2, -16, 8, 15 };

/* 0x80106B64 */
DrillBonRoamPoint g_drillBonGoalPoints[2] = {
    { 1024, -64, -1024, 0 },
    { 1024, -576, -4096, 0 },
};

CellArea g_drillBonArmLaunchRoamPoint1Cells = { -2, -16, 8, 15 };

/* 0x80106B84 */
DrillBonRoamPoint g_drillBonArmLaunchGoalPoints[2] = {
    { 1024, -64, -1024, 0 },
    { 1024, -576, -4096, 0 },
};

/* 0x800EBF14 */
/* The target's fractional halves are left uninitialized. */
void DrillBon_LaunchArcTowardActor(Actor *self)
{
    TargetSpot targetSpot;
    ArcVelocity arc;
    EntityPosition *position;
    int launchPitch;
    DrillBonData *data;
    data = DRILL_BON_DATA(self);
    targetSpot.position.x.parts.units = g_actors[data->heightData.target.targetIndex].position.components.x.parts.units;
    targetSpot.position.y.parts.units = -992;
    targetSpot.position.z.parts.units = g_actors[data->heightData.target.targetIndex].position.components.z.parts.units;
    position = (EntityPosition *)&self->position;
    launchPitch = ANGLE_180 - GetPitchTo(&targetSpot.position, position);
    targetSpot.v = *(WorldPoint *)&position->x;
    MoveEntityLocal(
        (struct EntityBody *)self, 0, 0,
        -(GetDistanceXZ(position, &g_actors[data->heightData.target.targetIndex].position.coordinates) << 5));
    arc = CalcArcVelocityAtAngle((EntityPosition *)&targetSpot, position, (short)launchPitch, 20, -1);
    *(WorldPoint *)&position->x = targetSpot.v;
    self->velocity.y = -arc.y;
    self->velocity.z = -arc.z;
}

/* 0x800EAE54 */
void DrillBon_FlyAtTarget(Actor *self)
{
    EntityPosition *position;
    int savedHeading;
    /* Only the low byte of each result is tested. */
    signed char chasing;
    signed char facingTarget;
    uint8_t targetIndex;
    uint32_t collision;
    int turnLeft;
    int distance;
    uint32_t heading;
    DrillBonData *data = (DrillBonData *)&self->data;
    switch (self->phase) {
        case 0:
            data->heightData.target.targetIndex = DrillBon_PickTarget(self);
            if (data->heightData.target.targetIndex != 0xff) {
                self->subPhase = 0;
                self->velocity.z = -320;
                self->phase++;
            }
            break;
        case 1:
            if ((signed char)g_actors[data->heightData.target.targetIndex].flags != 0) {
                targetIndex = DrillBon_PickTarget(self);
                if (targetIndex == 0xff)
                    break;
                if ((data->heightData.target.targetIndex != targetIndex) &&
                    (((facingTarget =
                           IsInFacingArc((struct EntityBody *)self, &g_actors[targetIndex].position.coordinates, 256),
                       facingTarget != 0 || ((data->heightData.target.flyFlags & DRILL_BON_PREFERRED_TARGET) != 0)) ||
                      ((g_actors[data->heightData.target.targetIndex].spawn.settings.spawnSetting4 & 1) != 0)))) {
                    data->heightData.target.targetIndex = targetIndex;
                }
                position = &self->position.coordinates;
                distance = GetDistanceXZ(position, &g_actors[data->heightData.target.targetIndex].position.coordinates);
                if (((int)distance < 768) &&
                    (g_actors[data->heightData.target.targetIndex].spawn.settings.spawnSetting4 & 2) != 0) {
                    distance =
                        GetDistanceXZ(position, &g_actors[data->heightData.target.targetIndex].position.coordinates);
                    if ((int)distance < 384) {
                        MoveEntityLocal((struct EntityBody *)self, 0, 0, -320);
                        MoveEntityWithMapCollision((struct EntityBody *)self);
                        break;
                    }
                    chasing = DrillBon_ChaseTargetActor(self);
                    if (chasing != 0)
                        break;
                }
                heading = GetHeadingTo(&g_actors[data->heightData.target.targetIndex].position.coordinates,
                                       &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, heading, 32);
                MoveEntityLocal((struct EntityBody *)self, 0, 0, -320);
                collision = MoveEntityWithMapCollision((struct EntityBody *)self);
                if ((collision & COLLISION_WALL) != 0) {
                    savedHeading = self->rotation.heading;
                    ReflectAnglesOnCollision(&self->rotation, collision);
                    data->hoverWave = self->rotation.heading;
                    self->rotation.heading = savedHeading;
                    self->phase = 4;
                }
                break;
            }
            self->phase = 0;
            break;
        case 2:
            if ((signed char)g_actors[data->heightData.target.targetIndex].flags != 0) {
                targetIndex = DrillBon_PickTarget(self);
                if (targetIndex == 0xff)
                    break;
                if ((data->heightData.target.targetIndex != targetIndex) &&
                    (((facingTarget =
                           IsInFacingArc((struct EntityBody *)self, &g_actors[targetIndex].position.coordinates, 256),
                       facingTarget != 0 || ((data->heightData.target.flyFlags & DRILL_BON_PREFERRED_TARGET) != 0)) ||
                      ((g_actors[data->heightData.target.targetIndex].spawn.settings.spawnSetting4 & 1) != 0)))) {
                    data->heightData.target.targetIndex = targetIndex;
                    self->phase = 3;
                    self->velocity.z = -320;
                    self->animation = 0;
                    data->heightData.target.flyFlags &= ~DRILL_BON_HOLD_ANIMATION;
                }
                if ((g_actors[data->heightData.target.targetIndex].spawn.settings.spawnSetting4 & 2) != 0) {
                    if (self->animationFrame == 6) {
                        data->heightData.target.flyFlags |= DRILL_BON_HOLD_ANIMATION;
                    }
                    distance = GetDistance3D(&self->position.coordinates,
                                             &g_actors[data->heightData.target.targetIndex].position.coordinates);
                    if ((uint32_t)distance < 384) {
                        self->step = 3;
                        self->phase = 0;
                        g_actors[data->heightData.target.targetIndex].spawn.settings.spawnSetting4 = 8;
                        self->velocity.y -= 20;
                        data->heightData.target.flyFlags &= ~DRILL_BON_HOLD_ANIMATION;
                    } else {
                        self->velocity.y -= 20;
                    }
                } else {
                    self->phase = 3;
                    self->animation = 0;
                    data->heightData.target.flyFlags &= ~DRILL_BON_HOLD_ANIMATION;
                }
                heading = GetHeadingTo(&g_actors[data->heightData.target.targetIndex].position.coordinates,
                                       &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, heading, 32);
                MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
                MoveEntityWithMapCollision((struct EntityBody *)self);
            } else {
                self->phase = 3;
                self->animation = 0;
                data->heightData.target.flyFlags &= ~DRILL_BON_HOLD_ANIMATION;
            }
            break;
        case 3:
            targetIndex = DrillBon_PickTarget(self);
            data->heightData.target.targetIndex = targetIndex;
            self->velocity.y += 8;
            if (self->velocity.z < -320) {
                self->velocity.z += 4;
            } else {
                self->velocity.z = -320;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            MoveEntityWithMapCollision((struct EntityBody *)self);
            if ((data->heightData.target.flyFlags & DRILL_BON_AT_FLIGHT_HEIGHT) != 0) {
                if (self->position.components.y.parts.units <= -512) {
                    self->velocity.y += 4;
                } else {
                    self->velocity.y = 0;
                    self->position.components.y.parts.units = -512;
                    self->phase = 1;
                }
            } else if (self->position.components.y.parts.units <= -512) {
                if (self->velocity.y < 0) {
                    self->velocity.y += 20;
                } else {
                    self->velocity.y = 0;
                    data->heightData.target.flyFlags |= DRILL_BON_AT_FLIGHT_HEIGHT;
                }
            } else {
                self->velocity.y -= 20;
            }
            break;
        case 4:
            turnLeft = TurnEntityToward((struct EntityBody *)self, data->hoverWave, 32);
            if (turnLeft != 0)
                break;
            self->phase = 0;
    }
    RaiseAreaSignal((uint32_t)data->heightData.target.areaSignal, (1 << (data->heightData.target.targetIndex)));
}

extern ActorSceneFunc g_drillBonVariant2SceneMoves[];

/* 0x800F0BC8 */
void DrillBon_Variant2_RunVariant(Actor *self, EventScene *scene)
{
    g_drillBonVariant2SceneMoves[self->variant](self, &g_eventScene);
}

/* 0x800EC604 */
void DrillBon_RemoveActorState(Actor *self)
{
    RemoveActor(self);
}

/* 0x800F0F58 */
void DrillBon_Variant2_RemoveActor(Actor *self)
{
    RemoveActor(self);
}
