#include "compiler_abi.h"
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *, char *Source, char, int);
extern char anonymous_valued_label_name[4];
extern int token_position;
extern char labels_used;
int __cdecl new_valued_label_symbol(int label_value, int symbol_class);

int __cdecl new_valued_label_symbol(int label_value, int symbol_class)
{
  int symbol;
  int symbol_out;

  symbol = *ccm_create_internal_symbol(&symbol_out, symbol_class == 43 ? anonymous_valued_label_name : 0, symbol_class, 0);
  *(unsigned int *)(symbol + 12) = label_value;
  *(unsigned short *)(symbol + 18) = token_position;
  labels_used = 1;
  return symbol_out;
}
