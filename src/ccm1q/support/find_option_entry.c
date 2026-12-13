#include "compiler_abi.h"
#include "memory_options.h"
extern int __cdecl compare_folded(unsigned char *, char *);
extern char __cdecl report_fatal_with_two_values(char *, int, int);
extern char str_unknown_option[];
SdsMultiOptionEntry *__cdecl find_option_entry(const SdsMultiOptionGroup *group, char *name)
;

SdsMultiOptionEntry *__cdecl find_option_entry(const SdsMultiOptionGroup *group, char *name)
{
  for (SdsMultiOptionEntry *entry = group->entries; entry->name; ++entry)
    if (!compare_folded((unsigned char *)name, entry->name))
      return entry;
  report_fatal_with_two_values(str_unknown_option, group->letter, (int)name);
  return NULL;
}
