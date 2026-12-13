/* Resets the temporary destructor list, nested-expression depth and pending-temporary count. Returns zero in EAX. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern SdsNameListBlock *cxx_expression_destructor_records;
extern unsigned int cxx_nested_expression_depth;
extern int cxx_temporaries_pending;
int __cdecl cxx_begin_full_expression(void);

int __cdecl cxx_begin_full_expression(void)
{
  cxx_expression_destructor_records = 0;
  cxx_nested_expression_depth = 0;
  cxx_temporaries_pending = 0;
  return 0;
}
