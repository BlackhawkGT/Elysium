#include "message_data.h"
#include "message_script_encoding.h"
#include "state_tables.h"

/* JP 0x801E21D4; US 0x801E23C8 */
/* A one-line message script: the offset of its line, then "00/00" with the slash as 0x4B, and the end code FB 1F.
   The item page writes the count and capacity digits before drawing it. */
/* clang-format off */
ItemCountText g_itemCountText = {
    { 0x02, 0x00, 0x00, 0x00, 0x4b, 0x00, 0x00, MESSAGE_COMMAND, MSGCMD_FINISH_INSERTED_TEXT, 0x00, 0x00, 0x00 }
};
/* clang-format on */

/* The tables a load of their file puts back */
const FileTable g_fileTables_menu_items_page_data[] = {
    {"COMMON/SUBSCN.BIN", &g_itemCountText, sizeof(g_itemCountText)},
    {0},
};
