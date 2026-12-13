#include "compiler_abi.h"
#include "flow_lists.h"

extern int invariant_queue;
int list_contains(unsigned int *, int);
extern SdsLoopRecord *current_invariant_loop;
int bv_test(unsigned int *, unsigned int);
int uses_covered(int definition)
{
  int current_invariant;
  int *reaching_definition;
  int *use;

  if ( !*(unsigned int *)(definition + 4) && *(unsigned char *)(*(unsigned int *)(definition + 12) + 36) == 7 )
    return 1;
  for ( use = *(int **)(definition + 28); use; use = (int *)*use )
  {
    if ( !use[3] && use[4] && !*((unsigned char *)use + 33) )
    {
      for ( reaching_definition = *(int **)(use[4] + 80); reaching_definition; reaching_definition = (int *)*reaching_definition )
      {
        if ( !*((unsigned char *)reaching_definition + 20) && list_contains((unsigned int *)current_invariant_loop, reaching_definition[3]) && bv_test(*(unsigned int **)(definition + 32), reaching_definition[1]) )
        {
          for ( current_invariant = invariant_queue; current_invariant && reaching_definition[4] != current_invariant; current_invariant = *(unsigned int *)(current_invariant + 64) )
            ;
          if ( !current_invariant )
            return 0;
        }
      }
    }
  }
  return 1;
}
