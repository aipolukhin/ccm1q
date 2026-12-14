#include "compiler_abi.h"
#include "flow_labels.h"
#include "symbol_lookup.h"
#include "symbol_kinds.h"

extern char anonymous_source_label_name[4];
extern int token_position;
extern char labels_used;

SdsSymbol *new_label_symbol(int symbol_class)
{
  char *name = symbol_class == SDS_SYMBOL_SWITCH_SELECTOR_MARKER ? anonymous_source_label_name : 0;
  SdsSymbol *symbol = ccm_create_internal_symbol(name, symbol_class, 0);
  symbol->generated_label = 0;
  if ( symbol_class != SDS_SYMBOL_INTERNAL_BRANCH_LABEL )
  {
    symbol->label_source_position = token_position;
    labels_used = 1;
  }
  return symbol;
}
