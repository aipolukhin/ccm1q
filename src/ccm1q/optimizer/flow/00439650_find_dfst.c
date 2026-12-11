/* 00439650 find_dfst (BINARY_TAG: string find_dfst) */
#include "ccm1q_raw.h"
extern int ccm1q_flow_ordinal __asm__("DAT_004b81c0");
extern SdsSourceFlowBlockCandidate *ccm1q_flow_tail __asm__("DAT_004bdba4");
extern SdsSourceFlowBlockCandidate *ccm1q_flow_head __asm__("DAT_004bdba0");
extern void __cdecl flow_order_dfs(struct SdsSourceFlowBlockCandidate *) __asm__("FUN_00439781");
extern struct SdsSourceFlowBlockCandidate *__cdecl ccm1q_flow_append(struct SdsSourceFlowBlockCandidate *) __asm__("FUN_00439719");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_find_dfst[] __asm__("s_find_dfst_004a63dc");
struct SdsSourceFlowBlockCandidate *__cdecl find_dfst(struct SdsSourceFlowBlockCandidate *first_block) __asm__("FUN_00439650");

struct SdsSourceFlowBlockCandidate *__cdecl find_dfst(struct SdsSourceFlowBlockCandidate *first_block)
{
  struct SdsSourceFlowBlockCandidate *result; // eax
  struct SdsSourceFlowBlockCandidate *i; // [esp+Ch] [ebp-4h]
  struct SdsSourceFlowBlockCandidate *j; // [esp+Ch] [ebp-4h]

  ccm1q_flow_ordinal = 0;
  for ( i = first_block; i; i = i->next )
  {
    i->flags_04 &= ~0x100u;
    ++ccm1q_flow_ordinal;
  }
  ccm1q_flow_tail = nullptr;
  ccm1q_flow_head = nullptr;
  flow_order_dfs(first_block);
  result = first_block;
  for ( j = first_block; j; j = j->next )
  {
    if ( (j->flags_04 & 0x100) == 0 )
      ccm1q_flow_append(j);
    j->flags_04 &= ~0x100u;
    result = j->next;
  }
  if ( ccm1q_flow_ordinal )
    return (struct SdsSourceFlowBlockCandidate *)ccm_template_error(str_find_dfst);
  return result;
}
