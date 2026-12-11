/* 00450253 emit_label_symbol (READ: reuse_entries_clear(0), section 0, put_internal_label_line; class 8: 0, else new_valued_label_symbol) */
#include "ccm1q_raw.h"
extern void __cdecl reuse_entries_clear(int) __asm__("FUN_004837e2");
extern int __cdecl select_section(int) __asm__("FUN_00454ad8");
extern int __cdecl put_internal_label_line(unsigned int) __asm__("FUN_00454cc9");
extern int __cdecl new_valued_label_symbol(int, int) __asm__("FUN_00454e17");
int __cdecl emit_label_symbol(unsigned int label, int symbol_class) __asm__("FUN_00450253");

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
