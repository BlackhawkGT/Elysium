#include "scene_map_setup.h"
#include "scalar_types.h"

void SetupStage00(void);
void SetupStage01(void);
void SetupStage02(void);
void SetupStage03(void);
void SetupFlutterA(void);
void SetupFlutterB(void);
void SetupFlutterC(void);
void SetupFlutterD(void);
void SetupYosyonkeA(void);
void SetupYosyonkeCity(void);
void SetupYosyonkeB(void);
void SetupYosyonkeGallery(void);
void SetupYosyonkeC(void);
void SetupCalincaTundraA(void);
void SetupCalincaTundraB(void);
void SetupAbandonedMine(void);
void SetupIcefieldA(void);
void SetupIcefieldB(void);
void SetupMandaRuinsA(void);
void SetupMandaRuinsB(void);
void SetupMandaRuinsC(void);
void SetupDefensePlatformA(void);
void SetupDefensePlatformB(void);
void SetupNinoShipDock(void);
void SetupNinoRoof(void);
void SetupNinoRoof_Stage1802(void);
void SetupDefensePlatformC(void);
void SetupRuminoaA(void);
void SetupRuminoaB(void);
void SetupStage1C(void);
void SetupIcefieldC(void);
void SetupFlutterE(void);
void SetupCalbaniaBaseFront(void);
void SetupKitoVillage(void);
void SetupCalbaniaPlainsA(void);
void SetupCalbaniaPlainsB(void);
void SetupCalbaniaPlainsC(void);
void SetupPoktePlains(void);
void SetupPokteVillage(void);
void SetupSaulKadaRuinsA(void);
void SetupSaulKadaRuinsB(void);
void SetupSaulKadaRuinsC(void);
void SetupKimotomaA(void);
void SetupKimotomaB(void);
void SetupKimotomaC(void);
void SetupKimotomaD(void);
void SetupCalincaRuinsA(void);
void SetupCalincaRuinsB(void);
void SetupCalincaRuinsC(void);
void SetupGlydesBaseA(void);
void SetupGlydesBaseB(void);
void SetupPokteMayorsHome(void);
void SetupSaulKadaRuinsD(void);
void SetupSaulKadaRuinsE(void);
void SetupNinoRuinsA(void);
void SetupNinoRuinsB(void);
void SetupNinoRuinsC(void);
void SetupNinoRuinsD(void);
void SetupStage39(void);
void SetupStage3A(void);
void SetupKimotomaE(void);
void SetupKimotomaF(void);
void SetupSulphurBottomA(void);
void SetupSulphurBottomB(void);
void SetupSulphurBottomDock(void);
void SetupElysium(void);
void SetupDefenseAreaA(void);
void SetupDefenseAreaB(void);
void SetupMotherZoneA(void);
void SetupMotherZoneB(void);
void SetupMotherZoneC(void);
void SetupStage46(void);
void SetupYosyonkeD(void);
void SetupSaulKadaDesert(void);
void SetupStage49(void);
void SetupTutorial(void);
void SetupSulphurBottomDeck(void);
void SetupMotherZoneD(void);
void SetupGuildRuins(void);
void SetupPokteCavernsA(void);
void SetupKitoCaverns(void);
void SetupKimotomaCaverns(void);
void SetupPokteCavernsB(void);
void SetupStage52(void);
void SetupStage53(void);
void SetupStage53_Stage5301(void);
void SetupStage54(void);
void SetupStage55(void);
void SetupElysiumMastersRoom(void);
void SetupStage57(void);
void SetupMotherZoneE(void);
void SetupStage59(void);
void SetupStage5A(void);
void SetupStage5B(void);
void SetupMotherZoneF(void);

/* The PS1 file names, with the stages in reverse order (STAGE5C.BIN to STAGE00.BIN), then PL_SHL10.BIN to
   PL_SHL02.BIN. */
