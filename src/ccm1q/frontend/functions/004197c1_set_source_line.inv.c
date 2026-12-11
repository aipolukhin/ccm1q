/* Inverse of set_source_line (004197c1), from its code: the current line DAT_004a29c8 and
   the character line DAT_004a29cc set to the argument, the value it.  So both words
   before are lost (any); the value, the argument and both words now are one line
   (inv_set_source_line_holds: 1 when they are, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int current_line_set_source __asm__("DAT_004a29c8");
extern int char_line_set_source __asm__("DAT_004a29cc");
int inv_set_source_line_holds(int line, int value)
{
  return value == line && current_line_set_source == line && char_line_set_source == line;
}
