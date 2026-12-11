/* 00495250. Dispatch a pager character to the alternate sink or stdout. */
#include "ccm1q_raw.h"
extern FILE pager_stdout __asm__("DAT_004b60a0");
extern int (*pager_byte_sink)(int) __asm__("DAT_004b5e8c");
extern int lib_fputc(int, FILE *) __asm__("_fputc");
int write_pager_byte(int character) __asm__("FUN_00495250");

int write_pager_byte(int character)
{
    return pager_byte_sink ? pager_byte_sink(character) : lib_fputc(character, &pager_stdout);
}
