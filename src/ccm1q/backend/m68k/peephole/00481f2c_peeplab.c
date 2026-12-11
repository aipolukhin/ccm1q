/* 00481f2c peeplab (BINARY_PREFIX: strings peeplab - ...) */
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
extern char str_peeplab_bad_state[] __asm__("s_peeplab_-_bad_state_004b47fc");
extern int peep_window_state __asm__("DAT_004b9e98");
extern _DWORD __cdecl peep_abort_window(bool) __asm__("FUN_0048212e");
extern char str_peeplab[] __asm__("s_peeplab_004b4810");
extern char *__cdecl lib_strncpy(char *Destination, const char *Source, size_t Count) __asm__("_strncpy");
extern int __cdecl is_statement_label(_BYTE *a1, int a2) __asm__("FUN_00467187");
int __cdecl peeplab(char *label_text, size_t length) __asm__("FUN_00481f2c");

int __cdecl peeplab(char *label_text, size_t length)
{
  char *stage; // [esp+10h] [ebp-8h]
  int label_open; // [esp+14h] [ebp-4h]

  if ( label_text && is_statement_label(label_text, length) )
  {
    switch ( peep_window_state )
    {
      case 0:
        goto LABEL_5;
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
LABEL_5:
        stage = nullptr;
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
    label_open = peep_abort_window(label_text != nullptr);
    if ( label_text )
      return 1;
  }
  return label_open;
}
