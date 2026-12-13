#include "compiler_abi.h"
#include "flow_lists.h"
#include "symbol_kinds.h"

unsigned int add_lifetime_label(int, unsigned int, int, int, int);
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
      return add_lifetime_label((int)record, record->event_position, home_class, home_value, variable);
  }
  return (int)record;
}
