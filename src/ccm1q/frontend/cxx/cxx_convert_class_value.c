#include "compiler_abi.h"
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern int conversion_kind;
extern int conversion_class_test;
extern int __cdecl class_object_or_reference(SdsTypeHeader *type_header, int);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern unsigned int conversion_target_type[2];
extern int __cdecl convert_by_conversion_operator(int, int, SdsExpression **, unsigned char *);
extern int __cdecl cxx_rank_conversion_operator(SdsSymbol *conversion_operator);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
int __cdecl cxx_convert_class_value(SdsTypeHeader *type_header, SdsTypeHeader *target_type, SdsExpression **node_slot);

int __cdecl cxx_convert_class_value(SdsTypeHeader *type_header, SdsTypeHeader *target_type, SdsExpression **node_slot)
{
  SdsTypeDescriptor *class_descriptor;

  class_descriptor = struct_descriptor(type_header);
  conversion_kind = 8;
  conversion_class_test = class_object_or_reference(target_type, 0);
  copy_words8(conversion_target_type, target_type);
  if ( !convert_by_conversion_operator((int)class_descriptor, (int)cxx_rank_conversion_operator, node_slot, 0) )
    return 0;
  if ( node_slot && conversion_kind != 1 )
    *node_slot = backend_convert_expression_type(*node_slot, target_type);
  if ( conversion_kind == 4 )
    return 6;
  else
    return 5;
}
