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
extern char str_peeplab_bad_state[];
extern enum PeepholeState peephole_state;
extern unsigned int __cdecl peep_abort_window(bool);
extern char str_peeplab[];
extern char *__cdecl lib_strncpy(char *Destination, const char *Source, size_t Count);
extern int __cdecl is_statement_label(unsigned char *, int);
int __cdecl peeplab(char *label_text, size_t length);

int __cdecl peeplab(char *label_text, size_t length)
{
  PeepholeStage *stage;
  int label_open;

  if ( label_text && is_statement_label(label_text, length) )
  {
    switch ( peephole_state )
    {
      case PEEPHOLE_IDLE:
        goto reset_label_scan;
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
        ccm_template_error(str_peeplab_bad_state);
reset_label_scan:
        stage = 0;
        break;
    }
    if ( stage )
    {
      if ( stage->label[0] )
      {
        peep_abort_window(1);
        return 1;
      }
      else
      {
        if ( (int)(length + 1) > (int)sizeof(stage->label) )
          ccm_template_error(str_peeplab);
        lib_strncpy(stage->label, label_text, length);
        stage->label[length] = 0;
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
