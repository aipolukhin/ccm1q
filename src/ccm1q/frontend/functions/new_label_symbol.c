#include "compiler_abi.h"
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *, char *Source, char, int);
extern char anonymous_source_label_name[4];
extern int token_position;
extern char labels_used;
int __cdecl new_label_symbol(int symbol_class);

int __cdecl new_label_symbol(int symbol_class)
{
  int label_symbol;
  int label_address;

  label_symbol = *ccm_create_internal_symbol(&label_address, symbol_class == 43 ? anonymous_source_label_name : 0, symbol_class, 0);
  *(unsigned int *)(label_symbol + 12) = 0;
  if ( symbol_class != 80 )
  {
    *(unsigned short *)(label_symbol + 18) = token_position;
    labels_used = 1;
  }
  return label_address;
}
