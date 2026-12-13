/* Searches the base graph by base record identity and updates inherited access on the path back, with private access taking precedence. */
#include "compiler_abi.h"
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
int __cdecl cxx_find_base_record_access(SdsSymbol *target_base, SdsSymbol *base_scan, unsigned int *access_out);

int __cdecl cxx_find_base_record_access(SdsSymbol *target_base, SdsSymbol *base_scan, unsigned int *access_out)
{
  unsigned int base_class_address;

  do
  {
    base_scan = next_base_class_record(base_scan);
    if ( !base_scan )
      return 0;
    if ( base_scan == target_base )
      break;
    base_class_address = ccm_function_descriptor(&base_scan->type_header);
  }
  while ( !cxx_find_base_record_access(target_base, (SdsSymbol *)base_class_address, access_out) );
  if ( *access_out != -1 && (base_scan->flags & 0x1800) != 0 )
  {
    if ( (base_scan->flags & 0x800) != 0 )
      *access_out = -1;
    else
      *access_out = 1;
  }
  return 1;
}
