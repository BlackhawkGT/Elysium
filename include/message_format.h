#ifndef MML2_MESSAGE_FORMAT_H
#define MML2_MESSAGE_FORMAT_H

#include "scalar_types.h"

int FormatMessageInteger(int value, signed char *out, int noPadding);
int FormatTimeText(int value, char *output, uint8_t mode);

#endif