/* 0x800AD3A0 */
char g_psxStageOverlayPaths[93][32] = {
    "D:\\PSX\\DASH2\\PROG\\STAGE5C.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE5B.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE5A.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE59.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE58.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE57.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE56.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE55.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE54.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE53.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE52.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE51.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE50.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE4F.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE4E.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE4D.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE4C.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE4B.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE4A.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE49.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE48.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE47.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE46.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE45.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE44.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE43.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE42.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE41.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE40.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE3F.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE3E.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE3D.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE3C.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE3B.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE3A.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE39.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE38.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE37.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE36.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE35.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE34.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE33.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE32.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE31.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE30.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE2F.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE2E.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE2D.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE2C.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE2B.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE2A.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE29.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE28.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE27.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE26.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE25.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE24.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE23.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE22.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE21.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE20.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE1F.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE1E.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE1D.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE1C.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE1B.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE1A.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE19.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE18.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE17.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE16.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE15.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE14.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE13.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE12.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE11.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE10.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE0F.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE0E.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE0D.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE0C.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE0B.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE0A.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE09.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE08.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE07.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE06.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE05.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE04.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE03.BIN",
    "D:\\PSX\\DASH2\\PROG\\STAGE02.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE01.BIN", "D:\\PSX\\DASH2\\PROG\\STAGE00.BIN",
};

/* 0x800ADF40 */
char g_psxPlayerShellOverlayPaths[15][32] = {
    "D:\\PSX\\DASH2\\PROG\\PL_SHL10.BIN", "D:\\PSX\\DASH2\\PROG\\PL_SHL0F.BIN", "D:\\PSX\\DASH2\\PROG\\PL_SHL0E.BIN",
    "D:\\PSX\\DASH2\\PROG\\PL_SHL0D.BIN", "D:\\PSX\\DASH2\\PROG\\PL_SHL0C.BIN", "D:\\PSX\\DASH2\\PROG\\PL_SHL0B.BIN",
    "D:\\PSX\\DASH2\\PROG\\PL_SHL0A.BIN", "D:\\PSX\\DASH2\\PROG\\PL_SHL09.BIN", "D:\\PSX\\DASH2\\PROG\\PL_SHL08.BIN",
    "D:\\PSX\\DASH2\\PROG\\PL_SHL07.BIN", "D:\\PSX\\DASH2\\PROG\\PL_SHL06.BIN", "D:\\PSX\\DASH2\\PROG\\PL_SHL05.BIN",
    "D:\\PSX\\DASH2\\PROG\\PL_SHL04.BIN", "D:\\PSX\\DASH2\\PROG\\PL_SHL03.BIN", "D:\\PSX\\DASH2\\PROG\\PL_SHL02.BIN",
};

/* 0x800DB9C4 */
/* The overlay paths above, in stage order. */
char *g_psxStageOverlayFiles[93] = {
    g_psxStageOverlayPaths[92], g_psxStageOverlayPaths[91], g_psxStageOverlayPaths[90], g_psxStageOverlayPaths[89],
    g_psxStageOverlayPaths[88], g_psxStageOverlayPaths[87], g_psxStageOverlayPaths[86], g_psxStageOverlayPaths[85],
    g_psxStageOverlayPaths[84], g_psxStageOverlayPaths[83], g_psxStageOverlayPaths[82], g_psxStageOverlayPaths[81],
    g_psxStageOverlayPaths[80], g_psxStageOverlayPaths[79], g_psxStageOverlayPaths[78], g_psxStageOverlayPaths[77],
    g_psxStageOverlayPaths[76], g_psxStageOverlayPaths[75], g_psxStageOverlayPaths[74], g_psxStageOverlayPaths[73],
    g_psxStageOverlayPaths[72], g_psxStageOverlayPaths[71], g_psxStageOverlayPaths[70], g_psxStageOverlayPaths[69],
    g_psxStageOverlayPaths[68], g_psxStageOverlayPaths[67], g_psxStageOverlayPaths[66], g_psxStageOverlayPaths[65],
    g_psxStageOverlayPaths[64], g_psxStageOverlayPaths[63], g_psxStageOverlayPaths[62], g_psxStageOverlayPaths[61],
    g_psxStageOverlayPaths[60], g_psxStageOverlayPaths[59], g_psxStageOverlayPaths[58], g_psxStageOverlayPaths[57],
    g_psxStageOverlayPaths[56], g_psxStageOverlayPaths[55], g_psxStageOverlayPaths[54], g_psxStageOverlayPaths[53],
    g_psxStageOverlayPaths[52], g_psxStageOverlayPaths[51], g_psxStageOverlayPaths[50], g_psxStageOverlayPaths[49],
    g_psxStageOverlayPaths[48], g_psxStageOverlayPaths[47], g_psxStageOverlayPaths[46], g_psxStageOverlayPaths[45],
    g_psxStageOverlayPaths[44], g_psxStageOverlayPaths[43], g_psxStageOverlayPaths[42], g_psxStageOverlayPaths[41],
    g_psxStageOverlayPaths[40], g_psxStageOverlayPaths[39], g_psxStageOverlayPaths[38], g_psxStageOverlayPaths[37],
    g_psxStageOverlayPaths[36], g_psxStageOverlayPaths[35], g_psxStageOverlayPaths[34], g_psxStageOverlayPaths[33],
    g_psxStageOverlayPaths[32], g_psxStageOverlayPaths[31], g_psxStageOverlayPaths[30], g_psxStageOverlayPaths[29],
    g_psxStageOverlayPaths[28], g_psxStageOverlayPaths[27], g_psxStageOverlayPaths[26], g_psxStageOverlayPaths[25],
    g_psxStageOverlayPaths[24], g_psxStageOverlayPaths[23], g_psxStageOverlayPaths[22], g_psxStageOverlayPaths[21],
    g_psxStageOverlayPaths[20], g_psxStageOverlayPaths[19], g_psxStageOverlayPaths[18], g_psxStageOverlayPaths[17],
    g_psxStageOverlayPaths[16], g_psxStageOverlayPaths[15], g_psxStageOverlayPaths[14], g_psxStageOverlayPaths[13],
    g_psxStageOverlayPaths[12], g_psxStageOverlayPaths[11], g_psxStageOverlayPaths[10], g_psxStageOverlayPaths[9],
    g_psxStageOverlayPaths[8],  g_psxStageOverlayPaths[7],  g_psxStageOverlayPaths[6],  g_psxStageOverlayPaths[5],
    g_psxStageOverlayPaths[4],  g_psxStageOverlayPaths[3],  g_psxStageOverlayPaths[2],  g_psxStageOverlayPaths[1],
    g_psxStageOverlayPaths[0],
};

