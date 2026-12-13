#include "compiler_abi.h"
#include "peephole_state.h"
#include "options_file.h"
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char peephole_word_increment_pattern[];
extern enum PeepholeState peephole_state;
extern PeepholeStage peephole_after_move_and_increment;
extern char peephole_word_test_pattern[];
extern char peephole_compare_increment_pattern[];
extern PeepholeStage peephole_after_compare_of_increment;
extern PeepholeStage peephole_after_test_of_move_destination;
extern int peep_emit_rewrite_prefix(void);
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char peep_rewrite_text[];
extern FILE *asm_output;
extern int __cdecl lib_strncmp(const char *Str1, const char *Str2, size_t MaxCount);
extern char str_beq[];
extern int ccm_new_internal_name_id();
extern int __cdecl put_internal_label_line(unsigned int);
extern char str_bra[];
extern char str_bne_3[];
extern char peephole_compare_decrement_pattern[];
extern char peephole_move_decrement_pattern[];
extern char peephole_increment_destination_pattern[];
extern PeepholeStage peephole_after_move_of_decrement;
extern PeepholeStage peephole_after_compare_of_decrement;
extern PeepholeStage peephole_after_increment_of_move_destination;
extern char peephole_move_from_address_pattern[];
extern PeepholeStage peephole_after_move_from_address_register;
extern char peep_branch_prefix[];
extern char peephole_long_test_replacement[];
extern char peephole_reverse_long_move_pattern[];
extern PeepholeStage peephole_after_long_register_move;
extern char peep_label_dangling;
extern int __cdecl peeplab(char *Source, size_t Count);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char peep_window_move_w_line[256];
extern PeepholeStage peephole_after_word_move;
extern char str_subq_w_1_d[];
extern char peep_window_subq_line[256];
extern PeepholeStage peephole_after_word_decrement;
extern char str_move_w_d[];
extern char peep_move_w_comma_d[];
extern short function_pointer_width;
extern char str_move_l_d[];
extern char peep_move_l_comma_a[];
extern char peep_window_move_l_line[256];
extern PeepholeStage peephole_after_move_to_address_register;
extern char str_move_l_d_3[];
extern char peep_move_l_comma_d[];
extern char peep_window_move_l_pair_line[256];
char __cdecl peepins(char *line, char *instruction);

