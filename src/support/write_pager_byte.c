/* Dispatch a pager character to the alternate sink or stdout. */
#include "compiler_abi.h"
extern FILE pager_stdout;
extern int (*pager_byte_sink)(int);
extern int lib_fputc(int, FILE *);
int write_pager_byte(int character);

int write_pager_byte(int character)
{
    return pager_byte_sink ? pager_byte_sink(character) : lib_fputc(character, &pager_stdout);
}
