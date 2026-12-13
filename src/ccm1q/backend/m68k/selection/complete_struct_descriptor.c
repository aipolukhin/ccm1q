#include "compiler_abi.h"
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern char unnamed_incomplete_type_text;

enum { SDS_TAG_HAS_NAME = 0x40 };
extern unsigned int __cdecl describe_type_text(SdsTypeHeader *);
extern int __cdecl report_error_with_two_texts(char *Format, int, int);
extern char str_not_completely_defined[];
SdsTypeDescriptor *__cdecl complete_struct_descriptor(SdsTypeHeader *type_header);

SdsTypeDescriptor *__cdecl complete_struct_descriptor(SdsTypeHeader *type_header)
{
  int type_name;
  unsigned char *descriptor_name;
  SdsTypeDescriptor *descriptor;

  descriptor = struct_descriptor(type_header);
  if ( !descriptor->size )
  {
    if ( (descriptor->tag_flags & SDS_TAG_HAS_NAME) != 0 )
      descriptor_name = (unsigned char *)((SdsSymbol *)descriptor)->name;
    else
      descriptor_name = (unsigned char *)&unnamed_incomplete_type_text;
    type_name = describe_type_text(&descriptor->alias_type);
    report_error_with_two_texts(str_not_completely_defined, type_name, (int)descriptor_name);
  }
  return descriptor;
}
