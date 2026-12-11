/* 004635f9 find_objects (BINARY_TAG: phase "finding objects": find_obj_an per block) */
#include "ccm1q_raw.h"
extern int __cdecl find_obj_an(int, int) __asm__("FUN_004633fd");
extern int dump_source_objects(void) __asm__("FUN_00472f20");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
int __cdecl find_objects(_DWORD *first_block_words) __asm__("FUN_004635f9");

int __cdecl find_objects(_DWORD *first_block_words)
{
  SdsSourceStatementCandidate *statement;
  int statement_cost; // [esp+14h] [ebp-Ch]
  SdsSourceFlowBlockCandidate *block;
  int largest_cost; // [esp+1Ch] [ebp-4h]

  largest_cost = 32;
  for ( block = (SdsSourceFlowBlockCandidate *)first_block_words; block; block = block->next )
  {
    for ( statement = block->statement_head_18; statement; statement = statement->next_04 )
    {
      statement_cost = find_obj_an((int)block, (int)statement->action_or_phase_payload_10);
      if ( largest_cost < statement_cost )
        largest_cost = statement_cost;
    }
  }
  if ( opt_5b_function_dump )
    dump_source_objects();
  return largest_cost;
}
