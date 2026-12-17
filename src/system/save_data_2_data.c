#include "save_summary.h"

#if MML2_REGION_JP
/* 0x800F0130 in DAT/ST04T.BIN */
SaveSummaryText g_saveSummaryText = { {
    /* "DASH2[" */
    "\x82\x63\x82\x60\x82\x72\x82\x67\x82\x51\x81\x6D",
    /* "*]**:**:**", where the save number and play time go */
    "\x81\x96\x81\x6E\x81\x96\x81\x96\x81\x46\x81\x96\x81\x96\x81\x46\x81\x96\x81\x96",
    "\x81\x40\x81\x60",
    /* the place name goes here */
    "\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40",
} };

/* 0x800F0174 in DAT/ST04T.BIN; one name per g_saveLocationAreas entry */
char g_saveLocationNames[25][SAVE_LOCATION_NAME_SIZE] = {
    /* Flutter */
    "\x83\x74\x83\x89\x83\x62\x83\x5E\x81\x5B\x8D\x86",
    /* Sulphur-Bottom */
    "\x83\x54\x83\x8B\x83\x74\x83\x40\x81\x5B\x83\x7B\x83\x67\x83\x80\x8D\x86",
    /* Yosyonke Pad */
    "\x83\x88\x81\x5B\x83\x56\x83\x87\x83\x93\x83\x4A\x82\xCC\x8A\x58\x94\xAD\x92\x85\x8F\xEA",
    /* Yosyonke Gallery */
    "\x83\x88\x81\x5B\x83\x56\x83\x87\x83\x93\x83\x4A\x82\xCC\x8A\x58\x8B\xB3\x89\xEF",
    /* Forbidden Island */
    "\x8B\xD6\x92\x66\x82\xCC\x92\x6E",
    /* Manda Pad */
    "\x83\x7D\x83\x93\x83\x5F\x93\x87\x94\xAD\x92\x85\x8F\xEA",
    /* Pokte Ruins */
    "\x83\x7C\x83\x4E\x83\x65\x82\xCC\x91\xBA\x88\xE2\x90\xD5\x83\x68\x81\x5B\x83\x80",
    /* Nino Pad */
    "\x83\x6A\x81\x5B\x83\x6D\x93\x87\x94\xF2\x8B\xF3\x91\x44\x83\x68\x83\x62\x83\x4E",
    /* Nino Platform */
    "\x83\x6A\x81\x5B\x83\x6D\x93\x87\x96\x68\x89\x71\x8E\x7B\x90\xDD",
    /* Ruminoa City */
    "\x83\x8B\x83\x7E\x83\x6D\x83\x41\x82\xCC\x8A\x58",
    /* Glyde Base Gate */
    "\x83\x4F\x83\x89\x83\x43\x83\x68\x97\x76\x8D\xC7\x91\x4F",
    /* Carlbania */
    "\x83\x4A\x83\x8B\x83\x6F\x83\x6A\x83\x41\x93\x87",
    /* Kimotoma City */
    "\x83\x4C\x83\x82\x83\x67\x83\x7D\x82\xCC\x8A\x58",
    /* Kimotoma Pad */
    "\x83\x4C\x83\x82\x83\x67\x83\x7D\x82\xCC\x8A\x58\x94\xAD\x92\x85\x8F\xEA",
    /* Kimotoma Ruins */
    "\x83\x4C\x83\x82\x83\x67\x83\x7D\x82\xCC\x8A\x58\x88\xE2\x90\xD5\x83\x51\x81\x5B\x83\x67",
    /* Saul Kada */
    "\x83\x54\x83\x45\x83\x8B\x81\x45\x83\x4A\x83\x5F\x93\x87",
    /* Manda Ruins */
    "\x83\x7D\x83\x93\x83\x5F\x93\x87\x82\xCC\x88\xE2\x90\xD5",
    /* Nino Ruins */
    "\x83\x6A\x81\x5B\x83\x6D\x93\x87\x82\xCC\x88\xE2\x90\xD5",
    /* Saul Kada Ruins */
    "\x83\x54\x83\x45\x83\x8B\x81\x45\x83\x4A\x83\x5F\x93\x87\x82\xCC\x88\xE2\x90\xD5",
    /* Calinca Ruins */
    "\x83\x4A\x83\x8A\x83\x93\x83\x4A\x91\xE5\x97\xA4\x82\xCC\x88\xE2\x90\xD5",
    /* Elysium Pad */
    "\x83\x77\x83\x75\x83\x93\x83\x56\x83\x83\x83\x67\x83\x8B\x83\x78\x83\x43",
    /* Elysium */
    "\x83\x77\x83\x75\x83\x93",
    /* Master's Room */
    "\x83\x7D\x83\x58\x83\x5E\x81\x5B\x83\x8B\x81\x5B\x83\x80",
    /* Forbidden Island */
    "\x8B\xD6\x92\x66\x82\xCC\x92\x6E",
    /* Kimotoma City */
    "\x83\x4C\x83\x82\x83\x67\x83\x7D\x82\xCC\x8A\x58",
};
#else
/* 0x800F0008 in DAT/ST04T.BIN */
SaveSummaryText g_saveSummaryText = { {
    /* "MEGAMAN LEGENDS2[" */
    "\x82\x6C\x82\x64\x82\x66\x82\x60\x82\x6C\x82\x60\x82\x6D\x81\x40\x82\x6B\x82\x64\x82\x66\x82\x64\x82\x6D\x82\x63\x82\x72\x82\x51\x81\x6D",
    /* "*]**:**:**", where the save number and play time go */
    "\x81\x96\x81\x6E\x81\x96\x81\x96\x81\x46\x81\x96\x81\x96\x81\x46\x81\x96\x81\x96",
    "\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40",
} };

