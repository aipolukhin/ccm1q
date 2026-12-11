/* 0046c0db scan_number_token (READ: a number token (code 60): the first character and the following letters, digits, '_', the separator DAT_004b54ac, '.' and a sign after e/E appended to the token text (spill_token_text when the room runs out), the stopper pushed back (src_push), the text finished (finish_token_text)) */
#include "ccm1q_raw.h"
extern int current_token __asm__("DAT_004bd134");
extern int token_text_end __asm__("DAT_004bd12c");
extern char __cdecl spill_token_text(char a1) __asm__("FUN_0046b427");
extern int token_text_room __asm__("DAT_004bd130");
extern int source_getc() __asm__("FUN_004197dc");
extern char identifier_extra_char __asm__("DAT_004b54ac");
extern int lib_mb_cur_max __asm__("DAT_004b651c");
extern _UNKNOWN *lib_pctype __asm__("PTR_DAT_004b6310");
extern int __cdecl lib_isctype(int C, int Type) __asm__("__isctype");
extern int __cdecl src_push(int a1) __asm__("FUN_00419975");
extern char *__cdecl finish_token_text(__int16 a1) __asm__("FUN_0046b4e3");
__int16 __cdecl scan_number_token(int unused, char first_char) __asm__("FUN_0046c0db");

__int16 __cdecl scan_number_token(int unused, char first_char)
{
  int class_bits; // [esp+Ch] [ebp-8h]
  BOOL after_exponent; // [esp+10h] [ebp-4h]
  unsigned int next_char; // [esp+20h] [ebp+Ch]

  after_exponent = 0;
  ++*(_WORD *)(current_token + 2);
  if ( --token_text_room )
    *(_BYTE *)token_text_end++ = first_char;
  else
    spill_token_text(first_char);
  while ( 1 )
  {
    next_char = source_getc();
    if ( next_char >= 0x80 || (lib_mb_cur_max <= 1 ? (class_bits = *((_WORD *)lib_pctype + next_char) & 0x107) : (class_bits = lib_isctype(next_char, 263)), !class_bits) )
    {
      if ( next_char != 95 && (unsigned __int8)identifier_extra_char != next_char && next_char != 46 && (!after_exponent || next_char != 43 && next_char != 45) )
        break;
    }
    ++*(_WORD *)(current_token + 2);
    if ( --token_text_room )
      *(_BYTE *)token_text_end++ = next_char;
    else
      spill_token_text(next_char);
    after_exponent = next_char == 69 || next_char == 101;
  }
  src_push(next_char);
  finish_token_text(60);
  return 60;
}
