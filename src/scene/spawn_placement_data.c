#include "encounters.h"
#include "entity_stats.h"
#include "dropped_pickups.h"

extern EntityStats g_townspersonDefaultStatsClassA[];
extern EntityStats g_townspersonStatsClassA[];
extern EntityStats g_jakkoStatsClassA[];
extern EntityStats g_golbeshStatsClassA[];
extern EntityStats g_horokkoStatsClassA[];
extern EntityStats g_juraidStatsClassA[];
extern EntityStats g_giwanStatsClassA[];
extern EntityStats g_fingeriiStatsClassA[];
extern EntityStats g_tronDefaultStatsClassA[];
extern EntityStats g_pigStatsClassA[];
extern EntityStats g_servbotStatsClassA[];
extern EntityStats g_leopordoStatsClassA[];
extern EntityStats g_unusedActorStatsClassA[];
extern EntityStats g_machineGunCannonStatsClassA[];
extern EntityStats g_engurbotStatsClassA[];
extern EntityStats g_jagdKrabbeStatsClassA[];
extern EntityStats g_recoillessBatteryStatsClassA[];
extern EntityStats g_kalmareStatsClassA[];
extern EntityStats g_matrixBatteryStatsClassA[];
extern EntityStats g_treasureChestStatsClassA[];
extern EntityStats g_snowlbitStatsClassA[];
extern EntityStats g_kuruguruStatsClassA[];
extern EntityStats g_inmiiStatsClassA[];
extern EntityStats g_spinningArmTrapStatsClassA[];
extern EntityStats g_tarbleStatsClassA[];
extern EntityStats g_bolaStatsClassA[];
extern EntityStats g_puurianStatsClassA[];
extern EntityStats g_pohStatsClassA[];
extern EntityStats g_mirumijeeStatsClassA[];
extern EntityStats g_galgalfummiStatsClassA[];
extern EntityStats g_birdbotStatsClassA[];
extern EntityStats g_flutterStatsClassA[];
extern EntityStats g_frongelStatsClassA[];
extern EntityStats g_ninoGunCrewmanStatsClassA[];
extern EntityStats g_ninoDefenseGunStatsClassA[];
extern EntityStats g_mammooStatsClassA[];
extern EntityStats g_nakelStatsClassA[];
extern EntityStats g_sukarittStatsClassA[];
extern EntityStats g_quailbonStatsClassA[];
extern EntityStats g_klaymoorStatsClassA[];
extern EntityStats g_wolfonStatsClassA[];
extern EntityStats g_johnnyStatsClassA[];
extern EntityStats g_balfuraStatsClassA[];
extern EntityStats g_gatzStatsClassA[];
extern EntityStats g_glydeTankStatsClassA[];
extern EntityStats g_glydeTochkaStatsClassA[];
extern EntityStats g_ninoRuinsFishStatsClassA[];
extern EntityStats g_appoAndDahStatsClassA[];
extern EntityStats g_wojigaironStatsClassA[];
extern EntityStats g_drillBonStatsClassA[];
extern EntityStats g_zimmermanStatsClassA[];
extern EntityStats g_hangekalStatsClassA[];
extern EntityStats g_rimblemenjiStatsClassA[];
extern EntityStats g_amistalStatsClassA[];
extern EntityStats g_hoverGustaffStatsClassA[];
extern EntityStats g_sharukurusuStatsClassA[];
extern EntityStats g_mirocStatsClassA[];
extern EntityStats g_glydeMachineGunStatsClassA[];
extern EntityStats g_parabolaGunStatsClassA[];
extern EntityStats g_rollStatsClassA[];
extern EntityStats g_koniStatsClassA[];
extern EntityStats g_balKaccheStatsClassA[];
extern EntityStats g_shuStatsClassA[];
extern EntityStats g_blitzkriegStatsClassA[];
extern EntityStats g_midosuStatsClassA[];
extern EntityStats g_norieibiStatsClassA[];
extern EntityStats g_servbotMoleStatsClassA[];
extern EntityStats g_mandomantalStatsClassA[];
extern EntityStats g_gemeinschaftStatsClassA[];
extern EntityStats g_gemeinschaftGlydeCarStatsClassA[];
extern EntityStats g_ganburiStatsClassA[];
extern EntityStats g_seraFirstFormStatsClassA[];
extern EntityStats g_snowRabbitStatsClassA[];
extern EntityStats g_harinStatsClassA[];
extern EntityStats g_seraSecondFormStatsClassA[];
extern EntityStats g_stage00PropsStatsClassA[];
extern EntityStats g_miitanStatsClassA[];
extern EntityStats g_bonneDracheStatsClassA[];
extern EntityStats g_crabMineStatsClassA[];
extern EntityStats g_slidingStonePillarStatsClassA[];
extern EntityStats g_spinningPlatformStatsClassA[];
extern EntityStats g_glydeDracheStatsClassA[];
extern EntityStats g_glowWallStatsClassA[];
extern EntityStats g_skovorodStatsClassA[];
extern EntityStats g_muttiStatsClassA[];
extern EntityStats g_glydeBombStatsClassA[];
extern EntityStats g_glydeMissileStatsClassA[];
extern EntityStats g_crateStatsClassA[];
extern EntityStats g_otomarnStatsClassA[];
extern EntityStats g_stalactiteStatsClassA[];
extern EntityStats g_juunidStatsClassA[];
extern EntityStats g_toyDuckStatsClassA[];
extern EntityStats g_calincaTrainStatsClassA[];
extern EntityStats g_ganburiLimbStatsClassA[];
extern EntityStats g_kimotomaFounderStatueStatsClassA[];
extern EntityStats g_gemeinschaftEnergyBallStatsClassA[];
extern EntityStats g_townspersonDefaultStatsClassB[];
extern EntityStats g_townspersonStatsClassB[];
extern EntityStats g_jakkoStatsClassB[];
extern EntityStats g_golbeshStatsClassB[];
extern EntityStats g_horokkoStatsClassB[];
extern EntityStats g_juraidStatsClassB[];
extern EntityStats g_giwanStatsClassB[];
extern EntityStats g_fingeriiStatsClassB[];
extern EntityStats g_tronDefaultStatsClassB[];
extern EntityStats g_pigStatsClassB[];
extern EntityStats g_servbotStatsClassB[];
extern EntityStats g_leopordoStatsClassB[];
extern EntityStats g_unusedActorStatsClassB[];
extern EntityStats g_machineGunCannonStatsClassB[];
extern EntityStats g_engurbotStatsClassB[];
extern EntityStats g_jagdKrabbeStatsClassB[];
extern EntityStats g_recoillessBatteryStatsClassB[];
extern EntityStats g_kalmareStatsClassB[];
extern EntityStats g_matrixBatteryStatsClassB[];
extern EntityStats g_treasureChestStatsClassB[];
extern EntityStats g_snowlbitStatsClassB[];
extern EntityStats g_kuruguruStatsClassB[];
extern EntityStats g_inmiiStatsClassB[];
extern EntityStats g_spinningArmTrapStatsClassB[];
extern EntityStats g_tarbleStatsClassB[];
extern EntityStats g_bolaStatsClassB[];
extern EntityStats g_puurianStatsClassB[];
extern EntityStats g_pohStatsClassB[];
extern EntityStats g_mirumijeeStatsClassB[];
extern EntityStats g_galgalfummiStatsClassB[];
extern EntityStats g_birdbotStatsClassB[];
extern EntityStats g_flutterStatsClassB[];
extern EntityStats g_frongelStatsClassB[];
extern EntityStats g_ninoGunCrewmanStatsClassB[];
extern EntityStats g_ninoDefenseGunStatsClassB[];
extern EntityStats g_mammooStatsClassB[];
extern EntityStats g_nakelStatsClassB[];
extern EntityStats g_sukarittStatsClassB[];
extern EntityStats g_quailbonStatsClassB[];
extern EntityStats g_klaymoorStatsClassB[];
extern EntityStats g_wolfonStatsClassB[];
extern EntityStats g_johnnyStatsClassB[];
extern EntityStats g_balfuraStatsClassB[];
extern EntityStats g_gatzStatsClassB[];
extern EntityStats g_glydeTankStatsClassB[];
extern EntityStats g_glydeTochkaStatsClassB[];
extern EntityStats g_ninoRuinsFishStatsClassB[];
extern EntityStats g_appoAndDahStatsClassB[];
extern EntityStats g_wojigaironStatsClassB[];
extern EntityStats g_drillBonStatsClassB[];
extern EntityStats g_zimmermanStatsClassB[];
extern EntityStats g_hangekalStatsClassB[];
extern EntityStats g_rimblemenjiStatsClassB[];
extern EntityStats g_amistalStatsClassB[];
extern EntityStats g_hoverGustaffStatsClassB[];
extern EntityStats g_sharukurusuStatsClassB[];
extern EntityStats g_mirocStatsClassB[];
extern EntityStats g_glydeMachineGunStatsClassB[];
extern EntityStats g_parabolaGunStatsClassB[];
extern EntityStats g_rollStatsClassB[];
extern EntityStats g_koniStatsClassB[];
extern EntityStats g_balKaccheStatsClassB[];
extern EntityStats g_shuStatsClassB[];
extern EntityStats g_blitzkriegStatsClassB[];
extern EntityStats g_midosuStatsClassB[];
extern EntityStats g_norieibiStatsClassB[];
extern EntityStats g_servbotMoleStatsClassB[];
extern EntityStats g_mandomantalStatsClassB[];
extern EntityStats g_gemeinschaftStatsClassB[];
extern EntityStats g_gemeinschaftGlydeCarStatsClassB[];
extern EntityStats g_ganburiStatsClassB[];
extern EntityStats g_seraFirstFormStatsClassB[];
extern EntityStats g_snowRabbitStatsClassB[];
extern EntityStats g_harinStatsClassB[];
extern EntityStats g_seraSecondFormStatsClassB[];
extern EntityStats g_stage00PropsStatsClassB[];
extern EntityStats g_miitanStatsClassB[];
extern EntityStats g_bonneDracheStatsClassB[];
extern EntityStats g_crabMineStatsClassB[];
extern EntityStats g_slidingStonePillarStatsClassB[];
extern EntityStats g_spinningPlatformStatsClassB[];
extern EntityStats g_glydeDracheStatsClassB[];
extern EntityStats g_glowWallStatsClassB[];
extern EntityStats g_skovorodStatsClassB[];
extern EntityStats g_muttiStatsClassB[];
extern EntityStats g_glydeBombStatsClassB[];
extern EntityStats g_glydeMissileStatsClassB[];
extern EntityStats g_crateStatsClassB[];
extern EntityStats g_otomarnStatsClassB[];
extern EntityStats g_stalactiteStatsClassB[];
extern EntityStats g_juunidStatsClassB[];
extern EntityStats g_toyDuckStatsClassB[];
extern EntityStats g_calincaTrainStatsClassB[];
extern EntityStats g_ganburiLimbStatsClassB[];
extern EntityStats g_kimotomaFounderStatueStatsClassB[];
extern EntityStats g_gemeinschaftEnergyBallStatsClassB[];
extern EntityStats g_townspersonDefaultStatsClassS[];
extern EntityStats g_townspersonStatsClassS[];
extern EntityStats g_jakkoStatsClassS[];
extern EntityStats g_golbeshStatsClassS[];
extern EntityStats g_horokkoStatsClassS[];
extern EntityStats g_juraidStatsClassS[];
extern EntityStats g_giwanStatsClassS[];
extern EntityStats g_fingeriiStatsClassS[];
extern EntityStats g_tronDefaultStatsClassS[];
extern EntityStats g_pigStatsClassS[];
extern EntityStats g_servbotStatsClassS[];
extern EntityStats g_leopordoStatsClassS[];
extern EntityStats g_unusedActorStatsClassS[];
extern EntityStats g_machineGunCannonStatsClassS[];
extern EntityStats g_engurbotStatsClassS[];
extern EntityStats g_jagdKrabbeStatsClassS[];
extern EntityStats g_recoillessBatteryStatsClassS[];
extern EntityStats g_kalmareStatsClassS[];
extern EntityStats g_matrixBatteryStatsClassS[];
extern EntityStats g_treasureChestStatsClassS[];
extern EntityStats g_snowlbitStatsClassS[];
extern EntityStats g_kuruguruStatsClassS[];
extern EntityStats g_inmiiStatsClassS[];
extern EntityStats g_spinningArmTrapStatsClassS[];
extern EntityStats g_tarbleStatsClassS[];
extern EntityStats g_bolaStatsClassS[];
extern EntityStats g_puurianStatsClassS[];
extern EntityStats g_pohStatsClassS[];
extern EntityStats g_mirumijeeStatsClassS[];
extern EntityStats g_galgalfummiStatsClassS[];
extern EntityStats g_birdbotStatsClassS[];
extern EntityStats g_flutterStatsClassS[];
extern EntityStats g_frongelStatsClassS[];
extern EntityStats g_ninoGunCrewmanStatsClassS[];
extern EntityStats g_ninoDefenseGunStatsClassS[];
extern EntityStats g_mammooStatsClassS[];
extern EntityStats g_nakelStatsClassS[];
extern EntityStats g_sukarittStatsClassS[];
extern EntityStats g_quailbonStatsClassS[];
extern EntityStats g_klaymoorStatsClassS[];
extern EntityStats g_wolfonStatsClassS[];
extern EntityStats g_johnnyStatsClassS[];
extern EntityStats g_balfuraStatsClassS[];
extern EntityStats g_gatzStatsClassS[];
extern EntityStats g_glydeTankStatsClassS[];
extern EntityStats g_glydeTochkaStatsClassS[];
extern EntityStats g_ninoRuinsFishStatsClassS[];
extern EntityStats g_appoAndDahStatsClassS[];
extern EntityStats g_wojigaironStatsClassS[];
extern EntityStats g_drillBonStatsClassS[];
extern EntityStats g_zimmermanStatsClassS[];
extern EntityStats g_hangekalStatsClassS[];
extern EntityStats g_rimblemenjiStatsClassS[];
extern EntityStats g_amistalStatsClassS[];
extern EntityStats g_hoverGustaffStatsClassS[];
extern EntityStats g_sharukurusuStatsClassS[];
extern EntityStats g_mirocStatsClassS[];
extern EntityStats g_glydeMachineGunStatsClassS[];
extern EntityStats g_parabolaGunStatsClassS[];
extern EntityStats g_rollStatsClassS[];
extern EntityStats g_koniStatsClassS[];
extern EntityStats g_balKaccheStatsClassS[];
extern EntityStats g_shuStatsClassS[];
extern EntityStats g_blitzkriegStatsClassS[];
extern EntityStats g_midosuStatsClassS[];
extern EntityStats g_norieibiStatsClassS[];
extern EntityStats g_servbotMoleStatsClassS[];
extern EntityStats g_mandomantalStatsClassS[];
extern EntityStats g_gemeinschaftStatsClassS[];
extern EntityStats g_gemeinschaftGlydeCarStatsClassS[];
extern EntityStats g_ganburiStatsClassS[];
extern EntityStats g_seraFirstFormStatsClassS[];
extern EntityStats g_snowRabbitStatsClassS[];
extern EntityStats g_harinStatsClassS[];
extern EntityStats g_seraSecondFormStatsClassS[];
extern EntityStats g_stage00PropsStatsClassS[];
extern EntityStats g_miitanStatsClassS[];
extern EntityStats g_bonneDracheStatsClassS[];
extern EntityStats g_crabMineStatsClassS[];
extern EntityStats g_slidingStonePillarStatsClassS[];
extern EntityStats g_spinningPlatformStatsClassS[];
extern EntityStats g_glydeDracheStatsClassS[];
extern EntityStats g_glowWallStatsClassS[];
extern EntityStats g_skovorodStatsClassS[];
extern EntityStats g_muttiStatsClassS[];
extern EntityStats g_glydeBombStatsClassS[];
extern EntityStats g_glydeMissileStatsClassS[];
extern EntityStats g_crateStatsClassS[];
extern EntityStats g_otomarnStatsClassS[];
extern EntityStats g_stalactiteStatsClassS[];
extern EntityStats g_juunidStatsClassS[];
extern EntityStats g_toyDuckStatsClassS[];
extern EntityStats g_calincaTrainStatsClassS[];
extern EntityStats g_ganburiLimbStatsClassS[];
extern EntityStats g_kimotomaFounderStatueStatsClassS[];
extern EntityStats g_gemeinschaftEnergyBallStatsClassS[];

