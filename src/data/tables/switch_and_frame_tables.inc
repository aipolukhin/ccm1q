/* Switch strategies, frame offsets and assembly directives. */

/* Strategies in the order used to score and emit a switch statement. */
static SdsSwitchStrategy switch_strategies[5] CCM1Q_DATA_AT(switch_strategies) = {
    { .name = ref_text_linearu,
      .cost = { .linearu = jump_table_cost },
      .emit = { .linearu = switch_linear },
      .flags = SWITCH_SUPPORTS_FREQUENCY_ORDER },
    { .name = ref_text_direct,
      .cost = { .direct = range_table_cost },
      .emit = { .direct = switch_direct },
      .flags = SWITCH_SUPPORTS_FREQUENCY_ORDER | SWITCH_USES_DIRECT_TABLE },
    { .name = ref_text_linears,
      .cost = { .linears = run_table_cost },
      .emit = { .with_result = switch_linears },
      .flags = 0 },
    { .name = ref_text_binary,
      .cost = { .binary = packed_table_cost },
      .emit = { .with_result = switch_binary },
      .flags = 0 },
    { .name = ref_text_sdirect,
      .cost = { .search_direct = offset_table_cost },
      .emit = { .search_direct = switch_sdirect },
      .flags = SWITCH_USES_DIRECT_TABLE },
};
static char text_data_default[16] CCM1Q_DATA_AT(text_data_default) = "\t; default";
static char text_case_lu_0x_l_x[24] CCM1Q_DATA_AT(text_case_lu_0x_l_x) = "\t; case %lu(0x%lX)";
static char text_cases_lu_0x_l_x_to_lu_0x_l_x[36] CCM1Q_DATA_AT(text_cases_lu_0x_l_x_to_lu_0x_l_x) = "\t; cases %lu(0x%lX) to %lu(0x%lX)";
static char text_linearu[8] CCM1Q_DATA_AT(text_linearu) = "linearu";
static char text_direct[8] CCM1Q_DATA_AT(text_direct) = "direct";
static char text_linears[8] CCM1Q_DATA_AT(text_linears) = "linears";
static char text_binary[8] CCM1Q_DATA_AT(text_binary) = "binary";
static char text_sdirect[8] CCM1Q_DATA_AT(text_sdirect) = "sdirect";
static char str_all_scope[4] CCM1Q_DATA_AT(str_all_scope) = "all";
static char str_next_scope[8] CCM1Q_DATA_AT(str_next_scope) = "next";
static char str_freq_setting[8] CCM1Q_DATA_AT(str_freq_setting) = "freq";
static char text_nofreq[8] CCM1Q_DATA_AT(text_nofreq) = "nofreq";
static char text_force[8] CCM1Q_DATA_AT(text_force) = "force_";
static char text_s_score_u_space_u_time_u_x[56] CCM1Q_DATA_AT(text_s_score_u_space_u_time_u_x) = ";%s: score %u space %u time %u xarg[0] %u, xarg[1] %u\n";
static char text_smallest_s_best_s[28] CCM1Q_DATA_AT(text_smallest_s_best_s) = ";smallest: %s\n;best: %s\n";
static char selected_switch_strategy_format[8] CCM1Q_DATA_AT(selected_switch_strategy_format) = ";%s!";
static char text_forced_to_s[20] CCM1Q_DATA_AT(text_forced_to_s) = "; forced to %s!!";
static char text_cannot_force_switch_to_s[28] CCM1Q_DATA_AT(text_cannot_force_switch_to_s) = "cannot force switch to '%s'";
static char text_forced_back_to_s[24] CCM1Q_DATA_AT(text_forced_back_to_s) = "; forced back to %s!!!";
static char emit_switch_trace_end[4] CCM1Q_DATA_AT(emit_switch_trace_end) = "\n";
static char switch_alignment_digits[12] CCM1Q_DATA_AT(switch_alignment_digits) = "012345678";
static char switch_alignment_flush_digits[12] CCM1Q_DATA_AT(switch_alignment_flush_digits) = "012345678";
static char text_gen_tabentry[16] CCM1Q_DATA_AT(text_gen_tabentry) = "gen_tabentry";
static char text_s_s_s_4[12] CCM1Q_DATA_AT(text_s_s_s_4) = "\t%s\t_%s-_%s";
static char tabentry_line_end[4] CCM1Q_DATA_AT(tabentry_line_end) = "\n";
static char text_s_0x_l_x[12] CCM1Q_DATA_AT(text_s_0x_l_x) = "\t%s\t0x%lX";
static char value_entry_line_end[4] CCM1Q_DATA_AT(value_entry_line_end) = "\n";
static char cases_comment_indent[4] CCM1Q_DATA_AT(cases_comment_indent) = "\t\t";
static char cases_comment_end[4] CCM1Q_DATA_AT(cases_comment_end) = "\n";
static char case_comment_indent[4] CCM1Q_DATA_AT(case_comment_indent) = "\t\t";
static char case_comment_end[4] CCM1Q_DATA_AT(case_comment_end) = "\n";
static char text_chmake[8] CCM1Q_DATA_AT(text_chmake) = "chmake";
static char text_blocks_nested_too_deep[24] CCM1Q_DATA_AT(text_blocks_nested_too_deep) = "blocks nested too deep";
static char text_get_local_data[16] CCM1Q_DATA_AT(text_get_local_data) = "get_local_data";
static char text_tosssym_no_barg2[20] CCM1Q_DATA_AT(text_tosssym_no_barg2) = "tosssym - no barg2";
static char unknown_function_argument_size_warning_storage[36] CCM1Q_DATA_AT(unknown_function_argument_size_warning_storage) =
    "\030" "'%s' unknown total argument size";
