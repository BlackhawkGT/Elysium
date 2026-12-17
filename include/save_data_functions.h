#ifndef MML2_SAVE_DATA_FUNCTIONS_H
#define MML2_SAVE_DATA_FUNCTIONS_H

#include "save_data.h"

typedef union SaveDataStorage {
    SaveData save;
    uint32_t words[0x300];
} SaveDataStorage;

void ComputeBlockChecksums(SaveData *save);
int VerifySaveChecksum(SaveData *save, int headerOnly);
void LoadGameProgress(int restore);
void PackSaveData(SaveData *save);
void FillSaveSlotSummary(uint8_t slot, SaveData *save, uint32_t time, int fromSave);

#endif
