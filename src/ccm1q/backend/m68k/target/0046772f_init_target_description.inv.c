/* Inverse of init_target_description (0046772f), from its code: the assembler directive
   texts, the A6 and A7 frame offset forms (the A7 ones by opt_6f), the alignments (4 for a
   long-int target with option bit 8), the auto-load flags, the register rules (D7..D2,
   A5..A2, A6, then FP7..FP2 with float rules, the end 0), the register sets, the branch and
   condition codes with their 22 inverses, the result rule override (opt_3e) and the
   multiply methods (opt_25 and the cpu flags) are set from constants and the target flags;
   the assembler options text is ".NOALIGNDC" with ".SMALL" (unit or ptrf 2), ".OPTBRL" (opt_16
   on an optbrl cpu; another cpu the "code for a function must fit" warning with the target's
   name: target_name_text, report_format_0x12) and ".OPTBSL" (no ptrf 2, no opt_1a far calls,
   an optbrl cpu; else the call fragments for opt_1a or JBSR); the target and cpu tables are
   selected (select_target_tables_4bd3f6, select_cpu_tables_480b70 and _481220; with cpu
   flag 2 float_rules_flag and select_fpu_rule_tables, select_fpu_assign_tables; for word
   calls without flag 2 of target_option_word_2 disable_pcrel_value_rules and
   disable_pcrel_indirect_rules); the value the register class masks'
   (init_register_class_masks).  So the state after and the trace (the warning's and the
   selections' records) hold; every word it sets is overwritten: any, the ones a branch does
   not set as they were (inv_init_target_description_holds: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char *align_directive_text_target __asm__("PTR_s_ALIGN_004ae7ac");
extern char str_align_target[] __asm__("s_.ALIGN_004ac5e8");
extern char *ds_b_directive_target __asm__("PTR_DAT_004ae7b0");
extern char str_ds_b_target[] __asm__("s_DS.B_004ac5f4");
extern char *dc_b_directive_target __asm__("PTR_DAT_004ae7b4");
extern char str_dc_b_target[] __asm__("s_DC.B_004ac5fc");
extern char *dc_w_directive_target __asm__("PTR_DAT_004ae7b8");
extern char str_dc_w_target[] __asm__("s_DC.W_004ac604");
extern char *dc_l_directive_target __asm__("PTR_DAT_004ae7bc");
extern char str_dc_l_target[] __asm__("s_DC.L_004ac60c");
extern char *export_directive_target __asm__("PTR_s_EXPORT_004ae7c0");
extern char str_xdef_target[] __asm__("s_XDEF_004ac614");
extern char *option_directive_target __asm__("PTR_s_OPTION_004ae7c4");
extern char str_option_004ac61c_target[] __asm__("s_.OPTION_004ac61c");
extern char *region_directive_target __asm__("PTR_s_REGION_004ae7c8");
extern char str_section_target[] __asm__("s_SECTION_004ac628");
extern char *assembler_options_text_target __asm__("PTR_DAT_004ae7a8");
extern char assembler_options_buffer_target[52] __asm__("DAT_004b8ba8");
extern char str_noaligndc_target[] __asm__("s_.NOALIGNDC_004ac634");
extern char str_small_target[] __asm__("s_.SMALL_004ac644");
extern short ccm_internal_object_unit_target __asm__("DAT_004bdb78");
extern short ptrf_option_target __asm__("DAT_004bdb7a");
extern char str_optbrl_target[] __asm__("s_.OPTBRL_004ac650");
extern short target_magic_target __asm__("DAT_004b5cc8");
extern char str_code_for_a_function_must_fit_i_target[] __asm__("s_%s_code_for_a_function_must_fit_i_004ac65c");
extern char target_cpu_flags_3_target __asm__("DAT_004bd3fc+3");
extern char opt_16_target __asm__("DAT_004be656");
extern unsigned char *a6_offset_forms_target __asm__("PTR_DAT_004ae7d8");
extern unsigned char a6_form_text_0_target[1] __asm__("DAT_004ac68c");
extern unsigned char *a6_offset_form_1_target __asm__("PTR_DAT_004ae7dc");
extern char a6_form_text_1_target[] __asm__("DAT_004ac690");
extern char *a6_offset_form_4_target __asm__("PTR_DAT_004ae7e8");
extern unsigned char a6_form_text_4_target[1] __asm__("DAT_004ac698");
extern int a6_offset_form_5_target __asm__("DAT_004ae7ec");
extern char a6_form_text_5_target[] __asm__("DAT_004ac69c");
extern unsigned char *a6_offset_form_2_target __asm__("PTR_DAT_004ae7e0");
extern char a6_form_text_2_target[] __asm__("DAT_004ac6a4");
extern unsigned char *a6_offset_form_3_target __asm__("PTR_DAT_004ae7e4");
extern char a6_form_text_3_target[] __asm__("DAT_004ac6a8");
extern int a6_offset_form_6_target __asm__("DAT_004ae7f0");
extern unsigned char a6_form_text_6_target[1] __asm__("DAT_004ac6b0");
extern int a6_offset_form_7_target __asm__("DAT_004ae7f4");
extern char a6_form_text_7_target[] __asm__("DAT_004ac6b4");
extern unsigned char *a7_offset_forms_target __asm__("PTR_DAT_004ae7f8");
extern char a7_form_text_0_target[] __asm__("DAT_004ac6c4");
extern char str_998_004ac6bc_target[] __asm__("s_%-_998_004ac6bc");
extern char opt_6f_target __asm__("DAT_004be6af");
extern unsigned char *a7_offset_form_1_target __asm__("PTR_DAT_004ae7fc");
extern char a7_form_text_1_target[] __asm__("DAT_004ac6c8");
extern char *a7_offset_form_4_target __asm__("PTR_DAT_004ae808");
extern char a7_form_text_4_target[] __asm__("DAT_004ac6d8");
extern char str_998_004ac6d0_target[] __asm__("s_%-_998_004ac6d0");
extern int a7_offset_form_5_target __asm__("DAT_004ae80c");
extern char a7_form_text_5_target[] __asm__("DAT_004ac6dc");
extern unsigned char *a7_offset_form_2_target __asm__("PTR_DAT_004ae800");
extern char a7_form_text_2_target[] __asm__("DAT_004ac6e4");
extern unsigned char *a7_offset_form_3_target __asm__("PTR_DAT_004ae804");
extern char a7_form_text_3_target[] __asm__("DAT_004ac6e8");
extern int a7_offset_form_6_target __asm__("DAT_004ae810");
extern char a7_form_text_6_target[] __asm__("DAT_004ac6f0");
extern int a7_offset_form_7_target __asm__("DAT_004ae814");
extern char a7_form_text_7_target[] __asm__("DAT_004ac6f4");
extern int function_alignment_target __asm__("DAT_004bc7d0");
extern int stack_alignment_target __asm__("DAT_004bc810");
extern int formal_area_bias_target __asm__("DAT_004bc784");
extern int frame_link_bytes_target __asm__("DAT_004bc480");
extern char alignment_4ac128_target __asm__("DAT_004ac128");
extern char alignment_4ac124_target __asm__("DAT_004ac124");
extern short target_option_word_target __asm__("DAT_004bd3f4");
extern short int_type_width_target __asm__("DAT_004bdb88");
extern char auto_load_flags_target __asm__("DAT_004b48a4");
extern char float_rules_flag_target __asm__("DAT_004ac044");
extern char target_cpu_flags_target __asm__("DAT_004bd3fc");
extern char literal_fold_mode_target __asm__("DAT_004ae81c");
extern int ccm_fragment_x_target __asm__("DAT_004bcd00");
extern char call_fragment_x_text_target[] __asm__("DAT_004ac6fc");
extern int ccm_fragment_y_target __asm__("DAT_004bcd04");
extern unsigned char call_fragment_y_text_target[1] __asm__("DAT_004ac704");
extern char str_optbsl_target[] __asm__("s_.OPTBSL_004ac708");
extern int branch_size_mode_target __asm__("DAT_004a4bfc");
extern char str_move_l_target[] __asm__("s_MOVE.L_#_004ac71c");
extern char str_g_a0_g_jsr_g_pc_a0_l_target[] __asm__("s_-$g,A0_$g_JSR_$g(PC,A0.L)_004ac728");
extern char str_jbsr_target[] __asm__("s_JBSR_004ac714");
extern char opt_1a_target __asm__("DAT_004be65a");
extern short far_call_mode_target __asm__("DAT_004bd6fa");
extern int ccm_fragment_z_target __asm__("DAT_004bd128");
extern char size_suffix_w_text_target[] __asm__("DAT_004ac744");
extern char size_suffix_l_text_target[] __asm__("DAT_004ac748");
extern short target_option_word_2_target __asm__("DAT_004bd3f6");
extern char narrow_8_allowed_target __asm__("DAT_004ae824");
extern int register_rules_target[68] __asm__("DAT_004bc610");
extern unsigned char register_rule_d7_target[1] __asm__("DAT_004a8e48");
extern unsigned char register_rule_d6_target[1] __asm__("DAT_004a8e30");
extern unsigned char register_rule_d5_target[1] __asm__("DAT_004a8e18");
extern unsigned char register_rule_d4_target[1] __asm__("DAT_004a8e00");
extern unsigned char register_rule_d3_target[1] __asm__("DAT_004a8de8");
extern unsigned char register_rule_d2_target[1] __asm__("DAT_004a8dd0");
extern unsigned char register_rule_a5_target[1] __asm__("DAT_004a8ed8");
extern unsigned char register_rule_a4_target[1] __asm__("DAT_004a8ec0");
extern unsigned char register_rule_a3_target[1] __asm__("DAT_004a8ea8");
extern unsigned char register_rule_a2_target[1] __asm__("DAT_004a8e90");
extern unsigned char register_rule_a6_target[1] __asm__("DAT_004a8ef0");
extern unsigned char register_rule_fp7_target[1] __asm__("DAT_004a8fc8");
extern unsigned char register_rule_fp6_target[1] __asm__("DAT_004a8fb0");
extern unsigned char register_rule_fp5_target[1] __asm__("DAT_004a8f98");
extern unsigned char register_rule_fp4_target[1] __asm__("DAT_004a8f80");
extern unsigned char register_rule_fp3_target[1] __asm__("DAT_004a8f68");
extern unsigned char register_rule_fp2_target[1] __asm__("DAT_004a8f50");
extern int reserved_registers_target __asm__("DAT_004bc47c");
extern int interrupt_saved_registers_target __asm__("DAT_004bc788");
extern unsigned int scratch_registers_target __asm__("DAT_004bc780");
extern unsigned int ccm_internal_stack_adjustment_target __asm__("DAT_004bc78c");
extern int branch_always_code_target __asm__("DAT_004bc814");
extern int condition_never_code_target __asm__("DAT_004bc790");
extern int condition_inverse_1_target __asm__("DAT_004bd464");
extern int condition_inverse_2_target __asm__("DAT_004bd468");
extern int condition_inverse_3_target __asm__("DAT_004bd46c");
extern int condition_inverse_4_target __asm__("DAT_004bd470");
extern int condition_inverse_5_target __asm__("DAT_004bd474");
extern int condition_inverse_6_target __asm__("DAT_004bd478");
extern int condition_inverse_7_target __asm__("DAT_004bd47c");
extern int condition_inverse_8_target __asm__("DAT_004bd480");
extern int condition_inverse_9_target __asm__("DAT_004bd484");
extern int condition_inverse_10_target __asm__("DAT_004bd488");
extern int condition_inverse_11_target __asm__("DAT_004bd48c");
extern int condition_inverse_12_target __asm__("DAT_004bd490");
extern int condition_inverse_13_target __asm__("DAT_004bd494");
extern int condition_inverse_14_target __asm__("DAT_004bd498");
extern int condition_inverse_15_target __asm__("DAT_004bd49c");
extern int condition_inverse_16_target __asm__("DAT_004bd4a0");
extern int condition_inverse_17_target __asm__("DAT_004bd4a4");
extern int condition_inverse_18_target __asm__("DAT_004bd4a8");
extern int condition_inverse_19_target __asm__("DAT_004bd4ac");
extern int condition_inverse_20_target __asm__("DAT_004bd4b0");
extern int condition_inverse_21_target __asm__("DAT_004bd4b4");
extern int condition_inverse_22_target __asm__("DAT_004bd4b8");
extern unsigned char *result_rule_override_target __asm__("PTR_DAT_004a9658");
extern unsigned char register_rule_d0_override_target[1] __asm__("DAT_004a8fe0");
extern char opt_3e_target __asm__("DAT_004be67e");
extern int multiply_method_a_target __asm__("DAT_004a1cbc");
extern int multiply_method_b_target __asm__("DAT_004a1cc0");
extern char target_option_word_3_target __asm__("DAT_004bd3f8");
extern char target_cpu_flags_2_target __asm__("DAT_004bd3fc+2");
extern char opt_25_target __asm__("DAT_004be665");

static const unsigned int condition_inverses_target[22] = {2, 1, 4, 3, 6, 5, 8, 7, 10, 9, 12, 11, 14, 13, 16, 15, 18, 17, 20, 19, 22, 21};
int inv_init_target_description_holds(int value, const InvDriverCall *calls, int count)
{
  static char options[64];
  const int *inverses = &condition_inverse_1_target;
  unsigned char cpu3 = (unsigned char)target_cpu_flags_3_target;
  int k = 0, q, rules_end, optbrl = (cpu3 & 0x10) != 0, optbsl = 0;
  /* the directive texts and the frame offset forms */
  if ( align_directive_text_target != str_align_target || ds_b_directive_target != str_ds_b_target || dc_b_directive_target != str_dc_b_target
       || dc_w_directive_target != str_dc_w_target || dc_l_directive_target != str_dc_l_target || export_directive_target != str_xdef_target
       || option_directive_target != str_option_004ac61c_target || region_directive_target != str_section_target
       || assembler_options_text_target != assembler_options_buffer_target )
    return 0;
  if ( a6_offset_forms_target != a6_form_text_0_target || a6_offset_form_1_target != (unsigned char *)a6_form_text_1_target
       || a6_offset_form_4_target != (char *)a6_form_text_4_target || a6_offset_form_5_target != (int)a6_form_text_5_target
       || a6_offset_form_2_target != (unsigned char *)a6_form_text_2_target || a6_offset_form_3_target != (unsigned char *)a6_form_text_3_target
       || a6_offset_form_6_target != (int)a6_form_text_6_target || a6_offset_form_7_target != (int)a6_form_text_7_target )
    return 0;
  if ( a7_offset_forms_target != (unsigned char *)(opt_6f_target ? a7_form_text_0_target : str_998_004ac6bc_target)
       || a7_offset_form_1_target != (unsigned char *)a7_form_text_1_target || a7_offset_form_4_target != (opt_6f_target ? a7_form_text_4_target : str_998_004ac6d0_target)
       || a7_offset_form_5_target != (int)a7_form_text_5_target || a7_offset_form_2_target != (unsigned char *)a7_form_text_2_target
       || a7_offset_form_3_target != (unsigned char *)a7_form_text_3_target || a7_offset_form_6_target != (int)a7_form_text_6_target
       || a7_offset_form_7_target != (int)a7_form_text_7_target )
    return 0;
  /* the alignments and flags */
  if ( function_alignment_target != 2 || formal_area_bias_target != 4 || frame_link_bytes_target != 4 || auto_load_flags_target )
    return 0;
  if ( (target_option_word_target & 8) && int_type_width_target == 4 )
  {
    if ( stack_alignment_target != 4 || alignment_4ac128_target != 4 || alignment_4ac124_target != 4 )
      return 0;
  }
  else if ( stack_alignment_target != 2 )
    return 0;
  /* the options text, with the function-size warning */
  strcpy(options, str_noaligndc_target);
  if ( ccm_internal_object_unit_target == 2 || ptrf_option_target == 2 )
    strcat(options, str_small_target);
  if ( opt_16_target && ptrf_option_target != 2 )
  {
    if ( optbrl )
      strcat(options, str_optbrl_target);
    else
    {
      if ( count < 2 || calls[0].kind != INV_DRIVER_TARGET_NAME || calls[0].a != (unsigned short)target_magic_target || calls[1].kind != INV_DRIVER_FORMAT12
           || calls[1].a != (unsigned int)str_code_for_a_function_must_fit_i_target || calls[1].b != calls[0].value )
        return 0;
      k = 2;
    }
  }
  /* the table selections */
  if ( k + 2 >= count || calls[k].kind != INV_DRIVER_SELECT_TABLE || calls[k].a != 0x4665ae || calls[k + 1].kind != INV_DRIVER_SELECT_TABLE
       || calls[k + 1].a != 0x480b70 || calls[k + 2].kind != INV_DRIVER_SELECT_TABLE || calls[k + 2].a != 0x481220 )
    return 0;
  k += 3;
  if ( target_cpu_flags_target & 2 )   /* (the float selections: select_fpu_rule_tables, select_fpu_assign_tables) */
  {
    if ( k + 1 >= count || calls[k].kind != INV_DRIVER_SELECT_TABLE || calls[k].a != 0x480cfc || calls[k + 1].kind != INV_DRIVER_SELECT_TABLE
         || calls[k + 1].a != 0x4812b1 || !float_rules_flag_target )
      return 0;
    k += 2;
  }
  if ( !float_rules_flag_target && literal_fold_mode_target != 2 )
    return 0;
  /* the call fragments */
  if ( ptrf_option_target != 2 && (!opt_1a_target || far_call_mode_target != 2) )
  {
    if ( optbrl )
    {
      strcat(options, str_optbsl_target), optbsl = 1;
      if ( branch_size_mode_target != 2 || ccm_fragment_x_target != (int)call_fragment_x_text_target || ccm_fragment_y_target != (int)call_fragment_y_text_target )
        return 0;
    }
    else if ( opt_1a_target ? ccm_fragment_x_target != (int)str_move_l_target || ccm_fragment_y_target != (int)str_g_a0_g_jsr_g_pc_a0_l_target
                            : ccm_fragment_x_target != (int)str_jbsr_target || ccm_fragment_y_target != (int)call_fragment_y_text_target )
      return 0;
  }
  else if ( ccm_fragment_x_target != (int)call_fragment_x_text_target || ccm_fragment_y_target != (int)call_fragment_y_text_target )
    return 0;
  (void)optbsl;
  if ( strcmp(assembler_options_buffer_target, options) )
    return 0;
  if ( far_call_mode_target == 2 )
  {
    if ( ccm_fragment_z_target != (int)size_suffix_w_text_target )
      return 0;
  }
  else
  {
    if ( ccm_fragment_z_target != (int)size_suffix_l_text_target )
      return 0;
    if ( !(target_option_word_2_target & 2) )   /* (the PC-relative rules cut off: disable_pcrel_value_rules, disable_pcrel_indirect_rules) */
    {
      if ( k + 1 >= count || calls[k].kind != INV_DRIVER_SELECT_TABLE || calls[k].a != 0x46658f || calls[k + 1].kind != INV_DRIVER_SELECT_TABLE
           || calls[k + 1].a != 0x466570 )
        return 0;
      k += 2;
    }
  }
  /* the register rules and sets */
  {
    static unsigned char *const rules[17] = {register_rule_d7_target, register_rule_d6_target, register_rule_d5_target, register_rule_d4_target,
                                             register_rule_d3_target, register_rule_d2_target, register_rule_a5_target, register_rule_a4_target,
                                             register_rule_a3_target, register_rule_a2_target, register_rule_a6_target, register_rule_fp7_target,
                                             register_rule_fp6_target, register_rule_fp5_target, register_rule_fp4_target, register_rule_fp3_target,
                                             register_rule_fp2_target};
    rules_end = float_rules_flag_target ? 17 : 11;
    for ( q = 0; q < rules_end; ++q )
      if ( register_rules_target[q] != (int)rules[q] )
        return 0;
    if ( register_rules_target[rules_end] || narrow_8_allowed_target )
      return 0;
  }
  if ( reserved_registers_target != 49152 || interrupt_saved_registers_target != 771 || scratch_registers_target != 197379
       || ccm_internal_stack_adjustment_target != 0x8000 || branch_always_code_target != 11 || condition_never_code_target != 12 )
    return 0;
  for ( q = 0; q < 22; ++q )
    if ( (unsigned int)inverses[q] != condition_inverses_target[q] )
      return 0;
  if ( opt_3e_target && result_rule_override_target != register_rule_d0_override_target )
    return 0;
  /* the multiply methods (method b kept where a branch does not set it) */
  if ( opt_25_target == -1 || opt_25_target == 1 )
  {
    if ( (signed char)cpu3 >= 0 && multiply_method_a_target != 1 )
      return 0;
  }
  else if ( (signed char)cpu3 >= 0 )
  {
    if ( multiply_method_a_target != 5 || multiply_method_b_target != ((target_option_word_3_target & 4) ? 1 : 2) )
      return 0;
  }
  else if ( target_cpu_flags_target & 0x40 ? multiply_method_a_target != 5 || multiply_method_b_target != 2
            : target_cpu_flags_2_target & 4 ? multiply_method_a_target != 2 || multiply_method_b_target != 1
                                            : multiply_method_a_target != 4 || multiply_method_b_target != 2 )
    return 0;
  return count == k + 1 && calls[k].kind == INV_DRIVER_INIT_CLASS_MASKS && (int)calls[k].value == value;
}
