/* 00482a3a peepins (READ: window state machine: DBF (W1/W2), TST.L (W3), copy-back removal (W4)) */
#include "ccm1q_raw.h"
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char peep_window_text_2[] __asm__("DAT_004b4760");
extern int peep_window_state __asm__("DAT_004b9e98");
extern char peep_stage_2 __asm__("DAT_004ba1b8");
extern char peep_stage_2_label __asm__("DAT_004ba3b8");
extern char peep_window_text_3[] __asm__("DAT_004b4770");
extern char peep_window_text_6[] __asm__("DAT_004b47b0");
extern char peep_stage_6 __asm__("DAT_004baa18");
extern char peep_stage_6_label __asm__("DAT_004bac18");
extern char peep_stage_3 __asm__("DAT_004ba3d0");
extern char peep_stage_3_label __asm__("DAT_004ba5d0");
extern int peep_emit_rewrite_prefix(void) __asm__("FUN_00483194");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char peep_rewrite_text[] __asm__("DAT_004b47f0");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl lib_strncmp(const char *Str1, const char *Str2, size_t MaxCount) __asm__("_strncmp");
extern char str_beq[] __asm__("s_BEQ_004b4850");
extern int ccm_new_internal_name_id() __asm__("FUN_004058a7");
extern int __cdecl put_internal_label_line(unsigned int a1) __asm__("FUN_00454cc9");
extern char str_bra[] __asm__("s_BRA_004b4858");
extern char str_bne_004b4848[] __asm__("s_BNE_004b4848");
extern char peep_window_text_5[] __asm__("DAT_004b4780");
extern char peep_window_text_7[] __asm__("DAT_004b4790");
extern char peep_window_text_8[] __asm__("DAT_004b47a0");
extern char peep_stage_7 __asm__("DAT_004bac30");
extern char peep_stage_7_label __asm__("DAT_004bae30");
extern char peep_stage_5 __asm__("DAT_004ba800");
extern char peep_stage_5_label __asm__("DAT_004baa00");
extern char peep_stage_8 __asm__("DAT_004bae48");
extern char peep_stage_8_label __asm__("DAT_004bb048");
extern char peep_window_text_11[] __asm__("DAT_004b47c0");
extern char peep_stage_11 __asm__("DAT_004bb478");
extern char peep_stage_11_label __asm__("DAT_004bb678");
extern char peep_branch_prefix[] __asm__("DAT_004b4860");
extern char peep_rewrite_text_11[] __asm__("DAT_004b47d0");
extern BOOL __cdecl peep_put_stage(char *Str, int a2, int a3) __asm__("FUN_004825fe");
extern char peep_window_text_20_end[] __asm__("DAT_004b47e0");
extern char peep_stage_20 __asm__("DAT_004bb690");
extern char peep_label_dangling __asm__("DAT_004bc462");
extern int __cdecl peeplab(char *Source, size_t Count) __asm__("FUN_00481f2c");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char peep_window_move_w_line[256] __asm__("DAT_004bb060");
extern char peep_stage_1 __asm__("DAT_004b9fa0");
extern char peep_stage_1_label __asm__("DAT_004ba1a0");
extern char str_subq_w_1_d[] __asm__("s_SUBQ.W_#--1,D_004b4874");
extern char peep_window_subq_line[256] __asm__("DAT_004bb160");
extern char peep_stage_4 __asm__("DAT_004ba5e8");
extern char peep_stage_4_label __asm__("DAT_004ba7e8");
extern char str_move_w_d[] __asm__("s_MOVE.W_D_004b4864");
extern char peep_move_w_comma_d[] __asm__("DAT_004b4870");
extern char opt_16 __asm__("DAT_004be656");
extern __int16 ptrf_option __asm__("DAT_004bdb7a");
extern char str_move_l_d_004b4884[] __asm__("s_MOVE.L_D_004b4884");
extern char peep_move_l_comma_a[] __asm__("DAT_004b4890");
extern char peep_window_move_l_line[256] __asm__("DAT_004b9d98");
extern char peep_stage_10 __asm__("DAT_004bb260");
extern char peep_stage_10_label __asm__("DAT_004bb460");
extern char str_move_l_d_004b4894[] __asm__("s_MOVE.L_D_004b4894");
extern char peep_move_l_comma_d[] __asm__("DAT_004b48a0");
extern char peep_window_move_l_pair_line[256] __asm__("DAT_004b9ea0");
extern char peep_stage_20_label __asm__("DAT_004bb890");
char __cdecl peepins(char *line, char *instruction) __asm__("FUN_00482a3a");

