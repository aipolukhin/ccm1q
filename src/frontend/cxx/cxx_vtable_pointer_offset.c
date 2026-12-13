/* Resolves the offset of the virtual table pointer through the primary base chain. */
#include "compiler_abi.h"
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl cxx_find_vtable_pointer(SdsSymbol *descriptor);
extern char __cdecl ccm_template_error(char *);
extern char str_vtpoff[];
int __cdecl cxx_vtable_pointer_offset(SdsSymbol *record);

int __cdecl cxx_vtable_pointer_offset(SdsSymbol *record)
{
  SdsSymbol *primary_base;
  SdsSymbol *primary_base_type;
  SdsSymbol *vtable_member;

  primary_base = next_base_class_record(record);
  if ( primary_base )
  {
    if ( (primary_base->flags & 0x2000000) == 0 )
    {
      primary_base_type = (SdsSymbol *)ccm_function_descriptor(&primary_base->type_header);
      if ( (primary_base_type->flags & 0x10) != 0 )
        return cxx_vtable_pointer_offset(primary_base_type);
    }
  }
  vtable_member = cxx_find_vtable_pointer(record);
  if ( !vtable_member )
    ccm_template_error(str_vtpoff);
  return vtable_member->payload;
}
