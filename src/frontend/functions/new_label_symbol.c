#include "compiler_abi.h"
#include "symbol_kinds.h"

unsigned int *ccm_create_internal_symbol(unsigned int *output, char *name, char kind, int flags);
extern char anonymous_source_label_name[4];
extern int token_position;
extern char labels_used;

int new_label_symbol(int symbol_class)
{
  unsigned int address;
  char *name = symbol_class == SDS_SYMBOL_SWITCH_SELECTOR_MARKER ? anonymous_source_label_name : 0;
  SdsSymbol *symbol = (SdsSymbol *)*ccm_create_internal_symbol(&address, name, symbol_class, 0);
  symbol->generated_label = 0;
  if ( symbol_class != SDS_SYMBOL_INTERNAL_BRANCH_LABEL )
  {
    symbol->label_source_position = token_position;
    labels_used = 1;
  }
  return (int)address;
}
