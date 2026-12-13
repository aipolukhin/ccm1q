#include "compiler_abi.h"
#include "symbol_kinds.h"

unsigned int *ccm_create_internal_symbol(unsigned int *, char *Source, char, int);
extern char anonymous_valued_label_name[4];
extern int token_position;
extern char labels_used;
int new_valued_label_symbol(int label_value, int symbol_class)
{
  SdsSymbol *symbol;

  ccm_create_internal_symbol((unsigned int *)&symbol,
                             symbol_class == SDS_SYMBOL_SWITCH_SELECTOR_MARKER ? anonymous_valued_label_name : 0,
                             symbol_class, 0);
  symbol->generated_label = label_value;
  symbol->label_source_position = token_position;
  labels_used = 1;
  return (int)symbol;
}
