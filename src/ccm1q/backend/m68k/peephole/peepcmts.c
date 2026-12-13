#include "compiler_abi.h"
extern char peep_stage_1;
extern char peep_stage_2;
extern char peep_stage_3;
extern char peep_stage_4;
extern char peep_stage_5;
extern char peep_stage_6;
extern char peep_stage_7;
extern char peep_stage_8;
extern char peep_stage_10;
extern char peep_stage_11;
extern char peep_stage_20;
extern int __cdecl ccm_template_error(char *Source);
extern char str_peepcmts_bad_state[];
extern int peep_window_state;
extern size_t __cdecl lib_strlen(const char *Str);
extern int __cdecl peep_abort_window(int);
extern char *__cdecl lib_strcat(char *Destination, const char *Source);
int __cdecl peepcmts(char *comment);

int __cdecl peepcmts(char *comment)
{
  size_t held_length;
  char *stage;

  switch ( peep_window_state )
  {
    case 0:
      goto reset_comment_scan;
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
reset_comment_scan:
      stage = 0;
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
