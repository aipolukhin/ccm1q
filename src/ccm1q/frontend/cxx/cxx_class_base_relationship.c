/* Follows base records and reports 0 for no match, 1 for a matching direct-base edge or 2 when that edge is virtual. */
#include "compiler_abi.h"
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
int __cdecl cxx_class_base_relationship(int target_class, SdsSymbol *base_scan);

int __cdecl cxx_class_base_relationship(int target_class, SdsSymbol *base_scan)
{
  int relationship;
  unsigned int base_class_address;

  while ( 1 )
  {
    base_scan = next_base_class_record(base_scan);
    if ( !base_scan )
      return 0;
    base_class_address = ccm_function_descriptor(&base_scan->type_header);
    if ( base_class_address == target_class )
      break;
    relationship = cxx_class_base_relationship(target_class, (SdsSymbol *)base_class_address);
    if ( relationship )
      return relationship;
  }
  if ( (base_scan->flags & 0x2000000) != 0 )
    return 2;
  else
    return 1;
}
