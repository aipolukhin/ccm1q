#include "compiler_abi.h"
#include "symbol_kinds.h"

void mark_label_awaiting_code(SdsSymbol *label_symbol)
{
  if ( label_symbol )
    label_symbol->flags |= SDS_SOURCE_LABEL_AWAITING_CODE;
}
