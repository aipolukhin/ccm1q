#include "compiler_abi.h"
#include "flow_lists.h"
#include "symbol_kinds.h"

int add_location_life(int variable, int home_class, int home_value, int event)
{
  SdsSourceVariableAnalysis *binding = (SdsSourceVariableAnalysis *)variable;
  SdsSourceLocationRecord *record;

  record = add_sclife(binding, home_class, home_value, event, 0);
  if ( record )
  {
    if ( (binding->flags & SDS_SYMBOL_SUPPRESS_OUTPUT) != 0 )
      record->flags |= SDS_SYMBOL_SUPPRESS_OUTPUT;
    else
      return (int)add_lifetime_label(record, home_class, home_value, binding);
  }
  return (int)record;
}
