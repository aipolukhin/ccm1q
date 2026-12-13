#include "compiler_abi.h"
#include "options_file.h"
extern int __cdecl header_is_arithmetic(SdsTypeHeader *type_header);
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern int __cdecl derivation_has_kind16(SdsTypeHeader *type_header);
int __cdecl header_is_scalar(SdsTypeHeader *type_header);

int __cdecl header_is_scalar(SdsTypeHeader *type_header)
{
  return header_is_arithmetic(type_header) || header_is_pointer(type_header) || compiler_options.dialect && derivation_has_kind16(type_header);
}
