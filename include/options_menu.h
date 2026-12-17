#ifndef MML2_OPTIONS_MENU_H
#define MML2_OPTIONS_MENU_H

#include "game_functions.h"
#include "game_globals.h"
#include "controller.h"
#include "gameplay_state.h"
#include "menu_drawing.h"

extern uint8_t g_optionsMenuPages[12];
extern uint8_t g_pointOfViewChoiceValues[4];
extern uint8_t g_lockOnMenuNextSteps[4];
extern uint8_t g_rubyTextChoiceValues[4];
extern uint8_t g_soundOutputChoiceValues[4];
extern uint8_t g_soundVolumeMenuNextSteps[4];
extern void (*g_lockOnOptionSteps[5])(SubScreenMenu *menu);
extern void (*g_soundVolumeSteps[5])(SubScreenMenu *menu);

void RunOptionsMenu(SubScreenMenu *menu);
void SetLockOnOptions(SubScreenMenu *menu);
void SetSoundVolume(SubScreenMenu *menu);
void RunLockOnMenu(SubScreenMenu *menu);
void RunSoundVolumeMenu(SubScreenMenu *menu);
void SetRubyText(SubScreenMenu *menu);
void SetPointOfView(SubScreenMenu *menu);
void SetSoundOutput(SubScreenMenu *menu);

void AdjustVolume(SubScreenMenu *menu);

#endif
