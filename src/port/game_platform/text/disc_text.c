/* The game's text tables that its files carry on the disc, with their places in each version, each as large as the
   larger of the two. Generated from the PS1 decomp's config/us and config/jp disc_data.json. */

#include "game_platform/text/disc_text.h"

uint32_t g_loadGameMessages[125];
_Alignas(4) uint8_t g_mapPageHelpMessages[148];
uint32_t g_mapPageMessages[32];
_Alignas(4) uint8_t g_itemPageHelpMessages[92];
uint32_t g_subScreenMessages[806];
_Alignas(4) uint8_t g_equipmentPageHelpMessages[156];
_Alignas(4) uint8_t g_specialWeaponMenuHelpMessages[132];
_Alignas(4) uint8_t g_bodyPartsMenuHelpMessages[188];
uint32_t g_busterPartsSortMessages[71];
_Alignas(4) uint8_t g_equipmentChoice1HelpMessages[148];
uint32_t g_buttonAssignmentMessages[250];
uint32_t g_controllerHelpMessages[30];
_Alignas(4) uint8_t g_displayPositionMenuMessages[368];
uint32_t g_controllerButtonMessages[145];
_Alignas(4) uint8_t g_optionsChoice1HelpMessages[120];
_Alignas(4) uint8_t g_controlsMenuHelpMessages[116];
_Alignas(4) uint8_t g_controlsChoiceHelpMessages[112];
_Alignas(4) uint8_t g_optionsChoice3HelpMessages[148];
_Alignas(4) uint8_t g_optionsChoice5HelpMessages[84];
uint32_t g_volumeMessages[39];
_Alignas(4) uint8_t g_displayPositionHelpMessages[112];
uint32_t g_restoreDefaultsMessages[15];
_Alignas(4) uint8_t g_stage54Event76Messages[592];
uint32_t g_townspersonCueMessages[1981];
uint32_t g_weaponDevelopmentMessages[1470];
_Alignas(4) uint8_t g_diaryEntryTitles[656];
_Alignas(4) uint8_t g_rollDiaryMessages[7756];
uint32_t g_shopDialogueMessages[1640];
uint32_t g_mandaEvent2BMessages[7362];
_Alignas(4) uint8_t g_specialWeaponStatusMessages[432];
_Alignas(4) uint8_t g_subScreenTabHelpMessages[244];
uint32_t g_systemMessages[400];
_Alignas(4) uint16_t g_destinationNames[282];
_Alignas(4) uint16_t g_itemNames[1786];
uint32_t g_itemDescriptions[2758];
_Alignas(4) uint16_t g_buttonNameTexts[218];
uint32_t g_locationNames[418];
_Alignas(4) uint8_t g_optionsChoice4HelpMessages[60];

