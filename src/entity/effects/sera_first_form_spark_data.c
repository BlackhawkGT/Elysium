#include "state_tables.h"
#include "sera_first_form_sparks.h"

void SeraFirstFormSpark_Init(Model *self, uint8_t *sparks);
void SeraFirstFormSpark_DrawUntilDone(Model *self, uint8_t *sparks);

/* 0x800FB454 */
void (*g_seraFirstFormSparkStates[])(Model *self, uint8_t *sparks) = {
    SeraFirstFormSpark_Init,
    SeraFirstFormSpark_DrawUntilDone,
};

/* 0x800FB43C */
SeraFirstFormSparkSetting g_seraFirstFormSparkSettings[3] = {
    { 0x7F, 32, 32, 16, 256, 128 },
    { 0x3F, 16, 12, 4, 512, 384 },
    { 0x1F, 8, 32, 4, 1024, 384 },
};
