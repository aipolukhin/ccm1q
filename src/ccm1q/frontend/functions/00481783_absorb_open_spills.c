/* 00481783 absorb_open_spills (READ: the offset grown by the open spill records (DAT_004b9d38) it meets: the lowest one below 0 at the offset, its delta within the bound (lowest with the closed ones'), unlinked (spill_list_unlink)) */
#include "ccm1q_raw.h"
extern SdsSpillBookkeepingCandidate *spill_closed_records __asm__("DAT_004b9d20");
extern SdsSpillBookkeepingCandidate *spill_open_records __asm__("DAT_004b9d38");
extern SdsSpillBookkeepingCandidate *__cdecl spill_list_unlink(SdsSpillBookkeepingCandidate *record, SdsSpillBookkeepingCandidate **head) __asm__("FUN_00481634");
int __cdecl absorb_open_spills(int current_offset, int offset_limit) __asm__("FUN_00481783");

int __cdecl absorb_open_spills(int current_offset, int offset_limit)
{
  SdsSpillBookkeepingCandidate *closed_spill; // [esp+10h] [ebp-18h]
  SdsSpillBookkeepingCandidate *open_spill; // [esp+10h] [ebp-18h]
  SdsSpillBookkeepingCandidate *lowest_open_spill; // [esp+18h] [ebp-10h]
  char absorbed_spill; // [esp+1Ch] [ebp-Ch]
  int lowest_open_delta; // [esp+20h] [ebp-8h]
  int lowest_open_offset; // [esp+24h] [ebp-4h]

  for ( closed_spill = spill_closed_records; closed_spill; closed_spill = closed_spill->next )
  {
    if ( closed_spill->stack_offset_10 < offset_limit )
      offset_limit = closed_spill->stack_offset_10;
  }
  do
  {
    absorbed_spill = 0;
    lowest_open_offset = 0;
    lowest_open_delta = 0;
    for ( open_spill = spill_open_records; open_spill; open_spill = open_spill->next )
    {
      if ( open_spill->stack_offset_10 < lowest_open_offset )
      {
        lowest_open_spill = open_spill;
        lowest_open_offset = open_spill->stack_offset_10;
        lowest_open_delta = open_spill->stack_delta_14;
      }
    }
    if ( lowest_open_delta && lowest_open_offset + lowest_open_delta <= offset_limit && current_offset == lowest_open_offset )
    {
      current_offset += lowest_open_delta;
      absorbed_spill = 1;
      spill_list_unlink(lowest_open_spill, &spill_open_records);
    }
  }
  while ( absorbed_spill );
  return current_offset;
}
