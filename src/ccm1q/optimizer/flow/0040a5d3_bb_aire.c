/* 0040a5d3 bb_aire (BINARY_TAG: string bb_aire) */
#include "ccm1q_raw.h"
extern BOOL __cdecl block_ends_in_jump(int destination_block) __asm__("FUN_0040a31f");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bb_aire[] __asm__("s_bb_aire_004a195c");
extern SdsCompilerActionCandidate *__cdecl add_label_action_at_head(int destination_block, unsigned int source_block) __asm__("FUN_0040855c");
BOOL __cdecl bb_aire(int destination_block, int source_block) __asm__("FUN_0040a5d3");

BOOL __cdecl bb_aire(int destination_block, int source_block)
{
  BOOL result; // eax
  _DWORD *i; // [esp+Ch] [ebp-4h]

  result = block_ends_in_jump(source_block);
  if ( result )
  {
    result = source_block;
    if ( *(_DWORD *)(source_block + 44) )
    {
      if ( !destination_block )
        ccm_template_error(str_bb_aire);
      for ( i = *(_DWORD **)(source_block + 44); i; i = (_DWORD *)*i )
        add_label_action_at_head(destination_block, i[1]);
      *(_DWORD *)(source_block + 44) = 0;
      return source_block;
    }
  }
  return result;
}
