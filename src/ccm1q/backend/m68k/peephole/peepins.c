#include "compiler_abi.h"
#include "options_file.h"
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char peep_window_text_2[];
extern int peep_window_state;
extern char peep_stage_2;
extern char peep_stage_2_label;
extern char peep_window_text_3[];
extern char peep_window_text_6[];
extern char peep_stage_6;
extern char peep_stage_6_label;
extern char peep_stage_3;
extern char peep_stage_3_label;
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
extern char peep_window_text_5[];
extern char peep_window_text_7[];
extern char peep_window_text_8[];
extern char peep_stage_7;
extern char peep_stage_7_label;
extern char peep_stage_5;
extern char peep_stage_5_label;
extern char peep_stage_8;
extern char peep_stage_8_label;
extern char peep_window_text_11[];
extern char peep_stage_11;
extern char peep_stage_11_label;
extern char peep_branch_prefix[];
extern char peep_rewrite_text_11[];
extern int __cdecl peep_put_stage(char *Str, int, int);
extern char peep_window_text_20_end[];
extern char peep_stage_20;
extern char peep_label_dangling;
extern int __cdecl peeplab(char *Source, size_t Count);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char peep_window_move_w_line[256];
extern char peep_stage_1;
extern char peep_stage_1_label;
extern char str_subq_w_1_d[];
extern char peep_window_subq_line[256];
extern char peep_stage_4;
extern char peep_stage_4_label;
extern char str_move_w_d[];
extern char peep_move_w_comma_d[];
extern short function_pointer_width;
extern char str_move_l_d[];
extern char peep_move_l_comma_a[];
extern char peep_window_move_l_line[256];
extern char peep_stage_10;
extern char peep_stage_10_label;
extern char str_move_l_d_3[];
extern char peep_move_l_comma_d[];
extern char peep_window_move_l_pair_line[256];
extern char peep_stage_20_label;
char __cdecl peepins(char *line, char *instruction);

char __cdecl peepins(char *line, char *instruction)
{
  int last_value;
  unsigned int internal_label;

  switch ( peep_window_state )
  {
    case 1:
      last_value = lib_strcmp(instruction, peep_window_text_2);
      if ( last_value )
        goto flush_dangling_label;
      peep_window_state = 2;
      peep_stage_2 = 0;
      peep_stage_2_label = 0;
      break;
    case 2:
      last_value = lib_strcmp(instruction, peep_window_text_3);
      if ( last_value )
      {
        last_value = lib_strcmp(instruction, peep_window_text_6);
        if ( last_value )
          goto flush_dangling_label;
        peep_window_state = 6;
        peep_stage_6 = 0;
        peep_stage_6_label = 0;
      }
      else
      {
        peep_window_state = 3;
        peep_stage_3 = 0;
        peep_stage_3_label = 0;
      }
      break;
    case 3:
    case 5:
    case 6:
    case 8:
      if ( !lib_strncmp(line, str_bne_3, 5u) )
      {
        peep_emit_rewrite_prefix();
        lib_fputs(peep_rewrite_text, asm_output);
        CCM1Q_LOW_U8(last_value) = lib_fputs(line + 5, asm_output);
        peep_window_state = 0;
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
        peep_window_state = 0;
      }
      break;
    case 4:
      last_value = lib_strcmp(instruction, peep_window_text_5);
      if ( last_value )
      {
        if ( lib_strncmp(instruction, peep_window_text_7, 0xBu) || !instruction[11] || lib_strcmp(instruction + 12, &peep_window_text_7[12]) )
          goto flush_dangling_label;
        peep_window_state = 7;
        peep_window_text_8[11] = instruction[11];
        peep_window_text_7[11] = peep_window_text_8[11];
        peep_stage_7 = 0;
        peep_stage_7_label = 0;
        CCM1Q_LOW_U8(last_value) = peep_window_text_8[11];
      }
      else
      {
        peep_window_state = 5;
        peep_stage_5 = 0;
        peep_stage_5_label = 0;
      }
      break;
    case 7:
      last_value = lib_strcmp(instruction, peep_window_text_8);
      if ( last_value )
        goto flush_dangling_label;
      peep_window_state = 8;
      peep_stage_8 = 0;
      peep_stage_8_label = 0;
      break;
    case 10:
      last_value = lib_strcmp(instruction, peep_window_text_11);
      if ( last_value )
        goto flush_dangling_label;
      peep_window_state = 11;
      peep_stage_11 = 0;
      peep_stage_11_label = 0;
      break;
    case 11:
      if ( lib_strncmp(line, peep_branch_prefix, 2u) || !line[2] || !line[3] || line[4] != 9 )
        goto flush_dangling_label;
      peep_emit_rewrite_prefix();
      lib_fputs(peep_rewrite_text_11, asm_output);
      peep_put_stage(&peep_stage_11, 0, 0);
      CCM1Q_LOW_U8(last_value) = lib_fputs(line, asm_output);
      peep_window_state = 0;
      break;
    case 20:
      if ( lib_strcmp(instruction, peep_window_text_20_end) )
        goto flush_dangling_label;
      peep_emit_rewrite_prefix();
      CCM1Q_LOW_U8(last_value) = peep_put_stage(&peep_stage_20, 0, 0);
      peep_window_state = 0;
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
          peep_window_text_6[11] = peep_rewrite_text[6];
          peep_window_text_2[13] = peep_rewrite_text[6];
          CCM1Q_LOW_U8(last_value) = instruction[11];
          peep_window_text_3[7] = last_value;
          peep_stage_1 = 0;
          peep_stage_1_label = 0;
          peep_window_state = 1;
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
              peep_window_text_5[11] = peep_rewrite_text[6];
              CCM1Q_LOW_U8(last_value) = instruction[13];
              peep_window_text_7[8] = last_value;
              peep_stage_4 = 0;
              peep_stage_4_label = 0;
              peep_window_state = 4;
            }
          }
        }
      }
      if ( !peep_window_state )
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
                    peep_window_text_11[11] = instruction[8];
                    peep_window_text_11[8] = instruction[11];
                    CCM1Q_LOW_U8(last_value) = instruction[8];
                    peep_rewrite_text_11[8] = last_value;
                    peep_stage_10 = 0;
                    peep_stage_10_label = 0;
                    peep_window_state = 10;
                  }
                }
              }
            }
          }
        }
      }
      if ( !peep_window_state )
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
                      peep_window_text_20_end[11] = instruction[8];
                      CCM1Q_LOW_U8(last_value) = instruction[11];
                      peep_window_text_20_end[8] = last_value;
                      peep_stage_20 = 0;
                      peep_stage_20_label = 0;
                      peep_window_state = 20;
                    }
                  }
                }
              }
            }
          }
        }
      }
      if ( !peep_window_state )
      {
        CCM1Q_LOW_U8(last_value) = lib_fputs(line, asm_output);
        peep_label_dangling = 0;
      }
      break;
  }
  return last_value;
}