/* 0x800F004C in DAT/ST04T.BIN; one name per g_saveLocationAreas entry */
char g_saveLocationNames[25][SAVE_LOCATION_NAME_SIZE] = {
    /* Flutter */
    "\x82\x65\x82\x8C\x82\x95\x82\x94\x82\x94\x82\x85\x82\x92",
    /* Sulphur-Bottom */
    "\x82\x72\x82\x95\x82\x8C\x82\x90\x82\x88\x82\x95\x82\x92\x81\x7C\x82\x61\x82\x8F\x82\x94\x82\x94\x82\x8F\x82\x8D",
    /* Yosyonke Pad */
    "\x82\x78\x82\x8F\x82\x93\x82\x99\x82\x8F\x82\x8E\x82\x8B\x82\x85\x81\x51\x82\x6F\x82\x81\x82\x84",
    /* Yosyonke Gallery */
    "\x82\x78\x82\x8F\x82\x93\x82\x99\x82\x8F\x82\x8E\x82\x8B\x82\x85\x82\x66\x82\x81\x82\x8C\x82\x8C\x82\x85\x82\x92\x82\x99",
    /* Forbidden Island */
    "\x82\x65\x82\x8F\x82\x92\x82\x82\x82\x89\x82\x84\x82\x84\x82\x85\x82\x8E\x82\x68\x82\x93\x82\x8C\x82\x81\x82\x8E\x82\x84",
    /* Manda Pad */
    "\x82\x6C\x82\x81\x82\x8E\x82\x84\x82\x81\x81\x51\x82\x6F\x82\x81\x82\x84",
    /* Pokte Ruins */
    "\x82\x6F\x82\x8F\x82\x8B\x82\x94\x82\x85\x81\x51\x82\x71\x82\x95\x82\x89\x82\x8E\x82\x93",
    /* Nino Pad */
    "\x82\x6D\x82\x89\x82\x8E\x82\x8F\x81\x51\x82\x6F\x82\x81\x82\x84",
    /* Nino Platform */
    "\x82\x6D\x82\x89\x82\x8E\x82\x8F\x81\x51\x82\x6F\x82\x8C\x82\x81\x82\x94\x82\x86\x82\x8F\x82\x92\x82\x8D",
    /* Ruminoa City */
    "\x82\x71\x82\x95\x82\x8D\x82\x89\x82\x8E\x82\x8F\x82\x81\x81\x51\x82\x62\x82\x89\x82\x94\x82\x99",
    /* Glyde Base Gate */
    "\x82\x66\x82\x8C\x82\x99\x82\x84\x82\x85\x81\x51\x82\x61\x82\x81\x82\x93\x82\x85\x81\x51\x82\x66\x82\x81\x82\x94\x82\x85",
    /* Carlbania */
    "\x82\x62\x82\x81\x82\x92\x82\x8C\x82\x82\x82\x81\x82\x8E\x82\x89\x82\x81",
    /* Kimotoma City */
    "\x82\x6A\x82\x89\x82\x8D\x82\x8F\x82\x94\x82\x8F\x82\x8D\x82\x81\x81\x51\x82\x62\x82\x89\x82\x94\x82\x99",
    /* Kimotoma Pad */
    "\x82\x6A\x82\x89\x82\x8D\x82\x8F\x82\x94\x82\x8F\x82\x8D\x82\x81\x81\x51\x82\x6F\x82\x81\x82\x84",
    /* Kimotoma Ruins */
    "\x82\x6A\x82\x89\x82\x8D\x82\x8F\x82\x94\x82\x8F\x82\x8D\x82\x81\x81\x51\x82\x71\x82\x95\x82\x89\x82\x8E\x82\x93",
    /* Saul Kada */
    "\x82\x72\x82\x81\x82\x95\x82\x8C\x81\x51\x82\x6A\x82\x81\x82\x84\x82\x81",
    /* Manda Ruins */
    "\x82\x6C\x82\x81\x82\x8E\x82\x84\x82\x81\x81\x51\x82\x71\x82\x95\x82\x89\x82\x8E\x82\x93",
    /* Nino Ruins */
    "\x82\x6D\x82\x89\x82\x8E\x82\x8F\x81\x51\x82\x71\x82\x95\x82\x89\x82\x8E\x82\x93",
    /* Saul Kada Ruins */
    "\x82\x72\x82\x81\x82\x95\x82\x8C\x81\x51\x82\x6A\x82\x81\x82\x84\x82\x81\x81\x51\x82\x71\x82\x95\x82\x89\x82\x8E\x82\x93",
    /* Calinca Ruins */
    "\x82\x62\x82\x81\x82\x8C\x82\x89\x82\x8E\x82\x83\x82\x81\x81\x51\x82\x71\x82\x95\x82\x89\x82\x8E\x82\x93",
    /* Elysium Pad */
    "\x82\x64\x82\x8C\x82\x99\x82\x93\x82\x89\x82\x95\x82\x8D\x81\x51\x82\x6F\x82\x81\x82\x84",
    /* Elysium */
    "\x82\x64\x82\x8C\x82\x99\x82\x93\x82\x89\x82\x95\x82\x8D",
    /* Master's Room */
    "\x82\x6C\x82\x81\x82\x93\x82\x94\x82\x85\x82\x92\x81\x66\x82\x93\x81\x51\x82\x71\x82\x8F\x82\x8F\x82\x8D",
    /* Forbidden Island */
    "\x82\x65\x82\x8F\x82\x92\x82\x82\x82\x89\x82\x84\x82\x84\x82\x85\x82\x8E\x82\x68\x82\x93\x82\x8C\x82\x81\x82\x8E\x82\x84",
    /* Kimotoma City */
    "\x82\x6A\x82\x89\x82\x8D\x82\x8F\x82\x94\x82\x8F\x82\x8D\x82\x81\x81\x51\x82\x62\x82\x89\x82\x94\x82\x99",
};
#endif

