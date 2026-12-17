#ifndef MML2_MESSAGE_CALLBACK_TABLES_H
#define MML2_MESSAGE_CALLBACK_TABLES_H

#include "message_data.h"
#include "scalar_types.h"
#include "state_tables.h"

extern uint32_t (*g_messageScriptCommands[76])();
extern MessageWindowHandler g_messageDrawCommands[76];

#endif
