/* Tests whether any direct or inherited base of the class is marked virtual. */
#include "compiler_abi.h"
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
int __cdecl cxx_has_virtual_base(SdsSymbol *class_or_base);

int __cdecl cxx_has_virtual_base(SdsSymbol *class_or_base)
{
  SdsSymbol *inherited_type;

  while ( 1 )
  {
    class_or_base = next_base_class_record(class_or_base);
    if ( !class_or_base )
      break;
    inherited_type = (SdsSymbol *)ccm_function_descriptor(&class_or_base->type_header);
    if ( (class_or_base->flags & 0x2000000) != 0 || cxx_has_virtual_base(inherited_type) )
      return 1;
  }
  return 0;
}
