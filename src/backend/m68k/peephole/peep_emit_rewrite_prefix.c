#include "compiler_abi.h"
#include "peephole_state.h"
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char peep_window_move_w_line[256];
extern FILE *asm_output;
extern PeepholeStage peephole_after_word_move;
extern PeepholeStage peephole_after_move_and_increment;
extern PeepholeStage peephole_after_test_of_move_destination;
extern char peep_label_dangling;
extern unsigned int __cdecl peep_put_label_field(char *);
extern char peep_window_subq_line[256];
extern PeepholeStage peephole_after_word_decrement;
extern PeepholeStage peephole_after_compare_of_decrement;
extern int __cdecl lib_fputc(int Character, FILE *Stream);
extern char peephole_move_decrement_pattern[];
extern PeepholeStage peephole_after_move_of_decrement;
extern PeepholeStage peephole_after_increment_of_move_destination;
extern char peep_window_move_l_line[256];
extern PeepholeStage peephole_after_move_to_address_register;
extern char peep_window_move_l_pair_line[256];
extern PeepholeStage peephole_after_long_register_move;
extern PeepholeStage peephole_after_compare_of_increment;
extern enum PeepholeState peephole_state;
int peep_emit_rewrite_prefix();

int peep_emit_rewrite_prefix()
{
  int label_after_word_move;
  int result;
  int field_printed;
  int decrement_label_printed;
  int label_after_word_increment;
  int label_after_word_decrement;
  int label_after_move_of_decrement;

  if ( peephole_state == PEEPHOLE_AFTER_TEST_OF_MOVE_DESTINATION )
  {
    lib_fputs(peep_window_move_w_line, asm_output);
    label_after_word_move = peep_put_stage(&peephole_after_word_move, 0, 0);
    label_after_word_increment = peep_put_stage(&peephole_after_move_and_increment, label_after_word_move, 0);
    result = peep_put_stage(&peephole_after_test_of_move_destination, label_after_word_increment, 0);
    peep_label_dangling = result;
  }
  else if ( peephole_state == PEEPHOLE_AFTER_COMPARE_OF_DECREMENT )
  {
    field_printed = peep_put_label_field(peep_window_subq_line);
    label_after_word_decrement = peep_put_stage(&peephole_after_word_decrement, field_printed == 1, 0);
    result = peep_put_stage(&peephole_after_compare_of_decrement, label_after_word_decrement, 0);
    peep_label_dangling = result;
  }
  else if ( peephole_state == PEEPHOLE_AFTER_INCREMENT_OF_MOVE_DESTINATION )
  {
    decrement_label_printed = peep_put_label_field(peep_window_subq_line);
    peep_put_stage(&peephole_after_word_decrement, decrement_label_printed == 1, 0);
    lib_fputc(9, asm_output);
    lib_fputs(peephole_move_decrement_pattern, asm_output);
    label_after_move_of_decrement = peep_put_stage(&peephole_after_move_of_decrement, 0, 0);
    result = peep_put_stage(&peephole_after_increment_of_move_destination, label_after_move_of_decrement, 0);
    peep_label_dangling = result;
  }
  else if ( peephole_state == PEEPHOLE_AFTER_MOVE_FROM_ADDRESS_REGISTER )
  {
    lib_fputs(peep_window_move_l_line, asm_output);
    result = peep_put_stage(&peephole_after_move_to_address_register, 0, 0);
    peep_label_dangling = result;
  }
  else
  {
    if ( peephole_state == PEEPHOLE_AFTER_LONG_REGISTER_MOVE )
    {
      lib_fputs(peep_window_move_l_pair_line, asm_output);
      result = peep_put_stage(&peephole_after_long_register_move, 0, 0);
    }
    else
    {
      lib_fputs(peep_window_move_w_line, asm_output);
      label_after_word_move = peep_put_stage(&peephole_after_word_move, 0, 0);
      label_after_word_increment = peep_put_stage(&peephole_after_move_and_increment, label_after_word_move, 0);
      result = peep_put_stage(&peephole_after_compare_of_increment, label_after_word_increment, 0);
    }
    peep_label_dangling = result;
  }
  return result;
}
