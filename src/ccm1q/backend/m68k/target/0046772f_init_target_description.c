/* 0046772f init_target_description (READ: the target's assembler directive texts, frame offset forms (A6/A7), assembler options, alignments, register rules (D7..D2, A5..A2, A6, FP7..FP2), register sets, condition inverses and the cpu-flag table selections) */
#include "ccm1q_raw.h"
extern char *align_directive_text __asm__("PTR_s_ALIGN_004ae7ac");
extern char str_align[] __asm__("s_.ALIGN_004ac5e8");
extern char *ds_b_directive __asm__("PTR_DAT_004ae7b0");
extern char str_ds_b[] __asm__("s_DS.B_004ac5f4");
extern char *dc_b_directive __asm__("PTR_DAT_004ae7b4");
extern char str_dc_b[] __asm__("s_DC.B_004ac5fc");
extern char *dc_w_directive __asm__("PTR_DAT_004ae7b8");
extern char str_dc_w[] __asm__("s_DC.W_004ac604");
extern char *dc_l_directive __asm__("PTR_DAT_004ae7bc");
extern char str_dc_l[] __asm__("s_DC.L_004ac60c");
extern char *export_directive __asm__("PTR_s_EXPORT_004ae7c0");
extern char str_xdef[] __asm__("s_XDEF_004ac614");
extern char *option_directive __asm__("PTR_s_OPTION_004ae7c4");
extern char str_option_004ac61c[] __asm__("s_.OPTION_004ac61c");
extern char *region_directive __asm__("PTR_s_REGION_004ae7c8");
extern char str_section[] __asm__("s_SECTION_004ac628");
extern char *assembler_options_text __asm__("PTR_DAT_004ae7a8");
extern char assembler_options_buffer[52] __asm__("DAT_004b8ba8");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char str_noaligndc[] __asm__("s_.NOALIGNDC_004ac634");
extern char *__cdecl lib_strcat(char *Destination, const char *Source) __asm__("FUN_00496ef0");
extern char str_small[] __asm__("s_.SMALL_004ac644");
extern __int16 ccm_internal_object_unit __asm__("DAT_004bdb78");
extern __int16 ptrf_option __asm__("DAT_004bdb7a");
extern char str_optbrl[] __asm__("s_.OPTBRL_004ac650");
extern char *__cdecl target_name_text(unsigned __int16) __asm__("FUN_0049216e");
extern __int16 target_magic __asm__("DAT_004b5cc8");
extern int __cdecl report_format_0x12(char *Format, int) __asm__("FUN_0048f7f0");
extern char str_code_for_a_function_must_fit_i[] __asm__("s_%s_code_for_a_function_must_fit_i_004ac65c");
extern char target_cpu_flags_3 __asm__("DAT_004bd3fc+3");
extern char opt_16 __asm__("DAT_004be656");
extern _UNKNOWN *a6_offset_forms __asm__("PTR_DAT_004ae7d8");
extern _UNKNOWN a6_form_text_0 __asm__("DAT_004ac68c");
extern _UNKNOWN *a6_offset_form_1 __asm__("PTR_DAT_004ae7dc");
extern char a6_form_text_1[] __asm__("DAT_004ac690");
extern char *a6_offset_form_4 __asm__("PTR_DAT_004ae7e8");
extern _UNKNOWN a6_form_text_4 __asm__("DAT_004ac698");
extern int a6_offset_form_5 __asm__("DAT_004ae7ec");
extern char a6_form_text_5[] __asm__("DAT_004ac69c");
extern _UNKNOWN *a6_offset_form_2 __asm__("PTR_DAT_004ae7e0");
extern char a6_form_text_2[] __asm__("DAT_004ac6a4");
extern _UNKNOWN *a6_offset_form_3 __asm__("PTR_DAT_004ae7e4");
extern char a6_form_text_3[] __asm__("DAT_004ac6a8");
extern int a6_offset_form_6 __asm__("DAT_004ae7f0");
extern _UNKNOWN a6_form_text_6 __asm__("DAT_004ac6b0");
extern int a6_offset_form_7 __asm__("DAT_004ae7f4");
extern char a6_form_text_7[] __asm__("DAT_004ac6b4");
extern _UNKNOWN *a7_offset_forms __asm__("PTR_DAT_004ae7f8");
extern char a7_form_text_0[] __asm__("DAT_004ac6c4");
extern char str_998_004ac6bc[] __asm__("s_%-_998_004ac6bc");
extern char opt_6f __asm__("DAT_004be6af");
extern _UNKNOWN *a7_offset_form_1 __asm__("PTR_DAT_004ae7fc");
extern char a7_form_text_1[] __asm__("DAT_004ac6c8");
extern char *a7_offset_form_4 __asm__("PTR_DAT_004ae808");
extern char a7_form_text_4[] __asm__("DAT_004ac6d8");
extern char str_998_004ac6d0[] __asm__("s_%-_998_004ac6d0");
extern int a7_offset_form_5 __asm__("DAT_004ae80c");
extern char a7_form_text_5[] __asm__("DAT_004ac6dc");
extern _UNKNOWN *a7_offset_form_2 __asm__("PTR_DAT_004ae800");
extern char a7_form_text_2[] __asm__("DAT_004ac6e4");
extern _UNKNOWN *a7_offset_form_3 __asm__("PTR_DAT_004ae804");
extern char a7_form_text_3[] __asm__("DAT_004ac6e8");
extern int a7_offset_form_6 __asm__("DAT_004ae810");
extern char a7_form_text_6[] __asm__("DAT_004ac6f0");
extern int a7_offset_form_7 __asm__("DAT_004ae814");
extern char a7_form_text_7[] __asm__("DAT_004ac6f4");
extern int function_alignment __asm__("DAT_004bc7d0");
extern int stack_alignment __asm__("DAT_004bc810");
extern int formal_area_bias __asm__("DAT_004bc784");
extern int frame_link_bytes __asm__("DAT_004bc480");
extern char alignment_4ac128 __asm__("DAT_004ac128");
extern char alignment_4ac124 __asm__("DAT_004ac124");
extern __int16 target_option_word __asm__("DAT_004bd3f4");
extern __int16 int_type_width __asm__("DAT_004bdb88");
extern char auto_load_flags __asm__("DAT_004b48a4");
extern void select_target_tables_4bd3f6() __asm__("FUN_004665ae");
extern void select_cpu_tables_480b70() __asm__("FUN_00480b70");
extern void select_cpu_tables_481220() __asm__("FUN_00481220");
extern char float_rules_flag __asm__("DAT_004ac044");
extern int select_fpu_rule_tables() __asm__("FUN_00480cfc");
extern int select_fpu_assign_tables() __asm__("FUN_004812b1");
extern char target_cpu_flags __asm__("DAT_004bd3fc");
extern char literal_fold_mode __asm__("DAT_004ae81c");
extern int ccm_fragment_x __asm__("DAT_004bcd00");
extern char call_fragment_x_text[] __asm__("DAT_004ac6fc");
extern int ccm_fragment_y __asm__("DAT_004bcd04");
extern _UNKNOWN call_fragment_y_text __asm__("DAT_004ac704");
extern char str_optbsl[] __asm__("s_.OPTBSL_004ac708");
extern int branch_size_mode __asm__("DAT_004a4bfc");
extern char str_move_l_004ac71c[] __asm__("s_MOVE.L_#_004ac71c");
extern char str_g_a0_g_jsr_g_pc_a0_l[] __asm__("s_-$g,A0_$g_JSR_$g(PC,A0.L)_004ac728");
extern char str_jbsr[] __asm__("s_JBSR_004ac714");
extern char opt_1a __asm__("DAT_004be65a");
extern __int16 far_call_mode __asm__("DAT_004bd6fa");
extern int ccm_fragment_z __asm__("DAT_004bd128");
extern char size_suffix_w_text[] __asm__("DAT_004ac744");
extern char size_suffix_l_text[] __asm__("DAT_004ac748");
extern void disable_pcrel_value_rules() __asm__("FUN_0046658f");
extern void disable_pcrel_indirect_rules() __asm__("FUN_00466570");
extern __int16 target_option_word_2 __asm__("DAT_004bd3f6");
extern char narrow_8_allowed __asm__("DAT_004ae824");
extern int register_rules[68] __asm__("DAT_004bc610");
extern _UNKNOWN register_rule_d7 __asm__("DAT_004a8e48");
extern _DWORD register_rules_1 __asm__("DAT_004bc614");
extern _UNKNOWN register_rule_d6 __asm__("DAT_004a8e30");
extern unsigned char ccm1q_anchor_004bc618 __asm__("DAT_004bc614");
#define register_rules_2 (* ((_DWORD *) ((unsigned int)(void *)&ccm1q_anchor_004bc618 + (unsigned int)(4))))
extern _UNKNOWN register_rule_d5 __asm__("DAT_004a8e18");
extern unsigned char ccm1q_anchor_004bc61c __asm__("DAT_004bc614");
#define register_rules_3 (* ((_DWORD *) ((unsigned int)(void *)&ccm1q_anchor_004bc61c + (unsigned int)(8))))
extern _UNKNOWN register_rule_d4 __asm__("DAT_004a8e00");
extern unsigned char ccm1q_anchor_004bc620 __asm__("DAT_004bc614");
#define register_rules_4 (* ((_DWORD *) ((unsigned int)(void *)&ccm1q_anchor_004bc620 + (unsigned int)(12))))
extern _UNKNOWN register_rule_d3 __asm__("DAT_004a8de8");
extern unsigned char ccm1q_anchor_004bc624 __asm__("DAT_004bc614");
#define register_rules_5 (* ((_DWORD *) ((unsigned int)(void *)&ccm1q_anchor_004bc624 + (unsigned int)(16))))
extern _UNKNOWN register_rule_d2 __asm__("DAT_004a8dd0");
extern unsigned char ccm1q_anchor_004bc628 __asm__("DAT_004bc614");
#define register_rules_6 (* ((_DWORD *) ((unsigned int)(void *)&ccm1q_anchor_004bc628 + (unsigned int)(20))))
extern _UNKNOWN register_rule_a5 __asm__("DAT_004a8ed8");
extern unsigned char ccm1q_anchor_004bc62c __asm__("DAT_004bc614");
#define register_rules_7 (* ((_DWORD *) ((unsigned int)(void *)&ccm1q_anchor_004bc62c + (unsigned int)(24))))
extern _UNKNOWN register_rule_a4 __asm__("DAT_004a8ec0");
extern unsigned char ccm1q_anchor_004bc630 __asm__("DAT_004bc614");
#define register_rules_8 (* ((_DWORD *) ((unsigned int)(void *)&ccm1q_anchor_004bc630 + (unsigned int)(28))))
extern _UNKNOWN register_rule_a3 __asm__("DAT_004a8ea8");
extern unsigned char ccm1q_anchor_004bc634 __asm__("DAT_004bc614");
#define register_rules_9 (* ((_DWORD *) ((unsigned int)(void *)&ccm1q_anchor_004bc634 + (unsigned int)(32))))
extern _UNKNOWN register_rule_a2 __asm__("DAT_004a8e90");
extern unsigned char ccm1q_anchor_004bc638 __asm__("DAT_004bc614");
#define register_rules_10 (* ((_DWORD *) ((unsigned int)(void *)&ccm1q_anchor_004bc638 + (unsigned int)(36))))
extern _UNKNOWN register_rule_a6 __asm__("DAT_004a8ef0");
extern unsigned char ccm1q_anchor_004bc63c __asm__("DAT_004bc614");
#define register_rules_11 (* ((_DWORD *) ((unsigned int)(void *)&ccm1q_anchor_004bc63c + (unsigned int)(40))))
extern _UNKNOWN register_rule_fp7 __asm__("DAT_004a8fc8");
extern unsigned char ccm1q_anchor_004bc640 __asm__("DAT_004bc614");
#define register_rules_12 (* ((_DWORD *) ((unsigned int)(void *)&ccm1q_anchor_004bc640 + (unsigned int)(44))))
extern _UNKNOWN register_rule_fp6 __asm__("DAT_004a8fb0");
extern unsigned char ccm1q_anchor_004bc644 __asm__("DAT_004bc614");
#define register_rules_13 (* ((_DWORD *) ((unsigned int)(void *)&ccm1q_anchor_004bc644 + (unsigned int)(48))))
extern _UNKNOWN register_rule_fp5 __asm__("DAT_004a8f98");
extern unsigned char ccm1q_anchor_004bc648 __asm__("DAT_004bc614");
#define register_rules_14 (* ((_DWORD *) ((unsigned int)(void *)&ccm1q_anchor_004bc648 + (unsigned int)(52))))
extern _UNKNOWN register_rule_fp4 __asm__("DAT_004a8f80");
extern unsigned char ccm1q_anchor_004bc64c __asm__("DAT_004bc614");
#define register_rules_15 (* ((_DWORD *) ((unsigned int)(void *)&ccm1q_anchor_004bc64c + (unsigned int)(56))))
extern _UNKNOWN register_rule_fp3 __asm__("DAT_004a8f68");
extern unsigned char ccm1q_anchor_004bc650 __asm__("DAT_004bc614");
#define register_rules_16 (* ((_DWORD *) ((unsigned int)(void *)&ccm1q_anchor_004bc650 + (unsigned int)(60))))
extern _UNKNOWN register_rule_fp2 __asm__("DAT_004a8f50");
extern int reserved_registers __asm__("DAT_004bc47c");
extern int interrupt_saved_registers __asm__("DAT_004bc788");
extern unsigned int scratch_registers __asm__("DAT_004bc780");
extern unsigned int ccm_internal_stack_adjustment __asm__("DAT_004bc78c");
extern int branch_always_code __asm__("DAT_004bc814");
extern int condition_never_code __asm__("DAT_004bc790");
extern int condition_inverse_1 __asm__("DAT_004bd464");
extern int condition_inverse_2 __asm__("DAT_004bd468");
extern int condition_inverse_3 __asm__("DAT_004bd46c");
extern int condition_inverse_4 __asm__("DAT_004bd470");
extern int condition_inverse_5 __asm__("DAT_004bd474");
extern int condition_inverse_6 __asm__("DAT_004bd478");
extern int condition_inverse_7 __asm__("DAT_004bd47c");
extern int condition_inverse_8 __asm__("DAT_004bd480");
extern int condition_inverse_9 __asm__("DAT_004bd484");
extern int condition_inverse_10 __asm__("DAT_004bd488");
extern int condition_inverse_11 __asm__("DAT_004bd48c");
extern int condition_inverse_12 __asm__("DAT_004bd490");
extern int condition_inverse_13 __asm__("DAT_004bd494");
extern int condition_inverse_14 __asm__("DAT_004bd498");
extern int condition_inverse_15 __asm__("DAT_004bd49c");
extern int condition_inverse_16 __asm__("DAT_004bd4a0");
extern int condition_inverse_17 __asm__("DAT_004bd4a4");
extern int condition_inverse_18 __asm__("DAT_004bd4a8");
extern int condition_inverse_19 __asm__("DAT_004bd4ac");
extern int condition_inverse_20 __asm__("DAT_004bd4b0");
extern int condition_inverse_21 __asm__("DAT_004bd4b4");
extern int condition_inverse_22 __asm__("DAT_004bd4b8");
extern _UNKNOWN *result_rule_override __asm__("PTR_DAT_004a9658");
extern _UNKNOWN register_rule_d0_override __asm__("DAT_004a8fe0");
extern char opt_3e __asm__("DAT_004be67e");
extern int multiply_method_a __asm__("DAT_004a1cbc");
extern int multiply_method_b __asm__("DAT_004a1cc0");
extern char target_option_word_3 __asm__("DAT_004bd3f8");
extern char target_cpu_flags_2 __asm__("DAT_004bd3fc+2");
extern char opt_25 __asm__("DAT_004be665");
extern int init_register_class_masks() __asm__("FUN_00467e8d");
int init_target_description() __asm__("FUN_0046772f");