/* 0x800DBBFC */
char *g_psxPlayerShellOverlayFiles[15] = {
    g_psxPlayerShellOverlayPaths[14], g_psxPlayerShellOverlayPaths[13], g_psxPlayerShellOverlayPaths[12],
    g_psxPlayerShellOverlayPaths[11], g_psxPlayerShellOverlayPaths[10], g_psxPlayerShellOverlayPaths[9],
    g_psxPlayerShellOverlayPaths[8],  g_psxPlayerShellOverlayPaths[7],  g_psxPlayerShellOverlayPaths[6],
    g_psxPlayerShellOverlayPaths[5],  g_psxPlayerShellOverlayPaths[4],  g_psxPlayerShellOverlayPaths[3],
    g_psxPlayerShellOverlayPaths[2],  g_psxPlayerShellOverlayPaths[1],  g_psxPlayerShellOverlayPaths[0],
};

/* 0x800DBC38 */
SceneVoidCallback g_stageSetups[93] = {
    SetupStage00,           SetupStage01,           SetupStage02,
    SetupStage03,           SetupFlutterA,          SetupFlutterB,
    SetupFlutterC,          SetupFlutterD,          SetupYosyonkeA,
    SetupYosyonkeCity,      SetupYosyonkeB,         SetupYosyonkeGallery,
    SetupYosyonkeC,         SetupCalincaTundraA,    SetupCalincaTundraB,
    SetupAbandonedMine,     SetupIcefieldA,         SetupIcefieldB,
    SetupMandaRuinsA,       SetupMandaRuinsB,       SetupMandaRuinsC,
    SetupDefensePlatformA,  SetupDefensePlatformB,  SetupNinoShipDock,
    SetupNinoRoof,          SetupDefensePlatformC,  SetupRuminoaA,
    SetupRuminoaB,          SetupStage1C,           SetupIcefieldC,
    SetupFlutterE,          SetupCalbaniaBaseFront, SetupKitoVillage,
    SetupCalbaniaPlainsA,   SetupCalbaniaPlainsB,   SetupCalbaniaPlainsC,
    SetupPoktePlains,       SetupPokteVillage,      SetupSaulKadaRuinsA,
    SetupSaulKadaRuinsB,    SetupSaulKadaRuinsC,    SetupKimotomaA,
    SetupKimotomaB,         SetupKimotomaC,         SetupKimotomaD,
    SetupCalincaRuinsA,     SetupCalincaRuinsB,     SetupCalincaRuinsC,
    SetupGlydesBaseA,       SetupGlydesBaseB,       SetupPokteMayorsHome,
    SetupSaulKadaRuinsD,    SetupSaulKadaRuinsE,    SetupNinoRuinsA,
    SetupNinoRuinsB,        SetupNinoRuinsC,        SetupNinoRuinsD,
    SetupStage39,           SetupStage3A,           SetupKimotomaE,
    SetupKimotomaF,         SetupSulphurBottomA,    SetupSulphurBottomB,
    SetupSulphurBottomDock, SetupElysium,           SetupDefenseAreaA,
    SetupDefenseAreaB,      SetupMotherZoneA,       SetupMotherZoneB,
    SetupMotherZoneC,       SetupStage46,           SetupYosyonkeD,
    SetupSaulKadaDesert,    SetupStage49,           SetupTutorial,
    SetupSulphurBottomDeck, SetupMotherZoneD,       SetupGuildRuins,
    SetupPokteCavernsA,     SetupKitoCaverns,       SetupKimotomaCaverns,
    SetupPokteCavernsB,     SetupStage52,           SetupStage53,
    SetupStage54,           SetupStage55,           SetupElysiumMastersRoom,
    SetupStage57,           SetupMotherZoneE,       SetupStage59,
    SetupStage5A,           SetupStage5B,           SetupMotherZoneF,
};

