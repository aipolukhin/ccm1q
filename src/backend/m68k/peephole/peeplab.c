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
extern char str_peeplab_bad_state[];
extern int peep_window_state;
extern unsigned int __cdecl peep_abort_window(bool);
extern char str_peeplab[];
extern char *__cdecl lib_strncpy(char *Destination, const char *Source, size_t Count);
extern int __cdecl is_statement_label(unsigned char *, int);
int __cdecl peeplab(char *label_text, size_t length);

int __cdecl peeplab(char *label_text, size_t length)
{
  char *stage;
  int label_open;

  if ( label_text && is_statement_label(label_text, length) )
  {
    switch ( peep_window_state )
    {
      case 0:
        goto reset_label_scan;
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
        ccm_template_error(str_peeplab_bad_state);
reset_label_scan:
        stage = 0;
        break;
    }
    if ( stage )
    {
      if ( stage[512] )
      {
        peep_abort_window(1);
        return 1;
      }
      else
      {
        if ( (int)(length + 1) > 17 )
          ccm_template_error(str_peeplab);
        lib_strncpy(stage + 512, label_text, length);
        stage[length + 512] = 0;
        return 0;
      }
    }
    else
    {
      return 1;
    }
  }
  else
  {
    label_open = peep_abort_window(label_text != 0);
    if ( label_text )
      return 1;
  }
  return label_open;
}
