/* 00491c50 parse_target_spec (READ: a target text's parts found in target_table (one family, one processor), their magics or'ed, trgt_init of the magic and the processor's index; else the unknown target message) */
#include "ccm1q_raw.h"
extern int __cdecl compare_folded_n(_BYTE *, char *, int) __asm__("FUN_004926b4");
extern char ccm1q_ref_004b5cd4[] __asm__("DAT_004b5cd4");
extern int __cdecl find_target_entry(char *) __asm__("FUN_00491df2");
extern char ccm1q_ref_004ab959[] __asm__("DAT_004ab959");
extern char ccm1q_ref_004ab958[] __asm__("DAT_004ab958");
extern __int16 ccm1q_ref_004ab954[] __asm__("DAT_004ab954");
extern int __cdecl trgt_init(unsigned __int16 a1, int n) __asm__("FUN_004672e0");
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char target_name_buffer __asm__("DAT_004bc188");
extern char str_option_004b5cdc[] __asm__("s_option_-%c:_004b5cdc");
extern int __cdecl report_fatal_with_two_texts(char *Format, int, int) __asm__("FUN_00495f10");
extern char str_unknown_target[] __asm__("s_%sunknown_target_'%.40s'_004b5cec");
int __cdecl parse_target_spec(int option, char *text) __asm__("FUN_00491c50");

int __cdecl parse_target_spec(int option, char *text)
{
  char *part_char; // [esp+Ch] [ebp-1Ch]
  unsigned __int16 magic; // [esp+10h] [ebp-18h]
  int entry; // [esp+14h] [ebp-14h]
  int processor; // [esp+18h] [ebp-10h]
  BOOL m32r_text; // [esp+1Ch] [ebp-Ch]
  char *part; // [esp+20h] [ebp-8h]
  char family; // [esp+24h] [ebp-4h]

  magic = 0;
  part = text;
  processor = -1;
  family = 0;
  m32r_text = compare_folded_n(text, ccm1q_ref_004b5cd4, 4) == 0;
  while ( *part )
  {
    entry = find_target_entry(part);
    if ( entry < 0 || family && ccm1q_ref_004ab959[12 * entry] != family )
      goto LABEL_17;
    family = ccm1q_ref_004ab959[12 * entry];
    if ( !ccm1q_ref_004ab958[12 * entry] )
    {
      if ( processor >= 0 )
        goto LABEL_17;
      processor = entry;
    }
    magic |= ccm1q_ref_004ab954[6 * entry];
    while ( *part )
    {
      part_char = part++;
      if ( *part_char == 47 && !m32r_text )
        break;
    }
  }
  if ( processor >= 0 )
    return trgt_init(magic, processor);
LABEL_17:
  if ( option )
    lib_sprintf(&target_name_buffer, str_option_004b5cdc, option);
  else
    target_name_buffer = 0;
  return report_fatal_with_two_texts(str_unknown_target, (int)&target_name_buffer, (int)text);
}
