#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "symbol_kinds.h"

extern char str_remove_life[];
int remove_life(unsigned int *list, unsigned int *life)
{
  unsigned int *cell;
  unsigned int *link_cell;

  for ( link_cell = list; list; link_cell = (unsigned int *)*link_cell )
  {
    cell = (unsigned int *)*link_cell;
    if ( ((const SdsSourceLocationRecord *)cell)->record_class != SDS_SYMBOL_OBJECT_PIECE || cell == life )
      break;
  }
  if ( cell != life )
    report_internal_error(str_remove_life);
  *link_cell = *cell;
  --list[1];
  return (int)list;
}
