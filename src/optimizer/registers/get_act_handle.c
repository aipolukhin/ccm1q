#include "compiler_abi.h"
#include "driver_diagnostics.h"

extern char str_get_act_handle[];
extern unsigned int statement_count;
SdsEventHandleRecord *get_act_handle(unsigned int event_index)
{
  if ( statement_count <= event_index )
    report_internal_error(str_get_act_handle);
  return get_handle(&action_handle_chunks, event_index);
}
