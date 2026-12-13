#include "compiler_abi.h"
#include "peephole_state.h"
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
extern int __cdecl ccm_template_error(char *Source);
extern char str_peepcmts_bad_state[];
extern enum PeepholeState peephole_state;
extern size_t __cdecl lib_strlen(const char *Str);
extern int __cdecl peep_abort_window(int);
extern char *__cdecl lib_strcat(char *Destination, const char *Source);
int __cdecl peepcmts(char *comment);

int __cdecl peepcmts(char *comment)
{
  size_t held_length;
  PeepholeStage *stage;

  switch ( peephole_state )
  {
    case PEEPHOLE_IDLE:
      goto reset_comment_scan;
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
      ccm_template_error(str_peepcmts_bad_state);
reset_comment_scan:
      stage = 0;
      break;
  }
  if ( !stage )
    return 0;
  held_length = lib_strlen(stage->comments);
  if ( lib_strlen(comment) + held_length >= sizeof(stage->comments) )
  {
    peep_abort_window(0);
    return 0;
  }
  else
  {
    lib_strcat(stage->comments, comment);
    return 1;
  }
}
