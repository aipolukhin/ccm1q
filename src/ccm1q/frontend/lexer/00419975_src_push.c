/* 00419975 src_push (BINARY_TAG: string src_push) */
#include "ccm1q_raw.h"
extern char __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_src_push[] __asm__("s_src_push_004a29d4");
extern int source_position_depth __asm__("DAT_004a29c4");
extern int source_position_stack[2] __asm__("DAT_004b71c8");
int __cdecl src_push(int source_position) __asm__("FUN_00419975");

int __cdecl src_push(int source_position)
{
  if ( source_position_depth == 2 )
    ccm_template_error(str_src_push);
  source_position_stack[source_position_depth++] = source_position;
  return source_position;
}
