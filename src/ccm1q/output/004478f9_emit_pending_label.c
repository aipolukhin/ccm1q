/* 004478f9 emit_pending_label (READ: emits a label when it differs from the current one) */
#include "ccm1q_raw.h"
extern int __cdecl select_section(int) __asm__("FUN_00454ad8");
extern _DWORD __cdecl put_stmt_label_line(int) __asm__("FUN_00454ce9");
extern _DWORD __cdecl put_internal_label_line(int) __asm__("FUN_00454cc9");
int __cdecl emit_pending_label(int current_label, int pending, int statement_label) __asm__("FUN_004478f9");

int __cdecl emit_pending_label(int current_label, int pending, int statement_label)
{
  if ( pending && pending != current_label )
  {
    current_label = pending;
    select_section(0);
    if ( statement_label )
      put_stmt_label_line(pending);
    else
      put_internal_label_line(pending);
  }
  return current_label;
}
