/* 0048212e peep_abort_window (READ: reprints the held window) */
#include "ccm1q_raw.h"
extern char peep_label_dangling __asm__("DAT_004bc462");
extern int __cdecl lib_fputc(int Character, FILE *Stream) __asm__("_fputc");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char peep_window_move_w_line[256] __asm__("DAT_004bb060");
extern int __cdecl peep_put_stage(char *Str, int, int) __asm__("FUN_004825fe");
extern char peep_stage_1 __asm__("DAT_004b9fa0");
extern char peep_window_text_2[] __asm__("DAT_004b4760");
extern char peep_stage_2 __asm__("DAT_004ba1b8");
extern char peep_window_text_3[] __asm__("DAT_004b4770");
extern char peep_stage_3 __asm__("DAT_004ba3d0");
extern char peep_window_subq_line[256] __asm__("DAT_004bb160");
extern char peep_stage_4 __asm__("DAT_004ba5e8");
extern char peep_window_text_5[] __asm__("DAT_004b4780");
extern char peep_stage_5 __asm__("DAT_004ba800");
extern char peep_window_text_6[] __asm__("DAT_004b47b0");
extern char peep_stage_6 __asm__("DAT_004baa18");
extern char peep_window_text_7[] __asm__("DAT_004b4790");
extern char peep_stage_7 __asm__("DAT_004bac30");
extern char peep_window_text_8[] __asm__("DAT_004b47a0");
extern char peep_stage_8 __asm__("DAT_004bae48");
extern char peep_window_move_l_line[256] __asm__("DAT_004b9d98");
extern char peep_stage_10 __asm__("DAT_004bb260");
extern char peep_window_text_11[] __asm__("DAT_004b47c0");
extern char peep_stage_11 __asm__("DAT_004bb478");
extern char peep_window_move_l_pair_line[256] __asm__("DAT_004b9ea0");
extern char peep_stage_20 __asm__("DAT_004bb690");
extern int peep_window_state __asm__("DAT_004b9e98");
int __cdecl peep_abort_window(int newline_after_last) __asm__("FUN_0048212e");

int __cdecl peep_abort_window(int newline_after_last)
{
  int label_open; // [esp+10h] [ebp-8h]
  char was_dangling; // [esp+14h] [ebp-4h]

  label_open = 0;
  was_dangling = peep_label_dangling;
  peep_label_dangling = 0;
  switch ( peep_window_state )
  {
    case 0:
      if ( was_dangling )
        lib_fputc(10, asm_output);
      break;
    case 1:
      lib_fputs(peep_window_move_w_line, asm_output);
      label_open = peep_put_stage(&peep_stage_1, 0, newline_after_last);
      break;
    case 2:
      lib_fputs(peep_window_move_w_line, asm_output);
      peep_put_stage(&peep_stage_1, 0, 0);
      lib_fputc(9, asm_output);
      lib_fputs(peep_window_text_2, asm_output);
      label_open = peep_put_stage(&peep_stage_2, 0, newline_after_last);
      break;
    case 3:
      lib_fputs(peep_window_move_w_line, asm_output);
      peep_put_stage(&peep_stage_1, 0, 0);
      lib_fputc(9, asm_output);
      lib_fputs(peep_window_text_2, asm_output);
      peep_put_stage(&peep_stage_2, 0, 0);
      lib_fputc(9, asm_output);
      lib_fputs(peep_window_text_3, asm_output);
      label_open = peep_put_stage(&peep_stage_3, 0, newline_after_last);
      break;
    case 4:
      lib_fputs(peep_window_subq_line, asm_output);
      label_open = peep_put_stage(&peep_stage_4, 0, newline_after_last);
      break;
    case 5:
      lib_fputs(peep_window_subq_line, asm_output);
      peep_put_stage(&peep_stage_4, 0, 0);
      lib_fputc(9, asm_output);
      lib_fputs(peep_window_text_5, asm_output);
      label_open = peep_put_stage(&peep_stage_5, 0, newline_after_last);
      break;
    case 6:
      lib_fputs(peep_window_move_w_line, asm_output);
      peep_put_stage(&peep_stage_1, 0, 0);
      lib_fputc(9, asm_output);
      lib_fputs(peep_window_text_2, asm_output);
      peep_put_stage(&peep_stage_2, 0, 0);
      lib_fputc(9, asm_output);
      lib_fputs(peep_window_text_6, asm_output);
      label_open = peep_put_stage(&peep_stage_6, 0, newline_after_last);
      break;
    case 7:
      lib_fputs(peep_window_subq_line, asm_output);
      peep_put_stage(&peep_stage_4, 0, 0);
      lib_fputc(9, asm_output);
      lib_fputs(peep_window_text_7, asm_output);
      label_open = peep_put_stage(&peep_stage_7, 0, newline_after_last);
      break;
    case 8:
      lib_fputs(peep_window_subq_line, asm_output);
      peep_put_stage(&peep_stage_4, 0, 0);
      lib_fputc(9, asm_output);
      lib_fputs(peep_window_text_7, asm_output);
      peep_put_stage(&peep_stage_7, 0, 0);
      lib_fputc(9, asm_output);
      lib_fputs(peep_window_text_8, asm_output);
      label_open = peep_put_stage(&peep_stage_8, 0, newline_after_last);
      break;
    case 10:
      lib_fputs(peep_window_move_l_line, asm_output);
      label_open = peep_put_stage(&peep_stage_10, 0, newline_after_last);
      break;
    case 11:
      lib_fputs(peep_window_move_l_line, asm_output);
      peep_put_stage(&peep_stage_10, 0, 0);
      lib_fputc(9, asm_output);
      lib_fputs(peep_window_text_11, asm_output);
      label_open = peep_put_stage(&peep_stage_11, 0, newline_after_last);
      break;
    case 20:
      lib_fputs(peep_window_move_l_pair_line, asm_output);
      label_open = peep_put_stage(&peep_stage_20, 0, newline_after_last);
      break;
    default:
      break;
  }
  peep_window_state = 0;
  return label_open;
}
