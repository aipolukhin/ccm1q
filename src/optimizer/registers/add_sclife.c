#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "flow_lists.h"
#include "symbol_kinds.h"

extern char str_add_sclife_end[];
extern unsigned int statement_count;
extern char str_add_sclife[];
extern char str_add_sclife_al_ll[];

SdsSourceLocationRecord *add_sclife(SdsSourceVariableAnalysis *variable, int location_kind,
                                  int location_bits, unsigned int event_index, int record_label)
{
  unsigned int requested_event = event_index;
  int at_function_end = event_index == statement_count;
  if ( at_function_end )
  {
    if ( location_kind )
      report_internal_error(str_add_sclife_end);
    event_index = statement_count - 1;
  }

  if ( variable->storage_class != SDS_SYMBOL_SPLIT_OBJECT )
  {
    if ( variable->storage_class != SDS_SYMBOL_FRAME_OBJECT )
      report_internal_error(str_add_sclife);
    variable->storage_class = SDS_SYMBOL_SPLIT_OBJECT;
    variable->storage_value = 0;
  }

  unsigned int location = (location_bits & SDS_LOCATION_VALUE_MASK)
                        | (((unsigned int)location_kind & SDS_LOCATION_KIND_MASK) << SDS_LOCATION_KIND_SHIFT);
  SdsSourceLocationRecord **link = (SdsSourceLocationRecord **)&variable->location_records;
  while ( *link )
  {
    SdsSourceLocationRecord *record = *link;
    if ( record->record_class != SDS_SYMBOL_OBJECT_PIECE || record->event_position > event_index )
      break;
    if ( record->event_position == event_index )
    {
      int has_location = (record->packed_location >> SDS_LOCATION_KIND_SHIFT) & SDS_LOCATION_KIND_MASK;
      if ( has_location && location_kind )
        report_internal_error(str_add_sclife_al_ll);
      if ( !location_kind && (has_location || !(record->flags & SDS_LOCATION_FUNCTION_END)) )
        return 0;

      record->packed_location = location;
      if ( at_function_end )
        record->flags |= SDS_LOCATION_FUNCTION_END;
      return record;
    }
    link = &record->next;
  }

  SdsSourceLocationRecord *record = allocate_location_symbol();
  record->packed_location = location;
  record->next = *link;
  record->event_position = event_index;
  if ( at_function_end )
    record->flags |= SDS_LOCATION_FUNCTION_END;
  if ( record_label )
    set_record_event(record, requested_event);
  *link = record;
  ++variable->storage_value;
  return record;
}
