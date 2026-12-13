#include "compiler_abi.h"
#include "switch_strategy.h"
extern int __cdecl switch_range(int, unsigned int *);
extern int __cdecl falls_into(unsigned int *, int);
extern int __cdecl emit_jump_to_label(int, unsigned int, char *Source);
extern int branch_always_code;
extern char str_default[];
int __cdecl switch_binary(unsigned int switch_info, unsigned int *switch_node, unsigned int *range_info);

int __cdecl switch_binary(unsigned int switch_info, unsigned int *switch_node, unsigned int *range_info)
{
  int result;
  SdsSwitchCaseIterator first_case;
  SdsSwitchCaseIterator last_case;
  int default_label;
  int range_shift;

  range_shift = switch_range((int)switch_node, range_info);
  default_label = *(unsigned int *)(switch_node[10] + 12);
  if ( *(unsigned int *)(switch_info + 60) )
  {
    make_chunk_iterator(&first_case, switch_info, 0);
    make_chunk_iterator(&last_case, switch_info, *(unsigned int *)(switch_info + 60) - 1);
    return emit_binary_tree(switch_info, (const void *)switch_node[12],
                            first_case, last_case, default_label, 0, -1, range_shift);
  }
  else
  {
    result = falls_into(switch_node, switch_node[10]);
    if ( !result )
      return emit_jump_to_label(branch_always_code, default_label, str_default);
  }
  return result;
}
