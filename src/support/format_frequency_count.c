/* Render a frequency, leaving the cell blank for 255. */
#include "compiler_abi.h"
extern int lib_sprintf(char *, const char *, ...);
char *__cdecl format_frequency_count(unsigned char, char *);

char *__cdecl format_frequency_count(unsigned char count, char *buffer)
{
    if (count == 255)
        lib_sprintf(buffer, "%7s", " ");
    else
        lib_sprintf(buffer, "%7ld", (long)count);
    return buffer;
}
