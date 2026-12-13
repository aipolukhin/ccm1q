#include "compiler_abi.h"
extern unsigned int __cdecl first_live_use(int);
extern int __cdecl ccm_template_error(char *Source);
extern char str_is_only_def[];
extern int __cdecl list_contains(unsigned int *, int);
extern int ccm1q_ref_membership;
extern char str_is_only_def_2[];
extern unsigned int __cdecl bit_exclusive(int, unsigned int bit_index, unsigned int);
int __cdecl is_only_def(int item);

int __cdecl is_only_def(int item)
{
  int definition_use;
  int definition_owner;
  int index_chunk;
  int *related_definition;

  definition_use = first_live_use(item);
  if ( !definition_use )
    ccm_template_error(str_is_only_def);
  definition_owner = *(unsigned int *)(definition_use + 16);
  for ( related_definition = *(int **)(definition_owner + 80); related_definition; related_definition = (int *)*related_definition )
  {
    if ( !*((unsigned char *)related_definition + 20) && related_definition[4] != item && list_contains((unsigned int *)ccm1q_ref_membership, related_definition[3]) )
      return 0;
  }
  index_chunk = *(unsigned int *)(definition_use + 28);
  if ( !index_chunk || *(unsigned int *)(index_chunk + 4) != 1 )
    ccm_template_error(str_is_only_def_2);
  return bit_exclusive(definition_owner, *(unsigned int *)(index_chunk + 8), *(unsigned int *)(ccm1q_ref_membership + 12)) != 0;
}
