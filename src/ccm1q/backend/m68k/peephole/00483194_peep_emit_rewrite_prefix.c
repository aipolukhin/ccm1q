/* 00483194 peep_emit_rewrite_prefix (READ: prints the kept lines before a rewrite) */
#include "ccm1q_raw.h"
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char peep_window_move_w_line[256] __asm__("DAT_004bb060");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern BOOL __cdecl peep_put_stage(char *Str, int a2, int a3) __asm__("FUN_004825fe");
extern char peep_stage_1 __asm__("DAT_004b9fa0");
extern char peep_stage_2 __asm__("DAT_004ba1b8");
extern char peep_stage_3 __asm__("DAT_004ba3d0");
extern char peep_label_dangling __asm__("DAT_004bc462");
extern _DWORD __cdecl peep_put_label_field(char *) __asm__("FUN_004833eb");
extern char peep_window_subq_line[256] __asm__("DAT_004bb160");
extern char peep_stage_4 __asm__("DAT_004ba5e8");
extern char peep_stage_5 __asm__("DAT_004ba800");
extern int __cdecl lib_fputc(int Character, FILE *Stream) __asm__("_fputc");
extern char peep_window_text_7[] __asm__("DAT_004b4790");
extern char peep_stage_7 __asm__("DAT_004bac30");
extern char peep_stage_8 __asm__("DAT_004bae48");
extern char peep_window_move_l_line[256] __asm__("DAT_004b9d98");
extern char peep_stage_10 __asm__("DAT_004bb260");
extern char peep_window_move_l_pair_line[256] __asm__("DAT_004b9ea0");
extern char peep_stage_20 __asm__("DAT_004bb690");
extern char peep_stage_6 __asm__("DAT_004baa18");
extern int peep_window_state __asm__("DAT_004b9e98");
BOOL peep_emit_rewrite_prefix() __asm__("FUN_00483194");

BOOL peep_emit_rewrite_prefix()
{
  BOOL stage_1_open; // eax
  BOOL result; // eax
  int field_printed; // eax
  int field_printed_8; // eax
  BOOL stage_1_open_6; // eax
  BOOL stage_2_open; // [esp+Ch] [ebp-4h]
  BOOL stage_4_open; // [esp+Ch] [ebp-4h]
  BOOL stage_7_open; // [esp+Ch] [ebp-4h]
  BOOL stage_2_open_6; // [esp+Ch] [ebp-4h]

  if ( peep_window_state == 3 )
  {
    lib_fputs(peep_window_move_w_line, asm_output);
    stage_1_open = peep_put_stage(&peep_stage_1, 0, 0);
    stage_2_open = peep_put_stage(&peep_stage_2, stage_1_open, 0);
    result = peep_put_stage(&peep_stage_3, stage_2_open, 0);
    peep_label_dangling = result;
  }
  else if ( peep_window_state == 5 )
  {
    field_printed = peep_put_label_field(peep_window_subq_line);
    stage_4_open = peep_put_stage(&peep_stage_4, field_printed == 1, 0);
    result = peep_put_stage(&peep_stage_5, stage_4_open, 0);
    peep_label_dangling = result;
  }
  else if ( peep_window_state == 8 )
  {
    field_printed_8 = peep_put_label_field(peep_window_subq_line);
    peep_put_stage(&peep_stage_4, field_printed_8 == 1, 0);
    lib_fputc(9, asm_output);
    lib_fputs(peep_window_text_7, asm_output);
    stage_7_open = peep_put_stage(&peep_stage_7, 0, 0);
    result = peep_put_stage(&peep_stage_8, stage_7_open, 0);
    peep_label_dangling = result;
  }
  else if ( peep_window_state == 11 )
  {
    lib_fputs(peep_window_move_l_line, asm_output);
    result = peep_put_stage(&peep_stage_10, 0, 0);
    peep_label_dangling = result;
  }
  else
  {
    if ( peep_window_state == 20 )
    {
      lib_fputs(peep_window_move_l_pair_line, asm_output);
      result = peep_put_stage(&peep_stage_20, 0, 0);
    }
    else
    {
      lib_fputs(peep_window_move_w_line, asm_output);
      stage_1_open_6 = peep_put_stage(&peep_stage_1, 0, 0);
      stage_2_open_6 = peep_put_stage(&peep_stage_2, stage_1_open_6, 0);
      result = peep_put_stage(&peep_stage_6, stage_2_open_6, 0);
    }
    peep_label_dangling = result;
  }
  return result;
}
