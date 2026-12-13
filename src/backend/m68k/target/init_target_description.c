#include "compiler_abi.h"
#include "target_profile.h"
#include "instruction_rules.h"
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
extern SdsInstructionRule *register_rules[REGISTER_RULE_LIST_CAPACITY];
extern SdsInstructionRule register_rule_d7;
extern SdsInstructionRule register_rule_d6;
extern SdsInstructionRule register_rule_d5;
extern SdsInstructionRule register_rule_d4;
extern SdsInstructionRule register_rule_d3;
extern SdsInstructionRule register_rule_d2;
extern SdsInstructionRule register_rule_a5;
extern SdsInstructionRule register_rule_a4;
extern SdsInstructionRule register_rule_a3;
extern SdsInstructionRule register_rule_a2;
extern SdsInstructionRule register_rule_a6;
extern SdsInstructionRule register_rule_fp7;
extern SdsInstructionRule register_rule_fp6;
extern SdsInstructionRule register_rule_fp5;
extern SdsInstructionRule register_rule_fp4;
extern SdsInstructionRule register_rule_fp3;
extern SdsInstructionRule register_rule_fp2;
extern int reserved_registers;
extern int interrupt_saved_registers;
extern unsigned int scratch_registers;
extern unsigned int ccm_internal_stack_adjustment;
extern int branch_always_code;
extern int condition_never_code;
extern int condition_code_map[M68K_BRANCH_CODE_COUNT];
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
  int branch_code;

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
  register_rules[0] = &register_rule_d7;
  register_rules[1] = &register_rule_d6;
  register_rules[2] = &register_rule_d5;
  register_rules[3] = &register_rule_d4;
  register_rules[4] = &register_rule_d3;
  register_rules[5] = &register_rule_d2;
  register_rules[6] = &register_rule_a5;
  register_rules[7] = &register_rule_a4;
  register_rules[8] = &register_rule_a3;
  register_rules[9] = &register_rule_a2;
  register_rules[10] = &register_rule_a6;
  rules_end = BASE_REGISTER_RULE_COUNT;
  if ( float_rules_flag )
  {
    register_rules[11] = &register_rule_fp7;
    register_rules[12] = &register_rule_fp6;
    register_rules[13] = &register_rule_fp5;
    register_rules[14] = &register_rule_fp4;
    register_rules[15] = &register_rule_fp3;
    register_rules[16] = &register_rule_fp2;
    rules_end += FPU_REGISTER_RULE_COUNT;
  }
  register_rules[rules_end] = 0;
  reserved_registers = 49152;
  interrupt_saved_registers = 771;
  scratch_registers = 197379;
  ccm_internal_stack_adjustment = 0x8000;
  branch_always_code = M68K_BRANCH_ALWAYS;
  condition_never_code = M68K_BRANCH_NEVER;
  /* Each consecutive pair contains a condition and its negation. */
  for (branch_code = 1; branch_code < M68K_BRANCH_CODE_COUNT; branch_code += 2)
  {
    condition_code_map[branch_code] = branch_code + 1;
    condition_code_map[branch_code + 1] = branch_code;
  }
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
