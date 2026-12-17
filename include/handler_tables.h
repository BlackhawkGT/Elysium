#ifndef MML2_HANDLER_TABLES_H
#define MML2_HANDLER_TABLES_H

#include "scalar_types.h"

typedef void (*Handler)();
/* The same for tables whose functions return a value the caller uses. */
typedef int (*IntHandler)();

#endif
