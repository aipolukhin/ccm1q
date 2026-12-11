/* 00455890 find_loop_invariants (BINARY_TAG: phase "Finding Loop Invariants"; prints "Loop Invariants:") */
#include "ccm1q_raw.h"
extern int ccm1q_ref_004b8690 __asm__("DAT_004b8690");
extern char has_inline_asm __asm__("DAT_004be87c");
extern char opt_70 __asm__("DAT_004be6b0");
extern void __cdecl invariants_over_loops(int) __asm__("FUN_0045591a");
extern int ccm1q_ref_004bd610 __asm__("DAT_004bd610");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_loop_invariants[] __asm__("s_Loop_Invariants:_004a7c08");
extern _DWORD __cdecl dump_block_predecessors(int) __asm__("FUN_00474749");
extern void __cdecl dump_dominators_and_loops(const SdsSourceFlowBlockCandidate *) __asm__("FUN_004743c6");
extern _DWORD __cdecl dump_blocks(int) __asm__("FUN_004720d0");
int __cdecl find_loop_invariants(int first_block) __asm__("FUN_00455890");

int __cdecl find_loop_invariants(int first_block)
{
  int result; // eax

  ccm1q_ref_004b8690 = first_block;
  result = has_inline_asm;
  if ( !has_inline_asm )
  {
    result = opt_70;
    if ( opt_70 )
    {
      invariants_over_loops(ccm1q_ref_004bd610);
      result = opt_5b_function_dump;
      if ( opt_5b_function_dump )
      {
        lib_printf(str_loop_invariants);
        dump_block_predecessors(ccm1q_ref_004b8690);
        dump_dominators_and_loops((const SdsSourceFlowBlockCandidate *)ccm1q_ref_004b8690);
        return dump_blocks(ccm1q_ref_004b8690);
      }
    }
  }
  return result;
}
