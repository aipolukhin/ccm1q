#include "declarator_types.h"
#include "symbol_kinds.h"

SdsSymbol **next_member_record(SdsSymbol **cursor, SdsSymbol **start);
unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
size_t lib_strlen(const char *text);
char *lib_strcpy(char *destination, const char *source);

int encode_class_name(SdsSymbol *symbol, char *buffer, int position, int buffer_size)
{
  const char *name;
  size_t name_bytes;
  int end_kind;
  SdsSymbol *cursor;

  if (position < 0)
    return -1;
  if (!symbol)
  {
    if (position + 1 > buffer_size)
      return -1;
    buffer[position] = 0;
    return position + 1;
  }

  if (symbol->record_class == SDS_SYMBOL_ENUM_TAG)
    end_kind = SDS_SYMBOL_ENUM_END;
  else if (symbol->record_class == SDS_SYMBOL_STRUCT_TAG)
    end_kind = SDS_SYMBOL_STRUCT_END;
  else
    end_kind = SDS_SYMBOL_UNION_END;

  cursor = symbol;
  do
    next_member_record(&cursor, &cursor);
  while (cursor && cursor->record_class != end_kind);

  if (end_kind != SDS_SYMBOL_ENUM_END && cursor && cursor->type_header.kind_qualifiers)
  {
    SdsSymbol *enclosing = (SdsSymbol *)ccm_function_descriptor(&cursor->type_header);
    int end = encode_class_name(enclosing, buffer, position, buffer_size);
    if (end < 0 || end + 1 > buffer_size)
      return -1;

    buffer[end - 1] = ':';
    buffer[end] = ':';
    position = end + 1;
  }

  name = symbol->name;
  if (symbol->flags & SDS_TAG_ANONYMOUS_TYPEDEF)
    ++name;
  name_bytes = lib_strlen(name) + 1;
  if ((int)(position + name_bytes) > buffer_size)
    return -1;
  lib_strcpy(buffer + position, name);
  return position + name_bytes;
}
