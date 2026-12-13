#include "compiler_abi.h"
#include "statement_allocation.h"

extern unsigned int register_masks[24];
int sizeof_units(SdsTypeHeader *type_header);
int home_fits_entry(int symbol, int home, int record, unsigned int *kind_out, int *place_out)
{
  long long entry;

  if ( *(unsigned char *)(home + 92) == 97 )
    *kind_out = 1;
  else
    *kind_out = 2;
  *place_out = *(unsigned int *)(home + 88);
  if ( *kind_out == 2 && *place_out > 0 )
    return 1;
  entry = read_unmasked_statement_allocation((const SdsSourceStatement *)record);
  if ( *kind_out == 1 )
    return (register_masks[*place_out] & statement_allocation_registers(entry)) == 0;
  else
    return sizeof_units((SdsTypeHeader *)(*(unsigned int *)(symbol + 36) + 24)) + *place_out <= (int)entry;
}
