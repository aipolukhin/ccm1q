/* 0045750a lv_propagate (READ: phase "Live Variable Analysis and Dead Code": per block 00457909 after 00457570, dumped by 00457b42 under opt_5b) */
#include "ccm1q_raw.h"
extern int (__cdecl *ccm1q_ref_004b8748)(_DWORD) __asm__("DAT_004b8748");
extern int __cdecl lv_solve() __asm__("FUN_00457570");
extern unsigned int __cdecl live_out_backward(SdsSourceFlowBlockCandidate *block) __asm__("FUN_00457909");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern _DWORD __cdecl ccm1q_ref_00457b42(SdsSourceFlowBlockCandidate *) __asm__("FUN_00457b42");
int __cdecl lv_propagate(SdsSourceFlowBlockCandidate *first_block) __asm__("FUN_0045750a");

int __cdecl lv_propagate(SdsSourceFlowBlockCandidate *first_block)
{
  int result; // eax
  SdsSourceFlowBlockCandidate *block; // [esp+Ch] [ebp-4h]

  ccm1q_ref_004b8748 = nullptr;
  lv_solve();
  for ( block = first_block; block; block = block->next )
    live_out_backward(block);
  result = opt_5b_function_dump;
  if ( opt_5b_function_dump )
    return ccm1q_ref_00457b42(first_block);
  return result;
}
