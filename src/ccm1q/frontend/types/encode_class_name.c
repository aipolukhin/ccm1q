#include "compiler_abi.h"
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern size_t __cdecl lib_strlen(const char *Str);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
int __cdecl encode_class_name(int symbol, int name_buffer, int position, int buffer_size);

int __cdecl encode_class_name(int symbol, int name_buffer, int position, int buffer_size)
{
  unsigned int enclosing;
  char *name;
  size_t name_bytes;
  int scope_class;
  SdsSymbol *cursor;
  int enclosing_end;
  int colon_at;

  if ( position < 0 )
    return -1;
  if ( symbol )
  {
    cursor = (SdsSymbol *)symbol;
    if ( *(unsigned char *)(symbol + 20) == 120 )
    {
      scope_class = 121;
    }
    else if ( *(unsigned char *)(symbol + 20) == 116 )
    {
      scope_class = 117;
    }
    else
    {
      scope_class = 119;
    }
    do
      next_member_record(&cursor, &cursor);
    while ( cursor && cursor->record_class != scope_class );
    if ( scope_class != 121 && cursor && cursor->type_header.kind_qualifiers )
    {
      enclosing = ccm_function_descriptor(&cursor->type_header);
      enclosing_end = encode_class_name(enclosing, name_buffer, position, buffer_size);
      if ( enclosing_end < 0 || enclosing_end + 1 > buffer_size )
        return -1;
      colon_at = enclosing_end - 1;
      *(unsigned char *)(colon_at + name_buffer) = 58;
      *(unsigned char *)(colon_at + 1 + name_buffer) = 58;
      position = colon_at + 2;
    }
    name = (char *)(symbol + 48);
    if ( (*(unsigned char *)(symbol + 11) & 1) != 0 )
      name = (char *)(symbol + 49);
    name_bytes = lib_strlen(name) + 1;
    if ( (int)(position + name_bytes) <= buffer_size )
    {
      lib_strcpy((char *)(name_buffer + position), name);
      return position + name_bytes;
    }
    else
    {
      return -1;
    }
  }
  else if ( position + 1 <= buffer_size )
  {
    *(unsigned char *)(position + name_buffer) = 0;
    return position + 1;
  }
  else
  {
    return -1;
  }
}
