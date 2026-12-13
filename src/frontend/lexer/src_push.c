#include "compiler_abi.h"
extern char __cdecl ccm_template_error(char *Source);
extern char str_src_push[];
extern int source_position_depth;
extern int source_position_stack[2];
int __cdecl src_push(int source_position);

int __cdecl src_push(int source_position)
{
  if ( source_position_depth == 2 )
    ccm_template_error(str_src_push);
  source_position_stack[source_position_depth++] = source_position;
  return source_position;
}
