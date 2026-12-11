/* 004826fc peepcmts (BINARY_PREFIX: strings peepcmts - ...) */
#include "ccm1q_raw.h"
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
extern char str_peepcmts_bad_state[] __asm__("s_peepcmts_-_bad_state_004b4818");
extern int peep_window_state __asm__("DAT_004b9e98");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern int __cdecl peep_abort_window(int a1) __asm__("FUN_0048212e");
extern char *__cdecl lib_strcat(char *Destination, const char *Source) __asm__("FUN_00496ef0");
int __cdecl peepcmts(char *comment) __asm__("FUN_004826fc");

int __cdecl peepcmts(char *comment)
{
  size_t held_length; // ebx
  char *stage; // [esp+10h] [ebp-8h]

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
      ccm_template_error(str_peepcmts_bad_state);
LABEL_3:
      stage = nullptr;
      break;
  }
  if ( !stage )
    return 0;
  held_length = lib_strlen(stage);
  if ( lib_strlen(comment) + held_length >= 0x200 )
  {
    peep_abort_window(0);
    return 0;
  }
  else
  {
    lib_strcat(stage, comment);
    return 1;
  }
}
