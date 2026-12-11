/* 00475cc0 local_subexpressions (BINARY_TAG: phase "local subexpressions") */
#include "ccm1q_raw.h"
#include "subexpression_analysis.h"

extern SdsSubexpressionCandidate *subexpression_head __asm__("DAT_004b9908");
extern SdsSubexpressionCandidate *subexpression_tail __asm__("DAT_004b990c");
extern SdsSubexpressionCandidate **__cdecl allocate_block36_58(SdsSubexpressionCandidate **slot) __asm__("FUN_00476b99");
extern int __cdecl promote_costly_objects(void) __asm__("FUN_00476802");
extern int __cdecl replace_common_subexpression(void) __asm__("FUN_0047699e");
extern char opt_72 __asm__("DAT_004be6b2");
extern int __cdecl scan_block_subexpressions(const SdsSourceFlowBlockCandidate *block) __asm__("FUN_00475d84");
extern int __cdecl vfree(char *, unsigned int) __asm__("FUN_0048efd2");
extern void *ccm1q_ref_004a2b58 __asm__("DAT_004a2b58");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern _DWORD __cdecl dump_blocks(const SdsCompilerBlockCandidate *block) __asm__("FUN_004720d0");
int __cdecl local_subexpressions(SdsCompilerBlockCandidate *first_block) __asm__("FUN_00475cc0");

int __cdecl local_subexpressions(SdsCompilerBlockCandidate *first_block)
{
  int result; // eax
  int block_replacements; // eax
  SdsSubexpressionCandidate *pool_marker; // [esp+Ch] [ebp-Ch] BYREF
  int total_replacements; // [esp+10h] [ebp-8h]
  SdsCompilerBlockCandidate *block; // [esp+14h] [ebp-4h]

  result = opt_72;
  if ( opt_72 )
  {
    total_replacements = 0;
    for ( block = first_block; block; block = block->next )
    {
      subexpression_head = nullptr;
      subexpression_tail = nullptr;
      allocate_block36_58(&pool_marker);
      scan_block_subexpressions((const SdsSourceFlowBlockCandidate *)block);
      promote_costly_objects();
      block_replacements = replace_common_subexpression();
      total_replacements += block_replacements;
      vfree((char *)ccm1q_ref_004a2b58, (unsigned int)pool_marker);
    }
    result = opt_5b_function_dump;
    if ( opt_5b_function_dump )
    {
      if ( total_replacements )
        return dump_blocks(first_block);
    }
  }
  return result;
}
