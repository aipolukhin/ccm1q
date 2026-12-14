/* Mark a symbol as referenced and return its recorded name or generated label. */
#include "label_text.h"
#include "symbol_kinds.h"

char *ccm_symbol_text(SdsSymbol *symbol)
{
  symbol->flags |= SDS_SYMBOL_REFERENCED;
  if (!symbol->generated_label)
    return symbol->name;
  if (symbol->flags & SDS_SYMBOL_SOURCE_LABEL)
    return format_statement_label(symbol->generated_label);
  return format_internal_label(symbol->generated_label);
}
