#include "compiler_abi.h"
#include "type_queries.h"
#include "driver_diagnostics.h"

SdsTypeDescriptor *struct_descriptor(SdsTypeHeader *type_header);
extern char unnamed_incomplete_type_text;

enum { SDS_TAG_HAS_NAME = 0x40 };
extern char str_not_completely_defined[];
SdsTypeDescriptor *complete_struct_descriptor(SdsTypeHeader *type_header)
{
  const char *type_name;
  const char *descriptor_name;
  SdsTypeDescriptor *descriptor;

  descriptor = struct_descriptor(type_header);
  if ( !descriptor->size )
  {
    if ( (descriptor->tag_flags & SDS_TAG_HAS_NAME) != 0 )
      descriptor_name = ((SdsSymbol *)descriptor)->name;
    else
      descriptor_name = &unnamed_incomplete_type_text;
    type_name = describe_type_text(&descriptor->alias_type);
    report_error_with_two_texts(str_not_completely_defined, type_name, descriptor_name);
  }
  return descriptor;
}
