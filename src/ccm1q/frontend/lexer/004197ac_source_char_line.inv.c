/* Inverse of source_char_line (004197ac), from its code: the value the word DAT_004a29cc
   (the line of the character last read).  So the value is that word: 1 when it is, 0
   not. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int char_line_source __asm__("DAT_004a29cc");
int inv_source_char_line_holds(int value)
{
  return value == char_line_source;
}
