#include "compiler_abi.h"
extern int ccm1q_flow_ordinal;
extern SdsSourceFlowBlock *ccm1q_flow_tail;
extern SdsSourceFlowBlock *ccm1q_flow_head;
extern void __cdecl flow_order_dfs(struct SdsSourceFlowBlock *);
extern struct SdsSourceFlowBlock *__cdecl ccm1q_flow_append(struct SdsSourceFlowBlock *);
extern int __cdecl ccm_template_error(char *Source);
extern char str_find_dfst[];
struct SdsSourceFlowBlock *__cdecl find_dfst(struct SdsSourceFlowBlock *first_block);

struct SdsSourceFlowBlock *__cdecl find_dfst(struct SdsSourceFlowBlock *first_block)
{
  struct SdsSourceFlowBlock *result;
  struct SdsSourceFlowBlock *i;
  struct SdsSourceFlowBlock *j;

  ccm1q_flow_ordinal = 0;
  for ( i = first_block; i; i = i->next )
  {
    i->flags &= ~0x100u;
    ++ccm1q_flow_ordinal;
  }
  ccm1q_flow_tail = 0;
  ccm1q_flow_head = 0;
  flow_order_dfs(first_block);
  result = first_block;
  for ( j = first_block; j; j = j->next )
  {
    if ( (j->flags & 0x100) == 0 )
      ccm1q_flow_append(j);
    j->flags &= ~0x100u;
    result = j->next;
  }
  if ( ccm1q_flow_ordinal )
    return (struct SdsSourceFlowBlock *)ccm_template_error(str_find_dfst);
  return result;
}
