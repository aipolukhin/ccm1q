/* 00472919. Render the signed one-byte symbol class in hexadecimal. */
#include "ccm1q_raw.h"
extern int lib_sprintf(char *, const char *, ...) __asm__("_sprintf");
char *__cdecl format_dump_symbol_class(char *, char) __asm__("FUN_00472919");

char *__cdecl format_dump_symbol_class(char *buffer, char symbol_class)
{
    lib_sprintf(buffer, "0x%x", (unsigned int)(int)symbol_class);
    return buffer;
}
