/* Follows base records and reports 0 for no match, 1 for a matching direct-base edge or 2 when that edge is virtual. */
#include "compiler_abi.h"
#include "type_queries.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"

SdsSymbol *next_base_class_record(SdsSymbol *record);
int cxx_class_base_relationship(const SdsSymbol *target_class, SdsSymbol *base_scan)
{
  int relationship;
  SdsSymbol *base_class;

  while ( 1 )
  {
    base_scan = next_base_class_record(base_scan);
    if ( !base_scan )
      return 0;
    base_class = type_derivation_symbol(&base_scan->type_header);
    if ( base_class == target_class )
      break;
    relationship = cxx_class_base_relationship(target_class, base_class);
    if ( relationship )
      return relationship;
  }
  if ( (base_scan->flags & SDS_BASE_VIRTUAL) != 0 )
    return 2;
  else
    return 1;
}
