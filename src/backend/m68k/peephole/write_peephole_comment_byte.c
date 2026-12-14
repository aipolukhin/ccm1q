#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "driver_streams.h"
#include "peephole_state.h"

extern enum PeepholeState peephole_state;
extern PeepholeStage peephole_after_word_move;
extern PeepholeStage peephole_after_move_and_increment;
extern PeepholeStage peephole_after_test_of_move_destination;
extern PeepholeStage peephole_after_word_decrement;
extern PeepholeStage peephole_after_compare_of_decrement;
extern PeepholeStage peephole_after_compare_of_increment;
extern PeepholeStage peephole_after_move_of_decrement;
extern PeepholeStage peephole_after_increment_of_move_destination;
extern PeepholeStage peephole_after_move_to_address_register;
extern PeepholeStage peephole_after_move_from_address_register;
extern PeepholeStage peephole_after_long_register_move;
extern char str_peepcmtc_bad_state[];
char *lib_strcat(char *Destination, const char *Source);
size_t lib_strlen(const char *Str);
int lib_fputc(int Character, FILE *Stream);
void write_peephole_comment_byte(char character)
{
  PeepholeStage *stage;

  switch ( peephole_state )
  {
    case PEEPHOLE_IDLE:
      stage = 0;
      break;
    case PEEPHOLE_AFTER_WORD_MOVE:
      stage = &peephole_after_word_move;
      break;
    case PEEPHOLE_AFTER_MOVE_AND_INCREMENT:
      stage = &peephole_after_move_and_increment;
      break;
    case PEEPHOLE_AFTER_TEST_OF_MOVE_DESTINATION:
      stage = &peephole_after_test_of_move_destination;
      break;
    case PEEPHOLE_AFTER_WORD_DECREMENT:
      stage = &peephole_after_word_decrement;
      break;
    case PEEPHOLE_AFTER_COMPARE_OF_DECREMENT:
      stage = &peephole_after_compare_of_decrement;
      break;
    case PEEPHOLE_AFTER_COMPARE_OF_INCREMENT:
      stage = &peephole_after_compare_of_increment;
      break;
    case PEEPHOLE_AFTER_MOVE_OF_DECREMENT:
      stage = &peephole_after_move_of_decrement;
      break;
    case PEEPHOLE_AFTER_INCREMENT_OF_MOVE_DESTINATION:
      stage = &peephole_after_increment_of_move_destination;
      break;
    case PEEPHOLE_AFTER_MOVE_TO_ADDRESS_REGISTER:
      stage = &peephole_after_move_to_address_register;
      break;
    case PEEPHOLE_AFTER_MOVE_FROM_ADDRESS_REGISTER:
      stage = &peephole_after_move_from_address_register;
      break;
    case PEEPHOLE_AFTER_LONG_REGISTER_MOVE:
      stage = &peephole_after_long_register_move;
      break;
    default:
      report_internal_error(str_peepcmtc_bad_state);
      stage = 0;
      break;
  }
  if (stage) {
    if (lib_strlen(stage->comments) + 1 < sizeof(stage->comments)) {
      char text[2] = {character, 0};

      lib_strcat(stage->comments, text);
      return;
    }
    peep_abort_window(0);
  }
  lib_fputc(character, asm_output);
}
