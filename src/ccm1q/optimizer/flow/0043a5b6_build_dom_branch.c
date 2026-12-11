/* 0043a5b6 build_dom_branch (BINARY_TAG: string build_dom_branch; READ: by the branch kind (+0x24) each successor (next, target +0x28, the table +0x34's targets) attached (attach_dom_block)) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl attach_dom_block(SdsSourceFlowBlockCandidate *first, SdsSourceFlowBlockCandidate *second) __asm__("FUN_0043a70f");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_build_dom_branch[] __asm__("s_build_dom_branch_004a64c8");
int __cdecl build_dom_branch(SdsSourceFlowBlockCandidate *block) __asm__("FUN_0043a5b6");

int __cdecl build_dom_branch(SdsSourceFlowBlockCandidate *block)
{
  int result; // eax
  unsigned int target_count; // [esp+10h] [ebp-10h]
  unsigned int target_at; // [esp+14h] [ebp-Ch]
  int *target_chunk; // [esp+1Ch] [ebp-4h]

  result = block->branch_marker_24;
  switch ( block->branch_marker_24 )
  {
    case 0u:
      return result;
    case 1u:
      result = (int)block;
      if ( block->next )
        result = attach_dom_block(block, block->next);
      break;
    case 2u:
    case 4u:
    case 6u:
    case 7u:
      result = attach_dom_block(block, block->branch_target_28);
      break;
    case 3u:
      attach_dom_block(block, block->next);
      result = attach_dom_block(block, block->branch_target_28);
      break;
    case 5u:
      attach_dom_block(block, block->branch_target_28);
      result = (int)block->branch_table_34->targets_04;
      for ( target_chunk = (int *)result; target_chunk; target_chunk = (int *)*target_chunk )
      {
        target_count = target_chunk[1];
        for ( target_at = 0; target_count > target_at; ++target_at )
          attach_dom_block(block, (SdsSourceFlowBlockCandidate *)target_chunk[2 * target_at + 3]);
        result = *target_chunk;
      }
      break;
    default:
      result = ccm_template_error(str_build_dom_branch);
      break;
  }
  return result;
}
