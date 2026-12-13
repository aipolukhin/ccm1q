#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeader *type_header, int allocation_mode, void **diagnostic_context);
int __cdecl parameter_bytes(SdsSymbol *descriptor);

int __cdecl parameter_bytes(SdsSymbol *descriptor)
{
  SdsTypeHeader type_header;
  SdsSymbol *record;
  SdsSymbol *cursor;
  int byte_count;

  byte_count = 0;
  cursor = descriptor;
  while ( 1 )
  {
    record = *next_parameter_record(&cursor, &cursor);
    if ( record->record_class == SDS_SYMBOL_FORMAL_END )
      break;
    copy_words8(&type_header, &record->type_header.kind_qualifiers);
    if ( !type_header.kind_qualifiers )
      type_header.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
    allocate_member_offset(&byte_count, &type_header, 3, 0);
  }
  return byte_count;
}