char __cdecl peepins(char *line, char *instruction)
{
  int last_value;
  unsigned int internal_label;

  switch ( peephole_state )
  {
    case PEEPHOLE_AFTER_WORD_MOVE:
      last_value = lib_strcmp(instruction, peephole_word_increment_pattern);
      if ( last_value )
        goto flush_dangling_label;
      peephole_state = PEEPHOLE_AFTER_MOVE_AND_INCREMENT;
      peephole_after_move_and_increment.comments[0] = 0;
      peephole_after_move_and_increment.label[0] = 0;
      break;
    case PEEPHOLE_AFTER_MOVE_AND_INCREMENT:
      last_value = lib_strcmp(instruction, peephole_word_test_pattern);
      if ( last_value )
      {
        last_value = lib_strcmp(instruction, peephole_compare_increment_pattern);
        if ( last_value )
          goto flush_dangling_label;
        peephole_state = PEEPHOLE_AFTER_COMPARE_OF_INCREMENT;
        peephole_after_compare_of_increment.comments[0] = 0;
        peephole_after_compare_of_increment.label[0] = 0;
      }
      else
      {
        peephole_state = PEEPHOLE_AFTER_TEST_OF_MOVE_DESTINATION;
        peephole_after_test_of_move_destination.comments[0] = 0;
        peephole_after_test_of_move_destination.label[0] = 0;
      }
      break;
    case PEEPHOLE_AFTER_TEST_OF_MOVE_DESTINATION:
    case PEEPHOLE_AFTER_COMPARE_OF_DECREMENT:
    case PEEPHOLE_AFTER_COMPARE_OF_INCREMENT:
    case PEEPHOLE_AFTER_INCREMENT_OF_MOVE_DESTINATION:
      if ( !lib_strncmp(line, str_bne_3, 5u) )
      {
        peep_emit_rewrite_prefix();
        lib_fputs(peep_rewrite_text, asm_output);
        CCM1Q_LOW_U8(last_value) = lib_fputs(line + 5, asm_output);
        peephole_state = PEEPHOLE_IDLE;
      }
      else
      {
        if ( lib_strncmp(line, str_beq, 5u) )
          goto flush_dangling_label;
        peep_emit_rewrite_prefix();
        lib_fputs(peep_rewrite_text, asm_output);
        internal_label = ccm_new_internal_name_id();
        put_internal_label_line(internal_label);
        lib_fputs(str_bra, asm_output);
        lib_fputs(line + 5, asm_output);
        CCM1Q_LOW_U8(last_value) = put_internal_label_line(internal_label);
        peephole_state = PEEPHOLE_IDLE;
      }
      break;
    case PEEPHOLE_AFTER_WORD_DECREMENT:
      last_value = lib_strcmp(instruction, peephole_compare_decrement_pattern);
      if ( last_value )
      {
        if ( lib_strncmp(instruction, peephole_move_decrement_pattern, 0xBu) || !instruction[11] || lib_strcmp(instruction + 12, &peephole_move_decrement_pattern[12]) )
          goto flush_dangling_label;
        peephole_state = PEEPHOLE_AFTER_MOVE_OF_DECREMENT;
        peephole_increment_destination_pattern[11] = instruction[11];
        peephole_move_decrement_pattern[11] = peephole_increment_destination_pattern[11];
        peephole_after_move_of_decrement.comments[0] = 0;
        peephole_after_move_of_decrement.label[0] = 0;
        CCM1Q_LOW_U8(last_value) = peephole_increment_destination_pattern[11];
      }
      else
      {
        peephole_state = PEEPHOLE_AFTER_COMPARE_OF_DECREMENT;
        peephole_after_compare_of_decrement.comments[0] = 0;
        peephole_after_compare_of_decrement.label[0] = 0;
      }
      break;
    case PEEPHOLE_AFTER_MOVE_OF_DECREMENT:
      last_value = lib_strcmp(instruction, peephole_increment_destination_pattern);
      if ( last_value )
        goto flush_dangling_label;
      peephole_state = PEEPHOLE_AFTER_INCREMENT_OF_MOVE_DESTINATION;
      peephole_after_increment_of_move_destination.comments[0] = 0;
      peephole_after_increment_of_move_destination.label[0] = 0;
      break;
    case PEEPHOLE_AFTER_MOVE_TO_ADDRESS_REGISTER:
      last_value = lib_strcmp(instruction, peephole_move_from_address_pattern);
      if ( last_value )
        goto flush_dangling_label;
      peephole_state = PEEPHOLE_AFTER_MOVE_FROM_ADDRESS_REGISTER;
      peephole_after_move_from_address_register.comments[0] = 0;
      peephole_after_move_from_address_register.label[0] = 0;
      break;
    case PEEPHOLE_AFTER_MOVE_FROM_ADDRESS_REGISTER:
      if ( lib_strncmp(line, peep_branch_prefix, 2u) || !line[2] || !line[3] || line[4] != 9 )
        goto flush_dangling_label;
      peep_emit_rewrite_prefix();
      lib_fputs(peephole_long_test_replacement, asm_output);
      peep_put_stage(&peephole_after_move_from_address_register, 0, 0);
      CCM1Q_LOW_U8(last_value) = lib_fputs(line, asm_output);
      peephole_state = PEEPHOLE_IDLE;
      break;
    case PEEPHOLE_AFTER_LONG_REGISTER_MOVE:
      if ( lib_strcmp(instruction, peephole_reverse_long_move_pattern) )
        goto flush_dangling_label;
      peep_emit_rewrite_prefix();
      CCM1Q_LOW_U8(last_value) = peep_put_stage(&peephole_after_long_register_move, 0, 0);
      peephole_state = PEEPHOLE_IDLE;
      break;
    default:
flush_dangling_label:
      peep_label_dangling = peeplab(0, 0);
      if ( !compiler_options.use_long_branches || (CCM1Q_LOW_U8(last_value) = function_pointer_width, function_pointer_width == 2) )
      {
        if ( !lib_strncmp(instruction, str_move_w_d, 8u)
          && instruction[8]
          && !lib_strncmp(instruction + 9, peep_move_w_comma_d, 2u)
          && instruction[11]
          && instruction[12] == 10
          && !instruction[13] )
        {
          lib_strcpy(peep_window_move_w_line, line);
          peep_rewrite_text[6] = instruction[8];
          peephole_compare_increment_pattern[11] = peep_rewrite_text[6];
          peephole_word_increment_pattern[13] = peep_rewrite_text[6];
          CCM1Q_LOW_U8(last_value) = instruction[11];
          peephole_word_test_pattern[7] = last_value;
          peephole_after_word_move.comments[0] = 0;
          peephole_after_word_move.label[0] = 0;
          peephole_state = PEEPHOLE_AFTER_WORD_MOVE;
        }
        else
        {
          last_value = lib_strncmp(instruction, str_subq_w_1_d, 0xDu);
          if ( !last_value )
          {
            CCM1Q_LOW_U8(last_value) = instruction[15];
            if ( !(unsigned char)last_value )
            {
              lib_strcpy(peep_window_subq_line, line);
              peep_rewrite_text[6] = instruction[13];
              peephole_compare_decrement_pattern[11] = peep_rewrite_text[6];
              CCM1Q_LOW_U8(last_value) = instruction[13];
              peephole_move_decrement_pattern[8] = last_value;
              peephole_after_word_decrement.comments[0] = 0;
              peephole_after_word_decrement.label[0] = 0;
              peephole_state = PEEPHOLE_AFTER_WORD_DECREMENT;
            }
          }
        }
      }
      if ( peephole_state == PEEPHOLE_IDLE )
      {
        last_value = lib_strncmp(instruction, str_move_l_d, 8u);
        if ( !last_value )
        {
          last_value = (unsigned char)instruction[8];
          if ( (unsigned char)last_value )
          {
            last_value = lib_strncmp(instruction + 9, peep_move_l_comma_a, 2u);
            if ( !last_value )
            {
              CCM1Q_LOW_U8(last_value) = instruction[11];
              if ( (unsigned char)last_value )
              {
                last_value = instruction[12];
                if ( last_value == 10 )
                {
                  CCM1Q_LOW_U8(last_value) = instruction[13];
                  if ( !(unsigned char)last_value )
                  {
                    lib_strcpy(peep_window_move_l_line, line);
                    peephole_move_from_address_pattern[11] = instruction[8];
                    peephole_move_from_address_pattern[8] = instruction[11];
                    CCM1Q_LOW_U8(last_value) = instruction[8];
                    peephole_long_test_replacement[8] = last_value;
                    peephole_after_move_to_address_register.comments[0] = 0;
                    peephole_after_move_to_address_register.label[0] = 0;
                    peephole_state = PEEPHOLE_AFTER_MOVE_TO_ADDRESS_REGISTER;
                  }
                }
              }
            }
          }
        }
      }
      if ( peephole_state == PEEPHOLE_IDLE )
      {
        last_value = lib_strncmp(instruction, str_move_l_d_3, 8u);
        if ( !last_value )
        {
          last_value = (unsigned char)instruction[8];
          if ( (unsigned char)last_value )
          {
            last_value = lib_strncmp(instruction + 9, peep_move_l_comma_d, 2u);
            if ( !last_value )
            {
              CCM1Q_LOW_U8(last_value) = instruction[11];
              if ( (unsigned char)last_value )
              {
                last_value = instruction[12];
                if ( last_value == 10 )
                {
                  CCM1Q_LOW_U8(last_value) = instruction[13];
                  if ( !(unsigned char)last_value )
                  {
                    last_value = instruction[8];
                    if ( last_value != instruction[11] )
                    {
                      lib_strcpy(peep_window_move_l_pair_line, line);
                      peephole_reverse_long_move_pattern[11] = instruction[8];
                      CCM1Q_LOW_U8(last_value) = instruction[11];
                      peephole_reverse_long_move_pattern[8] = last_value;
                      peephole_after_long_register_move.comments[0] = 0;
                      peephole_after_long_register_move.label[0] = 0;
                      peephole_state = PEEPHOLE_AFTER_LONG_REGISTER_MOVE;
                    }
                  }
                }
              }
            }
          }
        }
      }
      if ( peephole_state == PEEPHOLE_IDLE )
      {
        CCM1Q_LOW_U8(last_value) = lib_fputs(line, asm_output);
        peep_label_dangling = 0;
      }
      break;
  }
  return last_value;
}
