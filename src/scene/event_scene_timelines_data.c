#include "scene_event_runners.h"
#include "state_tables.h"

void DoNothing();
void UpdateStage01(void);
void UpdateStage02(void);
void UpdateStage03(void);
void UpdateFlutterA(void);
void UpdateFlutterB(void);
void UpdateFlutterC(void);
void UpdateFlutterD(void);
void UpdateYosyonkeA(void);
void UpdateYosyonkeCity(void);
void UpdateYosyonkeB(void);
void UpdateYosyonkeGallery(void);
void UpdateYosyonkeC(void);
void UpdateCalincaTundraA(void);
void UpdateCalincaTundraB(void);
void UpdateAbandonedMine(void);
void UpdateIcefieldA(void);
void UpdateIcefieldB(void);
void UpdateMandaRuinsA(void);
void UpdateMandaRuinsB(void);
void UpdateMandaRuinsC(void);
void UpdateDefensePlatformA(void);
void UpdateDefensePlatformB(void);
void UpdateNinoShipDock(void);
void UpdateNinoRoof(void);
void UpdateDefensePlatformC(void);
void UpdateRuminoaA(void);
void UpdateRuminoaB(void);
void UpdateStage1C(void);
void UpdateIcefieldC(void);
void UpdateFlutterE(void);
void UpdateCalbaniaBaseFront(void);
void UpdateKitoVillage(void);
void UpdateCalbaniaPlainsA(void);
void UpdateCalbaniaPlainsB(void);
void UpdateCalbaniaPlainsC(void);
void UpdatePoktePlains(void);
void UpdatePokteVillage(void);
void UpdateSaulKadaRuinsA(void);
void UpdateSaulKadaRuinsB(void);
void UpdateSaulKadaRuinsC(void);
void UpdateKimotomaA(void);
void UpdateKimotomaB(void);
void UpdateKimotomaC(void);
void UpdateKimotomaD(void);
void UpdateCalincaRuinsA(void);
void UpdateCalincaRuinsB(void);
void UpdateCalincaRuinsC(void);
void UpdateGlydesBaseA(void);
void UpdateGlydesBaseB(void);
void UpdatePokteMayorsHome(void);
void UpdateSaulKadaRuinsD(void);
void UpdateSaulKadaRuinsE(void);
void UpdateNinoRuinsA(void);
void UpdateNinoRuinsB(void);
void UpdateNinoRuinsC(void);
void UpdateNinoRuinsD(void);
void UpdateStage39(void);
void UpdateStage3A(void);
void UpdateKimotomaE(void);
void UpdateKimotomaF(void);
void UpdateSulphurBottomA(void);
void UpdateSulphurBottomB(void);
void UpdateSulphurBottomDock(void);
void UpdateElysium(void);
void UpdateDefenseAreaA(void);
void UpdateDefenseAreaB(void);
void UpdateMotherZoneA(void);
void UpdateMotherZoneB(void);
void UpdateMotherZoneC(void);
void UpdateStage46(void);
void UpdateYosyonkeD(void);
void UpdateSaulKadaDesert(void);
void UpdateStage49(void);
void UpdateTutorial(void);
void UpdateSulphurBottomDeck(void);
void UpdateMotherZoneD(void);
void UpdateGuildRuins(void);
void UpdatePokteCavernsA(void);
void UpdateKitoCaverns(void);
void UpdateKimotomaCaverns(void);
void UpdatePokteCavernsB(void);
void UpdateStage52(void);
void UpdateStage53(void);
void UpdateStage54(void);
void UpdateStage55(void);
void UpdateElysiumMastersRoom(void);
void UpdateStage57(void);
void UpdateMotherZoneE(void);
void UpdateStage59To5B(void);
void UpdateMotherZoneF(void);

/* 0x800DC404 */
void (*g_stageUpdaters[93])(void) = {
    DoNothing,
    UpdateStage01,
    UpdateStage02,
    UpdateStage03,
    UpdateFlutterA,
    UpdateFlutterB,
    UpdateFlutterC,
    UpdateFlutterD,
    UpdateYosyonkeA,
    UpdateYosyonkeCity,
    UpdateYosyonkeB,
    UpdateYosyonkeGallery,
    UpdateYosyonkeC,
    UpdateCalincaTundraA,
    UpdateCalincaTundraB,
    UpdateAbandonedMine,
    UpdateIcefieldA,
    UpdateIcefieldB,
    UpdateMandaRuinsA,
    UpdateMandaRuinsB,
    UpdateMandaRuinsC,
    UpdateDefensePlatformA,
    UpdateDefensePlatformB,
    UpdateNinoShipDock,
    UpdateNinoRoof,
    UpdateDefensePlatformC,
    UpdateRuminoaA,
    UpdateRuminoaB,
    UpdateStage1C,
    UpdateIcefieldC,
    UpdateFlutterE,
    UpdateCalbaniaBaseFront,
    UpdateKitoVillage,
    UpdateCalbaniaPlainsA,
    UpdateCalbaniaPlainsB,
    UpdateCalbaniaPlainsC,
    UpdatePoktePlains,
    UpdatePokteVillage,
    UpdateSaulKadaRuinsA,
    UpdateSaulKadaRuinsB,
    UpdateSaulKadaRuinsC,
    UpdateKimotomaA,
    UpdateKimotomaB,
    UpdateKimotomaC,
    UpdateKimotomaD,
    UpdateCalincaRuinsA,
    UpdateCalincaRuinsB,
    UpdateCalincaRuinsC,
    UpdateGlydesBaseA,
    UpdateGlydesBaseB,
    UpdatePokteMayorsHome,
    UpdateSaulKadaRuinsD,
    UpdateSaulKadaRuinsE,
    UpdateNinoRuinsA,
    UpdateNinoRuinsB,
    UpdateNinoRuinsC,
    UpdateNinoRuinsD,
    UpdateStage39,
    UpdateStage3A,
    UpdateKimotomaE,
    UpdateKimotomaF,
    UpdateSulphurBottomA,
    UpdateSulphurBottomB,
    UpdateSulphurBottomDock,
    UpdateElysium,
    UpdateDefenseAreaA,
    UpdateDefenseAreaB,
    UpdateMotherZoneA,
    UpdateMotherZoneB,
    UpdateMotherZoneC,
    UpdateStage46,
    UpdateYosyonkeD,
    UpdateSaulKadaDesert,
    UpdateStage49,
    UpdateTutorial,
    UpdateSulphurBottomDeck,
    UpdateMotherZoneD,
    UpdateGuildRuins,
    UpdatePokteCavernsA,
    UpdateKitoCaverns,
    UpdateKimotomaCaverns,
    UpdatePokteCavernsB,
    UpdateStage52,
    UpdateStage53,
    UpdateStage54,
    UpdateStage55,
    UpdateElysiumMastersRoom,
    UpdateStage57,
    UpdateMotherZoneE,
    UpdateStage59To5B,
    UpdateStage59To5B,
    UpdateStage59To5B,
    UpdateMotherZoneF,
};
