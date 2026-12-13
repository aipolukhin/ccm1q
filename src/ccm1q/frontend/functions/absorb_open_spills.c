#include "compiler_abi.h"
extern SdsSpillBookkeeping *spill_closed_records;
extern SdsSpillBookkeeping *spill_open_records;
extern SdsSpillBookkeeping *__cdecl spill_list_unlink(SdsSpillBookkeeping *record, SdsSpillBookkeeping **head);
int __cdecl absorb_open_spills(int current_offset, int offset_limit);

int __cdecl absorb_open_spills(int current_offset, int offset_limit)
{
  SdsSpillBookkeeping *closed_spill;
  SdsSpillBookkeeping *open_spill;
  SdsSpillBookkeeping *lowest_open_spill;
  char absorbed_spill;
  int lowest_open_delta;
  int lowest_open_offset;

  for ( closed_spill = spill_closed_records; closed_spill; closed_spill = closed_spill->next )
  {
    if ( closed_spill->stack_offset < offset_limit )
      offset_limit = closed_spill->stack_offset;
  }
  do
  {
    absorbed_spill = 0;
    lowest_open_offset = 0;
    lowest_open_delta = 0;
    for ( open_spill = spill_open_records; open_spill; open_spill = open_spill->next )
    {
      if ( open_spill->stack_offset < lowest_open_offset )
      {
        lowest_open_spill = open_spill;
        lowest_open_offset = open_spill->stack_offset;
        lowest_open_delta = open_spill->stack_delta;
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
