/* Render the signed one-byte symbol class in hexadecimal. */
#include "compiler_abi.h"
extern int lib_sprintf(char *, const char *, ...);
char *format_dump_symbol_class(char *, char);

char *format_dump_symbol_class(char *buffer, char symbol_class)
{
    lib_sprintf(buffer, "0x%x", (unsigned int)(int)symbol_class);
    return buffer;
}
