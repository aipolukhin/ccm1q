#include "compiler_abi.h"
#include "memory_options.h"
extern char __cdecl report_fatal_with_value(char *, int);
extern char str_no_default[];
SdsMultiOptionEntry *__cdecl find_default_option_entry(const SdsMultiOptionGroup *group);

SdsMultiOptionEntry *__cdecl find_default_option_entry(const SdsMultiOptionGroup *group)
{
  for (SdsMultiOptionEntry *entry = group->entries; entry->name; ++entry)
    if (entry->flags & SDS_OPTION_DEFAULT)
      return entry;
  report_fatal_with_value(str_no_default, group->letter);
  return NULL;
}
