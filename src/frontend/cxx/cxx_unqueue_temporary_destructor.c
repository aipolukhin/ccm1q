/* Remove a temporary from the expression cleanup list and clear the companion flag. */
#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "cxx_parse_state.h"

int cxx_type_needs_destruction(SdsTypeHeader *);
extern SdsNameListBlock *cxx_expression_destructor_records;
SdsSymbol *cxx_find_temporary_companion(const SdsSymbol *);
extern int cxx_temporaries_pending;
extern char str_uncltmp[];
void cxx_unqueue_temporary_destructor(SdsSymbol *temporary)
{
  temporary->flags &= ~0x402u;
  if ( !cxx_type_needs_destruction(&temporary->type_header) )
    return;
  for ( SdsNameListBlock *block = cxx_expression_destructor_records; block; block = block->next )
  {
    for ( int index = block->count - 1; index >= 0; --index )
    {
      if ( block->records[index] != temporary )
        continue;
      block->records[index] = 0;
      SdsSymbol *companion = cxx_find_temporary_companion(temporary);
      if ( companion )
        companion->flags &= ~2u;
      --cxx_temporaries_pending;
      return;
    }
  }
  report_internal_error(str_uncltmp);
}
