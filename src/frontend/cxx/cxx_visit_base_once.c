/* Tests the 64-entry base class visitation array. Returns a one-based index for a visited class and appends an unseen class. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "driver_diagnostics.h"

extern char str_maxbases[];
int cxx_visit_base_once(SdsSymbol *base, SdsSymbol **visited, int *count)
{
  for ( int index = 0; index < *count; ++index )
  {
    if ( visited[index] == base )
      return index + 1;
  }
  if ( *count >= CXX_VISITED_BASE_LIMIT )
    report_internal_error(str_maxbases);
  else
    visited[(*count)++] = base;
  return 0;
}
