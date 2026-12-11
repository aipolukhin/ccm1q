/* 00495c8a split_option_element (READ: IDA 00495c8a–00495d1a: terminates an option element at the group separator and returns the remaining elements.) */
#include "ccm1q_raw.h"
#include "memory_options.h"
extern char *__cdecl lib_strchr(const char *, int) __asm__("_strchr");
char *__cdecl split_option_element(const SdsMultiOptionGroup *group, char *text) __asm__("FUN_00495c8a");

char *__cdecl split_option_element(const SdsMultiOptionGroup *group, char *text)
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