extern EntityStats *g_actorStatsClassB[132];
extern EntityStats *g_modelStatsClassB[93];
extern EntityStats *g_actorStatsClassS[132];
extern EntityStats *g_modelStatsClassS[93];

/* 0x800DE2C8 */
EntityStats *g_actorStatsClassA[132] = {
    g_townspersonDefaultStatsClassA,   /* 0x00 Townsperson */
    g_townspersonStatsClassA,          /* 0x01 Townsperson */
    0,                                 /* 0x02 Roll */
    g_jakkoStatsClassA,                /* 0x03 Jakko */
    g_golbeshStatsClassA,              /* 0x04 Golbesh */
    g_horokkoStatsClassA,              /* 0x05 Horokko */
    g_juraidStatsClassA,               /* 0x06 Juraid */
    g_giwanStatsClassA,                /* 0x07 Giwan */
    g_fingeriiStatsClassA,             /* 0x08 Fingerii */
    g_tronDefaultStatsClassA,          /* 0x09 Tron */
    g_pigStatsClassA,                  /* 0x0A Pig */
    g_servbotStatsClassA,              /* 0x0B Servbot */
    0,                                 /* 0x0C BonneTank */
    g_leopordoStatsClassA,             /* 0x0D Leopordo */
    g_unusedActorStatsClassA,          /* 0x0E */
    g_machineGunCannonStatsClassA,     /* 0x0F MachineGunCannon */
    g_engurbotStatsClassA,             /* 0x10 Engurbot */
    g_jagdKrabbeStatsClassA,           /* 0x11 JagdKrabbe */
    g_recoillessBatteryStatsClassA,    /* 0x12 RecoillessBattery */
    g_kalmareStatsClassA,              /* 0x13 Kalmare */
    g_matrixBatteryStatsClassA,        /* 0x14 MatrixBattery */
    g_treasureChestStatsClassA,        /* 0x15 TreasureChest */
    0,                                 /* 0x16 Bluecher */
    g_snowlbitStatsClassA,             /* 0x17 Snowlbit */
    0,                                 /* 0x18 */
    g_kuruguruStatsClassA,             /* 0x19 Kuruguru */
    0,                                 /* 0x1A Barrell */
    g_inmiiStatsClassA,                /* 0x1B Inmii */
    0,                                 /* 0x1C MegaManKitchenOutfit */
    0,                                 /* 0x1D SulphurBottomSailor */
    0,                                 /* 0x1E Glyde */
    0,                                 /* 0x1F Roll */
    g_spinningArmTrapStatsClassA,      /* 0x20 SpinningArmTrap */
    0,                                 /* 0x21 Teisel */
    g_tarbleStatsClassA,               /* 0x22 Tarble */
    0,                                 /* 0x23 Reporter */
    g_bolaStatsClassA,                 /* 0x24 Bola */
    0,                                 /* 0x25 Camerawoman */
    g_puurianStatsClassA,              /* 0x26 Puurian */
    0,                                 /* 0x27 SulphurBottomShip */
    0,                                 /* 0x28 Tron */
    g_pohStatsClassA,                  /* 0x29 Poh */
    g_mirumijeeStatsClassA,            /* 0x2A Mirumijee */
    g_galgalfummiStatsClassA,          /* 0x2B Galgalfummi */
    0,                                 /* 0x2C Birdbot */
    g_birdbotStatsClassA,              /* 0x2D Birdbot */
    0,                                 /* 0x2E LockedUpReporter */
    0,                                 /* 0x2F Yuna */
    g_flutterStatsClassA,              /* 0x30 Flutter */
    g_frongelStatsClassA,              /* 0x31 Frongel */
    g_ninoGunCrewmanStatsClassA,       /* 0x32 NinoGunCrewman */
    g_ninoDefenseGunStatsClassA,       /* 0x33 NinoDefenseGun */
    g_mammooStatsClassA,               /* 0x34 Mammoo */
    g_nakelStatsClassA,                /* 0x35 Nakel */
    g_sukarittStatsClassA,             /* 0x36 Sukaritt */
    0,                                 /* 0x37 IcefieldDropship */
    g_quailbonStatsClassA,             /* 0x38 Quailbon */
    0,                                 /* 0x39 Roll */
    g_klaymoorStatsClassA,             /* 0x3A Klaymoor */
    g_wolfonStatsClassA,               /* 0x3B Wolfon */
    0,                                 /* 0x3C Klaymoor */
    g_johnnyStatsClassA,               /* 0x3D Johnny */
    g_balfuraStatsClassA,              /* 0x3E Balfura */
    g_gatzStatsClassA,                 /* 0x3F Gatz */
    g_glydeTankStatsClassA,            /* 0x40 GlydeTank */
    g_glydeTochkaStatsClassA,          /* 0x41 GlydeTochka */
    g_ninoRuinsFishStatsClassA,        /* 0x42 NinoRuinsFish */
    g_appoAndDahStatsClassA,           /* 0x43 AppoAndDah */
    0,                                 /* 0x44 NinoCrateWorker */
    g_wojigaironStatsClassA,           /* 0x45 Wojigairon */
    0,                                 /* 0x46 */
    0,                                 /* 0x47 LoopingAnimatedModel */
    g_drillBonStatsClassA,             /* 0x48 DrillBon */
    g_zimmermanStatsClassA,            /* 0x49 Zimmerman */
    g_hangekalStatsClassA,             /* 0x4A Hangekal */
    0,                                 /* 0x4B */
    0,                                 /* 0x4C TheMaster */
    g_rimblemenjiStatsClassA,          /* 0x4D Rimblemenji */
    0,                                 /* 0x4E YunaArm */
    g_amistalStatsClassA,              /* 0x4F Amistal */
    0,                                 /* 0x50 BonBonne */
    g_hoverGustaffStatsClassA,         /* 0x51 HoverGustaff */
    0,                                 /* 0x52 CalincaRuinsBarrier */
    g_sharukurusuStatsClassA,          /* 0x53 Sharukurusu */
    0,                                 /* 0x54 GlydesAirship */
    0,                                 /* 0x55 Joe */
    g_mirocStatsClassA,                /* 0x56 Miroc */
    g_glydeMachineGunStatsClassA,      /* 0x57 GlydeMachineGun */
    0,                                 /* 0x58 PokteQuizTrio */
    0,                                 /* 0x59 GatzHumanForm */
    0,                                 /* 0x5A GeetzHumanForm */
    0,                                 /* 0x5B Guildmaster */
    0,                                 /* 0x5C Johnny */
    0,                                 /* 0x5D Sera */
    g_parabolaGunStatsClassA,          /* 0x5E ParabolaGun */
    0,                                 /* 0x5F PokteQuizTrio */
    g_rollStatsClassA,                 /* 0x60 Roll */
    0,                                 /* 0x61 Shoebafun */
    0,                                 /* 0x62 GunTurret */
    0,                                 /* 0x63 Data */
    g_koniStatsClassA,                 /* 0x64 Koni */
    0,                                 /* 0x65 WeaponDevelopmentPreview */
    0,                                 /* 0x66 */
    g_balKaccheStatsClassA,            /* 0x67 BalKacche */
    0,                                 /* 0x68 YunaBody */
    0,                                 /* 0x69 Glyde */
    0,                                 /* 0x6A LoopingAnimatedModel */
    0,                                 /* 0x6B SeraOnSulphurBottom */
    &g_balKaccheStatsClassA[4],        /* 0x6C Janfoden */
    0,                                 /* 0x6D Dropship */
    0,                                 /* 0x6E DropshipParachute */
    0,                                 /* 0x6F FloatingTreasure */
    0,                                 /* 0x70 */
    g_shuStatsClassA,                  /* 0x71 Shu */
    0,                                 /* 0x72 Teisel */
    g_blitzkriegStatsClassA,           /* 0x73 Blitzkrieg */
    0,                                 /* 0x74 DistantGatz */
    0,                                 /* 0x75 Sera */
    g_midosuStatsClassA,               /* 0x76 Midosu */
    g_norieibiStatsClassA,             /* 0x77 Norieibi */
    g_servbotMoleStatsClassA,          /* 0x78 ServbotMole */
    g_mandomantalStatsClassA,          /* 0x79 Mandomantal */
    g_gemeinschaftStatsClassA,         /* 0x7A Gemeinschaft */
    g_gemeinschaftGlydeCarStatsClassA, /* 0x7B GemeinschaftGlydeCar */
    g_ganburiStatsClassA,              /* 0x7C Ganburi */
    g_seraFirstFormStatsClassA,        /* 0x7D SeraFirstForm */
    g_snowRabbitStatsClassA,           /* 0x7E SnowRabbit */
    g_harinStatsClassA,                /* 0x7F Harin */
    0,                                 /* 0x80 ElysiumShuttle */
    0,                                 /* 0x81 */
    0,                                 /* 0x82 PokteQuizTrio */
    g_seraSecondFormStatsClassA,       /* 0x83 SeraSecondForm */
};

/* 0x800DE4D8 */
EntityStats *g_modelStatsClassA[93] = {
    0,                                   /* 0x00 ExaminableObject */
    g_stage00PropsStatsClassA,           /* 0x01 Stage00Props */
    0,                                   /* 0x02 WeatherParticles */
    0,                                   /* 0x03 RisingSmoke */
    g_miitanStatsClassA,                 /* 0x04 Miitan */
    0,                                   /* 0x05 BouncingDebris */
    g_bonneDracheStatsClassA,            /* 0x06 BonneDrache */
    0,                                   /* 0x07 */
    0,                                   /* 0x08 ItemPickup */
    0,                                   /* 0x09 */
    0,                                   /* 0x0A */
    0,                                   /* 0x0B Apple */
    g_crabMineStatsClassA,               /* 0x0C CrabMine */
    0,                                   /* 0x0D */
    0,                                   /* 0x0E */
    0,                                   /* 0x0F RisingGlow */
    0,                                   /* 0x10 */
    0,                                   /* 0x11 GroundShockwave */
    0,                                   /* 0x12 ForbiddenIslandStorm */
    g_slidingStonePillarStatsClassA,     /* 0x13 SlidingStonePillar */
    0,                                   /* 0x14 BarrellPhoto */
    0,                                   /* 0x15 StormLightning */
    0,                                   /* 0x16 OpeningCrowd */
    g_spinningPlatformStatsClassA,       /* 0x17 SpinningPlatform */
    0,                                   /* 0x18 SpinningBladeTrap */
    0,                                   /* 0x19 RuinsElevator */
    0,                                   /* 0x1A KtoxAirship */
    g_glydeDracheStatsClassA,            /* 0x1B GlydeDrache */
    g_glowWallStatsClassA,               /* 0x1C GlowWall */
    0,                                   /* 0x1D IcefieldCapsule */
    g_skovorodStatsClassA,               /* 0x1E Skovorod */
    0,                                   /* 0x1F BreakableFloor */
    0,                                   /* 0x20 DebrisChunk */
    g_muttiStatsClassA,                  /* 0x21 Mutti */
    g_glydeBombStatsClassA,              /* 0x22 GlydeBomb */
    0,                                   /* 0x23 YunaArmModel */
    g_glydeMissileStatsClassA,           /* 0x24 GlydeMissile */
    g_crateStatsClassA,                  /* 0x25 Crate */
    0,                                   /* 0x26 DamagedShipSmoke */
    0,                                   /* 0x27 EnemyRespawner */
    0,                                   /* 0x28 FlickeringBarrier */
    0,                                   /* 0x29 RisingPillar */
    0,                                   /* 0x2A RuinsBoulder */
    0,                                   /* 0x2B SmallAmistal */
    0,                                   /* 0x2C GalgalfummiTongue */
    &g_crateStatsClassA[4],              /* 0x2D NinoProtectedStructure */
    0,                                   /* 0x2E RisingSmokePuffs */
    0,                                   /* 0x2F FlyingShipDockElevator */
    0,                                   /* 0x30 RotatingIceBlades */
    0,                                   /* 0x31 DefenseAreaBarrier */
    0,                                   /* 0x32 FlameTrail */
    0,                                   /* 0x33 WorldMapCursor */
    0,                                   /* 0x34 Microphone */
    g_otomarnStatsClassA,                /* 0x35 Otomarn */
    0,                                   /* 0x36 FlutterFire */
    0,                                   /* 0x37 */
    0,                                   /* 0x38 GlydeMissileLauncher */
    0,                                   /* 0x39 RimblemenjiCore */
    0,                                   /* 0x3A RollWorkshop */
    g_stalactiteStatsClassA,             /* 0x3B Stalactite */
    0,                                   /* 0x3C WojigaironFireBreath */
    0,                                   /* 0x3D NinoRoofFloorGrate */
    0,                                   /* 0x3E FlutterFireFlames */
    0,                                   /* 0x3F */
    0,                                   /* 0x40 RuinsItemPickup */
    0,                                   /* 0x41 SulphurBottomVent */
    0,                                   /* 0x42 GlydesBaseGateKey */
    0,                                   /* 0x43 ElysiumPanels */
    0,                                   /* 0x44 SaulKadaRuinsFlameJet */
    g_juunidStatsClassA,                 /* 0x45 Juunid */
    0,                                   /* 0x46 SulphurBottomCannon */
    0,                                   /* 0x47 DistantGatz_CarriedYuna */
    0,                                   /* 0x48 UnderwaterBubbles */
    0,                                   /* 0x49 KimotomaTruck */
    0,                                   /* 0x4A KickableCan */
    g_toyDuckStatsClassA,                /* 0x4B ToyDuck */
    0,                                   /* 0x4C MothSporeCloud */
    0,                                   /* 0x4D SeraRoomChair */
    g_calincaTrainStatsClassA,           /* 0x4E CalincaTrain */
    g_ganburiLimbStatsClassA,            /* 0x4F GanburiLimb */
    g_kimotomaFounderStatueStatsClassA,  /* 0x50 KimotomaFounderStatue */
    0,                                   /* 0x51 PaperAirplane */
    0,                                   /* 0x52 GeetzWingtipTrail */
    0,                                   /* 0x53 BlitzkriegThrownGoods */
    0,                                   /* 0x54 SeraTeleportSparkles */
    0,                                   /* 0x55 SeraShotChargeGlow */
    0,                                   /* 0x56 ExtendingBeam */
    0,                                   /* 0x57 SeraDashSparks */
    0,                                   /* 0x58 DefenseAreaSlidingDoor */
    0,                                   /* 0x59 JoeFamilyPhoto */
    0,                                   /* 0x5A ElectricBall */
    0,                                   /* 0x5B ElectricBall */
    g_gemeinschaftEnergyBallStatsClassA, /* 0x5C GemeinschaftEnergyBall */
};

/* 0x800DE64C */
/* Difficulties 0-4 use license classes B, B, A, S and S. */
EntityStats **g_difficultyEntityStats[5] = {
    g_actorStatsClassB, g_actorStatsClassB, g_actorStatsClassA, g_actorStatsClassS, g_actorStatsClassS,
};

