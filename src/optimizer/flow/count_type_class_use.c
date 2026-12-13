#include "compiler_abi.h"
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern int __cdecl note_alias_read(unsigned int alias_class, SdsExpression *expression);
SdsExpression *__cdecl count_type_class_use(SdsExpression *type_header);

SdsExpression *__cdecl count_type_class_use(SdsExpression *type_header)
{
  unsigned int type_class;
  SdsExpression *result;

  type_class = backend_type_class(&type_header->type_header);
  note_alias_read(type_class, type_header);
  result = type_header;
  if ( (type_header->flags & 4) != 0 )
    return (SdsExpression *)note_alias_read(type_header->saved_type_class, type_header);
  return result;
}
