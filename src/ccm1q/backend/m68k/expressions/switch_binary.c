#include "compiler_abi.h"
extern int __cdecl switch_range(int, unsigned int *);
extern unsigned int *__cdecl make_chunk_iterator(unsigned int *, unsigned int, unsigned int);
extern unsigned int __cdecl emit_binary_tree(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, int, unsigned int, int, int);
extern int __cdecl falls_into(unsigned int *, int);
extern int __cdecl emit_jump_to_label(int, unsigned int, char *Source);
extern int branch_always_code;
extern char str_default[];
int __cdecl switch_binary(unsigned int switch_info, unsigned int *switch_node, unsigned int *range_info);

int __cdecl switch_binary(unsigned int switch_info, unsigned int *switch_node, unsigned int *range_info)
{
  unsigned int *first_case;
  unsigned int *last_case;
  int result;
  unsigned int last_buffer[4];
  unsigned int first_buffer[4];
  unsigned int first_index;
  unsigned int first_chunk;
  unsigned int first_relative;
  unsigned int first_owner;
  int default_label;
  int range_shift;

  range_shift = switch_range((int)switch_node, range_info);
  default_label = *(unsigned int *)(switch_node[10] + 12);
  if ( *(unsigned int *)(switch_info + 60) )
  {
    first_case = make_chunk_iterator(first_buffer, switch_info, 0);
    first_index = *first_case;
    first_chunk = first_case[1];
    first_relative = first_case[2];
    first_owner = first_case[3];
    last_case = make_chunk_iterator(last_buffer, switch_info, *(unsigned int *)(switch_info + 60) - 1);
    return emit_binary_tree(switch_info, switch_node[12], first_index, first_chunk, first_relative, first_owner, *last_case, last_case[1], last_case[2], last_case[3], default_label, 0, -1, range_shift);
  }
  else
  {
    result = falls_into(switch_node, switch_node[10]);
    if ( !result )
      return emit_jump_to_label(branch_always_code, default_label, str_default);
  }
  return result;
}
