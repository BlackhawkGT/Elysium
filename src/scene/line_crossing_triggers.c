#include "entity.h"
#include "entity_variant_dispatch.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "scene_message_triggers.h"
#include "state_tables.h"
#include "world_functions.h"

/* 0x800F6334 */
void ShowMessageOnCrossingXForward(SmallEntity *trigger)
{
    Player *player = &g_player;
    uint8_t type = trigger->variant;
    int requirement = trigger->position.y;
    switch (type) {
        case 3:
            if (requirement != -1 && !IsGameFlagSet(requirement))
                return;
            break;
        case 8:
            if (player->equippedSpecialWeapon != requirement)
                return;
            break;
    }
    if (player->position.components.x.parts.units >= trigger->position.x &&
        player->previousPosition.x.parts.units < trigger->position.x)
        ShowMessageAndSetFlag(trigger);
}

/* 0x800F63F0 */
void ShowMessageOnCrossingXBack(SmallEntity *trigger)
{
    Player *player = &g_player;
    uint8_t type = trigger->variant;
    int requirement = trigger->position.y;
    switch (type) {
        case 4:
            if (requirement != -1 && !IsGameFlagSet(requirement))
                return;
            break;
        case 9:
            if (player->equippedSpecialWeapon != requirement)
                return;
            break;
    }
    if (player->position.components.x.parts.units <= trigger->position.x &&
        player->previousPosition.x.parts.units > trigger->position.x)
        ShowMessageAndSetFlag(trigger);
}

/* 0x800F64AC */
void ShowMessageOnCrossingZForward(SmallEntity *trigger)
{
    Player *player = &g_player;
    uint8_t type = trigger->variant;
    int requirement = trigger->position.y;
    switch (type) {
        case 5:
            if (requirement != -1 && !IsGameFlagSet(requirement))
                return;
            break;
        case 10:
            if (player->equippedSpecialWeapon != requirement)
                return;
            break;
    }
    if (player->position.components.z.parts.units >= trigger->position.z &&
        player->previousPosition.z.parts.units < trigger->position.z)
        ShowMessageAndSetFlag(trigger);
}

/* 0x800F6568 */
void ShowMessageOnCrossingZBack(SmallEntity *trigger)
{
    Player *player = &g_player;
    uint8_t type = trigger->variant;
    int requirement = trigger->position.y;
    switch (type) {
        case 6:
            if (requirement != -1 && !IsGameFlagSet(requirement))
                return;
            break;
        case 11:
            if (player->equippedSpecialWeapon != requirement)
                return;
            break;
    }
    /* Like the forward check, this tests the previous Z with <, unlike the X version. */
    if (player->position.components.z.parts.units <= trigger->position.z &&
        player->previousPosition.z.parts.units < trigger->position.z)
        ShowMessageAndSetFlag(trigger);
}

/* 0x800F6624 */
void MessageTrigger_ShowMessageWhenAllFlagsSet(SmallEntity *trigger)
{
    *(signed char *)&trigger->spawn.settings.spawnSetting4 = -1;
    ShowMessageWhenFlagsMatch(trigger);
}

/* 0x800F6648 */
void ShowMessageForEquippedWeapon(SmallEntity *trigger)
{
    if (g_player.equippedSpecialWeapon == trigger->position.x)
        ShowMessageAndSetFlag(trigger);
}

/* 0x800ED900 */
void StartDialogueAndSetFlag(SmallEntity *trigger)
{
    short flag;
    BeginDialogueAtPosition(0, 0, 0, 0, trigger->spawn.values.spawnValue);
    trigger->state = 2;
    flag = trigger->extra.gameFlag;
    if (flag != -1)
        SetGameFlag(flag);
}

/* 0x800F5848 */
void BeginDialogueAndSetFlag(SmallEntity *trigger)
{
    short flag;
    BeginDialogueAtPosition(0, 0, 1, 0, trigger->spawn.values.spawnValue);
    trigger->state = 2;
    flag = trigger->extra.gameFlag;
    if (flag != -1)
        SetGameFlag(flag);
}

extern SmallEntityFunc g_saulKadaRuinsFlameJetPairSaulKadaRuinsCStates[];

/* 0x8010064C */
void UpdateSaulKadaRuinsFlameJetPair_SaulKadaRuinsC(SmallEntity *self)
{
    g_saulKadaRuinsFlameJetPairSaulKadaRuinsCStates[self->state](self);
}

extern SmallEntityFunc g_saulKadaRuinsKeyMoverSaulKadaRuinsCStates[];

/* 0x801007C4 */
void UpdateSaulKadaRuinsKeyMover_SaulKadaRuinsC(SmallEntity *self)
{
    g_saulKadaRuinsKeyMoverSaulKadaRuinsCStates[self->state](self);
}
