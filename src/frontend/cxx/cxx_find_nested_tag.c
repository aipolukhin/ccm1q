#include "compiler_abi.h"
#include "symbol_kinds.h"
extern int __cdecl lib_strncmp(const char *, const char *, size_t);
extern char identifier_text;
extern unsigned short symbol_length_limit;
extern SdsSymbol **__cdecl next_parameter_record(
    SdsSymbol **, SdsSymbol **);
extern SdsSymbol **__cdecl next_member_record(
    SdsSymbol **, SdsSymbol **);
SdsSymbol *__cdecl cxx_find_nested_tag(SdsSymbol *, char)
;

SdsSymbol *__cdecl cxx_find_nested_tag(SdsSymbol *cursor, char lookup_mode)
{
  SdsSymbol *matching_tag = 0;

  while ((cursor = cursor->next) != 0)
  {
    switch (cursor->record_class)
    {
      case SDS_SYMBOL_MEMBER:
      case SDS_SYMBOL_TYPEDEF:
        if (!(lookup_mode & 1)
            && !lib_strncmp(cursor->name, &identifier_text, symbol_length_limit))
          return cursor;
        break;
      case SDS_SYMBOL_FORMAL_LIST:
        do
        {
          next_parameter_record(&cursor, &cursor);
          if (!cursor)
            return matching_tag;
        } while (cursor->record_class != SDS_SYMBOL_FORMAL_END);
        break;
      case SDS_SYMBOL_STRUCT_TAG:
      case SDS_SYMBOL_UNION_TAG:
      case SDS_SYMBOL_ENUM_TAG:
        if ((lookup_mode & 3)
            && !lib_strncmp(cursor->name, &identifier_text, symbol_length_limit))
        {
          if (lookup_mode & 1)
            return cursor;
          matching_tag = cursor;
        }
        if ((cursor->flags & 0x4000u) || cursor->record_class == SDS_SYMBOL_ENUM_TAG)
          break;
        do
        {
          next_member_record(&cursor, &cursor);
          if (!cursor)
            return matching_tag;
        } while (cursor->record_class == SDS_SYMBOL_MEMBER);
        break;
      case SDS_SYMBOL_STRUCT_END:
      case SDS_SYMBOL_UNION_END:
        return matching_tag;
      default:
        break;
    }
  }
  return matching_tag;
}
