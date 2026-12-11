/* 004145e0 clear_flag_40 (READ: the flags given without bit 0x40 (statement: before a label and a default)) */
#include "ccm1q_raw.h"
unsigned int __cdecl clear_flag_40(int statement_flags) __asm__("FUN_004145e0");

unsigned int __cdecl clear_flag_40(int statement_flags)
{
  return statement_flags & 0xFFFFFFBF;
}
