/* Operator precedence, flow analysis and object-use diagnostics. */

/* Zero precedence marks tokens handled outside the binary operator loop. */
static OperatorRule operator_rule_storage[OPERATOR_RULE_COUNT] CCM1Q_DATA_AT(operator_rule_storage) = {
    [TOKEN_LESS]                 = { PREC_RELATIONAL, EXPR_LESS },
    [TOKEN_GREATER]              = { PREC_RELATIONAL, EXPR_GREATER },
    [TOKEN_PLUS]                 = { PREC_ADDITIVE, EXPR_ADD },
    [TOKEN_MINUS]                = { PREC_ADDITIVE, EXPR_SUBTRACT },
    [TOKEN_AMPERSAND]            = { PREC_BITWISE_AND, EXPR_BITWISE_AND },
    [TOKEN_PIPE]                 = { PREC_BITWISE_OR, EXPR_BITWISE_OR },
    [TOKEN_STAR]                 = { PREC_MULTIPLICATIVE, EXPR_MULTIPLY },
    [TOKEN_SLASH]                = { PREC_MULTIPLICATIVE, EXPR_DIVIDE },
    [TOKEN_PERCENT]              = { PREC_MULTIPLICATIVE, EXPR_REMAINDER },
    [TOKEN_CARET]                = { PREC_BITWISE_XOR, EXPR_BITWISE_XOR },
    [TOKEN_ASSIGN]               = { PREC_ASSIGNMENT, EXPR_ASSIGN },
    [TOKEN_LESS_EQUAL]           = { PREC_RELATIONAL, EXPR_LESS_EQUAL },
    [TOKEN_GREATER_EQUAL]        = { PREC_RELATIONAL, EXPR_GREATER_EQUAL },
    [TOKEN_ADD_ASSIGN]           = { PREC_ASSIGNMENT, EXPR_ADD_ASSIGN },
    [TOKEN_SUBTRACT_ASSIGN]      = { PREC_ASSIGNMENT, EXPR_SUBTRACT_ASSIGN },
    [TOKEN_AND_ASSIGN]           = { PREC_ASSIGNMENT, EXPR_AND_ASSIGN },
    [TOKEN_OR_ASSIGN]            = { PREC_ASSIGNMENT, EXPR_OR_ASSIGN },
    [TOKEN_MULTIPLY_ASSIGN]      = { PREC_ASSIGNMENT, EXPR_MULTIPLY_ASSIGN },
    [TOKEN_DIVIDE_ASSIGN]        = { PREC_ASSIGNMENT, EXPR_DIVIDE_ASSIGN },
    [TOKEN_REMAINDER_ASSIGN]     = { PREC_ASSIGNMENT, EXPR_REMAINDER_ASSIGN },
    [TOKEN_XOR_ASSIGN]           = { PREC_ASSIGNMENT, EXPR_XOR_ASSIGN },
    [TOKEN_EQUAL]                = { PREC_EQUALITY, EXPR_EQUAL },
    [TOKEN_NOT_EQUAL]            = { PREC_EQUALITY, EXPR_NOT_EQUAL },
    [TOKEN_SHIFT_LEFT]           = { PREC_SHIFT, EXPR_SHIFT_LEFT },
    [TOKEN_SHIFT_RIGHT]          = { PREC_SHIFT, EXPR_SHIFT_RIGHT },
    [TOKEN_LOGICAL_AND]          = { PREC_LOGICAL_AND, 0 },
    [TOKEN_LOGICAL_OR]           = { PREC_LOGICAL_OR, 0 },
    [TOKEN_COMMA]                = { PREC_COMMA, EXPR_COMMA },
    [TOKEN_SHIFT_LEFT_ASSIGN]    = { PREC_ASSIGNMENT, EXPR_SHIFT_LEFT_ASSIGN },
    [TOKEN_SHIFT_RIGHT_ASSIGN]   = { PREC_ASSIGNMENT, EXPR_SHIFT_RIGHT_ASSIGN },
    [TOKEN_DOT_STAR]             = { PREC_MEMBER_POINTER, 0 },
    [TOKEN_ARROW_STAR]           = { PREC_MEMBER_POINTER, 0 },
};
static char text_this_illegal_outside_nonstatic[52] CCM1Q_DATA_AT(text_this_illegal_outside_nonstatic) = "'this' illegal outside nonstatic member function";
static char text_primary_s[16] CCM1Q_DATA_AT(text_primary_s) = "primary '%s'";
static char text_type_name_invalid_in_expression[32] CCM1Q_DATA_AT(text_type_name_invalid_in_expression) = "type name invalid in expression";
static char text_primary_d[12] CCM1Q_DATA_AT(text_primary_d) = "primary %d";
static char text_invalid_character_value[24] CCM1Q_DATA_AT(text_invalid_character_value) = "invalid character value";
static char text_invalid_expression[20] CCM1Q_DATA_AT(text_invalid_expression) = "invalid expression";
static char text_cannot_take_the_address_of_a_cas[36] CCM1Q_DATA_AT(text_cannot_take_the_address_of_a_cas) = "cannot take the address of a cast";
static char text_sizeof_has_value_zero[24] CCM1Q_DATA_AT(text_sizeof_has_value_zero) = "sizeof has value zero";
static char anonymous_bit_field_alignment_marker[4] CCM1Q_DATA_AT(anonymous_bit_field_alignment_marker) = "\077";
static char anonymous_c_bit_field_alignment_name_storage[8] CCM1Q_DATA_AT(anonymous_c_bit_field_alignment_name_storage) = {0};
static char unreachable_code_warning[32] CCM1Q_DATA_AT(unreachable_code_warning) = "\023" "unreachable code removed%s";
static char text_from_lines_lu_to_lu[24] CCM1Q_DATA_AT(text_from_lines_lu_to_lu) = " from lines %lu to %lu";
static char text_starting_opt_fold[64] CCM1Q_DATA_AT(text_starting_opt_fold) = "==============  starting opt_fold 0x%x, %d ================\n";
static char text_exact_line_unknown[24] CCM1Q_DATA_AT(text_exact_line_unknown) = ", exact line unknown";
static char text_fold_case_0_be_none[24] CCM1Q_DATA_AT(text_fold_case_0_be_none) = "fold: case 0 - be_none";
static char text_changes_d[16] CCM1Q_DATA_AT(text_changes_d) = "changes = %d\n";
static char text_ending_opt_fold[56] CCM1Q_DATA_AT(text_ending_opt_fold) = "===============  ending opt_fold  =================\n";
static char text_bad_block_exit[16] CCM1Q_DATA_AT(text_bad_block_exit) = "bad block exit";
static char text_fold_constants_bad_aop[24] CCM1Q_DATA_AT(text_fold_constants_bad_aop) = "fold_constants, bad AOP";
static char text_folding_constant_0[24] CCM1Q_DATA_AT(text_folding_constant_0) = "Folding constant (0): ";
static char text_into[8] CCM1Q_DATA_AT(text_into) = " into ";
static char fold_constant_operand_trace_end[4] CCM1Q_DATA_AT(fold_constant_operand_trace_end) = "\n";
static char text_folding_constant[20] CCM1Q_DATA_AT(text_folding_constant) = "Folding constant: ";
static char text_into_2[8] CCM1Q_DATA_AT(text_into_2) = " into ";
static char fold_constant_result_trace_end[4] CCM1Q_DATA_AT(fold_constant_result_trace_end) = "\n";
static char text_rejecting_fold_exp_due_to_no_lv_i[52] CCM1Q_DATA_AT(text_rejecting_fold_exp_due_to_no_lv_i) = "Rejecting fold_exp due to no LV information. ian = ";
static char str_fold_use_newline[4] CCM1Q_DATA_AT(str_fold_use_newline) = "\n";
static char text_rejecting_fold_exp_due_to_variab[52] CCM1Q_DATA_AT(text_rejecting_fold_exp_due_to_variab) = "Rejecting fold_exp due to variable not being alive\n";
static char definition_bits_mismatch_text[44] CCM1Q_DATA_AT(definition_bits_mismatch_text) = "\tmismatch at var_index %d:  v1=%d  v2=%d\n";
static char text_fold_exp[12] CCM1Q_DATA_AT(text_fold_exp) = "fold_exp";
static char text_fold_exp_action[20] CCM1Q_DATA_AT(text_fold_exp_action) = "Fold exp: action:";
static char fold_exp_trace_separator[4] CCM1Q_DATA_AT(fold_exp_trace_separator) = ", ";
static char text_into_4[8] CCM1Q_DATA_AT(text_into_4) = " into ";
static char fold_exp_trace_end[4] CCM1Q_DATA_AT(fold_exp_trace_end) = "\n";
static char text_fold_last[12] CCM1Q_DATA_AT(text_fold_last) = "fold_last";
static char text_fold_last_action[20] CCM1Q_DATA_AT(text_fold_last_action) = "Fold last: action:";
static char fold_last_trace_separator[4] CCM1Q_DATA_AT(fold_last_trace_separator) = ", ";
static char text_into_6[8] CCM1Q_DATA_AT(text_into_6) = " into ";
static char fold_last_trace_end[4] CCM1Q_DATA_AT(fold_last_trace_end) = "\n";
static char text_fold_complex_constant_en[28] CCM1Q_DATA_AT(text_fold_complex_constant_en) = "fold complex: constant_en:";
static char fold_complex_input_trace_end[4] CCM1Q_DATA_AT(fold_complex_input_trace_end) = "\n";
static char text_fold_complex_en[20] CCM1Q_DATA_AT(text_fold_complex_en) = "fold complex: en:";
static char text_into_folden[16] CCM1Q_DATA_AT(text_into_folden) = " into folden:";
static char fold_complex_result_trace_end[4] CCM1Q_DATA_AT(fold_complex_result_trace_end) = "\n";
static char text_is_fold_inter[16] CCM1Q_DATA_AT(text_is_fold_inter) = "is_fold_inter\n";
static char text_fold_intermediate_en[24] CCM1Q_DATA_AT(text_fold_intermediate_en) = "fold intermediate: en:";
static char text_into_folden_2[16] CCM1Q_DATA_AT(text_into_folden_2) = " into folden:";
static char fold_intermediate_trace_end[4] CCM1Q_DATA_AT(fold_intermediate_trace_end) = "\n";
static char missing_return_warning[40] CCM1Q_DATA_AT(missing_return_warning) = "\020" "'%s': no final return statement";
static char text_unused_symbol_s_in_function[40] CCM1Q_DATA_AT(text_unused_symbol_s_in_function) = "\tunused symbol '%s' in function '%s'";
static char text_unreachable_symbol_s_in_funct[48] CCM1Q_DATA_AT(text_unreachable_symbol_s_in_funct) = "\tunreachable symbol '%s' in function '%s'";
static char text_goto_label_s_was_not_defined[32] CCM1Q_DATA_AT(text_goto_label_s_was_not_defined) = "goto label '%s' was not defined";
static char text_dofunc_no_barg[20] CCM1Q_DATA_AT(text_dofunc_no_barg) = "dofunc - no barg";
static char text_interrupt_function_s_has_argu[40] CCM1Q_DATA_AT(text_interrupt_function_s_has_argu) = "interrupt function '%s' has arguments";
static char text_interrupt_function_s_has_non[52] CCM1Q_DATA_AT(text_interrupt_function_s_has_non) = "interrupt function '%s' has non-void return type";
static char text_equ[8] CCM1Q_DATA_AT(text_equ) = "\tEQU\t";
static char text_dofunc_no_barg2[20] CCM1Q_DATA_AT(text_dofunc_no_barg2) = "dofunc - no barg2";
static char prototype_exempt_name[8] CCM1Q_DATA_AT(prototype_exempt_name) = "main";
static char text_definition[12] CCM1Q_DATA_AT(text_definition) = "definition";
static char prototype_exempt_name_2[8] CCM1Q_DATA_AT(prototype_exempt_name_2) = "main";
static char text_definition_2[12] CCM1Q_DATA_AT(text_definition_2) = "definition";
static char text_function_definition_not_same_as_d[44] CCM1Q_DATA_AT(text_function_definition_not_same_as_d) = "function definition not same as declaration";
static char text_s_argument_names_required_in_fu[52] CCM1Q_DATA_AT(text_s_argument_names_required_in_fu) = "%s argument names required in function definition";
static char text_dofunc_lsdtlist[20] CCM1Q_DATA_AT(text_dofunc_lsdtlist) = "dofunc - lsdtlist";
static char text_parsing_function_s[24] CCM1Q_DATA_AT(text_parsing_function_s) = "Parsing Function %s()";
static char text_no_return_value_at_closing_brace[36] CCM1Q_DATA_AT(text_no_return_value_at_closing_brace) = "no return value at closing brace";
static char text_s_branch_folding[24] CCM1Q_DATA_AT(text_s_branch_folding) = "\t%s() branch folding";
static char text_function_s[52] CCM1Q_DATA_AT(text_function_s) = "\n\n\n==============  Function %s() ================\n";
static char text_s_finding_objects[24] CCM1Q_DATA_AT(text_s_finding_objects) = "\t%s() finding objects";
static char text_s_local_subexpressions[28] CCM1Q_DATA_AT(text_s_local_subexpressions) = "\t%s() local subexpressions";
static char text_s_lifetime_analysis[28] CCM1Q_DATA_AT(text_s_lifetime_analysis) = "\t%s() lifetime analysis\n";
static char text_s_scrubbing_expressions[28] CCM1Q_DATA_AT(text_s_scrubbing_expressions) = "\t%s() scrubbing expressions";
static char text_s_trying_frame_pointer_elimin[52] CCM1Q_DATA_AT(text_s_trying_frame_pointer_elimin) = "\t%s() trying frame pointer elimination (%d-bit)\n";
static char text_s_frame_pointer_elimination_n[48] CCM1Q_DATA_AT(text_s_frame_pointer_elimination_n) = "\t%s() frame pointer elimination not possible\n";
static char text_s_early_code_forced_a_frame_p[44] CCM1Q_DATA_AT(text_s_early_code_forced_a_frame_p) = "\t%s() early code forced a frame pointer\n";
static char text_s_allocating_resources[28] CCM1Q_DATA_AT(text_s_allocating_resources) = "\t%s() allocating resources";
static char text_s_scrubbing_expressions_ii[32] CCM1Q_DATA_AT(text_s_scrubbing_expressions_ii) = "\t%s() scrubbing expressions II";
static char text_s_scrubbing_expressions_iii[32] CCM1Q_DATA_AT(text_s_scrubbing_expressions_iii) = "\t%s() scrubbing expressions III";
static char text_s_generating_code[24] CCM1Q_DATA_AT(text_s_generating_code) = "\t%s() generating code";
static char text_dofunc_dirty_stack[20] CCM1Q_DATA_AT(text_dofunc_dirty_stack) = "dofunc: dirty stack";
static char text_s_extending_lives[24] CCM1Q_DATA_AT(text_s_extending_lives) = "\t%s() Extending lives";
static char text_s_removing_lives[24] CCM1Q_DATA_AT(text_s_removing_lives) = "\t%s() Removing lives";
static char text_s_shifting_registers[28] CCM1Q_DATA_AT(text_s_shifting_registers) = "\t%s() Shifting registers";
static char text_s_code_peepholer[24] CCM1Q_DATA_AT(text_s_code_peepholer) = "\t%s() Code peepholer";
static char text_using_fp_and_notreg_inconsistent[40] CCM1Q_DATA_AT(text_using_fp_and_notreg_inconsistent) = "using_fp and notreg inconsistent - 1";
static char text_gen_cnvt_local[20] CCM1Q_DATA_AT(text_gen_cnvt_local) = "gen - cnvt/local";
static char text_unknown_action_4[20] CCM1Q_DATA_AT(text_unknown_action_4) = "unknown action - 4";
static char text_gen_svstk_head[16] CCM1Q_DATA_AT(text_gen_svstk_head) = "gen: svstk_head";
static char text_using_fp_and_notreg_inconsistent_2[40] CCM1Q_DATA_AT(text_using_fp_and_notreg_inconsistent_2) = "using_fp and notreg inconsistent - 2";
static char text_gen_unknown_action[20] CCM1Q_DATA_AT(text_gen_unknown_action) = "gen: unknown action";
static char text_gen_bad_exp2[16] CCM1Q_DATA_AT(text_gen_bad_exp2) = "gen: bad exp2";
static char text_c_s_temp_d[28] CCM1Q_DATA_AT(text_c_s_temp_d) = "%c\t\t\t; %s <- (temp %d) = ";
static char text_loading[12] CCM1Q_DATA_AT(text_loading) = " (Loading)\n";
static char text_dead_s[20] CCM1Q_DATA_AT(text_dead_s) = "\t\t\t\t; dead <- %s\n";
static char text_unused_s[20] CCM1Q_DATA_AT(text_unused_s) = "\t\t\t\t; unused <- %s\n";
static char text_c_s_s[20] CCM1Q_DATA_AT(text_c_s_s) = "%c\t\t\t; %s <- %s\n";
static char text_s_s_s_s[24] CCM1Q_DATA_AT(text_s_s_s_s) = "\t\t\t\t; %s-%s%s <- %s\n";
static char text_s_s_s_s_2[20] CCM1Q_DATA_AT(text_s_s_s_s_2) = "\t\t\t\t; %s%s%s <- %s\n";
static char text_gen_bad_baat[16] CCM1Q_DATA_AT(text_gen_bad_baat) = "gen - bad BAAT";
static char text_s_s_s_s_4[20] CCM1Q_DATA_AT(text_s_s_s_s_4) = "\t\t\t\t; %s%s%s <- %s\n";
static char text_c_s_s_2[20] CCM1Q_DATA_AT(text_c_s_s_2) = "%c\t\t\t; %s <- %s\n";
static char text_s_s_s_s_6[20] CCM1Q_DATA_AT(text_s_s_s_s_6) = "\t\t\t\t; %s%s%s <- %s\n";
static char string_alignment_digits[12] CCM1Q_DATA_AT(string_alignment_digits) = "012345678";
static char string_alignment_flush_digits[12] CCM1Q_DATA_AT(string_alignment_flush_digits) = "012345678";
static char text_gen_svstk_head_empty[24] CCM1Q_DATA_AT(text_gen_svstk_head_empty) = "gen: svstk_head empty";
static char text_gen_bad_action[20] CCM1Q_DATA_AT(text_gen_bad_action) = "gen - bad action";
static char text_using_fp_and_notreg_inconsistent_4[40] CCM1Q_DATA_AT(text_using_fp_and_notreg_inconsistent_4) = "using_fp and notreg inconsistent - 3";
static char jump_comment_none[4] CCM1Q_DATA_AT(jump_comment_none) = {0};
static char folded_exit_comment_none[4] CCM1Q_DATA_AT(folded_exit_comment_none) = {0};
static char branch_comment_none[4] CCM1Q_DATA_AT(branch_comment_none) = {0};
static char text_genblk_bad_br_type[24] CCM1Q_DATA_AT(text_genblk_bad_br_type) = "genblk - bad br_type";
static char text_gen_bad_fold_closesym[24] CCM1Q_DATA_AT(text_gen_bad_fold_closesym) = "gen - bad fold_closesym";
static char text_data_return[12] CCM1Q_DATA_AT(text_data_return) = "\t; return";
static char text_genblk_unused_fold_sn[24] CCM1Q_DATA_AT(text_genblk_unused_fold_sn) = "genblk: unused fold_sn";
static char text_gen_stack_not_cleaned[24] CCM1Q_DATA_AT(text_gen_stack_not_cleaned) = "gen: stack not cleaned";
static char text_too_many_blocks[16] CCM1Q_DATA_AT(text_too_many_blocks) = "too many blocks";
static char text_bad_blk_index[16] CCM1Q_DATA_AT(text_bad_blk_index) = "bad blk index";
static char text_get_handle[12] CCM1Q_DATA_AT(text_get_handle) = "get_handle";
static char text_too_many_actions[20] CCM1Q_DATA_AT(text_too_many_actions) = "too many actions";
static char text_get_act_handle[16] CCM1Q_DATA_AT(text_get_act_handle) = "get_act_handle";
static char text_get_obj_handle[16] CCM1Q_DATA_AT(text_get_obj_handle) = "get_obj_handle";
static char text_too_many_variables[20] CCM1Q_DATA_AT(text_too_many_variables) = "too many variables";
static char text_get_var_handle[16] CCM1Q_DATA_AT(text_get_var_handle) = "get_var_handle";
static char text_too_many_definitions_2[24] CCM1Q_DATA_AT(text_too_many_definitions_2) = "too many definitions";
static char text_get_def_handle[16] CCM1Q_DATA_AT(text_get_def_handle) = "get_def_handle";
static char text_too_many_lifetimes[20] CCM1Q_DATA_AT(text_too_many_lifetimes) = "too many lifetimes";
static char text_get_life_handle[16] CCM1Q_DATA_AT(text_get_life_handle) = "get_life_handle";
static char text_missing_source_object_owner[12] CCM1Q_DATA_AT(text_missing_source_object_owner) = "sym_to_objn";
static char text_invalid_static_initializer_2[32] CCM1Q_DATA_AT(text_invalid_static_initializer_2) = "invalid static initializer";
static char text_unknown_lower_dimension_of_array[40] CCM1Q_DATA_AT(text_unknown_lower_dimension_of_array) = "unknown lower dimension of array";
static char text_initstr_bckwrd[16] CCM1Q_DATA_AT(text_initstr_bckwrd) = "initstr bckwrd";
static char text_invalid_type_for_initialization[32] CCM1Q_DATA_AT(text_invalid_type_for_initialization) = "invalid type for initialization";
static char scalar_initializer_label_prefix[4] CCM1Q_DATA_AT(scalar_initializer_label_prefix) = "_";
static char scalar_initializer_offset_sign[4] CCM1Q_DATA_AT(scalar_initializer_offset_sign) = "+";
static char text_cannot_compute_initializer_at_co[44] CCM1Q_DATA_AT(text_cannot_compute_initializer_at_co) = "Cannot compute initializer at compile time";
static char text_initary[8] CCM1Q_DATA_AT(text_initary) = "initary";
static char text_string_too_large_for_array[28] CCM1Q_DATA_AT(text_string_too_large_for_array) = "string too large for array";
static char text_array_initializer_truncated[28] CCM1Q_DATA_AT(text_array_initializer_truncated) = "array initializer truncated";
static char text_missing_around_array_initiali[36] CCM1Q_DATA_AT(text_missing_around_array_initiali) = "missing {} around array initializer";
static char text_too_many_initializers[24] CCM1Q_DATA_AT(text_too_many_initializers) = "too many initializers";
static char text_initstr[8] CCM1Q_DATA_AT(text_initstr) = "initstr";
static char text_field_initializer_must_be_consta[36] CCM1Q_DATA_AT(text_field_initializer_must_be_consta) = "field initializer must be constant";
static char text_unknown_dimension_of_array_in_s[36] CCM1Q_DATA_AT(text_unknown_dimension_of_array_in_s) = "unknown dimension of array in %s";
static char text_initstr_field[16] CCM1Q_DATA_AT(text_initstr_field) = "initstr field";
static char str_member_layout_context[4] CCM1Q_DATA_AT(str_member_layout_context) = {0};
static char anonymous_inline_class_name[4] CCM1Q_DATA_AT(anonymous_inline_class_name) = "\077";
static char text_dofunc_no_barg_2[20] CCM1Q_DATA_AT(text_dofunc_no_barg_2) = "dofunc - no barg";
static char inline_function_linkage_warning_storage[32] CCM1Q_DATA_AT(inline_function_linkage_warning_storage) =
    "\032" "inconsistent linkage for '%s'";
