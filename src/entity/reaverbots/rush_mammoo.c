#include "actor_animation_status.h"
#include "angles.h"
#include "audio_state.h"
#include "collision_functions.h"
#include "common_model_work_views.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "machine_functions.h"
#include "mammoo.h"
#include "mammoo_combat.h"
#include "mammoo_variant4_steps.h"
#include "math_macros.h"
#include "menu_data.h"
#include "model_animation.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_struct.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "quailbon.h"
#include "quailbon_target_cells.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "rush_mammoo_charge.h"
#include "rush_mammoo_collision.h"
#include "rush_mammoo_projectiles.h"
#include "rush_mammoo_reactions.h"
#include "rush_mammoo_update.h"
#include "save_data.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "shop_menu.h"
#include "ps1_libc.h"
#include "ps1_libgte.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "unit_spatial_views.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "quailbon_path.h"


/* 0x800F20B0 */
void RushMammoo_CryAndCharge(Actor *self)
{
    int footing;
    RushMammooData *data = (RushMammooData *)&self->data;
    switch (self->phase) {
        case 0:
            self->animation = 9;
            self->velocity.z = 0;
            self->turnSpeed = 80;
            data->goalHeading = data->headingToPlayer;
            self->phase++;
            break;
        case 1:
            /* The turning call runs twice. */
            if (ABS(TurnEntityToward((struct EntityBody *)self, (uint32_t)data->goalHeading, (int)self->turnSpeed)) <=
                self->turnSpeed) {
                self->rotation.heading = data->goalHeading;
                data->status &= ~0x10u;
                self->animation = 14;
                PlaySoundAt(SOUND_RUSH_MAMMOO_CHARGE, &self->position.coordinates);
                self->phase++;
            }
            break;
        case 2:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                data->timer = 60;
                self->animation = 28;
                self->velocity.z = -1440;
                self->phase++;
            }
            break;
        case 3:
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            data->timer--;
            if ((data->timer == 0) || ((data->status & (RUSH_MAMMOO_PLAYER_AHEAD | RUSH_MAMMOO_PLAYER_BESIDE)) == 0)) {
                data->status &= ~0x30u;
                self->velocity.z = 0;
                self->step = 9;
                ENTITY_RESET_PHASE(self);
            }
    }
    footing = RushMammoo_StickToFloor(self, 2);
    if (footing == 2) {
        self->velocity.z = 0;
        self->step = 7;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F0CF4 */
void SpawnScatteredDebris(Actor *self)
{
    uint16_t angle;
    Model *debris;
    Unit *dust;
    uint32_t random;
    random = NEXT_RANDOM2();
    angle = (uint16_t)((random & 0x3ff) - ANGLE_45) + self->rotation.heading;
    g_workPoint.parts = MakeHeadingVectorXZ((short)angle, 128);
    g_workPoint.parts.x += ((g_randomSeed >> 10) & 0x3f) - 31;
    g_workPoint.parts.z += ((g_randomSeed >> 16) & 0x3f) - 31;
    debris = CreateStageModel();
    if (debris != 0) {
        debris->flags = 1;
        debris->type = 0x20;
        debris->spawnFlags |= 2;
        debris->variant = angle & 1;
        debris->position.components.x.value = (self->position.components.x.parts.units + g_workPoint.parts.x) << 16;
        debris->position.components.z.value = (self->position.components.z.parts.units + g_workPoint.parts.z) << 16;
        random = NEXT_RANDOM2();
        debris->velocity.y = -2048 - (random & 0x3ff);
        debris->velocity.z = -256 - ((random >> 10) & 0x1ff);
        debris->scale.x = debris->scale.y = debris->scale.z = ((random >> 19) & 0x7ff) + 1024;
        random = (NEXT_RANDOM2() & 0x1f) - 128;
        debris->position.components.y.value =
            (self->position.components.y.parts.units + random - (debris->scale.x >> 6)) << 16;
        debris->acceleration.y = 192;
        debris->rotation.heading = (angle + ANGLE_180) & ANGLE_MASK;
    }
    dust = CreateCommonUnit();
    if (dust != 0) {
        dust->flags = 1;
        dust->type = 0;
        dust->spawnFlags |= 5;
        dust->variant = 3;
        /* When no model was free, debris is NULL and these reads hit low memory. */
        dust->position.x = debris != 0 ? debris->position.components.x.parts.units : 0;
        dust->position.y = debris != 0 ? debris->position.components.y.parts.units : 0;
        dust->position.z = debris != 0 ? debris->position.components.z.parts.units : 0;
        dust->spawn.values.spawnValue = (NEXT_RANDOM2() & 0x1f) + 0x100;
    }
}

/* 0x800F33A8 */
void RushMammoo_ExplodeAfterDefeat(Actor *self)
{
    uint32_t random;
    uint16_t x;
    Model *explosion;
    RushMammooData *data = (RushMammooData *)&self->data;
    switch ((uint8_t)self->phase) {
        case 0:
            data->timer = 0;
            self->animation = 10;
            self->phase++;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 11;
                self->phase++;
            }
            break;
        case 2:
            if (++data->timer != 60) {
                break;
            }
            SetGameFlag(FLAG_ICEFIELD_C_RUSH_MAMMOO_DEFEATED);
            self->phase++;
            break;
    }
    if ((g_frameCounter & 3) == 0) {
        explosion = CreateCommonModel();
        if (explosion != 0) {
            explosion->flags = 1;
            explosion->type = 7;
            explosion->variant = 0;
            explosion->spawnFlags |= 2;
            x = self->position.components.x.parts.units;
            random = NEXT_RANDOM2();
            explosion->position.components.x.parts.units = (x + 256) - (random & 0x1ff);
            explosion->position.components.y.parts.units =
                self->position.components.y.parts.units - ((random >> 9) & 0x1ff);
            explosion->position.components.z.parts.units =
                (self->position.components.z.parts.units + 256) - ((random >> 18) & 0x1ff);
            explosion->spawn.values.spawnValue = 0xc0;
            explosion->spawn.values.spawnValue2 = 0;
        }
    }
}

