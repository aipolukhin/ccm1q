#include "compiler_abi.h"
#include "compiler_operators.h"
extern SdsReuseEntry *reuse_entries;
extern int compare_saw_volatile;
extern int __cdecl claim_reused_register(int, short, int);
extern int __cdecl ccm_same_expression(int, int);
void __cdecl reuse_register_value(int node);

void __cdecl reuse_register_value(int node)
{
  int entry;

  if ( reuse_entries && (backend_opcode_class_flags[*(char *)(node + 10)] & EXPR_CLASS_LEAF) == 0 )
  {
    for ( entry = reuse_entries; entry; entry = *(unsigned int *)entry )
    {
      compare_saw_volatile = 0;
      if ( ccm_same_expression(node, *(unsigned int *)(entry + 12)) && !compare_saw_volatile )
      {
        claim_reused_register(node, *(unsigned short *)(entry + 8), 1);
        return;
      }
    }
  }
}
