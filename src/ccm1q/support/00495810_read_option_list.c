/* 00495810 read_option_list (READ: IDA 00495810–00495c89: reads one group of comma-delimited option entries and updates their destinations. Call at 004917ae ignores EAX.) */
#include "ccm1q_raw.h"
#include "memory_options.h"
extern int __cdecl ccm1q_table_failure(char *, int) __asm__("FUN_0048f790");
extern char __cdecl report_fatal_with_value(char *, int) __asm__("FUN_00492780");
extern char __cdecl report_fatal_with_two_values(char *, int, int) __asm__("FUN_00492590");
extern char *__cdecl split_option_element(const SdsMultiOptionGroup *, char *) __asm__("FUN_00495c8a");
extern SdsMultiOptionEntry *__cdecl find_option_entry(const SdsMultiOptionGroup *, char *) __asm__("FUN_00495d1b");
extern SdsMultiOptionEntry *__cdecl find_default_option_entry(const SdsMultiOptionGroup *) __asm__("FUN_00495d81");
extern int __cdecl read_option_boolean(char *, int, const char *) __asm__("FUN_00495ddb");
extern char *__cdecl lib_strchr(const char *, int) __asm__("_strchr");
extern unsigned long __cdecl lib_strtoul(const char *, char **, int) __asm__("_strtoul");
extern char str_not_in_opt_multi[] __asm__("s_-%c:_not_in_opt_multi_004b5fd0");
extern char str_null_list_element[] __asm__("s_-%c:_null_list_element_004b5ec8");
extern char str_multiple_definitions_of[] __asm__("s_-%c:_multiple_definitions_of_'%s_004b5f00");
extern char str_can_t_append_with[] __asm__("s_-%c:_can't_append_with_'%s'_004b5f58");
extern char str_no_definition_given_for[] __asm__("s_-%c:_no_definition_given_for_'%s_004b5f30");
extern char str_requires_a_number[] __asm__("s_-%c:_'%s'_requires_a_number_004b5f78");
extern char str_can_t_assign_a_value_to[] __asm__("s_-%c:_can't_assign_a_value_to_'%s_004b5fa8");
extern char empty_option_value[] __asm__("DAT_004b6064");
void __cdecl read_option_list(int letter, char *text, const SdsMultiOptionGroup *group)
    __asm__("FUN_00495810");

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
