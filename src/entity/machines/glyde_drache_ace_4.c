#include "angles.h"
#include "drache_ships.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "glyde_drache_drops.h"
#include "glyde_drache_vertical_speed.h"
#include "game_macros.h"
#include "machine_functions.h"
#include "model_state_views.h"
#include "random.h"
#include "struct_copies.h"
#include "main_resource_bits.h"

/* 0x800F71B4 */
void GlydeDracheAce_Variant3_DescendAndDropBirdbots(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    EntityPosition target = {0}; /* original stack */
    ResidualVector ahead;
    uint32_t headingOffset;
    target.x.parts.units = self->travelHeadingData.targetX;
    target.z.parts.units = self->targetZData.targetZ;
    switch (self->phase) {
        case 0:
            data->status = 0;
            data->moveFlags &= ~GLYDE_DRACHE_NO_WALL_COLLISION;
            self->acceleration.z = -64;
            self->spawn.settings.spawnSetting = 1;
            headingOffset = (NEXT_RANDOM2() & 0x20) + (uint16_t)-16;
            ahead = MakeHeadingVectorXZ((short)(headingOffset + self->rotation.heading), 512);
            self->travelHeadingData.targetX = self->position.components.x.parts.units + ahead.x;
            self->targetZData.targetZ = self->position.components.z.parts.units + ahead.z;
            target.x.parts.units = self->travelHeadingData.targetX;
            target.z.parts.units = self->targetZData.targetZ;
            ENTITY_START_PHASE(self, 1);
        case 1:
            self->velocity.z += 64;
            if (self->velocity.z >= 0) {
                self->velocity.z = 0;
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            GlydeDrache_HoverAroundHeight(self, 350);
            if ((data->moveFlags & 4) == 0) {
                self->velocity.y = 0;
                if ((self->variant & 0xf0) == 0x10) {
                    ENTITY_START_PHASE(self, 3);
                } else {
                    ENTITY_START_PHASE(self, 4);
                }
            }
            break;
        case 3:
            if (self->subPhase == 0) {
                PilotSetup *drop;
                unsigned flag;
                unsigned slot;
                Actor *birdbot;
                drop = &g_glydeDracheAceBirdbotDrops[(signed char)self->spawn.settings.spawnSetting3];
                slot = drop->stageFlag;
                flag = slot + ((signed char)self->spawn.settings.spawnSetting2 - 1);
                if (slot != 0) {
                    if (IsStageFlagSet(flag) != 0 && (birdbot = GlydeDrache_SpawnBirdbotPilotBehind(self, 1)) != 0) {
                        birdbot->spawn.settings.spawnSetting = drop->spawnSetting;
                        birdbot->spawn.settings.spawnSetting2 = drop->spawnSetting2;
                        birdbot->spawn.settings.spawnSetting4 = flag;
                        birdbot->headPitchData.targetX = drop->x;
                        birdbot->headTurnData.targetZ = drop->z;
                        TrackCountingSpawn(birdbot, flag);
                        ClearStageFlag(flag);
                    }
                } else {
                    birdbot = GlydeDrache_SpawnBirdbotPilotBehind(self, 1);
                    if (birdbot != 0) {
                        birdbot->spawn.settings.spawnSetting = drop->spawnSetting;
                        birdbot->spawn.settings.spawnSetting2 = drop->spawnSetting2;
                        birdbot->spawn.settings.spawnSetting4 = 0;
                        birdbot->headPitchData.targetX = drop->x;
                        birdbot->headTurnData.targetZ = drop->z;
                    }
                }
                data->legTimer = 45;
                self->subPhase = 1;
            } else {
                if (--data->legTimer == 0) {
                    signed char remaining = --self->spawn.settings.spawnSetting2;
                    if (remaining == 0) {
                        ENTITY_START_PHASE(self, 4);
                    } else {
                        self->subPhase = 0;
                    }
                }
            }
            OscillateVerticalSpeed(self);
            break;
        case 4:
            GlydeDrache_HoverAroundHeight(self, 1200);
            if ((data->moveFlags & 4) == 0) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    GlydeDrache_TurnTowardPoint(self, &target, 96, 4);
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
}
