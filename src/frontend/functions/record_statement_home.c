#include "compiler_abi.h"
#include "statement_allocation.h"

extern unsigned int register_masks[24];
unsigned int record_statement_home(const SdsSourceStatement *statement, int location_kind, int location_index)
{
  if ( location_kind == 1 )
    return update_statement_allocation(statement, 0, register_masks[location_index]);
  else
    return update_statement_allocation(statement, location_index, 0);
}
