#include "compiler_abi.h"
#include "flow_lists.h"

unsigned int first_live_use(int);
int ccm_template_error(char *Source);
extern char str_is_only_def[];
int list_contains(unsigned int *, int);
extern SdsLoopRecord *current_invariant_loop;
extern char str_is_only_def_2[];
unsigned int bit_exclusive(int, unsigned int bit_index, unsigned int);
int is_only_def(int item)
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
    if ( !*((unsigned char *)related_definition + 20) && related_definition[4] != item && list_contains((unsigned int *)current_invariant_loop, related_definition[3]) )
      return 0;
  }
  index_chunk = *(unsigned int *)(definition_use + 28);
  if ( !index_chunk || *(unsigned int *)(index_chunk + 4) != 1 )
    ccm_template_error(str_is_only_def_2);
  return bit_exclusive(definition_owner, *(unsigned int *)(index_chunk + 8), (int)current_invariant_loop->entry_block) != 0;
}
