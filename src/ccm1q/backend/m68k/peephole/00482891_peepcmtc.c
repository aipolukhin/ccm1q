/* 00482891 peepcmtc (BINARY_PREFIX: strings peepcmtc - ...) */
#include "ccm1q_raw.h"
extern int peep_window_state __asm__("DAT_004b9e98");
extern char peep_stage_1 __asm__("DAT_004b9fa0");
extern char peep_stage_2 __asm__("DAT_004ba1b8");
extern char peep_stage_3 __asm__("DAT_004ba3d0");
extern char peep_stage_4 __asm__("DAT_004ba5e8");
extern char peep_stage_5 __asm__("DAT_004ba800");
extern char peep_stage_6 __asm__("DAT_004baa18");
extern char peep_stage_7 __asm__("DAT_004bac30");
extern char peep_stage_8 __asm__("DAT_004bae48");
extern char peep_stage_10 __asm__("DAT_004bb260");
extern char peep_stage_11 __asm__("DAT_004bb478");
extern char peep_stage_20 __asm__("DAT_004bb690");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_peepcmtc_bad_state[] __asm__("s_peepcmtc_-_bad_state_004b4830");
extern int __cdecl peep_abort_window(int a1) __asm__("FUN_0048212e");
extern char *__cdecl lib_strcat(char *Destination, const char *Source) __asm__("FUN_00496ef0");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern int __cdecl lib_fputc(int Character, FILE *Stream) __asm__("_fputc");
extern FILE *asm_output __asm__("DAT_004a26c0");
char *__cdecl peepcmtc(char character) __asm__("FUN_00482891");

char *__cdecl peepcmtc(char character)
{
  char *result; // eax
  char character_text[4]; // [esp+10h] [ebp-Ch] BYREF
  char *stage; // [esp+14h] [ebp-8h]
  int stored; // [esp+18h] [ebp-4h]

  result = (char *)peep_window_state;
  switch ( peep_window_state )
  {
    case 0:
      goto LABEL_3;
    case 1:
      stage = &peep_stage_1;
      break;
    case 2:
      stage = &peep_stage_2;
      break;
    case 3:
      stage = &peep_stage_3;
      break;
    case 4:
      stage = &peep_stage_4;
      break;
    case 5:
      stage = &peep_stage_5;
      break;
    case 6:
      stage = &peep_stage_6;
      break;
    case 7:
      stage = &peep_stage_7;
      break;
    case 8:
      stage = &peep_stage_8;
      break;
    case 10:
      stage = &peep_stage_10;
      break;
    case 11:
      stage = &peep_stage_11;
      break;
    case 20:
      stage = &peep_stage_20;
      break;
    default:
      result = (char *)ccm_template_error(str_peepcmtc_bad_state);
LABEL_3:
      stage = nullptr;
      break;
  }
  if ( stage )
  {
    if ( lib_strlen(stage) + 1 >= 0x200 )
    {
      result = (char *)peep_abort_window(0);
      stored = 0;
    }
    else
    {
      character_text[0] = character;
      character_text[1] = 0;
      result = lib_strcat(stage, character_text);
      stored = 1;
    }
  }
  else
  {
    stored = 0;
  }
  if ( !stored )
    return (char *)lib_fputc(character, asm_output);
  return result;
}
