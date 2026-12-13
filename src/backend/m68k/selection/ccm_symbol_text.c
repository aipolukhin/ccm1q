/* Mark a symbol as referenced and return its recorded name or generated label. */
#include "compiler_abi.h"
#include "symbol_kinds.h"

unsigned int gensym_stmt(unsigned int);
unsigned char *gensym(unsigned int);

unsigned char *ccm_symbol_text(int symbol_address)
{
  SdsSymbol *symbol = (SdsSymbol *)symbol_address;
  symbol->flags |= SDS_SYMBOL_REFERENCED;
  if (!symbol->generated_label)
    return (unsigned char *)symbol->name;
  if (symbol->flags & SDS_SYMBOL_SOURCE_LABEL)
    return (unsigned char *)gensym_stmt(symbol->generated_label);
  return gensym(symbol->generated_label);
}
