#include "compiler_abi.h"

void mark_label_awaiting_code(int label_symbol)
{
  if ( label_symbol )
    *(unsigned int *)(label_symbol + 8) |= 0x2000u;
}
