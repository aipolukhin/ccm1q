#include "compiler_abi.h"
#include "declarator_types.h"
#include "record_copy.h"
#include "symbol_kinds.h"

SdsSymbol **next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
unsigned int parameter_bytes(const SdsFunctionDescriptor *descriptor)
{
  SdsTypeHeader type_header;
  SdsSymbol *record;
  SdsSymbol *cursor;
  int byte_count;

  byte_count = 0;
  cursor = (SdsSymbol *)descriptor;
  while ( 1 )
  {
    record = *next_parameter_record(&cursor, &cursor);
    if ( record->record_class == SDS_SYMBOL_FORMAL_END )
      break;
    copy_type_header(&type_header, &record->type_header);
    if ( !type_header.kind_qualifiers )
      type_header.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
    allocate_member_offset(&byte_count, &type_header, SDS_LAYOUT_PARAMETER, 0);
  }
  return byte_count;
}
