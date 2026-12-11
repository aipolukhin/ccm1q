/* 00485ab2 reads the integer-kind flag for the base type nibble. */
#include "ccm1q_raw.h"

extern char integer_kinds[] __asm__("DAT_004bb8b0");
int __cdecl integer_kind_flag(char kind) __asm__("FUN_00485ab2");

int __cdecl integer_kind_flag(char kind)
{
    return integer_kinds[(unsigned char)kind & 15];
}
