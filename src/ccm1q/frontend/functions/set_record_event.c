#include "compiler_abi.h"
extern unsigned int statement_count;
extern SdsEventHandleRecord *__cdecl get_act_handle(unsigned int event_index);
SdsAction **__cdecl set_record_event(SdsAction **record, SdsAction *event_index);

SdsAction **__cdecl set_record_event(
        SdsAction **record,
        SdsAction *event_index)
{
  SdsAction **result;
  SdsAction **action_boundary;
  int at_function_end;

  if ( event_index == (SdsAction *)statement_count )
  {
    at_function_end = 1;
    event_index = (SdsAction *)(statement_count - 1);
  }
  else
  {
    at_function_end = 0;
  }
  record[11] = event_index;
  action_boundary = get_act_handle((unsigned int)event_index)->action_boundary;
  record[3] = action_boundary[4];
  record[2] = (SdsAction *)((unsigned int)record[2] & 0xFFFFFFFB);
  result = action_boundary;
  if ( ((unsigned char)action_boundary[5] & 1) != 0 )
  {
    result = record;
    record[2] = (SdsAction *)((unsigned int)record[2] | 4);
  }
  if ( at_function_end )
  {
    record[2] = (SdsAction *)((unsigned int)record[2] | 0x40000);
    return record;
  }
  return result;
}
