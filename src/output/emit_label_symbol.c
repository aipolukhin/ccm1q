#include "compiler_abi.h"
extern void __cdecl reuse_entries_clear(int);
extern int __cdecl select_section(int);
extern int __cdecl put_internal_label_line(unsigned int);
extern int __cdecl new_valued_label_symbol(int, int);
int __cdecl emit_label_symbol(unsigned int label, int symbol_class);

int __cdecl emit_label_symbol(unsigned int label, int symbol_class)
{
  reuse_entries_clear(0);
  select_section(0);
  put_internal_label_line(label);
  if ( symbol_class == 8 )
    return 0;
  else
    return new_valued_label_symbol(label, symbol_class);
}
