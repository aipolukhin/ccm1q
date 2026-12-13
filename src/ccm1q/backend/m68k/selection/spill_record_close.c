#include "compiler_abi.h"
extern int __cdecl keep_drop_region(int before_position, int after_position);
extern SdsSpillBookkeeping *__cdecl spill_list_unlink(SdsSpillBookkeeping *record, SdsSpillBookkeeping **head);
extern SdsSpillBookkeeping *spill_open_records;
extern SdsSpillBookkeeping *__cdecl spill_list_push(SdsSpillBookkeeping *record, SdsSpillBookkeeping **head);
extern SdsSpillBookkeeping *spill_closed_records;
void __cdecl spill_record_close(SdsSpillBookkeeping *record);

void __cdecl spill_record_close(SdsSpillBookkeeping *record)
{
  if ( record )
  {
    if ( record->position_after )
    {
      keep_drop_region(record->position_before, record->position_after);
      record->position_after = 0;
      spill_list_unlink(record, &spill_open_records);
      spill_list_push(record, &spill_closed_records);
    }
  }
}
