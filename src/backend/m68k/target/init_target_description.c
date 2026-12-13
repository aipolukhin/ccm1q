#include "compiler_abi.h"
#include "target_profile.h"
#include "options_file.h"
extern char *align_directive_text;
extern char str_align[];
extern char *ds_b_directive;
extern char str_ds_b[];
extern char *dc_b_directive;
extern char str_dc_b[];
extern char *dc_w_directive;
extern char str_dc_w[];
extern char *dc_l_directive;
extern char str_dc_l[];
extern char *export_directive;
extern char str_xdef[];
extern char *option_directive;
extern char str_option[];
extern char *region_directive;
extern char str_section[];
extern char *assembler_options_text;
extern char assembler_options_buffer[52];
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char str_noaligndc[];
extern char *__cdecl lib_strcat(char *Destination, const char *Source);
extern char str_small[];
extern short data_pointer_width;
extern short function_pointer_width;
extern char str_optbrl[];
extern char *__cdecl target_name_text(unsigned short);
extern short target_magic;
extern int __cdecl report_format_0x12(char *Format, int);
extern char str_code_for_a_function_must_fit_i[];
extern char *a6_offset_forms;
extern char a6_form_text_0;
extern char *a6_offset_form_1;
extern char a6_form_text_1[];
extern char *a6_offset_form_4;
extern char a6_form_text_4;
extern int a6_offset_form_5;
extern char a6_form_text_5[];
extern char *a6_offset_form_2;
extern char a6_form_text_2[];
extern char *a6_offset_form_3;
extern char a6_form_text_3[];
extern int a6_offset_form_6;
extern char a6_form_text_6;
extern int a6_offset_form_7;
extern char a6_form_text_7[];
extern char *a7_offset_forms;
extern char a7_form_text_0[];
extern char str_998_3[];
extern char *a7_offset_form_1;
extern char a7_form_text_1[];
extern char *a7_offset_form_4;
extern char a7_form_text_4[];
extern char str_998_5[];
extern int a7_offset_form_5;
extern char a7_form_text_5[];
extern char *a7_offset_form_2;
extern char a7_form_text_2[];
extern char *a7_offset_form_3;
extern char a7_form_text_3[];
extern int a7_offset_form_6;
extern char a7_form_text_6[];
extern int a7_offset_form_7;
extern char a7_form_text_7[];
extern int function_alignment;
extern int stack_alignment;
extern int formal_area_bias;
extern int frame_link_bytes;
extern char type_alignment_by_size[16];
extern short int_type_width;
extern char auto_load_flags;
extern void select_indexed_address_rules();
extern void select_arithmetic_and_condition_rules();
extern void select_assignment_and_conversion_rules();
extern char float_rules_flag;
extern int select_fpu_rule_tables();
extern int select_fpu_assign_tables();
extern char literal_fold_mode;
extern int ccm_fragment_x;
extern char call_fragment_x_text[];
extern int ccm_fragment_y;
extern char call_fragment_y_text;
extern char str_optbsl[];
extern int branch_size_mode;
extern char str_move_l_3[];
extern char str_g_a0_g_jsr_g_pc_a0_l[];
extern char str_jbsr[];
extern short far_call_mode;
extern int ccm_fragment_z;
extern char size_suffix_w_text[];
extern char size_suffix_l_text[];
extern void disable_pcrel_value_rules();
extern void disable_pcrel_indirect_rules();
extern char narrow_8_allowed;
extern int register_rules[68];
extern char register_rule_d7;
extern unsigned int register_rules_1;
extern char register_rule_d6;
extern unsigned char ccm1q_anchor_slot_3;
#define register_rules_2 (* ((unsigned int *) ((unsigned int)(void *)&ccm1q_anchor_slot_3 + (unsigned int)(4))))
extern char register_rule_d5;
extern unsigned char ccm1q_anchor_slot_5;
#define register_rules_3 (* ((unsigned int *) ((unsigned int)(void *)&ccm1q_anchor_slot_5 + (unsigned int)(8))))
extern char register_rule_d4;
extern unsigned char ccm1q_anchor_slot_7;
#define register_rules_4 (* ((unsigned int *) ((unsigned int)(void *)&ccm1q_anchor_slot_7 + (unsigned int)(12))))
extern char register_rule_d3;
extern unsigned char ccm1q_anchor_slot_9;
#define register_rules_5 (* ((unsigned int *) ((unsigned int)(void *)&ccm1q_anchor_slot_9 + (unsigned int)(16))))
extern char register_rule_d2;
extern unsigned char ccm1q_anchor_slot_11;
#define register_rules_6 (* ((unsigned int *) ((unsigned int)(void *)&ccm1q_anchor_slot_11 + (unsigned int)(20))))
extern char register_rule_a5;
extern unsigned char ccm1q_anchor_slot_13;
#define register_rules_7 (* ((unsigned int *) ((unsigned int)(void *)&ccm1q_anchor_slot_13 + (unsigned int)(24))))
extern char register_rule_a4;
extern unsigned char ccm1q_anchor_slot_15;
#define register_rules_8 (* ((unsigned int *) ((unsigned int)(void *)&ccm1q_anchor_slot_15 + (unsigned int)(28))))
extern char register_rule_a3;
extern unsigned char ccm1q_anchor_slot_17;
#define register_rules_9 (* ((unsigned int *) ((unsigned int)(void *)&ccm1q_anchor_slot_17 + (unsigned int)(32))))
extern char register_rule_a2;
extern unsigned char ccm1q_anchor_slot_19;
#define register_rules_10 (* ((unsigned int *) ((unsigned int)(void *)&ccm1q_anchor_slot_19 + (unsigned int)(36))))
extern char register_rule_a6;
extern unsigned char ccm1q_anchor_slot_21;
#define register_rules_11 (* ((unsigned int *) ((unsigned int)(void *)&ccm1q_anchor_slot_21 + (unsigned int)(40))))
extern char register_rule_fp7;
extern unsigned char ccm1q_anchor_slot_23;
#define register_rules_12 (* ((unsigned int *) ((unsigned int)(void *)&ccm1q_anchor_slot_23 + (unsigned int)(44))))
extern char register_rule_fp6;
extern unsigned char ccm1q_anchor_slot_25;
#define register_rules_13 (* ((unsigned int *) ((unsigned int)(void *)&ccm1q_anchor_slot_25 + (unsigned int)(48))))
extern char register_rule_fp5;
extern unsigned char ccm1q_anchor_slot_27;
#define register_rules_14 (* ((unsigned int *) ((unsigned int)(void *)&ccm1q_anchor_slot_27 + (unsigned int)(52))))
extern char register_rule_fp4;
extern unsigned char ccm1q_anchor_slot_29;
#define register_rules_15 (* ((unsigned int *) ((unsigned int)(void *)&ccm1q_anchor_slot_29 + (unsigned int)(56))))
extern char register_rule_fp3;
extern unsigned char ccm1q_anchor_slot_31;
#define register_rules_16 (* ((unsigned int *) ((unsigned int)(void *)&ccm1q_anchor_slot_31 + (unsigned int)(60))))
extern char register_rule_fp2;
extern int reserved_registers;
extern int interrupt_saved_registers;
extern unsigned int scratch_registers;
extern unsigned int ccm_internal_stack_adjustment;
extern int branch_always_code;
extern int condition_never_code;
extern int condition_inverse_1;
extern int condition_inverse_2;
extern int condition_inverse_3;
extern int condition_inverse_4;
extern int condition_inverse_5;
extern int condition_inverse_6;
extern int condition_inverse_7;
extern int condition_inverse_8;
extern int condition_inverse_9;
extern int condition_inverse_10;
extern int condition_inverse_11;
extern int condition_inverse_12;
extern int condition_inverse_13;
extern int condition_inverse_14;
extern int condition_inverse_15;
extern int condition_inverse_16;
extern int condition_inverse_17;
extern int condition_inverse_18;
extern int condition_inverse_19;
extern int condition_inverse_20;
extern int condition_inverse_21;
extern int condition_inverse_22;
extern char *result_rule_override;
extern char register_rule_d0_override;
extern int multiply_method_a;
extern int multiply_method_b;
extern int init_register_class_masks();
int init_target_description();

