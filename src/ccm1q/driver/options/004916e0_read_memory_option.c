/* 004916e0 read_memory_option (READ: IDA 004916e0–004919b2: parses M, =maximum[:scale] or a list of memory options. Call at 00418717 ignores EAX.) */
#include "ccm1q_raw.h"
#include "memory_options.h"
extern long __cdecl lib_strtol(const char *, char **, int) __asm__("_strtol");
extern char __cdecl report_fatal_error(char *) __asm__("FUN_004916b0");
extern char __cdecl report_fatal_with_text(char *, int) __asm__("FUN_00490630");
extern int *__cdecl power_of_two(int) __asm__("FUN_0048ff80");
extern int __cdecl parse_memory_bytes(const char *, char **, int) __asm__("FUN_00491b96");
extern int __cdecl count_virtual_pool_bytes(const SdsVirtualPoolOptions *) __asm__("FUN_00491b1b");
extern void __cdecl resize_virtual_pool_options(int) __asm__("FUN_004919b3");
extern void __cdecl read_option_list(int, char *, const SdsMultiOptionGroup *) __asm__("FUN_00495810");
extern SdsVirtualPoolOptions *virtual_pool_options __asm__("PTR_DAT_004b59c0");
extern SdsVirtualPoolOptions fixed_virtual_pool_options[] __asm__("DAT_004a2bc8");
extern const SdsMultiOptionGroup memory_option_groups[] __asm__("DAT_004b5b98");
extern short pool_disk_disabled __asm__("DAT_004b59c4");
extern short pool_disk_option __asm__("DAT_004b5b3c");
extern int minimum_pool_scale __asm__("DAT_004b59c8");
extern int requested_virtual_memory_limit __asm__("DAT_004b5b40");
extern int virtual_memory_limit __asm__("DAT_004b5da4");
extern char minimum_memory_selected __asm__("DAT_004b5dac");
extern char str_characters_not_allowed_after_mn[] __asm__("s_characters_not_allowed_after_-Mn_004b5bf8");
extern char str_need_after_the_m_n[] __asm__("s_need_':'_after_the_-M=n_004b5c48");
extern char str_characters_not_allowed_after_m[] __asm__("s_characters_not_allowed_after_-M=_004b5c60");
extern char str_m_n_m_m_must_be_a_power_of_2[] __asm__("s_-M=n:m,_m_must_be_a_power_of_2_004b5c84");
extern char str_m_must_be_a_power_of_2[] __asm__("s_-M_%s_must_be_a_power_of_2_004b5c2c");
extern char str_scale_minimum[] __asm__("s_scale_minimum_004b5c1c");
extern char str_maximum_virtual_memory_is_too_lo[] __asm__("s_maximum_virtual_memory_is_too_lo_004b5ca4");
void __cdecl read_memory_option(int letter, char *text) __asm__("FUN_004916e0");

void __cdecl read_memory_option(int letter, char *text)
{
  char *end;
  int memory_number = (int)lib_strtol(text, &end, 0);

  if (end != text)
  {
    if (*end)
      report_fatal_error(str_characters_not_allowed_after_mn);
    if (!memory_number)
    {
      pool_disk_disabled = 0;
      minimum_pool_scale = 0;
      virtual_pool_options = fixed_virtual_pool_options;
      minimum_memory_selected = 1;
      virtual_memory_limit = count_virtual_pool_bytes(virtual_pool_options);
    }
    return;
  }
  if (*text == 'M')
  {
    pool_disk_disabled = 0;
    virtual_pool_options = fixed_virtual_pool_options;
    return;
  }

  if (*text == '=')
  {
    requested_virtual_memory_limit = parse_memory_bytes(text + 1, &end, 0);
    if (*end)
    {
      if (*end++ != ':')
        report_fatal_error(str_need_after_the_m_n);
      char *scale_text = end;
      minimum_pool_scale = (int)lib_strtol(scale_text, &end, 0);
      if (end == scale_text || *end)
        report_fatal_error(str_characters_not_allowed_after_m);
      int *power = power_of_two(minimum_pool_scale);
      if (power[0] || power[1])
        report_fatal_error(str_m_n_m_m_must_be_a_power_of_2);
      resize_virtual_pool_options(power[3]);
    }
  }
  else
  {
    read_option_list(letter, text, memory_option_groups);
    pool_disk_disabled = !pool_disk_option;
    if (minimum_pool_scale)
    {
      int *power = power_of_two(minimum_pool_scale);
      if (power[0] || power[1])
        report_fatal_with_text(str_m_must_be_a_power_of_2, (int)str_scale_minimum);
      resize_virtual_pool_options(power[3]);
    }
  }

  if (requested_virtual_memory_limit)
  {
    int previous_bytes = 0;
    int bytes = count_virtual_pool_bytes(virtual_pool_options);
    /* Stop reducing when the pool sizes fit or no pool can shrink further. */
    while (bytes && bytes != previous_bytes)
    {
      previous_bytes = bytes;
      if (bytes <= requested_virtual_memory_limit)
        break;
      resize_virtual_pool_options(0);
      bytes = count_virtual_pool_bytes(virtual_pool_options);
    }
    if (bytes && bytes > requested_virtual_memory_limit)
      report_fatal_error(str_maximum_virtual_memory_is_too_lo);
    virtual_memory_limit = requested_virtual_memory_limit;
  }
}
