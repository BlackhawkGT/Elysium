#include "entity.h"
#include "game_functions.h"
#include "scalar_types.h"
#include "game_globals.h"
#include "player_struct.h"
#include "saul_kada_group_triggers.h"
#include "audio_listener.h"
#include "scene_resource_allocators.h"
#include "scene_message_triggers.h"
#include "entity_allocators.h"

/* 0x800F0ECC */
void KimotomaC_InitSpawner(SmallEntity *spawner)
{
    ZeroWordRange(&spawner->data.words[0], &spawner->data.words[1]);
    switch (spawner->variant) {
        case 0:
            ENTITY_START_STATE(spawner, 1);
            return;
        case 1:
            if (IsGameFlagSet(0x58A)) {
                RemoveSmallEntity(spawner);
                return;
            }
            break;
    }
    ENTITY_START_STATE(spawner, 1);
}

/* 0x800F6AB8 */
void SaulKadaRuinsA_RunSpawnStep_SpawnWojigaironOnEntry(SmallEntity *self)
{
    SaulKadaSpawnStepWork *work = (SaulKadaSpawnStepWork *)&self->data;
    if (!self->phase && IsInCellArea(g_playerPos, &g_saulKadaRuinsAWojigaironAreas[work->areaIndex])) {
        SpawnSaulKadaWojigaironAt((short *)&g_saulKadaRuinsAWojigaironSpots[work->areaIndex]);
        ++self->phase;
    }
}

/* 0x800F7660 */
void SaulKadaRuinsE_StartGroupsByX(SmallEntity *trigger)
{
    Player *player = &g_player;
    if (!trigger->step) {
        if (!SAUL_KADA_GROUP_TRIGGER_DATA(trigger)->startFlagSet) {
            if (player->position.components.x.parts.units > 2048) {
                SpawnTriggerGroup(0);
                trigger->step = 1;
                return;
            }
            SpawnTriggerGroup(1);
            trigger->step = 1;
            return;
        }
        if (player->position.components.x.parts.units > 2048) {
            SpawnTriggerGroup(2);
            trigger->step = 1;
            return;
        }
        SpawnTriggerGroup(3);
        trigger->step = 1;
    }
}

/* 0x800F1080 */
void SpawnExplosionAtShortPosition(short *position)
{
    Model *explosion = CreateCommonModel();
    if (explosion) {
        explosion->flags = 1;
        explosion->spawnFlags |= 2;
        explosion->type = 7;
        explosion->subtype = 0;
        explosion->variant = 0;
        explosion->position.components.x.value = (int)position[0] * 65536;
        explosion->position.components.y.value = (int)position[1] * 65536;
        explosion->position.components.z.value = (int)position[2] * 65536;
        explosion->spawn.values.spawnValue = position[3];
        explosion->spawn.values.spawnValue2 = 0;
    }
}

/* 0x800FAFFC */
void ShowMessageWhenFlagsMatch(SmallEntity *trigger)
{
    int mustBeSet = (signed char)trigger->spawn.settings.spawnSetting4;
    unsigned matchCount = 0;
    short *flag = (short *)&trigger->position;
    unsigned count = 2;
    do {
        if (*flag != -1) {
            if (mustBeSet & 1)
                matchCount += IsGameFlagSet(*flag);
            else
                matchCount += (unsigned)IsGameFlagSet(*flag) ^ 1u;
        } else
            ++matchCount;
        ++flag;
        mustBeSet >>= 1;
    } while (count-- > 0);
    if (matchCount == 3)
        ShowMessageAndSetFlag(trigger);
}
