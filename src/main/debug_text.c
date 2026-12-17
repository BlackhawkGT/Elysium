#include "debug_font.h"
#include "debug_text.h"
#include "game_globals.h"
#include "main_debug_dump.h"
#include "main_hardware.h"
#include "stdarg.h"
#include "main_draw_commands.h"

/* 0x80016CE0 */
void PrintDebugText(uint32_t position, const char *format, ...)
{
    va_list arguments;
    uint32_t flags;
    int width;
    int number;
    char character;
    const char *string;

    if (g_screenWipeActive == 0 && (g_debugTextPage == 0 || g_debugTextPage == g_selectedDebugTextPage) &&
        g_debugTextEnd < &g_debugTextBuffer[1180]) {
        /* x in bits 0-8, y in bits 9-17, color in bits 18-20. */
        *g_debugTextEnd++ = (position & 0x100) >> 8;
        *g_debugTextEnd++ = position;
        *g_debugTextEnd++ = ((position >> 9) & 0x100) >> 8;
        *g_debugTextEnd++ = position >> 9;
        *g_debugTextEnd++ = (position >> 18) & 7;
        flags = 0;
        va_start(arguments, format);
        while (*format != 0) {
            character = *format;
            if (character == '%') {
                format++;
                switch (*format++) {
                    case '-':
                        flags |= DEBUG_NUMBER_LEFT;
                        break;
                    /* A sign character goes in bits 4-11. */
                    case '+':
                        flags |= '+' << 4;
                        break;
                    case ' ':
                        flags |= ' ' << 4;
                        break;
                    case '0':
                        flags |= DEBUG_NUMBER_ZERO_PAD;
                        break;
                    case '%':
                        *g_debugTextEnd++ = '%';
                        continue;
                    default:
                        format--;
                        break;
                }
                if (*format >= '0' && *format <= '9') {
                    width = 0;
                    while (*format >= '0' && *format <= '9') {
                        width *= 10;
                        width += *format - '0';
                        format++;
                    }
                } else {
                    width = -1;
                    if (*format == '*') {
                        width = va_arg(arguments, int);
                        format++;
                    } else {
                        flags &= ~DEBUG_NUMBER_LEFT;
                    }
                }
                if (*format++ == 'l') {
                    flags |= DEBUG_NUMBER_LONG;
                } else {
                    format--;
                }
                switch (*format++) {
                    case 'X':
                    case 'x':
                        flags &= ~(DEBUG_NUMBER_SIGNED | 0xff0u);
                        if (flags & DEBUG_NUMBER_LONG) {
                            number = va_arg(arguments, unsigned long);
                        } else {
                            number = va_arg(arguments, unsigned int);
                        }
                        g_debugTextEnd += FormatDebugNumber(flags | 15, number, g_debugTextEnd, width);
                        break;
                    case 'd':
                    case 'i':
                        flags |= DEBUG_NUMBER_SIGNED;
                        if (flags & DEBUG_NUMBER_LONG) {
                            number = va_arg(arguments, long);
                        } else {
                            number = va_arg(arguments, int);
                        }
                        if (number < 0) {
                            flags &= ~0xff0u;
                            flags |= '-' << 4;
                        }
                        g_debugTextEnd += FormatDebugNumber(flags | 9, number, g_debugTextEnd, width);
                        break;
                    case 'u':
                        if (flags & DEBUG_NUMBER_LONG) {
                            number = va_arg(arguments, unsigned long);
                        } else {
                            number = va_arg(arguments, unsigned int);
                        }
                        g_debugTextEnd += FormatDebugNumber(flags | 9, number, g_debugTextEnd, width);
                        break;
                    case 'o':
                        flags &= ~(DEBUG_NUMBER_SIGNED | 0xff0u);
                        if (flags & DEBUG_NUMBER_LONG) {
                            number = va_arg(arguments, unsigned long);
                        } else {
                            number = va_arg(arguments, unsigned int);
                        }
                        g_debugTextEnd += FormatDebugNumber(flags | 7, number, g_debugTextEnd, width);
                        break;
                    case 'b':
                        flags &= ~(DEBUG_NUMBER_SIGNED | 0xff0u);
                        if (flags & DEBUG_NUMBER_LONG) {
                            number = va_arg(arguments, unsigned long);
                        } else {
                            number = va_arg(arguments, unsigned int);
                        }
                        g_debugTextEnd += FormatDebugNumber(flags | 1, number, g_debugTextEnd, width);
                        break;
                    case 'c':
                        *g_debugTextEnd++ = va_arg(arguments, int);
                        break;
                    case 's':
                        string = va_arg(arguments, const char *);
                        while ((*g_debugTextEnd++ = *string++) != 0 && width-- > 0U) {}
                        g_debugTextEnd--;
                        while (width-- > 0) {
                            *g_debugTextEnd++ = ' ';
                        }
                        break;
                    default:
                        format--;
                        break;
                }
                flags = 0;
            } else {
                if (character == '$') {
                    if (format[1] == '$') {
                        format++;
                        *g_debugTextEnd++ = '$';
                    } else if ((uint8_t)(format[1] - 'A') < 28) {
                        /* $A to $\ pick the extra glyphs from 0x7F up. */
                        format++;
                        *g_debugTextEnd++ = *format + 0x3e;
                    }
                } else {
                    *g_debugTextEnd++ = character;
                }
                format++;
            }
        }
        *g_debugTextEnd++ = 0;
        va_end(arguments);
    }
}
