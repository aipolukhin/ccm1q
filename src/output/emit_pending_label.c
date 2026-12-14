#include "compiler_abi.h"
#include "assembly_output.h"

unsigned int emit_pending_label(unsigned int current_label, unsigned int pending, int statement_label)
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