/* 0x800DBB38 */
/* 0xFF keeps the current region. */
/* clang-format off */
uint8_t g_stageRegions[96] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,    0,    0,    0,    0,    0,    0,    0,    0,
       1,    1,    3,    3,    3,    4,    4,    4,    4,    4,    4,    4, 0xFF,    1, 0xFF,    5,
       5,    5,    5,    5,    3,    3,    6,    6,    6,    6,    6,    6,    6,    0,    0,    0,
       5,    5,    3,    6,    6,    4,    4,    4,    4, 0xFF, 0xFF,    6,    6,    2,    2,    2,
       7,    7,    7,    7,    7,    7, 0xFF,    0,    6, 0xFF, 0xFF,    2,    7,    4,    3,    5,
       3,    3, 0xFF, 0xFF, 0xFF,    0,    7, 0xFF,    7, 0xFF, 0xFF, 0xFF, 0xFF,    0,    0,    0,
};
/* clang-format on */

/* 0x800DBBA8 */
int16_t g_equipmentModelFiles[3][6] = {
    { 15, 16, 19, 18, 17, 20 },
    { 9, 10, 13, 12, 11, 14 },
    { 9, 10, 13, 12, 11, 14 },
};

/* 0x800DBBCC */
int16_t g_bodyModelFiles[8] = {
    39, 41, 43, 45, 47, 49, 51, 0,
};

/* 0x800DBBDC */
int16_t g_specialWeaponFiles[15] = {
    22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36,
};

/* 0x8006C4E4 in the main program */
uint8_t g_stageAreaCounts[96] = {
    2,  1,  3,  5, 3, 3, 6, 3, 2, 1, 5, 2, 3, 2,  3,  13, 2,  1, 7, 11, 5, 1, 1,  3,  6,  4, 2, 5, 6, 3, 3, 2,
    2,  1,  1,  1, 3, 7, 7, 9, 6, 2, 5, 4, 1, 10, 12, 9,  5,  2, 1, 1,  6, 6, 14, 16, 13, 2, 4, 2, 5, 4, 7, 2,
    14, 15, 16, 5, 5, 6, 4, 3, 2, 4, 7, 6, 5, 9,  10, 14, 11, 3, 5, 3,  3, 7, 1,  1,  5,  1, 1, 1, 1, 0, 0, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_scene_transition_data[] = {
    {"COMMON/GAME.BIN", (void *)&g_bodyModelFiles, sizeof(g_bodyModelFiles)},
    {"COMMON/GAME.BIN", (void *)&g_equipmentModelFiles, sizeof(g_equipmentModelFiles)},
    {"COMMON/GAME.BIN", (void *)&g_psxPlayerShellOverlayFiles, sizeof(g_psxPlayerShellOverlayFiles)},
    {"COMMON/GAME.BIN", (void *)&g_psxPlayerShellOverlayPaths, sizeof(g_psxPlayerShellOverlayPaths)},
    {"COMMON/GAME.BIN", (void *)&g_psxStageOverlayFiles, sizeof(g_psxStageOverlayFiles)},
    {"COMMON/GAME.BIN", (void *)&g_psxStageOverlayPaths, sizeof(g_psxStageOverlayPaths)},
    {"COMMON/GAME.BIN", (void *)&g_specialWeaponFiles, sizeof(g_specialWeaponFiles)},
    {"COMMON/GAME.BIN", (void *)&g_stageRegions, sizeof(g_stageRegions)},
    {"COMMON/GAME.BIN", (void *)&g_stageSetups, sizeof(g_stageSetups)},
    {0},
};
