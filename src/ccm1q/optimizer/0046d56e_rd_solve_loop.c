/* 0046d56e rd_solve_loop (READ: rd_solve under current_or_listed_8c20 (DAT_004b8c28 the block, DAT_004b8c20 the record), records_forward of the blocks it takes (as lv_solve_loop)) */
#include "ccm1q_raw.h"
extern int (__cdecl *ccm1q_ref_004b8c24)(int) __asm__("DAT_004b8c24");
extern BOOL __cdecl current_or_listed_8c20(int) __asm__("FUN_0046d5fd");
extern int ccm1q_ref_004b8c28 __asm__("DAT_004b8c28");
extern int ccm1q_ref_004b8c20 __asm__("DAT_004b8c20");
extern unsigned int __cdecl rd_solve() __asm__("FUN_0046d6a7");
extern SdsSourceFlowBlockCandidate *ccm1q_flow_tail __asm__("DAT_004bdba4");
extern unsigned int __cdecl records_forward(SdsSourceFlowBlockCandidate *block) __asm__("FUN_0046d96a");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern _DWORD __cdecl ccm1q_ref_0046dba0(SdsSourceFlowBlockCandidate *) __asm__("FUN_0046dba0");
int __cdecl rd_solve_loop(int filter_record, int filter_block) __asm__("FUN_0046d56e");

int __cdecl rd_solve_loop(int filter_record, int filter_block)
{
  int result; // eax
  SdsSourceFlowBlockCandidate *block; // [esp+Ch] [ebp-4h]

  ccm1q_ref_004b8c24 = current_or_listed_8c20;
  ccm1q_ref_004b8c28 = filter_block;
  ccm1q_ref_004b8c20 = filter_record;
  rd_solve();
  for ( block = ccm1q_flow_tail; block; block = block->next_in_global_flow_chain_40 )
  {
    if ( current_or_listed_8c20((int)block) )
      records_forward(block);
  }
  result = opt_5b_function_dump;
  if ( opt_5b_function_dump )
    return ccm1q_ref_0046dba0(ccm1q_flow_tail);
  return result;
}