/* 0x800F2F64 */
void RushMammoo_LongCharge(Actor *self)
{
    int footing;
    RushMammooData *data = (RushMammooData *)&self->data;
    switch (self->phase) {
        case 0:
            self->animation = 9;
            self->velocity.z = 0;
            self->turnSpeed = 80;
            data->goalHeading = data->headingToPlayer;
            self->phase++;
            break;
        case 1:
            /* The turning call runs twice. */
            if (ABS(TurnEntityToward((struct EntityBody *)self, (uint32_t)data->goalHeading, (int)self->turnSpeed)) <=
                self->turnSpeed) {
                self->rotation.heading = data->goalHeading;
                data->status &= ~0x10u;
                self->animation = 14;
                PlaySoundAt(SOUND_RUSH_MAMMOO_CHARGE, &self->position.coordinates);
                self->phase++;
            }
            break;
        case 2:
            data->timer = 90;
            self->animation = 28;
            self->velocity.z = -1440;
            self->turnSpeed = 64;
            self->phase++;
            break;
        case 3:
            TurnEntityToward((struct EntityBody *)self, (int)data->headingToPlayer, (int)self->turnSpeed);
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            if (data->playerDistanceData.playerDistance < 3072) {
                data->timer = 60;
                self->phase++;
            }
            break;
        case 4:
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            data->timer--;
            if ((data->timer == 0) || ((data->status & (RUSH_MAMMOO_PLAYER_AHEAD | RUSH_MAMMOO_PLAYER_BESIDE)) == 0)) {
                data->status &= ~0x30u;
                self->velocity.z = 0;
                self->step = 9;
                ENTITY_RESET_PHASE(self);
            }
    }
    footing = RushMammoo_StickToFloor(self, 2);
    if (footing == 2) {
        self->velocity.z = 0;
        self->step = 7;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F3B4C */
void RushMammoo_SpawnSmokePuffRing(Actor *self, short count)
{
    Unit *dust;
    uint32_t random;
    int height;
    while (count-- != 0) {
        dust = CreateCommonUnit();
        if (dust != 0) {
            dust->flags = 1;
            dust->type = 0;
            dust->spawnFlags |= 5;
            dust->variant = 3;
            random = g_randomSeed;
            random = g_randomSeed = (random * 2 + (random >> 31) + 1) ^ RANDOM_SEED_XOR;
            UNIT_SPATIAL_DATA(dust)->motion.position = MakeHeadingVectorXZ(random & 0xfff, 640);
            dust->position.x += self->position.components.x.parts.units;
            height = (uint16_t)self->position.components.y.parts.units - 32;
            dust->position.y = height - ((g_randomSeed >> 12) & 0xff);
            dust->position.z += self->position.components.z.parts.units;
            dust->spawn.values.spawnValue = ((g_randomSeed >> 20) & 0x7f) + 0x100;
        }
    }
}

/* 0x800F3C94 */
/* Both spawns start from g_workPoint. */
void RushMammoo_LobProjectileAtPlayer(Actor *self)
{
    Model *spawnedModel;
    RushMammooData *data;
    Unit *spawnedUnit;
    struct {
        EntityPosition start;
        int32_t startPad;
        EntityPosition target;
        int32_t targetPad;
    } points;
    int partIndex;
    data = (RushMammooData *)&self->data;
    spawnedModel = CreateStageModel();
    if (spawnedModel != 0) {
        spawnedModel->flags = 1;
        spawnedModel->type = 0x20;
        spawnedModel->spawnFlags |= 2;
        spawnedModel->variant = NEXT_RANDOM2() & 1;
        if (data->status & RUSH_MAMMOO_LIFE_LOW) {
            partIndex = 2;
        } else {
            partIndex = 3;
        }
        GetPointAlongModelPart(self, partIndex, 256, &g_workPoint);
        spawnedModel->position.components.x.value = points.start.x.value = g_workPoint.parts.x << 16;
        spawnedModel->position.components.y.value = points.start.y.value = g_workPoint.parts.y << 16;
        spawnedModel->position.components.z.value = points.start.z.value = g_workPoint.parts.z << 16;
        points.target.x.value = g_player.position.components.x.value;
        points.target.y.value = g_player.position.components.y.value - WORLD_UNITS(128);
        points.target.z.value = g_player.position.components.z.value;
        if (self->engineFlags & ENGINE_OUT_OF_VIEW) {
            if (data->status & RUSH_MAMMOO_LIFE_LOW) {
                points.target.x.parts.units += 512 - (NEXT_RANDOM2() & 0x3ff);
                points.target.y.parts.units += 256 - ((g_randomSeed >> 10) & 0x1ff);
                points.target.z.parts.units += 512 - ((g_randomSeed >> 19) & 0x3ff);
            } else {
                points.target.x.parts.units += 256 - (NEXT_RANDOM2() & 0x1ff);
                points.target.y.parts.units += 128 - ((g_randomSeed >> 9) & 0xff);
                points.target.z.parts.units += 256 - ((g_randomSeed >> 17) & 0x1ff);
            }
        } else {
            if (data->status & RUSH_MAMMOO_LIFE_LOW) {
                points.target.x.parts.units += 512 - (NEXT_RANDOM2() & 0x3ff);
                points.target.y.parts.units += 128 - ((g_randomSeed >> 10) & 0xff);
                points.target.z.parts.units += 512 - ((g_randomSeed >> 18) & 0x3ff);
            } else {
                points.target.x.parts.units += 128 - (NEXT_RANDOM2() & 0xff);
                points.target.y.parts.units += 64 - ((g_randomSeed >> 8) & 0x7f);
                points.target.z.parts.units += 128 - ((g_randomSeed >> 15) & 0xff);
            }
        }
        if (data->status & RUSH_MAMMOO_LIFE_LOW) {
            spawnedModel->velocity.y = CalcArcSpeedY(&points.start, &points.target, 1536, 0, -1);
            spawnedModel->velocity.z = -1536;
            spawnedModel->scale.x = spawnedModel->scale.y = spawnedModel->scale.z = (NEXT_RANDOM2() & 0x3ff) + 4096;
        } else {
            spawnedModel->velocity.y = CalcArcSpeedY(&points.start, &points.target, 1920, 0, -1);
            spawnedModel->velocity.z = -1920;
            spawnedModel->scale.x = spawnedModel->scale.y = spawnedModel->scale.z = (NEXT_RANDOM2() & 0x1ff) + 4096;
        }
        spawnedModel->acceleration.y = 0;
        spawnedModel->rotation.heading = GetHeadingTo(&points.target, &points.start);
        spawnedModel->spawn.settings.spawnSetting = 1;
        spawnedModel->spawn.settings.spawnSetting2 = g_entityStats[self->type][1].attackDamage;
    }
    spawnedUnit = CreateCommonUnit();
    if (spawnedUnit != 0) {
        spawnedUnit->flags = 1;
        spawnedUnit->type = 0;
        spawnedUnit->spawnFlags |= 5;
        spawnedUnit->variant = 3;
        spawnedUnit->position.x = g_workPoint.parts.x;
        spawnedUnit->position.y = g_workPoint.parts.y;
        spawnedUnit->position.z = g_workPoint.parts.z;
        spawnedUnit->spawn.values.spawnValue = (NEXT_RANDOM2() & 0x1f) + 0x80;
    }
}

/* 0x800F454C */
uint32_t RushMammoo_GetGroundPitch(Actor *self, int searchFloor)
{
    int dist;
    FloorSpot backFloor;
    FloorSpot frontFloor;
    EntityPosition spot;
    int sine;
    int cosine;
    uint32_t slope;
    int dx;
    int dz;
    int angle;
    angle = self->rotation.heading & ANGLE_MASK;
    sine = rcossin_tbl[angle * 2];
    cosine = (rcossin_tbl + 1)[angle * 2];
    spot.x.value = self->position.components.x.value + (sine * -0xff << 4);
    spot.y.value = self->position.components.y.value;
    spot.z.value = self->position.components.z.value + (cosine * -0xff << 4);
    backFloor.y = Mammoo_GetFloorHeightAt(self, &spot);
    backFloor.x = spot.x.value >> 16;
    backFloor.z = spot.z.value >> 16;
    /* The second sample looks the other way. */
    sine = -sine;
    cosine = -cosine;
    spot.x.value = self->position.components.x.value + (sine * -0xff << 4);
    spot.y.value = self->position.components.y.value;
    spot.z.value = self->position.components.z.value + (cosine * -0xff << 4);
    frontFloor.y = Mammoo_GetFloorHeightAt(self, &spot);
    frontFloor.x = spot.x.value >> 16;
    frontFloor.z = spot.z.value >> 16;
    if (self->airborne != 0) {
        if ((uint32_t)(backFloor.y - self->position.components.y.parts.units + 255) > 255)
            backFloor.y = self->position.components.y.parts.units;
        if ((uint32_t)(frontFloor.y - self->position.components.y.parts.units + 255) > 255)
            frontFloor.y = self->position.components.y.parts.units;
    } else {
        if ((uint32_t)(backFloor.y - self->position.components.y.parts.units + 255) > 510)
            backFloor.y = self->position.components.y.parts.units;
        if ((uint32_t)(frontFloor.y - self->position.components.y.parts.units + 255) > 510)
            frontFloor.y = self->position.components.y.parts.units;
    }
    slope = 0;
    dx = backFloor.x - frontFloor.x;
    dz = backFloor.z - frontFloor.z;
    dist = SquareRoot0(dx * dx + dz * dz);
    dx = backFloor.y;
    dz = frontFloor.y;
    if (dx > dz)
        slope = ratan2(dx - dz, dist);
    if (dx < dz)
        slope = -ratan2(dz - dx, dist);
    slope &= 0xffff;
    /* needsFloorHeight is never set here, so it holds whatever was on the stack. */
    if (backFloor.needsFloorHeight)
        slope |= 0x80000000;
    return slope;
}

/* 0x800F4794 */
uint32_t RushMammoo_GetGroundRoll(Actor *self, int searchFloor)
{
    int dist;
    FloorSpot backFloor;
    FloorSpot frontFloor;
    EntityPosition spot;
    int sine;
    int cosine;
    uint32_t slope;
    int dx;
    int dz;
    int angle;
    slope = self->rotation.heading + ANGLE_270;
    angle = slope & ANGLE_MASK;
    sine = rcossin_tbl[angle * 2];
    cosine = (rcossin_tbl + 1)[angle * 2];
    spot.x.value = self->position.components.x.value + (sine * -0xff << 4);
    spot.y.value = self->position.components.y.value;
    spot.z.value = self->position.components.z.value + (cosine * -0xff << 4);
    backFloor.y = Mammoo_GetFloorHeightAt(self, &spot);
    backFloor.x = spot.x.value >> 16;
    backFloor.z = spot.z.value >> 16;
    /* The second sample looks the other way. */
    sine = -sine;
    cosine = -cosine;
    spot.x.value = self->position.components.x.value + (sine * -0xff << 4);
    spot.y.value = self->position.components.y.value;
    spot.z.value = self->position.components.z.value + (cosine * -0xff << 4);
    frontFloor.y = Mammoo_GetFloorHeightAt(self, &spot);
    frontFloor.x = spot.x.value >> 16;
    frontFloor.z = spot.z.value >> 16;
    if (self->airborne != 0) {
        if ((uint32_t)(backFloor.y - self->position.components.y.parts.units + 255) > 255)
            backFloor.y = self->position.components.y.parts.units;
        if ((uint32_t)(frontFloor.y - self->position.components.y.parts.units + 255) > 255)
            frontFloor.y = self->position.components.y.parts.units;
    } else {
        if ((uint32_t)(backFloor.y - self->position.components.y.parts.units + 255) > 510)
            backFloor.y = self->position.components.y.parts.units;
        if ((uint32_t)(frontFloor.y - self->position.components.y.parts.units + 255) > 510)
            frontFloor.y = self->position.components.y.parts.units;
    }
    slope = 0;
    dx = backFloor.x - frontFloor.x;
    dz = backFloor.z - frontFloor.z;
    dist = SquareRoot0(dx * dx + dz * dz);
    dx = backFloor.y;
    dz = frontFloor.y;
    if (dx > dz)
        slope = ratan2(dx - dz, dist);
    if (dx < dz)
        slope = -ratan2(dz - dx, dist);
    slope &= 0xffff;
    /* needsFloorHeight is never set here, so both hold whatever was on the stack. */
    if (backFloor.needsFloorHeight | frontFloor.needsFloorHeight)
        slope |= 0x80000000;
    return slope;
}

/* 0x800F25DC */
void RushMammoo_LobProjectiles(Actor *self)
{
    short i;
    RushMammooData *data = (RushMammooData *)&self->data;
    switch (self->phase) {
        case 0:
            if ((data->status & RUSH_MAMMOO_LIFE_LOW) != 0) {
                data->timer = 2;
            } else {
                data->timer = 10;
            }
            self->phase++;
        case 1:
            self->animation = 8;
            self->velocity.z = 0;
            self->turnSpeed = 64;
            self->phase++;
            return;
        case 2:
            /* The turning call runs twice. */
            if (ABS(TurnEntityToward((struct EntityBody *)self, (int)data->headingToPlayer, (int)self->turnSpeed)) <=
                self->turnSpeed) {
                self->animation = 25;
                self->phase++;
                return;
            }
            break;
        case 3:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                self->animation = 26;
                self->phase++;
                return;
            }
            break;
        case 4:
            if (ACTOR_ANIMATION_POSE(self) == 7) {
                if ((data->status & RUSH_MAMMOO_LIFE_LOW) != 0) {
                    for (i = 0; i < 5; i++) {
                        RushMammoo_LobProjectileAtPlayer(self);
                    }
                } else {
                    RushMammoo_LobProjectileAtPlayer(self);
                }
                PlaySoundAt(SOUND_RUSH_MAMMOO_LOB, &self->position.coordinates);
            }
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                if ((data->status & RUSH_MAMMOO_PLAYER_AHEAD) == 0 || --data->timer == 0) {
                    self->animation = 27;
                    self->phase++;
                    return;
                }
                self->previousAnimation = ANIMATION_NONE;
                return;
            }
            break;
        case 5:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                data->status &= ~0x10u;
                if ((data->status & RUSH_MAMMOO_ANGRY) != 0) {
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                    return;
                }
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F2A34 */
void RushMammoo_FireBeam(Actor *self)
{
    RushMammooData *data = (RushMammooData *)&self->data;
    switch (self->phase) {
        case 0:
            data->goalHeading = data->headingToPlayer;
            self->animation = 8;
            self->velocity.z = 0;
            self->turnSpeed = 56;
            self->phase++;
            data->status |= RUSH_MAMMOO_STUNNED;
        case 1:
            /* The turning call runs twice. */
            if (ABS(TurnEntityToward((struct EntityBody *)self, (uint32_t)data->goalHeading, (int)self->turnSpeed)) <=
                self->turnSpeed) {
                self->animation = 22;
                self->phase++;
                return;
            }
            break;
        case 2:
            TurnEntityToward((struct EntityBody *)self, (uint32_t)data->goalHeading, (int)self->turnSpeed);
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                RushMammoo_SpawnIcefieldBeamAtPart(self);
                data->timer = 0;
                self->phase++;
                return;
            }
            break;
        case 3:
            data->timer++;
            if (data->timer >= 16) {
                data->timer = 0;
                self->phase++;
                return;
            }
            break;
        case 4:
            data->timer++;
            if (data->timer >= 20) {
                self->animation = 23;
                self->phase++;
                return;
            }
            break;
        case 5:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                self->animation = 0;
                self->phase++;
                return;
            }
            break;
        case 6:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                data->status &= ~(RUSH_MAMMOO_KNOCKED_DOWN | RUSH_MAMMOO_STUNNED);
                if ((data->status & RUSH_MAMMOO_ANGRY) != 0) {
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                    return;
                }
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F2CB8 */
void RushMammoo_SmokeFromBrokenPart(Actor *self)
{
    RushMammooData *data = (RushMammooData *)&self->data;
    PartPosition *partPosition;
    Model *smoke;
    uint32_t random;
    if ((g_frameCounter & 1) != 0) {
        self->tint = 0x421f;
    } else {
        self->tint = ENTITY_TINT_NORMAL;
    }
    if ((data->status & RUSH_MAMMOO_ANGRY) != 0) {
        partPosition = GetModelPartPosition(self, 3);
    } else {
        partPosition = GetModelPartPosition(self, 2);
    }
    g_workPoint.parts.x = partPosition->x + 128 - ((random = NEXT_RANDOM2()) & 0xff);
    g_workPoint.parts.y = partPosition->y + 128 - (random >> 8 & 0xff);
    g_workPoint.parts.z = partPosition->z + 128 - (random >> 16 & 0xff);
    switch (self->phase) {
        case 0:
            self->animation = 16;
            self->phase++;
            data->timer = 0;
            smoke = CreateCommonModel();
            if (smoke != 0) {
                uint32_t color;
                smoke->flags = 1;
                smoke->type = 7;
                smoke->variant = 0;
                smoke->spawnFlags |= 2;
                smoke->position.components.x.parts.units = g_workPoint.parts.x;
                smoke->position.components.y.parts.units = g_workPoint.parts.y;
                color = g_randomSeed >> 24;
                smoke->position.components.z.parts.units = g_workPoint.parts.z;
                smoke->spawn.values.spawnValue2 = 0;
                smoke->spawn.values.spawnValue = (color & 0x3f) + 0xc0;
            }
            break;
        case 1:
            if (++data->timer >= 3) {
                data->timer = 0;
                smoke = CreateCommonModel();
                if (smoke != 0) {
                    uint32_t color;
                    smoke->flags = 1;
                    smoke->type = 7;
                    smoke->variant = 0;
                    smoke->spawnFlags |= 2;
                    smoke->position.components.x.parts.units = g_workPoint.parts.x;
                    smoke->position.components.y.parts.units = g_workPoint.parts.y;
                    smoke->position.components.z.parts.units = g_workPoint.parts.z;
                    color = g_randomSeed >> 24;
                    smoke->spawn.values.spawnValue = (color & 0x3f) + 0xc0;
                    smoke->spawn.values.spawnValue2 = 0;
                }
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->timer = 0;
                self->phase++;
                return;
            }
            break;
        case 2:
            if (++data->timer >= 15) {
                data->status &= ~(RUSH_MAMMOO_STUNNED | RUSH_MAMMOO_KNOCKED_DOWN);
                self->step = 13;
                data->weakSpotHits->staggerBuildup = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800F3548 */
int RushMammoo_StickToFloor(Actor *self, int collisionGroups)
{
    int floorHeight;
    int collision;
    RushMammooData *data = RUSH_MAMMOO_DATA(self);
    if ((signed char)self->airborne == 0) {
        floorHeight = FindFloorHeightAt(&self->position.coordinates, self->collisionShape,
                                        self->position.components.y.parts.units - self->previousPosition.y.parts.units,
                                        collisionGroups);
        if ((uint32_t)(floorHeight - self->position.components.y.parts.units + 128) <= 256) {
            self->position.components.y.value = floorHeight << 16;
        } else if (self->position.components.y.parts.units > floorHeight) {
            if (ResolveEntityMapCollision((struct EntityBody *)self, collisionGroups) < 0) {
                self->position.coordinates = self->previousPosition;
            }
            return 2;
        } else {
            self->airborne = 1;
            data->status |= RUSH_MAMMOO_AIRBORNE;
            return 1;
        }
    } else {
        /* No collision groups are passed, so the callee gets what the register still holds. A negative result does not
           restore the previous position here. */
        collision = ResolveEntityMapCollision((struct EntityBody *)self, collisionGroups); /* PS1 wrap */
        if ((collision & COLLISION_FLOOR) != 0) {
            self->airborne = 0;
            data->status &= ~RUSH_MAMMOO_AIRBORNE;
        }
        return 2;
    }
    return 0;
}

/* 0x800F1A74 */
void RushMammoo_ApproachThenPickMove(Actor *self)
{
    RushMammooData *data = RUSH_MAMMOO_DATA(self);
    uint8_t nextMoves[8] = { 0, 0, 1, 1, 2, 3, 3, 4 };
    switch (self->phase) {
        case 0:
            data->timer = (NEXT_RANDOM2() & 0xf) + 30;
            self->velocity.z = -256;
            self->animation = 15;
            self->turnSpeed = 24;
            self->phase++;
        case 1:
            if (TurnEntityToward((struct EntityBody *)self, data->headingToPlayer, self->turnSpeed) < 0) {
                TurnEntityToward((struct EntityBody *)self, data->headingToPlayer, self->turnSpeed);
            } else {
                TurnEntityToward((struct EntityBody *)self, data->headingToPlayer, self->turnSpeed);
            }
            data->timer--;
            if (data->timer == 0) {
                self->turnSpeed = 0;
                self->velocity.z = 0;
                data->timer = (NEXT_RANDOM2() & 0xf) + 30;
                switch (nextMoves[NEXT_RANDOM2() & 7]) {
                    case 0:
                        self->step = 6;
                        ENTITY_RESET_PHASE(self);
                        break;
                    case 1:
                        self->step = 12;
                        ENTITY_RESET_PHASE(self);
                        break;
                    case 2:
                        self->step = 11;
                        ENTITY_RESET_PHASE(self);
                        break;
                    case 3:
                        self->step = 13;
                        ENTITY_RESET_PHASE(self);
                        break;
                    case 4:
                        self->step = 5;
                        ENTITY_RESET_PHASE(self);
                        break;
                }
            }
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    RushMammoo_StickToFloor(self, 2);
}

/* 0x800F0F78 */
void UpdateRushMammoo(Actor *self)
{
    RushMammooData *data;
    EntityPosition *position;
    int angleToPlayer;
    short headingToPlayer;
    data = (RushMammooData *)&self->data;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    RUSH_MAMMOO_UPDATE_DATA(self)->facing.previous = RUSH_MAMMOO_UPDATE_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if ((data->status & RUSH_MAMMOO_ANGRY) != 0) {
        self->tint = (g_frameCounter & 0xf) + 0x10 | 0x4200;
    } else {
        self->tint = ENTITY_TINT_NORMAL;
    }
    if (RUSH_MAMMOO_UPDATE_DATA(self)->movement.airborne != 0) {
        self->velocity.y += self->acceleration.y;
        if (self->velocity.y > 8192) {
            self->velocity.y = 8192;
        }
    } else {
        self->velocity.y = 0;
    }
    g_rushMammooStates[self->state](self);
    if ((unsigned)GetDistanceXZ(&self->position.coordinates, &g_rushMammooArenaCenter) >= 2816) {
        data->status |= RUSH_MAMMOO_OUTSIDE_ARENA;
    } else {
        data->status &= ~RUSH_MAMMOO_OUTSIDE_ARENA;
    }
    if ((unsigned)GetDistanceXZ(&g_rushMammooArenaCenter, &g_player.position.coordinates) < 2816) {
        data->status |= RUSH_MAMMOO_PLAYER_IN_ARENA;
    } else {
        data->status &= ~RUSH_MAMMOO_PLAYER_IN_ARENA;
    }
    position = &self->position.coordinates;
    data->playerDistanceData.playerDistance = GetDistanceXZ(position, &g_player.position.coordinates);
    headingToPlayer = GetHeadingTo(&g_player.position.coordinates, position);
    data->headingToPlayer = headingToPlayer;
    if (ShortestAngleDelta12(self->rotation.heading, headingToPlayer) < 0) {
        angleToPlayer = -ShortestAngleDelta12(self->rotation.heading, data->headingToPlayer);
    } else {
        angleToPlayer = ShortestAngleDelta12(self->rotation.heading, data->headingToPlayer);
    }
    if (angleToPlayer < ANGLE_45) {
        data->status = data->status & ~RUSH_MAMMOO_PLAYER_BESIDE | RUSH_MAMMOO_PLAYER_AHEAD;
    } else if (angleToPlayer < ANGLE_135) {
        data->status = data->status & ~RUSH_MAMMOO_PLAYER_AHEAD | RUSH_MAMMOO_PLAYER_BESIDE;
    } else {
        data->status &= ~(RUSH_MAMMOO_PLAYER_AHEAD | RUSH_MAMMOO_PLAYER_BESIDE);
    }
    UpdateOffscreenFlag(self, 0);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 768, 256, 0);
    }
}

/* 0x800F18A0 */
void RushMammoo_ApproachUntilAttackChance(Actor *self)
{
    RushMammooData *data;
    uint8_t chargeChances[8];
    memset(chargeChances, 0, sizeof(chargeChances));
    chargeChances[6] = 1;
    chargeChances[7] = 1;
    data = RUSH_MAMMOO_DATA(self);
    switch (self->phase) {
        case 0:
            data->timer = (NEXT_RANDOM2() & 0xf) + 30;
            self->velocity.z = -256;
            self->animation = 15;
            self->turnSpeed = 24;
            self->phase++;
        case 1:
            if (TurnEntityToward((struct EntityBody *)self, data->headingToPlayer, self->turnSpeed) < 0) {
                TurnEntityToward((struct EntityBody *)self, data->headingToPlayer, self->turnSpeed);
            } else {
                TurnEntityToward((struct EntityBody *)self, data->headingToPlayer, self->turnSpeed);
            }
            data->timer--;
            if (data->timer == 0 || ((data->status & RUSH_MAMMOO_OUTSIDE_ARENA) != 0 &&
                                     (data->status & RUSH_MAMMOO_PLAYER_IN_ARENA) == 0)) {
                data->timer = (NEXT_RANDOM2() & 0xf) + 30;
                if (RushMammoo_RollAttackChance(self) != 0) {
                    if (chargeChances[NEXT_RANDOM2() & 7] != 0) {
                        self->step = 5;
                    } else {
                        self->turnSpeed = 0;
                        self->velocity.z = 0;
                        self->step = 11;
                    }
                    ENTITY_RESET_PHASE(self);
                }
            }
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    RushMammoo_StickToFloor(self, 2);
}

/* 0x800F317C */
void RushMammoo_FireBeamVolleys(Actor *self)
{
    RushMammooData *data = (RushMammooData *)&self->data;
    switch (self->phase) {
        case 0:
            data->goalHeading = data->headingToPlayer;
            data->volleysFired = 0;
            self->animation = 8;
            self->velocity.z = 0;
            self->turnSpeed = 56;
            data->status |= RUSH_MAMMOO_STUNNED;
            self->phase++;
        case 1:
            /* The turning call runs twice. */
            if (ABS(TurnEntityToward((struct EntityBody *)self, (uint32_t)data->goalHeading, (int)self->turnSpeed)) <=
                self->turnSpeed) {
                self->animation = 22;
                self->phase++;
                return;
            }
            break;
        case 2:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                RushMammoo_SpawnIcefieldBeamAtPart(self);
                data->timer = 0;
                self->phase++;
                return;
            }
            break;
        case 3:
            data->timer++;
            if (data->timer >= 16) {
                data->volleysFired++;
                data->timer = 0;
                self->phase++;
                return;
            }
            break;
        case 4:
            data->timer++;
            if (data->timer >= 20) {
                if (data->volleysFired == 3) {
                    self->animation = 23;
                    self->phase++;
                } else {
                    data->goalHeading = data->headingToPlayer;
                    self->phase = 1;
                }
                return;
            }
            break;
        case 5:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                data->status &= ~(RUSH_MAMMOO_KNOCKED_DOWN | RUSH_MAMMOO_STUNNED);
                self->animation = 0;
                self->phase++;
                return;
            }
            break;
        case 6:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F3658 */
void RushMammoo_SetHitCapsules(Actor *self, int defeated)
{
    uint32_t damage;
    RushMammooData *data;
    uint32_t hitKind;
    uint32_t immuneClasses;
    PartPosition *weakSpotStart;
    PartPosition *weakSpotEnd;
    data = (RushMammooData *)&self->data;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    data->weakSpotHits->hit.x = self->previousPosition.x.parts.units;
    data->weakSpotHits->hit.z = self->previousPosition.z.parts.units;
    data->weakSpotHits->hit.flags = 0;
    if (defeated == 0) {
        hitKind = HIT_KNOCKDOWN | HIT_BODY;
        damage = g_entityStats[self->type][1].contactDamage;
        immuneClasses = 0;
    } else {
        hitKind = HIT_TOUCH;
        damage = 0;
        immuneClasses = 0xff000000;
    }
    g_workPoint.parts.z = 0;
    g_workPoint.parts.x = 0;
    g_workPoint.parts.y = -768;
    TransformPointByModelPart(self, 0, &g_workPoint, &g_hitCapsuleEnd);
    AddHitCapsule(&GetModelPartPosition(self, 0)->x, 120, &g_hitCapsuleEnd.x, 16, &data->hit,
                  (uint32_t)self->index << 24 | 0x401000, immuneClasses | hitKind | damage);
    if ((data->status & RUSH_MAMMOO_ANGRY) == 0 && defeated == 0) {
        weakSpotStart = GetModelPartPosition(self, 2);
        if ((data->status & RUSH_MAMMOO_LIFE_LOW) != 0) {
            weakSpotEnd = weakSpotStart;
        } else {
            weakSpotEnd = GetModelPartPosition(self, 3);
        }
        AddHitCapsule(&weakSpotStart->x, 16, &weakSpotEnd->x, 16, &data->weakSpotHits->hit,
                      (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000), immuneClasses | hitKind | damage);
    }
}

/* 0x800ED908 */
void Quailbon_MoveToPatrolCell(Actor *self)
{
    int targetZIndex;
    QuailbonData *data;
    int result;
    data = (QuailbonData *)&self->data;
    result = (signed char)self->spawn.settings.spawnSetting4;
    result *= 16;
    if ((g_quailbonGridRow1Column3 & 1) == 0) {
        result += 8;
    }
    result += (data->triedCells & 3) * 2;
    targetZIndex = result + 1;
    g_quailbonTargetCellX = ((uint8_t *)g_quailbonTargetCells)[result];
    g_quailbonTargetCellZ = ((uint8_t *)g_quailbonTargetCells)[targetZIndex];
    switch (self->phase) {
        case 0:
            data->status = 0;
            Quailbon_AccelerateAndMove(self, 0, 0, 0);
            ENTITY_START_PHASE(self, 1);
            self->tint = ENTITY_TINT_NORMAL;
            self->velocity.z = 0;
            data->actionData.actionAndPhase = 2;
            data->cellIndex = (signed char)data->cellRow * 7 + (signed char)data->cellColumn;
        case 1:
            result = Quailbon_AimTowardCell(self, (signed char)data->cellColumn, (signed char)data->cellRow);
            if (result == 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            if (result < 0) {
                data->triedCells++;
                return;
            }
            self->phase = 2;
        case 2:
            if (TurnEntityToward((struct EntityBody *)self, data->goalHeading, 64) != 0) {
                self->velocity.z = 0;
                return;
            }
            self->phase++;
        case 3:
            if (Quailbon_FindReachableTarget(self, data) != 0) {
                break;
            }
            Quailbon_AccelerateAndMove(self, 0, 0, -512);
            result = (signed char)data->cellColumn + (signed char)data->cellRow * 7;
            if (data->cellIndex != result) {
                if (g_quailbonGrid[result] != 0) {
                    self->velocity.z = -self->velocity.z;
                    Quailbon_MoveAndUpdateCell(self, 0, 0, self->velocity.z);
                    ENTITY_START_PHASE(self, 2);
                    data->goalHeading ^= ANGLE_180;
                    data->cellIndex = result;
                    return;
                }
                result = data->goalHeading;
                if (Quailbon_AimTowardCell(self, (signed char)data->cellColumn, (signed char)data->cellRow) > 0) {
                    if ((short)((data->goalHeading ^ self->rotation.heading) & 0x400) == 0) {
                        break;
                    }
                    self->phase = 4;
                    data->cellIndex = (signed char)data->cellRow * 7 + (signed char)data->cellColumn;
                    return;
                }
                data->goalHeading = result;
                data->cellIndex = (signed char)data->cellRow * 7 + (signed char)data->cellColumn;
            }
            if (Quailbon_IsAlignedToGrid(self) == 0) {
                break;
            }
            {
                EntityBody *player = &g_playerEntity;
                result = GetClearGridDistance(self, self->rotation.heading, player->position.components.x.parts.units,
                                              player->position.components.z.parts.units);
            }
            if (result > 0) {
                self->step = 9;
                ENTITY_RESET_PHASE(self);
                data->stepTimer = result;
                return;
            }
            result = Quailbon_AimTowardCell(self, (signed char)data->cellColumn, (signed char)data->cellRow);
            if (result == 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            if (result < 0) {
                self->phase = 2;
                data->triedCells++;
                return;
            }
            self->phase = 2;
            data->cellIndex = (signed char)data->cellRow * 7 + (signed char)data->cellColumn;
            return;
        case 4:
            if (self->subPhase == 0) {
                self->subPhase++;
                self->velocity.z = -512;
                data->stepTimer = 24;
            }
            Quailbon_AccelerateAndMove(self, 0, 0, -512);
            TurnEntityToward((struct EntityBody *)self, data->goalHeading, 40);
            if (--data->stepTimer == 0) {
                self->phase = 3;
                self->subPhase = 0;
                self->rotation.heading = data->goalHeading;
                Quailbon_AlignToGrid(self);
            }
            Quailbon_FindReachableTarget(self, data);
            break;
    }
}

/* 0x800F2818 */
void RushMammoo_JumpAndStomp(Actor *self)
{
    int turnLeft;
    int turnSpeed;
    RushMammooData *data = (RushMammooData *)&self->data;
    switch (self->phase) {
        case 0:
            data->goalHeading = data->headingToPlayer;
            data->status |= RUSH_MAMMOO_STUNNED;
            self->turnSpeed = 56;
            self->animation = 8;
            self->phase++;
        case 1:
            turnSpeed = self->turnSpeed;
            turnLeft = TurnEntityToward((struct EntityBody *)self, (int)data->headingToPlayer, turnSpeed);
            if (turnLeft < 0
                    ? -TurnEntityToward((struct EntityBody *)self, data->headingToPlayer, self->turnSpeed) <= turnSpeed
                    : TurnEntityToward((struct EntityBody *)self, data->headingToPlayer, self->turnSpeed) <=
                          turnSpeed) {
                self->animation = 18;
                PlaySoundAt(SOUND_RUSH_MAMMOO_JUMP, &self->position.coordinates);
                self->phase++;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 19;
                self->velocity.y = 64000;
                self->airborne = 1;
                self->phase++;
            }
            break;
        case 3:
            if (self->velocity.y >= 0) {
                self->animation = 20;
            }
            if (self->airborne == 0) {
                RushMammoo_SpawnBeam(self);
                PlaySoundAt(SOUND_RUSH_MAMMOO_LAND, &self->position.coordinates);
                self->animation = 21;
                self->phase++;
            }
            break;
        case 4:
            RushMammoo_SpawnSmokePuffRing(self, 2);
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                StartCameraShakeAt(0x8c000, 8192, 16, 448, (struct EntityPosition *)&self->position);
                data->status &= ~(RUSH_MAMMOO_KNOCKED_DOWN | RUSH_MAMMOO_STUNNED);
                if ((data->status & RUSH_MAMMOO_ANGRY) != 0) {
                    self->step = 2;
                } else {
                    self->step = 1;
                }
                ENTITY_RESET_PHASE(self);
            }
    }
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, 0);
    RushMammoo_StickToFloor(self, 2);
}

/* 0x800F4108 */
void RushMammoo_SpawnIcefieldBeamAtPart(Actor *self)
{
    SceneObject *object;
    PaddedShortVector *spawnPoint;
    g_workPoint.parts.z = 0;
    g_workPoint.parts.x = 0;
    g_workPoint.parts.y = 256;
    TransformPointByModelPart(self, 0, &g_workPoint.parts, &g_workPoint2);
    object = CreateStageObject();
    if (object != 0) {
        spawnPoint = &g_workPoint2;
        object->flags = 1;
        object->type = 0x14;
        object->variant = 0;
        object->spawnFlags |= 2;
        object->position.components.x.parts.units = spawnPoint->x;
        object->position.components.y.parts.units = spawnPoint->y;
        object->position.components.z.parts.units = spawnPoint->z;
        object->rotation.heading = self->rotation.heading;
    }
    RushMammoo_SpawnFadingFlickerBurstAtPart(self);
}
