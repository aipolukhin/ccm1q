/* Tests the 64-entry base class visitation array. Returns a one-based index for a visited class and appends an unseen class. */
#include "compiler_abi.h"
extern char __cdecl ccm_template_error(char *);
extern char str_maxbases[];
int __cdecl cxx_visit_base_once(SdsSymbol *base, SdsSymbol **visited, int *count);

int __cdecl cxx_visit_base_once(SdsSymbol *base, SdsSymbol **visited, int *count)
{
  for ( int index = 0; index < *count; ++index )
  {
    if ( visited[index] == base )
      return index + 1;
  }
  if ( *count >= 64 )
    ccm_template_error(str_maxbases);
  else
    visited[(*count)++] = base;
  return 0;
}
