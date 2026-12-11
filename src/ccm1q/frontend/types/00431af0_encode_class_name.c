/* 00431af0 encode_class_name (READ: a struct or class name encoded into the name buffer (the length, -1 past its size)) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
int __cdecl encode_class_name(int symbol, int name_buffer, int position, int buffer_size) __asm__("FUN_00431af0");

int __cdecl encode_class_name(int symbol, int name_buffer, int position, int buffer_size)
{
  unsigned int enclosing; // eax
  char *name; // [esp+10h] [ebp-14h]
  size_t name_bytes; // [esp+14h] [ebp-10h]
  int scope_class; // [esp+18h] [ebp-Ch]
  SdsNominalRecordCandidate *cursor; // [esp+20h] [ebp-4h] BYREF
  int enclosing_end; // [esp+34h] [ebp+10h]
  int colon_at; // [esp+34h] [ebp+10h]

  if ( position < 0 )
    return -1;
  if ( symbol )
  {
    cursor = (SdsNominalRecordCandidate *)symbol;
    if ( *(_BYTE *)(symbol + 20) == 120 )
    {
      scope_class = 121;
    }
    else if ( *(_BYTE *)(symbol + 20) == 116 )
    {
      scope_class = 117;
    }
    else
    {
      scope_class = 119;
    }
    do
      next_member_record(&cursor, &cursor);
    while ( cursor && cursor->record_class_14 != scope_class );
    if ( scope_class != 121 && cursor && cursor->type_header_18.kind_qualifiers )
    {
      enclosing = ccm_function_descriptor(&cursor->type_header_18);
      enclosing_end = encode_class_name(enclosing, name_buffer, position, buffer_size);
      if ( enclosing_end < 0 || enclosing_end + 1 > buffer_size )
        return -1;
      colon_at = enclosing_end - 1;
      *(_BYTE *)(colon_at + name_buffer) = 58;
      *(_BYTE *)(colon_at + 1 + name_buffer) = 58;
      position = colon_at + 2;
    }
    name = (char *)(symbol + 48);
    if ( (*(_BYTE *)(symbol + 11) & 1) != 0 )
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
    *(_BYTE *)(position + name_buffer) = 0;
    return position + 1;
  }
  else
  {
    return -1;
  }
}
