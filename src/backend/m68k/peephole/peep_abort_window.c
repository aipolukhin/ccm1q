#include "compiler_abi.h"
#include "peephole_state.h"
extern char peep_label_dangling;
extern int __cdecl lib_fputc(int Character, FILE *Stream);
extern FILE *asm_output;
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char peep_window_move_w_line[256];
extern PeepholeStage peephole_after_word_move;
extern char peephole_word_increment_pattern[];
extern PeepholeStage peephole_after_move_and_increment;
extern char peephole_word_test_pattern[];
extern PeepholeStage peephole_after_test_of_move_destination;
extern char peep_window_subq_line[256];
extern PeepholeStage peephole_after_word_decrement;
extern char peephole_compare_decrement_pattern[];
extern PeepholeStage peephole_after_compare_of_decrement;
extern char peephole_compare_increment_pattern[];
extern PeepholeStage peephole_after_compare_of_increment;
extern char peephole_move_decrement_pattern[];
extern PeepholeStage peephole_after_move_of_decrement;
extern char peephole_increment_destination_pattern[];
extern PeepholeStage peephole_after_increment_of_move_destination;
extern char peep_window_move_l_line[256];
extern PeepholeStage peephole_after_move_to_address_register;
extern char peephole_move_from_address_pattern[];
extern PeepholeStage peephole_after_move_from_address_register;
extern char peep_window_move_l_pair_line[256];
extern PeepholeStage peephole_after_long_register_move;
extern enum PeepholeState peephole_state;
int __cdecl peep_abort_window(int newline_after_last);

int __cdecl peep_abort_window(int newline_after_last)
{
  int label_open;
  char was_dangling;

  label_open = 0;
  was_dangling = peep_label_dangling;
  peep_label_dangling = 0;
  switch ( peephole_state )
  {
    case PEEPHOLE_IDLE:
      if ( was_dangling )
        lib_fputc(10, asm_output);
      break;
    case PEEPHOLE_AFTER_WORD_MOVE:
      lib_fputs(peep_window_move_w_line, asm_output);
      label_open = peep_put_stage(&peephole_after_word_move, 0, newline_after_last);
      break;
    case PEEPHOLE_AFTER_MOVE_AND_INCREMENT:
      lib_fputs(peep_window_move_w_line, asm_output);
      peep_put_stage(&peephole_after_word_move, 0, 0);
      lib_fputc(9, asm_output);
      lib_fputs(peephole_word_increment_pattern, asm_output);
      label_open = peep_put_stage(&peephole_after_move_and_increment, 0, newline_after_last);
      break;
    case PEEPHOLE_AFTER_TEST_OF_MOVE_DESTINATION:
      lib_fputs(peep_window_move_w_line, asm_output);
      peep_put_stage(&peephole_after_word_move, 0, 0);
      lib_fputc(9, asm_output);
      lib_fputs(peephole_word_increment_pattern, asm_output);
      peep_put_stage(&peephole_after_move_and_increment, 0, 0);
      lib_fputc(9, asm_output);
      lib_fputs(peephole_word_test_pattern, asm_output);
      label_open = peep_put_stage(&peephole_after_test_of_move_destination, 0, newline_after_last);
      break;
    case PEEPHOLE_AFTER_WORD_DECREMENT:
      lib_fputs(peep_window_subq_line, asm_output);
      label_open = peep_put_stage(&peephole_after_word_decrement, 0, newline_after_last);
      break;
    case PEEPHOLE_AFTER_COMPARE_OF_DECREMENT:
      lib_fputs(peep_window_subq_line, asm_output);
      peep_put_stage(&peephole_after_word_decrement, 0, 0);
      lib_fputc(9, asm_output);
      lib_fputs(peephole_compare_decrement_pattern, asm_output);
      label_open = peep_put_stage(&peephole_after_compare_of_decrement, 0, newline_after_last);
      break;
    case PEEPHOLE_AFTER_COMPARE_OF_INCREMENT:
      lib_fputs(peep_window_move_w_line, asm_output);
      peep_put_stage(&peephole_after_word_move, 0, 0);
      lib_fputc(9, asm_output);
      lib_fputs(peephole_word_increment_pattern, asm_output);
      peep_put_stage(&peephole_after_move_and_increment, 0, 0);
      lib_fputc(9, asm_output);
      lib_fputs(peephole_compare_increment_pattern, asm_output);
      label_open = peep_put_stage(&peephole_after_compare_of_increment, 0, newline_after_last);
      break;
    case PEEPHOLE_AFTER_MOVE_OF_DECREMENT:
      lib_fputs(peep_window_subq_line, asm_output);
      peep_put_stage(&peephole_after_word_decrement, 0, 0);
      lib_fputc(9, asm_output);
      lib_fputs(peephole_move_decrement_pattern, asm_output);
      label_open = peep_put_stage(&peephole_after_move_of_decrement, 0, newline_after_last);
      break;
    case PEEPHOLE_AFTER_INCREMENT_OF_MOVE_DESTINATION:
      lib_fputs(peep_window_subq_line, asm_output);
      peep_put_stage(&peephole_after_word_decrement, 0, 0);
      lib_fputc(9, asm_output);
      lib_fputs(peephole_move_decrement_pattern, asm_output);
      peep_put_stage(&peephole_after_move_of_decrement, 0, 0);
      lib_fputc(9, asm_output);
      lib_fputs(peephole_increment_destination_pattern, asm_output);
      label_open = peep_put_stage(&peephole_after_increment_of_move_destination, 0, newline_after_last);
      break;
    case PEEPHOLE_AFTER_MOVE_TO_ADDRESS_REGISTER:
      lib_fputs(peep_window_move_l_line, asm_output);
      label_open = peep_put_stage(&peephole_after_move_to_address_register, 0, newline_after_last);
      break;
    case PEEPHOLE_AFTER_MOVE_FROM_ADDRESS_REGISTER:
      lib_fputs(peep_window_move_l_line, asm_output);
      peep_put_stage(&peephole_after_move_to_address_register, 0, 0);
      lib_fputc(9, asm_output);
      lib_fputs(peephole_move_from_address_pattern, asm_output);
      label_open = peep_put_stage(&peephole_after_move_from_address_register, 0, newline_after_last);
      break;
    case PEEPHOLE_AFTER_LONG_REGISTER_MOVE:
      lib_fputs(peep_window_move_l_pair_line, asm_output);
      label_open = peep_put_stage(&peephole_after_long_register_move, 0, newline_after_last);
      break;
    default:
      break;
  }
  peephole_state = PEEPHOLE_IDLE;
  return label_open;
}