static char text_dofunc_no_barg2_2[20] CCM1Q_DATA_AT(text_dofunc_no_barg2_2) = "dofunc - no barg2";
static char prototype_warning_main_name[8] CCM1Q_DATA_AT(prototype_warning_main_name) = "main";
static char text_definition_4[12] CCM1Q_DATA_AT(text_definition_4) = "definition";
static char missing_prototype_main_name[8] CCM1Q_DATA_AT(missing_prototype_main_name) = "main";
static char text_definition_6[12] CCM1Q_DATA_AT(text_definition_6) = "definition";
static char text_function_definition_not_same_as_d_2[44] CCM1Q_DATA_AT(text_function_definition_not_same_as_d_2) = "function definition not same as declaration";
static char text_function_called_before_defined_a[44] CCM1Q_DATA_AT(text_function_called_before_defined_a) = "function called before defined as inline";
static char text_illegal_reference_to_auto_variab[40] CCM1Q_DATA_AT(text_illegal_reference_to_auto_variab) = "illegal reference to auto variable '%s'";
static char text_no_return_value_at_closing_brace_2[36] CCM1Q_DATA_AT(text_no_return_value_at_closing_brace_2) = "no return value at closing brace";
static char text_cxxinlf[8] CCM1Q_DATA_AT(text_cxxinlf) = "cxxinlf";
static char text_cxxinlf_2[8] CCM1Q_DATA_AT(text_cxxinlf_2) = "cxxinlf";
static char str_inline_used_before_definition[48] CCM1Q_DATA_AT(str_inline_used_before_definition) = "\034" "inline function '%s' used before definition";
static char text_cxxinlargs[12] CCM1Q_DATA_AT(text_cxxinlargs) = "cxxinlargs";
static char text_coding[8] CCM1Q_DATA_AT(text_coding) = "coding";
static char text_load_wantpl_0x_l_x_en[24] CCM1Q_DATA_AT(text_load_wantpl_0x_l_x_en) = "load( wantpl=0x%lX, en=";
static char text_flags_0x_x[16] CCM1Q_DATA_AT(text_flags_0x_x) = ", flags=0x%X )\n";
static char text_load_0x_x[12] CCM1Q_DATA_AT(text_load_0x_x) = "load 0x%X";
static char text_inst_aplist_0x_l_x_en[24] CCM1Q_DATA_AT(text_inst_aplist_0x_l_x_en) = "inst( aplist=0x%lX, en=";
static char text_wantpl_0x_l_x_flags_0x_x[32] CCM1Q_DATA_AT(text_wantpl_0x_l_x_flags_0x_x) = ", wantpl=0x%lX, flags=0x%X )\n";
static char text_inst_0[8] CCM1Q_DATA_AT(text_inst_0) = "inst 0";
static char text_inst_using_plate_0x_l_x_rbusy_0x[40] CCM1Q_DATA_AT(text_inst_using_plate_0x_l_x_rbusy_0x) = "inst: using plate 0x%lX rbusy=0x%lX\n";
static char text_inst_data[12] CCM1Q_DATA_AT(text_inst_data) = "inst data";
static char text_return_from_inst_en_0x[24] CCM1Q_DATA_AT(text_return_from_inst_en_0x) = "return from inst (en=0x";
static char str_paren_colon_newline[4] CCM1Q_DATA_AT(str_paren_colon_newline) = "):\n";
static char text_inst_no_match_and_not_crunched[52] CCM1Q_DATA_AT(text_inst_no_match_and_not_crunched) = "inst: no match and not crunched, crunching late\n";
static char text_inst_notcrunched[20] CCM1Q_DATA_AT(text_inst_notcrunched) = "inst - notcrunched";
static char text_inst_no_match_or_almost_match_f[40] CCM1Q_DATA_AT(text_inst_no_match_or_almost_match_f) = "inst: no match or almost match found\n";
static char text_inst_last_gasp_try_moving_to_me[40] CCM1Q_DATA_AT(text_inst_last_gasp_try_moving_to_me) = "inst: last gasp try moving to memory\n";
static char str_empty_predecessors[4] CCM1Q_DATA_AT(str_empty_predecessors) = {0};
static char text_finding_block_predecessors[32] CCM1Q_DATA_AT(text_finding_block_predecessors) = "\t\tFinding Block Predecessors";
static char str_empty_depth_first[4] CCM1Q_DATA_AT(str_empty_depth_first) = {0};
static char text_finding_depth_first_ordering[32] CCM1Q_DATA_AT(text_finding_depth_first_ordering) = "\t\tFinding Depth-first Ordering";
static char str_empty_live_variables[4] CCM1Q_DATA_AT(str_empty_live_variables) = {0};
static char text_live_variable_analysis_and_dead_c[48] CCM1Q_DATA_AT(text_live_variable_analysis_and_dead_c) = "\t\tLive Variable Analysis and Dead Code Removal";
static char lv_iteration_mark[4] CCM1Q_DATA_AT(lv_iteration_mark) = ":";
static char no_deadcode_mark[4] CCM1Q_DATA_AT(no_deadcode_mark) = ".";
static char deadcode_mark[4] CCM1Q_DATA_AT(deadcode_mark) = ",";
static char percent_s_format[4] CCM1Q_DATA_AT(percent_s_format) = "%s";
static char str_empty_reaching_definitions[4] CCM1Q_DATA_AT(str_empty_reaching_definitions) = {0};
static char text_reaching_definitions_analysis[32] CCM1Q_DATA_AT(text_reaching_definitions_analysis) = "\t\tReaching Definitions Analysis";
static char str_empty_dominators[4] CCM1Q_DATA_AT(str_empty_dominators) = {0};
static char text_finding_dominators[24] CCM1Q_DATA_AT(text_finding_dominators) = "\t\tFinding Dominators";
static char str_empty_loops[4] CCM1Q_DATA_AT(str_empty_loops) = {0};
static char text_finding_loops[16] CCM1Q_DATA_AT(text_finding_loops) = "\t\tFinding Loops";
static char str_empty_loop_invariants[4] CCM1Q_DATA_AT(str_empty_loop_invariants) = {0};
static char text_finding_loop_invariants[28] CCM1Q_DATA_AT(text_finding_loop_invariants) = "\t\tFinding Loop Invariants";
static char str_empty_indexed_actions[4] CCM1Q_DATA_AT(str_empty_indexed_actions) = {0};
static char text_assigning_indexed_action_indexes[36] CCM1Q_DATA_AT(text_assigning_indexed_action_indexes) = "\t\tAssigning indexed action indexes";
static char str_empty_variant_lifetimes[4] CCM1Q_DATA_AT(str_empty_variant_lifetimes) = {0};
static char text_finding_variant_lifetimes[28] CCM1Q_DATA_AT(text_finding_variant_lifetimes) = "\t\tFinding Variant Lifetimes";
static char str_empty_invariant_lifetimes[4] CCM1Q_DATA_AT(str_empty_invariant_lifetimes) = {0};
static char text_finding_invariant_lifetimes[32] CCM1Q_DATA_AT(text_finding_invariant_lifetimes) = "\t\tFinding Invariant Lifetimes";
static char text_find_inv_lives_yyy[24] CCM1Q_DATA_AT(text_find_inv_lives_yyy) = "find_inv_lives - YYY";
static char text_find_inv_lives_yyy_2[24] CCM1Q_DATA_AT(text_find_inv_lives_yyy_2) = "find_inv_lives - YYY";
static char text_add_acts[16] CCM1Q_DATA_AT(text_add_acts) = "add_acts";
static char use_before_definition_warning_storage[40] CCM1Q_DATA_AT(use_before_definition_warning_storage) =
    "\024" "'%s' may be used before initialized";