const DiscText g_discTexts[] = {
    { g_loadGameMessages, sizeof g_loadGameMessages, { "COMMON/DEMO.BIN", 0x800B116C, 500 }, { "COMMON/DEMO.BIN", 0x800B1158, 400 } },
    { g_mapPageHelpMessages, sizeof g_mapPageHelpMessages, { "COMMON/SUBSCN.BIN", 0x801E10AC, 148 }, { "COMMON/SUBSCN.BIN", 0x801E10F4, 136 } },
    { g_mapPageMessages, sizeof g_mapPageMessages, { "COMMON/SUBSCN.BIN", 0x801E1140, 128 }, { "COMMON/SUBSCN.BIN", 0x801E117C, 124 } },
    { g_itemPageHelpMessages, sizeof g_itemPageHelpMessages, { "COMMON/SUBSCN.BIN", 0x801E13B4, 92 }, { "COMMON/SUBSCN.BIN", 0x801E13EC, 88 } },
    { g_subScreenMessages, sizeof g_subScreenMessages, { "COMMON/SUBSCN.BIN", 0x801E1410, 3224 }, { "COMMON/SUBSCN.BIN", 0x801E1444, 2672 } },
    { g_equipmentPageHelpMessages, sizeof g_equipmentPageHelpMessages, { "COMMON/SUBSCN.BIN", 0x801E2500, 156 }, { "COMMON/SUBSCN.BIN", 0x801E230C, 132 } },
    { g_specialWeaponMenuHelpMessages, sizeof g_specialWeaponMenuHelpMessages, { "COMMON/SUBSCN.BIN", 0x801E259C, 132 }, { "COMMON/SUBSCN.BIN", 0x801E2390, 108 } },
    { g_bodyPartsMenuHelpMessages, sizeof g_bodyPartsMenuHelpMessages, { "COMMON/SUBSCN.BIN", 0x801E2620, 120 }, { "COMMON/SUBSCN.BIN", 0x801E23FC, 188 } },
    { g_busterPartsSortMessages, sizeof g_busterPartsSortMessages, { "COMMON/SUBSCN.BIN", 0x801E2698, 276 }, { "COMMON/SUBSCN.BIN", 0x801E24B8, 284 } },
    { g_equipmentChoice1HelpMessages, sizeof g_equipmentChoice1HelpMessages, { "COMMON/SUBSCN.BIN", 0x801E27AC, 148 }, { "COMMON/SUBSCN.BIN", 0x801E25D4, 124 } },
    { g_buttonAssignmentMessages, sizeof g_buttonAssignmentMessages, { "COMMON/SUBSCN.BIN", 0x801E2C14, 1000 }, { "COMMON/SUBSCN.BIN", 0x801E2A24, 916 } },
    { g_controllerHelpMessages, sizeof g_controllerHelpMessages, { "COMMON/SUBSCN.BIN", 0x801E2FFC, 116 }, { "COMMON/SUBSCN.BIN", 0x801E2DB8, 120 } },
    { g_displayPositionMenuMessages, sizeof g_displayPositionMenuMessages, { "COMMON/SUBSCN.BIN", 0x801E3070, 368 }, { "COMMON/SUBSCN.BIN", 0x801E2E30, 356 } },
    { g_controllerButtonMessages, sizeof g_controllerButtonMessages, { "COMMON/SUBSCN.BIN", 0x801E31E0, 580 }, { "COMMON/SUBSCN.BIN", 0x801E2F94, 468 } },
    { g_optionsChoice1HelpMessages, sizeof g_optionsChoice1HelpMessages, { "COMMON/SUBSCN.BIN", 0x801E3424, 120 }, { "COMMON/SUBSCN.BIN", 0x801E3168, 84 } },
    { g_controlsMenuHelpMessages, sizeof g_controlsMenuHelpMessages, { "COMMON/SUBSCN.BIN", 0x801E349C, 116 }, { "COMMON/SUBSCN.BIN", 0x801E31BC, 84 } },
    { g_controlsChoiceHelpMessages, sizeof g_controlsChoiceHelpMessages, { "COMMON/SUBSCN.BIN", 0x801E3510, 112 }, { "COMMON/SUBSCN.BIN", 0x801E3210, 72 } },
    { g_optionsChoice3HelpMessages, sizeof g_optionsChoice3HelpMessages, { "COMMON/SUBSCN.BIN", 0x801E3580, 148 }, { "COMMON/SUBSCN.BIN", 0x801E3258, 68 } },
    { g_optionsChoice5HelpMessages, sizeof g_optionsChoice5HelpMessages, { "COMMON/SUBSCN.BIN", 0x801E3614, 84 }, { "COMMON/SUBSCN.BIN", 0x801E32D8, 52 } },
    { g_volumeMessages, sizeof g_volumeMessages, { "COMMON/SUBSCN.BIN", 0x801E3668, 156 }, { "COMMON/SUBSCN.BIN", 0x801E330C, 124 } },
    { g_displayPositionHelpMessages, sizeof g_displayPositionHelpMessages, { "COMMON/SUBSCN.BIN", 0x801E3704, 112 }, { "COMMON/SUBSCN.BIN", 0x801E3388, 84 } },
    { g_restoreDefaultsMessages, sizeof g_restoreDefaultsMessages, { "COMMON/SUBSCN.BIN", 0x801E3774, 60 }, { "COMMON/SUBSCN.BIN", 0x801E33DC, 56 } },
    { g_stage54Event76Messages, sizeof g_stage54Event76Messages, { "DAT/ST04T.BIN", 0x800F03D0, 592 }, { "DAT/ST04T.BIN", 0x800F0430, 460 } },
    { g_townspersonCueMessages, sizeof g_townspersonCueMessages, { "DAT/ST04T.BIN", 0x800F0638, 7924 }, { "DAT/ST04T.BIN", 0x800F0614, 6552 } },
    { g_weaponDevelopmentMessages, sizeof g_weaponDevelopmentMessages, { "DAT/ST04T.BIN", 0x800F25B4, 5880 }, { "DAT/ST04T.BIN", 0x800F2034, 5304 } },
    { g_diaryEntryTitles, sizeof g_diaryEntryTitles, { "DAT/ST05T.BIN", 0x800E9E20, 656 }, { "DAT/ST05T.BIN", 0x800E9E20, 520 } },
    { g_rollDiaryMessages, sizeof g_rollDiaryMessages, { "DAT/ST05T.BIN", 0x800EA0B0, 7756 }, { "DAT/ST05T.BIN", 0x800EA028, 5824 } },
    { g_shopDialogueMessages, sizeof g_shopDialogueMessages, { "DAT/ST0AT.BIN", 0x800EFE58, 6560 }, { "DAT/ST0AT.BIN", 0x800EFE58, 5780 } },
    { g_mandaEvent2BMessages, sizeof g_mandaEvent2BMessages, { "DAT/ST32T.BIN", 0x800EBB28, 29448 }, { "DAT/ST32T.BIN", 0x800EBB1C, 17632 } },
    { g_specialWeaponStatusMessages, sizeof g_specialWeaponStatusMessages, { 0, 0x8006C264, 116 }, { 0, 0x8006BF78, 432 } },
    { g_subScreenTabHelpMessages, sizeof g_subScreenTabHelpMessages, { 0, 0x8006C2D8, 244 }, { 0, 0x8006C128, 192 } },
    { g_systemMessages, sizeof g_systemMessages, { 0, 0x8006C758, 1600 }, { 0, 0x8006C574, 1348 } },
    { g_destinationNames, sizeof g_destinationNames, { 0, 0x8006CD98, 564 }, { 0, 0x8006CAB8, 516 } },
    { g_itemNames, sizeof g_itemNames, { 0, 0x8006CFCC, 3572 }, { 0, 0x8006CCBC, 3508 } },
    { g_itemDescriptions, sizeof g_itemDescriptions, { 0, 0x8006DDC0, 9200 }, { 0, 0x8006DA70, 11032 } },
    { g_buttonNameTexts, sizeof g_buttonNameTexts, { 0, 0x800701B0, 380 }, { 0, 0x80070588, 436 } },
    { g_locationNames, sizeof g_locationNames, { 0, 0x8007032C, 1672 }, { 0, 0x8007073C, 1288 } },
    { g_optionsChoice4HelpMessages, sizeof g_optionsChoice4HelpMessages, { 0, 0, 0 }, { "COMMON/SUBSCN.BIN", 0x801E329C, 60 } },
};
const int g_discTextCount = sizeof g_discTexts / sizeof g_discTexts[0];
