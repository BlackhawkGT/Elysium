#include "quailbon_path.h"
#include "drache_ships.h"
#include "entity.h"
#include "entity_stats.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "player_hit_views.h"
#include "player_views.h"
#include "quailbon.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "struct_copies.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "life_and_energy.h"
#include "quailbon_target_cells.h"

/* 0x800EC74C */
void Quailbon_Init(Actor *self)
{
    EntityStats *stats;
    int attached;
    int life;
    QuailbonData *data = QUAILBON_DATA(self);
    attached = AttachEntityModelVariant(self, &g_quailbonModelVariants[self->subtype]);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->scale.x = 768;
    self->scale.y = 768;
    self->scale.z = 768;
    self->animation = 0;
    self->acceleration.x = 0;
    self->acceleration.z = 0;
    self->headTurnData.aimPitch = 0;
    self->pitchSpeed = 0;
    self->turnSpeed = 0;
    stats = EntityStatsOf(self->type);
    life = (uint8_t)stats->life;
    self->collisionShape = &g_quailbonCollisionShape;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->goalHeading = self->rotation.heading;
    if (self->variant != 0) {
        ENTITY_START_STATE(self, 1);
    } else {
        ENTITY_START_STATE(self, 0x801);
    }
    MarkEntityCell(self->index, 0);
}

/* 0x800EF56C */
int Quailbon_AimTowardCell(Actor *self, int cellX, int cellZ)
{
    int reachable;
    int direction;
    QuailbonData *data = QUAILBON_DATA(self);
    reachable = 0;
    if (cellX == g_quailbonTargetCellX && cellZ == g_quailbonTargetCellZ) {
        return -1;
    }
    direction = Quailbon_FindPathDirection(self, cellX, cellZ);
    if (direction == 0) {
        return 0;
    }
    if (direction < 0) {
        direction = -direction;
    } else {
        reachable = 1;
    }
    direction--;
    data->goalHeading = direction << 10;
    return reachable;
}

/* 0x800EDCA4 */
void Quailbon_DashAcrossGrid(Actor *self)
{
    EntityPosition ahead;
    int cellIndex;
    short speed;
    QuailbonData *data = QUAILBON_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0;
            ENTITY_START_PHASE(self, 1);
            self->tint = ENTITY_TINT_NORMAL;
            self->animation = 2;
            data->actionData.actionAndPhase = 0;
            data->cellIndex = data->cellRow * 7 + data->cellColumn;
            data->stepTimer <<= 10;
            return;
        case 1:
            if ((signed char)self->animationStatus >= 0) {
                return;
            }
            ENTITY_START_PHASE(self, 2);
            self->animation = 3;
            self->velocity.z = -1024;
            data->status |= QUAILBON_BUSY;
            PlaySoundAt(SOUND_QUAILBON_DASH, &self->position.coordinates);
        case 2:
            Quailbon_AccelerateAndMove(self, 0, 0, -1024);
            data->stepTimer += self->velocity.z >> 4;
            cellIndex = data->cellColumn + data->cellRow * 7;
            if (data->cellIndex != cellIndex && g_quailbonGrid[cellIndex] != 0) {
                speed = -self->velocity.z;
                self->velocity.z = speed;
                Quailbon_MoveAndUpdateCell(self, 0, 0, speed);
            } else {
                if (Quailbon_IsAlignedToGrid(self) == 0) {
                    return;
                }
                data->cellIndex = data->cellRow * 7 + data->cellColumn;
                ahead = self->position.coordinates;
                MovePositionAtHeading(&ahead, self->rotation.heading, 0, 0, -16384);
                cellIndex = (ahead.x.parts.units + 3072) >> 10;
                if (IsGridCellBlocked(cellIndex, (ahead.z.parts.units + 3584) >> 10) == 0 && data->stepTimer > 0) {
                    return;
                }
            }
            ENTITY_START_PHASE(self, 3);
            self->animation = 4;
            data->status &= ~QUAILBON_BUSY;
            return;
        case 3:
            if ((signed char)self->animationStatus < 0) {
                self->step = 10;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800FA06C */
CollisionShape g_quailbonCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800FA078 */
uint8_t g_quailbonModelVariants[4] = {
    0,
    1,
    2,
    0,
};

/* 0x800EECF4 */
void Quailbon_ExplodeAndReleaseBirdbot(Actor *self)
{
    QuailbonData *data = QUAILBON_DATA(self);
    Model *debris;
    Actor *pilot;
    self->tint = ENTITY_TINT_FLASH;
    switch (self->step) {
        case 0:
            data->status = 1;
            self->animation = 15;
            self->step++;
            break;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                self->step++;
                self->animation = 16;
                PlaySoundAt(0x1c0, &self->position.coordinates);
            }
            break;
        case 2:
            self->step++;
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
            data->stepTimer = 40;
            debris = CreateCommonModel();
            if (debris != 0) {
                debris->flags = 1;
                debris->type = 8;
                debris->variant = 0;
                debris->spawnFlags |= 2;
                debris->position.components.x.parts.units = self->position.components.x.parts.units;
                debris->position.components.y.parts.units = self->position.components.y.parts.units - 256;
                debris->position.components.z.parts.units = self->position.components.z.parts.units;
                debris->spawn.values.spawnValue = 128;
                debris->spawn.values.spawnValue2 = data->stepTimer;
            }
            g_quailbonGrid[data->cellColumn + data->cellRow * 7] |=
                0x80 >> (signed char)self->spawn.settings.spawnSetting4;
        case 3:
            if (data->stepTimer & 1) {
                self->tint = 0x4214;
            }
            if (data->stepTimer == 20) {
                data->status |= QUAILBON_NO_LOCK_ON;
            }
            if (--data->stepTimer == 0) {
                CountEnemyDefeat();
                DropPickups(&self->position.coordinates, g_entityStats[self->type]->dropTable);
                pilot = CreateActor();
                if (pilot != 0) {
                    pilot->flags = 3;
                    pilot->type = 0x2d;
                    pilot->subtype = 0;
                    pilot->variant = 0;
                    pilot->spawn.settings.spawnSetting = self->variant + 1;
                    pilot->position.coordinates = self->position.coordinates;
                    COPY_FACING(pilot->rotation, self->rotation);
                }
                RemoveActor(self);
                return;
            }
            g_quailbonGrid[data->cellColumn + data->cellRow * 7] |=
                0x80 >> (signed char)self->spawn.settings.spawnSetting4;
    }
}
