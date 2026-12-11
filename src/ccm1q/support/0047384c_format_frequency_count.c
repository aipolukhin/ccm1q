/* 0047384c. Render a frequency, leaving the cell blank for 255. */
#include "ccm1q_raw.h"
extern int lib_sprintf(char *, const char *, ...) __asm__("_sprintf");
char *__cdecl format_frequency_count(unsigned char, char *) __asm__("FUN_0047384c");

char *__cdecl format_frequency_count(unsigned char count, char *buffer)
{
    if (count == 255)
        lib_sprintf(buffer, "%7s", " ");
    else
        lib_sprintf(buffer, "%7ld", (long)count);
    return buffer;
}
