#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FAAC8 */
int16_t g_quailbonPathDepth = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_quailbon_6_data[] = {
    {"DAT/ST31T.BIN", &g_quailbonPathDepth, sizeof(g_quailbonPathDepth)},
    {0},
};
