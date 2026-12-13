/* Checks for the same base record in the immediate base list. */
#include "compiler_abi.h"
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
int __cdecl cxx_has_direct_base_record(SdsSymbol *target_base, SdsSymbol *base_scan);

int __cdecl cxx_has_direct_base_record(SdsSymbol *target_base, SdsSymbol *base_scan)
{
  while ( 1 )
  {
    base_scan = next_base_class_record(base_scan);
    if ( !base_scan )
      break;
    if ( base_scan == target_base )
      return 1;
  }
  return 0;
}
