#include "player_functions.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "state_tables.h"

void PlayerAction00(Player *player);
void PlayerAction01(Player *player);
void PlayerAction02(Player *player);
void PlayerAction03(Player *player);
void PlayerAction04(Player *player);
void PlayerAction05(Player *player);
void PlayerAction06(Player *player);
void PlayerAction07(Player *player);
void PlayerAction08(Player *player);
void PlayerAction09(Player *player);
void PlayerAction10(Player *player);
void PlayerAction11(Player *player);
void PlayerAction12(Player *player);
void PlayerAction13(Player *player);
void PlayerAction14(Player *player);
void PlayerAction15(Player *player);
void PlayerAction16(Player *player);
void PlayerAction17(Player *player);
void PlayerTalkAction(Player *player);
void PlayerAction19_InDialogue(Player *player);
void PlayerAction20_InDialogue(Player *player);
void PlayerAction00_CheckInput(Player *player);
void PlayerAction01_CheckInput(Player *player);
void PlayerAction02_CheckInput(Player *player);
void PlayerAction03_CheckInput(Player *player);
void PlayerAction04_CheckInput(Player *player);
void PlayerAction05_CheckInput(Player *player);
void PlayerAction06_CheckInput(Player *player);
void PlayerActions07And08_CheckInput(Player *player);
void PlayerAction09_CheckInput(struct Player *player);
void PlayerAction10_CheckInput(Player *player);
void PlayerAction11_CheckInput(Player *player);
void PlayerAction12_CheckInput(Player *player);
void PlayerAction13_CheckInput(Player *player);
void PlayerAction14_CheckInput(Player *player);
void PlayerAction15_CheckInput(Player *player);
void PlayerAction16_CheckInput(Player *player);
void PlayerAction17_CheckInput(Player *player);
void PlayerAction18_CheckInput(Player *player);
void PlayerAction19_CheckInput(Player *player);
void PlayerAction20_CheckInput(Player *player);

/* 0x800DC5B4 */
PlayerStateFunc g_playerActions[] = {
    PlayerAction00,
    PlayerAction01,
    PlayerAction02,
    PlayerAction03,
    PlayerAction04,
    PlayerAction05,
    PlayerAction06,
    PlayerAction07,
    PlayerAction08,
    PlayerAction09,
    PlayerAction10,
    PlayerAction11,
    PlayerAction12,
    PlayerAction13,
    PlayerAction14,
    PlayerAction15,
    PlayerAction16,
    PlayerAction17,
    PlayerTalkAction,
    PlayerAction19_InDialogue,
    PlayerAction20_InDialogue,
};

/* 0x800DC608 */
/* Each empty check is its own copy of DoNothing. */
PlayerStateFunc g_playerActionInputChecks[] = {
    PlayerAction00_CheckInput, PlayerAction01_CheckInput,       PlayerAction02_CheckInput,
    PlayerAction03_CheckInput, PlayerAction04_CheckInput,       PlayerAction05_CheckInput,
    PlayerAction06_CheckInput, PlayerActions07And08_CheckInput, PlayerActions07And08_CheckInput,
    PlayerAction09_CheckInput, PlayerAction10_CheckInput,       PlayerAction11_CheckInput,
    PlayerAction12_CheckInput, PlayerAction13_CheckInput,       PlayerAction14_CheckInput,
    PlayerAction15_CheckInput, PlayerAction16_CheckInput,       PlayerAction17_CheckInput,
    PlayerAction18_CheckInput, PlayerAction19_CheckInput,       PlayerAction20_CheckInput,
};

/* 0x800DC65C */
uint8_t g_playerTurnAnimations[4][4] = {
    { 8, 10, 14, 12 },
    { 12, 8, 10, 14 },
    { 14, 12, 8, 10 },
    { 10, 14, 12, 8 },
};
