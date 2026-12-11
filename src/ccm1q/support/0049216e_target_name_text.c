/* 0049216e target_name_text (READ: the cpu name of a target magic (the table PTR_s_68000_004ab950), or "0x%X: unknown target magic") */
#include "ccm1q_raw.h"
extern char *target_table __asm__("PTR_s_68000_004ab950");
extern char target_family_filter __asm__("DAT_004b5cd0");
extern __int16 target_family_masks[4] __asm__("DAT_004abb78");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char target_name_buffer __asm__("DAT_004bc188");
extern char *__cdecl lib_strcat(char *Destination, const char *Source) __asm__("FUN_00496ef0");
extern char ccm1q_ref_004b5d34[] __asm__("DAT_004b5d34");
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char str_0x_unknown_target_magic[] __asm__("s_0x%X:_unknown_target_magic_004b5d18");
char *__cdecl target_name_text(unsigned __int16 magic) __asm__("FUN_0049216e");

char *__cdecl target_name_text(unsigned __int16 magic)
{
  char **processor; // [esp+Ch] [ebp-8h]
  char **option; // [esp+Ch] [ebp-8h]
  unsigned __int8 family; // [esp+10h] [ebp-4h]

  for ( processor = &target_table;
        *processor
     && (target_family_filter && (*((_BYTE *)processor + 10) & (unsigned __int8)target_family_filter) == 0
      || *((_BYTE *)processor + 8)
      || (magic & ~(unsigned __int16)target_family_masks[*((unsigned __int8 *)processor + 9)]) != *((unsigned __int16 *)processor + 2));
        processor += 3 )
  {
    ;
  }
  if ( *processor )
  {
    lib_strcpy(&target_name_buffer, *processor);
    family = *((_BYTE *)processor + 9);
    for ( option = &target_table; *option; option += 3 )
    {
      if ( *((_BYTE *)option + 8)
        && *((unsigned __int8 *)option + 9) == family
        && ((_WORD)option[1] & magic) != 0
        && (!target_family_filter || (*((_BYTE *)option + 10) & (unsigned __int8)target_family_filter) != 0) )
      {
        lib_strcat(&target_name_buffer, ccm1q_ref_004b5d34);
        lib_strcat(&target_name_buffer, *option);
        magic &= ~*((_WORD *)option + 2);
      }
    }
    return &target_name_buffer;
  }
  else
  {
    lib_sprintf(&target_name_buffer, str_0x_unknown_target_magic, magic);
    return &target_name_buffer;
  }
}
