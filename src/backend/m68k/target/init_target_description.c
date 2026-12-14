#include "compiler_abi.h"
#include "target_profile.h"
#include "instruction_rules.h"
#include "inline_assembly.h"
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
char *lib_strcpy(char *Destination, const char *Source);
extern char str_noaligndc[];
char *lib_strcat(char *Destination, const char *Source);
extern char str_small[];
extern short data_pointer_width;
extern short function_pointer_width;
extern char str_optbrl[];
char *target_name_text(unsigned short);
extern short target_magic;
int report_format_0x12(char *Format, int);
extern char str_code_for_a_function_must_fit_i[];
extern const char a6_local_equate_prefix_text[];
extern const char a6_local_equate_suffix_text[];
extern const char a6_argument_equate_prefix_text[];
extern const char a6_argument_equate_suffix_text[];
extern const char a6_negative_operand_prefix_text[];
extern const char a6_negative_operand_suffix_text[];
extern const char a6_nonnegative_operand_prefix_text[];
extern const char a6_nonnegative_operand_suffix_text[];
extern const char a7_local_equate_prefix_text[];
extern const char a7_local_equate_suffix_text[];
extern const char a7_argument_equate_prefix_text[];
extern const char a7_argument_equate_suffix_text[];
extern const char a7_negative_operand_prefix_text[];
extern const char a7_negative_operand_suffix_text[];
extern const char a7_nonnegative_operand_prefix_text[];
extern const char a7_nonnegative_operand_suffix_text[];
extern const char a7_dynamic_frame_local_equate_prefix_text[];
extern const char a7_dynamic_frame_negative_operand_prefix_text[];
extern int function_alignment;
extern int stack_alignment;
extern int formal_area_bias;
extern int frame_link_bytes;
extern char type_alignment_by_size[16];
extern short int_type_width;
extern char auto_load_flags;
void select_indexed_address_rules(void);
void select_arithmetic_and_condition_rules(void);
void select_assignment_and_conversion_rules(void);
extern char float_rules_flag;
int select_fpu_rule_tables(void);
int select_fpu_assign_tables(void);
extern char literal_fold_mode;
extern char *ccm_fragment_x;
extern char call_fragment_x_text[];
extern char *ccm_fragment_y;
extern char call_fragment_y_text;
extern char str_optbsl[];
extern int branch_size_mode;
extern char str_move_l_3[];
extern char str_g_a0_g_jsr_g_pc_a0_l[];
extern char str_jbsr[];
extern short far_call_mode;
extern char *ccm_fragment_z;
extern char size_suffix_w_text[];
extern char size_suffix_l_text[];
void disable_pcrel_value_rules(void);
void disable_pcrel_indirect_rules(void);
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
extern char *result_rule_override_operand_rules;
extern char d0_operand_rule;
extern int multiply_method_a;
extern int multiply_method_b;
int init_register_class_masks(void);
int init_target_description(void)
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
  a6_frame_offset_syntax.local_equate_prefix = a6_local_equate_prefix_text;
  a6_frame_offset_syntax.local_equate_suffix = a6_local_equate_suffix_text;
  a6_frame_offset_syntax.negative_operand_prefix = a6_negative_operand_prefix_text;
  a6_frame_offset_syntax.negative_operand_suffix = a6_negative_operand_suffix_text;
  a6_frame_offset_syntax.argument_equate_prefix = a6_argument_equate_prefix_text;
  a6_frame_offset_syntax.argument_equate_suffix = a6_argument_equate_suffix_text;
  a6_frame_offset_syntax.nonnegative_operand_prefix = a6_nonnegative_operand_prefix_text;
  a6_frame_offset_syntax.nonnegative_operand_suffix = a6_nonnegative_operand_suffix_text;
  if ( compiler_options.use_fixed_frame_layout )
    a7_frame_offset_syntax.local_equate_prefix = a7_local_equate_prefix_text;
  else
    a7_frame_offset_syntax.local_equate_prefix = a7_dynamic_frame_local_equate_prefix_text;
  a7_frame_offset_syntax.local_equate_suffix = a7_local_equate_suffix_text;
  if ( compiler_options.use_fixed_frame_layout )
    a7_frame_offset_syntax.negative_operand_prefix = a7_negative_operand_prefix_text;
  else
    a7_frame_offset_syntax.negative_operand_prefix = a7_dynamic_frame_negative_operand_prefix_text;
  a7_frame_offset_syntax.negative_operand_suffix = a7_negative_operand_suffix_text;
  a7_frame_offset_syntax.argument_equate_prefix = a7_argument_equate_prefix_text;
  a7_frame_offset_syntax.argument_equate_suffix = a7_argument_equate_suffix_text;
  a7_frame_offset_syntax.nonnegative_operand_prefix = a7_nonnegative_operand_prefix_text;
  a7_frame_offset_syntax.nonnegative_operand_suffix = a7_nonnegative_operand_suffix_text;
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
  ccm_fragment_x = call_fragment_x_text;
  ccm_fragment_y = &call_fragment_y_text;
  if ( function_pointer_width != 2 && (!compiler_options.pc_relative_functions || far_call_mode != 2) )
  {
    if ( (target_profile.cpu_flags & M68K_CPU_LONG_BRANCH_AND_LINK) != 0 )
    {
      lib_strcat(assembler_options_buffer, str_optbsl);
      branch_size_mode = 2;
    }
    else if ( compiler_options.pc_relative_functions )
    {
      ccm_fragment_x = str_move_l_3;
      ccm_fragment_y = str_g_a0_g_jsr_g_pc_a0_l;
    }
    else
    {
      ccm_fragment_x = str_jbsr;
    }
  }
  if ( far_call_mode == 2 )
  {
    ccm_fragment_z = size_suffix_w_text;
  }
  else
  {
    ccm_fragment_z = size_suffix_l_text;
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
    result_rule_override_operand_rules = &d0_operand_rule;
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
