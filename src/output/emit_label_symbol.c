#include "compiler_abi.h"

void reuse_entries_clear(int);
int select_section(int);
int put_internal_label_line(unsigned int);
int new_valued_label_symbol(int, int);
int emit_label_symbol(unsigned int label, int symbol_class)
{
  reuse_entries_clear(0);
  select_section(0);
  put_internal_label_line(label);
  if ( symbol_class == 8 )
    return 0;
  else
    return new_valued_label_symbol(label, symbol_class);
}