int init_target_description()
{
  char *target_name;
  int rules_end;

  align_directive_text = str_align;
  ds_b_directive = str_ds_b;
  dc_b_directive = str_dc_b;
  dc_w_directive = str_dc_w;
  dc_l_directive = str_dc_l;
  export_directive = str_xdef;
  option_directive = str_option;
  region_directive = str_section;
  assembler_options_text = assembler_options_buffer;
  lib_strcpy(assembler_options_buffer, str_noaligndc);
  if ( data_pointer_width == 2 || function_pointer_width == 2 )
    lib_strcat(assembler_options_buffer, str_small);
  if ( compiler_options.use_long_branches && function_pointer_width != 2 )
  {
    if ( (target_profile.cpu_flags & M68K_CPU_LONG_BRANCH_AND_LINK) != 0 )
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
  if ( compiler_options.use_fixed_frame_layout )
    a7_offset_forms = a7_form_text_0;
  else
    a7_offset_forms = str_998_3;
  a7_offset_form_1 = a7_form_text_1;
  if ( compiler_options.use_fixed_frame_layout )
    a7_offset_form_4 = a7_form_text_4;
  else
    a7_offset_form_4 = str_998_5;
  a7_offset_form_5 = (int)a7_form_text_5;
  a7_offset_form_2 = a7_form_text_2;
  a7_offset_form_3 = a7_form_text_3;
  a7_offset_form_6 = (int)a7_form_text_6;
  a7_offset_form_7 = (int)a7_form_text_7;
  function_alignment = 2;
  stack_alignment = 2;
  formal_area_bias = 4;
  frame_link_bytes = 4;
  if ( (target_profile.instruction_features & M68K_STACK_ALIGN_LONG) != 0 && int_type_width == 4 )
  {
    stack_alignment = 4;
    type_alignment_by_size[8] = 4;
    type_alignment_by_size[4] = 4;
  }
  auto_load_flags = 0;
  select_indexed_address_rules();
  select_arithmetic_and_condition_rules();
  select_assignment_and_conversion_rules();
  if ( (target_profile.cpu_flags & M68K_CPU_FPU) != 0 )
  {
    float_rules_flag = 1;
    select_fpu_rule_tables();
    select_fpu_assign_tables();
  }
  if ( !float_rules_flag )
    literal_fold_mode = 2;
  ccm_fragment_x = (int)call_fragment_x_text;
  ccm_fragment_y = (int)&call_fragment_y_text;
  if ( function_pointer_width != 2 && (!compiler_options.pc_relative_functions || far_call_mode != 2) )
  {
    if ( (target_profile.cpu_flags & M68K_CPU_LONG_BRANCH_AND_LINK) != 0 )
    {
      lib_strcat(assembler_options_buffer, str_optbsl);
      branch_size_mode = 2;
    }
    else if ( compiler_options.pc_relative_functions )
    {
      ccm_fragment_x = (int)str_move_l_3;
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
    if ( (target_profile.addressing_features & M68K_ADDRESS_SCALED_INDEX) == 0 )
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
  if ( compiler_options.force_d0_result_rule )
    result_rule_override = &register_rule_d0_override;
  if ( compiler_options.code_size_preference == -1 || compiler_options.code_size_preference == 1 )
  {
    if ( !(target_profile.cpu_flags & M68K_CPU_LONG_MULTIPLY_DIVIDE) )
      multiply_method_a = 1;
  }
  else if ( !(target_profile.cpu_flags & M68K_CPU_LONG_MULTIPLY_DIVIDE) )
  {
    multiply_method_a = 5;
    if ( (target_profile.auxiliary_features & 4u) != 0 )
      multiply_method_b = 1;
    else
      multiply_method_b = 2;
  }
  else if ( (target_profile.cpu_flags & 0x40u) != 0 )
  {
    multiply_method_a = 5;
    multiply_method_b = 2;
  }
  else if ( (target_profile.cpu_flags & 0x00040000u) != 0 )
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
