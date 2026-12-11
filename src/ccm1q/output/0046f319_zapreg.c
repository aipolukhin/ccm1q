/* 0046f319 zapreg (BINARY_TAG: strings "zapreg: ..."; invalidates a register cache entry (":z")) */
#include "ccm1q_raw.h"
extern char *__cdecl lib_strchr(const char *Str, int Val) __asm__("_strchr");
extern char __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_zapreg_zap_bad_partition[] __asm__("s_zapreg,_zap,_bad_partition_004acedc");
extern char *__cdecl copy_register_name(const char *source, size_t count, char *destination, int buffer_size) __asm__("FUN_0046814d");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern const char *register_names[] __asm__("PTR_DAT_004abf78");
extern int __cdecl lib_strncmp(const char *Str1, const char *Str2, size_t MaxCount) __asm__("_strncmp");
extern char register_count __asm__("DAT_004ac10c");
extern void __cdecl backend_invalidate_register_mask(unsigned int mask) __asm__("FUN_00483cf4");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern char __cdecl ccm_template_diagnostic(char *Format, int) __asm__("FUN_00492fa0");
extern char str_zapreg_bad_zap[] __asm__("s_zapreg,_bad_zap:%s_004acef8");
int __cdecl zapreg(char *text) __asm__("FUN_0046f319");

int __cdecl zapreg(char *text)
{
  int letter; // [esp+Ch] [ebp-28h]
  size_t name_length; // [esp+10h] [ebp-24h]
  int register_index; // [esp+14h] [ebp-20h]
  char *close; // [esp+18h] [ebp-1Ch]
  char name_copy[20]; // [esp+1Ch] [ebp-18h] BYREF
  char *name; // [esp+30h] [ebp-4h]

  name = lib_strchr(text, 123);
  if ( name )
  {
    close = lib_strchr(++name, 125);
    if ( !close )
      ccm_template_error(str_zapreg_zap_bad_partition);
    name = copy_register_name(name, close - name, name_copy, 20);
  }
  else
  {
    name = text;
  }
  name_length = lib_strlen(name);
  if ( *name == 38
    && (name[1] < 65 || name[1] >= 91 ? (letter = name[1] - 97) : (letter = name[1] - 65),
        (unsigned __int8)register_count > letter && name[2] == 38) )
  {
    if ( name[1] < 65 || name[1] >= 91 )
      register_index = name[1] - 97;
    else
      register_index = name[1] - 65;
  }
  else
  {
    for ( register_index = 0; register_names[register_index] && (lib_strlen(register_names[register_index]) != name_length || lib_strncmp(name, register_names[register_index], name_length)); ++register_index )
      ;
  }
  if ( register_names[register_index] )
  {
    backend_invalidate_register_mask(register_masks[register_index]);
    return 0;
  }
  return ccm_template_diagnostic(str_zapreg_bad_zap, (int)name);
}
