#include "compiler_abi.h"
extern SdsSourceBinding *__cdecl find_binding_at(SdsSourceScopeOwner *owner, unsigned int bitmap_position, int list_selector);
extern unsigned int __cdecl binding_or_lookup(unsigned int, SdsSourceScopeOwner *owner, unsigned int);
SdsSourceBinding *__cdecl successor_binding(unsigned int *block, int edge, SdsSourceScopeOwner *owner);

SdsSourceBinding *__cdecl successor_binding(unsigned int *block, int edge, SdsSourceScopeOwner *owner)
{
  int branch_binding;
  int target_count;
  int target_index;
  unsigned int *target_chunk;
  int selected_binding;

  if ( *(unsigned int *)(edge + 4) )
    return find_binding_at(owner, *(unsigned int *)(*(unsigned int *)(edge + 4) + 24), 1);
  switch ( *((unsigned char *)block + 36) )
  {
    case 0:
      selected_binding = 0;
      break;
    case 1:
      selected_binding = binding_or_lookup(*block, owner, 0);
      break;
    case 2:
    case 4:
    case 6:
    case 7:
      selected_binding = binding_or_lookup(block[10], owner, 0);
      break;
    case 3:
      branch_binding = binding_or_lookup(block[10], owner, 0);
      selected_binding = binding_or_lookup(*block, owner, branch_binding);
      break;
    case 5:
      selected_binding = binding_or_lookup(block[10], owner, 0);
      for ( target_chunk = *(unsigned int **)(block[13] + 4); !selected_binding && target_chunk; target_chunk = (unsigned int *)*target_chunk )
      {
        target_count = target_chunk[1];
        for ( target_index = 0; !selected_binding && target_count > target_index; ++target_index )
          selected_binding = binding_or_lookup(target_chunk[2 * target_index + 3], owner, 0);
      }
      break;
    default:
      return (SdsSourceBinding *)selected_binding;
  }
  return (SdsSourceBinding *)selected_binding;
}
