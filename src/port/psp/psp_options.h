#pragma once
/* What the PSP version changed, each an option that is off unless chosen */
#ifdef __cplusplus
extern "C" {
#endif

/* Underwater the game drops to 20 FPS; g_underwaterAt30 keeps 30 FPS there, as the PSP version does. */
extern int g_underwaterAt30;
int UnderwaterFrameTicks(void);
struct MessageWindow;
int MessageTypingRests(const struct MessageWindow *box);

/* Puts the PSP version's weapon upgrade prices into the game's price tables, and the PS1's back */
void UsePspUpgradePrices(void);
void UseOriginalUpgradePrices(void);

#ifdef __cplusplus
}
#endif
