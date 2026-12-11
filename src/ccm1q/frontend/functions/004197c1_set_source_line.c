/* 004197c1 set_source_line (READ: the current line DAT_004a29c8 and the character line DAT_004a29cc set to the value) */
#include "ccm1q_raw.h"
extern int current_source_line __asm__("DAT_004a29c8");
extern int current_character_line __asm__("DAT_004a29cc");
int __cdecl set_source_line(int line_number) __asm__("FUN_004197c1");

int __cdecl set_source_line(int line_number)
{
  current_source_line = line_number;
  current_character_line = line_number;
  return line_number;
}
