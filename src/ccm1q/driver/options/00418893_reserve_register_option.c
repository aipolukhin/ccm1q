/* 00418893 reserve_register_option (READ: a -r register=section option: the register's slot in reserved_register_specs and mask, the frame bases for data / const sections) */
#include "ccm1q_raw.h"
extern int reserved_register_specs[] __asm__("DAT_004a26d8");
extern int __cdecl report_fatal_with_value(char *Format, int) __asm__("FUN_00492780");
extern char str_more_than_r_register_specifi[] __asm__("s_more_than_%d_-r_register_specifi_004a285c");
extern int ccm1q_ref_004a26e0[32] __asm__("DAT_004a26e0");
extern char *__cdecl lib_strchr(const char *Str, int Val) __asm__("_strchr");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern char *register_names __asm__("PTR_DAT_004abf78");
extern int __cdecl compare_folded_n(_BYTE *, char *, int) __asm__("FUN_004926b4");
extern int __cdecl report_fatal_with_two_values(char *Format, int, int) __asm__("FUN_00492590");
extern char str_invalid_register_s_in_r_sp[] __asm__("s_invalid_register_'%.*s'_in_-r_sp_004a2880");
extern void __cdecl __noreturn fatal_exit(int) __asm__("FUN_00417fbb");
extern char str_register_s_already_busy[] __asm__("s_register_'%.*s'_already_busy_004a28a8");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern int reserved_register_mask __asm__("DAT_004a26d4");
extern char *reserved_register_names __asm__("DAT_004a26dc");
extern char second_frame_used __asm__("DAT_004a2798");
extern _DWORD __cdecl init_const_base_register_node(int) __asm__("FUN_0047e6bc");
extern char third_frame_used __asm__("DAT_004a2794");
extern _DWORD __cdecl init_base_register_node(int) __asm__("FUN_0047e6a0");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char str_data_const[] __asm__("s__data_const_004a28c8");
extern char str_const_data[] __asm__("s__const_data_004a28d4");
extern char str_data[] __asm__("s__data_004a28e0");
extern char str_const_004a28e8[] __asm__("s__const_004a28e8");
char *__cdecl reserve_register_option(int option, char *text) __asm__("FUN_00418893");

char *__cdecl reserve_register_option(int option, char *text)
{
  char *result; // eax
  size_t name_length; // [esp+Ch] [ebp-10h]
  int slot; // [esp+10h] [ebp-Ch]
  int register_index; // [esp+14h] [ebp-8h]
  char *equals; // [esp+18h] [ebp-4h]

  for ( slot = 0; reserved_register_specs[2 * slot] >= 0; ++slot )
    ;
  if ( slot == 16 )
    report_fatal_with_value(str_more_than_r_register_specifi, 15);
  ccm1q_ref_004a26e0[2 * slot] = -1;
  equals = lib_strchr(text, 61);
  if ( equals )
    name_length = equals - text;
  else
    name_length = lib_strlen(text);
  for ( register_index = 0; (&register_names)[register_index] && (compare_folded_n((&register_names)[register_index], text, name_length) || (&register_names)[register_index][name_length]); ++register_index )
    ;
  if ( !name_length || !(&register_names)[register_index] )
  {
    report_fatal_with_two_values(str_invalid_register_s_in_r_sp, name_length, (int)text);
    fatal_exit(1);
  }
  if ( !register_masks[register_index] || (register_masks[register_index] & reserved_register_mask) != 0 )
  {
    report_fatal_with_two_values(str_register_s_already_busy, name_length, (int)text);
    fatal_exit(1);
  }
  reserved_register_mask |= register_masks[register_index];
  reserved_register_specs[2 * slot] = register_index;
  if ( equals )
  {
    result = equals + 1;
    (&reserved_register_names)[2 * slot] = equals + 1;
  }
  else
  {
    result = (char *)slot;
    (&reserved_register_names)[2 * slot] = nullptr;
  }
  if ( equals )
  {
    if ( !lib_strcmp(equals + 1, str_data_const) || (result = (char *)lib_strcmp(equals + 1, str_const_data)) == nullptr )
    {
      second_frame_used = 1;
      init_const_base_register_node(register_index);
      third_frame_used = 1;
      result = (char *)init_base_register_node(register_index);
    }
  }
  if ( equals )
  {
    result = (char *)lib_strcmp(equals + 1, str_data);
    if ( !result )
    {
      third_frame_used = 1;
      result = (char *)init_base_register_node(register_index);
    }
  }
  if ( equals )
  {
    result = (char *)lib_strcmp(equals + 1, str_const_004a28e8);
    if ( !result )
    {
      second_frame_used = 1;
      return (char *)init_const_base_register_node(register_index);
    }
  }
  return result;
}
