/* Read the byte size of a type. Diagnose zero size and substitute one. */
#include "compiler_abi.h"
extern int __cdecl sizeof_units(SdsTypeHeader *type_header);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_invalid_zero_sized_object[];
int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);

int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header)
{
  int object_bytes;

  object_bytes = sizeof_units(type_header);
  if ( object_bytes )
    return object_bytes;
  ccm_raw_template_message(str_invalid_zero_sized_object);
  return 1;
}
