#include "compiler_abi.h"
#include "memory_options.h"
extern char *lib_strchr(const char *, int);
char *split_option_element(const SdsMultiOptionGroup *group, char *text)
{
  char *separator;

  if (!group->list_separator)
    return NULL;
  if (group->find_separator)
  {
    separator = group->find_separator(text);
    if (!*separator)
      return NULL;
  }
  else
  {
    separator = lib_strchr(text, group->list_separator);
    if (!separator)
      return NULL;
  }
  *separator = '\0';
  return separator + 1;
}
