/* 004815c2 spill_record_close (READ: the region of a spill record kept, the record moved from the open to the closed records) */
#include "ccm1q_raw.h"
extern int __cdecl keep_drop_region(int before_position, int after_position) __asm__("FUN_00466712");
extern SdsSpillBookkeepingCandidate *__cdecl spill_list_unlink(SdsSpillBookkeepingCandidate *record, SdsSpillBookkeepingCandidate **head) __asm__("FUN_00481634");
extern SdsSpillBookkeepingCandidate *spill_open_records __asm__("DAT_004b9d38");
extern SdsSpillBookkeepingCandidate *__cdecl spill_list_push(SdsSpillBookkeepingCandidate *record, SdsSpillBookkeepingCandidate **head) __asm__("FUN_0048151a");
extern SdsSpillBookkeepingCandidate *spill_closed_records __asm__("DAT_004b9d20");
void __cdecl spill_record_close(SdsSpillBookkeepingCandidate *record) __asm__("FUN_004815c2");

void __cdecl spill_record_close(SdsSpillBookkeepingCandidate *record)
{
  if ( record )
  {
    if ( record->after_position_0c )
    {
      keep_drop_region(record->before_position_08, record->after_position_0c);
      record->after_position_0c = 0;
      spill_list_unlink(record, &spill_open_records);
      spill_list_push(record, &spill_closed_records);
    }
  }
}
