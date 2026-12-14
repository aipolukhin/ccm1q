#include "compiler_abi.h"
#include "flow_lists.h"
#include "driver_diagnostics.h"

extern char str_too_many_actions[];
extern unsigned int statement_count;
unsigned int action_event_index(SdsSourceStatement *statement)
{
  if ( statement->statement_index != (unsigned int)-1 )
    return statement->statement_index;
  if ( statement_count + 1 >= 0xFFFFFFFE )
    report_internal_error(str_too_many_actions);
  append_index_entry(&action_handle_chunks, statement);
  return statement_count++;
}
