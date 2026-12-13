#include "compiler_abi.h"
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char peep_window_move_w_line[256];
extern FILE *asm_output;
extern int __cdecl peep_put_stage(char *Str, int, int);
extern char peep_stage_1;
extern char peep_stage_2;
extern char peep_stage_3;
extern char peep_label_dangling;
extern unsigned int __cdecl peep_put_label_field(char *);
extern char peep_window_subq_line[256];
extern char peep_stage_4;
extern char peep_stage_5;
extern int __cdecl lib_fputc(int Character, FILE *Stream);
extern char peep_window_text_7[];
extern char peep_stage_7;
extern char peep_stage_8;
extern char peep_window_move_l_line[256];
extern char peep_stage_10;
extern char peep_window_move_l_pair_line[256];
extern char peep_stage_20;
extern char peep_stage_6;
extern int peep_window_state;
int peep_emit_rewrite_prefix();

int peep_emit_rewrite_prefix()
{
  int stage_1_open;
  int result;
  int field_printed;
  int field_printed_8;
  int stage_1_open_6;
  int stage_2_open;
  int stage_4_open;
  int stage_7_open;
  int stage_2_open_6;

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