/* 0x800DE660 */
EntityStats **g_difficultyEntityVariantStats[5] = {
    g_modelStatsClassB, g_modelStatsClassB, g_modelStatsClassA, g_modelStatsClassS, g_modelStatsClassS,
};

/* 0x800DE674 */
/* Three rows of pickup counts and a chance for each drop kind. */
DropRow g_dropTables[54][3] = {
    { { { 3, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 2, 0, 0, 0, 0, 0 }, 0x80 } },
    { { { 1, 1, 1, 0, 0, 0, 0 }, 0x00 }, { { 0, 1, 0, 0, 0, 0, 0 }, 0x40 }, { { 0, 0, 1, 0, 0, 0, 0 }, 0xFF } },
    { { { 0, 0, 0, 3, 0, 0, 0 }, 0x00 }, { { 0, 0, 1, 1, 0, 0, 0 }, 0x40 }, { { 0, 0, 1, 0, 0, 0, 0 }, 0x80 } },
    { { { 0, 0, 2, 3, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 2, 0, 0, 0, 0, 0, 0 }, 0x80 } },
    { { { 0, 0, 2, 1, 1, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 2, 0, 0, 0, 0, 0 }, 0x80 } },
    { { { 0, 0, 2, 0, 2, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 1, 0 }, 0x40 }, { { 0, 0, 0, 0, 1, 0, 0 }, 0x80 } },
    { { { 0, 0, 0, 3, 0, 1, 0 }, 0x00 }, { { 0, 0, 0, 0, 1, 0, 0 }, 0x80 }, { { 0, 0, 0, 2, 0, 0, 0 }, 0xFF } },
    { { { 0, 0, 0, 2, 1, 1, 0 }, 0x00 }, { { 0, 0, 0, 0, 2, 0, 0 }, 0x40 }, { { 0, 1, 0, 0, 0, 0, 0 }, 0x80 } },
    { { { 0, 0, 0, 2, 0, 2, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 } },
    { { { 0, 0, 0, 2, 2, 0, 1 }, 0x00 }, { { 0, 0, 0, 0, 0, 1, 0 }, 0x80 }, { { 0, 0, 0, 1, 0, 0, 0 }, 0x40 } },
    { { { 0, 0, 0, 0, 0, 1, 1 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0xFF }, { { 0, 0, 0, 1, 1, 0, 0 }, 0xFF } },
    { { { 0, 0, 0, 2, 1, 1, 1 }, 0x00 }, { { 0, 0, 0, 0, 1, 0, 0 }, 0xFF }, { { 0, 0, 0, 1, 0, 0, 0 }, 0xFF } },
    { { { 0, 0, 0, 0, 0, 1, 2 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 } },
    { { { 0, 0, 0, 0, 0, 2, 2 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 } },
    { { { 0, 0, 0, 0, 0, 0, 5 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 } },
    { { { 0, 0, 0, 0, 0, 0, 8 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 } },
    { { { 2, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 1, 0, 0, 0 }, 0x80 }, { { 0, 0, 0, 1, 0, 0, 0 }, 0x40 } },
    { { { 2, 0, 1, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 } },
    { { { 1, 0, 0, 2, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 1, 0, 0 }, 0x40 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 } },
    { { { 0, 1, 1, 2, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 2, 0, 0, 0, 0, 0 }, 0x80 } },
    { { { 0, 0, 1, 3, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 1, 1, 0, 0 }, 0x80 } },
    { { { 1, 1, 1, 4, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x40 }, { { 0, 0, 1, 0, 1, 0, 0 }, 0x80 } },
    { { { 1, 0, 1, 0, 0, 1, 0 }, 0x00 }, { { 0, 0, 0, 0, 1, 0, 0 }, 0x40 }, { { 0, 0, 0, 2, 0, 0, 0 }, 0x80 } },
    { { { 0, 0, 0, 2, 0, 1, 0 }, 0x00 }, { { 0, 0, 0, 1, 0, 0, 0 }, 0x40 }, { { 0, 0, 2, 0, 0, 0, 0 }, 0xFF } },
    { { { 1, 1, 0, 0, 1, 1, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 } },
    { { { 0, 0, 0, 1, 1, 1, 0 }, 0x00 }, { { 0, 0, 0, 1, 0, 0, 0 }, 0x80 }, { { 0, 0, 1, 0, 0, 0, 0 }, 0x40 } },
    { { { 0, 0, 1, 0, 0, 0, 1 }, 0x00 }, { { 0, 0, 0, 1, 1, 0, 0 }, 0xFF }, { { 0, 0, 1, 0, 0, 0, 0 }, 0xFF } },
    { { { 0, 0, 0, 1, 1, 0, 1 }, 0x00 }, { { 0, 0, 0, 2, 0, 0, 0 }, 0xFF }, { { 0, 0, 0, 0, 0, 1, 0 }, 0xFF } },
    { { { 0, 0, 1, 2, 0, 2, 1 }, 0x00 }, { { 0, 0, 0, 0, 0, 1, 0 }, 0x80 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 } },
    { { { 0, 0, 0, 1, 0, 0, 2 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 } },
    { { { 0, 0, 0, 0, 0, 1, 3 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 } },
    { { { 0, 0, 0, 0, 1, 1, 5 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 } },
    { { { 0, 0, 1, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 2, 0, 0, 0, 0, 0, 0 }, 0x40 } },
    { { { 2, 0, 1, 1, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 } },
    { { { 1, 0, 0, 0, 0, 1, 0 }, 0x00 }, { { 1, 0, 0, 0, 0, 0, 0 }, 0x40 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 } },
    { { { 0, 0, 1, 0, 1, 1, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 2, 0, 0, 0, 0 }, 0x00 } },
    { { { 0, 0, 1, 0, 1, 1, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 1, 1, 0 }, 0x80 } },
    { { { 2, 0, 1, 1, 0, 0, 1 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 1, 0, 0, 0, 0 }, 0x40 } },
    { { { 1, 0, 1, 0, 3, 0, 1 }, 0x00 }, { { 0, 0, 0, 0, 0, 1, 0 }, 0x40 }, { { 0, 0, 0, 0, 0, 1, 0 }, 0xFF } },
    { { { 0, 0, 0, 0, 2, 1, 1 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 } },
    { { { 1, 1, 0, 0, 0, 0, 2 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 } },
    { { { 2, 0, 0, 0, 2, 0, 2 }, 0x00 }, { { 0, 0, 0, 0, 1, 0, 0 }, 0x40 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 } },
    { { { 0, 0, 1, 0, 0, 1, 2 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 1 }, 0xFF }, { { 0, 0, 0, 0, 1, 0, 0 }, 0xFF } },
    { { { 0, 0, 0, 0, 1, 1, 3 }, 0x00 }, { { 0, 0, 0, 0, 0, 1, 0 }, 0xFF }, { { 0, 0, 0, 0, 1, 0, 0 }, 0xFF } },
    { { { 0, 0, 1, 2, 0, 0, 4 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 } },
    { { { 0, 0, 0, 1, 0, 0, 5 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 } },
    { { { 0, 0, 0, 0, 0, 1, 8 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 } },
    { { { 0, 0, 0, 0, 0, 0, 10 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 } },
    { { { 0, 0, 0, 0, 0, 0, 1 }, 0x00 }, { { 0, 0, 1, 0, 1, 0, 0 }, 0x40 }, { { 0, 0, 1, 1, 0, 1, 0 }, 0xFF } },
    { { { 1, 0, 0, 0, 0, 1, 1 }, 0x00 }, { { 0, 0, 0, 0, 1, 0, 0 }, 0x80 }, { { 0, 0, 0, 0, 0, 0, 1 }, 0xFF } },
    { { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 0, 0, 1 }, 0xFF } },
    { { { 0, 0, 0, 0, 0, 0, 0 }, 0x00 }, { { 0, 0, 0, 0, 1, 0, 0 }, 0x40 }, { { 0, 0, 0, 3, 0, 0, 0 }, 0xFF } },
    { { { 0, 0, 0, 0, 0, 0, 4 }, 0x00 }, { { 0, 0, 1, 0, 1, 0, 0 }, 0x40 }, { { 0, 0, 1, 1, 0, 1, 0 }, 0xFF } },
    { { { 1, 0, 0, 0, 0, 1, 3 }, 0x00 }, { { 0, 0, 0, 0, 1, 0, 0 }, 0x80 }, { { 0, 0, 0, 0, 0, 0, 1 }, 0xFF } },
};

/* 0x800DF6D4 */
EntityStats *g_actorStatsClassB[132] = {
    g_townspersonDefaultStatsClassB,   /* 0x00 Townsperson */
    g_townspersonStatsClassB,          /* 0x01 Townsperson */
    0,                                 /* 0x02 Roll */
    g_jakkoStatsClassB,                /* 0x03 Jakko */
    g_golbeshStatsClassB,              /* 0x04 Golbesh */
    g_horokkoStatsClassB,              /* 0x05 Horokko */
    g_juraidStatsClassB,               /* 0x06 Juraid */
    g_giwanStatsClassB,                /* 0x07 Giwan */
    g_fingeriiStatsClassB,             /* 0x08 Fingerii */
    g_tronDefaultStatsClassB,          /* 0x09 Tron */
    g_pigStatsClassB,                  /* 0x0A Pig */
    g_servbotStatsClassB,              /* 0x0B Servbot */
    0,                                 /* 0x0C BonneTank */
    g_leopordoStatsClassB,             /* 0x0D Leopordo */
    g_unusedActorStatsClassB,          /* 0x0E */
    g_machineGunCannonStatsClassB,     /* 0x0F MachineGunCannon */
    g_engurbotStatsClassB,             /* 0x10 Engurbot */
    g_jagdKrabbeStatsClassB,           /* 0x11 JagdKrabbe */
    g_recoillessBatteryStatsClassB,    /* 0x12 RecoillessBattery */
    g_kalmareStatsClassB,              /* 0x13 Kalmare */
    g_matrixBatteryStatsClassB,        /* 0x14 MatrixBattery */
    g_treasureChestStatsClassB,        /* 0x15 TreasureChest */
    0,                                 /* 0x16 Bluecher */
    g_snowlbitStatsClassB,             /* 0x17 Snowlbit */
    0,                                 /* 0x18 */
    g_kuruguruStatsClassB,             /* 0x19 Kuruguru */
    0,                                 /* 0x1A Barrell */
    g_inmiiStatsClassB,                /* 0x1B Inmii */
    0,                                 /* 0x1C MegaManKitchenOutfit */
    0,                                 /* 0x1D SulphurBottomSailor */
    0,                                 /* 0x1E Glyde */
    0,                                 /* 0x1F Roll */
    g_spinningArmTrapStatsClassB,      /* 0x20 SpinningArmTrap */
    0,                                 /* 0x21 Teisel */
    g_tarbleStatsClassB,               /* 0x22 Tarble */
    0,                                 /* 0x23 Reporter */
    g_bolaStatsClassB,                 /* 0x24 Bola */
    0,                                 /* 0x25 Camerawoman */
    g_puurianStatsClassB,              /* 0x26 Puurian */
    0,                                 /* 0x27 SulphurBottomShip */
    0,                                 /* 0x28 Tron */
    g_pohStatsClassB,                  /* 0x29 Poh */
    g_mirumijeeStatsClassB,            /* 0x2A Mirumijee */
    g_galgalfummiStatsClassB,          /* 0x2B Galgalfummi */
    0,                                 /* 0x2C Birdbot */
    g_birdbotStatsClassB,              /* 0x2D Birdbot */
    0,                                 /* 0x2E LockedUpReporter */
    0,                                 /* 0x2F Yuna */
    g_flutterStatsClassB,              /* 0x30 Flutter */
    g_frongelStatsClassB,              /* 0x31 Frongel */
    g_ninoGunCrewmanStatsClassB,       /* 0x32 NinoGunCrewman */
    g_ninoDefenseGunStatsClassB,       /* 0x33 NinoDefenseGun */
    g_mammooStatsClassB,               /* 0x34 Mammoo */
    g_nakelStatsClassB,                /* 0x35 Nakel */
    g_sukarittStatsClassB,             /* 0x36 Sukaritt */
    0,                                 /* 0x37 IcefieldDropship */
    g_quailbonStatsClassB,             /* 0x38 Quailbon */
    0,                                 /* 0x39 Roll */
    g_klaymoorStatsClassB,             /* 0x3A Klaymoor */
    g_wolfonStatsClassB,               /* 0x3B Wolfon */
    0,                                 /* 0x3C Klaymoor */
    g_johnnyStatsClassB,               /* 0x3D Johnny */
    g_balfuraStatsClassB,              /* 0x3E Balfura */
    g_gatzStatsClassB,                 /* 0x3F Gatz */
    g_glydeTankStatsClassB,            /* 0x40 GlydeTank */
    g_glydeTochkaStatsClassB,          /* 0x41 GlydeTochka */
    g_ninoRuinsFishStatsClassB,        /* 0x42 NinoRuinsFish */
    g_appoAndDahStatsClassB,           /* 0x43 AppoAndDah */
    0,                                 /* 0x44 NinoCrateWorker */
    g_wojigaironStatsClassB,           /* 0x45 Wojigairon */
    0,                                 /* 0x46 */
    0,                                 /* 0x47 LoopingAnimatedModel */
    g_drillBonStatsClassB,             /* 0x48 DrillBon */
    g_zimmermanStatsClassB,            /* 0x49 Zimmerman */
    g_hangekalStatsClassB,             /* 0x4A Hangekal */
    0,                                 /* 0x4B */
    0,                                 /* 0x4C TheMaster */
    g_rimblemenjiStatsClassB,          /* 0x4D Rimblemenji */
    0,                                 /* 0x4E YunaArm */
    g_amistalStatsClassB,              /* 0x4F Amistal */
    0,                                 /* 0x50 BonBonne */
    g_hoverGustaffStatsClassB,         /* 0x51 HoverGustaff */
    0,                                 /* 0x52 CalincaRuinsBarrier */
    g_sharukurusuStatsClassB,          /* 0x53 Sharukurusu */
    0,                                 /* 0x54 GlydesAirship */
    0,                                 /* 0x55 Joe */
    g_mirocStatsClassB,                /* 0x56 Miroc */
    g_glydeMachineGunStatsClassB,      /* 0x57 GlydeMachineGun */
    0,                                 /* 0x58 PokteQuizTrio */
    0,                                 /* 0x59 GatzHumanForm */
    0,                                 /* 0x5A GeetzHumanForm */
    0,                                 /* 0x5B Guildmaster */
    0,                                 /* 0x5C Johnny */
    0,                                 /* 0x5D Sera */
    g_parabolaGunStatsClassB,          /* 0x5E ParabolaGun */
    0,                                 /* 0x5F PokteQuizTrio */
    g_rollStatsClassB,                 /* 0x60 Roll */
    0,                                 /* 0x61 Shoebafun */
    0,                                 /* 0x62 GunTurret */
    0,                                 /* 0x63 Data */
    g_koniStatsClassB,                 /* 0x64 Koni */
    0,                                 /* 0x65 WeaponDevelopmentPreview */
    0,                                 /* 0x66 */
    g_balKaccheStatsClassB,            /* 0x67 BalKacche */
    0,                                 /* 0x68 YunaBody */
    0,                                 /* 0x69 Glyde */
    0,                                 /* 0x6A LoopingAnimatedModel */
    0,                                 /* 0x6B SeraOnSulphurBottom */
    &g_balKaccheStatsClassB[4],        /* 0x6C Janfoden */
    0,                                 /* 0x6D Dropship */
    0,                                 /* 0x6E DropshipParachute */
    0,                                 /* 0x6F FloatingTreasure */
    0,                                 /* 0x70 */
    g_shuStatsClassB,                  /* 0x71 Shu */
    0,                                 /* 0x72 Teisel */
    g_blitzkriegStatsClassB,           /* 0x73 Blitzkrieg */
    0,                                 /* 0x74 DistantGatz */
    0,                                 /* 0x75 Sera */
    g_midosuStatsClassB,               /* 0x76 Midosu */
    g_norieibiStatsClassB,             /* 0x77 Norieibi */
    g_servbotMoleStatsClassB,          /* 0x78 ServbotMole */
    g_mandomantalStatsClassB,          /* 0x79 Mandomantal */
    g_gemeinschaftStatsClassB,         /* 0x7A Gemeinschaft */
    g_gemeinschaftGlydeCarStatsClassB, /* 0x7B GemeinschaftGlydeCar */
    g_ganburiStatsClassB,              /* 0x7C Ganburi */
    g_seraFirstFormStatsClassB,        /* 0x7D SeraFirstForm */
    g_snowRabbitStatsClassB,           /* 0x7E SnowRabbit */
    g_harinStatsClassB,                /* 0x7F Harin */
    0,                                 /* 0x80 ElysiumShuttle */
    0,                                 /* 0x81 */
    0,                                 /* 0x82 PokteQuizTrio */
    g_seraSecondFormStatsClassB,       /* 0x83 SeraSecondForm */
};

/* 0x800DF8E4 */
EntityStats *g_modelStatsClassB[93] = {
    0,                                   /* 0x00 ExaminableObject */
    g_stage00PropsStatsClassB,           /* 0x01 Stage00Props */
    0,                                   /* 0x02 WeatherParticles */
    0,                                   /* 0x03 RisingSmoke */
    g_miitanStatsClassB,                 /* 0x04 Miitan */
    0,                                   /* 0x05 BouncingDebris */
    g_bonneDracheStatsClassB,            /* 0x06 BonneDrache */
    0,                                   /* 0x07 */
    0,                                   /* 0x08 ItemPickup */
    0,                                   /* 0x09 */
    0,                                   /* 0x0A */
    0,                                   /* 0x0B Apple */
    g_crabMineStatsClassB,               /* 0x0C CrabMine */
    0,                                   /* 0x0D */
    0,                                   /* 0x0E */
    0,                                   /* 0x0F RisingGlow */
    0,                                   /* 0x10 */
    0,                                   /* 0x11 GroundShockwave */
    0,                                   /* 0x12 ForbiddenIslandStorm */
    g_slidingStonePillarStatsClassB,     /* 0x13 SlidingStonePillar */
    0,                                   /* 0x14 BarrellPhoto */
    0,                                   /* 0x15 StormLightning */
    0,                                   /* 0x16 OpeningCrowd */
    g_spinningPlatformStatsClassB,       /* 0x17 SpinningPlatform */
    0,                                   /* 0x18 SpinningBladeTrap */
    0,                                   /* 0x19 RuinsElevator */
    0,                                   /* 0x1A KtoxAirship */
    g_glydeDracheStatsClassB,            /* 0x1B GlydeDrache */
    g_glowWallStatsClassB,               /* 0x1C GlowWall */
    0,                                   /* 0x1D IcefieldCapsule */
    g_skovorodStatsClassB,               /* 0x1E Skovorod */
    0,                                   /* 0x1F BreakableFloor */
    0,                                   /* 0x20 DebrisChunk */
    g_muttiStatsClassB,                  /* 0x21 Mutti */
    g_glydeBombStatsClassB,              /* 0x22 GlydeBomb */
    0,                                   /* 0x23 YunaArmModel */
    g_glydeMissileStatsClassB,           /* 0x24 GlydeMissile */
    g_crateStatsClassB,                  /* 0x25 Crate */
    0,                                   /* 0x26 DamagedShipSmoke */
    0,                                   /* 0x27 EnemyRespawner */
    0,                                   /* 0x28 FlickeringBarrier */
    0,                                   /* 0x29 RisingPillar */
    0,                                   /* 0x2A RuinsBoulder */
    0,                                   /* 0x2B SmallAmistal */
    0,                                   /* 0x2C GalgalfummiTongue */
    &g_crateStatsClassB[4],              /* 0x2D NinoProtectedStructure */
    0,                                   /* 0x2E RisingSmokePuffs */
    0,                                   /* 0x2F FlyingShipDockElevator */
    0,                                   /* 0x30 RotatingIceBlades */
    0,                                   /* 0x31 DefenseAreaBarrier */
    0,                                   /* 0x32 FlameTrail */
    0,                                   /* 0x33 WorldMapCursor */
    0,                                   /* 0x34 Microphone */
    g_otomarnStatsClassB,                /* 0x35 Otomarn */
    0,                                   /* 0x36 FlutterFire */
    0,                                   /* 0x37 */
    0,                                   /* 0x38 GlydeMissileLauncher */
    0,                                   /* 0x39 RimblemenjiCore */
    0,                                   /* 0x3A RollWorkshop */
    g_stalactiteStatsClassB,             /* 0x3B Stalactite */
    0,                                   /* 0x3C WojigaironFireBreath */
    0,                                   /* 0x3D NinoRoofFloorGrate */
    0,                                   /* 0x3E FlutterFireFlames */
    0,                                   /* 0x3F */
    0,                                   /* 0x40 RuinsItemPickup */
    0,                                   /* 0x41 SulphurBottomVent */
    0,                                   /* 0x42 GlydesBaseGateKey */
    0,                                   /* 0x43 ElysiumPanels */
    0,                                   /* 0x44 SaulKadaRuinsFlameJet */
    g_juunidStatsClassB,                 /* 0x45 Juunid */
    0,                                   /* 0x46 SulphurBottomCannon */
    0,                                   /* 0x47 DistantGatz_CarriedYuna */
    0,                                   /* 0x48 UnderwaterBubbles */
    0,                                   /* 0x49 KimotomaTruck */
    0,                                   /* 0x4A KickableCan */
    g_toyDuckStatsClassB,                /* 0x4B ToyDuck */
    0,                                   /* 0x4C MothSporeCloud */
    0,                                   /* 0x4D SeraRoomChair */
    g_calincaTrainStatsClassB,           /* 0x4E CalincaTrain */
    g_ganburiLimbStatsClassB,            /* 0x4F GanburiLimb */
    g_kimotomaFounderStatueStatsClassB,  /* 0x50 KimotomaFounderStatue */
    0,                                   /* 0x51 PaperAirplane */
    0,                                   /* 0x52 GeetzWingtipTrail */
    0,                                   /* 0x53 BlitzkriegThrownGoods */
    0,                                   /* 0x54 SeraTeleportSparkles */
    0,                                   /* 0x55 SeraShotChargeGlow */
    0,                                   /* 0x56 ExtendingBeam */
    0,                                   /* 0x57 SeraDashSparks */
    0,                                   /* 0x58 DefenseAreaSlidingDoor */
    0,                                   /* 0x59 JoeFamilyPhoto */
    0,                                   /* 0x5A ElectricBall */
    0,                                   /* 0x5B ElectricBall */
    g_gemeinschaftEnergyBallStatsClassB, /* 0x5C GemeinschaftEnergyBall */
};

/* 0x800E05A8 */
EntityStats *g_actorStatsClassS[132] = {
    g_townspersonDefaultStatsClassS,   /* 0x00 Townsperson */
    g_townspersonStatsClassS,          /* 0x01 Townsperson */
    0,                                 /* 0x02 Roll */
    g_jakkoStatsClassS,                /* 0x03 Jakko */
    g_golbeshStatsClassS,              /* 0x04 Golbesh */
    g_horokkoStatsClassS,              /* 0x05 Horokko */
    g_juraidStatsClassS,               /* 0x06 Juraid */
    g_giwanStatsClassS,                /* 0x07 Giwan */
    g_fingeriiStatsClassS,             /* 0x08 Fingerii */
    g_tronDefaultStatsClassS,          /* 0x09 Tron */
    g_pigStatsClassS,                  /* 0x0A Pig */
    g_servbotStatsClassS,              /* 0x0B Servbot */
    0,                                 /* 0x0C BonneTank */
    g_leopordoStatsClassS,             /* 0x0D Leopordo */
    g_unusedActorStatsClassS,          /* 0x0E */
    g_machineGunCannonStatsClassS,     /* 0x0F MachineGunCannon */
    g_engurbotStatsClassS,             /* 0x10 Engurbot */
    g_jagdKrabbeStatsClassS,           /* 0x11 JagdKrabbe */
    g_recoillessBatteryStatsClassS,    /* 0x12 RecoillessBattery */
    g_kalmareStatsClassS,              /* 0x13 Kalmare */
    g_matrixBatteryStatsClassS,        /* 0x14 MatrixBattery */
    g_treasureChestStatsClassS,        /* 0x15 TreasureChest */
    0,                                 /* 0x16 Bluecher */
    g_snowlbitStatsClassS,             /* 0x17 Snowlbit */
    0,                                 /* 0x18 */
    g_kuruguruStatsClassS,             /* 0x19 Kuruguru */
    0,                                 /* 0x1A Barrell */
    g_inmiiStatsClassS,                /* 0x1B Inmii */
    0,                                 /* 0x1C MegaManKitchenOutfit */
    0,                                 /* 0x1D SulphurBottomSailor */
    0,                                 /* 0x1E Glyde */
    0,                                 /* 0x1F Roll */
    g_spinningArmTrapStatsClassS,      /* 0x20 SpinningArmTrap */
    0,                                 /* 0x21 Teisel */
    g_tarbleStatsClassS,               /* 0x22 Tarble */
    0,                                 /* 0x23 Reporter */
    g_bolaStatsClassS,                 /* 0x24 Bola */
    0,                                 /* 0x25 Camerawoman */
    g_puurianStatsClassS,              /* 0x26 Puurian */
    0,                                 /* 0x27 SulphurBottomShip */
    0,                                 /* 0x28 Tron */
    g_pohStatsClassS,                  /* 0x29 Poh */
    g_mirumijeeStatsClassS,            /* 0x2A Mirumijee */
    g_galgalfummiStatsClassS,          /* 0x2B Galgalfummi */
    0,                                 /* 0x2C Birdbot */
    g_birdbotStatsClassS,              /* 0x2D Birdbot */
    0,                                 /* 0x2E LockedUpReporter */
    0,                                 /* 0x2F Yuna */
    g_flutterStatsClassS,              /* 0x30 Flutter */
    g_frongelStatsClassS,              /* 0x31 Frongel */
    g_ninoGunCrewmanStatsClassS,       /* 0x32 NinoGunCrewman */
    g_ninoDefenseGunStatsClassS,       /* 0x33 NinoDefenseGun */
    g_mammooStatsClassS,               /* 0x34 Mammoo */
    g_nakelStatsClassS,                /* 0x35 Nakel */
    g_sukarittStatsClassS,             /* 0x36 Sukaritt */
    0,                                 /* 0x37 IcefieldDropship */
    g_quailbonStatsClassS,             /* 0x38 Quailbon */
    0,                                 /* 0x39 Roll */
    g_klaymoorStatsClassS,             /* 0x3A Klaymoor */
    g_wolfonStatsClassS,               /* 0x3B Wolfon */
    0,                                 /* 0x3C Klaymoor */
    g_johnnyStatsClassS,               /* 0x3D Johnny */
    g_balfuraStatsClassS,              /* 0x3E Balfura */
    g_gatzStatsClassS,                 /* 0x3F Gatz */
    g_glydeTankStatsClassS,            /* 0x40 GlydeTank */
    g_glydeTochkaStatsClassS,          /* 0x41 GlydeTochka */
    g_ninoRuinsFishStatsClassS,        /* 0x42 NinoRuinsFish */
    g_appoAndDahStatsClassS,           /* 0x43 AppoAndDah */
    0,                                 /* 0x44 NinoCrateWorker */
    g_wojigaironStatsClassS,           /* 0x45 Wojigairon */
    0,                                 /* 0x46 */
    0,                                 /* 0x47 LoopingAnimatedModel */
    g_drillBonStatsClassS,             /* 0x48 DrillBon */
    g_zimmermanStatsClassS,            /* 0x49 Zimmerman */
    g_hangekalStatsClassS,             /* 0x4A Hangekal */
    0,                                 /* 0x4B */
    0,                                 /* 0x4C TheMaster */
    g_rimblemenjiStatsClassS,          /* 0x4D Rimblemenji */
    0,                                 /* 0x4E YunaArm */
    g_amistalStatsClassS,              /* 0x4F Amistal */
    0,                                 /* 0x50 BonBonne */
    g_hoverGustaffStatsClassS,         /* 0x51 HoverGustaff */
    0,                                 /* 0x52 CalincaRuinsBarrier */
    g_sharukurusuStatsClassS,          /* 0x53 Sharukurusu */
    0,                                 /* 0x54 GlydesAirship */
    0,                                 /* 0x55 Joe */
    g_mirocStatsClassS,                /* 0x56 Miroc */
    g_glydeMachineGunStatsClassS,      /* 0x57 GlydeMachineGun */
    0,                                 /* 0x58 PokteQuizTrio */
    0,                                 /* 0x59 GatzHumanForm */
    0,                                 /* 0x5A GeetzHumanForm */
    0,                                 /* 0x5B Guildmaster */
    0,                                 /* 0x5C Johnny */
    0,                                 /* 0x5D Sera */
    g_parabolaGunStatsClassS,          /* 0x5E ParabolaGun */
    0,                                 /* 0x5F PokteQuizTrio */
    g_rollStatsClassS,                 /* 0x60 Roll */
    0,                                 /* 0x61 Shoebafun */
    0,                                 /* 0x62 GunTurret */
    0,                                 /* 0x63 Data */
    g_koniStatsClassS,                 /* 0x64 Koni */
    0,                                 /* 0x65 WeaponDevelopmentPreview */
    0,                                 /* 0x66 */
    g_balKaccheStatsClassS,            /* 0x67 BalKacche */
    0,                                 /* 0x68 YunaBody */
    0,                                 /* 0x69 Glyde */
    0,                                 /* 0x6A LoopingAnimatedModel */
    0,                                 /* 0x6B SeraOnSulphurBottom */
    &g_balKaccheStatsClassS[4],        /* 0x6C Janfoden */
    0,                                 /* 0x6D Dropship */
    0,                                 /* 0x6E DropshipParachute */
    0,                                 /* 0x6F FloatingTreasure */
    0,                                 /* 0x70 */
    g_shuStatsClassS,                  /* 0x71 Shu */
    0,                                 /* 0x72 Teisel */
    g_blitzkriegStatsClassS,           /* 0x73 Blitzkrieg */
    0,                                 /* 0x74 DistantGatz */
    0,                                 /* 0x75 Sera */
    g_midosuStatsClassS,               /* 0x76 Midosu */
    g_norieibiStatsClassS,             /* 0x77 Norieibi */
    g_servbotMoleStatsClassS,          /* 0x78 ServbotMole */
    g_mandomantalStatsClassS,          /* 0x79 Mandomantal */
    g_gemeinschaftStatsClassS,         /* 0x7A Gemeinschaft */
    g_gemeinschaftGlydeCarStatsClassS, /* 0x7B GemeinschaftGlydeCar */
    g_ganburiStatsClassS,              /* 0x7C Ganburi */
    g_seraFirstFormStatsClassS,        /* 0x7D SeraFirstForm */
    g_snowRabbitStatsClassS,           /* 0x7E SnowRabbit */
    g_harinStatsClassS,                /* 0x7F Harin */
    0,                                 /* 0x80 ElysiumShuttle */
    0,                                 /* 0x81 */
    0,                                 /* 0x82 PokteQuizTrio */
    g_seraSecondFormStatsClassS,       /* 0x83 SeraSecondForm */
};

/* 0x800E07B8 */
EntityStats *g_modelStatsClassS[93] = {
    0,                                   /* 0x00 ExaminableObject */
    g_stage00PropsStatsClassS,           /* 0x01 Stage00Props */
    0,                                   /* 0x02 WeatherParticles */
    0,                                   /* 0x03 RisingSmoke */
    g_miitanStatsClassS,                 /* 0x04 Miitan */
    0,                                   /* 0x05 BouncingDebris */
    g_bonneDracheStatsClassS,            /* 0x06 BonneDrache */
    0,                                   /* 0x07 */
    0,                                   /* 0x08 ItemPickup */
    0,                                   /* 0x09 */
    0,                                   /* 0x0A */
    0,                                   /* 0x0B Apple */
    g_crabMineStatsClassS,               /* 0x0C CrabMine */
    0,                                   /* 0x0D */
    0,                                   /* 0x0E */
    0,                                   /* 0x0F RisingGlow */
    0,                                   /* 0x10 */
    0,                                   /* 0x11 GroundShockwave */
    0,                                   /* 0x12 ForbiddenIslandStorm */
    g_slidingStonePillarStatsClassS,     /* 0x13 SlidingStonePillar */
    0,                                   /* 0x14 BarrellPhoto */
    0,                                   /* 0x15 StormLightning */
    0,                                   /* 0x16 OpeningCrowd */
    g_spinningPlatformStatsClassS,       /* 0x17 SpinningPlatform */
    0,                                   /* 0x18 SpinningBladeTrap */
    0,                                   /* 0x19 RuinsElevator */
    0,                                   /* 0x1A KtoxAirship */
    g_glydeDracheStatsClassS,            /* 0x1B GlydeDrache */
    g_glowWallStatsClassS,               /* 0x1C GlowWall */
    0,                                   /* 0x1D IcefieldCapsule */
    g_skovorodStatsClassS,               /* 0x1E Skovorod */
    0,                                   /* 0x1F BreakableFloor */
    0,                                   /* 0x20 DebrisChunk */
    g_muttiStatsClassS,                  /* 0x21 Mutti */
    g_glydeBombStatsClassS,              /* 0x22 GlydeBomb */
    0,                                   /* 0x23 YunaArmModel */
    g_glydeMissileStatsClassS,           /* 0x24 GlydeMissile */
    g_crateStatsClassS,                  /* 0x25 Crate */
    0,                                   /* 0x26 DamagedShipSmoke */
    0,                                   /* 0x27 EnemyRespawner */
    0,                                   /* 0x28 FlickeringBarrier */
    0,                                   /* 0x29 RisingPillar */
    0,                                   /* 0x2A RuinsBoulder */
    0,                                   /* 0x2B SmallAmistal */
    0,                                   /* 0x2C GalgalfummiTongue */
    &g_crateStatsClassS[4],              /* 0x2D NinoProtectedStructure */
    0,                                   /* 0x2E RisingSmokePuffs */
    0,                                   /* 0x2F FlyingShipDockElevator */
    0,                                   /* 0x30 RotatingIceBlades */
    0,                                   /* 0x31 DefenseAreaBarrier */
    0,                                   /* 0x32 FlameTrail */
    0,                                   /* 0x33 WorldMapCursor */
    0,                                   /* 0x34 Microphone */
    g_otomarnStatsClassS,                /* 0x35 Otomarn */
    0,                                   /* 0x36 FlutterFire */
    0,                                   /* 0x37 */
    0,                                   /* 0x38 GlydeMissileLauncher */
    0,                                   /* 0x39 RimblemenjiCore */
    0,                                   /* 0x3A RollWorkshop */
    g_stalactiteStatsClassS,             /* 0x3B Stalactite */
    0,                                   /* 0x3C WojigaironFireBreath */
    0,                                   /* 0x3D NinoRoofFloorGrate */
    0,                                   /* 0x3E FlutterFireFlames */
    0,                                   /* 0x3F */
    0,                                   /* 0x40 RuinsItemPickup */
    0,                                   /* 0x41 SulphurBottomVent */
    0,                                   /* 0x42 GlydesBaseGateKey */
    0,                                   /* 0x43 ElysiumPanels */
    0,                                   /* 0x44 SaulKadaRuinsFlameJet */
    g_juunidStatsClassS,                 /* 0x45 Juunid */
    0,                                   /* 0x46 SulphurBottomCannon */
    0,                                   /* 0x47 DistantGatz_CarriedYuna */
    0,                                   /* 0x48 UnderwaterBubbles */
    0,                                   /* 0x49 KimotomaTruck */
    0,                                   /* 0x4A KickableCan */
    g_toyDuckStatsClassS,                /* 0x4B ToyDuck */
    0,                                   /* 0x4C MothSporeCloud */
    0,                                   /* 0x4D SeraRoomChair */
    g_calincaTrainStatsClassS,           /* 0x4E CalincaTrain */
    g_ganburiLimbStatsClassS,            /* 0x4F GanburiLimb */
    g_kimotomaFounderStatueStatsClassS,  /* 0x50 KimotomaFounderStatue */
    0,                                   /* 0x51 PaperAirplane */
    0,                                   /* 0x52 GeetzWingtipTrail */
    0,                                   /* 0x53 BlitzkriegThrownGoods */
    0,                                   /* 0x54 SeraTeleportSparkles */
    0,                                   /* 0x55 SeraShotChargeGlow */
    0,                                   /* 0x56 ExtendingBeam */
    0,                                   /* 0x57 SeraDashSparks */
    0,                                   /* 0x58 DefenseAreaSlidingDoor */
    0,                                   /* 0x59 JoeFamilyPhoto */
    0,                                   /* 0x5A ElectricBall */
    0,                                   /* 0x5B ElectricBall */
    g_gemeinschaftEnergyBallStatsClassS, /* 0x5C GemeinschaftEnergyBall */
};

/* 0x800E092C (US 0x800E0B94) */
/* Padding so the next variable starts on an 8-byte boundary; it holds leftover memory. */
#if MML2_REGION_JP
uint32_t g_modelStatsClassSPadding = 0x02602021;
#else
uint32_t g_modelStatsClassSPadding = 0x0090FFFF;
#endif

/* 0x800DD778 */
EntityStats g_townspersonDefaultStatsClassA[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DD788 */
EntityStats g_townspersonStatsClassA[1] = {
    { 32, 1, 32, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DD798 */
EntityStats g_jakkoStatsClassA[9] = {
    { 24, 8, 4, 0, 0, 2, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 24, 13, 0, 0, 0, 2, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 24, 5, 0, 0, 5, 2, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 32, 10, 8, 0, 0, 3, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 32, 10, 0, 0, 0, 3, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 32, 10, 0, 0, 6, 3, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 55, 16, 8, 0, 0, 5, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 55, 16, 0, 0, 0, 5, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 64, 10, 0, 0, 6, 5, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DD828 */
EntityStats g_golbeshStatsClassA[5] = {
    { 100, 5, 10, 0, 0, 48, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 100, 6, 16, 0, 0, 48, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 100, 7, 17, 0, 0, 48, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 100, 6, 16, 0, 0, 48, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 110, 7, 18, 0, 0, 51, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DD878 */
EntityStats g_horokkoStatsClassA[6] = {
    { 20, 4, 7, 0, 1, 1, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 28, 5, 8, 0, 1, 2, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 30, 5, 8, 0, 1, 4, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 55, 9, 10, 0, 1, 6, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 63, 7, 12, 0, 1, 9, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 70, 9, 13, 0, 1, 10, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DD8D8 */
EntityStats g_juraidStatsClassA[2] = {
    { 255, 24, 30, 0, 0, 12, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 255, 26, 30, 0, 0, 13, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DD8F8 */
EntityStats g_giwanStatsClassA[3] = {
    { 35, 8, 18, 0, 0, 11, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 40, 9, 20, 0, 0, 12, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 64, 7, 16, 0, 0, 1, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DD928 */
EntityStats g_fingeriiStatsClassA[6] = {
    { 40, 4, 9, 5, 0, 4, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 40, 8, 12, 5, 0, 6, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 180, 9, 16, 6, 0, 10, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 186, 10, 20, 10, 0, 11, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 195, 15, 22, 12, 0, 12, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 40, 8, 15, 5, 0, 9, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DD988 */
EntityStats g_tronDefaultStatsClassA[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DD998 */
EntityStats g_pigStatsClassA[1] = {
    { 255, 0, 0, 0, 0, 0, 0, 0, 16, { 32 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DD9A8 */
EntityStats g_servbotStatsClassA[3] = {
    { 16, 0, 0, 0, 0, 0, 0, 0, 16, { 16 }, 0, 0, { 0, 0, 0, 0 } },
    { 60, 8, 16, 30, 7, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 70, 15, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DD9D8 */
EntityStats g_leopordoStatsClassA[5] = {
    { 16, 8, 12, 5, 0, 7, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 16, 8, 12, 5, 0, 7, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 16, 8, 12, 5, 0, 7, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 16, 8, 12, 5, 0, 7, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 50, 8, 10, 8, 0, 13, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDA28 */
EntityStats g_unusedActorStatsClassA[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDA38 */
EntityStats g_machineGunCannonStatsClassA[1] = {
    { 180, 5, 6, 0, 0, 6, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDA48 */
EntityStats g_engurbotStatsClassA[2] = {
    { 128, 10, 0, 0, 0, 49, 0, 0, 9, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 148, 10, 0, 0, 0, 52, 0, 0, 9, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDA68 */
EntityStats g_jagdKrabbeStatsClassA[1] = {
    { 80, 6, 7, 10, 0, 0, 0, 0, 9, { 9 }, 4, 30, { 0, 0, 0, 0 } },
};

/* 0x800DDA78 */
EntityStats g_recoillessBatteryStatsClassA[1] = {
    { 128, 5, 8, 0, 0, 6, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDA88 */
EntityStats g_kalmareStatsClassA[1] = {
    { 64, 10, 0, 0, 0, 5, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDA98 */
EntityStats g_matrixBatteryStatsClassA[1] = {
    { 128, 0, 32, 0, 0, 13, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDAA8 */
EntityStats g_treasureChestStatsClassA[5] = {
    { 50, 0, 15, 8, 5, 6, 0, 0, 110, { 50 }, 90, 0, { 0, 0, 0, 0 } },
    { 70, 8, 15, 8, 5, 7, 0, 0, 110, { 50 }, 90, 0, { 0, 0, 0, 0 } },
    { 85, 0, 15, 8, 5, 8, 0, 0, 110, { 50 }, 90, 0, { 0, 0, 0, 0 } },
    { 125, 0, 15, 8, 5, 9, 0, 0, 110, { 50 }, 90, 0, { 0, 0, 0, 0 } },
    { 160, 0, 15, 8, 5, 10, 0, 0, 110, { 50 }, 90, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDAF8 */
EntityStats g_snowlbitStatsClassA[2] = {
    { 31, 4, 14, 0, 5, 3, 0, 0, 16, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 80, 6, 18, 0, 5, 7, 0, 0, 16, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDB18 */
EntityStats g_kuruguruStatsClassA[2] = {
    { 60, 15, 17, 0, 0, 7, 0, 0, 68, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 72, 18, 17, 0, 0, 8, 0, 0, 68, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDB38 */
EntityStats g_inmiiStatsClassA[1] = {
    { 50, 10, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDB48 */
EntityStats g_spinningArmTrapStatsClassA[1] = {
    { 128, 19, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDB58 */
EntityStats g_tarbleStatsClassA[1] = {
    { 40, 15, 13, 4, 6, 2, 0, 0, 68, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDB68 */
EntityStats g_bolaStatsClassA[2] = {
    { 70, 10, 15, 10, 7, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 70, 10, 15, 10, 7, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDB88 */
EntityStats g_puurianStatsClassA[1] = {
    { 128, 15, 0, 0, 0, 10, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDB98 */
EntityStats g_pohStatsClassA[2] = {
    { 230, 4, 15, 0, 0, 7, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 250, 4, 16, 0, 0, 10, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDBB8 */
EntityStats g_mirumijeeStatsClassA[2] = {
    { 18, 4, 10, 5, 0, 0, 0, 0, 30, { 30 }, 50, 0, { 0, 0, 0, 0 } },
    { 36, 6, 10, 5, 0, 1, 0, 0, 30, { 30 }, 50, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDBD8 */
EntityStats g_galgalfummiStatsClassA[2] = {
    { 30, 13, 8, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 50, 25, 15, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDBF8 */
EntityStats g_birdbotStatsClassA[4] = {
    { 16, 0, 0, 0, 0, 0, 0, 0, 1, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 40, 4, 20, 8, 1, 0, 0, 0, 64, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 40, 20, 0, 0, 0, 0, 0, 0, 40, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 40, 20, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDC38 */
EntityStats g_flutterStatsClassA[1] = {
    { 130, 0, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDC48 */
EntityStats g_frongelStatsClassA[1] = {
    { 56, 8, 15, 4, 2, 5, 0, 0, 68, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDC58 */
EntityStats g_ninoGunCrewmanStatsClassA[1] = {
    { 128, 65, 0, 0, 0, 0, 0, 0, 2, { 32 }, 128, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDC68 */
EntityStats g_ninoDefenseGunStatsClassA[1] = {
    { 128, 2, 0, 0, 0, 0, 0, 0, 32, { 128 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDC78 */
EntityStats g_mammooStatsClassA[8] = {
    { 180, 7, 15, 0, 0, 6, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 180, 4, 17, 0, 0, 6, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 128, 4, 13, 23, 0, 8, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 128, 4, 16, 32, 0, 3, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 250, 25, 0, 0, 0, 10, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 160, 8, 20, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 190, 20, 0, 0, 0, 9, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 200, 7, 20, 0, 0, 10, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDCF8 */
EntityStats g_nakelStatsClassA[1] = {
    { 170, 15, 8, 0, 0, 8, 0, 0, 48, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDD08 */
EntityStats g_sukarittStatsClassA[1] = {
    { 128, 13, 0, 10, 7, 13, 0, 0, 70, { 70 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDD18 */
EntityStats g_quailbonStatsClassA[1] = {
    { 200, 17, 5, 0, 3, 8, 0, 0, 150, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDD28 */
EntityStats g_klaymoorStatsClassA[2] = {
    { 210, 15, 0, 0, 7, 0, 0, 0, 100, { 0 }, 0, 0, { 8, 5, 40, 0 } },
    { 210, 15, 0, 0, 7, 0, 0, 0, 100, { 0 }, 0, 0, { 8, 10, 18, 35 } },
};

/* 0x800DDD48 */
EntityStats g_wolfonStatsClassA[2] = {
    { 128, 10, 0, 0, 7, 8, 0, 0, 32, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 84, 8, 0, 0, 7, 5, 0, 0, 16, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDD68 */
EntityStats g_johnnyStatsClassA[1] = {
    { 128, 65, 63, 0, 0, 0, 0, 0, 2, { 32 }, 128, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDD78 */
EntityStats g_balfuraStatsClassA[1] = {
    { 34, 0, 0, 0, 0, 51, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDD88 */
EntityStats g_gatzStatsClassA[1] = {
    { 40, 18, 10, 18, 0, 0, 0, 0, 30, { 16 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDD98 */
EntityStats g_glydeTankStatsClassA[1] = {
    { 40, 4, 16, 4, 0, 7, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDDA8 */
EntityStats g_glydeTochkaStatsClassA[1] = {
    { 128, 9, 15, 9, 0, 6, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDDB8 */
EntityStats g_ninoRuinsFishStatsClassA[1] = {
    { 1, 1, 0, 0, 0, 51, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDDC8 */
EntityStats g_appoAndDahStatsClassA[1] = {
    { 64, 8, 0, 0, 0, 0, 0, 0, 32, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDDD8 */
EntityStats g_wojigaironStatsClassA[4] = {
    { 40, 25, 18, 15, 0, 0, 0, 0, 0, { 25 }, 25, 0, { 0, 0, 0, 0 } },
    { 80, 25, 18, 15, 0, 0, 0, 0, 0, { 25 }, 25, 0, { 0, 0, 0, 0 } },
    { 70, 30, 25, 18, 0, 0, 0, 0, 0, { 30 }, 30, 0, { 0, 0, 0, 0 } },
    { 100, 30, 25, 18, 0, 0, 0, 0, 0, { 30 }, 30, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDE18 */
EntityStats g_drillBonStatsClassA[2] = {
    { 80, 6, 4, 10, 7, 0, 16, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 80, 6, 4, 10, 7, 0, 16, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDE38 */
EntityStats g_zimmermanStatsClassA[1] = {
    { 200, 6, 40, 0, 0, 2, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDE48 */
EntityStats g_hangekalStatsClassA[1] = {
    { 128, 16, 8, 4, 7, 0, 0, 0, 32, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDE58 */
EntityStats g_rimblemenjiStatsClassA[2] = {
    { 64, 16, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 70, 18, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDE78 */
EntityStats g_amistalStatsClassA[1] = {
    { 128, 10, 0, 0, 7, 12, 0, 0, 176, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDE88 */
EntityStats g_hoverGustaffStatsClassA[2] = {
    { 100, 8, 8, 16, 7, 0, 0, 0, 16, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 100, 8, 8, 16, 7, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDEA8 */
EntityStats g_sharukurusuStatsClassA[2] = {
    { 128, 8, 20, 0, 7, 12, 0, 0, 32, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 230, 9, 23, 0, 7, 13, 0, 0, 32, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDEC8 */
EntityStats g_mirocStatsClassA[2] = {
    { 40, 10, 0, 0, 7, 14, 0, 0, 30, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 200, 30, 0, 0, 7, 15, 0, 0, 100, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDEE8 */
EntityStats g_glydeMachineGunStatsClassA[1] = {
    { 80, 8, 0, 0, 0, 6, 0, 0, 30, { 30 }, 6, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDEF8 */
EntityStats g_parabolaGunStatsClassA[1] = {
    { 200, 0, 0, 0, 0, 0, 0, 0, 32, { 128 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDF08 */
EntityStats g_rollStatsClassA[1] = {
    { 96, 0, 0, 0, 0, 0, 0, 0, 4, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDF18 */
EntityStats g_koniStatsClassA[1] = {
    { 189, 5, 0, 0, 0, 0, 0, 0, 6, { 20 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDF28 */
EntityStats g_balKaccheStatsClassA[6] = {
    { 90, 5, 10, 0, 0, 0, 0, 0, 0, { 20 }, 0, 0, { 0, 0, 0, 0 } },
    { 150, 5, 0, 0, 0, 38, 0, 0, 0, { 20 }, 0, 0, { 0, 0, 0, 0 } },
    { 98, 10, 15, 0, 0, 0, 0, 0, 0, { 20 }, 0, 0, { 0, 0, 0, 0 } },
    { 180, 15, 0, 0, 0, 40, 0, 0, 0, { 20 }, 0, 0, { 0, 0, 0, 0 } },
    { 120, 25, 12, 10, 7, 8, 0, 0, 22, { 80 }, 0, 0, { 0, 0, 0, 0 } },
    { 150, 25, 12, 10, 7, 12, 0, 0, 11, { 40 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDF88 */
EntityStats g_shuStatsClassA[1] = {
    { 64, 8, 0, 0, 0, 0, 0, 0, 40, { 40 }, 125, 125, { 125, 0, 0, 0 } },
};

/* 0x800DDF98 */
EntityStats g_blitzkriegStatsClassA[1] = {
    { 104, 13, 20, 8, 0, 0, 0, 0, 16, { 40 }, 30, 16, { 16, 8, 0, 0 } },
};

/* 0x800DDFA8 */
EntityStats g_midosuStatsClassA[2] = {
    { 100, 9, 13, 4, 0, 11, 0, 0, 64, { 8 }, 0, 0, { 0, 0, 0, 0 } },
    { 125, 10, 18, 16, 0, 13, 0, 0, 64, { 8 }, 30, 0, { 0, 0, 0, 0 } },
};

/* 0x800DDFC8 */
EntityStats g_norieibiStatsClassA[4] = {
    { 128, 8, 18, 11, 0, 7, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 200, 10, 20, 12, 0, 10, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 8, 1, 2, 0, 0, 1, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 8, 1, 2, 0, 0, 1, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE008 */
EntityStats g_servbotMoleStatsClassA[1] = {
    { 64, 8, 10, 0, 0, 2, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE018 */
EntityStats g_mandomantalStatsClassA[1] = {
    { 255, 6, 10, 0, 0, 6, 0, 0, 128, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE028 */
EntityStats g_gemeinschaftStatsClassA[1] = {
    { 90, 10, 0, 0, 0, 0, 0, 0, 80, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE038 */
EntityStats g_gemeinschaftGlydeCarStatsClassA[1] = {
    { 70, 10, 4, 10, 0, 0, 0, 0, 40, { 40 }, 40, 40, { 40, 98, 0, 0 } },
};

/* 0x800DE048 */
EntityStats g_ganburiStatsClassA[1] = {
    { 132, 15, 15, 0, 7, 13, 0, 0, 150, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE058 */
EntityStats g_seraFirstFormStatsClassA[1] = {
    { 150, 25, 40, 80, 0, 0, 0, 0, 45, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE068 */
EntityStats g_snowRabbitStatsClassA[1] = {
    { 1, 0, 4, 0, 0, 50, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE078 */
EntityStats g_harinStatsClassA[1] = {
    { 96, 10, 20, 0, 4, 11, 0, 0, 150, { 10 }, 10, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE088 */
EntityStats g_seraSecondFormStatsClassA[1] = {
    { 128, 40, 200, 75, 0, 0, 0, 0, 75, { 150 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE098 */
EntityStats g_stage00PropsStatsClassA[1] = {
    { 32, 32, 32, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE0A8 */
EntityStats g_miitanStatsClassA[1] = {
    { 36, 1, 16, 4, 0, 4, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE0B8 */
EntityStats g_bonneDracheStatsClassA[3] = {
    { 54, 3, 6, 0, 0, 6, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 54, 1, 4, 0, 0, 6, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 54, 1, 4, 0, 0, 38, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE0E8 */
EntityStats g_crabMineStatsClassA[1] = {
    { 54, 16, 0, 0, 0, 12, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE0F8 */
EntityStats g_slidingStonePillarStatsClassA[1] = {
    { 1, 16, 0, 0, 0, 5, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE108 */
EntityStats g_spinningPlatformStatsClassA[2] = {
    { 64, 16, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 64, 8, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE128 */
EntityStats g_glydeDracheStatsClassA[2] = {
    { 64, 2, 6, 0, 0, 2, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 128, 8, 10, 25, 0, 13, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE148 */
EntityStats g_glowWallStatsClassA[1] = {
    { 1, 8, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE158 */
EntityStats g_skovorodStatsClassA[1] = {
    { 40, 1, 4, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE168 */
EntityStats g_muttiStatsClassA[1] = {
    { 80, 64, 8, 0, 0, 0, 0, 0, 21, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE178 */
EntityStats g_glydeBombStatsClassA[2] = {
    { 16, 16, 16, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 16, 16, 16, 0, 0, 1, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE198 */
EntityStats g_glydeMissileStatsClassA[2] = {
    { 23, 20, 5, 30, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 32, 20, 4, 192, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE1B8 */
EntityStats g_crateStatsClassA[8] = {
    { 96, 16, 0, 0, 0, 1, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 128, 16, 1, 0, 0, 1, 0, 0, 16, { 4 }, 0, 0, { 0, 0, 0, 0 } },
    { 128, 16, 1, 0, 0, 1, 0, 0, 16, { 8 }, 0, 0, { 0, 0, 0, 0 } },
    { 128, 16, 1, 0, 0, 1, 0, 0, 16, { 4 }, 0, 0, { 0, 0, 0, 0 } },
    { 64, 0, 0, 0, 0, 1, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 64, 0, 0, 0, 0, 1, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 64, 0, 0, 0, 0, 1, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 128, 0, 0, 0, 0, 1, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE238 */
EntityStats g_otomarnStatsClassA[1] = {
    { 40, 2, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE248 */
EntityStats g_stalactiteStatsClassA[2] = {
    { 127, 10, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 1, 15, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE268 */
EntityStats g_juunidStatsClassA[1] = {
    { 160, 10, 10, 10, 7, 10, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE278 */
EntityStats g_toyDuckStatsClassA[1] = {
    { 1, 0, 0, 0, 0, 51, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE288 */
EntityStats g_calincaTrainStatsClassA[1] = {
    { 35, 0, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE298 */
EntityStats g_ganburiLimbStatsClassA[1] = {
    { 40, 15, 0, 0, 7, 13, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE2A8 */
EntityStats g_kimotomaFounderStatueStatsClassA[1] = {
    { 25, 16, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DE2B8 */
EntityStats g_gemeinschaftEnergyBallStatsClassA[1] = {
    { 0, 30, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEB84 */
EntityStats g_townspersonDefaultStatsClassB[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEB94 */
EntityStats g_townspersonStatsClassB[1] = {
    { 32, 1, 32, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEBA4 */
EntityStats g_jakkoStatsClassB[9] = {
    { 15, 2, 4, 0, 0, 18, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 14, 13, 0, 0, 0, 18, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 16, 5, 0, 0, 5, 18, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 32, 16, 8, 0, 0, 19, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 32, 16, 0, 0, 0, 19, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 32, 10, 0, 0, 6, 19, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 32, 16, 8, 0, 0, 21, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 32, 16, 0, 0, 0, 21, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 32, 10, 0, 0, 6, 21, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEC34 */
EntityStats g_golbeshStatsClassB[5] = {
    { 80, 2, 10, 0, 0, 48, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 80, 3, 11, 0, 0, 48, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 80, 2, 12, 0, 0, 48, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 80, 3, 11, 0, 0, 48, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 90, 4, 13, 0, 0, 51, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEC84 */
EntityStats g_horokkoStatsClassB[6] = {
    { 15, 1, 4, 0, 1, 17, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 23, 1, 8, 0, 1, 18, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 23, 1, 8, 0, 1, 20, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 40, 1, 8, 0, 1, 22, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 45, 1, 8, 0, 1, 25, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 45, 1, 8, 0, 1, 26, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DECE4 */
EntityStats g_juraidStatsClassB[2] = {
    { 128, 24, 20, 0, 0, 28, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 128, 24, 20, 0, 0, 29, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DED04 */
EntityStats g_giwanStatsClassB[3] = {
    { 24, 7, 16, 0, 0, 27, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 24, 7, 16, 0, 0, 28, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 32, 7, 16, 0, 0, 8, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DED34 */
EntityStats g_fingeriiStatsClassB[6] = {
    { 15, 2, 6, 2, 0, 20, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 30, 3, 12, 4, 0, 22, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 80, 5, 16, 3, 0, 26, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 80, 8, 16, 8, 0, 27, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 70, 8, 18, 9, 0, 28, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 30, 3, 12, 4, 0, 25, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DED94 */
EntityStats g_tronDefaultStatsClassB[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEDA4 */
EntityStats g_pigStatsClassB[1] = {
    { 255, 0, 0, 0, 0, 0, 0, 0, 16, { 32 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEDB4 */
EntityStats g_servbotStatsClassB[3] = {
    { 8, 0, 0, 0, 0, 0, 0, 0, 16, { 16 }, 0, 0, { 0, 0, 0, 0 } },
    { 50, 8, 12, 25, 7, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 48, 8, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEDE4 */
EntityStats g_leopordoStatsClassB[5] = {
    { 10, 4, 10, 2, 0, 23, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 10, 4, 10, 2, 0, 23, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 10, 4, 10, 2, 0, 23, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 10, 4, 10, 2, 0, 23, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 40, 4, 8, 4, 0, 29, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEE34 */
EntityStats g_unusedActorStatsClassB[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEE44 */
EntityStats g_machineGunCannonStatsClassB[1] = {
    { 147, 3, 4, 0, 0, 22, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEE54 */
EntityStats g_engurbotStatsClassB[2] = {
    { 80, 5, 0, 0, 0, 49, 0, 0, 9, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 100, 5, 0, 0, 0, 49, 0, 0, 9, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEE74 */
EntityStats g_jagdKrabbeStatsClassB[1] = {
    { 40, 4, 2, 8, 0, 0, 0, 0, 8, { 8 }, 4, 16, { 0, 0, 0, 0 } },
};

/* 0x800DEE84 */
EntityStats g_recoillessBatteryStatsClassB[1] = {
    { 70, 1, 4, 0, 0, 22, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEE94 */
EntityStats g_kalmareStatsClassB[1] = {
    { 32, 5, 0, 0, 0, 21, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEEA4 */
EntityStats g_matrixBatteryStatsClassB[1] = {
    { 100, 0, 25, 0, 0, 29, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEEB4 */
EntityStats g_treasureChestStatsClassB[5] = {
    { 40, 0, 15, 8, 5, 22, 0, 0, 110, { 50 }, 90, 0, { 0, 0, 0, 0 } },
    { 60, 0, 15, 5, 5, 23, 0, 0, 110, { 50 }, 90, 0, { 0, 0, 0, 0 } },
    { 80, 0, 15, 8, 5, 24, 0, 0, 110, { 50 }, 90, 0, { 0, 0, 0, 0 } },
    { 120, 0, 15, 8, 5, 25, 0, 0, 110, { 50 }, 90, 0, { 0, 0, 0, 0 } },
    { 150, 0, 15, 8, 5, 26, 0, 0, 110, { 50 }, 90, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEF04 */
EntityStats g_snowlbitStatsClassB[2] = {
    { 17, 4, 14, 0, 5, 19, 0, 0, 16, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 34, 4, 16, 0, 5, 23, 0, 0, 16, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEF24 */
EntityStats g_kuruguruStatsClassB[2] = {
    { 32, 9, 17, 0, 0, 23, 0, 0, 68, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 40, 9, 17, 0, 0, 24, 0, 0, 68, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEF44 */
EntityStats g_inmiiStatsClassB[1] = {
    { 35, 8, 0, 0, 0, 16, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEF54 */
EntityStats g_spinningArmTrapStatsClassB[1] = {
    { 128, 16, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEF64 */
EntityStats g_tarbleStatsClassB[1] = {
    { 40, 8, 10, 4, 6, 18, 0, 0, 68, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEF74 */
EntityStats g_bolaStatsClassB[2] = {
    { 50, 5, 10, 5, 7, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 50, 5, 10, 5, 7, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEF94 */
EntityStats g_puurianStatsClassB[1] = {
    { 65, 15, 0, 0, 0, 26, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEFA4 */
EntityStats g_pohStatsClassB[2] = {
    { 198, 4, 15, 0, 0, 23, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 240, 4, 15, 0, 0, 26, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEFC4 */
EntityStats g_mirumijeeStatsClassB[2] = {
    { 15, 2, 10, 5, 0, 16, 0, 0, 30, { 30 }, 50, 0, { 0, 0, 0, 0 } },
    { 24, 2, 10, 5, 0, 17, 0, 0, 30, { 30 }, 50, 0, { 0, 0, 0, 0 } },
};

/* 0x800DEFE4 */
EntityStats g_galgalfummiStatsClassB[2] = {
    { 25, 7, 5, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 35, 20, 10, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF004 */
EntityStats g_birdbotStatsClassB[4] = {
    { 16, 0, 0, 0, 0, 0, 0, 0, 1, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 40, 4, 15, 5, 1, 0, 0, 0, 64, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 40, 10, 0, 0, 0, 0, 0, 0, 40, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 40, 10, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF044 */
EntityStats g_flutterStatsClassB[1] = {
    { 128, 0, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF054 */
EntityStats g_frongelStatsClassB[1] = {
    { 56, 8, 15, 4, 2, 21, 0, 0, 68, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF064 */
EntityStats g_ninoGunCrewmanStatsClassB[1] = {
    { 128, 65, 0, 0, 0, 0, 0, 0, 2, { 32 }, 128, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF074 */
EntityStats g_ninoDefenseGunStatsClassB[1] = {
    { 128, 2, 0, 0, 0, 0, 0, 0, 32, { 128 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF084 */
EntityStats g_mammooStatsClassB[8] = {
    { 160, 5, 13, 0, 0, 22, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 160, 3, 16, 0, 0, 22, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 110, 4, 10, 20, 0, 8, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 128, 4, 16, 32, 0, 3, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 200, 16, 0, 0, 0, 26, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 160, 4, 16, 0, 0, 4, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 180, 15, 0, 0, 0, 25, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 150, 5, 15, 0, 0, 25, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF104 */
EntityStats g_nakelStatsClassB[1] = {
    { 130, 10, 6, 0, 0, 24, 0, 0, 48, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF114 */
EntityStats g_sukarittStatsClassB[1] = {
    { 80, 10, 0, 10, 7, 29, 0, 0, 70, { 70 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF124 */
EntityStats g_quailbonStatsClassB[1] = {
    { 150, 13, 3, 0, 3, 24, 0, 0, 150, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF134 */
EntityStats g_klaymoorStatsClassB[2] = {
    { 190, 10, 0, 0, 7, 0, 0, 0, 100, { 0 }, 0, 0, { 5, 4, 30, 0 } },
    { 190, 10, 0, 0, 7, 0, 0, 0, 100, { 0 }, 0, 0, { 5, 4, 13, 30 } },
};

/* 0x800DF154 */
EntityStats g_wolfonStatsClassB[2] = {
    { 100, 7, 0, 0, 7, 24, 0, 0, 32, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 60, 5, 0, 0, 7, 21, 0, 0, 16, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF174 */
EntityStats g_johnnyStatsClassB[1] = {
    { 128, 65, 63, 0, 0, 0, 0, 0, 2, { 32 }, 128, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF184 */
EntityStats g_balfuraStatsClassB[1] = {
    { 23, 0, 0, 0, 0, 51, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF194 */
EntityStats g_gatzStatsClassB[1] = {
    { 30, 15, 8, 15, 0, 0, 0, 0, 30, { 13 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF1A4 */
EntityStats g_glydeTankStatsClassB[1] = {
    { 25, 4, 10, 4, 0, 23, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF1B4 */
EntityStats g_glydeTochkaStatsClassB[1] = {
    { 64, 8, 12, 8, 0, 22, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF1C4 */
EntityStats g_ninoRuinsFishStatsClassB[1] = {
    { 1, 1, 0, 0, 0, 51, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF1D4 */
EntityStats g_appoAndDahStatsClassB[1] = {
    { 64, 8, 0, 0, 0, 0, 0, 0, 32, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF1E4 */
EntityStats g_wojigaironStatsClassB[4] = {
    { 30, 20, 15, 10, 0, 0, 0, 0, 0, { 20 }, 20, 0, { 0, 0, 0, 0 } },
    { 75, 20, 15, 10, 0, 0, 0, 0, 0, { 20 }, 20, 0, { 0, 0, 0, 0 } },
    { 40, 23, 18, 12, 0, 0, 0, 0, 0, { 25 }, 25, 0, { 0, 0, 0, 0 } },
    { 80, 23, 18, 12, 0, 0, 0, 0, 0, { 25 }, 25, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF224 */
EntityStats g_drillBonStatsClassB[2] = {
    { 70, 4, 2, 6, 7, 0, 16, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 70, 4, 2, 6, 7, 0, 16, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF244 */
EntityStats g_zimmermanStatsClassB[1] = {
    { 150, 4, 32, 0, 0, 18, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF254 */
EntityStats g_hangekalStatsClassB[1] = {
    { 128, 16, 8, 4, 7, 0, 0, 0, 32, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF264 */
EntityStats g_rimblemenjiStatsClassB[2] = {
    { 50, 10, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 56, 15, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF284 */
EntityStats g_amistalStatsClassB[1] = {
    { 60, 8, 0, 0, 7, 28, 0, 0, 176, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF294 */
EntityStats g_hoverGustaffStatsClassB[2] = {
    { 90, 5, 5, 10, 7, 0, 0, 0, 12, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 90, 5, 5, 10, 7, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF2B4 */
EntityStats g_sharukurusuStatsClassB[2] = {
    { 88, 5, 15, 0, 7, 28, 0, 0, 32, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 156, 8, 17, 0, 7, 29, 0, 0, 32, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF2D4 */
EntityStats g_mirocStatsClassB[2] = {
    { 20, 10, 0, 0, 7, 30, 0, 0, 30, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 100, 30, 0, 0, 7, 31, 0, 0, 100, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF2F4 */
EntityStats g_glydeMachineGunStatsClassB[1] = {
    { 60, 5, 0, 0, 0, 22, 0, 0, 30, { 30 }, 5, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF304 */
EntityStats g_parabolaGunStatsClassB[1] = {
    { 200, 0, 0, 0, 0, 0, 0, 0, 32, { 128 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF314 */
EntityStats g_rollStatsClassB[1] = {
    { 96, 0, 0, 0, 0, 0, 0, 0, 4, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF324 */
EntityStats g_koniStatsClassB[1] = {
    { 120, 3, 0, 0, 0, 16, 0, 0, 6, { 20 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF334 */
EntityStats g_balKaccheStatsClassB[6] = {
    { 60, 4, 8, 0, 0, 22, 0, 0, 0, { 20 }, 0, 0, { 0, 0, 0, 0 } },
    { 120, 2, 0, 0, 0, 22, 0, 0, 0, { 20 }, 0, 0, { 0, 0, 0, 0 } },
    { 90, 7, 10, 0, 0, 22, 0, 0, 0, { 20 }, 0, 0, { 0, 0, 0, 0 } },
    { 160, 10, 0, 0, 0, 26, 0, 0, 0, { 20 }, 0, 0, { 0, 0, 0, 0 } },
    { 80, 20, 10, 8, 7, 24, 0, 0, 22, { 80 }, 0, 0, { 0, 0, 0, 0 } },
    { 90, 20, 10, 8, 7, 28, 0, 0, 11, { 40 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF394 */
EntityStats g_shuStatsClassB[1] = {
    { 64, 8, 0, 0, 0, 0, 0, 0, 40, { 40 }, 125, 125, { 125, 0, 0, 0 } },
};

/* 0x800DF3A4 */
EntityStats g_blitzkriegStatsClassB[1] = {
    { 80, 10, 16, 6, 0, 0, 0, 0, 12, { 25 }, 23, 10, { 13, 6, 0, 0 } },
};

/* 0x800DF3B4 */
EntityStats g_midosuStatsClassB[2] = {
    { 90, 6, 8, 4, 0, 27, 0, 0, 64, { 8 }, 0, 0, { 0, 0, 0, 0 } },
    { 100, 8, 12, 9, 0, 29, 0, 0, 64, { 8 }, 20, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF3D4 */
EntityStats g_norieibiStatsClassB[4] = {
    { 100, 5, 15, 6, 0, 23, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 150, 6, 15, 10, 0, 26, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 8, 1, 2, 0, 0, 1, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 8, 1, 2, 0, 0, 1, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF414 */
EntityStats g_servbotMoleStatsClassB[1] = {
    { 48, 4, 5, 0, 0, 18, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF424 */
EntityStats g_mandomantalStatsClassB[1] = {
    { 255, 4, 8, 0, 0, 6, 0, 0, 128, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF434 */
EntityStats g_gemeinschaftStatsClassB[1] = {
    { 70, 5, 0, 0, 0, 0, 0, 0, 70, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF444 */
EntityStats g_gemeinschaftGlydeCarStatsClassB[1] = {
    { 65, 6, 3, 8, 0, 0, 0, 0, 30, { 30 }, 30, 30, { 30, 80, 0, 0 } },
};

/* 0x800DF454 */
EntityStats g_ganburiStatsClassB[1] = {
    { 100, 12, 12, 0, 7, 29, 0, 0, 150, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF464 */
EntityStats g_seraFirstFormStatsClassB[1] = {
    { 128, 16, 32, 64, 0, 0, 0, 0, 32, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF474 */
EntityStats g_snowRabbitStatsClassB[1] = {
    { 1, 0, 4, 0, 0, 51, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF484 */
EntityStats g_harinStatsClassB[1] = {
    { 70, 5, 10, 0, 4, 27, 0, 0, 150, { 5 }, 10, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF494 */
EntityStats g_seraSecondFormStatsClassB[1] = {
    { 100, 32, 192, 64, 0, 0, 0, 0, 64, { 128 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF4A4 */
EntityStats g_stage00PropsStatsClassB[1] = {
    { 32, 32, 32, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF4B4 */
EntityStats g_miitanStatsClassB[1] = {
    { 30, 1, 15, 4, 0, 20, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF4C4 */
EntityStats g_bonneDracheStatsClassB[3] = {
    { 42, 1, 4, 0, 0, 22, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 42, 1, 4, 0, 0, 22, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 50, 1, 4, 0, 0, 22, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF4F4 */
EntityStats g_crabMineStatsClassB[1] = {
    { 32, 16, 0, 0, 0, 28, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF504 */
EntityStats g_slidingStonePillarStatsClassB[1] = {
    { 1, 16, 0, 0, 0, 5, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF514 */
EntityStats g_spinningPlatformStatsClassB[2] = {
    { 64, 16, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 64, 8, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF534 */
EntityStats g_glydeDracheStatsClassB[2] = {
    { 56, 1, 4, 0, 0, 18, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 80, 4, 8, 20, 0, 29, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF554 */
EntityStats g_glowWallStatsClassB[1] = {
    { 1, 8, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF564 */
EntityStats g_skovorodStatsClassB[1] = {
    { 32, 1, 4, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF574 */
EntityStats g_muttiStatsClassB[1] = {
    { 70, 64, 6, 0, 0, 0, 0, 0, 21, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF584 */
EntityStats g_glydeBombStatsClassB[2] = {
    { 16, 15, 10, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 10, 10, 10, 0, 0, 1, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF5A4 */
EntityStats g_glydeMissileStatsClassB[2] = {
    { 13, 15, 4, 30, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 24, 15, 4, 192, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF5C4 */
EntityStats g_crateStatsClassB[8] = {
    { 96, 16, 0, 0, 0, 1, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 128, 16, 1, 0, 0, 1, 0, 0, 16, { 4 }, 0, 0, { 0, 0, 0, 0 } },
    { 128, 16, 1, 0, 0, 1, 0, 0, 16, { 8 }, 0, 0, { 0, 0, 0, 0 } },
    { 128, 16, 1, 0, 0, 1, 0, 0, 16, { 4 }, 0, 0, { 0, 0, 0, 0 } },
    { 64, 0, 0, 0, 0, 1, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 64, 0, 0, 0, 0, 1, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 50, 0, 0, 0, 0, 1, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 128, 0, 0, 0, 0, 1, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF644 */
EntityStats g_otomarnStatsClassB[1] = {
    { 15, 1, 0, 0, 0, 16, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF654 */
EntityStats g_stalactiteStatsClassB[2] = {
    { 127, 5, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 1, 10, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF674 */
EntityStats g_juunidStatsClassB[1] = {
    { 120, 5, 5, 5, 7, 26, 0, 0, 1, { 2 }, 3, 4, { 5, 6, 7, 8 } },
};

/* 0x800DF684 */
EntityStats g_toyDuckStatsClassB[1] = {
    { 1, 0, 0, 0, 0, 51, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF694 */
EntityStats g_calincaTrainStatsClassB[1] = {
    { 35, 0, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF6A4 */
EntityStats g_ganburiLimbStatsClassB[1] = {
    { 30, 13, 0, 0, 7, 29, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF6B4 */
EntityStats g_kimotomaFounderStatueStatsClassB[1] = {
    { 16, 13, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DF6C4 */
EntityStats g_gemeinschaftEnergyBallStatsClassB[1] = {
    { 0, 25, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFA58 */
EntityStats g_townspersonDefaultStatsClassS[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFA68 */
EntityStats g_townspersonStatsClassS[1] = {
    { 32, 1, 32, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFA78 */
EntityStats g_jakkoStatsClassS[9] = {
    { 50, 16, 8, 0, 0, 34, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 50, 13, 0, 0, 0, 34, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 50, 5, 0, 0, 5, 34, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 60, 13, 8, 0, 0, 35, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 60, 13, 0, 0, 0, 35, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 60, 13, 0, 0, 6, 35, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 76, 16, 8, 0, 0, 37, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 76, 16, 0, 0, 0, 37, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 76, 16, 0, 0, 6, 37, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFB08 */
EntityStats g_golbeshStatsClassS[5] = {
    { 130, 7, 18, 0, 0, 48, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 130, 6, 19, 0, 0, 48, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 130, 5, 20, 0, 0, 48, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 130, 6, 20, 0, 0, 51, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 150, 9, 21, 0, 0, 51, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFB58 */
EntityStats g_horokkoStatsClassS[6] = {
    { 38, 6, 10, 0, 1, 33, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 47, 8, 12, 0, 1, 34, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 50, 8, 14, 0, 1, 36, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 80, 9, 15, 0, 1, 36, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 80, 10, 13, 0, 1, 41, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 96, 13, 18, 0, 1, 42, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFBB8 */
EntityStats g_juraidStatsClassS[2] = {
    { 255, 24, 40, 0, 0, 44, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 255, 30, 45, 0, 0, 45, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFBD8 */
EntityStats g_giwanStatsClassS[3] = {
    { 45, 10, 25, 0, 0, 43, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 50, 13, 26, 0, 0, 44, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 128, 7, 16, 0, 0, 33, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFC08 */
EntityStats g_fingeriiStatsClassS[6] = {
    { 70, 4, 15, 8, 0, 36, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 100, 10, 18, 7, 0, 38, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 200, 13, 20, 10, 0, 42, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 200, 15, 25, 15, 0, 43, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 230, 20, 23, 15, 0, 44, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 100, 10, 18, 7, 0, 41, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFC68 */
EntityStats g_tronDefaultStatsClassS[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFC78 */
EntityStats g_pigStatsClassS[1] = {
    { 255, 0, 0, 0, 0, 0, 0, 0, 16, { 32 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFC88 */
EntityStats g_servbotStatsClassS[3] = {
    { 32, 0, 0, 0, 0, 0, 0, 0, 16, { 16 }, 0, 0, { 0, 0, 0, 0 } },
    { 120, 16, 25, 35, 7, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 128, 20, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFCB8 */
EntityStats g_leopordoStatsClassS[5] = {
    { 25, 10, 18, 8, 0, 39, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 25, 10, 18, 8, 0, 39, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 25, 10, 18, 8, 0, 39, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 25, 10, 18, 8, 0, 39, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 60, 12, 23, 10, 0, 45, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFD08 */
EntityStats g_unusedActorStatsClassS[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFD18 */
EntityStats g_machineGunCannonStatsClassS[1] = {
    { 255, 8, 10, 0, 0, 38, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFD28 */
EntityStats g_engurbotStatsClassS[2] = {
    { 230, 15, 0, 0, 0, 49, 0, 0, 9, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 255, 15, 0, 0, 0, 49, 0, 0, 9, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFD48 */
EntityStats g_jagdKrabbeStatsClassS[1] = {
    { 120, 10, 12, 15, 0, 0, 0, 0, 15, { 15 }, 10, 40, { 0, 0, 0, 0 } },
};

/* 0x800DFD58 */
EntityStats g_recoillessBatteryStatsClassS[1] = {
    { 255, 8, 10, 0, 0, 38, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFD68 */
EntityStats g_kalmareStatsClassS[1] = {
    { 128, 15, 0, 0, 0, 37, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFD78 */
EntityStats g_matrixBatteryStatsClassS[1] = {
    { 200, 0, 40, 0, 0, 45, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFD88 */
EntityStats g_treasureChestStatsClassS[5] = {
    { 80, 0, 15, 8, 5, 38, 0, 0, 110, { 50 }, 90, 0, { 0, 0, 0, 0 } },
    { 100, 0, 15, 8, 5, 39, 0, 0, 110, { 50 }, 90, 0, { 0, 0, 0, 0 } },
    { 110, 0, 15, 8, 5, 40, 0, 0, 110, { 50 }, 90, 0, { 0, 0, 0, 0 } },
    { 130, 0, 15, 8, 5, 28, 0, 0, 110, { 50 }, 90, 0, { 0, 0, 0, 0 } },
    { 170, 0, 15, 8, 5, 42, 0, 0, 110, { 50 }, 90, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFDD8 */
EntityStats g_snowlbitStatsClassS[2] = {
    { 80, 4, 14, 0, 5, 35, 0, 0, 16, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 128, 8, 20, 0, 5, 39, 0, 0, 16, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFDF8 */
EntityStats g_kuruguruStatsClassS[2] = {
    { 130, 18, 20, 0, 0, 39, 0, 0, 68, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 150, 20, 19, 0, 0, 40, 0, 0, 68, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFE18 */
EntityStats g_inmiiStatsClassS[1] = {
    { 80, 15, 0, 0, 0, 32, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFE28 */
EntityStats g_spinningArmTrapStatsClassS[1] = {
    { 128, 23, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFE38 */
EntityStats g_tarbleStatsClassS[1] = {
    { 120, 22, 19, 4, 6, 34, 0, 0, 68, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFE48 */
EntityStats g_bolaStatsClassS[2] = {
    { 100, 15, 20, 15, 7, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 100, 15, 20, 15, 7, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFE68 */
EntityStats g_puurianStatsClassS[1] = {
    { 255, 17, 0, 0, 0, 42, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFE78 */
EntityStats g_pohStatsClassS[2] = {
    { 245, 6, 20, 0, 0, 39, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 255, 8, 23, 0, 0, 42, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFE98 */
EntityStats g_mirumijeeStatsClassS[2] = {
    { 72, 8, 10, 5, 0, 32, 0, 0, 30, { 30 }, 50, 0, { 0, 0, 0, 0 } },
    { 88, 10, 10, 5, 0, 33, 0, 0, 30, { 30 }, 50, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFEB8 */
EntityStats g_galgalfummiStatsClassS[2] = {
    { 45, 20, 13, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 55, 30, 20, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFED8 */
EntityStats g_birdbotStatsClassS[4] = {
    { 16, 0, 0, 0, 0, 0, 0, 0, 1, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 40, 4, 25, 10, 1, 0, 0, 0, 64, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 40, 30, 0, 0, 0, 0, 0, 0, 50, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 40, 30, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFF18 */
EntityStats g_flutterStatsClassS[1] = {
    { 128, 0, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFF28 */
EntityStats g_frongelStatsClassS[1] = {
    { 120, 10, 18, 4, 2, 37, 0, 0, 68, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFF38 */
EntityStats g_ninoGunCrewmanStatsClassS[1] = {
    { 128, 65, 0, 0, 0, 0, 0, 0, 2, { 32 }, 128, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFF48 */
EntityStats g_ninoDefenseGunStatsClassS[1] = {
    { 128, 2, 0, 0, 0, 0, 0, 0, 32, { 128 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFF58 */
EntityStats g_mammooStatsClassS[8] = {
    { 192, 10, 18, 0, 0, 38, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 250, 4, 20, 0, 0, 38, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 250, 8, 15, 30, 0, 8, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 128, 4, 16, 32, 0, 3, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 255, 28, 0, 0, 0, 42, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 230, 10, 25, 0, 0, 24, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 240, 23, 0, 0, 0, 41, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 230, 10, 25, 0, 0, 45, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFFD8 */
EntityStats g_nakelStatsClassS[1] = {
    { 255, 16, 18, 0, 0, 40, 0, 0, 48, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFFE8 */
EntityStats g_sukarittStatsClassS[1] = {
    { 255, 14, 0, 10, 7, 45, 0, 0, 70, { 70 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800DFFF8 */
EntityStats g_quailbonStatsClassS[1] = {
    { 250, 20, 8, 0, 3, 40, 0, 0, 150, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0008 */
EntityStats g_klaymoorStatsClassS[2] = {
    { 240, 20, 0, 0, 7, 0, 0, 0, 100, { 0 }, 0, 0, { 12, 10, 45, 0 } },
    { 240, 20, 0, 0, 7, 0, 0, 0, 100, { 0 }, 0, 0, { 12, 17, 19, 40 } },
};

/* 0x800E0028 */
EntityStats g_wolfonStatsClassS[2] = {
    { 255, 10, 0, 0, 7, 40, 0, 0, 32, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 128, 8, 0, 0, 7, 37, 0, 0, 16, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0048 */
EntityStats g_johnnyStatsClassS[1] = {
    { 128, 65, 63, 0, 0, 0, 0, 0, 2, { 32 }, 128, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0058 */
EntityStats g_balfuraStatsClassS[1] = {
    { 54, 0, 0, 0, 0, 51, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0068 */
EntityStats g_gatzStatsClassS[1] = {
    { 64, 20, 20, 18, 0, 0, 0, 0, 35, { 18 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0078 */
EntityStats g_glydeTankStatsClassS[1] = {
    { 80, 5, 18, 6, 0, 39, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0088 */
EntityStats g_glydeTochkaStatsClassS[1] = {
    { 255, 9, 16, 9, 0, 38, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0098 */
EntityStats g_ninoRuinsFishStatsClassS[1] = {
    { 1, 1, 0, 0, 0, 50, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E00A8 */
EntityStats g_appoAndDahStatsClassS[1] = {
    { 64, 8, 0, 0, 0, 0, 0, 0, 32, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E00B8 */
EntityStats g_wojigaironStatsClassS[4] = {
    { 60, 30, 28, 20, 0, 0, 0, 0, 0, { 30 }, 30, 0, { 0, 0, 0, 0 } },
    { 110, 30, 28, 20, 0, 0, 0, 0, 0, { 30 }, 30, 0, { 0, 0, 0, 0 } },
    { 120, 35, 35, 25, 0, 0, 0, 0, 0, { 40 }, 40, 0, { 0, 0, 0, 0 } },
    { 180, 35, 35, 25, 0, 0, 0, 0, 0, { 40 }, 40, 0, { 0, 0, 0, 0 } },
};

/* 0x800E00F8 */
EntityStats g_drillBonStatsClassS[2] = {
    { 90, 7, 5, 13, 7, 0, 16, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 90, 7, 5, 13, 7, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0118 */
EntityStats g_zimmermanStatsClassS[1] = {
    { 250, 8, 64, 0, 0, 34, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0128 */
EntityStats g_hangekalStatsClassS[1] = {
    { 128, 16, 8, 4, 7, 0, 0, 0, 32, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0138 */
EntityStats g_rimblemenjiStatsClassS[2] = {
    { 70, 20, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 80, 21, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0158 */
EntityStats g_amistalStatsClassS[1] = {
    { 130, 12, 0, 0, 7, 44, 0, 0, 176, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0168 */
EntityStats g_hoverGustaffStatsClassS[2] = {
    { 140, 10, 13, 20, 7, 0, 0, 0, 18, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 140, 10, 13, 20, 7, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0188 */
EntityStats g_sharukurusuStatsClassS[2] = {
    { 190, 13, 25, 0, 7, 44, 0, 0, 32, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 255, 13, 25, 0, 7, 45, 0, 0, 32, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E01A8 */
EntityStats g_mirocStatsClassS[2] = {
    { 80, 10, 0, 0, 7, 46, 0, 0, 30, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 250, 30, 0, 0, 7, 47, 0, 0, 100, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E01C8 */
EntityStats g_glydeMachineGunStatsClassS[1] = {
    { 160, 8, 0, 0, 0, 38, 0, 0, 30, { 30 }, 8, 0, { 0, 0, 0, 0 } },
};

/* 0x800E01D8 */
EntityStats g_parabolaGunStatsClassS[1] = {
    { 200, 0, 0, 0, 0, 0, 0, 0, 32, { 128 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E01E8 */
EntityStats g_rollStatsClassS[1] = {
    { 96, 0, 0, 0, 0, 0, 0, 0, 4, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E01F8 */
EntityStats g_koniStatsClassS[1] = {
    { 200, 7, 0, 0, 0, 32, 0, 0, 6, { 20 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0208 */
EntityStats g_balKaccheStatsClassS[6] = {
    { 100, 8, 12, 0, 0, 27, 0, 0, 0, { 20 }, 0, 0, { 0, 0, 0, 0 } },
    { 190, 8, 0, 0, 0, 38, 0, 0, 0, { 20 }, 0, 0, { 0, 0, 0, 0 } },
    { 110, 15, 18, 0, 0, 27, 0, 0, 0, { 20 }, 0, 0, { 0, 0, 0, 0 } },
    { 200, 21, 0, 0, 0, 42, 0, 0, 0, { 20 }, 0, 0, { 0, 0, 0, 0 } },
    { 200, 25, 15, 13, 7, 40, 0, 0, 22, { 80 }, 0, 0, { 0, 0, 0, 0 } },
    { 210, 25, 15, 13, 7, 44, 0, 0, 11, { 40 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0268 */
EntityStats g_shuStatsClassS[1] = {
    { 64, 8, 0, 0, 0, 0, 0, 0, 40, { 40 }, 125, 125, { 125, 0, 0, 0 } },
};

/* 0x800E0278 */
EntityStats g_blitzkriegStatsClassS[1] = {
    { 128, 16, 25, 8, 0, 0, 0, 0, 18, { 43 }, 35, 18, { 18, 10, 0, 0 } },
};

/* 0x800E0288 */
EntityStats g_midosuStatsClassS[2] = {
    { 130, 11, 18, 8, 0, 43, 0, 0, 64, { 20 }, 0, 0, { 0, 0, 0, 0 } },
    { 150, 15, 20, 22, 0, 45, 0, 0, 64, { 22 }, 40, 0, { 0, 0, 0, 0 } },
};

/* 0x800E02A8 */
EntityStats g_norieibiStatsClassS[4] = {
    { 192, 10, 19, 15, 0, 39, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 230, 12, 22, 18, 0, 42, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 8, 1, 2, 0, 0, 33, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 8, 1, 2, 0, 0, 33, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E02E8 */
EntityStats g_servbotMoleStatsClassS[1] = {
    { 80, 10, 12, 0, 0, 34, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E02F8 */
EntityStats g_mandomantalStatsClassS[1] = {
    { 255, 10, 15, 0, 0, 6, 0, 0, 128, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0308 */
EntityStats g_gemeinschaftStatsClassS[1] = {
    { 96, 13, 0, 0, 0, 0, 0, 0, 90, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0318 */
EntityStats g_gemeinschaftGlydeCarStatsClassS[1] = {
    { 80, 15, 6, 15, 0, 0, 0, 0, 50, { 50 }, 50, 50, { 50, 128, 0, 0 } },
};

/* 0x800E0328 */
EntityStats g_ganburiStatsClassS[1] = {
    { 200, 20, 20, 0, 7, 45, 0, 0, 150, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0338 */
EntityStats g_seraFirstFormStatsClassS[1] = {
    { 180, 30, 50, 100, 0, 0, 0, 0, 60, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0348 */
EntityStats g_snowRabbitStatsClassS[1] = {
    { 1, 0, 4, 0, 0, 50, 0, 0, 255, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0358 */
EntityStats g_harinStatsClassS[1] = {
    { 150, 15, 23, 0, 4, 43, 0, 0, 150, { 5 }, 10, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0368 */
EntityStats g_seraSecondFormStatsClassS[1] = {
    { 200, 50, 220, 80, 0, 0, 0, 0, 80, { 180 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0378 */
EntityStats g_stage00PropsStatsClassS[1] = {
    { 32, 32, 32, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0388 */
EntityStats g_miitanStatsClassS[1] = {
    { 40, 1, 30, 4, 0, 30, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0398 */
EntityStats g_bonneDracheStatsClassS[3] = {
    { 96, 3, 10, 0, 0, 38, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 96, 3, 10, 0, 0, 38, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 96, 3, 10, 0, 0, 38, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E03C8 */
EntityStats g_crabMineStatsClassS[1] = {
    { 128, 16, 0, 0, 0, 44, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E03D8 */
EntityStats g_slidingStonePillarStatsClassS[1] = {
    { 1, 16, 0, 0, 0, 5, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E03E8 */
EntityStats g_spinningPlatformStatsClassS[2] = {
    { 64, 16, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 64, 8, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0408 */
EntityStats g_glydeDracheStatsClassS[2] = {
    { 128, 4, 8, 0, 0, 34, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 200, 10, 15, 32, 0, 45, 33, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0428 */
EntityStats g_glowWallStatsClassS[1] = {
    { 1, 8, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0438 */
EntityStats g_skovorodStatsClassS[1] = {
    { 50, 1, 4, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0448 */
EntityStats g_muttiStatsClassS[1] = {
    { 128, 64, 10, 0, 0, 0, 0, 0, 21, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0458 */
EntityStats g_glydeBombStatsClassS[2] = {
    { 18, 25, 18, 0, 0, 1, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 19, 19, 19, 0, 0, 1, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0478 */
EntityStats g_glydeMissileStatsClassS[2] = {
    { 23, 30, 5, 30, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 32, 32, 4, 192, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0498 */
EntityStats g_crateStatsClassS[8] = {
    { 96, 16, 0, 0, 0, 1, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 128, 16, 1, 0, 0, 1, 0, 0, 16, { 4 }, 0, 0, { 0, 0, 0, 0 } },
    { 128, 16, 1, 0, 0, 1, 0, 0, 16, { 8 }, 0, 0, { 0, 0, 0, 0 } },
    { 128, 16, 1, 0, 0, 1, 0, 0, 16, { 4 }, 0, 0, { 0, 0, 0, 0 } },
    { 70, 0, 0, 0, 0, 1, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 70, 0, 0, 0, 0, 1, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 70, 0, 0, 0, 0, 1, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 128, 0, 0, 0, 0, 1, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0518 */
EntityStats g_otomarnStatsClassS[1] = {
    { 80, 3, 0, 0, 0, 32, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0528 */
EntityStats g_stalactiteStatsClassS[2] = {
    { 127, 15, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
    { 1, 20, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0548 */
EntityStats g_juunidStatsClassS[1] = {
    { 200, 25, 25, 25, 7, 26, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0558 */
EntityStats g_toyDuckStatsClassS[1] = {
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0568 */
EntityStats g_calincaTrainStatsClassS[1] = {
    { 35, 0, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0578 */
EntityStats g_ganburiLimbStatsClassS[1] = {
    { 50, 17, 0, 0, 7, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0588 */
EntityStats g_kimotomaFounderStatueStatsClassS[1] = {
    { 25, 18, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x800E0598 */
EntityStats g_gemeinschaftEnergyBallStatsClassS[1] = {
    { 0, 40, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0 } },
};