static char text_find_vars_addflag[20] CCM1Q_DATA_AT(text_find_vars_addflag) = "find_vars - addflag";
static char text_set_objref_life[16] CCM1Q_DATA_AT(text_set_objref_life) = "set_objref_life";
static char text_uninitialized_intermediate_s[32] CCM1Q_DATA_AT(text_uninitialized_intermediate_s) = "uninitialized intermediate %s";
static char text_add_sclife_end[20] CCM1Q_DATA_AT(text_add_sclife_end) = "add_sclife - end";
static char text_add_sclife[12] CCM1Q_DATA_AT(text_add_sclife) = "add_sclife";
static char text_add_sclife_al_ll[20] CCM1Q_DATA_AT(text_add_sclife_al_ll) = "add_sclife - AL_LL";
static char text_ldl_1_lbl[16] CCM1Q_DATA_AT(text_ldl_1_lbl) = "ldl-1 ==> lbl";
static char text_ldl_2_llb[16] CCM1Q_DATA_AT(text_ldl_2_llb) = "ldl-2 ==> llb";
static char text_ldl_3_lll[16] CCM1Q_DATA_AT(text_ldl_3_lll) = "ldl-3 ==> lll";
static char text_ldb_1_lbd[16] CCM1Q_DATA_AT(text_ldb_1_lbd) = "ldb-1 ==> lbd";
static char text_ldb_2_lld[16] CCM1Q_DATA_AT(text_ldb_2_lld) = "ldb-2 ==> lld";
static char text_lde_1_lbd[16] CCM1Q_DATA_AT(text_lde_1_lbd) = "lde-1 ==> lbd";
static char text_lde_2_lld[16] CCM1Q_DATA_AT(text_lde_2_lld) = "lde-2 ==> lld";
static char text_bbl_1_blb[16] CCM1Q_DATA_AT(text_bbl_1_blb) = "bbl-1 ==> blb";
static char text_bbl_2_bll[16] CCM1Q_DATA_AT(text_bbl_2_bll) = "bbl-2 ==> bll";
static char text_bbb_1_bld[16] CCM1Q_DATA_AT(text_bbb_1_bld) = "bbb-1 ==> bld";
static char text_bbe_1_bld[16] CCM1Q_DATA_AT(text_bbe_1_bld) = "bbe-1 ==> bld";
static char text_bdl_1_blb[16] CCM1Q_DATA_AT(text_bdl_1_blb) = "bdl-1 ==> blb";
static char text_bdl_2_bll[16] CCM1Q_DATA_AT(text_bdl_2_bll) = "bdl-2 ==> bll";
static char text_bdb_1_bld[16] CCM1Q_DATA_AT(text_bdb_1_bld) = "bdb-1 ==> bld";
static char text_bde_1_bld[16] CCM1Q_DATA_AT(text_bde_1_bld) = "bde-1 ==> bld";
static char text_dbl_1_dlb[16] CCM1Q_DATA_AT(text_dbl_1_dlb) = "dbl-1 ==> dlb";
static char text_dbl_2_dll[16] CCM1Q_DATA_AT(text_dbl_2_dll) = "dbl-2 ==> dll";
static char text_dbb_1_dld[16] CCM1Q_DATA_AT(text_dbb_1_dld) = "dbb-1 ==> dld";
static char text_dbe_1_dld[16] CCM1Q_DATA_AT(text_dbe_1_dld) = "dbe-1 ==> dld";
static char text_extend_lives[16] CCM1Q_DATA_AT(text_extend_lives) = "extend_lives";
static char text_ld_variants_d_passes_d_cha[40] CCM1Q_DATA_AT(text_ld_variants_d_passes_d_cha) = " (%ld variants, %d passes, %d changes)";
static char text_get_life_info_2[16] CCM1Q_DATA_AT(text_get_life_info_2) = "get_life_info-2";
static char text_get_life_info[16] CCM1Q_DATA_AT(text_get_life_info) = "get_life_info";
static char text_remove_life[12] CCM1Q_DATA_AT(text_remove_life) = "remove_life";
CCM1Q_ZERO_SPAN(4);
static char text_data_20s_4d_s[16] CCM1Q_DATA_AT(text_data_20s_4d_s) = "%20s: %4d: %s\n";
static char text_remove_lives[16] CCM1Q_DATA_AT(text_remove_lives) = "remove_lives";
static char text_is_mem_exit[12] CCM1Q_DATA_AT(text_is_mem_exit) = "is_mem_exit";
static char text_is_mem_exit_2[16] CCM1Q_DATA_AT(text_is_mem_exit_2) = "is_mem_exit-2";
static uint8_t asm_symbol_open CCM1Q_DATA_AT(asm_symbol_open) = 0x7b;
CCM1Q_ZERO_SPAN(3);
static uint8_t asm_symbol_escape CCM1Q_DATA_AT(asm_symbol_escape) = 0x5c;
CCM1Q_ZERO_SPAN(3);
static uint8_t asm_symbol_close CCM1Q_DATA_AT(asm_symbol_close) = 0x7d;
CCM1Q_ZERO_SPAN(3);
static uint8_t name_list_kept CCM1Q_DATA_AT(name_list_kept) = 0;
CCM1Q_ZERO_SPAN(3);
static uint32_t temporaries_count CCM1Q_DATA_AT(temporaries_count) = 0;
static char text_called[8] CCM1Q_DATA_AT(text_called) = "called";
static char text_calling[8] CCM1Q_DATA_AT(text_calling) = "calling";
static char default_asm_symbol_delimiters[4] CCM1Q_DATA_AT(default_asm_symbol_delimiters) = "{}\\";
static char text_doreg[8] CCM1Q_DATA_AT(text_doreg) = "doreg";
static char anonymous_source_label_name_storage[4] CCM1Q_DATA_AT(anonymous_source_label_name_storage) = {0};
static char anonymous_valued_label_name_storage[4] CCM1Q_DATA_AT(anonymous_valued_label_name_storage) = {0};
static char label_alignment_digits[12] CCM1Q_DATA_AT(label_alignment_digits) = "012345678";
static char label_alignment_flush_digits[12] CCM1Q_DATA_AT(label_alignment_flush_digits) = "012345678";
static char block_alignment_digits[12] CCM1Q_DATA_AT(block_alignment_digits) = "012345678";
static char block_alignment_flush_digits[12] CCM1Q_DATA_AT(block_alignment_flush_digits) = "012345678";
static char single_zero_fill_text[4] CCM1Q_DATA_AT(single_zero_fill_text) = "0\n";
static char repeated_zero_fill_suffix[4] CCM1Q_DATA_AT(repeated_zero_fill_suffix) = "]0\n";
static char text_missing_c[16] CCM1Q_DATA_AT(text_missing_c) = "missing '%c'";
static char text_frame_off[12] CCM1Q_DATA_AT(text_frame_off) = "frame_off";
static char text_t_d[8] CCM1Q_DATA_AT(text_t_d) = "_t_%d";
static char text_mkinter[8] CCM1Q_DATA_AT(text_mkinter) = "mkinter";
static char text_loop_invariants[20] CCM1Q_DATA_AT(text_loop_invariants) = "Loop Invariants:\n";
static char loop_resource_limit_warning[48] CCM1Q_DATA_AT(loop_resource_limit_warning) = "\033ran out of loop resources for function '%s'";
static char text_scan_defs[12] CCM1Q_DATA_AT(text_scan_defs) = "scan_defs";
static char text_scan_defs_2[12] CCM1Q_DATA_AT(text_scan_defs_2) = "scan_defs-2";
static char text_is_only_def[12] CCM1Q_DATA_AT(text_is_only_def) = "is_only_def";
static char text_is_only_def_2[16] CCM1Q_DATA_AT(text_is_only_def_2) = "is_only_def-2";
static char text_live_at_exit[16] CCM1Q_DATA_AT(text_live_at_exit) = "live_at_exit";
static char text_lv_repair_block_seq_ld[28] CCM1Q_DATA_AT(text_lv_repair_block_seq_ld) = "LV_repair_block: seq: %ld\n";
static char text_lv_repair_block[16] CCM1Q_DATA_AT(text_lv_repair_block) = "lv_repair_block";
static char text_lv_repair_action_action[28] CCM1Q_DATA_AT(text_lv_repair_action_action) = "LV_repair_action: action: ";
static char lv_repair_action_trace_end[4] CCM1Q_DATA_AT(lv_repair_action_trace_end) = "\n";
static char text_lv_repair_action[20] CCM1Q_DATA_AT(text_lv_repair_action) = "lv_repair_action";
static char text_lv_solve_loop_pre_header_ld[32] CCM1Q_DATA_AT(text_lv_solve_loop_pre_header_ld) = "lv_solve_loop: pre-header: %ld\n";
static char text_pass_d_lv_an[60] CCM1Q_DATA_AT(text_pass_d_lv_an) = "\n\n****************\nPass %d - LV analysis\n****************\n";
static char text_group_ld_of_ld[20] CCM1Q_DATA_AT(text_group_ld_of_ld) = "\nGroup %ld of %ld:\n";
static char text_in_out_def_use[60] CCM1Q_DATA_AT(text_in_out_def_use) = "\t                  IN          OUT         DEF         USE\n";
static char block_liveness_report_columns[64] CCM1Q_DATA_AT(block_liveness_report_columns) = "\t               ========    ========    ========    ========\n";
static char text_block_4u_0x_08_x_0x_08_x_0x_08_x_0[48] CCM1Q_DATA_AT(text_block_4u_0x_08_x_0x_08_x_0x_08_x_0) = "\tBlock %4u:  0x%08X  0x%08X  0x%08X  0x%08X\n";
static char text_action_li[72] CCM1Q_DATA_AT(text_action_li) = "\n\n**********************\nAction Live Variable\n***********************\n";
static char text_group_ld_of_ld_2[20] CCM1Q_DATA_AT(text_group_ld_of_ld_2) = "\nGroup %ld of %ld:\n";
static char text_in_out_def_use_2[64] CCM1Q_DATA_AT(text_in_out_def_use_2) = "\t                   IN          OUT         DEF         USE\n";
static char action_liveness_report_columns[64] CCM1Q_DATA_AT(action_liveness_report_columns) = "\t                ========    ========    ========    ========\n";
static char text_block_4u_0x_08_x_0x_08_x_0x_08_x_0_2[56] CCM1Q_DATA_AT(text_block_4u_0x_08_x_0x_08_x_0x_08_x_0_2) = "    Block %4u:       0x%08X  0x%08X  0x%08X  0x%08X\n";
static char text_action_4u_0x_08_x_0x_08_x_0x_08_x[48] CCM1Q_DATA_AT(text_action_4u_0x_08_x_0x_08_x_0x_08_x) = "\tAction %4u:  0x%08X  0x%08X  0x%08X  0x%08X\n";
static char text_remove_sides[16] CCM1Q_DATA_AT(text_remove_sides) = "remove_sides\n";
static char text_remove_sides_ecalli_agg[28] CCM1Q_DATA_AT(text_remove_sides_ecalli_agg) = "remove_sides: ECALLI agg";
static char text_remove_sides_ecalli_other[28] CCM1Q_DATA_AT(text_remove_sides_ecalli_other) = "remove_sides: ECALLI other";
static char text_remove_sides_unexpected_side[32] CCM1Q_DATA_AT(text_remove_sides_unexpected_side) = "remove_sides unexpected side";
static char text_remove_sides_unknown_op[28] CCM1Q_DATA_AT(text_remove_sides_unknown_op) = "remove_sides - unknown op";
static char text_split_calls_1[16] CCM1Q_DATA_AT(text_split_calls_1) = "split_calls 1";
static char text_split_calls_1_bad_action[28] CCM1Q_DATA_AT(text_split_calls_1_bad_action) = "split_calls(1) - bad action";
static char text_split_calls_1_2[16] CCM1Q_DATA_AT(text_split_calls_1_2) = "split_calls 1";
static char text_split_calls_1_bad_action_2[28] CCM1Q_DATA_AT(text_split_calls_1_bad_action_2) = "split_calls(1) - bad action";
static char text_split_calls[12] CCM1Q_DATA_AT(text_split_calls) = "split_calls";
static char text_split_calls_bad_action[28] CCM1Q_DATA_AT(text_split_calls_bad_action) = "split_calls - bad action";
static char text_opt_recur_no_barg[20] CCM1Q_DATA_AT(text_opt_recur_no_barg) = "opt_recur - no barg";
static char text_uncastenum[16] CCM1Q_DATA_AT(text_uncastenum) = "uncastenum";
static uint8_t cxx_member_function_pointer_address_type[8] CCM1Q_DATA_AT(cxx_member_function_pointer_address_type) = { 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static uint32_t cxx_member_function_pointer_adjusted_type CCM1Q_DATA_AT(cxx_member_function_pointer_adjusted_type) = 0x0000000a;
CCM1Q_ZERO_SPAN(4);
static uint8_t cxx_member_function_pointer_virtual_base_type[8] CCM1Q_DATA_AT(cxx_member_function_pointer_virtual_base_type) = { 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static uint8_t cxx_member_data_pointer_offset_type[8] CCM1Q_DATA_AT(cxx_member_data_pointer_offset_type) = { 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static uint8_t cxx_member_data_pointer_virtual_base_type[8] CCM1Q_DATA_AT(cxx_member_data_pointer_virtual_base_type) = { 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static char text_s_not_a_base_class_of_s[32] CCM1Q_DATA_AT(text_s_not_a_base_class_of_s) = "'%s' not a base class of '%s'";
static char text_no_object_for_member_s[32] CCM1Q_DATA_AT(text_no_object_for_member_s) = "no object for member '%s'";
static char text_sincompatible_type_for_member_p[40] CCM1Q_DATA_AT(text_sincompatible_type_for_member_p) = "%sincompatible type for member pointer";
static char text_member_pointer_must_follow_op[40] CCM1Q_DATA_AT(text_member_pointer_must_follow_op) = "member pointer must follow .* operator";
static char text_member_pointer_must_follow_o[40] CCM1Q_DATA_AT(text_member_pointer_must_follow_o) = "member pointer must follow ->* operator";
static char text_class_object_must_precede_ope[40] CCM1Q_DATA_AT(text_class_object_must_precede_ope) = "class object must precede .* operator";
static char text_class_pointer_must_precede_o[40] CCM1Q_DATA_AT(text_class_pointer_must_precede_o) = "class pointer must precede ->* operator";
static char text_multiple_inheritance[24] CCM1Q_DATA_AT(text_multiple_inheritance) = "multiple inheritance";
static char text_single_inheritance[24] CCM1Q_DATA_AT(text_single_inheritance) = "single inheritance";
static char text_virtual_bases[16] CCM1Q_DATA_AT(text_virtual_bases) = "virtual bases";
static uint8_t cxx_incomplete_member_hint_pending CCM1Q_DATA_AT(cxx_incomplete_member_hint_pending) = 1;
CCM1Q_ZERO_SPAN(3);
static char text_invalid_member_name_expression[32] CCM1Q_DATA_AT(text_invalid_member_name_expression) = "invalid member name expression";
static char text_cxxfbcl[8] CCM1Q_DATA_AT(text_cxxfbcl) = "cxxfbcl";
static char text_cxxmbcl[8] CCM1Q_DATA_AT(text_cxxmbcl) = "cxxmbcl";
static char text_cannot_convert_member_pointer_of[56] CCM1Q_DATA_AT(text_cannot_convert_member_pointer_of) = "cannot convert member pointer of type '%s' to type '%s'";
static char text_sincompatible_function_pointers_2[36] CCM1Q_DATA_AT(text_sincompatible_function_pointers_2) = "%sincompatible function pointers";
static const void * cxx_member_pointer_field_names CCM1Q_DATA_AT(cxx_member_pointer_field_names) = faddr_text;
static const void * member_pointer_offset_names[2] CCM1Q_DATA_AT(member_pointer_offset_names) = { memoff_text, vbpoff_text };
static char text_faddr[8] CCM1Q_DATA_AT(text_faddr) = "faddr";
static char text_memoff[8] CCM1Q_DATA_AT(text_memoff) = "memoff";
static char text_vbpoff[8] CCM1Q_DATA_AT(text_vbpoff) = "vbpoff";
static char virtual_member_pointer_required_in_single_mode_text[60] CCM1Q_DATA_AT(virtual_member_pointer_required_in_single_mode_text) = "specified -Tmptr=single but -Tmptr=virtual needed for '%s'";
static char text_specified_tmptr_single_but_tmp_10[60] CCM1Q_DATA_AT(text_specified_tmptr_single_but_tmp_10) = "specified -Tmptr=single but -Tmptr=multiple needed for '%s'";
static char virtual_member_pointer_required_in_multiple_mode_text[64] CCM1Q_DATA_AT(virtual_member_pointer_required_in_multiple_mode_text) = "specified -Tmptr=multiple but -Tmptr=virtual needed for '%s'";
static char text_pointer_to_member_of_incomplete_c[68] CCM1Q_DATA_AT(text_pointer_to_member_of_incomplete_c) = "Pointer to member of incomplete class '%s' when using -Tmptr=best";
static char text_try_using_tmptr_single_or_tmpt[68] CCM1Q_DATA_AT(text_try_using_tmptr_single_or_tmpt) = "    Try using -Tmptr=single or -Tmptr=multiple or -Tmptr=virtual";
static char text_mptrthis[12] CCM1Q_DATA_AT(text_mptrthis) = "mptrthis";
static char text_mptrcast[12] CCM1Q_DATA_AT(text_mptrcast) = "mptrcast";
static char text_mptrinit[12] CCM1Q_DATA_AT(text_mptrinit) = "mptrinit";
static char text_cast_mptr[12] CCM1Q_DATA_AT(text_cast_mptr) = "_cast_mptr";
static char member_pointer_destination_argument_name_storage[4] CCM1Q_DATA_AT(member_pointer_destination_argument_name_storage) = {0};
static char member_pointer_source_argument_name_storage[4] CCM1Q_DATA_AT(member_pointer_source_argument_name_storage) = {0};
static char member_pointer_adjustment_argument_name_storage[4] CCM1Q_DATA_AT(member_pointer_adjustment_argument_name_storage) = {0};
static char text_member_pointer_conversion_not_im[48] CCM1Q_DATA_AT(text_member_pointer_conversion_not_im) = "member pointer conversion not implemented yet";
static char text_mptrcon_1[12] CCM1Q_DATA_AT(text_mptrcon_1) = "mptrcon - 1";
static char text_mptrcon[8] CCM1Q_DATA_AT(text_mptrcon) = "mptrcon";
static char member_pointer_address_prefix[4] CCM1Q_DATA_AT(member_pointer_address_prefix) = "_";
static char cxx_member_pointer_record_name[4] CCM1Q_DATA_AT(cxx_member_pointer_record_name) = {0};
static char cxx_member_pointer_end_name[4] CCM1Q_DATA_AT(cxx_member_pointer_end_name) = {0};
static uint32_t backend_context_register_mask CCM1Q_DATA_AT(backend_context_register_mask) = 0;
static char text_modes_d[12] CCM1Q_DATA_AT(text_modes_d) = "modes %d";
static char text_move_invariant_bad_def_chunk[32] CCM1Q_DATA_AT(text_move_invariant_bad_def_chunk) = "move_invariant bad def_chunk";
static char text_move_invariant_bad_def[24] CCM1Q_DATA_AT(text_move_invariant_bad_def) = "move_invariant bad def";
static char text_move_invar_temp[16] CCM1Q_DATA_AT(text_move_invar_temp) = "move_invar_temp";
static char text_move_invar_temp_bad_def_chunk[32] CCM1Q_DATA_AT(text_move_invar_temp_bad_def_chunk) = "move_invar_temp bad def_chunk";
static char text_move_invar_temp_bad_vndx[28] CCM1Q_DATA_AT(text_move_invar_temp_bad_vndx) = "move_invar_temp bad vndx";
static char text_move_invar_temp_no_def[28] CCM1Q_DATA_AT(text_move_invar_temp_no_def) = "move_invar_temp - no def";
static uint8_t cxx_void_pointer_type_storage[8] CCM1Q_DATA_AT(cxx_void_pointer_type_storage) = { 0x01, 0x01, 0xfc, 0xff, 0x00, 0x00, 0x00, 0x00 };
static char text_operator_new[16] CCM1Q_DATA_AT(text_operator_new) = "operator new";
static char text_operator_delete[16] CCM1Q_DATA_AT(text_operator_delete) = "operator delete";
static char cxx_operator_new_parameter_name[4] CCM1Q_DATA_AT(cxx_operator_new_parameter_name) = {0};
static char text_const_volatile_illegal_in_new_ty[36] CCM1Q_DATA_AT(text_const_volatile_illegal_in_new_ty) = "const/volatile illegal in new-type";
static char text_const_volatile_illegal_in_new_ty_2[36] CCM1Q_DATA_AT(text_const_volatile_illegal_in_new_ty_2) = "const/volatile illegal in new-type";
static char text_new_initializer_invalid_for_arra[36] CCM1Q_DATA_AT(text_new_initializer_invalid_for_arra) = "new-initializer invalid for array";
static char text_invalid_object_for_allocation[32] CCM1Q_DATA_AT(text_invalid_object_for_allocation) = "invalid object for allocation";
static char text_placement_syntax_invalid_for_cla[44] CCM1Q_DATA_AT(text_placement_syntax_invalid_for_cla) = "placement syntax invalid for class array";
static char text_operand_for_delete_must_be_poi[40] CCM1Q_DATA_AT(text_operand_for_delete_must_be_poi) = "operand for 'delete' must be pointer";
static char text_array_must_be_deleted_using_s[40] CCM1Q_DATA_AT(text_array_must_be_deleted_using_s) = "array must be deleted using [] syntax";
static char text_pointer_to_const_cannot_be_delet[36] CCM1Q_DATA_AT(text_pointer_to_const_cannot_be_delet) = "pointer to const cannot be deleted";
static char text_cxxdelx[8] CCM1Q_DATA_AT(text_cxxdelx) = "cxxdelx";
static char text_newcall[8] CCM1Q_DATA_AT(text_newcall) = "newcall";
static char operator_delete_pointer_argument_name_storage[4] CCM1Q_DATA_AT(operator_delete_pointer_argument_name_storage) = {0};
static char vector_allocation_object_argument_name_storage[4] CCM1Q_DATA_AT(vector_allocation_object_argument_name_storage) = {0};
static char vector_allocation_element_size_name_storage[4] CCM1Q_DATA_AT(vector_allocation_element_size_name_storage) = {0};
static char vector_allocation_extent_name_storage[4] CCM1Q_DATA_AT(vector_allocation_extent_name_storage) = {0};
static char vector_allocation_count_argument_name_storage[4] CCM1Q_DATA_AT(vector_allocation_count_argument_name_storage) = {0};
static char vector_allocation_function_argument_name_storage[4] CCM1Q_DATA_AT(vector_allocation_function_argument_name_storage) = {0};
static char text_vector_delete[16] CCM1Q_DATA_AT(text_vector_delete) = "_vector_delete";
static char text_vector_new[12] CCM1Q_DATA_AT(text_vector_new) = "_vector_new";
static char vector_apply_destination_argument_name_storage[4] CCM1Q_DATA_AT(vector_apply_destination_argument_name_storage) = {0};
static char vector_apply_source_argument_name_storage[4] CCM1Q_DATA_AT(vector_apply_source_argument_name_storage) = {0};
static char vector_apply_element_size_name_storage[4] CCM1Q_DATA_AT(vector_apply_element_size_name_storage) = {0};
static char vector_apply_extent_name_storage[4] CCM1Q_DATA_AT(vector_apply_extent_name_storage) = {0};
static char vector_apply_function_argument_name_storage[4] CCM1Q_DATA_AT(vector_apply_function_argument_name_storage) = {0};
static char text_vector_apply[16] CCM1Q_DATA_AT(text_vector_apply) = "_vector_apply";
static char cxx_descriptor_size_context[4] CCM1Q_DATA_AT(cxx_descriptor_size_context) = {0};
static char vector_allocation_formal_object_name_storage[4] CCM1Q_DATA_AT(vector_allocation_formal_object_name_storage) = {0};
static char vector_allocation_formal_count_name_storage[4] CCM1Q_DATA_AT(vector_allocation_formal_count_name_storage) = {0};
static char vector_apply_formal_destination_name_storage[4] CCM1Q_DATA_AT(vector_apply_formal_destination_name_storage) = {0};
static char vector_apply_formal_source_name_storage[4] CCM1Q_DATA_AT(vector_apply_formal_source_name_storage) = {0};
static char text_free_objdef[12] CCM1Q_DATA_AT(text_free_objdef) = "free_objdef";
static char text_rfind_objects_bad_post_pre[32] CCM1Q_DATA_AT(text_rfind_objects_bad_post_pre) = "rfind_objects - bad post-pre";
static char text_add_object_2[16] CCM1Q_DATA_AT(text_add_object_2) = "add_object_2";
static char text_add_object_3[16] CCM1Q_DATA_AT(text_add_object_3) = "add_object_3";
static char text_bad_asmt_type[16] CCM1Q_DATA_AT(text_bad_asmt_type) = "bad ASMT type";
static char text_find_obj_an[12] CCM1Q_DATA_AT(text_find_obj_an) = "find_obj_an";
static char text_find_obj_an_bad_action[28] CCM1Q_DATA_AT(text_find_obj_an_bad_action) = "find_obj_an - bad action";
static char text_indexed_action_details_ian[32] CCM1Q_DATA_AT(text_indexed_action_details_ian) = "Indexed Action Details: ian=";
static char text_an_2[8] CCM1Q_DATA_AT(text_an_2) = ", an=";
static char indexed_action_header_end[4] CCM1Q_DATA_AT(indexed_action_header_end) = "\n";
static char text_typecode_ld_def_ld_idef_ld[44] CCM1Q_DATA_AT(text_typecode_ld_def_ld_idef_ld) = "\tTypecode=%ld, def=%ld, idef=%ld, use=%ld\n";
static char text_objn_index_ld[16] CCM1Q_DATA_AT(text_objn_index_ld) = "\tObjn index=%ld";
static char text_def_ld_use_ld_use_def_ld[60] CCM1Q_DATA_AT(text_def_ld_use_ld_use_def_ld) = ", def=%ld, use=%ld, use_def=%ld, def_use=%ld, invar_use=%ld";
static char text_def_index[16] CCM1Q_DATA_AT(text_def_index) = ", def_index=";
CCM1Q_ZERO_SPAN(4);
static char definition_index_separator[4] CCM1Q_DATA_AT(definition_index_separator) = ",";
static char text_s_ld[8] CCM1Q_DATA_AT(text_s_ld) = "%s%ld";
static char indexed_action_object_end[4] CCM1Q_DATA_AT(indexed_action_object_end) = "\n";

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(operator_rules, operator_rule_storage, 0)
CCM1Q_DATA_ALIAS(str_this_illegal_outside_nonstatic, text_this_illegal_outside_nonstatic, 0)
CCM1Q_DATA_ALIAS(str_primary, text_primary_s, 0)
CCM1Q_DATA_ALIAS(str_type_name_invalid_in_expression, text_type_name_invalid_in_expression, 0)
CCM1Q_DATA_ALIAS(str_primary_3, text_primary_d, 0)
CCM1Q_DATA_ALIAS(str_invalid_character_value, text_invalid_character_value, 0)
CCM1Q_DATA_ALIAS(str_invalid_expression, text_invalid_expression, 0)
CCM1Q_DATA_ALIAS(str_cannot_take_the_address_of_a_cas, text_cannot_take_the_address_of_a_cas, 0)
CCM1Q_DATA_ALIAS(str_sizeof_has_value_zero, text_sizeof_has_value_zero, 0)
CCM1Q_DATA_ALIAS(anonymous_bit_field_alignment_marker, anonymous_bit_field_alignment_marker, 0)
CCM1Q_DATA_ALIAS(anonymous_c_bit_field_alignment_name, anonymous_c_bit_field_alignment_name_storage, 0)
CCM1Q_DATA_ALIAS(unreachable_code_warning, unreachable_code_warning, 0)
CCM1Q_DATA_ALIAS(unreachable_warning_context, unreachable_code_warning, 28)
CCM1Q_DATA_ALIAS(str_from_lines_to, text_from_lines_lu_to_lu, 0)
CCM1Q_DATA_ALIAS(str_starting_opt_fold, text_starting_opt_fold, 0)
CCM1Q_DATA_ALIAS(str_exact_line_unknown, text_exact_line_unknown, 0)
CCM1Q_DATA_ALIAS(str_fold_case_0_be_none, text_fold_case_0_be_none, 0)
CCM1Q_DATA_ALIAS(str_changes, text_changes_d, 0)
CCM1Q_DATA_ALIAS(str_ending_opt_fold, text_ending_opt_fold, 0)
CCM1Q_DATA_ALIAS(str_bad_block_exit, text_bad_block_exit, 0)
CCM1Q_DATA_ALIAS(str_fold_constants_bad_aop, text_fold_constants_bad_aop, 0)
CCM1Q_DATA_ALIAS(str_folding_constant_0, text_folding_constant_0, 0)
CCM1Q_DATA_ALIAS(str_into, text_into, 0)
CCM1Q_DATA_ALIAS(fold_constant_operand_trace_end, fold_constant_operand_trace_end, 0)
CCM1Q_DATA_ALIAS(str_folding_constant, text_folding_constant, 0)
CCM1Q_DATA_ALIAS(str_into_3, text_into_2, 0)
CCM1Q_DATA_ALIAS(fold_constant_result_trace_end, fold_constant_result_trace_end, 0)
CCM1Q_DATA_ALIAS(str_rejecting_fold_exp_due_to_no_lv_i, text_rejecting_fold_exp_due_to_no_lv_i, 0)
CCM1Q_DATA_ALIAS(str_fold_use_newline, str_fold_use_newline, 0)
CCM1Q_DATA_ALIAS(str_rejecting_fold_exp_due_to_variab, text_rejecting_fold_exp_due_to_variab, 0)
CCM1Q_DATA_ALIAS(definition_bits_mismatch_message, definition_bits_mismatch_text, 0)
CCM1Q_DATA_ALIAS(str_fold_exp, text_fold_exp, 0)
CCM1Q_DATA_ALIAS(str_fold_exp_action, text_fold_exp_action, 0)
CCM1Q_DATA_ALIAS(fold_exp_trace_separator, fold_exp_trace_separator, 0)
CCM1Q_DATA_ALIAS(str_into_5, text_into_4, 0)
CCM1Q_DATA_ALIAS(fold_exp_trace_end, fold_exp_trace_end, 0)
CCM1Q_DATA_ALIAS(str_fold_last, text_fold_last, 0)
CCM1Q_DATA_ALIAS(str_fold_last_action, text_fold_last_action, 0)
CCM1Q_DATA_ALIAS(fold_last_trace_separator, fold_last_trace_separator, 0)
CCM1Q_DATA_ALIAS(str_into_7, text_into_6, 0)
CCM1Q_DATA_ALIAS(fold_last_trace_end, fold_last_trace_end, 0)
CCM1Q_DATA_ALIAS(str_fold_complex_constant_en, text_fold_complex_constant_en, 0)
CCM1Q_DATA_ALIAS(fold_complex_input_trace_end, fold_complex_input_trace_end, 0)
CCM1Q_DATA_ALIAS(str_fold_complex_en, text_fold_complex_en, 0)
CCM1Q_DATA_ALIAS(str_into_folden, text_into_folden, 0)
CCM1Q_DATA_ALIAS(fold_complex_result_trace_end, fold_complex_result_trace_end, 0)
CCM1Q_DATA_ALIAS(str_is_fold_inter, text_is_fold_inter, 0)
CCM1Q_DATA_ALIAS(str_fold_intermediate_en, text_fold_intermediate_en, 0)
CCM1Q_DATA_ALIAS(str_into_folden_3, text_into_folden_2, 0)
CCM1Q_DATA_ALIAS(fold_intermediate_trace_end, fold_intermediate_trace_end, 0)
CCM1Q_DATA_ALIAS(missing_return_warning, missing_return_warning, 0)
CCM1Q_DATA_ALIAS(str_unused_symbol_in_function, text_unused_symbol_s_in_function, 0)
CCM1Q_DATA_ALIAS(str_unreachable_symbol_in_funct, text_unreachable_symbol_s_in_funct, 0)
CCM1Q_DATA_ALIAS(str_goto_label_was_not_defined, text_goto_label_s_was_not_defined, 0)
CCM1Q_DATA_ALIAS(str_dofunc_no_barg, text_dofunc_no_barg, 0)
CCM1Q_DATA_ALIAS(str_interrupt_function_has_argu, text_interrupt_function_s_has_argu, 0)
CCM1Q_DATA_ALIAS(str_interrupt_function_has_non, text_interrupt_function_s_has_non, 0)
CCM1Q_DATA_ALIAS(str_equ, text_equ, 0)
CCM1Q_DATA_ALIAS(str_dofunc_no_barg2, text_dofunc_no_barg2, 0)
CCM1Q_DATA_ALIAS(prototype_exempt_name, prototype_exempt_name, 0)
CCM1Q_DATA_ALIAS(str_definition_2, text_definition, 0)
CCM1Q_DATA_ALIAS(prototype_exempt_name_2, prototype_exempt_name_2, 0)
CCM1Q_DATA_ALIAS(str_definition_4, text_definition_2, 0)
CCM1Q_DATA_ALIAS(str_function_definition_not_same_as_d, text_function_definition_not_same_as_d, 0)
CCM1Q_DATA_ALIAS(str_argument_names_required_in_fu, text_s_argument_names_required_in_fu, 0)
CCM1Q_DATA_ALIAS(str_dofunc_lsdtlist, text_dofunc_lsdtlist, 0)
CCM1Q_DATA_ALIAS(str_parsing_function, text_parsing_function_s, 0)
CCM1Q_DATA_ALIAS(str_no_return_value_at_closing_brace, text_no_return_value_at_closing_brace, 0)
CCM1Q_DATA_ALIAS(str_branch_folding, text_s_branch_folding, 0)
CCM1Q_DATA_ALIAS(str_function, text_function_s, 0)
CCM1Q_DATA_ALIAS(str_finding_objects, text_s_finding_objects, 0)
CCM1Q_DATA_ALIAS(str_local_subexpressions, text_s_local_subexpressions, 0)
CCM1Q_DATA_ALIAS(str_lifetime_analysis, text_s_lifetime_analysis, 0)
CCM1Q_DATA_ALIAS(str_scrubbing_expressions, text_s_scrubbing_expressions, 0)
CCM1Q_DATA_ALIAS(str_trying_frame_pointer_elimin, text_s_trying_frame_pointer_elimin, 0)
CCM1Q_DATA_ALIAS(str_frame_pointer_elimination_n, text_s_frame_pointer_elimination_n, 0)
CCM1Q_DATA_ALIAS(str_early_code_forced_a_frame_p, text_s_early_code_forced_a_frame_p, 0)
CCM1Q_DATA_ALIAS(str_allocating_resources, text_s_allocating_resources, 0)
CCM1Q_DATA_ALIAS(str_scrubbing_expressions_ii, text_s_scrubbing_expressions_ii, 0)
CCM1Q_DATA_ALIAS(str_scrubbing_expressions_iii, text_s_scrubbing_expressions_iii, 0)
CCM1Q_DATA_ALIAS(str_generating_code, text_s_generating_code, 0)
CCM1Q_DATA_ALIAS(str_dofunc_dirty_stack, text_dofunc_dirty_stack, 0)
CCM1Q_DATA_ALIAS(str_extending_lives, text_s_extending_lives, 0)
CCM1Q_DATA_ALIAS(str_removing_lives, text_s_removing_lives, 0)
CCM1Q_DATA_ALIAS(str_shifting_registers, text_s_shifting_registers, 0)
CCM1Q_DATA_ALIAS(str_code_peepholer, text_s_code_peepholer, 0)
CCM1Q_DATA_ALIAS(str_using_fp_and_notreg_inconsistent, text_using_fp_and_notreg_inconsistent, 0)
CCM1Q_DATA_ALIAS(str_gen_cnvt_local, text_gen_cnvt_local, 0)
CCM1Q_DATA_ALIAS(str_unknown_action_4, text_unknown_action_4, 0)
CCM1Q_DATA_ALIAS(str_gen_svstk_head, text_gen_svstk_head, 0)
CCM1Q_DATA_ALIAS(str_using_fp_and_notreg_inconsistent_3, text_using_fp_and_notreg_inconsistent_2, 0)
CCM1Q_DATA_ALIAS(str_gen_unknown_action, text_gen_unknown_action, 0)
CCM1Q_DATA_ALIAS(str_gen_bad_exp2, text_gen_bad_exp2, 0)
CCM1Q_DATA_ALIAS(str_temp, text_c_s_temp_d, 0)
CCM1Q_DATA_ALIAS(str_loading, text_loading, 0)
CCM1Q_DATA_ALIAS(str_dead, text_dead_s, 0)
CCM1Q_DATA_ALIAS(str_unused, text_unused_s, 0)
CCM1Q_DATA_ALIAS(str_empty_8, text_c_s_s, 0)
CCM1Q_DATA_ALIAS(str_empty_10, text_s_s_s_s, 0)
CCM1Q_DATA_ALIAS(str_empty_12, text_s_s_s_s_2, 0)
CCM1Q_DATA_ALIAS(str_gen_bad_baat, text_gen_bad_baat, 0)
CCM1Q_DATA_ALIAS(str_empty_14, text_s_s_s_s_4, 0)
CCM1Q_DATA_ALIAS(str_empty_16, text_c_s_s_2, 0)
CCM1Q_DATA_ALIAS(str_empty_18, text_s_s_s_s_6, 0)
CCM1Q_DATA_ALIAS(string_alignment_digits, string_alignment_digits, 0)
CCM1Q_DATA_ALIAS(string_alignment_flush_digits, string_alignment_flush_digits, 0)
CCM1Q_DATA_ALIAS(str_gen_svstk_head_empty, text_gen_svstk_head_empty, 0)
CCM1Q_DATA_ALIAS(str_gen_bad_action, text_gen_bad_action, 0)
CCM1Q_DATA_ALIAS(str_using_fp_and_notreg_inconsistent_5, text_using_fp_and_notreg_inconsistent_4, 0)
CCM1Q_DATA_ALIAS(jump_comment_none, jump_comment_none, 0)
CCM1Q_DATA_ALIAS(folded_exit_comment_none, folded_exit_comment_none, 0)
CCM1Q_DATA_ALIAS(branch_comment_none, branch_comment_none, 0)
CCM1Q_DATA_ALIAS(str_genblk_bad_br_type, text_genblk_bad_br_type, 0)
CCM1Q_DATA_ALIAS(str_gen_bad_fold_closesym, text_gen_bad_fold_closesym, 0)
CCM1Q_DATA_ALIAS(str_return, text_data_return, 0)
CCM1Q_DATA_ALIAS(str_genblk_unused_fold_sn, text_genblk_unused_fold_sn, 0)
CCM1Q_DATA_ALIAS(str_gen_stack_not_cleaned, text_gen_stack_not_cleaned, 0)
CCM1Q_DATA_ALIAS(str_too_many_blocks, text_too_many_blocks, 0)
CCM1Q_DATA_ALIAS(str_bad_block_index, text_bad_blk_index, 0)
CCM1Q_DATA_ALIAS(str_get_handle, text_get_handle, 0)
CCM1Q_DATA_ALIAS(str_too_many_actions, text_too_many_actions, 0)
CCM1Q_DATA_ALIAS(str_get_act_handle, text_get_act_handle, 0)
CCM1Q_DATA_ALIAS(str_get_object_handle, text_get_obj_handle, 0)
CCM1Q_DATA_ALIAS(str_too_many_variables, text_too_many_variables, 0)
CCM1Q_DATA_ALIAS(str_get_variable_handle, text_get_var_handle, 0)
CCM1Q_DATA_ALIAS(str_too_many_definitions, text_too_many_definitions_2, 0)
CCM1Q_DATA_ALIAS(str_get_def_handle, text_get_def_handle, 0)
CCM1Q_DATA_ALIAS(str_too_many_lifetimes, text_too_many_lifetimes, 0)
CCM1Q_DATA_ALIAS(str_get_lifetime_handle, text_get_life_handle, 0)
CCM1Q_DATA_ALIAS(missing_source_object_owner_text, text_missing_source_object_owner, 0)
CCM1Q_DATA_ALIAS(str_invalid_static_initializer, text_invalid_static_initializer_2, 0)
CCM1Q_DATA_ALIAS(str_unknown_lower_dimension_of_array, text_unknown_lower_dimension_of_array, 0)
CCM1Q_DATA_ALIAS(str_initstr_bckwrd, text_initstr_bckwrd, 0)
CCM1Q_DATA_ALIAS(str_invalid_type_for_initialization, text_invalid_type_for_initialization, 0)
CCM1Q_DATA_ALIAS(scalar_initializer_label_prefix, scalar_initializer_label_prefix, 0)
CCM1Q_DATA_ALIAS(scalar_initializer_offset_sign, scalar_initializer_offset_sign, 0)
CCM1Q_DATA_ALIAS(str_cannot_compute_initializer_at_co, text_cannot_compute_initializer_at_co, 0)
CCM1Q_DATA_ALIAS(str_initary, text_initary, 0)
CCM1Q_DATA_ALIAS(str_string_too_large_for_array, text_string_too_large_for_array, 0)
CCM1Q_DATA_ALIAS(str_array_initializer_truncated, text_array_initializer_truncated, 0)
CCM1Q_DATA_ALIAS(str_missing_around_array_initiali, text_missing_around_array_initiali, 0)
CCM1Q_DATA_ALIAS(str_too_many_initializers, text_too_many_initializers, 0)
CCM1Q_DATA_ALIAS(str_initstr, text_initstr, 0)
CCM1Q_DATA_ALIAS(str_field_initializer_must_be_consta, text_field_initializer_must_be_consta, 0)
CCM1Q_DATA_ALIAS(str_unknown_dimension_of_array_in, text_unknown_dimension_of_array_in_s, 0)
CCM1Q_DATA_ALIAS(str_initstr_field, text_initstr_field, 0)
CCM1Q_DATA_ALIAS(str_member_layout_context, str_member_layout_context, 0)
CCM1Q_DATA_ALIAS(anonymous_inline_class_name, anonymous_inline_class_name, 0)
CCM1Q_DATA_ALIAS(str_dofunc_no_barg_2, text_dofunc_no_barg_2, 0)
CCM1Q_DATA_ALIAS(inline_function_linkage_warning, inline_function_linkage_warning_storage, 0)
CCM1Q_DATA_ALIAS(str_dofunc_no_barg2_2, text_dofunc_no_barg2_2, 0)
CCM1Q_DATA_ALIAS(prototype_warning_main_name, prototype_warning_main_name, 0)
CCM1Q_DATA_ALIAS(str_definition, text_definition_4, 0)
CCM1Q_DATA_ALIAS(missing_prototype_main_name, missing_prototype_main_name, 0)
CCM1Q_DATA_ALIAS(str_definition_6, text_definition_6, 0)
CCM1Q_DATA_ALIAS(str_function_definition_not_same_as_d_2, text_function_definition_not_same_as_d_2, 0)
CCM1Q_DATA_ALIAS(str_function_called_before_defined_a, text_function_called_before_defined_a, 0)
CCM1Q_DATA_ALIAS(str_illegal_reference_to_auto_variab, text_illegal_reference_to_auto_variab, 0)
CCM1Q_DATA_ALIAS(str_no_return_value_at_closing_brace_2, text_no_return_value_at_closing_brace_2, 0)
CCM1Q_DATA_ALIAS(str_cxxinlf, text_cxxinlf, 0)
CCM1Q_DATA_ALIAS(str_cxxinlf_2, text_cxxinlf_2, 0)
CCM1Q_DATA_ALIAS(str_inline_used_before_definition, str_inline_used_before_definition, 0)
CCM1Q_DATA_ALIAS(str_cxxinlargs, text_cxxinlargs, 0)
CCM1Q_DATA_ALIAS(str_coding, text_coding, 0)
CCM1Q_DATA_ALIAS(str_load_wantpl_0x_en, text_load_wantpl_0x_l_x_en, 0)
CCM1Q_DATA_ALIAS(str_flags_0x, text_flags_0x_x, 0)
CCM1Q_DATA_ALIAS(str_load_0x, text_load_0x_x, 0)
CCM1Q_DATA_ALIAS(str_inst_aplist_0x_en, text_inst_aplist_0x_l_x_en, 0)
CCM1Q_DATA_ALIAS(str_wantpl_0x_flags_0x, text_wantpl_0x_l_x_flags_0x_x, 0)
CCM1Q_DATA_ALIAS(str_inst_0, text_inst_0, 0)
CCM1Q_DATA_ALIAS(str_inst_using_plate_0x_rbusy_0x, text_inst_using_plate_0x_l_x_rbusy_0x, 0)
CCM1Q_DATA_ALIAS(str_inst_data, text_inst_data, 0)
CCM1Q_DATA_ALIAS(str_return_from_inst_en_0x, text_return_from_inst_en_0x, 0)
CCM1Q_DATA_ALIAS(str_paren_colon_newline, str_paren_colon_newline, 0)
CCM1Q_DATA_ALIAS(str_inst_no_match_and_not_crunched, text_inst_no_match_and_not_crunched, 0)
CCM1Q_DATA_ALIAS(str_inst_notcrunched, text_inst_notcrunched, 0)
CCM1Q_DATA_ALIAS(str_inst_no_match_or_almost_match_f, text_inst_no_match_or_almost_match_f, 0)
CCM1Q_DATA_ALIAS(str_inst_last_gasp_try_moving_to_me, text_inst_last_gasp_try_moving_to_me, 0)
CCM1Q_DATA_ALIAS(str_empty_predecessors, str_empty_predecessors, 0)
CCM1Q_DATA_ALIAS(str_finding_block_predecessors, text_finding_block_predecessors, 0)
CCM1Q_DATA_ALIAS(str_empty_depth_first, str_empty_depth_first, 0)
CCM1Q_DATA_ALIAS(str_finding_depth_first_ordering, text_finding_depth_first_ordering, 0)
CCM1Q_DATA_ALIAS(str_empty_live_variables, str_empty_live_variables, 0)
CCM1Q_DATA_ALIAS(str_live_variable_analysis_and_dead_c, text_live_variable_analysis_and_dead_c, 0)
CCM1Q_DATA_ALIAS(lv_iteration_mark, lv_iteration_mark, 0)
CCM1Q_DATA_ALIAS(no_deadcode_mark, no_deadcode_mark, 0)
CCM1Q_DATA_ALIAS(deadcode_mark, deadcode_mark, 0)
CCM1Q_DATA_ALIAS(percent_s_format, percent_s_format, 0)
CCM1Q_DATA_ALIAS(str_empty_reaching_definitions, str_empty_reaching_definitions, 0)
CCM1Q_DATA_ALIAS(str_reaching_definitions_analysis, text_reaching_definitions_analysis, 0)
CCM1Q_DATA_ALIAS(str_empty_dominators, str_empty_dominators, 0)
CCM1Q_DATA_ALIAS(str_finding_dominators, text_finding_dominators, 0)
CCM1Q_DATA_ALIAS(str_empty_loops, str_empty_loops, 0)
CCM1Q_DATA_ALIAS(str_finding_loops, text_finding_loops, 0)
CCM1Q_DATA_ALIAS(str_empty_loop_invariants, str_empty_loop_invariants, 0)
CCM1Q_DATA_ALIAS(str_finding_loop_invariants, text_finding_loop_invariants, 0)
CCM1Q_DATA_ALIAS(str_empty_indexed_actions, str_empty_indexed_actions, 0)
CCM1Q_DATA_ALIAS(str_assigning_indexed_action_indexes, text_assigning_indexed_action_indexes, 0)
CCM1Q_DATA_ALIAS(str_empty_variant_lifetimes, str_empty_variant_lifetimes, 0)
CCM1Q_DATA_ALIAS(str_finding_variant_lifetimes, text_finding_variant_lifetimes, 0)
CCM1Q_DATA_ALIAS(str_empty_invariant_lifetimes, str_empty_invariant_lifetimes, 0)
CCM1Q_DATA_ALIAS(str_finding_invariant_lifetimes, text_finding_invariant_lifetimes, 0)
CCM1Q_DATA_ALIAS(str_find_inv_lives_yyy, text_find_inv_lives_yyy, 0)
CCM1Q_DATA_ALIAS(str_find_inv_lives_yyy_3, text_find_inv_lives_yyy_2, 0)
CCM1Q_DATA_ALIAS(str_add_acts, text_add_acts, 0)
CCM1Q_DATA_ALIAS(use_before_definition_warning, use_before_definition_warning_storage, 0)
CCM1Q_DATA_ALIAS(str_find_vars_addflag, text_find_vars_addflag, 0)
CCM1Q_DATA_ALIAS(str_set_objref_life, text_set_objref_life, 0)
CCM1Q_DATA_ALIAS(str_uninitialized_intermediate, text_uninitialized_intermediate_s, 0)
CCM1Q_DATA_ALIAS(str_add_sclife_end, text_add_sclife_end, 0)
CCM1Q_DATA_ALIAS(str_add_sclife, text_add_sclife, 0)
CCM1Q_DATA_ALIAS(str_add_sclife_al_ll, text_add_sclife_al_ll, 0)
CCM1Q_DATA_ALIAS(str_ldl_1_lbl, text_ldl_1_lbl, 0)
CCM1Q_DATA_ALIAS(str_ldl_2_llb, text_ldl_2_llb, 0)
CCM1Q_DATA_ALIAS(str_ldl_3_lll, text_ldl_3_lll, 0)
CCM1Q_DATA_ALIAS(str_ldb_1_lbd, text_ldb_1_lbd, 0)
CCM1Q_DATA_ALIAS(str_ldb_2_lld, text_ldb_2_lld, 0)
CCM1Q_DATA_ALIAS(str_lde_1_lbd, text_lde_1_lbd, 0)
CCM1Q_DATA_ALIAS(str_lde_2_lld, text_lde_2_lld, 0)
CCM1Q_DATA_ALIAS(str_bbl_1_blb, text_bbl_1_blb, 0)
CCM1Q_DATA_ALIAS(str_bbl_2_bll, text_bbl_2_bll, 0)
CCM1Q_DATA_ALIAS(str_bbb_1_bld, text_bbb_1_bld, 0)
CCM1Q_DATA_ALIAS(str_bbe_1_bld, text_bbe_1_bld, 0)
CCM1Q_DATA_ALIAS(str_bdl_1_blb, text_bdl_1_blb, 0)
CCM1Q_DATA_ALIAS(str_bdl_2_bll, text_bdl_2_bll, 0)
CCM1Q_DATA_ALIAS(str_bdb_1_bld, text_bdb_1_bld, 0)
CCM1Q_DATA_ALIAS(str_bde_1_bld, text_bde_1_bld, 0)
CCM1Q_DATA_ALIAS(str_dbl_1_dlb, text_dbl_1_dlb, 0)
CCM1Q_DATA_ALIAS(str_dbl_2_dll, text_dbl_2_dll, 0)
CCM1Q_DATA_ALIAS(str_dbb_1_dld, text_dbb_1_dld, 0)
CCM1Q_DATA_ALIAS(str_dbe_1_dld, text_dbe_1_dld, 0)
CCM1Q_DATA_ALIAS(str_extend_lives, text_extend_lives, 0)
CCM1Q_DATA_ALIAS(str_variants_passes_cha, text_ld_variants_d_passes_d_cha, 0)
CCM1Q_DATA_ALIAS(str_get_life_info_2, text_get_life_info_2, 0)
CCM1Q_DATA_ALIAS(str_get_life_info, text_get_life_info, 0)
CCM1Q_DATA_ALIAS(str_remove_life, text_remove_life, 0)
CCM1Q_DATA_ALIAS(str_remove_lives, text_remove_lives, 0)
CCM1Q_DATA_ALIAS(str_is_mem_exit, text_is_mem_exit, 0)
CCM1Q_DATA_ALIAS(str_is_mem_exit_2, text_is_mem_exit_2, 0)
CCM1Q_DATA_ALIAS(asm_symbol_open, asm_symbol_open, 0)
CCM1Q_DATA_ALIAS(asm_symbol_escape, asm_symbol_escape, 0)
CCM1Q_DATA_ALIAS(asm_symbol_close, asm_symbol_close, 0)
CCM1Q_DATA_ALIAS(name_list_kept, name_list_kept, 0)
CCM1Q_DATA_ALIAS(temporaries_count, temporaries_count, 0)
CCM1Q_DATA_ALIAS(str_called, text_called, 0)
CCM1Q_DATA_ALIAS(str_calling, text_calling, 0)
CCM1Q_DATA_ALIAS(default_asm_symbol_delimiters, default_asm_symbol_delimiters, 0)
CCM1Q_DATA_ALIAS(str_doreg, text_doreg, 0)
CCM1Q_DATA_ALIAS(anonymous_source_label_name, anonymous_source_label_name_storage, 0)
CCM1Q_DATA_ALIAS(anonymous_valued_label_name, anonymous_valued_label_name_storage, 0)
CCM1Q_DATA_ALIAS(label_alignment_digits, label_alignment_digits, 0)
CCM1Q_DATA_ALIAS(label_alignment_flush_digits, label_alignment_flush_digits, 0)
CCM1Q_DATA_ALIAS(block_alignment_digits, block_alignment_digits, 0)
CCM1Q_DATA_ALIAS(block_alignment_flush_digits, block_alignment_flush_digits, 0)
CCM1Q_DATA_ALIAS(single_zero_fill_text, single_zero_fill_text, 0)
CCM1Q_DATA_ALIAS(repeated_zero_fill_suffix, repeated_zero_fill_suffix, 0)
CCM1Q_DATA_ALIAS(str_missing, text_missing_c, 0)
CCM1Q_DATA_ALIAS(str_frame_off, text_frame_off, 0)
CCM1Q_DATA_ALIAS(str_t, text_t_d, 0)
CCM1Q_DATA_ALIAS(str_mkinter, text_mkinter, 0)
CCM1Q_DATA_ALIAS(str_loop_invariants, text_loop_invariants, 0)
CCM1Q_DATA_ALIAS(loop_resource_limit_warning, loop_resource_limit_warning, 0)
CCM1Q_DATA_ALIAS(str_scan_defs, text_scan_defs, 0)
CCM1Q_DATA_ALIAS(str_scan_defs_2, text_scan_defs_2, 0)
CCM1Q_DATA_ALIAS(str_is_only_def, text_is_only_def, 0)
CCM1Q_DATA_ALIAS(str_is_only_def_2, text_is_only_def_2, 0)
CCM1Q_DATA_ALIAS(str_live_at_exit, text_live_at_exit, 0)
CCM1Q_DATA_ALIAS(str_lv_repair_block_seq, text_lv_repair_block_seq_ld, 0)
CCM1Q_DATA_ALIAS(str_lv_repair_block, text_lv_repair_block, 0)
CCM1Q_DATA_ALIAS(str_lv_repair_action_action, text_lv_repair_action_action, 0)
CCM1Q_DATA_ALIAS(lv_repair_action_trace_end, lv_repair_action_trace_end, 0)
CCM1Q_DATA_ALIAS(str_lv_repair_action, text_lv_repair_action, 0)
CCM1Q_DATA_ALIAS(str_lv_solve_loop_pre_header, text_lv_solve_loop_pre_header_ld, 0)
CCM1Q_DATA_ALIAS(str_remove_sides, text_remove_sides, 0)
CCM1Q_DATA_ALIAS(str_remove_sides_ecalli_agg, text_remove_sides_ecalli_agg, 0)
CCM1Q_DATA_ALIAS(str_remove_sides_ecalli_other, text_remove_sides_ecalli_other, 0)
CCM1Q_DATA_ALIAS(str_remove_sides_unexpected_side, text_remove_sides_unexpected_side, 0)
CCM1Q_DATA_ALIAS(str_remove_sides_unknown_op, text_remove_sides_unknown_op, 0)
CCM1Q_DATA_ALIAS(str_split_calls_1, text_split_calls_1, 0)
CCM1Q_DATA_ALIAS(str_split_calls_1_bad_action, text_split_calls_1_bad_action, 0)
CCM1Q_DATA_ALIAS(str_split_calls_1_3, text_split_calls_1_2, 0)
CCM1Q_DATA_ALIAS(str_split_calls_1_bad_action_3, text_split_calls_1_bad_action_2, 0)
CCM1Q_DATA_ALIAS(str_split_calls, text_split_calls, 0)
CCM1Q_DATA_ALIAS(str_split_calls_bad_action, text_split_calls_bad_action, 0)
CCM1Q_DATA_ALIAS(str_opt_recur_no_barg, text_opt_recur_no_barg, 0)
CCM1Q_DATA_ALIAS(str_uncastenum, text_uncastenum, 0)
CCM1Q_DATA_ALIAS(cxx_member_function_pointer_address_type, cxx_member_function_pointer_address_type, 0)
CCM1Q_DATA_ALIAS(cxx_member_function_pointer_adjusted_type, cxx_member_function_pointer_adjusted_type, 0)
CCM1Q_DATA_ALIAS(cxx_member_function_pointer_virtual_base_type, cxx_member_function_pointer_virtual_base_type, 0)
CCM1Q_DATA_ALIAS(cxx_member_data_pointer_offset_type, cxx_member_data_pointer_offset_type, 0)
CCM1Q_DATA_ALIAS(cxx_member_data_pointer_virtual_base_type, cxx_member_data_pointer_virtual_base_type, 0)
CCM1Q_DATA_ALIAS(str_not_a_base_class_of, text_s_not_a_base_class_of_s, 0)
CCM1Q_DATA_ALIAS(str_no_object_for_member, text_no_object_for_member_s, 0)
CCM1Q_DATA_ALIAS(str_incompatible_type_for_member_p, text_sincompatible_type_for_member_p, 0)
CCM1Q_DATA_ALIAS(str_member_pointer_must_follow_op, text_member_pointer_must_follow_op, 0)
CCM1Q_DATA_ALIAS(str_member_pointer_must_follow_o, text_member_pointer_must_follow_o, 0)
CCM1Q_DATA_ALIAS(str_class_object_must_precede_ope, text_class_object_must_precede_ope, 0)
CCM1Q_DATA_ALIAS(str_class_pointer_must_precede_o, text_class_pointer_must_precede_o, 0)
CCM1Q_DATA_ALIAS(str_multiple_inheritance, text_multiple_inheritance, 0)
CCM1Q_DATA_ALIAS(str_single_inheritance, text_single_inheritance, 0)
CCM1Q_DATA_ALIAS(str_virtual_bases, text_virtual_bases, 0)
CCM1Q_DATA_ALIAS(cxx_incomplete_member_hint_pending, cxx_incomplete_member_hint_pending, 0)
CCM1Q_DATA_ALIAS(str_invalid_member_name_expression, text_invalid_member_name_expression, 0)
CCM1Q_DATA_ALIAS(str_cxxfbcl, text_cxxfbcl, 0)
CCM1Q_DATA_ALIAS(str_cxxmbcl, text_cxxmbcl, 0)
CCM1Q_DATA_ALIAS(str_cannot_convert_member_pointer_of, text_cannot_convert_member_pointer_of, 0)
CCM1Q_DATA_ALIAS(str_incompatible_function_pointers_2, text_sincompatible_function_pointers_2, 0)
CCM1Q_DATA_ALIAS(cxx_member_pointer_field_names, cxx_member_pointer_field_names, 0)
CCM1Q_DATA_ALIAS(faddr_text, text_faddr, 0)
CCM1Q_DATA_ALIAS(memoff_text, text_memoff, 0)
CCM1Q_DATA_ALIAS(vbpoff_text, text_vbpoff, 0)
CCM1Q_DATA_ALIAS(virtual_member_pointer_required_in_single_mode, virtual_member_pointer_required_in_single_mode_text, 0)
CCM1Q_DATA_ALIAS(str_specified_tmptr_single_but_tmp_8, text_specified_tmptr_single_but_tmp_10, 0)
CCM1Q_DATA_ALIAS(virtual_member_pointer_required_in_multiple_mode, virtual_member_pointer_required_in_multiple_mode_text, 0)
CCM1Q_DATA_ALIAS(str_pointer_to_member_of_incomplete_c, text_pointer_to_member_of_incomplete_c, 0)
CCM1Q_DATA_ALIAS(str_try_using_tmptr_single_or_tmpt, text_try_using_tmptr_single_or_tmpt, 0)
CCM1Q_DATA_ALIAS(str_mptrthis, text_mptrthis, 0)
CCM1Q_DATA_ALIAS(str_mptrcast, text_mptrcast, 0)
CCM1Q_DATA_ALIAS(str_mptrinit, text_mptrinit, 0)
CCM1Q_DATA_ALIAS(str_cast_mptr, text_cast_mptr, 0)
CCM1Q_DATA_ALIAS(member_pointer_destination_argument_name, member_pointer_destination_argument_name_storage, 0)
CCM1Q_DATA_ALIAS(member_pointer_source_argument_name, member_pointer_source_argument_name_storage, 0)
CCM1Q_DATA_ALIAS(member_pointer_adjustment_argument_name, member_pointer_adjustment_argument_name_storage, 0)
CCM1Q_DATA_ALIAS(str_member_pointer_conversion_not_im, text_member_pointer_conversion_not_im, 0)
CCM1Q_DATA_ALIAS(str_mptrcon_1, text_mptrcon_1, 0)
CCM1Q_DATA_ALIAS(str_mptrcon, text_mptrcon, 0)
CCM1Q_DATA_ALIAS(member_pointer_address_prefix, member_pointer_address_prefix, 0)
CCM1Q_DATA_ALIAS(cxx_member_pointer_record_name, cxx_member_pointer_record_name, 0)
CCM1Q_DATA_ALIAS(cxx_member_pointer_end_name, cxx_member_pointer_end_name, 0)
CCM1Q_DATA_ALIAS(backend_context_register_mask, backend_context_register_mask, 0)
CCM1Q_DATA_ALIAS(str_modes, text_modes_d, 0)
CCM1Q_DATA_ALIAS(str_move_invariant_bad_def_chunk, text_move_invariant_bad_def_chunk, 0)
CCM1Q_DATA_ALIAS(str_move_invariant_bad_def, text_move_invariant_bad_def, 0)
CCM1Q_DATA_ALIAS(str_move_invar_temp, text_move_invar_temp, 0)
CCM1Q_DATA_ALIAS(str_move_invar_temp_bad_def_chunk, text_move_invar_temp_bad_def_chunk, 0)
CCM1Q_DATA_ALIAS(str_move_invar_temp_bad_vndx, text_move_invar_temp_bad_vndx, 0)
CCM1Q_DATA_ALIAS(str_move_invar_temp_no_def, text_move_invar_temp_no_def, 0)
CCM1Q_DATA_ALIAS(cxx_void_pointer_type, cxx_void_pointer_type_storage, 0)
CCM1Q_DATA_ALIAS(str_operator_new_2, text_operator_new, 0)
CCM1Q_DATA_ALIAS(str_operator_delete_2, text_operator_delete, 0)
CCM1Q_DATA_ALIAS(cxx_operator_new_parameter_name, cxx_operator_new_parameter_name, 0)
CCM1Q_DATA_ALIAS(str_const_volatile_illegal_in_new_ty, text_const_volatile_illegal_in_new_ty, 0)
CCM1Q_DATA_ALIAS(str_const_volatile_illegal_in_new_ty_2, text_const_volatile_illegal_in_new_ty_2, 0)
CCM1Q_DATA_ALIAS(str_new_initializer_invalid_for_arra, text_new_initializer_invalid_for_arra, 0)
CCM1Q_DATA_ALIAS(str_invalid_object_for_allocation, text_invalid_object_for_allocation, 0)
CCM1Q_DATA_ALIAS(str_operand_for_delete_must_be_poi, text_operand_for_delete_must_be_poi, 0)
CCM1Q_DATA_ALIAS(str_array_must_be_deleted_using_s, text_array_must_be_deleted_using_s, 0)
CCM1Q_DATA_ALIAS(str_pointer_to_const_cannot_be_delet, text_pointer_to_const_cannot_be_delet, 0)
CCM1Q_DATA_ALIAS(str_cxxdelx, text_cxxdelx, 0)
CCM1Q_DATA_ALIAS(str_newcall, text_newcall, 0)
CCM1Q_DATA_ALIAS(operator_delete_pointer_argument_name, operator_delete_pointer_argument_name_storage, 0)
CCM1Q_DATA_ALIAS(vector_allocation_object_argument_name, vector_allocation_object_argument_name_storage, 0)
CCM1Q_DATA_ALIAS(vector_allocation_element_size_name, vector_allocation_element_size_name_storage, 0)
CCM1Q_DATA_ALIAS(vector_allocation_extent_name, vector_allocation_extent_name_storage, 0)
CCM1Q_DATA_ALIAS(vector_allocation_count_argument_name, vector_allocation_count_argument_name_storage, 0)
CCM1Q_DATA_ALIAS(vector_allocation_function_argument_name, vector_allocation_function_argument_name_storage, 0)
CCM1Q_DATA_ALIAS(str_vector_delete, text_vector_delete, 0)
CCM1Q_DATA_ALIAS(str_vector_new, text_vector_new, 0)
CCM1Q_DATA_ALIAS(vector_apply_destination_argument_name, vector_apply_destination_argument_name_storage, 0)
CCM1Q_DATA_ALIAS(vector_apply_source_argument_name, vector_apply_source_argument_name_storage, 0)
CCM1Q_DATA_ALIAS(vector_apply_element_size_name, vector_apply_element_size_name_storage, 0)
CCM1Q_DATA_ALIAS(vector_apply_extent_name, vector_apply_extent_name_storage, 0)
CCM1Q_DATA_ALIAS(vector_apply_function_argument_name, vector_apply_function_argument_name_storage, 0)
CCM1Q_DATA_ALIAS(str_vector_apply, text_vector_apply, 0)
CCM1Q_DATA_ALIAS(cxx_descriptor_size_context, cxx_descriptor_size_context, 0)
CCM1Q_DATA_ALIAS(vector_allocation_formal_object_name, vector_allocation_formal_object_name_storage, 0)
CCM1Q_DATA_ALIAS(vector_allocation_formal_count_name, vector_allocation_formal_count_name_storage, 0)
CCM1Q_DATA_ALIAS(vector_apply_formal_destination_name, vector_apply_formal_destination_name_storage, 0)
CCM1Q_DATA_ALIAS(vector_apply_formal_source_name, vector_apply_formal_source_name_storage, 0)
CCM1Q_DATA_ALIAS(str_free_objdef, text_free_objdef, 0)
CCM1Q_DATA_ALIAS(str_rfind_objects_bad_post_pre, text_rfind_objects_bad_post_pre, 0)
CCM1Q_DATA_ALIAS(ccm_missing_owner_source, text_add_object_2, 0)
CCM1Q_DATA_ALIAS(ccm_bad_owner_expression, text_add_object_3, 0)
CCM1Q_DATA_ALIAS(str_bad_asmt_type, text_bad_asmt_type, 0)
CCM1Q_DATA_ALIAS(str_find_obj_an, text_find_obj_an, 0)
CCM1Q_DATA_ALIAS(str_find_obj_an_bad_action, text_find_obj_an_bad_action, 0)
