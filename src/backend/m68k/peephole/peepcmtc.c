#include "compiler_abi.h"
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
  PeepholeStage *stage;
  int stored;

  result = (char *)peephole_state;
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
      result = (char *)ccm_template_error(str_peepcmtc_bad_state);
reset_comment_scan:
      stage = 0;
      break;
  }
  if ( stage )
  {
    if ( lib_strlen(stage->comments) + 1 >= sizeof(stage->comments) )
    {
      result = (char *)peep_abort_window(0);
      stored = 0;
    }
    else
    {
      character_text[0] = character;
      character_text[1] = 0;
      result = lib_strcat(stage->comments, character_text);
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
