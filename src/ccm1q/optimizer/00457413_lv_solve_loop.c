/* 00457413 lv_solve_loop (BINARY_PREFIX: strings lv_solve_loop - ...) */
#include "ccm1q_raw.h"
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_lv_solve_loop_pre_header[] __asm__("s_lv_solve_loop:_pre-header:_%ld_004a7cf0");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern int (__cdecl *ccm1q_ref_004b8748)(int) __asm__("DAT_004b8748");
extern BOOL __cdecl current_or_listed_86c0(int) __asm__("FUN_004574c5");
extern int ccm1q_ref_004b874c __asm__("DAT_004b874c");
extern int ccm1q_ref_004b86c0 __asm__("DAT_004b86c0");
extern int __cdecl lv_solve() __asm__("FUN_00457570");
extern SdsSourceFlowBlockCandidate *ccm1q_flow_tail __asm__("DAT_004bdba4");
extern unsigned int __cdecl live_out_backward(SdsSourceFlowBlockCandidate *block) __asm__("FUN_00457909");
extern _DWORD __cdecl ccm1q_ref_00457b42(SdsSourceFlowBlockCandidate *) __asm__("FUN_00457b42");
int __cdecl lv_solve_loop(int filter_record, int filter_block) __asm__("FUN_00457413");

int __cdecl lv_solve_loop(int filter_record, int filter_block)
{
  int result; // eax
  SdsSourceFlowBlockCandidate *block; // [esp+Ch] [ebp-4h]

  if ( opt_5b_function_dump )
    lib_printf(str_lv_solve_loop_pre_header, *(_DWORD *)(filter_block + 60));
  ccm1q_ref_004b8748 = current_or_listed_86c0;
  ccm1q_ref_004b874c = filter_block;
  ccm1q_ref_004b86c0 = filter_record;
  lv_solve();
  for ( block = ccm1q_flow_tail; block; block = block->next_in_global_flow_chain_40 )
  {
    if ( current_or_listed_86c0((int)block) )
      live_out_backward(block);
  }
  result = opt_5b_function_dump;
  if ( opt_5b_function_dump )
    return ccm1q_ref_00457b42(ccm1q_flow_tail);
  return result;
}
