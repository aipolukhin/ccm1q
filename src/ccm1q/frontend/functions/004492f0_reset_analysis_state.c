/* 004492f0 reset_analysis_state (READ: the analysis pool freed (vfree DAT_004a2b40), the handle chunks and counts cleared, the scope owners none, DAT_004b8600 opt_0e or -2) */
#include "ccm1q_raw.h"
extern int __cdecl vfree(char *, unsigned int) __asm__("FUN_0048efd2");
extern void *ccm1q_ref_004a2b40 __asm__("DAT_004a2b40");
extern _DWORD __cdecl clear_word_pair(void *) __asm__("FUN_004493f5");
extern _DWORD ccm1q_ref_004b85f0[2] __asm__("DAT_004b85f0");
extern int block_ordinal_count __asm__("DAT_004bd65c");
extern unsigned int block_set_bits __asm__("DAT_004bd63c");
extern SdsEventHandleChunkCandidate *ccm1q_ref_004b8608 __asm__("DAT_004b8608");
extern unsigned int statement_count __asm__("DAT_004bd648");
extern _DWORD ccm1q_ref_004b8618[2] __asm__("DAT_004b8618");
extern int owner_ordinal_count __asm__("DAT_004bd660");
extern SdsEventHandleChunkCandidate *ccm1q_ref_004b85e8 __asm__("DAT_004b85e8");
extern unsigned int definition_count __asm__("DAT_004bd644");
extern unsigned int definition_set_bits __asm__("DAT_004bd664");
extern _DWORD ccm1q_ref_004b8610[2] __asm__("DAT_004b8610");
extern unsigned int membership_count __asm__("DAT_004bd64c");
extern unsigned int membership_set_bits __asm__("DAT_004bd640");
extern _DWORD ccm1q_ref_004b85f8[2] __asm__("DAT_004b85f8");
extern int ccm1q_ref_004bd654 __asm__("DAT_004bd654");
extern SdsSourceScopeOwnerCandidate *scope_owner_list __asm__("DAT_004bd650");
extern unsigned __int16 opt_0e __asm__("DAT_004be64e");
extern int ccm1q_ref_004b8600 __asm__("DAT_004b8600");
unsigned int __cdecl reset_analysis_state() __asm__("FUN_004492f0");

unsigned int __cdecl reset_analysis_state()
{
  unsigned int result; // eax

  vfree((char *)ccm1q_ref_004a2b40, 0);
  clear_word_pair(&ccm1q_ref_004b85f0);
  block_ordinal_count = 0;
  block_set_bits = 0;
  clear_word_pair(&ccm1q_ref_004b8608);
  statement_count = 0;
  clear_word_pair(&ccm1q_ref_004b8618);
  owner_ordinal_count = 0;
  clear_word_pair(&ccm1q_ref_004b85e8);
  definition_count = 0;
  definition_set_bits = 0;
  clear_word_pair(ccm1q_ref_004b8610);
  membership_count = 0;
  membership_set_bits = 0;
  clear_word_pair(&ccm1q_ref_004b85f8);
  ccm1q_ref_004bd654 = 0;
  scope_owner_list = nullptr;
  result = opt_0e;
  if ( opt_0e )
  {
    ccm1q_ref_004b8600 = opt_0e;
    return opt_0e;
  }
  else
  {
    ccm1q_ref_004b8600 = -2;
  }
  return result;
}
