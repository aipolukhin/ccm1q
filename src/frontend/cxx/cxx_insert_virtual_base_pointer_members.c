/* Traverses base paths and inserts one pointer member for each previously unseen virtual base. */
#include "compiler_abi.h"
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl cxx_insert_virtual_pointer_member(SdsSymbol *, SdsSymbol *, int *);
extern int __cdecl cxx_visit_base_once(SdsSymbol *base, SdsSymbol **visited, int *count);
void __cdecl cxx_insert_virtual_base_pointer_members(SdsSymbol *root_class, SdsSymbol **visited, int *count, SdsSymbol **insertion_point, int *pointer_bytes);

void __cdecl cxx_insert_virtual_base_pointer_members(
        SdsSymbol *root_class,
        SdsSymbol **visited,
        int *count,
        SdsSymbol **insertion_point,
        int *pointer_bytes)
{
  SdsSymbol *result;
  SdsSymbol *base;

  while ( 1 )
  {
    result = next_base_class_record(root_class);
    root_class = result;
    if ( !result )
      break;
    base = (SdsSymbol *)ccm_function_descriptor(&result->type_header);
    cxx_insert_virtual_base_pointer_members(base, visited, count, insertion_point, pointer_bytes);
    if ( (root_class->flags & 0x2000000) != 0 && !cxx_visit_base_once(base, visited, count) )
      *insertion_point = cxx_insert_virtual_pointer_member(*insertion_point, base, pointer_bytes);
  }
}
