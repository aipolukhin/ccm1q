/* 004197ac source_char_line (READ: returns DAT_004a29cc, the line of the character last read (004197dc sets it from the current line DAT_004a29c8)) */
#include "ccm1q_raw.h"
extern int ccm1q_ref_004a29cc __asm__("DAT_004a29cc");
int source_char_line() __asm__("FUN_004197ac");

int source_char_line()
{
  return ccm1q_ref_004a29cc;
}