char __cdecl peepins(char *line, char *instruction)
{
  int last_value; // eax
  unsigned int internal_label; // [esp+10h] [ebp-4h]

  switch ( peep_window_state )
  {
    case 1:
      last_value = lib_strcmp(instruction, peep_window_text_2);
      if ( last_value )
        goto LABEL_38;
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
          goto LABEL_38;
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
      if ( !lib_strncmp(line, str_bne_004b4848, 5u) )
      {
        peep_emit_rewrite_prefix();
        lib_fputs(peep_rewrite_text, asm_output);
        LOBYTE(last_value) = lib_fputs(line + 5, asm_output);
        peep_window_state = 0;
      }
      else
      {
        if ( lib_strncmp(line, str_beq, 5u) )
          goto LABEL_38;
        peep_emit_rewrite_prefix();
        lib_fputs(peep_rewrite_text, asm_output);
        internal_label = ccm_new_internal_name_id();
        put_internal_label_line(internal_label);
        lib_fputs(str_bra, asm_output);
        lib_fputs(line + 5, asm_output);
        LOBYTE(last_value) = put_internal_label_line(internal_label);
        peep_window_state = 0;
      }
      break;
    case 4:
      last_value = lib_strcmp(instruction, peep_window_text_5);
      if ( last_value )
      {
        if ( lib_strncmp(instruction, peep_window_text_7, 0xBu) || !instruction[11] || lib_strcmp(instruction + 12, &peep_window_text_7[12]) )
          goto LABEL_38;
        peep_window_state = 7;
        peep_window_text_8[11] = instruction[11];
        peep_window_text_7[11] = peep_window_text_8[11];
        peep_stage_7 = 0;
        peep_stage_7_label = 0;
        LOBYTE(last_value) = peep_window_text_8[11];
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
        goto LABEL_38;
      peep_window_state = 8;
      peep_stage_8 = 0;
      peep_stage_8_label = 0;
      break;
    case 10:
      last_value = lib_strcmp(instruction, peep_window_text_11);
      if ( last_value )
        goto LABEL_38;
      peep_window_state = 11;
      peep_stage_11 = 0;
      peep_stage_11_label = 0;
      break;
    case 11:
      if ( lib_strncmp(line, peep_branch_prefix, 2u) || !line[2] || !line[3] || line[4] != 9 )
        goto LABEL_38;
      peep_emit_rewrite_prefix();
      lib_fputs(peep_rewrite_text_11, asm_output);
      peep_put_stage(&peep_stage_11, 0, 0);
      LOBYTE(last_value) = lib_fputs(line, asm_output);
      peep_window_state = 0;
      break;
    case 20:
      if ( lib_strcmp(instruction, peep_window_text_20_end) )
        goto LABEL_38;
      peep_emit_rewrite_prefix();
      LOBYTE(last_value) = peep_put_stage(&peep_stage_20, 0, 0);
      peep_window_state = 0;
      break;
    default:
LABEL_38:
      peep_label_dangling = peeplab(nullptr, 0);
      if ( !opt_16 || (LOBYTE(last_value) = ptrf_option, ptrf_option == 2) )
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
          LOBYTE(last_value) = instruction[11];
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
            LOBYTE(last_value) = instruction[15];
            if ( !(_BYTE)last_value )
            {
              lib_strcpy(peep_window_subq_line, line);
              peep_rewrite_text[6] = instruction[13];
              peep_window_text_5[11] = peep_rewrite_text[6];
              LOBYTE(last_value) = instruction[13];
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
        last_value = lib_strncmp(instruction, str_move_l_d_004b4884, 8u);
        if ( !last_value )
        {
          last_value = (unsigned __int8)instruction[8];
          if ( (_BYTE)last_value )
          {
            last_value = lib_strncmp(instruction + 9, peep_move_l_comma_a, 2u);
            if ( !last_value )
            {
              LOBYTE(last_value) = instruction[11];
              if ( (_BYTE)last_value )
              {
                last_value = instruction[12];
                if ( last_value == 10 )
                {
                  LOBYTE(last_value) = instruction[13];
                  if ( !(_BYTE)last_value )
                  {
                    lib_strcpy(peep_window_move_l_line, line);
                    peep_window_text_11[11] = instruction[8];
                    peep_window_text_11[8] = instruction[11];
                    LOBYTE(last_value) = instruction[8];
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
        last_value = lib_strncmp(instruction, str_move_l_d_004b4894, 8u);
        if ( !last_value )
        {
          last_value = (unsigned __int8)instruction[8];
          if ( (_BYTE)last_value )
          {
            last_value = lib_strncmp(instruction + 9, peep_move_l_comma_d, 2u);
            if ( !last_value )
            {
              LOBYTE(last_value) = instruction[11];
              if ( (_BYTE)last_value )
              {
                last_value = instruction[12];
                if ( last_value == 10 )
                {
                  LOBYTE(last_value) = instruction[13];
                  if ( !(_BYTE)last_value )
                  {
                    last_value = instruction[8];
                    if ( last_value != instruction[11] )
                    {
                      lib_strcpy(peep_window_move_l_pair_line, line);
                      peep_window_text_20_end[11] = instruction[8];
                      LOBYTE(last_value) = instruction[11];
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
        LOBYTE(last_value) = lib_fputs(line, asm_output);
        peep_label_dangling = 0;
      }
      break;
  }
  return last_value;
}
