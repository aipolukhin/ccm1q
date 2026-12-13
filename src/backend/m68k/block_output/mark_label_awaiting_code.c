#include "compiler_abi.h"
void __cdecl mark_label_awaiting_code(int label_symbol);

void __cdecl mark_label_awaiting_code(int label_symbol)
{
  if ( label_symbol )
    *(unsigned int *)(label_symbol + 8) |= 0x2000u;
}
