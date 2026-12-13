#include "compiler_abi.h"
#include "memory_options.h"
extern int __cdecl ccm1q_table_failure(char *, int);
extern char __cdecl report_fatal_with_value(char *, int);
extern char __cdecl report_fatal_with_two_values(char *, int, int);
extern char *__cdecl split_option_element(const SdsMultiOptionGroup *, char *);
extern SdsMultiOptionEntry *__cdecl find_option_entry(const SdsMultiOptionGroup *, char *);
extern SdsMultiOptionEntry *__cdecl find_default_option_entry(const SdsMultiOptionGroup *);
extern int __cdecl read_option_boolean(char *, int, const char *);
extern char *__cdecl lib_strchr(const char *, int);
extern unsigned long __cdecl lib_strtoul(const char *, char **, int);
extern char str_not_in_opt_multi[];
extern char str_null_list_element[];
extern char str_multiple_definitions_of[];
extern char str_can_t_append_with[];
extern char str_no_definition_given_for[];
extern char str_requires_a_number[];
extern char str_can_t_assign_a_value_to[];
extern char empty_option_value[];
void __cdecl read_option_list(int letter, char *text, const SdsMultiOptionGroup *group)
;

void __cdecl read_option_list(int letter, char *text, const SdsMultiOptionGroup *group)
{
  while (group->letter != letter)
  {
    if (!group->letter)
    {
      ccm1q_table_failure(str_not_in_opt_multi, letter);
      return;
    }
    ++group;
  }

  do
  {
    SdsMultiOptionEntry *entry;
    int append = group->append_prefix && *text == group->append_prefix;
    if (append)
      ++text;

    char *next = split_option_element(group, text);
    if (!*text)
      report_fatal_with_value(str_null_list_element, letter);
    char *value = lib_strchr(text, group->assignment_separator
                                         ? group->assignment_separator : '=');
    if (value)
    {
      *value++ = '\0';
      if (!*value)
        value = NULL;
      entry = find_option_entry(group, text);
    }
    else if (group->assignment_separator)
    {
      value = text;
      entry = find_default_option_entry(group);
    }
    else
    {
      entry = find_option_entry(group, text);
    }

    if (!(entry->flags & SDS_OPTION_REPEATABLE) && (entry->flags & SDS_OPTION_SPECIFIED))
      report_fatal_with_two_values(str_multiple_definitions_of, letter, (int)entry->name);
    entry->flags |= SDS_OPTION_SPECIFIED;
    if (entry->specified)
      *entry->specified = 1;
    if (entry->append_mode)
      *entry->append_mode = (char)append;
    else if (append)
      report_fatal_with_two_values(str_can_t_append_with, letter, (int)entry->name);
    if (!value && !(entry->flags & SDS_OPTION_VALUE_OPTIONAL))
      report_fatal_with_two_values(str_no_definition_given_for, letter, (int)entry->name);

    if (entry->destination && (entry->flags & (SDS_OPTION_BYTE | SDS_OPTION_WORD | SDS_OPTION_DWORD)))
    {
      int number = 1;
      if (entry->flags & SDS_OPTION_BOOLEAN)
        number = read_option_boolean(value, letter, entry->name);
      else if (value)
      {
        char *end;
        unsigned long parsed = lib_strtoul(value, &end, 0);
        if (value != end && (entry->flags & SDS_OPTION_KM_SUFFIX))
        {
          if (*end == 'K' || *end == 'k')
          {
            parsed <<= 10;
            ++end;
          }
          else if (*end == 'M' || *end == 'm')
          {
            parsed <<= 20;
            ++end;
          }
        }
        if (*end)
          report_fatal_with_two_values(str_requires_a_number, letter, (int)entry->name);
        number = (int)parsed;
      }

      if (entry->flags & SDS_OPTION_WORD)
      {
        if (number > 32767)
          number = 32767;
        if (number < -32767)
          number = -32767;
        *(short *)entry->destination = (short)number;
      }
      else if (entry->flags & SDS_OPTION_BYTE)
      {
        if (number > 127)
          number = 127;
        if (number < -127)
          number = -127;
        *(signed char *)entry->destination = (signed char)number;
      }
      else
        *(int *)entry->destination = number;
    }
    else if (entry->destination)
      *(char **)entry->destination = value ? value : empty_option_value;
    else if (value)
      report_fatal_with_two_values(str_can_t_assign_a_value_to, letter, (int)entry->name);

    text = next;
  } while (text);
}
