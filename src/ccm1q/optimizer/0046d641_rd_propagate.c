/* 0046d641 rd_propagate (READ: phase "Reaching Definitions Analysis": 0046d6a7, per block 0046d96a, dump 0046dba0) */
#include "ccm1q_raw.h"
extern int (__cdecl *ccm1q_ref_004b8c24)(_DWORD) __asm__("DAT_004b8c24");
extern unsigned int __cdecl rd_solve() __asm__("FUN_0046d6a7");
extern unsigned int __cdecl records_forward(SdsSourceFlowBlockCandidate *block) __asm__("FUN_0046d96a");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern _DWORD __cdecl ccm1q_ref_0046dba0(SdsSourceFlowBlockCandidate *) __asm__("FUN_0046dba0");
unsigned int __cdecl rd_propagate(SdsSourceFlowBlockCandidate *first_block) __asm__("FUN_0046d641");

unsigned int __cdecl rd_propagate(SdsSourceFlowBlockCandidate *first_block)
{
  unsigned int result; // eax
  SdsSourceFlowBlockCandidate *block; // [esp+Ch] [ebp-4h]

  ccm1q_ref_004b8c24 = nullptr;
  rd_solve();
  for ( block = first_block; block; block = block->next )
    records_forward(block);
  result = opt_5b_function_dump;
  if ( opt_5b_function_dump )
    return ccm1q_ref_0046dba0(first_block);
  return result;
}
