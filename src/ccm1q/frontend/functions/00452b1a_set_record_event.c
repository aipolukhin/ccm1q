/* 00452b1a set_record_event (READ: the record's event index (+0x2c; the statement count taken as the last, flag 0x40000), its +0x0c the event's boundary slot's +0x10, flag 4 from the slot's +0x14 bit 1 (get_act_handle)) */
#include "ccm1q_raw.h"
extern unsigned int statement_count __asm__("DAT_004bd648");
extern SdsEventHandleRecordCandidate *__cdecl get_act_handle(unsigned int event_index) __asm__("FUN_00449627");
SdsCompilerActionCandidate **__cdecl set_record_event(SdsCompilerActionCandidate **record, SdsCompilerActionCandidate *event_index) __asm__("FUN_00452b1a");

SdsCompilerActionCandidate **__cdecl set_record_event(
        SdsCompilerActionCandidate **record,
        SdsCompilerActionCandidate *event_index)
{
  SdsCompilerActionCandidate **result; // eax
  SdsCompilerActionCandidate **action_boundary_slot_10; // [esp+Ch] [ebp-10h]
  int at_function_end; // [esp+14h] [ebp-8h]

  if ( event_index == (SdsCompilerActionCandidate *)statement_count )
  {
    at_function_end = 1;
    event_index = (SdsCompilerActionCandidate *)(statement_count - 1);
  }
  else
  {
    at_function_end = 0;
  }
  record[11] = event_index;
  action_boundary_slot_10 = get_act_handle((unsigned int)event_index)->action_boundary_slot_10;
  record[3] = action_boundary_slot_10[4];
  record[2] = (SdsCompilerActionCandidate *)((unsigned int)record[2] & 0xFFFFFFFB);
  result = action_boundary_slot_10;
  if ( ((_BYTE)action_boundary_slot_10[5] & 1) != 0 )
  {
    result = record;
    record[2] = (SdsCompilerActionCandidate *)((unsigned int)record[2] | 4);
  }
  if ( at_function_end )
  {
    record[2] = (SdsCompilerActionCandidate *)((unsigned int)record[2] | 0x40000);
    return record;
  }
  return result;
}
