#include "compiler_abi.h"
extern int select_section(int);
extern unsigned int put_stmt_label_line(int);
extern unsigned int put_internal_label_line(int);
int emit_pending_label(int current_label, int pending, int statement_label)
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
