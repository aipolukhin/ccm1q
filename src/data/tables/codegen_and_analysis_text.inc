/* Code generation, layout and optimization diagnostics. */

static char text_optbsl[12] CCM1Q_DATA_AT(text_optbsl) = "\t.OPTBSL\n";
static char text_jbsr[8] CCM1Q_DATA_AT(text_jbsr) = "JBSR\t";
static char text_move_l[12] CCM1Q_DATA_AT(text_move_l) = "MOVE.L\t#";
static char text_g_a0_g_jsr_g_pc_a0_l[28] CCM1Q_DATA_AT(text_g_a0_g_jsr_g_pc_a0_l) = "-$g,A0\n$g\tJSR\t$g(PC,A0.L)";
static char size_suffix_w_text[4] CCM1Q_DATA_AT(size_suffix_w_text) = ".W";
static char size_suffix_l_text[4] CCM1Q_DATA_AT(size_suffix_l_text) = ".L";
static char text_tregname[12] CCM1Q_DATA_AT(text_tregname) = "tregname";
static char text_invalid_void_parameter[24] CCM1Q_DATA_AT(text_invalid_void_parameter) = "invalid void parameter";
static char text_invalid_class_for_parameter[32] CCM1Q_DATA_AT(text_invalid_class_for_parameter) = "invalid class for parameter";
static char text_identifier_s_cannot_have_q[48] CCM1Q_DATA_AT(text_identifier_s_cannot_have_q) = "identifier '%s' cannot have :: qualifier";
static char text_missing_type_on_prototype_parame[36] CCM1Q_DATA_AT(text_missing_type_on_prototype_parame) = "missing type on prototype parameter";
static char str_this[8] CCM1Q_DATA_AT(str_this) = "this";
static char text_missing_parameter_after_comma[32] CCM1Q_DATA_AT(text_missing_parameter_after_comma) = "missing parameter after comma";
static char text_parameter_omitted_s[24] CCM1Q_DATA_AT(text_parameter_omitted_s) = "parameter omitted '%s'";
static char text_ignoring_expression_post_pre_a[40] CCM1Q_DATA_AT(text_ignoring_expression_post_pre_a) = "Ignoring expression(post/pre): action:";
static char absorbed_address_increment_trace_end[4] CCM1Q_DATA_AT(absorbed_address_increment_trace_end) = "\n";
static char text_ignoring_expression_regular_ac[40] CCM1Q_DATA_AT(text_ignoring_expression_regular_ac) = "Ignoring expression(regular): action:";
static char absorbed_regular_increment_trace_end[4] CCM1Q_DATA_AT(absorbed_regular_increment_trace_end) = "\n";
static char text_check_post_pre_begin[24] CCM1Q_DATA_AT(text_check_post_pre_begin) = "check_post_pre: begin\n";
static char text_no_match_en[16] CCM1Q_DATA_AT(text_no_match_en) = "\tno match, en:";
static char address_update_before_trace_end[4] CCM1Q_DATA_AT(address_update_before_trace_end) = "\n";
static char text_match_en[12] CCM1Q_DATA_AT(text_match_en) = "\tmatch, en:";
static char address_update_after_trace_end[4] CCM1Q_DATA_AT(address_update_after_trace_end) = "\n";
static char text_check_post_pre_done[24] CCM1Q_DATA_AT(text_check_post_pre_done) = "check_post_pre: done\n";
static char text_postflag_collapse_action_index[40] CCM1Q_DATA_AT(text_postflag_collapse_action_index) = "Postflag collapse: action index: %ld\n";
static char text_preflag_not_last_action_index[40] CCM1Q_DATA_AT(text_preflag_not_last_action_index) = "Preflag, not last: action index: %ld\n";
static char text_preflag_ba_last_action_index[40] CCM1Q_DATA_AT(text_preflag_ba_last_action_index) = "Preflag, BA_LAST: action index: %ld\n";
static char text_adjust_ppnodes_begin[24] CCM1Q_DATA_AT(text_adjust_ppnodes_begin) = "adjust_ppnodes - begin\n";
static char text_adjusting_old[16] CCM1Q_DATA_AT(text_adjusting_old) = "\tadjusting old:";
static char text_to_new[12] CCM1Q_DATA_AT(text_to_new) = " to new:";
static char adjust_ppnodes_trace_end[4] CCM1Q_DATA_AT(adjust_ppnodes_trace_end) = "\n";
static char text_adjust_ppnodes_done[24] CCM1Q_DATA_AT(text_adjust_ppnodes_done) = "adjust_ppnodes - done\n";
static char text_sub_pred[12] CCM1Q_DATA_AT(text_sub_pred) = "sub_pred";
static char text_sub_pred_not_found[24] CCM1Q_DATA_AT(text_sub_pred_not_found) = "sub_pred - not found";
static char text_rpl_pred[12] CCM1Q_DATA_AT(text_rpl_pred) = "rpl_pred";
static char text_rpl_pred_not_found[24] CCM1Q_DATA_AT(text_rpl_pred_not_found) = "rpl_pred - not found";
static char text_not_adding_preheader_to_very_fir[44] CCM1Q_DATA_AT(text_not_adding_preheader_to_very_fir) = "Not adding preheader to very first block";
static char text_add_preheader_1[16] CCM1Q_DATA_AT(text_add_preheader_1) = "add_preheader-1";
static char text_add_preheader_2[16] CCM1Q_DATA_AT(text_add_preheader_2) = "add_preheader-2";
static char text_add_preheader[16] CCM1Q_DATA_AT(text_add_preheader) = "add_preheader";
static char text_rpl_succ[12] CCM1Q_DATA_AT(text_rpl_succ) = "rpl_succ";
static char text_rpl_succ2[12] CCM1Q_DATA_AT(text_rpl_succ2) = "rpl_succ2";
static char text_rpl_succ3[12] CCM1Q_DATA_AT(text_rpl_succ3) = "rpl_succ3";
static char text_rpl_succ4[16] CCM1Q_DATA_AT(text_rpl_succ4) = "rpl_succ4";
static char decimal_eight_text[2] CCM1Q_DATA_AT(decimal_eight_text) = "8";
static uint8_t scanner_stream_prefix[110] CCM1Q_DATA_AT(scanner_stream_prefix) = { [0] = 1, [14] = 32, [54] = 65 };
static uint32_t newline_seen CCM1Q_DATA_AT(newline_seen) = 1;
static uint32_t token_pushed_back CCM1Q_DATA_AT(token_pushed_back) = 0;
static uint32_t previous_token_line CCM1Q_DATA_AT(previous_token_line) = 0;
static uint32_t current_token_line CCM1Q_DATA_AT(current_token_line) = 0;
static char text_ptokpush[12] CCM1Q_DATA_AT(text_ptokpush) = "ptokpush";
static char text_empty_character_literal[24] CCM1Q_DATA_AT(text_empty_character_literal) = "empty character literal";
static char text_empty_character_literal_2[24] CCM1Q_DATA_AT(text_empty_character_literal_2) = "empty character literal";
static char text_rd_repair_block_seq_ld[28] CCM1Q_DATA_AT(text_rd_repair_block_seq_ld) = "RD_repair_block: seq: %ld\n";
static char text_rd_repair_block[16] CCM1Q_DATA_AT(text_rd_repair_block) = "rd_repair_block";
static char text_pass_d_rd_an[60] CCM1Q_DATA_AT(text_pass_d_rd_an) = "\n\n****************\nPass %d - RD analysis\n****************\n";
static char text_group_ld_of_ld_4[20] CCM1Q_DATA_AT(text_group_ld_of_ld_4) = "\nGroup %ld of %ld:\n";
static char text_in_out_gen_kill[64] CCM1Q_DATA_AT(text_in_out_gen_kill) = "\t                  IN          OUT         GEN         KILL\n";
static char block_reaching_definitions_report_columns[64] CCM1Q_DATA_AT(block_reaching_definitions_report_columns) = "\t               ========    ========    ========    ========\n";
static char text_block_4u_0x_08_x_0x_08_x_0x_08_x_0_4[48] CCM1Q_DATA_AT(text_block_4u_0x_08_x_0x_08_x_0x_08_x_0_4) = "\tBlock %4u:  0x%08X  0x%08X  0x%08X  0x%08X\n";
static char text_action_re[80] CCM1Q_DATA_AT(text_action_re) = "\n\n**********************\nAction Reaching Definitions\n***********************\n";
static char text_group_ld_of_ld_6[20] CCM1Q_DATA_AT(text_group_ld_of_ld_6) = "\nGroup %ld of %ld:\n";
static char text_in_out_gen_kill_2[64] CCM1Q_DATA_AT(text_in_out_gen_kill_2) = "\t                   IN          OUT         GEN         KILL\n";
static char action_reaching_definitions_report_columns[64] CCM1Q_DATA_AT(action_reaching_definitions_report_columns) = "\t                ========    ========    ========    ========\n";
static char text_block_4u_0x_08_x_0x_08_x_0x_08_x_0_6[56] CCM1Q_DATA_AT(text_block_4u_0x_08_x_0x_08_x_0x_08_x_0_6) = "    Block %4u:       0x%08X  0x%08X  0x%08X  0x%08X\n";
static char text_action_4u_0x_08_x_0x_08_x_0x_08_x_2[52] CCM1Q_DATA_AT(text_action_4u_0x_08_x_0x_08_x_0x_08_x_2) = "\tAction %4u:  0x%08X  0x%08X  0x%08X  0x%08X\n";
static char text_repsub_0_d[16] CCM1Q_DATA_AT(text_repsub_0_d) = "repsub $0 %d";
static char text_misuse_of_internal_symbol_s[32] CCM1Q_DATA_AT(text_misuse_of_internal_symbol_s) = "misuse of internal symbol '%s'";
static char text_replace[8] CCM1Q_DATA_AT(text_replace) = "replace";
static char text_repsub_null_0x_l_x[20] CCM1Q_DATA_AT(text_repsub_null_0x_l_x) = "repsub null 0x%lX";
static char text_repsub_econ[12] CCM1Q_DATA_AT(text_repsub_econ) = "repsub econ";
static char text_repsub_econ_2[12] CCM1Q_DATA_AT(text_repsub_econ_2) = "repsub econ";
static char text_data_998_6[8] CCM1Q_DATA_AT(text_data_998_6) = "-_998";
static char text_repsub_flt[12] CCM1Q_DATA_AT(text_repsub_flt) = "repsub flt";
static char text_repsub_tmp_s[16] CCM1Q_DATA_AT(text_repsub_tmp_s) = "repsub tmp: %s";
static char text_repsub_tick_s[16] CCM1Q_DATA_AT(text_repsub_tick_s) = "repsub tick: %s";
static char text_repsub_s[16] CCM1Q_DATA_AT(text_repsub_s) = "repsub %: %s";
static char text_replace_jn[12] CCM1Q_DATA_AT(text_replace_jn) = "replace $Jn";
static char text_stk_s_2[12] CCM1Q_DATA_AT(text_stk_s_2) = "\n\t.STK\t-%s";
static char text_replace_no_iname[20] CCM1Q_DATA_AT(text_replace_no_iname) = "replace - no iname";
static char text_replace_no_barg[20] CCM1Q_DATA_AT(text_replace_no_barg) = "replace - no barg";
static char text_replace_bad_k[20] CCM1Q_DATA_AT(text_replace_bad_k) = "replace - bad $K";
static char text_replace_dup_iname[20] CCM1Q_DATA_AT(text_replace_dup_iname) = "replace - dup iname";
static char text_repsub_s_2[16] CCM1Q_DATA_AT(text_repsub_s_2) = "repsub $: %s";
static char text_repsub_overflow_s[20] CCM1Q_DATA_AT(text_repsub_overflow_s) = "repsub overflow: %s";
static char text_zapreg_zap_bad_partition[28] CCM1Q_DATA_AT(text_zapreg_zap_bad_partition) = "zapreg, zap, bad partition";
static char text_zapreg_bad_zap_s[20] CCM1Q_DATA_AT(text_zapreg_bad_zap_s) = "zapreg, bad zap:%s";
static char text_per_adjust_1[16] CCM1Q_DATA_AT(text_per_adjust_1) = "per_adjust 1";
static char text_per_adjust_2[16] CCM1Q_DATA_AT(text_per_adjust_2) = "per_adjust 2";
static char text_per_adjust_2_2[16] CCM1Q_DATA_AT(text_per_adjust_2_2) = "per_adjust 2";
static char text_rputs_s[12] CCM1Q_DATA_AT(text_rputs_s) = "rputs: %s\n";
static char text_find_scopes_6[16] CCM1Q_DATA_AT(text_find_scopes_6) = "find_scopes - 6";
static char text_find_scopes_unknown_action[32] CCM1Q_DATA_AT(text_find_scopes_unknown_action) = "find_scopes - unknown action";
static SdsInstructionRule *push_operand_choices[] CCM1Q_DATA_AT(push_operand_choices) = {
    &a0_operand_rule,
    &a1_operand_rule,
    &a2_operand_rule,
    &a3_operand_rule,
    &a4_operand_rule,
    &a5_operand_rule,
    &a6_operand_rule,
    0
};
static char rule_size_sets[RULE_SIZE_SET_ANY - 1][4] CCM1Q_DATA_AT(rule_size_sets) = {
    [RULE_SIZE_SET_BYTE - 1] = { OPERAND_SIZE_BYTE },
    [RULE_SIZE_SET_BYTE_ALIGNED_WORD - 1] = { OPERAND_SIZE_BYTE_ALIGNED_WORD },
    [RULE_SIZE_SET_THREE_BYTES - 1] = { OPERAND_SIZE_THREE_BYTES },
    [RULE_SIZE_SET_BYTE_ALIGNED_LONG - 1] = { OPERAND_SIZE_BYTE_ALIGNED_LONG },
    [RULE_SIZE_SET_BYTE_ALIGNED_BLOCK - 1] = { OPERAND_SIZE_BYTE_ALIGNED_BLOCK },
    [RULE_SIZE_SET_LARGE_BYTE_ALIGNED_BLOCK - 1] = { OPERAND_SIZE_LARGE_BYTE_ALIGNED_BLOCK },
    [RULE_SIZE_SET_WORD - 1] = { OPERAND_SIZE_WORD },
    [RULE_SIZE_SET_LONG - 1] = { OPERAND_SIZE_LONG },
    [RULE_SIZE_SET_THREE_WORDS - 1] = { OPERAND_SIZE_THREE_WORDS },
    [RULE_SIZE_SET_TWO_LONGS - 1] = { OPERAND_SIZE_TWO_LONGS },
    [RULE_SIZE_SET_FIVE_WORDS - 1] = { OPERAND_SIZE_FIVE_WORDS },
    [RULE_SIZE_SET_THREE_LONGS - 1] = { OPERAND_SIZE_THREE_LONGS },
    [RULE_SIZE_SET_WORD_ALIGNED_BLOCK - 1] = { OPERAND_SIZE_WORD_ALIGNED_BLOCK },
    [RULE_SIZE_SET_LARGE_WORD_ALIGNED_BLOCK - 1] = { OPERAND_SIZE_LARGE_WORD_ALIGNED_BLOCK },
    [RULE_SIZE_SET_LONG_ALIGNED_BLOCK - 1] = { OPERAND_SIZE_LONG_ALIGNED_BLOCK, OPERAND_SIZE_FOUR_LONGS },
    [RULE_SIZE_SET_LARGE_LONG_ALIGNED_BLOCK - 1] = { OPERAND_SIZE_LARGE_LONG_ALIGNED_BLOCK },
};
static char all_rule_sizes[24] CCM1Q_DATA_AT(all_rule_sizes) = {
    OPERAND_SIZE_BYTE, OPERAND_SIZE_BYTE_ALIGNED_WORD, OPERAND_SIZE_THREE_BYTES,
    OPERAND_SIZE_BYTE_ALIGNED_LONG, OPERAND_SIZE_BYTE_ALIGNED_BLOCK, OPERAND_SIZE_LARGE_BYTE_ALIGNED_BLOCK,
    OPERAND_SIZE_WORD, OPERAND_SIZE_LONG, OPERAND_SIZE_THREE_WORDS,
    OPERAND_SIZE_TWO_LONGS, OPERAND_SIZE_FIVE_WORDS, OPERAND_SIZE_THREE_LONGS,
    OPERAND_SIZE_FOUR_LONGS, OPERAND_SIZE_WORD_ALIGNED_BLOCK, OPERAND_SIZE_LARGE_WORD_ALIGNED_BLOCK,
    OPERAND_SIZE_LONG_ALIGNED_BLOCK, OPERAND_SIZE_LARGE_LONG_ALIGNED_BLOCK,
};
static const char *rule_size_lookup[RULE_SIZE_SET_COUNT] CCM1Q_DATA_AT(rule_size_lookup) = {
    size_set_unspecified, size_set_byte, size_set_byte_aligned_word,
    size_set_three_bytes, size_set_byte_aligned_long, size_set_byte_aligned_block,
    size_set_large_byte_aligned_block, size_set_word, size_set_long,
    size_set_three_words, size_set_two_longs, size_set_five_words,
    size_set_three_longs, size_set_word_aligned_block, size_set_large_word_aligned_block,
    size_set_long_aligned_block, size_set_large_long_aligned_block, size_set_any,
};
static char unspecified_rule_size_set[4] CCM1Q_DATA_AT(unspecified_rule_size_set) = {0};
static char text_cmpcc_d[12] CCM1Q_DATA_AT(text_cmpcc_d) = "cmpcc %d";
static char text_chkcon_d[12] CCM1Q_DATA_AT(text_chkcon_d) = "chkcon %d";
static char text_chkfcon_d[12] CCM1Q_DATA_AT(text_chkfcon_d) = "chkfcon %d";
static char temporary_selector_error_text[12] CCM1Q_DATA_AT(temporary_selector_error_text) = "tmpneeds %d";
static char integer_constant_format[4] CCM1Q_DATA_AT(integer_constant_format) = "%ld";
static char text_flt_08_08l_x_08_08l_x[24] CCM1Q_DATA_AT(text_flt_08_08l_x_08_08l_x) = "flt:%08.08lX%08.08lX";
static char expression_open_parenthesis[4] CCM1Q_DATA_AT(expression_open_parenthesis) = "( ";
static char binary_operator_format[8] CCM1Q_DATA_AT(binary_operator_format) = " %s ";
static char expression_close_parenthesis[4] CCM1Q_DATA_AT(expression_close_parenthesis) = " )";
static char conditional_open_parenthesis[4] CCM1Q_DATA_AT(conditional_open_parenthesis) = "( ";
static char conditional_then_separator[8] CCM1Q_DATA_AT(conditional_then_separator) = " ) \077 (";
static char conditional_else_separator[8] CCM1Q_DATA_AT(conditional_else_separator) = " ) : (";
static char conditional_close_parenthesis[4] CCM1Q_DATA_AT(conditional_close_parenthesis) = " )";
static char unary_operator_format[4] CCM1Q_DATA_AT(unary_operator_format) = "%s(";
static char text_enone[8] CCM1Q_DATA_AT(text_enone) = "ENONE";
static char stack_value_text[8] CCM1Q_DATA_AT(stack_value_text) = "ESTK";
static char text_econd[8] CCM1Q_DATA_AT(text_econd) = "ECOND:";
static char text_ereg_unchosen[16] CCM1Q_DATA_AT(text_ereg_unchosen) = "EREG:unchosen";
static char expression_variable_format[8] CCM1Q_DATA_AT(expression_variable_format) = "& %s";
static char pc_relative_operand_prefix[8] CCM1Q_DATA_AT(pc_relative_operand_prefix) = "(pc)";
static char symbol_addend_format[4] CCM1Q_DATA_AT(symbol_addend_format) = "%ld";
static char text_data_0x_02_2x_2[12] CCM1Q_DATA_AT(text_data_0x_02_2x_2) = "0x%02.2x";
static char assign_operator_text[4] CCM1Q_DATA_AT(assign_operator_text) = "=";
static char add_assign_operator_text[4] CCM1Q_DATA_AT(add_assign_operator_text) = "+=";
static char subtract_assign_operator_text[4] CCM1Q_DATA_AT(subtract_assign_operator_text) = "-=";
static char multiply_assign_operator_text[4] CCM1Q_DATA_AT(multiply_assign_operator_text) = "*=";
static char divide_assign_operator_text[4] CCM1Q_DATA_AT(divide_assign_operator_text) = "/=";
static char remainder_assign_operator_text[4] CCM1Q_DATA_AT(remainder_assign_operator_text) = "%=";
static char shift_right_assign_operator_text[4] CCM1Q_DATA_AT(shift_right_assign_operator_text) = ">>=";
static char shift_left_assign_operator_text[4] CCM1Q_DATA_AT(shift_left_assign_operator_text) = "<<=";
static char and_assign_operator_text[4] CCM1Q_DATA_AT(and_assign_operator_text) = "&=";
static char xor_assign_operator_text[4] CCM1Q_DATA_AT(xor_assign_operator_text) = "^=";
static char or_assign_operator_text[4] CCM1Q_DATA_AT(or_assign_operator_text) = "|=";
static char bitwise_or_operator_text[4] CCM1Q_DATA_AT(bitwise_or_operator_text) = "|";
static char bitwise_xor_operator_text[4] CCM1Q_DATA_AT(bitwise_xor_operator_text) = "^";
static char bitwise_and_operator_text[4] CCM1Q_DATA_AT(bitwise_and_operator_text) = "&";
static char equal_operator_text[4] CCM1Q_DATA_AT(equal_operator_text) = "==";
static char not_equal_operator_text[4] CCM1Q_DATA_AT(not_equal_operator_text) = "!=";
static char less_operator_text[4] CCM1Q_DATA_AT(less_operator_text) = "<";
static char greater_operator_text[4] CCM1Q_DATA_AT(greater_operator_text) = ">";
static char less_equal_operator_text[4] CCM1Q_DATA_AT(less_equal_operator_text) = "<=";
static char greater_equal_operator_text[4] CCM1Q_DATA_AT(greater_equal_operator_text) = ">=";
static char shift_left_operator_text[4] CCM1Q_DATA_AT(shift_left_operator_text) = "<<";
static char shift_right_operator_text[4] CCM1Q_DATA_AT(shift_right_operator_text) = ">>";
static char add_operator_text[4] CCM1Q_DATA_AT(add_operator_text) = "+";
static char subtract_operator_text[4] CCM1Q_DATA_AT(subtract_operator_text) = "-";
static char multiply_operator_text[4] CCM1Q_DATA_AT(multiply_operator_text) = "*";
static char divide_operator_text[4] CCM1Q_DATA_AT(divide_operator_text) = "/";
static char remainder_operator_text[4] CCM1Q_DATA_AT(remainder_operator_text) = "%";
static char indirection_operator_text[4] CCM1Q_DATA_AT(indirection_operator_text) = "*";
static char address_of_operator_text[4] CCM1Q_DATA_AT(address_of_operator_text) = "&";
static char negate_operator_text[4] CCM1Q_DATA_AT(negate_operator_text) = "-";
static char negate_in_place_operator_text[4] CCM1Q_DATA_AT(negate_in_place_operator_text) = "-=";
static char logical_not_operator_text[4] CCM1Q_DATA_AT(logical_not_operator_text) = "!";
static char boolean_conversion_operator_text[4] CCM1Q_DATA_AT(boolean_conversion_operator_text) = "!!";
static char complement_operator_text[4] CCM1Q_DATA_AT(complement_operator_text) = "~";
static char complement_in_place_operator_text[4] CCM1Q_DATA_AT(complement_in_place_operator_text) = "~=";
static char text_ecast[8] CCM1Q_DATA_AT(text_ecast) = "ECAST";
static char text_ecasteq[8] CCM1Q_DATA_AT(text_ecasteq) = "ECASTEQ";
static char text_data_0x00[12] CCM1Q_DATA_AT(text_data_0x00) = ";   0x00\n";
static char expression_type_comment_prefix[8] CCM1Q_DATA_AT(expression_type_comment_prefix) = ";   ";
static char text_side_expression[20] CCM1Q_DATA_AT(text_side_expression) = "side expression\n";
static char expression_type_comment_separator[4] CCM1Q_DATA_AT(expression_type_comment_separator) = " ";
static char side_expression_label[8] CCM1Q_DATA_AT(side_expression_label) = "side";
static char text_data_15s_s_s[16] CCM1Q_DATA_AT(text_data_15s_s_s) = "  %-15s%*s%s";
static char conditional_type_dump_then[4] CCM1Q_DATA_AT(conditional_type_dump_then) = "\077";
static char conditional_type_dump_else[4] CCM1Q_DATA_AT(conditional_type_dump_else) = ":";
static char type_dump_comment_prefix[8] CCM1Q_DATA_AT(type_dump_comment_prefix) = ";   ";
static char type_dump_open_parenthesis[4] CCM1Q_DATA_AT(type_dump_open_parenthesis) = "(";
static char type_dump_close_parenthesis[4] CCM1Q_DATA_AT(type_dump_close_parenthesis) = ")";
static char type_dump_const_suffix[4] CCM1Q_DATA_AT(type_dump_const_suffix) = "c";
static char type_dump_volatile_suffix[4] CCM1Q_DATA_AT(type_dump_volatile_suffix) = "v";
static char type_dump_line_end[4] CCM1Q_DATA_AT(type_dump_line_end) = "\n";
static uint8_t empty_type_dump_suffix_storage[8] CCM1Q_DATA_AT(empty_type_dump_suffix_storage) = {0};
static char type_dump_separator[4] CCM1Q_DATA_AT(type_dump_separator) = " ";
static char text_data_15s_s_s_s[16] CCM1Q_DATA_AT(text_data_15s_s_s_s) = "  %-15s%*s%s%s";
static char block_dump_separator[12] CCM1Q_DATA_AT(block_dump_separator) = "----------\n";
CCM1Q_ZERO_SPAN(4);
static char text_flags[12] CCM1Q_DATA_AT(text_flags) = ":\tFlags: ";
static char text_data_0x_04_4x[12] CCM1Q_DATA_AT(text_data_0x_04_4x) = "0x%04.4x";
static char block_record_indent[4] CCM1Q_DATA_AT(block_record_indent) = "\n\t\t";
static char text_data_0x_02_2x_4[12] CCM1Q_DATA_AT(text_data_0x_02_2x_4) = "0x%02.2x";
static char text_seq_ld[12] CCM1Q_DATA_AT(text_seq_ld) = "Seq = %ld";
static char text_index_ld[12] CCM1Q_DATA_AT(text_index_ld) = "Index = %ld";
static char text_branchers_2d_br_type_s[44] CCM1Q_DATA_AT(text_branchers_2d_br_type_s) = ", Branchers = %2d, br_type = %s, dest = ";
static char branch_summary_line_end[4] CCM1Q_DATA_AT(branch_summary_line_end) = "\n";
static char text_switch_branch_points[24] CCM1Q_DATA_AT(text_switch_branch_points) = "\tSwitch Branch Points: ";
static char text_default_dest[20] CCM1Q_DATA_AT(text_default_dest) = ", default dest: ";
static char switch_default_branch_line_end[4] CCM1Q_DATA_AT(switch_default_branch_line_end) = "\n";
static char text_value_0x_08lx_dest[28] CCM1Q_DATA_AT(text_value_0x_08lx_dest) = "\t\tValue: 0x%08lx, Dest: ";
static char switch_case_branch_line_end[4] CCM1Q_DATA_AT(switch_case_branch_line_end) = "\n";
static char action_record_indent[4] CCM1Q_DATA_AT(action_record_indent) = "\t";
static char text_data_0x_02_2x_6[12] CCM1Q_DATA_AT(text_data_0x_02_2x_6) = "0x%02.2x";
static char text_action_type_s_flags[28] CCM1Q_DATA_AT(text_action_type_s_flags) = ": action type: %s, flags=";
CCM1Q_ZERO_SPAN(4);
static char text_af_dbsym[12] CCM1Q_DATA_AT(text_af_dbsym) = "AF_DBSYM";
static char text_af_fold[8] CCM1Q_DATA_AT(text_af_fold) = "AF_FOLD";
static char text_af_split[12] CCM1Q_DATA_AT(text_af_split) = "AF_SPLIT";
static char text_en_4[8] CCM1Q_DATA_AT(text_en_4) = ", en: ";
static char prefix[4] CCM1Q_DATA_AT(prefix) = ", ";
static char text_en_6[8] CCM1Q_DATA_AT(text_en_6) = ", en: ";
static char nested_action_line_end[4] CCM1Q_DATA_AT(nested_action_line_end) = "\n";
static char text_sym[12] CCM1Q_DATA_AT(text_sym) = ",  sym: ";
static char text_class_s[12] CCM1Q_DATA_AT(text_class_s) = ", class: %s";
static char text_name_s[12] CCM1Q_DATA_AT(text_name_s) = "\n\t\tname: %s";
static char text_lineno_d[16] CCM1Q_DATA_AT(text_lineno_d) = ",  lineno: %d";
static char text_region_s_align_d_label_lo[36] CCM1Q_DATA_AT(text_region_s_align_d_label_lo) = ", region:%s, align:%d, label:%lo\n";
static char text_text_s[12] CCM1Q_DATA_AT(text_text_s) = "\ttext: \"%s\"";
static char text_region_s_size_d_value_ld[32] CCM1Q_DATA_AT(text_region_s_size_d_value_ld) = ", region:%s, size:%d, value:%ld";
static char text_region_s_size_d[24] CCM1Q_DATA_AT(text_region_s_size_d) = ", region:%s, size:%d";
static char text_region_s_padsize_ld[28] CCM1Q_DATA_AT(text_region_s_padsize_ld) = ", region:%s, padsize:%ld";
static char text_region_s_size_d_tcode_d[32] CCM1Q_DATA_AT(text_region_s_size_d_tcode_d) = ", region:%s, size:%d, tcode=%d\n";
static char text_text_s_2[12] CCM1Q_DATA_AT(text_text_s_2) = "\ttext: \"%s\"";
static char text_region_s_align_d_name_s[32] CCM1Q_DATA_AT(text_region_s_align_d_name_s) = ", region:%s, align:%d, name:%s";
static char text_data_extern[8] CCM1Q_DATA_AT(text_data_extern) = "extern";
static char text_data_static[8] CCM1Q_DATA_AT(text_data_static) = "static";
static char text_region_s_align_d_size_ld[52] CCM1Q_DATA_AT(text_region_s_align_d_size_ld) = ", region:%s, align:%d, size:%ld, type=%s, name:%s\n";
static char unknown_action_indent[4] CCM1Q_DATA_AT(unknown_action_indent) = "\t";
static char text_unknown_action_1[20] CCM1Q_DATA_AT(text_unknown_action_1) = "unknown action - 1";
static char action_record_line_end[4] CCM1Q_DATA_AT(action_record_line_end) = "\n";
static char a0x_x[8] CCM1Q_DATA_AT(a0x_x) = "0x%x";
static char text_s_3[4] CCM1Q_DATA_AT(text_s_3) = "%s\n";
static char text_soff_lx_regs_lx[24] CCM1Q_DATA_AT(text_soff_lx_regs_lx) = "%soff=%lx, regs=%lx\n";
static char text_no_index[12] CCM1Q_DATA_AT(text_no_index) = ", no index";
static char text_index_ld_2[16] CCM1Q_DATA_AT(text_index_ld_2) = ", Index: %ld";
static char text_lineno_ld[16] CCM1Q_DATA_AT(text_lineno_ld) = ", lineno = %ld";
static char unknown_type_text[4] CCM1Q_DATA_AT(unknown_type_text) = "UNK";
static char text_poss[8] CCM1Q_DATA_AT(text_poss) = "POSS";
static char text_yes[4] CCM1Q_DATA_AT(text_yes) = "YES";
static char text_no[4] CCM1Q_DATA_AT(text_no) = "NO";
static char text_yesp[8] CCM1Q_DATA_AT(text_yesp) = "YESP";
static char text_move[8] CCM1Q_DATA_AT(text_move) = "MOVE";
static char unknown_object_invariance_text[4] CCM1Q_DATA_AT(unknown_object_invariance_text) = "\077\077\077";
static char text_inv_s[12] CCM1Q_DATA_AT(text_inv_s) = ", inv:%s";
static char text_ss_0[8] CCM1Q_DATA_AT(text_ss_0) = "%s%s";
static char object_flag_separator[4] CCM1Q_DATA_AT(object_flag_separator) = "|";
static char unknown_cleanup_action_message_text[32] CCM1Q_DATA_AT(unknown_cleanup_action_message_text) = "bb_clnens - unknown action 1";
static char text_bb_chkens_unknown_block_exit_1[36] CCM1Q_DATA_AT(text_bb_chkens_unknown_block_exit_1) = "bb_chkens - unknown block exit 1";
static char text_bb_chkens_unknown_action[28] CCM1Q_DATA_AT(text_bb_chkens_unknown_action) = "bb_chkens - unknown action";
static char text_bb_chkens_unknown_block_exit[32] CCM1Q_DATA_AT(text_bb_chkens_unknown_block_exit) = "bb_chkens - unknown block exit";
static char object_report_heading_rule[12] CCM1Q_DATA_AT(object_report_heading_rule) = "*******\n";
static char text_objects[12] CCM1Q_DATA_AT(text_objects) = "Objects\n";
static char object_report_heading_underline[12] CCM1Q_DATA_AT(object_report_heading_underline) = "*******\n";
static char text_index_ld_4[16] CCM1Q_DATA_AT(text_index_ld_4) = "   Index %ld:";
static char text_var_index_ld[16] CCM1Q_DATA_AT(text_var_index_ld) = " var_index %ld:";
static char text_flags_2[12] CCM1Q_DATA_AT(text_flags_2) = " Flags: ";
CCM1Q_ZERO_SPAN(4);
static char text_variant[8] CCM1Q_DATA_AT(text_variant) = "VARIANT";
static char text_mortal[8] CCM1Q_DATA_AT(text_mortal) = "MORTAL";
static char text_arg[4] CCM1Q_DATA_AT(text_arg) = "ARG";
static char text_suballoc[12] CCM1Q_DATA_AT(text_suballoc) = "SUBALLOC";
static char text_address[8] CCM1Q_DATA_AT(text_address) = "ADDRESS";
static char text_adrauto[8] CCM1Q_DATA_AT(text_adrauto) = "ADRAUTO";
static char a0_1[4] CCM1Q_DATA_AT(a0_1) = "0";
static char text_lr_simple_2[12] CCM1Q_DATA_AT(text_lr_simple_2) = "LR_SIMPLE";
static char text_lr_complex_2[12] CCM1Q_DATA_AT(text_lr_complex_2) = "LR_COMPLEX";
static char text_lr_adrauto_2[12] CCM1Q_DATA_AT(text_lr_adrauto_2) = "LR_ADRAUTO";
static char text_lr_call_2[8] CCM1Q_DATA_AT(text_lr_call_2) = "LR_CALL";
static char text_freq_name_s_child_ndx_ld[60] CCM1Q_DATA_AT(text_freq_name_s_child_ndx_ld) = ", freq_name: %s, child_ndx: %ld, savings: %ld,%ld, name=%s\n";
static char text_lr_param1_2[12] CCM1Q_DATA_AT(text_lr_param1_2) = "LR_PARAM1";
static char text_lr_param2_2[12] CCM1Q_DATA_AT(text_lr_param2_2) = "LR_PARAM2";
static char text_lr_param4_2[12] CCM1Q_DATA_AT(text_lr_param4_2) = "LR_PARAM4";
static char text_lr_paramf4_2[12] CCM1Q_DATA_AT(text_lr_paramf4_2) = "LR_PARAMF4";
static char text_lr_paramf8_2[12] CCM1Q_DATA_AT(text_lr_paramf8_2) = "LR_PARAMF8";
static char text_lr_paramp2_2[12] CCM1Q_DATA_AT(text_lr_paramp2_2) = "LR_PARAMP2";
static char text_lr_paramp4_2[12] CCM1Q_DATA_AT(text_lr_paramp4_2) = "LR_PARAMP4";
static char text_lr_auto1_2[12] CCM1Q_DATA_AT(text_lr_auto1_2) = "LR_AUTO1";
static char text_lr_auto2_2[12] CCM1Q_DATA_AT(text_lr_auto2_2) = "LR_AUTO2";
static char text_lr_auto4_2[12] CCM1Q_DATA_AT(text_lr_auto4_2) = "LR_AUTO4";
static char text_lr_autof4_2[12] CCM1Q_DATA_AT(text_lr_autof4_2) = "LR_AUTOF4";
static char text_lr_autof8_2[12] CCM1Q_DATA_AT(text_lr_autof8_2) = "LR_AUTOF8";
static char text_lr_autop2_2[12] CCM1Q_DATA_AT(text_lr_autop2_2) = "LR_AUTOP2";
static char text_lr_autop4_2[12] CCM1Q_DATA_AT(text_lr_autop4_2) = "LR_AUTOP4";
static char text_type_s_savings_ld_ld_na[40] CCM1Q_DATA_AT(text_type_s_savings_ld_ld_na) = ", type: %s, savings: %ld,%ld, name=%s\n";
static char text_show_objects[16] CCM1Q_DATA_AT(text_show_objects) = "show_objects";
static char object_report_line_end[4] CCM1Q_DATA_AT(object_report_line_end) = "\n";
static char text_ss_1[8] CCM1Q_DATA_AT(text_ss_1) = "%s%s";
static char object_report_flag_separator[4] CCM1Q_DATA_AT(object_report_flag_separator) = "|";
static char text_no_name_ndx_ld[20] CCM1Q_DATA_AT(text_no_name_ndx_ld) = "no_name, ndx=%ld";
static char object_label_offset_sign[4] CCM1Q_DATA_AT(object_label_offset_sign) = "+";
CCM1Q_ZERO_SPAN(4);
static char text_s_s_ld[12] CCM1Q_DATA_AT(text_s_s_ld) = "_%s%s%ld";
static char definition_report_heading_rule[16] CCM1Q_DATA_AT(definition_report_heading_rule) = "***********\n";
static char text_definitions[16] CCM1Q_DATA_AT(text_definitions) = "Definitions\n";
static char definition_report_heading_underline[16] CCM1Q_DATA_AT(definition_report_heading_underline) = "***********\n";
static char text_free[8] CCM1Q_DATA_AT(text_free) = "(Free) ";
CCM1Q_ZERO_SPAN(4);
static char text_index_ld_s_object_index_ld[44] CCM1Q_DATA_AT(text_index_ld_s_object_index_ld) = "\tIndex: %ld, %sObject index: %ld, name=%s\n";
static char definition_report_line_end[4] CCM1Q_DATA_AT(definition_report_line_end) = "\n";
static char variant_frequency_heading_rule[24] CCM1Q_DATA_AT(variant_frequency_heading_rule) = "\n*******************\n";
static char text_variant_frequencies[24] CCM1Q_DATA_AT(text_variant_frequencies) = "Variant Frequencies\n";
static char variant_frequency_heading_underline[24] CCM1Q_DATA_AT(variant_frequency_heading_underline) = "*******************\n";
static char variant_frequency_row_start[4] CCM1Q_DATA_AT(variant_frequency_row_start) = "\n";
static char a8ld[8] CCM1Q_DATA_AT(a8ld) = "%8ld";
static char variant_frequency_values_end[4] CCM1Q_DATA_AT(variant_frequency_values_end) = "\n";
static char variant_frequency_column_rule[12] CCM1Q_DATA_AT(variant_frequency_column_rule) = "    ====";
static char variant_frequency_column_rule_end[4] CCM1Q_DATA_AT(variant_frequency_column_rule_end) = "\n";
static char text_s_4[4] CCM1Q_DATA_AT(text_s_4) = "%s,";
static char text_variant_defs_s[28] CCM1Q_DATA_AT(text_variant_defs_s) = "   = variant_defs[ %s ]\n";
static char text_s_5[4] CCM1Q_DATA_AT(text_s_5) = "%s,";
static char text_variant_uses_s[28] CCM1Q_DATA_AT(text_variant_uses_s) = "   = variant_uses[ %s ]\n";
static char variant_frequency_footer_end[4] CCM1Q_DATA_AT(variant_frequency_footer_end) = "\n";
static char object_scope_column_separator[4] CCM1Q_DATA_AT(object_scope_column_separator) = " ";
static char a7s[4] CCM1Q_DATA_AT(a7s) = "%7s";
static char a7ld[8] CCM1Q_DATA_AT(a7ld) = "%7ld";
static char text_object_in_scope[16] CCM1Q_DATA_AT(text_object_in_scope) = "object_in_scope";
static char invariant_frequency_heading_rule[24] CCM1Q_DATA_AT(invariant_frequency_heading_rule) = "\n*********************\n";
static char text_invariant_frequencies[24] CCM1Q_DATA_AT(text_invariant_frequencies) = "Invariant Frequencies\n";
static char invariant_frequency_heading_underline[24] CCM1Q_DATA_AT(invariant_frequency_heading_underline) = "*********************\n";
static char invariant_frequency_row_start[4] CCM1Q_DATA_AT(invariant_frequency_row_start) = "\n";
static char a8ld_0[8] CCM1Q_DATA_AT(a8ld_0) = "%8ld";
static char invariant_frequency_values_end[4] CCM1Q_DATA_AT(invariant_frequency_values_end) = "\n";
static char invariant_frequency_column_rule[12] CCM1Q_DATA_AT(invariant_frequency_column_rule) = "    ====";
static char invariant_frequency_column_rule_end[4] CCM1Q_DATA_AT(invariant_frequency_column_rule_end) = "\n";
static char text_s_6[4] CCM1Q_DATA_AT(text_s_6) = "%s,";
static char invariant_frequency_address_prefix[4] CCM1Q_DATA_AT(invariant_frequency_address_prefix) = "&";
CCM1Q_ZERO_SPAN(4);
static char text_invariant_uses_s_s[32] CCM1Q_DATA_AT(text_invariant_uses_s_s) = "   = invariant_uses[ %s%s ]\n";
static char variant_lifetime_heading_rule[20] CCM1Q_DATA_AT(variant_lifetime_heading_rule) = "\n*****************\n";
static char text_variant_lifetimes[20] CCM1Q_DATA_AT(text_variant_lifetimes) = "Variant Lifetimes\n";
static char variant_lifetime_heading_underline[20] CCM1Q_DATA_AT(variant_lifetime_heading_underline) = "*****************\n";
static char variant_lifetime_row_start[4] CCM1Q_DATA_AT(variant_lifetime_row_start) = "\n";
static char a8ld_1[8] CCM1Q_DATA_AT(a8ld_1) = "%8ld";
static char variant_lifetime_values_end[4] CCM1Q_DATA_AT(variant_lifetime_values_end) = "\n";
static char variant_lifetime_column_rule[12] CCM1Q_DATA_AT(variant_lifetime_column_rule) = "    ====";
static char variant_lifetime_column_rule_end[4] CCM1Q_DATA_AT(variant_lifetime_column_rule_end) = "\n";
static char text_s_7[4] CCM1Q_DATA_AT(text_s_7) = "%s,";
static char text_variant_lives_s[28] CCM1Q_DATA_AT(text_variant_lives_s) = "   = variant_lives[ %s ]\n";
static char lifetime_column_separator[4] CCM1Q_DATA_AT(lifetime_column_separator) = " ";
static char a7s_0[4] CCM1Q_DATA_AT(a7s_0) = "%7s";
static char a7ld_0[8] CCM1Q_DATA_AT(a7ld_0) = "%7ld";
static char invariant_lifetime_heading_rule[24] CCM1Q_DATA_AT(invariant_lifetime_heading_rule) = "\n*******************\n";
static char text_invariant_lifetimes[24] CCM1Q_DATA_AT(text_invariant_lifetimes) = "Invariant Lifetimes\n";
static char invariant_lifetime_heading_underline[24] CCM1Q_DATA_AT(invariant_lifetime_heading_underline) = "*******************\n";
static char invariant_lifetime_row_start[4] CCM1Q_DATA_AT(invariant_lifetime_row_start) = "\n";
static char a8ld_2[8] CCM1Q_DATA_AT(a8ld_2) = "%8ld";
static char invariant_lifetime_values_end[4] CCM1Q_DATA_AT(invariant_lifetime_values_end) = "\n";
static char invariant_lifetime_column_rule[12] CCM1Q_DATA_AT(invariant_lifetime_column_rule) = "    ====";
static char invariant_lifetime_column_rule_end[4] CCM1Q_DATA_AT(invariant_lifetime_column_rule_end) = "\n";
static char text_s_8[4] CCM1Q_DATA_AT(text_s_8) = "%s,";
static char invariant_lifetime_address_prefix[4] CCM1Q_DATA_AT(invariant_lifetime_address_prefix) = "&";
CCM1Q_ZERO_SPAN(4);
static char text_invariant_lives_s_s[32] CCM1Q_DATA_AT(text_invariant_lives_s_s) = "   = invariant_lives[ %s%s ]\n";
static char text_invariant_l[68] CCM1Q_DATA_AT(text_invariant_l) = "\n\n********************\nInvariant Load Points\n********************\n";
static char invariant_load_point_address_prefix[4] CCM1Q_DATA_AT(invariant_load_point_address_prefix) = "&";
CCM1Q_ZERO_SPAN(4);
static char text_s_loadpoint_s_s[24] CCM1Q_DATA_AT(text_s_loadpoint_s_s) = "%s = loadpoint[ %s%s ]\n";
static char invariant_load_point_indent[12] CCM1Q_DATA_AT(invariant_load_point_indent) = "        ";
static char text_data_4u[8] CCM1Q_DATA_AT(text_data_4u) = "    %4u";
static char dominator_report_heading_rule[64] CCM1Q_DATA_AT(dominator_report_heading_rule) = "\n\n*********************************************************\n";
static char text_closest_dominators_loop_levels[60] CCM1Q_DATA_AT(text_closest_dominators_loop_levels) = "Closest Dominators, Loop Levels, and Depth-first Ordering\n";
static char dominator_report_heading_underline[60] CCM1Q_DATA_AT(dominator_report_heading_underline) = "*********************************************************\n";
static char text_dominator_closest_loop_depth_fir[68] CCM1Q_DATA_AT(text_dominator_closest_loop_depth_fir) = "             Dominator      Closest        Loop      Depth-first\n";
static char text_level_dominator_level_order[60] CCM1Q_DATA_AT(text_level_dominator_level_order) = "             Level          Dominator      Level     Order\n";
static char dominator_report_column_rule[68] CCM1Q_DATA_AT(dominator_report_column_rule) = "             =========      =========      =====     ===========\n";
static char text_block_4u[16] CCM1Q_DATA_AT(text_block_4u) = "Block %4u = ";
static char a4u_0[4] CCM1Q_DATA_AT(a4u_0) = "%4u";
static char closest_dominator_column_spacing[12] CCM1Q_DATA_AT(closest_dominator_column_spacing) = "           ";
static char missing_closest_dominator[8] CCM1Q_DATA_AT(missing_closest_dominator) = "    ";
static char a4u_1[4] CCM1Q_DATA_AT(a4u_1) = "%4u";
static char loop_level_column_spacing[12] CCM1Q_DATA_AT(loop_level_column_spacing) = "           ";
static char a4u_2[4] CCM1Q_DATA_AT(a4u_2) = "%4u";
static char depth_first_column_spacing[12] CCM1Q_DATA_AT(depth_first_column_spacing) = "           ";
static char a4u_3[4] CCM1Q_DATA_AT(a4u_3) = "%4u";
static char dominator_report_row_end[4] CCM1Q_DATA_AT(dominator_report_row_end) = "\n";
static char loop_members_report_start[4] CCM1Q_DATA_AT(loop_members_report_start) = "\n";
static char text_level_header_members[24] CCM1Q_DATA_AT(text_level_header_members) = "Level\tHeader\tMembers\n";
static char loop_members_report_column_rule[24] CCM1Q_DATA_AT(loop_members_report_column_rule) = "=====\t======\t=======\n";
static char a4u_4[4] CCM1Q_DATA_AT(a4u_4) = "%4u";
static char loop_members_next_row[4] CCM1Q_DATA_AT(loop_members_next_row) = "\n\t";
static char loop_members_row_end[4] CCM1Q_DATA_AT(loop_members_row_end) = "\n";
static char text_data_4u_c_c[12] CCM1Q_DATA_AT(text_data_4u_c_c) = "\t%4u%c%c";
static char block_predecessor_heading_rule[24] CCM1Q_DATA_AT(block_predecessor_heading_rule) = "\n******************\n";
static char text_block_predecessors[20] CCM1Q_DATA_AT(text_block_predecessors) = "Block Predecessors\n";
static char block_predecessor_heading_underline[20] CCM1Q_DATA_AT(block_predecessor_heading_underline) = "******************\n";
static char block_predecessor_row_start[4] CCM1Q_DATA_AT(block_predecessor_row_start) = "\n";
static char text_block_4u_2[16] CCM1Q_DATA_AT(text_block_4u_2) = "Block %4u = ";
static char text_snone[8] CCM1Q_DATA_AT(text_snone) = "%snone";
static char block_predecessor_continuation[16] CCM1Q_DATA_AT(block_predecessor_continuation) = "\n             ";
CCM1Q_ZERO_SPAN(4);
static char text_s_4u[8] CCM1Q_DATA_AT(text_s_4u) = "%s%4u";
static char block_predecessor_separator[4] CCM1Q_DATA_AT(block_predecessor_separator) = ",  ";
static char block_predecessor_row_end[4] CCM1Q_DATA_AT(block_predecessor_row_end) = "\n";
static uint32_t stack_pop_drop_limit CCM1Q_DATA_AT(stack_pop_drop_limit) = 0x0000003f;
static char text_members_do_not_take_storage_clas[40] CCM1Q_DATA_AT(text_members_do_not_take_storage_clas) = "members do not take storage classes";
static char text_invalid_storage_class_for_member_2[40] CCM1Q_DATA_AT(text_invalid_storage_class_for_member_2) = "invalid storage class for member";
static char text_members_cannot_be_functions[32] CCM1Q_DATA_AT(text_members_cannot_be_functions) = "members cannot be functions";
static char text_only_integer_and_unsigned_fields[48] CCM1Q_DATA_AT(text_only_integer_and_unsigned_fields) = "only integer and unsigned fields are allowed";
static char text_field_width_must_be_less_than_d[40] CCM1Q_DATA_AT(text_field_width_must_be_less_than_d) = "field width must be less than %d";
static char text_member_has_same_name_as_class[40] CCM1Q_DATA_AT(text_member_has_same_name_as_class) = "member has same name as class '%s'";
static char text_qualifier_not_allowed_in_me[56] CCM1Q_DATA_AT(text_qualifier_not_allowed_in_me) = "'::' qualifier not allowed in member declaration";
static char text_decl_specifier_missing_for_non_f[48] CCM1Q_DATA_AT(text_decl_specifier_missing_for_non_f) = "decl-specifier missing for non-function member";
static char text_data_union[8] CCM1Q_DATA_AT(text_data_union) = "union";
static char text_class_struct[16] CCM1Q_DATA_AT(text_class_struct) = "class/struct";
static char text_data_struct[8] CCM1Q_DATA_AT(text_data_struct) = "struct";
static char text_base_class_illegal_for_union[32] CCM1Q_DATA_AT(text_base_class_illegal_for_union) = "base class illegal for union";
static char text_maximum_class_nesting_level_exce[40] CCM1Q_DATA_AT(text_maximum_class_nesting_level_exce) = "maximum class nesting level exceeded";
static char text_access_declaration_must_be_follo[52] CCM1Q_DATA_AT(text_access_declaration_must_be_follo) = "access declaration must be followed by semicolon";
static char text_skipping_garbage_2[20] CCM1Q_DATA_AT(text_skipping_garbage_2) = "skipping garbage";
static char text_union_may_not_have_virtual_funct[40] CCM1Q_DATA_AT(text_union_may_not_have_virtual_funct) = "union may not have virtual functions";
static char text_operator_new_2[16] CCM1Q_DATA_AT(text_operator_new_2) = "operator new";
static char text_operator_delete_2[16] CCM1Q_DATA_AT(text_operator_delete_2) = "operator delete";
static char text_virtual_applies_only_to_function[36] CCM1Q_DATA_AT(text_virtual_applies_only_to_function) = "virtual applies only to functions";
static char text_friend_applies_only_to_functions[52] CCM1Q_DATA_AT(text_friend_applies_only_to_functions) = "friend applies only to functions and class names";
static char text_union_may_not_have_static_data_m[40] CCM1Q_DATA_AT(text_union_may_not_have_static_data_m) = "union may not have static data members";
static char text_static_members_not_allowed_for_l[44] CCM1Q_DATA_AT(text_static_members_not_allowed_for_l) = "static members not allowed for local class";
static char text_field_width_must_be_integral_con[40] CCM1Q_DATA_AT(text_field_width_must_be_integral_con) = "field width must be integral constant";
static char text_field_width_must_be_positive[32] CCM1Q_DATA_AT(text_field_width_must_be_positive) = "field width must be positive";
static char text_invalid_empty_s[20] CCM1Q_DATA_AT(text_invalid_empty_s) = "invalid empty %s";
static char text_data_union_3[8] CCM1Q_DATA_AT(text_data_union_3) = "union";
static char text_class_struct_2[16] CCM1Q_DATA_AT(text_class_struct_2) = "class/struct";
static char text_data_struct_3[8] CCM1Q_DATA_AT(text_data_struct_3) = "struct";
static char text_missing_colon_after_access_spec[32] CCM1Q_DATA_AT(text_missing_colon_after_access_spec) = "missing colon after access spec";
static int32_t subexpression_low_cost CCM1Q_DATA_AT(subexpression_low_cost) = 2;
static int32_t subexpression_high_cost CCM1Q_DATA_AT(subexpression_high_cost) = 1;
static int32_t subexpression_cost_threshold CCM1Q_DATA_AT(subexpression_cost_threshold) = 5;
static char text_scan_exp[12] CCM1Q_DATA_AT(text_scan_exp) = "scan_exp";
static char text_add_orefs[12] CCM1Q_DATA_AT(text_add_orefs) = "add_orefs";
static char text_replacing_common_subexpression[36] CCM1Q_DATA_AT(text_replacing_common_subexpression) = "replacing common subexpression\n";
static char text_data_0x_l_x_0x_l_x[20] CCM1Q_DATA_AT(text_data_0x_l_x_0x_l_x) = "\t; 0x%lX <==> 0x%lX";
static char text_s_s_s_2[12] CCM1Q_DATA_AT(text_s_s_s_2) = "\t%s\t_%s-_%s";
static char emit_case_entry_trace_end[4] CCM1Q_DATA_AT(emit_case_entry_trace_end) = "\n";
static char text_s_s_s_s_8[20] CCM1Q_DATA_AT(text_s_s_s_s_8) = "\t%s\t_%s-_%s%s\n";

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(str_optbsl, text_optbsl, 0)
CCM1Q_DATA_ALIAS(str_jbsr, text_jbsr, 0)
CCM1Q_DATA_ALIAS(str_move_l_3, text_move_l, 0)
CCM1Q_DATA_ALIAS(str_g_a0_g_jsr_g_pc_a0_l, text_g_a0_g_jsr_g_pc_a0_l, 0)
CCM1Q_DATA_ALIAS(size_suffix_w_text, size_suffix_w_text, 0)
CCM1Q_DATA_ALIAS(size_suffix_l_text, size_suffix_l_text, 0)
CCM1Q_DATA_ALIAS(str_tregname, text_tregname, 0)
CCM1Q_DATA_ALIAS(str_invalid_void_parameter, text_invalid_void_parameter, 0)
CCM1Q_DATA_ALIAS(str_invalid_class_for_parameter, text_invalid_class_for_parameter, 0)
CCM1Q_DATA_ALIAS(str_identifier_cannot_have_q, text_identifier_s_cannot_have_q, 0)
CCM1Q_DATA_ALIAS(str_missing_type_on_prototype_parame, text_missing_type_on_prototype_parame, 0)
CCM1Q_DATA_ALIAS(str_this, str_this, 0)
CCM1Q_DATA_ALIAS(str_missing_parameter_after_comma, text_missing_parameter_after_comma, 0)
CCM1Q_DATA_ALIAS(str_parameter_omitted, text_parameter_omitted_s, 0)
CCM1Q_DATA_ALIAS(str_ignoring_expression_post_pre_a, text_ignoring_expression_post_pre_a, 0)
CCM1Q_DATA_ALIAS(absorbed_address_increment_trace_end, absorbed_address_increment_trace_end, 0)
CCM1Q_DATA_ALIAS(str_ignoring_expression_regular_ac, text_ignoring_expression_regular_ac, 0)
CCM1Q_DATA_ALIAS(absorbed_regular_increment_trace_end, absorbed_regular_increment_trace_end, 0)
CCM1Q_DATA_ALIAS(str_check_post_pre_begin, text_check_post_pre_begin, 0)
CCM1Q_DATA_ALIAS(str_no_match_en, text_no_match_en, 0)
CCM1Q_DATA_ALIAS(address_update_before_trace_end, address_update_before_trace_end, 0)
CCM1Q_DATA_ALIAS(str_match_en, text_match_en, 0)
CCM1Q_DATA_ALIAS(address_update_after_trace_end, address_update_after_trace_end, 0)
CCM1Q_DATA_ALIAS(str_check_post_pre_done, text_check_post_pre_done, 0)
CCM1Q_DATA_ALIAS(str_postflag_collapse_action_index, text_postflag_collapse_action_index, 0)
CCM1Q_DATA_ALIAS(str_preflag_not_last_action_index, text_preflag_not_last_action_index, 0)
CCM1Q_DATA_ALIAS(str_preflag_ba_last_action_index, text_preflag_ba_last_action_index, 0)
CCM1Q_DATA_ALIAS(str_adjust_ppnodes_begin, text_adjust_ppnodes_begin, 0)
CCM1Q_DATA_ALIAS(str_adjusting_old, text_adjusting_old, 0)
CCM1Q_DATA_ALIAS(str_to_new, text_to_new, 0)
CCM1Q_DATA_ALIAS(adjust_ppnodes_trace_end, adjust_ppnodes_trace_end, 0)
CCM1Q_DATA_ALIAS(str_adjust_ppnodes_done, text_adjust_ppnodes_done, 0)
CCM1Q_DATA_ALIAS(str_sub_pred, text_sub_pred, 0)
CCM1Q_DATA_ALIAS(str_sub_pred_not_found, text_sub_pred_not_found, 0)
CCM1Q_DATA_ALIAS(str_rpl_pred, text_rpl_pred, 0)
CCM1Q_DATA_ALIAS(str_rpl_pred_not_found, text_rpl_pred_not_found, 0)
CCM1Q_DATA_ALIAS(str_not_adding_preheader_to_very_fir, text_not_adding_preheader_to_very_fir, 0)
CCM1Q_DATA_ALIAS(str_add_preheader_1, text_add_preheader_1, 0)
CCM1Q_DATA_ALIAS(str_add_preheader_2, text_add_preheader_2, 0)
CCM1Q_DATA_ALIAS(str_add_preheader, text_add_preheader, 0)
CCM1Q_DATA_ALIAS(str_rpl_succ, text_rpl_succ, 0)
CCM1Q_DATA_ALIAS(str_rpl_succ2, text_rpl_succ2, 0)
CCM1Q_DATA_ALIAS(str_rpl_succ3, text_rpl_succ3, 0)
CCM1Q_DATA_ALIAS(str_rpl_succ4, text_rpl_succ4, 0)
CCM1Q_DATA_ALIAS(newline_seen, newline_seen, 0)
CCM1Q_DATA_ALIAS(token_pushed_back, token_pushed_back, 0)
CCM1Q_DATA_ALIAS(previous_token_line, previous_token_line, 0)
CCM1Q_DATA_ALIAS(current_token_line, current_token_line, 0)
CCM1Q_DATA_ALIAS(str_ptokpush, text_ptokpush, 0)
CCM1Q_DATA_ALIAS(str_empty_character_literal_2, text_empty_character_literal, 0)
CCM1Q_DATA_ALIAS(str_empty_character_literal, text_empty_character_literal_2, 0)
CCM1Q_DATA_ALIAS(str_rd_repair_block_seq, text_rd_repair_block_seq_ld, 0)
CCM1Q_DATA_ALIAS(str_rd_repair_block, text_rd_repair_block, 0)
CCM1Q_DATA_ALIAS(ccm_error_constant_opcode, text_repsub_0_d, 0)
CCM1Q_DATA_ALIAS(ccm_error_internal_symbol, text_misuse_of_internal_symbol_s, 0)
CCM1Q_DATA_ALIAS(ccm_temporary_error_text, text_replace, 0)
CCM1Q_DATA_ALIAS(ccm_error_missing_template, text_repsub_null_0x_l_x, 0)
CCM1Q_DATA_ALIAS(ccm_error_byte_constant, text_repsub_econ, 0)
CCM1Q_DATA_ALIAS(ccm_error_wide_constant, text_repsub_econ_2, 0)
CCM1Q_DATA_ALIAS(ccm_constant_adjust_text, text_data_998_6, 0)
CCM1Q_DATA_ALIAS(ccm_error_float_part, text_repsub_flt, 0)
CCM1Q_DATA_ALIAS(ccm_error_temporary, text_repsub_tmp_s, 0)
CCM1Q_DATA_ALIAS(ccm_error_quoted_operand, text_repsub_tick_s, 0)
CCM1Q_DATA_ALIAS(ccm_error_address_fragment, text_repsub_s, 0)
CCM1Q_DATA_ALIAS(ccm_error_stack_directive, text_replace_jn, 0)
CCM1Q_DATA_ALIAS(ccm_stack_format, text_stk_s_2, 0)
CCM1Q_DATA_ALIAS(ccm_error_missing_internal_name, text_replace_no_iname, 0)
CCM1Q_DATA_ALIAS(ccm_error_descriptor, text_replace_no_barg, 0)
CCM1Q_DATA_ALIAS(ccm_error_directive_K, text_replace_bad_k, 0)
CCM1Q_DATA_ALIAS(ccm_error_duplicate_name, text_replace_dup_iname, 0)
CCM1Q_DATA_ALIAS(ccm_error_directive, text_repsub_s_2, 0)
CCM1Q_DATA_ALIAS(ccm_error_output_overflow, text_repsub_overflow_s, 0)
CCM1Q_DATA_ALIAS(str_zapreg_zap_bad_partition, text_zapreg_zap_bad_partition, 0)
CCM1Q_DATA_ALIAS(str_zapreg_bad_zap, text_zapreg_bad_zap_s, 0)
CCM1Q_DATA_ALIAS(str_per_adjust_1, text_per_adjust_1, 0)
CCM1Q_DATA_ALIAS(str_per_adjust_2, text_per_adjust_2, 0)
CCM1Q_DATA_ALIAS(str_per_adjust_2_3, text_per_adjust_2_2, 0)
CCM1Q_DATA_ALIAS(str_rputs, text_rputs_s, 0)
CCM1Q_DATA_ALIAS(str_find_scopes_6, text_find_scopes_6, 0)
CCM1Q_DATA_ALIAS(str_find_scopes_unknown_action, text_find_scopes_unknown_action, 0)
CCM1Q_DATA_ALIAS(push_operand_rules, push_operand_choices, 0)
CCM1Q_DATA_ALIAS(size_set_byte, rule_size_sets, 0)
CCM1Q_DATA_ALIAS(size_set_byte_aligned_word, rule_size_sets, 4)
CCM1Q_DATA_ALIAS(size_set_three_bytes, rule_size_sets, 8)
CCM1Q_DATA_ALIAS(size_set_byte_aligned_long, rule_size_sets, 12)
CCM1Q_DATA_ALIAS(size_set_byte_aligned_block, rule_size_sets, 16)
CCM1Q_DATA_ALIAS(size_set_large_byte_aligned_block, rule_size_sets, 20)
CCM1Q_DATA_ALIAS(size_set_word, rule_size_sets, 24)
CCM1Q_DATA_ALIAS(size_set_long, rule_size_sets, 28)
CCM1Q_DATA_ALIAS(size_set_three_words, rule_size_sets, 32)
CCM1Q_DATA_ALIAS(size_set_two_longs, rule_size_sets, 36)
CCM1Q_DATA_ALIAS(size_set_five_words, rule_size_sets, 40)
CCM1Q_DATA_ALIAS(size_set_three_longs, rule_size_sets, 44)
CCM1Q_DATA_ALIAS(size_set_word_aligned_block, rule_size_sets, 48)
CCM1Q_DATA_ALIAS(size_set_large_word_aligned_block, rule_size_sets, 52)
CCM1Q_DATA_ALIAS(size_set_long_aligned_block, rule_size_sets, 56)
CCM1Q_DATA_ALIAS(size_set_large_long_aligned_block, rule_size_sets, 60)
CCM1Q_DATA_ALIAS(size_set_any, all_rule_sizes, 0)
CCM1Q_DATA_ALIAS(type_selector_sets, rule_size_lookup, 0)
CCM1Q_DATA_ALIAS(size_set_unspecified, unspecified_rule_size_set, 0)
CCM1Q_DATA_ALIAS(str_cmpcc, text_cmpcc_d, 0)
CCM1Q_DATA_ALIAS(str_chkcon, text_chkcon_d, 0)
CCM1Q_DATA_ALIAS(str_chkfcon, text_chkfcon_d, 0)
CCM1Q_DATA_ALIAS(temporary_selector_error_text, temporary_selector_error_text, 0)
CCM1Q_DATA_ALIAS(integer_constant_format, integer_constant_format, 0)
CCM1Q_DATA_ALIAS(str_flt, text_flt_08_08l_x_08_08l_x, 0)
CCM1Q_DATA_ALIAS(expression_open_parenthesis, expression_open_parenthesis, 0)
CCM1Q_DATA_ALIAS(binary_operator_format, binary_operator_format, 0)
CCM1Q_DATA_ALIAS(expression_close_parenthesis, expression_close_parenthesis, 0)
CCM1Q_DATA_ALIAS(conditional_open_parenthesis, conditional_open_parenthesis, 0)
CCM1Q_DATA_ALIAS(conditional_then_separator, conditional_then_separator, 0)
CCM1Q_DATA_ALIAS(conditional_else_separator, conditional_else_separator, 0)
CCM1Q_DATA_ALIAS(conditional_close_parenthesis, conditional_close_parenthesis, 0)
CCM1Q_DATA_ALIAS(unary_operator_format, unary_operator_format, 0)
CCM1Q_DATA_ALIAS(str_enone, text_enone, 0)
CCM1Q_DATA_ALIAS(stack_value_text, stack_value_text, 0)
CCM1Q_DATA_ALIAS(str_econd, text_econd, 0)
CCM1Q_DATA_ALIAS(str_ereg_unchosen, text_ereg_unchosen, 0)
CCM1Q_DATA_ALIAS(expression_variable_format, expression_variable_format, 0)
CCM1Q_DATA_ALIAS(pc_relative_operand_prefix, pc_relative_operand_prefix, 0)
CCM1Q_DATA_ALIAS(symbol_addend_format, symbol_addend_format, 0)
CCM1Q_DATA_ALIAS(str_0x, text_data_0x_02_2x_2, 0)
CCM1Q_DATA_ALIAS(assign_operator_text, assign_operator_text, 0)
CCM1Q_DATA_ALIAS(add_assign_operator_text, add_assign_operator_text, 0)
CCM1Q_DATA_ALIAS(subtract_assign_operator_text, subtract_assign_operator_text, 0)
CCM1Q_DATA_ALIAS(multiply_assign_operator_text, multiply_assign_operator_text, 0)
CCM1Q_DATA_ALIAS(divide_assign_operator_text, divide_assign_operator_text, 0)
CCM1Q_DATA_ALIAS(remainder_assign_operator_text, remainder_assign_operator_text, 0)
CCM1Q_DATA_ALIAS(shift_right_assign_operator_text, shift_right_assign_operator_text, 0)
CCM1Q_DATA_ALIAS(shift_left_assign_operator_text, shift_left_assign_operator_text, 0)
CCM1Q_DATA_ALIAS(and_assign_operator_text, and_assign_operator_text, 0)
CCM1Q_DATA_ALIAS(xor_assign_operator_text, xor_assign_operator_text, 0)
CCM1Q_DATA_ALIAS(or_assign_operator_text, or_assign_operator_text, 0)
CCM1Q_DATA_ALIAS(bitwise_or_operator_text, bitwise_or_operator_text, 0)
CCM1Q_DATA_ALIAS(bitwise_xor_operator_text, bitwise_xor_operator_text, 0)
CCM1Q_DATA_ALIAS(bitwise_and_operator_text, bitwise_and_operator_text, 0)
CCM1Q_DATA_ALIAS(equal_operator_text, equal_operator_text, 0)
CCM1Q_DATA_ALIAS(not_equal_operator_text, not_equal_operator_text, 0)
CCM1Q_DATA_ALIAS(less_operator_text, less_operator_text, 0)
CCM1Q_DATA_ALIAS(greater_operator_text, greater_operator_text, 0)
CCM1Q_DATA_ALIAS(less_equal_operator_text, less_equal_operator_text, 0)
CCM1Q_DATA_ALIAS(greater_equal_operator_text, greater_equal_operator_text, 0)
CCM1Q_DATA_ALIAS(shift_left_operator_text, shift_left_operator_text, 0)
CCM1Q_DATA_ALIAS(shift_right_operator_text, shift_right_operator_text, 0)
CCM1Q_DATA_ALIAS(add_operator_text, add_operator_text, 0)
CCM1Q_DATA_ALIAS(subtract_operator_text, subtract_operator_text, 0)
CCM1Q_DATA_ALIAS(multiply_operator_text, multiply_operator_text, 0)
CCM1Q_DATA_ALIAS(divide_operator_text, divide_operator_text, 0)
CCM1Q_DATA_ALIAS(remainder_operator_text, remainder_operator_text, 0)
CCM1Q_DATA_ALIAS(indirection_operator_text, indirection_operator_text, 0)
CCM1Q_DATA_ALIAS(address_of_operator_text, address_of_operator_text, 0)
CCM1Q_DATA_ALIAS(negate_operator_text, negate_operator_text, 0)
CCM1Q_DATA_ALIAS(negate_in_place_operator_text, negate_in_place_operator_text, 0)
CCM1Q_DATA_ALIAS(logical_not_operator_text, logical_not_operator_text, 0)
CCM1Q_DATA_ALIAS(boolean_conversion_operator_text, boolean_conversion_operator_text, 0)
CCM1Q_DATA_ALIAS(complement_operator_text, complement_operator_text, 0)
CCM1Q_DATA_ALIAS(complement_in_place_operator_text, complement_in_place_operator_text, 0)
CCM1Q_DATA_ALIAS(str_ecast, text_ecast, 0)
CCM1Q_DATA_ALIAS(str_ecasteq, text_ecasteq, 0)
CCM1Q_DATA_ALIAS(str_0x00, text_data_0x00, 0)
CCM1Q_DATA_ALIAS(expression_type_comment_prefix, expression_type_comment_prefix, 0)
CCM1Q_DATA_ALIAS(str_side_expression, text_side_expression, 0)
CCM1Q_DATA_ALIAS(expression_type_comment_separator, expression_type_comment_separator, 0)
CCM1Q_DATA_ALIAS(side_expression_label, side_expression_label, 0)
CCM1Q_DATA_ALIAS(str_s, text_data_15s_s_s, 0)
CCM1Q_DATA_ALIAS(conditional_type_dump_then, conditional_type_dump_then, 0)
CCM1Q_DATA_ALIAS(conditional_type_dump_else, conditional_type_dump_else, 0)
CCM1Q_DATA_ALIAS(type_dump_comment_prefix, type_dump_comment_prefix, 0)
CCM1Q_DATA_ALIAS(type_dump_open_parenthesis, type_dump_open_parenthesis, 0)
CCM1Q_DATA_ALIAS(type_dump_close_parenthesis, type_dump_close_parenthesis, 0)
CCM1Q_DATA_ALIAS(type_dump_const_suffix, type_dump_const_suffix, 0)
CCM1Q_DATA_ALIAS(type_dump_volatile_suffix, type_dump_volatile_suffix, 0)
CCM1Q_DATA_ALIAS(type_dump_line_end, type_dump_line_end, 0)
CCM1Q_DATA_ALIAS(empty_type_dump_suffix, empty_type_dump_suffix_storage, 0)
CCM1Q_DATA_ALIAS(empty_type_dump_name, empty_type_dump_suffix_storage, 4)
CCM1Q_DATA_ALIAS(type_dump_separator, type_dump_separator, 0)
CCM1Q_DATA_ALIAS(str_s_3, text_data_15s_s_s_s, 0)
CCM1Q_DATA_ALIAS(unknown_cleanup_action_message, unknown_cleanup_action_message_text, 0)
CCM1Q_DATA_ALIAS(unknown_exit_before, text_bb_chkens_unknown_block_exit_1, 0)
CCM1Q_DATA_ALIAS(unknown_action, text_bb_chkens_unknown_action, 0)
CCM1Q_DATA_ALIAS(unknown_exit_after, text_bb_chkens_unknown_block_exit, 0)
CCM1Q_DATA_ALIAS(stack_pop_drop_limit, stack_pop_drop_limit, 0)
CCM1Q_DATA_ALIAS(str_members_do_not_take_storage_clas, text_members_do_not_take_storage_clas, 0)
CCM1Q_DATA_ALIAS(str_invalid_storage_class_for_member, text_invalid_storage_class_for_member_2, 0)
CCM1Q_DATA_ALIAS(str_members_cannot_be_functions, text_members_cannot_be_functions, 0)
CCM1Q_DATA_ALIAS(str_only_integer_and_unsigned_fields, text_only_integer_and_unsigned_fields, 0)
CCM1Q_DATA_ALIAS(str_field_width_must_be_less_than, text_field_width_must_be_less_than_d, 0)
CCM1Q_DATA_ALIAS(str_member_has_same_name_as_class, text_member_has_same_name_as_class, 0)
CCM1Q_DATA_ALIAS(str_qualifier_not_allowed_in_me, text_qualifier_not_allowed_in_me, 0)
CCM1Q_DATA_ALIAS(str_decl_specifier_missing_for_non_f, text_decl_specifier_missing_for_non_f, 0)
CCM1Q_DATA_ALIAS(str_union, text_data_union, 0)
CCM1Q_DATA_ALIAS(str_class_struct, text_class_struct, 0)
CCM1Q_DATA_ALIAS(str_struct, text_data_struct, 0)
CCM1Q_DATA_ALIAS(str_base_class_illegal_for_union, text_base_class_illegal_for_union, 0)
CCM1Q_DATA_ALIAS(str_maximum_class_nesting_level_exce, text_maximum_class_nesting_level_exce, 0)
CCM1Q_DATA_ALIAS(str_access_declaration_must_be_follo, text_access_declaration_must_be_follo, 0)
CCM1Q_DATA_ALIAS(str_skipping_garbage_3, text_skipping_garbage_2, 0)
CCM1Q_DATA_ALIAS(str_union_may_not_have_virtual_funct, text_union_may_not_have_virtual_funct, 0)
CCM1Q_DATA_ALIAS(str_operator_new, text_operator_new_2, 0)
CCM1Q_DATA_ALIAS(str_operator_delete, text_operator_delete_2, 0)
CCM1Q_DATA_ALIAS(str_virtual_applies_only_to_function, text_virtual_applies_only_to_function, 0)
CCM1Q_DATA_ALIAS(str_friend_applies_only_to_functions, text_friend_applies_only_to_functions, 0)
CCM1Q_DATA_ALIAS(str_union_may_not_have_static_data_m, text_union_may_not_have_static_data_m, 0)
CCM1Q_DATA_ALIAS(str_static_members_not_allowed_for_l, text_static_members_not_allowed_for_l, 0)
CCM1Q_DATA_ALIAS(str_field_width_must_be_integral_con, text_field_width_must_be_integral_con, 0)
CCM1Q_DATA_ALIAS(str_field_width_must_be_positive, text_field_width_must_be_positive, 0)
CCM1Q_DATA_ALIAS(str_invalid_empty, text_invalid_empty_s, 0)
CCM1Q_DATA_ALIAS(str_union_2, text_data_union_3, 0)
CCM1Q_DATA_ALIAS(str_class_struct_2, text_class_struct_2, 0)
CCM1Q_DATA_ALIAS(str_struct_2, text_data_struct_3, 0)
CCM1Q_DATA_ALIAS(str_missing_colon_after_access_spec, text_missing_colon_after_access_spec, 0)
CCM1Q_DATA_ALIAS(subexpression_low_cost, subexpression_low_cost, 0)
CCM1Q_DATA_ALIAS(subexpression_high_cost, subexpression_high_cost, 0)
CCM1Q_DATA_ALIAS(subexpression_cost_threshold, subexpression_cost_threshold, 0)
CCM1Q_DATA_ALIAS(str_scan_exp, text_scan_exp, 0)
CCM1Q_DATA_ALIAS(str_add_orefs, text_add_orefs, 0)
CCM1Q_DATA_ALIAS(str_replacing_common_subexpression, text_replacing_common_subexpression, 0)
CCM1Q_DATA_ALIAS(str_0x_0x, text_data_0x_l_x_0x_l_x, 0)
CCM1Q_DATA_ALIAS(str_empty_20, text_s_s_s_2, 0)
CCM1Q_DATA_ALIAS(emit_case_entry_trace_end, emit_case_entry_trace_end, 0)
CCM1Q_DATA_ALIAS(str_empty_22, text_s_s_s_s_8, 0)
