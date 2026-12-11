/* 00495d81 find_default_option_entry (READ: IDA 00495db1 returns the entry with flag bit zero set. The caller at 00495959 consumes the complete pointer.) */
#include "ccm1q_raw.h"
#include "memory_options.h"
extern char __cdecl report_fatal_with_value(char *, int) __asm__("FUN_00492780");
extern char str_no_default[] __asm__("s_-%c:_no_default_004b5f98");
SdsMultiOptionEntry *__cdecl find_default_option_entry(const SdsMultiOptionGroup *group) __asm__("FUN_00495d81");

SdsMultiOptionEntry *__cdecl find_default_option_entry(const SdsMultiOptionGroup *group)
{
  for (SdsMultiOptionEntry *entry = group->entries; entry->name; ++entry)
    if (entry->flags & SDS_OPTION_DEFAULT)
      return entry;
  report_fatal_with_value(str_no_default, group->letter);
  return NULL;
}
