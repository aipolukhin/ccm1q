/* 00495d1b find_option_entry (READ: IDA 00495d53 returns a complete entry pointer in EAX, used as an address at 00495930 and 00495978.) */
#include "ccm1q_raw.h"
#include "memory_options.h"
extern int __cdecl compare_folded(_BYTE *, char *) __asm__("FUN_00492602");
extern char __cdecl report_fatal_with_two_values(char *, int, int) __asm__("FUN_00492590");
extern char str_unknown_option[] __asm__("s_-%c:_unknown_'%s'_option_004b5ee0");
SdsMultiOptionEntry *__cdecl find_option_entry(const SdsMultiOptionGroup *group, char *name)
    __asm__("FUN_00495d1b");

SdsMultiOptionEntry *__cdecl find_option_entry(const SdsMultiOptionGroup *group, char *name)
{
  for (SdsMultiOptionEntry *entry = group->entries; entry->name; ++entry)
    if (!compare_folded((_BYTE *)name, entry->name))
      return entry;
  report_fatal_with_two_values(str_unknown_option, group->letter, (int)name);
  return NULL;
}
