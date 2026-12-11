/* 0044926d mark_label_awaiting_code (READ: genblk: the label awaiting code flagged 0x2000) */
#include "ccm1q_raw.h"
void __cdecl mark_label_awaiting_code(int label_symbol) __asm__("FUN_0044926d");

void __cdecl mark_label_awaiting_code(int label_symbol)
{
  if ( label_symbol )
    *(_DWORD *)(label_symbol + 8) |= 0x2000u;
}
