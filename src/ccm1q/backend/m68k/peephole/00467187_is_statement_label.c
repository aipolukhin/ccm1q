/* 00467187 is_statement_label (READ: _8/_9 + octal digits, length > 2) */
#include "ccm1q_raw.h"
int __cdecl is_statement_label(_BYTE *text, int length) __asm__("FUN_00467187");

int __cdecl is_statement_label(_BYTE *text, int length)
{
  int position; // [esp+Ch] [ebp-4h]

  if ( length <= 2 || *text != 95 || text[1] != 56 && text[1] != 57 )
    return 0;
  for ( position = 2; position < length; ++position )
  {
    if ( (char)text[position] < 48 || (char)text[position] > 55 )
      return 0;
  }
  return 1;
}
