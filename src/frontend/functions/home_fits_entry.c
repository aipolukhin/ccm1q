#include "compiler_abi.h"
#include "symbol_kinds.h"
#include "ir_action_codes.h"
#include "statement_allocation.h"

extern unsigned int register_masks[24];
int sizeof_units(SdsTypeHeader *type_header);
int home_fits_entry(int symbol, int home, int record, unsigned int *kind_out, int *place_out)
{
  long long entry;
  const SdsSourceBinding *binding = (const SdsSourceBinding *)home;

  if ( binding->location_class == SDS_SYMBOL_REGISTER_OBJECT )
    *kind_out = SDS_HOME_REGISTER;
  else
    *kind_out = SDS_HOME_FRAME;
  *place_out = binding->location_value;
  if ( *kind_out == SDS_HOME_FRAME && *place_out > 0 )
    return 1;
  entry = read_unmasked_statement_allocation((const SdsSourceStatement *)record);
  if ( *kind_out == SDS_HOME_REGISTER )
    return (register_masks[*place_out] & statement_allocation_registers(entry)) == 0;
  const SdsSourceScopeOwner *owner = (const SdsSourceScopeOwner *)symbol;
  SdsSourceVariableAnalysis *variable = owner->source_analysis_or_payload;
  return sizeof_units(&variable->type_header) + *place_out <= (int)entry;
}
