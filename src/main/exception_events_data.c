#include "main_exception_display.h"

/* 0x80078BC0 */
/* The exception names, then the texts of the exception screen. */
char g_exceptionNameInt[4] = "INT";
char g_exceptionNameMod[4] = "MOD";
char g_exceptionNameTlbl[8] = "TLBL";
char g_exceptionNameTlbs[8] = "TLBS";
char g_exceptionNameAdel[8] = "ADEL";
char g_exceptionNameAdes[8] = "ADES";
char g_exceptionNameIbe[4] = "IBE";
char g_exceptionNameDbe[4] = "DBE";
char g_exceptionNameSys[4] = "SYS";
char g_exceptionNameBp[4] = "BP";
char g_exceptionNameRi[4] = "RI";
char g_exceptionNameCpu[4] = "CPU";
char g_exceptionNameOv[4] = "OV";
char g_exceptionNameReserved1[4] = "?1";
char g_exceptionNameReserved2[4] = "?2";
char g_exceptionNameReserved3[4] = "?3";
char g_divideOverflowText[16] = "0x80000000 / -1";
char g_divideByZeroText[16] = "0x???????? / 0";
char g_exceptionTitleFormat[16] = "EXCEPTION=%s";
char g_exceptionCauseLabel[8] = "CAUS=";
char g_exceptionStatusLabel[4] = "SR=";
char g_exceptionLoLabel[8] = "MDLO=";
char g_exceptionHiLabel[8] = "MDHI=";
char g_exceptionEpcLabel[8] = "EPC=";
char g_exceptionRaLabel[4] = "RA=";
char g_exceptionFpLabel[4] = "FP=";
char g_exceptionSpLabel[4] = "SP=";
char g_exceptionGpLabel[4] = "GP=";
char g_exceptionK1Label[4] = "K1=";
char g_exceptionK0Label[4] = "K0=";
char g_exceptionT9Label[4] = "T9=";
char g_exceptionT8Label[4] = "T8=";
char g_exceptionS7Label[4] = "S7=";
char g_exceptionS6Label[4] = "S6=";
char g_exceptionS5Label[4] = "S5=";
char g_exceptionS4Label[4] = "S4=";
char g_exceptionS3Label[4] = "S3=";
char g_exceptionS2Label[4] = "S2=";
char g_exceptionS1Label[4] = "S1=";
char g_exceptionS0Label[4] = "S0=";
char g_exceptionT7Label[4] = "T7=";
char g_exceptionT6Label[4] = "T6=";
char g_exceptionT5Label[4] = "T5=";
char g_exceptionT4Label[4] = "T4=";
char g_exceptionT3Label[4] = "T3=";
char g_exceptionT2Label[4] = "T2=";
char g_exceptionT1Label[4] = "T1=";
char g_exceptionT0Label[4] = "T0=";
char g_exceptionA3Label[4] = "A3=";
char g_exceptionA2Label[4] = "A2=";
char g_exceptionA1Label[4] = "A1=";
char g_exceptionA0Label[4] = "A0=";
char g_exceptionV1Label[4] = "V1=";
char g_exceptionV0Label[4] = "V0=";
char g_exceptionAtLabel[4] = "AT=";
char g_exceptionZeroLabel[8] = "ZERO=";
char g_exceptionWordFormat[8] = "%08x";

/* 0x80010000 */
/* The name of each exception cause. */
ExceptionNameTable g_exceptionNames = { {
    g_exceptionNameInt,
    g_exceptionNameMod,
    g_exceptionNameTlbl,
    g_exceptionNameTlbs,
    g_exceptionNameAdel,
    g_exceptionNameAdes,
    g_exceptionNameIbe,
    g_exceptionNameDbe,
    g_exceptionNameSys,
    g_exceptionNameBp,
    g_exceptionNameRi,
    g_exceptionNameCpu,
    g_exceptionNameOv,
    g_exceptionNameReserved1,
    g_exceptionNameReserved2,
    g_exceptionNameReserved3,
} };

/* 0x80067E88 */
/* The texts of the exception screen. x is in 8-pixel steps and y is a text row. */
ExceptionDisplayLabel g_exceptionDisplayLabels[40] = {
    { 2, 4, 0, 0, g_exceptionZeroLabel },    { 4, 5, 0, 0, g_exceptionAtLabel },
    { 4, 6, 0, 0, g_exceptionV0Label },      { 4, 7, 0, 0, g_exceptionV1Label },
    { 4, 8, 0, 0, g_exceptionA0Label },      { 4, 9, 0, 0, g_exceptionA1Label },
    { 4, 10, 0, 0, g_exceptionA2Label },     { 4, 11, 0, 0, g_exceptionA3Label },
    { 4, 12, 0, 0, g_exceptionT0Label },     { 4, 13, 0, 0, g_exceptionT1Label },
    { 4, 14, 0, 0, g_exceptionT2Label },     { 4, 15, 0, 0, g_exceptionT3Label },
    { 4, 16, 0, 0, g_exceptionT4Label },     { 4, 17, 0, 0, g_exceptionT5Label },
    { 4, 18, 0, 0, g_exceptionT6Label },     { 4, 19, 0, 0, g_exceptionT7Label },
    { 4, 20, 0, 0, g_exceptionS0Label },     { 4, 21, 0, 0, g_exceptionS1Label },
    { 4, 22, 0, 0, g_exceptionS2Label },     { 4, 23, 0, 0, g_exceptionS3Label },
    { 24, 4, 0, 0, g_exceptionS4Label },     { 24, 5, 0, 0, g_exceptionS5Label },
    { 24, 6, 0, 0, g_exceptionS6Label },     { 24, 7, 0, 0, g_exceptionS7Label },
    { 24, 8, 0, 0, g_exceptionT8Label },     { 24, 9, 0, 0, g_exceptionT9Label },
    { 24, 10, 0, 0, g_exceptionK0Label },    { 24, 11, 0, 0, g_exceptionK1Label },
    { 24, 12, 0, 0, g_exceptionGpLabel },    { 24, 13, 0, 0, g_exceptionSpLabel },
    { 24, 14, 0, 0, g_exceptionFpLabel },    { 24, 15, 0, 0, g_exceptionRaLabel },
    { 23, 16, 0, 0, g_exceptionEpcLabel },   { 22, 17, 0, 0, g_exceptionHiLabel },
    { 22, 18, 0, 0, g_exceptionLoLabel },    { 24, 19, 0, 0, g_exceptionStatusLabel },
    { 22, 20, 0, 0, g_exceptionCauseLabel }, { 2, 2, 0, 0, g_exceptionTitleFormat },
    { 2, 3, 0, 0, g_divideByZeroText },      { 2, 3, 0, 0, g_divideOverflowText },
};

/* 0x80078FA4 */
signed char g_debugTextPage = 0;
