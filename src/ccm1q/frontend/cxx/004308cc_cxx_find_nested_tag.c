/* 004308cc cxx_find_nested_tag (READ: IDA searches the current class record chain and skips nested formal/member entries. Flag 1 gives tag-only lookup. Flag 2 retains a matching tag as a fallback.) */
#include "ccm1q_raw.h"
extern int __cdecl lib_strncmp(const char *, const char *, size_t) __asm__("_strncmp");
extern char identifier_text __asm__("DAT_004be4e0");
extern unsigned short symbol_length_limit __asm__("DAT_004a2764");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(
    SdsNominalRecordCandidate **, SdsNominalRecordCandidate **) __asm__("FUN_004870a2");
extern SdsNominalRecordCandidate **__cdecl next_member_record(
    SdsNominalRecordCandidate **, SdsNominalRecordCandidate **) __asm__("FUN_00486f3a");
SdsNominalRecordCandidate *__cdecl cxx_find_nested_tag(SdsNominalRecordCandidate *, char)
    __asm__("FUN_004308cc");

SdsNominalRecordCandidate *__cdecl cxx_find_nested_tag(SdsNominalRecordCandidate *cursor, char lookup_mode)
{
  SdsNominalRecordCandidate *matching_tag = nullptr;

  while ((cursor = cursor->next) != nullptr)
  {
    switch (cursor->record_class_14)
    {
      case 'b':
      case 'c':
        if (!(lookup_mode & 1)
            && !lib_strncmp(cursor->name_prefix_30, &identifier_text, symbol_length_limit))
          return cursor;
        break;
      case 'r':
        do
        {
          next_parameter_record(&cursor, &cursor);
          if (!cursor)
            return matching_tag;
        } while (cursor->record_class_14 != 's');
        break;
      case 't':
      case 'v':
      case 'x':
        if ((lookup_mode & 3)
            && !lib_strncmp(cursor->name_prefix_30, &identifier_text, symbol_length_limit))
        {
          if (lookup_mode & 1)
            return cursor;
          matching_tag = cursor;
        }
        if ((cursor->flags_08 & 0x4000u) || cursor->record_class_14 == 'x')
          break;
        do
        {
          next_member_record(&cursor, &cursor);
          if (!cursor)
            return matching_tag;
        } while (cursor->record_class_14 == 'b');
        break;
      case 'u':
      case 'w':
        return matching_tag;
      default:
        break;
    }
  }
  return matching_tag;
}
