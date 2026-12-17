#include "scalar_types.h"
#include "state_tables.h"

/* 0x80069310 */
/* Where each sound bank starts in sound RAM. */
uint32_t g_soundBankSpuAddresses[5] = {
    0x1010, 0x57010, 0x57010, 0x22010, 0x27010,
};
