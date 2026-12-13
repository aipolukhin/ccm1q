/* Searches the primary nonvirtual base chain for an existing virtual slot. */
#include "compiler_abi.h"
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int __cdecl cxx_find_virtual_slot(SdsSymbol *, char *Str2, SdsTypeHeader *first_type);
extern char identifier_text;
int __cdecl cxx_get_inherited_virtual_slot(SdsSymbol *class_record, SdsTypeHeader *requested_type);

int __cdecl cxx_get_inherited_virtual_slot(SdsSymbol *class_record, SdsTypeHeader *requested_type)
{
  SdsSymbol *base_record;
  int slot;

  base_record = next_base_class_record(class_record);
  if ( !base_record )
    return -1;
  if ( (base_record->flags & 0x2000000) != 0 )
    return -1;
  SdsSymbol *base_class = (SdsSymbol *)ccm_function_descriptor(&base_record->type_header);
  if ( (base_class->flags & 0x10) == 0 )
    return -1;
  slot = cxx_find_virtual_slot(base_class, &identifier_text, requested_type);
  if ( slot == -1 )
    return cxx_get_inherited_virtual_slot(base_class, requested_type);
  else
    return slot;
}
