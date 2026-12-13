#include "compiler_abi.h"
extern int peep_window_state;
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
extern char str_peepcmtc_bad_state[];
extern int __cdecl peep_abort_window(int);
extern char *__cdecl lib_strcat(char *Destination, const char *Source);
extern size_t __cdecl lib_strlen(const char *Str);
extern int __cdecl lib_fputc(int Character, FILE *Stream);
extern FILE *asm_output;
char *__cdecl peepcmtc(char character);

char *__cdecl peepcmtc(char character)
{
  char *result;
  char character_text[4];
  char *stage;
  int stored;

  result = (char *)peep_window_state;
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
      result = (char *)ccm_template_error(str_peepcmtc_bad_state);
reset_comment_scan:
      stage = 0;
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
