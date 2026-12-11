/* 00418b60 next_option_string (READ: the options buffer cursor DAT_004a27a0: its string (none when empty) given, the cursor past its end) */
#include "ccm1q_raw.h"
extern int option_cursor __asm__("DAT_004a27a0");
int next_option_string() __asm__("FUN_00418b60");

int next_option_string()
{
  int option; // [esp+Ch] [ebp-4h]

  if ( *(_BYTE *)option_cursor )
    option = option_cursor;
  else
    option = 0;
  while ( *(_BYTE *)option_cursor )
    ++option_cursor;
  ++option_cursor;
  return option;
}
