/* 0043bdeb cxx_begin_full_expression (READ: IDA. Resets the temporary destructor list, nested-expression depth and pending-temporary count. Returns zero in EAX.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsNameListBlock *cxx_expression_destructor_records __asm__("DAT_004bd6d8");
extern unsigned int cxx_nested_expression_depth __asm__("DAT_004bd6e8");
extern int cxx_temporaries_pending __asm__("DAT_004bd6ec");
int __cdecl cxx_begin_full_expression(void) __asm__("FUN_0043bdeb");

int __cdecl cxx_begin_full_expression(void)
{
  cxx_expression_destructor_records = nullptr;
  cxx_nested_expression_depth = 0;
  cxx_temporaries_pending = 0;
  return 0;
}
