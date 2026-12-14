#include "compiler_abi.h"
#include "driver_diagnostics.h"

extern char str_too_many_actions[];
extern unsigned int statement_count;
unsigned int action_event_index(int action_handle_address)
{
  const SdsSourceStatement *statement = (const SdsSourceStatement *)action_handle_address;
  if ( statement->statement_index != (unsigned int)-1 )
    return statement->statement_index;
  if ( statement_count + 1 >= 0xFFFFFFFE )
    report_internal_error(str_too_many_actions);
  append_index_entry(&action_handle_chunks, (void *)action_handle_address);
  return statement_count++;
}