static char text_fref[8] CCM1Q_DATA_AT(text_fref) = "\t.FREF\t";
static char function_reference_suffix_format[8] CCM1Q_DATA_AT(function_reference_suffix_format) = ",%s\n";
static char text_tosssym_no_barg[20] CCM1Q_DATA_AT(text_tosssym_no_barg) = "tosssym - no barg";
static char text_tosssym_bad_barg[20] CCM1Q_DATA_AT(text_tosssym_bad_barg) = "tosssym - bad barg";
static char text_tosssym[8] CCM1Q_DATA_AT(text_tosssym) = "tosssym";
static char type_record_directive[8] CCM1Q_DATA_AT(type_record_directive) = "\t.T\t";
static char global_record_directive[8] CCM1Q_DATA_AT(global_record_directive) = "\t.G\t";
static char symbol_record_directive[8] CCM1Q_DATA_AT(symbol_record_directive) = "\t.S\t";
static char plus_one_text[4] CCM1Q_DATA_AT(plus_one_text) = "+1";
static char text_toobj_no_barg[16] CCM1Q_DATA_AT(text_toobj_no_barg) = "toobj - no barg";
static char text_argument_types_too_long_for_func[44] CCM1Q_DATA_AT(text_argument_types_too_long_for_func) = "argument types too long for function '%s()'";
static char text_linker_may_not_correctly_resolve[56] CCM1Q_DATA_AT(text_linker_may_not_correctly_resolve) = "linker may not correctly resolve '%s()' if overloaded";
static char text_toobj_memptr[16] CCM1Q_DATA_AT(text_toobj_memptr) = "toobj - memptr";
static char text_could_not_encode_class_name_s[44] CCM1Q_DATA_AT(text_could_not_encode_class_name_s) = "could not encode class name '%s' for '%s'";
static char text_could_not_encode_member_pointer_f[44] CCM1Q_DATA_AT(text_could_not_encode_member_pointer_f) = "could not encode member pointer for '%s'";
static char text_could_not_encode_class_name_s_2[44] CCM1Q_DATA_AT(text_could_not_encode_class_name_s_2) = "could not encode class name '%s' for '%s'";
static char text_toobj_no_opts[16] CCM1Q_DATA_AT(text_toobj_no_opts) = "toobj - no opts";
static char object_location_kind_format_text[8] CCM1Q_DATA_AT(object_location_kind_format_text) = "%d<<28";
static char record_comma_text[4] CCM1Q_DATA_AT(record_comma_text) = ",";
static char text_stdin[8] CCM1Q_DATA_AT(text_stdin) = "stdin";
static char quote_newline_text[4] CCM1Q_DATA_AT(quote_newline_text) = "\"\n";
static char main_debug_symbol_name[8] CCM1Q_DATA_AT(main_debug_symbol_name) = "main";
static char operator_signature_prefix_text[12] CCM1Q_DATA_AT(operator_signature_prefix_text) = "operator";
static char text_opt_tail_finding_matches[28] CCM1Q_DATA_AT(text_opt_tail_finding_matches) = "opt_tail: finding matches: ";
static char tail_merge_candidates_trace_end[4] CCM1Q_DATA_AT(tail_merge_candidates_trace_end) = "\n";
static char text_opt_tail_pre_merging[24] CCM1Q_DATA_AT(text_opt_tail_pre_merging) = "opt_tail: pre-merging\n";
static char text_opt_tail_new_branch_point_ld[36] CCM1Q_DATA_AT(text_opt_tail_new_branch_point_ld) = "opt_tail: new branch point(%ld): ";
static char tail_split_branch_arrow[8] CCM1Q_DATA_AT(tail_split_branch_arrow) = " --> ";
static char tail_split_branch_separator[4] CCM1Q_DATA_AT(tail_split_branch_separator) = ", ";
static char tail_split_trace_end[4] CCM1Q_DATA_AT(tail_split_trace_end) = "\n";
static char text_opt_tail_using_new_branch_point[40] CCM1Q_DATA_AT(text_opt_tail_using_new_branch_point) = "opt_tail: using new branch point(%ld): ";
static char tail_redirect_branch_separator[4] CCM1Q_DATA_AT(tail_redirect_branch_separator) = ", ";
static char tail_redirect_branch_arrow[8] CCM1Q_DATA_AT(tail_redirect_branch_arrow) = " --> ";
static char tail_redirect_trace_end[4] CCM1Q_DATA_AT(tail_redirect_trace_end) = "\n";
static char text_opt_tail_post_merging_changes[40] CCM1Q_DATA_AT(text_opt_tail_post_merging_changes) = "opt_tail: post-merging, changes = %d\n";
static char text_find_extent_bn1_exit[24] CCM1Q_DATA_AT(text_find_extent_bn1_exit) = "find_extent - bn1_exit";
static char text_find_extent_bn2_exit[24] CCM1Q_DATA_AT(text_find_extent_bn2_exit) = "find_extent - bn2_exit";
static char text_an_exp_unknown_action[24] CCM1Q_DATA_AT(text_an_exp_unknown_action) = "an_exp - unknown action";
static char text_an_merge_unknown_action[28] CCM1Q_DATA_AT(text_an_merge_unknown_action) = "an_merge - unknown action";
static const void * assembler_options_text CCM1Q_DATA_AT(assembler_options_text) = initial_assembler_options_text_data;
static const void * align_directive_text CCM1Q_DATA_AT(align_directive_text) = align_2_text;
static const void * ds_b_directive CCM1Q_DATA_AT(ds_b_directive) = ds_text;
static const void * dc_b_directive CCM1Q_DATA_AT(dc_b_directive) = db_text;
static const void * dc_w_directive CCM1Q_DATA_AT(dc_w_directive) = dw_text;
static const void * dc_l_directive CCM1Q_DATA_AT(dc_l_directive) = dl_text;
static const void * export_directive CCM1Q_DATA_AT(export_directive) = export_text;
static const void * option_directive CCM1Q_DATA_AT(option_directive) = option_2_text;
static const void * region_directive CCM1Q_DATA_AT(region_directive) = region_text;
static const void * trailer_line_text CCM1Q_DATA_AT(trailer_line_text) = nop_text;
static uint32_t default_trailer_lines CCM1Q_DATA_AT(default_trailer_lines) = 3;
CCM1Q_ZERO_SPAN(4);
static SdsFrameOffsetSyntax a6_frame_offset_syntax_data CCM1Q_DATA_AT(a6_frame_offset_syntax) = {
    .local_equate_prefix = a6_initial_local_equate_prefix,
    .local_equate_suffix = a6_initial_local_equate_suffix,
    .argument_equate_prefix = a6_initial_argument_equate_prefix,
    .argument_equate_suffix = a6_initial_argument_equate_suffix,
    .negative_operand_prefix = ref_assembly_record_operand_separator,
};
static SdsFrameOffsetSyntax a7_frame_offset_syntax_data CCM1Q_DATA_AT(a7_frame_offset_syntax) = {
    .local_equate_prefix = a7_initial_local_equate_prefix,
    .local_equate_suffix = a7_initial_local_equate_suffix,
    .argument_equate_prefix = a7_initial_argument_equate_prefix,
    .argument_equate_suffix = a7_initial_argument_equate_suffix,
    .negative_operand_prefix = ref_assembly_label_operand_separator,
};
static uint32_t default_alignment_floor CCM1Q_DATA_AT(default_alignment_floor) = 1;
static uint8_t literal_fold_mode CCM1Q_DATA_AT(literal_fold_mode) = 0;
CCM1Q_ZERO_SPAN(3);
static uint32_t add_constant_first_threshold CCM1Q_DATA_AT(add_constant_first_threshold) = 1;
static uint8_t narrow_8_allowed CCM1Q_DATA_AT(narrow_8_allowed) = 1;
CCM1Q_ZERO_SPAN(3);
static uint8_t allow_narrow_unsigned_shift_mode_storage CCM1Q_DATA_AT(allow_narrow_unsigned_shift_mode_storage) = 1;
CCM1Q_ZERO_SPAN(3);
static uint8_t keep_single_bit_constant_second CCM1Q_DATA_AT(keep_single_bit_constant_second) = 1;
CCM1Q_ZERO_SPAN(3);
static uint8_t initial_assembler_options_text[4] CCM1Q_DATA_AT(initial_assembler_options_text) = {0};
static char text_align_2[8] CCM1Q_DATA_AT(text_align_2) = "\tALIGN\t";
static char text_ds[8] CCM1Q_DATA_AT(text_ds) = "\tDS\t";
static char text_db[8] CCM1Q_DATA_AT(text_db) = "\tDB\t";
static char text_dw[8] CCM1Q_DATA_AT(text_dw) = "\tDW\t";
static char text_dl[8] CCM1Q_DATA_AT(text_dl) = "\tDL\t";
static char text_export[12] CCM1Q_DATA_AT(text_export) = "\tEXPORT\t";
static char text_option_2[12] CCM1Q_DATA_AT(text_option_2) = "\tOPTION\t";
static char text_region[12] CCM1Q_DATA_AT(text_region) = "\tREGION\t";
static char text_nop[8] CCM1Q_DATA_AT(text_nop) = "\tNOP";
static char a6_initial_equate_text[4][4] CCM1Q_DATA_AT(a6_initial_equate_text) = {{0}};
static char assembly_record_operand_separator[4] CCM1Q_DATA_AT(assembly_record_operand_separator) = " ";
static char a7_initial_equate_text[4][4] CCM1Q_DATA_AT(a7_initial_equate_text) = {{0}};
static char assembly_label_operand_separator[4] CCM1Q_DATA_AT(assembly_label_operand_separator) = " ";
static char text_static_function_s_not_defined[36] CCM1Q_DATA_AT(text_static_function_s_not_defined) = "static function '%s' not defined";
static char text_init_2[8] CCM1Q_DATA_AT(text_init_2) = ":init";
static char str_module_initializer_prefix[4] CCM1Q_DATA_AT(str_module_initializer_prefix) = "_";
static char text_exit[8] CCM1Q_DATA_AT(text_exit) = ":exit";
static char str_module_destructor_prefix[4] CCM1Q_DATA_AT(str_module_destructor_prefix) = "_";
static uint32_t cxx_virtual_cast_thunk_name_table CCM1Q_DATA_AT(cxx_virtual_cast_thunk_name_table) = 0;
static const void * generated_special_member_names[4] CCM1Q_DATA_AT(generated_special_member_names) = {
    ctor_2_text, dtor_2_text, copy_text,
    asgn_text,
};
static char text_ctor_2[8] CCM1Q_DATA_AT(text_ctor_2) = ":ctor";
static char text_dtor_2[8] CCM1Q_DATA_AT(text_dtor_2) = ":dtor";
static char text_copy[8] CCM1Q_DATA_AT(text_copy) = ":copy";
static char text_asgn[8] CCM1Q_DATA_AT(text_asgn) = ":asgn";
static char text_mkvcthk[8] CCM1Q_DATA_AT(text_mkvcthk) = "mkvcthk";
static char text_mkvcthk_2[8] CCM1Q_DATA_AT(text_mkvcthk_2) = "mkvcthk";
static char text_vfcall_2[8] CCM1Q_DATA_AT(text_vfcall_2) = ":vfcall";
static char virtual_call_class_separator[4] CCM1Q_DATA_AT(virtual_call_class_separator) = ":";
static char virtual_call_method_separator[4] CCM1Q_DATA_AT(virtual_call_method_separator) = "::";
static char text_dovcthk[8] CCM1Q_DATA_AT(text_dovcthk) = "dovcthk";
static char str_thunk_this_parameter[8] CCM1Q_DATA_AT(str_thunk_this_parameter) = "this";
static char str_thunk_that_parameter[8] CCM1Q_DATA_AT(str_thunk_that_parameter) = "that";
static char cxx_deferred_definition_message[48] CCM1Q_DATA_AT(cxx_deferred_definition_message) = "\034" "function '%s' could not be generated in-line";
static char cxx_deferred_destructor_name[4] CCM1Q_DATA_AT(cxx_deferred_destructor_name) = "~";
static char virtual_call_thunk_name_prefix_text[8] CCM1Q_DATA_AT(virtual_call_thunk_name_prefix_text) = "_vfcall";
static char str_virtual_call_helper_parameter[4] CCM1Q_DATA_AT(str_virtual_call_helper_parameter) = {0};
static char text_dovfthk[8] CCM1Q_DATA_AT(text_dovfthk) = "dovfthk";
static char text_this_adj[12] CCM1Q_DATA_AT(text_this_adj) = "_this_adj";
static char str_adjustment_helper_first_parameter[4] CCM1Q_DATA_AT(str_adjustment_helper_first_parameter) = {0};
static char str_adjustment_helper_second_parameter[8] CCM1Q_DATA_AT(str_adjustment_helper_second_parameter) = {0};

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(switch_strategies, switch_strategies, 0)
CCM1Q_DATA_ALIAS(str_default, text_data_default, 0)
CCM1Q_DATA_ALIAS(str_case_0x, text_case_lu_0x_l_x, 0)
CCM1Q_DATA_ALIAS(str_cases_0x_to_0x, text_cases_lu_0x_l_x_to_lu_0x_l_x, 0)
CCM1Q_DATA_ALIAS(ref_text_linearu, text_linearu, 0)
CCM1Q_DATA_ALIAS(ref_text_direct, text_direct, 0)
CCM1Q_DATA_ALIAS(ref_text_linears, text_linears, 0)
CCM1Q_DATA_ALIAS(ref_text_binary, text_binary, 0)
CCM1Q_DATA_ALIAS(ref_text_sdirect, text_sdirect, 0)
CCM1Q_DATA_ALIAS(str_all_scope, str_all_scope, 0)
CCM1Q_DATA_ALIAS(str_next_scope, str_next_scope, 0)
CCM1Q_DATA_ALIAS(str_freq_setting, str_freq_setting, 0)
CCM1Q_DATA_ALIAS(str_nofreq, text_nofreq, 0)
CCM1Q_DATA_ALIAS(str_force, text_force, 0)
CCM1Q_DATA_ALIAS(str_score_space_time_x, text_s_score_u_space_u_time_u_x, 0)
CCM1Q_DATA_ALIAS(str_smallest_best, text_smallest_s_best_s, 0)
CCM1Q_DATA_ALIAS(selected_switch_strategy_format, selected_switch_strategy_format, 0)
CCM1Q_DATA_ALIAS(str_forced_to, text_forced_to_s, 0)
CCM1Q_DATA_ALIAS(str_cannot_force_switch_to, text_cannot_force_switch_to_s, 0)
CCM1Q_DATA_ALIAS(str_forced_back_to, text_forced_back_to_s, 0)
CCM1Q_DATA_ALIAS(emit_switch_trace_end, emit_switch_trace_end, 0)
CCM1Q_DATA_ALIAS(switch_alignment_digits, switch_alignment_digits, 0)
CCM1Q_DATA_ALIAS(switch_alignment_flush_digits, switch_alignment_flush_digits, 0)
CCM1Q_DATA_ALIAS(str_gen_tabentry, text_gen_tabentry, 0)
CCM1Q_DATA_ALIAS(str_empty_24, text_s_s_s_4, 0)
CCM1Q_DATA_ALIAS(tabentry_line_end, tabentry_line_end, 0)
CCM1Q_DATA_ALIAS(str_0x_3, text_s_0x_l_x, 0)
CCM1Q_DATA_ALIAS(value_entry_line_end, value_entry_line_end, 0)
CCM1Q_DATA_ALIAS(cases_comment_indent, cases_comment_indent, 0)
CCM1Q_DATA_ALIAS(cases_comment_end, cases_comment_end, 0)
CCM1Q_DATA_ALIAS(case_comment_indent, case_comment_indent, 0)
CCM1Q_DATA_ALIAS(case_comment_end, case_comment_end, 0)
CCM1Q_DATA_ALIAS(str_chmake, text_chmake, 0)
CCM1Q_DATA_ALIAS(str_blocks_nested_too_deep, text_blocks_nested_too_deep, 0)
CCM1Q_DATA_ALIAS(str_get_local_data, text_get_local_data, 0)
CCM1Q_DATA_ALIAS(str_tosssym_no_barg2, text_tosssym_no_barg2, 0)
CCM1Q_DATA_ALIAS(unknown_function_argument_size_warning, unknown_function_argument_size_warning_storage, 0)
CCM1Q_DATA_ALIAS(str_fref, text_fref, 0)
CCM1Q_DATA_ALIAS(function_reference_suffix_format, function_reference_suffix_format, 0)
CCM1Q_DATA_ALIAS(str_tosssym_no_barg, text_tosssym_no_barg, 0)
CCM1Q_DATA_ALIAS(str_tosssym_bad_barg, text_tosssym_bad_barg, 0)
CCM1Q_DATA_ALIAS(str_tosssym, text_tosssym, 0)
CCM1Q_DATA_ALIAS(type_record_directive, type_record_directive, 0)
CCM1Q_DATA_ALIAS(global_record_directive, global_record_directive, 0)
CCM1Q_DATA_ALIAS(symbol_record_directive, symbol_record_directive, 0)
CCM1Q_DATA_ALIAS(plus_one_text, plus_one_text, 0)
CCM1Q_DATA_ALIAS(str_toobj_no_barg, text_toobj_no_barg, 0)
CCM1Q_DATA_ALIAS(str_argument_types_too_long_for_func, text_argument_types_too_long_for_func, 0)
CCM1Q_DATA_ALIAS(str_linker_may_not_correctly_resolve, text_linker_may_not_correctly_resolve, 0)
CCM1Q_DATA_ALIAS(str_toobj_memptr, text_toobj_memptr, 0)
CCM1Q_DATA_ALIAS(str_could_not_encode_class_name, text_could_not_encode_class_name_s, 0)
CCM1Q_DATA_ALIAS(str_could_not_encode_member_pointer_f, text_could_not_encode_member_pointer_f, 0)
CCM1Q_DATA_ALIAS(str_could_not_encode_class_name_3, text_could_not_encode_class_name_s_2, 0)
CCM1Q_DATA_ALIAS(str_toobj_no_opts, text_toobj_no_opts, 0)
CCM1Q_DATA_ALIAS(object_location_kind_format, object_location_kind_format_text, 0)
CCM1Q_DATA_ALIAS(record_comma_text, record_comma_text, 0)
CCM1Q_DATA_ALIAS(str_stdin, text_stdin, 0)
CCM1Q_DATA_ALIAS(quote_newline_text, quote_newline_text, 0)
CCM1Q_DATA_ALIAS(main_debug_symbol_name, main_debug_symbol_name, 0)
CCM1Q_DATA_ALIAS(operator_signature_prefix, operator_signature_prefix_text, 0)
CCM1Q_DATA_ALIAS(str_opt_tail_finding_matches, text_opt_tail_finding_matches, 0)
CCM1Q_DATA_ALIAS(tail_merge_candidates_trace_end, tail_merge_candidates_trace_end, 0)
CCM1Q_DATA_ALIAS(str_opt_tail_pre_merging, text_opt_tail_pre_merging, 0)
CCM1Q_DATA_ALIAS(str_opt_tail_new_branch_point, text_opt_tail_new_branch_point_ld, 0)
CCM1Q_DATA_ALIAS(tail_split_branch_arrow, tail_split_branch_arrow, 0)
CCM1Q_DATA_ALIAS(tail_split_branch_separator, tail_split_branch_separator, 0)
CCM1Q_DATA_ALIAS(tail_split_trace_end, tail_split_trace_end, 0)
CCM1Q_DATA_ALIAS(str_opt_tail_using_new_branch_point, text_opt_tail_using_new_branch_point, 0)
CCM1Q_DATA_ALIAS(tail_redirect_branch_separator, tail_redirect_branch_separator, 0)
CCM1Q_DATA_ALIAS(tail_redirect_branch_arrow, tail_redirect_branch_arrow, 0)
CCM1Q_DATA_ALIAS(tail_redirect_trace_end, tail_redirect_trace_end, 0)
CCM1Q_DATA_ALIAS(str_opt_tail_post_merging_changes, text_opt_tail_post_merging_changes, 0)
CCM1Q_DATA_ALIAS(str_find_extent_bn1_exit, text_find_extent_bn1_exit, 0)
CCM1Q_DATA_ALIAS(str_find_extent_bn2_exit, text_find_extent_bn2_exit, 0)
CCM1Q_DATA_ALIAS(str_an_exp_unknown_action, text_an_exp_unknown_action, 0)
CCM1Q_DATA_ALIAS(str_an_merge_unknown_action, text_an_merge_unknown_action, 0)
CCM1Q_DATA_ALIAS(assembler_options_text, assembler_options_text, 0)
CCM1Q_DATA_ALIAS(align_directive_text, align_directive_text, 0)
CCM1Q_DATA_ALIAS(ds_b_directive, ds_b_directive, 0)
CCM1Q_DATA_ALIAS(dc_b_directive, dc_b_directive, 0)
CCM1Q_DATA_ALIAS(dc_w_directive, dc_w_directive, 0)
CCM1Q_DATA_ALIAS(dc_l_directive, dc_l_directive, 0)
CCM1Q_DATA_ALIAS(export_directive, export_directive, 0)
CCM1Q_DATA_ALIAS(option_directive, option_directive, 0)
CCM1Q_DATA_ALIAS(region_directive, region_directive, 0)
CCM1Q_DATA_ALIAS(trailer_line_text, trailer_line_text, 0)
CCM1Q_DATA_ALIAS(default_trailer_lines, default_trailer_lines, 0)
CCM1Q_DATA_ALIAS(a6_frame_offset_syntax, a6_frame_offset_syntax, 0)
CCM1Q_DATA_ALIAS(a6_local_equate_suffix, a6_frame_offset_syntax, 4)
CCM1Q_DATA_ALIAS(a6_argument_equate_prefix, a6_frame_offset_syntax, 8)
CCM1Q_DATA_ALIAS(a6_argument_equate_suffix, a6_frame_offset_syntax, 12)
CCM1Q_DATA_ALIAS(a6_negative_operand_prefix, a6_frame_offset_syntax, 16)
CCM1Q_DATA_ALIAS(a6_negative_operand_suffix, a6_frame_offset_syntax, 20)
CCM1Q_DATA_ALIAS(a6_nonnegative_operand_prefix, a6_frame_offset_syntax, 24)
CCM1Q_DATA_ALIAS(a6_nonnegative_operand_suffix, a6_frame_offset_syntax, 28)
CCM1Q_DATA_ALIAS(a7_frame_offset_syntax, a7_frame_offset_syntax, 0)
CCM1Q_DATA_ALIAS(a7_local_equate_suffix, a7_frame_offset_syntax, 4)
CCM1Q_DATA_ALIAS(a7_argument_equate_prefix, a7_frame_offset_syntax, 8)
CCM1Q_DATA_ALIAS(a7_argument_equate_suffix, a7_frame_offset_syntax, 12)
CCM1Q_DATA_ALIAS(a7_negative_operand_prefix, a7_frame_offset_syntax, 16)
CCM1Q_DATA_ALIAS(a7_negative_operand_suffix, a7_frame_offset_syntax, 20)
CCM1Q_DATA_ALIAS(a7_nonnegative_operand_prefix, a7_frame_offset_syntax, 24)
CCM1Q_DATA_ALIAS(a7_nonnegative_operand_suffix, a7_frame_offset_syntax, 28)
CCM1Q_DATA_ALIAS(default_alignment_floor, default_alignment_floor, 0)
CCM1Q_DATA_ALIAS(literal_fold_mode, literal_fold_mode, 0)
CCM1Q_DATA_ALIAS(add_constant_first_threshold, add_constant_first_threshold, 0)
CCM1Q_DATA_ALIAS(narrow_8_allowed, narrow_8_allowed, 0)
CCM1Q_DATA_ALIAS(allow_narrow_unsigned_shift_mode, allow_narrow_unsigned_shift_mode_storage, 0)
CCM1Q_DATA_ALIAS(keep_single_bit_constant_second, keep_single_bit_constant_second, 0)
CCM1Q_DATA_ALIAS(initial_assembler_options_text_data, initial_assembler_options_text, 0)
CCM1Q_DATA_ALIAS(align_2_text, text_align_2, 0)
CCM1Q_DATA_ALIAS(ds_text, text_ds, 0)
CCM1Q_DATA_ALIAS(db_text, text_db, 0)
CCM1Q_DATA_ALIAS(dw_text, text_dw, 0)
CCM1Q_DATA_ALIAS(dl_text, text_dl, 0)
CCM1Q_DATA_ALIAS(export_text, text_export, 0)
CCM1Q_DATA_ALIAS(option_2_text, text_option_2, 0)
CCM1Q_DATA_ALIAS(region_text, text_region, 0)
CCM1Q_DATA_ALIAS(nop_text, text_nop, 0)
CCM1Q_DATA_ALIAS(a6_initial_local_equate_prefix, a6_initial_equate_text, 0)
CCM1Q_DATA_ALIAS(a6_initial_local_equate_suffix, a6_initial_equate_text, 4)
CCM1Q_DATA_ALIAS(a6_initial_argument_equate_prefix, a6_initial_equate_text, 8)
CCM1Q_DATA_ALIAS(a6_initial_argument_equate_suffix, a6_initial_equate_text, 12)
CCM1Q_DATA_ALIAS(ref_assembly_record_operand_separator, assembly_record_operand_separator, 0)
CCM1Q_DATA_ALIAS(a7_initial_local_equate_prefix, a7_initial_equate_text, 0)
CCM1Q_DATA_ALIAS(a7_initial_local_equate_suffix, a7_initial_equate_text, 4)
CCM1Q_DATA_ALIAS(a7_initial_argument_equate_prefix, a7_initial_equate_text, 8)
CCM1Q_DATA_ALIAS(a7_initial_argument_equate_suffix, a7_initial_equate_text, 12)
CCM1Q_DATA_ALIAS(ref_assembly_label_operand_separator, assembly_label_operand_separator, 0)
CCM1Q_DATA_ALIAS(str_static_function_not_defined, text_static_function_s_not_defined, 0)
CCM1Q_DATA_ALIAS(str_init, text_init_2, 0)
CCM1Q_DATA_ALIAS(str_module_initializer_prefix, str_module_initializer_prefix, 0)
CCM1Q_DATA_ALIAS(str_exit, text_exit, 0)
CCM1Q_DATA_ALIAS(str_module_destructor_prefix, str_module_destructor_prefix, 0)
CCM1Q_DATA_ALIAS(cxx_virtual_cast_thunk_name_table, cxx_virtual_cast_thunk_name_table, 0)
CCM1Q_DATA_ALIAS(ctor_2_text, text_ctor_2, 0)
CCM1Q_DATA_ALIAS(dtor_2_text, text_dtor_2, 0)
CCM1Q_DATA_ALIAS(copy_text, text_copy, 0)
CCM1Q_DATA_ALIAS(asgn_text, text_asgn, 0)
CCM1Q_DATA_ALIAS(str_mkvcthk, text_mkvcthk, 0)
CCM1Q_DATA_ALIAS(str_mkvcthk_2, text_mkvcthk_2, 0)
CCM1Q_DATA_ALIAS(str_vfcall, text_vfcall_2, 0)
CCM1Q_DATA_ALIAS(virtual_call_class_separator, virtual_call_class_separator, 0)
CCM1Q_DATA_ALIAS(virtual_call_method_separator, virtual_call_method_separator, 0)
CCM1Q_DATA_ALIAS(str_dovcthk, text_dovcthk, 0)
CCM1Q_DATA_ALIAS(str_thunk_this_parameter, str_thunk_this_parameter, 0)
CCM1Q_DATA_ALIAS(str_thunk_that_parameter, str_thunk_that_parameter, 0)
CCM1Q_DATA_ALIAS(cxx_deferred_definition_message, cxx_deferred_definition_message, 0)
CCM1Q_DATA_ALIAS(cxx_deferred_destructor_name, cxx_deferred_destructor_name, 0)
CCM1Q_DATA_ALIAS(virtual_call_thunk_name_prefix, virtual_call_thunk_name_prefix_text, 0)
CCM1Q_DATA_ALIAS(str_virtual_call_helper_parameter, str_virtual_call_helper_parameter, 0)
CCM1Q_DATA_ALIAS(str_dovfthk, text_dovfthk, 0)
CCM1Q_DATA_ALIAS(str_this_adj, text_this_adj, 0)
CCM1Q_DATA_ALIAS(str_adjustment_helper_first_parameter, str_adjustment_helper_first_parameter, 0)
CCM1Q_DATA_ALIAS(str_adjustment_helper_second_parameter, str_adjustment_helper_second_parameter, 0)
