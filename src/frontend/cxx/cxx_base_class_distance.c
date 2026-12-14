/* Returns the number of edges on the first discovered path from a class to a requested ancestor, or zero. */
#include "compiler_abi.h"
#include "type_queries.h"

SdsSymbol *next_base_class_record(SdsSymbol *record);
int cxx_base_class_distance(SdsSymbol *base_cursor, const SdsSymbol *requested_base)
{
  int nested_distance;
  const SdsSymbol *base_type;

  while ( 1 )
  {
    base_cursor = next_base_class_record(base_cursor);
    if ( !base_cursor )
      break;
    base_type = type_derivation_symbol(&base_cursor->type_header);
    if ( requested_base == base_type )
      return 1;
    nested_distance = cxx_base_class_distance((SdsSymbol *)base_type, requested_base);
    if ( nested_distance )
      return nested_distance + 1;
  }
  return 0;
}
