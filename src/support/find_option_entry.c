#include "compiler_abi.h"
#include "ascii_text.h"
#include "memory_options.h"

char report_fatal_with_two_values(char *, int, int);
extern char str_unknown_option[];
SdsMultiOptionEntry *find_option_entry(const SdsMultiOptionGroup *group, char *name)
{
  for (SdsMultiOptionEntry *entry = group->entries; entry->name; ++entry)
    if (!compare_folded(name, entry->name))
      return entry;
  report_fatal_with_two_values(str_unknown_option, group->letter, (int)name);
  return NULL;
}
