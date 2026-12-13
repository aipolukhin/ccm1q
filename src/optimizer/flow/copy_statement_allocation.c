#include "compiler_abi.h"
#include "statement_allocation.h"

int copy_statement_allocation(SdsSourceStatement *destination, const SdsSourceStatement *source)
{
  long long allocation = read_statement_allocation(source);
  return update_statement_allocation(destination, (int)allocation,
                                     statement_allocation_registers(allocation));
}