/* The tables a load of their file puts back */
const FileTable g_fileTables_system_save_data_2_data[] = {
    {"DAT/ST04T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST04T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST08T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST08T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST0BT.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST0BT.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST1001T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST1001T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST10T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST10T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST14T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST14T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST1703T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST1703T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST1704T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST1704T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST1706T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST1706T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST17T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST17T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST1902T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST1902T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST19T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST19T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST1D01T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST1D01T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST1DT.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST1DT.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST1F01T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST1F01T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST1F02T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST1F02T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST1FT.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST1FT.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST23T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST23T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST24T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST24T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST26T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST26T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST2901T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST2901T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST29T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST29T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST2FT.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST2FT.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST3501T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST3501T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST35T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST35T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST3C01T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST3C01T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST3CT.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST3CT.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST3FT.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST3FT.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST40T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST40T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST48T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST48T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST4CT.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST4CT.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST54T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST54T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {"DAT/ST56T.BIN", (void *)&g_saveLocationNames, sizeof(g_saveLocationNames)},
    {"DAT/ST56T.BIN", (void *)&g_saveSummaryText, sizeof(g_saveSummaryText)},
    {0},
};