int init_target_description()
{
  char *target_name; // eax
  int rules_end; // [esp+1Ch] [ebp-4h]

  align_directive_text = str_align;
  ds_b_directive = str_ds_b;
  dc_b_directive = str_dc_b;
  dc_w_directive = str_dc_w;
  dc_l_directive = str_dc_l;
  export_directive = str_xdef;
  option_directive = str_option_004ac61c;
  region_directive = str_section;
  assembler_options_text = assembler_options_buffer;
  lib_strcpy(assembler_options_buffer, str_noaligndc);
  if ( ccm_internal_object_unit == 2 || ptrf_option == 2 )
    lib_strcat(assembler_options_buffer, str_small);
  if ( opt_16 && ptrf_option != 2 )
  {
    if ( (target_cpu_flags_3 & 0x10) != 0 )
    {
      lib_strcat(assembler_options_buffer, str_optbrl);
    }
    else
    {
      target_name = target_name_text(target_magic);
      report_format_0x12(str_code_for_a_function_must_fit_i, (int)target_name);
    }
  }
  a6_offset_forms = &a6_form_text_0;
  a6_offset_form_1 = a6_form_text_1;
  a6_offset_form_4 = (char *)&a6_form_text_4;
  a6_offset_form_5 = (int)a6_form_text_5;
  a6_offset_form_2 = a6_form_text_2;
  a6_offset_form_3 = a6_form_text_3;
  a6_offset_form_6 = (int)&a6_form_text_6;
  a6_offset_form_7 = (int)a6_form_text_7;
  if ( opt_6f )
    a7_offset_forms = a7_form_text_0;
  else
    a7_offset_forms = str_998_004ac6bc;
  a7_offset_form_1 = a7_form_text_1;
  if ( opt_6f )
    a7_offset_form_4 = a7_form_text_4;
  else
    a7_offset_form_4 = str_998_004ac6d0;
  a7_offset_form_5 = (int)a7_form_text_5;
  a7_offset_form_2 = a7_form_text_2;
  a7_offset_form_3 = a7_form_text_3;
  a7_offset_form_6 = (int)a7_form_text_6;
  a7_offset_form_7 = (int)a7_form_text_7;
  function_alignment = 2;
  stack_alignment = 2;
  formal_area_bias = 4;
  frame_link_bytes = 4;
  if ( (target_option_word & 8) != 0 && int_type_width == 4 )
  {
    stack_alignment = 4;
    alignment_4ac128 = 4;
    alignment_4ac124 = 4;
  }
  auto_load_flags = 0;
  select_target_tables_4bd3f6();
  select_cpu_tables_480b70();
  select_cpu_tables_481220();
  if ( (target_cpu_flags & 2) != 0 )
  {
    float_rules_flag = 1;
    select_fpu_rule_tables();
    select_fpu_assign_tables();
  }
  if ( !float_rules_flag )
    literal_fold_mode = 2;
  ccm_fragment_x = (int)call_fragment_x_text;
  ccm_fragment_y = (int)&call_fragment_y_text;
  if ( ptrf_option != 2 && (!opt_1a || far_call_mode != 2) )
  {
    if ( (target_cpu_flags_3 & 0x10) != 0 )
    {
      lib_strcat(assembler_options_buffer, str_optbsl);
      branch_size_mode = 2;
    }
    else if ( opt_1a )
    {
      ccm_fragment_x = (int)str_move_l_004ac71c;
      ccm_fragment_y = (int)str_g_a0_g_jsr_g_pc_a0_l;
    }
    else
    {
      ccm_fragment_x = (int)str_jbsr;
    }
  }
  if ( far_call_mode == 2 )
  {
    ccm_fragment_z = (int)size_suffix_w_text;
  }
  else
  {
    ccm_fragment_z = (int)size_suffix_l_text;
    if ( (target_option_word_2 & 2) == 0 )
    {
      disable_pcrel_value_rules();
      disable_pcrel_indirect_rules();
    }
  }
  narrow_8_allowed = 0;
  register_rules[0] = (int)&register_rule_d7;
  register_rules_1 = &register_rule_d6;
  register_rules_2 = &register_rule_d5;
  register_rules_3 = &register_rule_d4;
  register_rules_4 = &register_rule_d3;
  register_rules_5 = &register_rule_d2;
  register_rules_6 = &register_rule_a5;
  register_rules_7 = &register_rule_a4;
  register_rules_8 = &register_rule_a3;
  register_rules_9 = &register_rule_a2;
  register_rules_10 = &register_rule_a6;
  rules_end = 11;
  if ( float_rules_flag )
  {
    register_rules_11 = &register_rule_fp7;
    register_rules_12 = &register_rule_fp6;
    register_rules_13 = &register_rule_fp5;
    register_rules_14 = &register_rule_fp4;
    register_rules_15 = &register_rule_fp3;
    register_rules_16 = &register_rule_fp2;
    rules_end = 17;
  }
  register_rules[rules_end] = 0;
  reserved_registers = 49152;
  interrupt_saved_registers = 771;
  scratch_registers = 197379;
  ccm_internal_stack_adjustment = 0x8000;
  branch_always_code = 11;
  condition_never_code = 12;
  condition_inverse_1 = 2;
  condition_inverse_2 = 1;
  condition_inverse_3 = 4;
  condition_inverse_4 = 3;
  condition_inverse_5 = 6;
  condition_inverse_6 = 5;
  condition_inverse_7 = 8;
  condition_inverse_8 = 7;
  condition_inverse_9 = 10;
  condition_inverse_10 = 9;
  condition_inverse_11 = 12;
  condition_inverse_12 = 11;
  condition_inverse_13 = 14;
  condition_inverse_14 = 13;
  condition_inverse_15 = 16;
  condition_inverse_16 = 15;
  condition_inverse_17 = 18;
  condition_inverse_18 = 17;
  condition_inverse_19 = 20;
  condition_inverse_20 = 19;
  condition_inverse_21 = 22;
  condition_inverse_22 = 21;
  if ( opt_3e )
    result_rule_override = &register_rule_d0_override;
  if ( opt_25 == -1 || opt_25 == 1 )
  {
    if ( target_cpu_flags_3 >= 0 )
      multiply_method_a = 1;
  }
  else if ( target_cpu_flags_3 >= 0 )
  {
    multiply_method_a = 5;
    if ( (target_option_word_3 & 4) != 0 )
      multiply_method_b = 1;
    else
      multiply_method_b = 2;
  }
  else if ( (target_cpu_flags & 0x40) != 0 )
  {
    multiply_method_a = 5;
    multiply_method_b = 2;
  }
  else if ( (target_cpu_flags_2 & 4) != 0 )
  {
    multiply_method_a = 2;
    multiply_method_b = 1;
  }
  else
  {
    multiply_method_a = 4;
    multiply_method_b = 2;
  }
  return init_register_class_masks();
}
