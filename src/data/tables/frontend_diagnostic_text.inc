/* Parser, declaration and expression messages. */

static char text_s_is_not_accessible[24] CCM1Q_DATA_AT(text_s_is_not_accessible) = "'%s' is not accessible";
static char text_s_s_is_not_accessible[32] CCM1Q_DATA_AT(text_s_s_is_not_accessible) = "'%s::%s' is not accessible";
static char text_illegal_access_declaration[32] CCM1Q_DATA_AT(text_illegal_access_declaration) = "illegal access declaration";
static char text_base_class_s_is_not_accessibl[36] CCM1Q_DATA_AT(text_base_class_s_is_not_accessibl) = "base class '%s' is not accessible";
static char text_s_not_a_member_of_base_class[40] CCM1Q_DATA_AT(text_s_not_a_member_of_base_class) = "'%s' not a member of base class '%s'";
static char text_s_overloaded_with_varying_acc[36] CCM1Q_DATA_AT(text_s_overloaded_with_varying_acc) = "'%s' overloaded with varying access";
static char text_dfrnd[8] CCM1Q_DATA_AT(text_dfrnd) = "dfrnd";
static char friend_record_name_storage[4] CCM1Q_DATA_AT(friend_record_name_storage) = {0};
static char str_scope_prefix[4] CCM1Q_DATA_AT(str_scope_prefix) = "::";
static uint32_t expression_action_sequence CCM1Q_DATA_AT(expression_action_sequence) = 0;
static char text_starting_opt_freq[44] CCM1Q_DATA_AT(text_starting_opt_freq) = "==========   starting opt_freq  ==========\n";
static char text_opt_freq_no_obj_ndx[24] CCM1Q_DATA_AT(text_opt_freq_no_obj_ndx) = "opt_freq, no obj ndx";
static char text_opt_freq_bad_locvar[24] CCM1Q_DATA_AT(text_opt_freq_bad_locvar) = "opt_freq - bad locvar";
static char text_bad_objn_address[20] CCM1Q_DATA_AT(text_bad_objn_address) = "bad objn_address";
static char text_ending_opt_freq[44] CCM1Q_DATA_AT(text_ending_opt_freq) = "==========   ending opt_freq  ==========\n";
static char text_lifetime_list_con[60] CCM1Q_DATA_AT(text_lifetime_list_con) = "\n\n============   Lifetime list - consider ===============\n";
static char text_lifetime_list_all[60] CCM1Q_DATA_AT(text_lifetime_list_all) = "\n\n============   Lifetime list - allocated ===============\n";
static char text_lifetime_list_end[36] CCM1Q_DATA_AT(text_lifetime_list_end) = "====== Lifetime list - end =======\n";
static char text_child[12] CCM1Q_DATA_AT(text_child) = ": child = ";
static char text_obj_ndx_ld[16] CCM1Q_DATA_AT(text_obj_ndx_ld) = ", obj_ndx = %ld";
static char text_life_ndx_ld[20] CCM1Q_DATA_AT(text_life_ndx_ld) = ", life_ndx = %ld";
static char text_reg_poss_0x_lx[20] CCM1Q_DATA_AT(text_reg_poss_0x_lx) = ", reg_poss = 0x%lx";
static char text_lr_simple[12] CCM1Q_DATA_AT(text_lr_simple) = "LR_SIMPLE";
static char text_lr_complex[12] CCM1Q_DATA_AT(text_lr_complex) = "LR_COMPLEX";
static char text_lr_adrauto[12] CCM1Q_DATA_AT(text_lr_adrauto) = "LR_ADRAUTO";
static char text_lr_call[8] CCM1Q_DATA_AT(text_lr_call) = "LR_CALL";
static char text_lr_param1[12] CCM1Q_DATA_AT(text_lr_param1) = "LR_PARAM1";
static char text_lr_param2[12] CCM1Q_DATA_AT(text_lr_param2) = "LR_PARAM2";
static char text_lr_param4[12] CCM1Q_DATA_AT(text_lr_param4) = "LR_PARAM4";
static char text_lr_paramf4[12] CCM1Q_DATA_AT(text_lr_paramf4) = "LR_PARAMF4";
static char text_lr_paramf8[12] CCM1Q_DATA_AT(text_lr_paramf8) = "LR_PARAMF8";
static char text_lr_paramp2[12] CCM1Q_DATA_AT(text_lr_paramp2) = "LR_PARAMP2";
static char text_lr_paramp4[12] CCM1Q_DATA_AT(text_lr_paramp4) = "LR_PARAMP4";
static char text_lr_auto1[12] CCM1Q_DATA_AT(text_lr_auto1) = "LR_AUTO1";
static char text_lr_auto2[12] CCM1Q_DATA_AT(text_lr_auto2) = "LR_AUTO2";
static char text_lr_auto4[12] CCM1Q_DATA_AT(text_lr_auto4) = "LR_AUTO4";
static char text_lr_autof4[12] CCM1Q_DATA_AT(text_lr_autof4) = "LR_AUTOF4";
static char text_lr_autof8[12] CCM1Q_DATA_AT(text_lr_autof8) = "LR_AUTOF8";
static char text_lr_autop2[12] CCM1Q_DATA_AT(text_lr_autop2) = "LR_AUTOP2";
static char text_lr_autop4[12] CCM1Q_DATA_AT(text_lr_autop4) = "LR_AUTOP4";
static char text_data_0x_02_2x[12] CCM1Q_DATA_AT(text_data_0x_02_2x) = "0x%02.2x";
static char text_uses_ld_ld_savings_ld_l[96] CCM1Q_DATA_AT(text_uses_ld_ld_savings_ld_l) = "\n\tuses = %ld,%ld, savings = %ld,%ld, rank=%ld, score = %ld, type = %s, length = %ld, flags = ";
CCM1Q_ZERO_SPAN(4);
static char decimal_zero_text[4] CCM1Q_DATA_AT(decimal_zero_text) = "0";
static char text_lf_alloc[12] CCM1Q_DATA_AT(text_lf_alloc) = "LF_ALLOC";
static char text_lf_moved[12] CCM1Q_DATA_AT(text_lf_moved) = "LF_MOVED";
static char text_lf_ordered[12] CCM1Q_DATA_AT(text_lf_ordered) = "LF_ORDERED";
static char text_lf_incombo[12] CCM1Q_DATA_AT(text_lf_incombo) = "LF_INCOMBO";
static char text_lf_combo[12] CCM1Q_DATA_AT(text_lf_combo) = "LF_COMBO";
static char text_lf_incommon[12] CCM1Q_DATA_AT(text_lf_incommon) = "LF_INCOMMON";
static char text_lf_common[12] CCM1Q_DATA_AT(text_lf_common) = "LF_COMMON";
static char register_assignment_flags_end[4] CCM1Q_DATA_AT(register_assignment_flags_end) = "\n";
static char text_class_sc_reg_reg_s[28] CCM1Q_DATA_AT(text_class_sc_reg_reg_s) = "\tclass = SC_REG, reg = %s";
static char text_class_sc_auto_offset_ld[32] CCM1Q_DATA_AT(text_class_sc_auto_offset_ld) = "\tclass = SC_AUTO, offset = %ld";
static char text_ss[8] CCM1Q_DATA_AT(text_ss) = "%s%s";
static char register_assignment_flag_separator[4] CCM1Q_DATA_AT(register_assignment_flag_separator) = "|";
static char text_allocating[16] CCM1Q_DATA_AT(text_allocating) = "Allocating: ";
static char text_reg_s[12] CCM1Q_DATA_AT(text_reg_s) = ", reg=%s\n";
static char text_offset_ld[16] CCM1Q_DATA_AT(text_offset_ld) = ", offset=%ld\n";
static char text_alloc_reg_scope_not_auto[28] CCM1Q_DATA_AT(text_alloc_reg_scope_not_auto) = "alloc_reg_scope - not auto";
static char text_allocfreq_null_sn[20] CCM1Q_DATA_AT(text_allocfreq_null_sn) = "allocfreq - null sn";
static char text_allocfreq_savings_0[24] CCM1Q_DATA_AT(text_allocfreq_savings_0) = "allocfreq - savings < 0";
static char text_alloc_param[12] CCM1Q_DATA_AT(text_alloc_param) = "alloc_param";
static char text_alloc_locvar[16] CCM1Q_DATA_AT(text_alloc_locvar) = "alloc_locvar";
static char text_make_lifetimes[16] CCM1Q_DATA_AT(text_make_lifetimes) = "make_lifetimes";
static char text_make_lifetimes_inv[24] CCM1Q_DATA_AT(text_make_lifetimes_inv) = "make_lifetimes - inv";
static char text_unknown_action_3[20] CCM1Q_DATA_AT(text_unknown_action_3) = "unknown action - 3";
static char text_repl_freq_bad_auto_exp[28] CCM1Q_DATA_AT(text_repl_freq_bad_auto_exp) = "repl_freq - bad auto exp";
static char text_action_index_ld_lineno_ld_na[36] CCM1Q_DATA_AT(text_action_index_ld_lineno_ld_na) = "action index=%ld, lineno=%ld, name=";
static char text_repl_auto_subvariant_not_alloc[44] CCM1Q_DATA_AT(text_repl_auto_subvariant_not_alloc) = "repl_auto - subvariant not allocated, %s%s";
static char text_action_index_ld_name[24] CCM1Q_DATA_AT(text_action_index_ld_name) = "action index=%ld, name=";
static char text_repl_auto_variant_not_allocate[40] CCM1Q_DATA_AT(text_repl_auto_variant_not_allocate) = "repl_auto - variant not allocated, %s%s";
static char text_repl_auto_bad_class[24] CCM1Q_DATA_AT(text_repl_auto_bad_class) = "repl_auto - bad class";
static char text_repl_freq_bad_ent[20] CCM1Q_DATA_AT(text_repl_freq_bad_ent) = "repl_freq - bad ent";
static char text_repl_auto_bad_optimization[32] CCM1Q_DATA_AT(text_repl_auto_bad_optimization) = "repl_auto - bad optimization";
static char text_repl_freq_bad_offset[24] CCM1Q_DATA_AT(text_repl_freq_bad_offset) = "repl_freq - bad offset";
static char text_bad_objref_list[16] CCM1Q_DATA_AT(text_bad_objref_list) = "bad objref list";
static char text_repl_local[12] CCM1Q_DATA_AT(text_repl_local) = "repl_local";
static char text_repl_param[12] CCM1Q_DATA_AT(text_repl_param) = "repl_param";
static char text_repl_param_2[16] CCM1Q_DATA_AT(text_repl_param_2) = "repl_param - 2";
static char text_gensym_0_label_index[24] CCM1Q_DATA_AT(text_gensym_0_label_index) = "gensym - 0 label index";
static char text_gnext[12] CCM1Q_DATA_AT(text_gnext) = "gnext";
static char text_missing_string[16] CCM1Q_DATA_AT(text_missing_string) = "missing string";
static char asm_negative_offset_sign[4] CCM1Q_DATA_AT(asm_negative_offset_sign) = "-";
static char asm_base_label_prefix[4] CCM1Q_DATA_AT(asm_base_label_prefix) = "_";
static char text_genasm_bad_symbol[20] CCM1Q_DATA_AT(text_genasm_bad_symbol) = "genasm - bad symbol";
static char text_genasm_bad_type[20] CCM1Q_DATA_AT(text_genasm_bad_type) = "genasm - bad type";
static char asm_marker_line_end[4] CCM1Q_DATA_AT(asm_marker_line_end) = "=\n";
static char asm_raw_marker_line_end[4] CCM1Q_DATA_AT(asm_raw_marker_line_end) = "=\n";
static char read_statement_allocation_text[12] CCM1Q_DATA_AT(read_statement_allocation_text) = "get_ian_asn";
static char read_unmasked_statement_allocation_text[12] CCM1Q_DATA_AT(read_unmasked_statement_allocation_text) = "get_ian_asn";
static char update_statement_allocation_text[12] CCM1Q_DATA_AT(update_statement_allocation_text) = "set_ian_asn";
static char text_avail_asn_no_ran[20] CCM1Q_DATA_AT(text_avail_asn_no_ran) = "avail_asn - no ran";
static char text_avail_asn[16] CCM1Q_DATA_AT(text_avail_asn) = "avail_asn";
static char maybe_uninitialized_warning[40] CCM1Q_DATA_AT(maybe_uninitialized_warning) = "\024" "'%s' may be used before initialized";
static char text_assigning_to_a_variable_declared[40] CCM1Q_DATA_AT(text_assigning_to_a_variable_declared) = "assigning to a variable declared const";
static char text_cpysnen[8] CCM1Q_DATA_AT(text_cpysnen) = "cpysnen";
static char text_bb_beg[8] CCM1Q_DATA_AT(text_bb_beg) = "bb_beg";
static char text_inserting_expression_in_bb_iexp[52] CCM1Q_DATA_AT(text_inserting_expression_in_bb_iexp) = "Inserting expression in bb_iexp_an before action ";
static char bb_iexp_an_trace_end[4] CCM1Q_DATA_AT(bb_iexp_an_trace_end) = "\n";
static char text_presented_to_bb_aen_blk[28] CCM1Q_DATA_AT(text_presented_to_bb_aen_blk) = "Presented to bb_aen_blk\n";
static char text_bb_aen_blk[12] CCM1Q_DATA_AT(text_bb_aen_blk) = "bb_aen_blk";
static char text_bb_aen_blk2[12] CCM1Q_DATA_AT(text_bb_aen_blk2) = "bb_aen_blk2";
static char text_bb_aen_blk_bad_side[24] CCM1Q_DATA_AT(text_bb_aen_blk_bad_side) = "bb_aen_blk - bad side";
static char text_bb_aen_blk_2[16] CCM1Q_DATA_AT(text_bb_aen_blk_2) = "bb_aen_blk-2";
static char text_bb_aen_blk_2_bad_side[24] CCM1Q_DATA_AT(text_bb_aen_blk_2_bad_side) = "bb_aen_blk-2 - bad side";
static char text_adding_expression_in_bb_iexp_to_a[40] CCM1Q_DATA_AT(text_adding_expression_in_bb_iexp_to_a) = "Adding expression in bb_iexp to action ";
static char bb_iexp_trace_end[4] CCM1Q_DATA_AT(bb_iexp_trace_end) = "\n";
static char text_bb_acexp[12] CCM1Q_DATA_AT(text_bb_acexp) = "bb_acexp";
static char text_bb_aopen[12] CCM1Q_DATA_AT(text_bb_aopen) = "bb_aopen";
static char text_ins_action2_unknown_action[32] CCM1Q_DATA_AT(text_ins_action2_unknown_action) = "ins_action2 - unknown action";
static char text_ins_action2_end_of_list[28] CCM1Q_DATA_AT(text_ins_action2_end_of_list) = "ins_action2 - end-of-list";
static char text_ins_action2_unknown_action_2[32] CCM1Q_DATA_AT(text_ins_action2_unknown_action_2) = "ins_action2 - unknown action";
static char text_bb_ebcc_unexpected_side[28] CCM1Q_DATA_AT(text_bb_ebcc_unexpected_side) = "bb_ebcc: unexpected side";
static char text_bb_ebcc[8] CCM1Q_DATA_AT(text_bb_ebcc) = "bb_ebcc";
static char text_bb_eret_unexpected_side[28] CCM1Q_DATA_AT(text_bb_eret_unexpected_side) = "bb_eret: unexpected side";
static char text_bb_esw_unexpected_side[24] CCM1Q_DATA_AT(text_bb_esw_unexpected_side) = "bb_esw: unexpected side";
static char text_bbc_hascode_unknown_action[32] CCM1Q_DATA_AT(text_bbc_hascode_unknown_action) = "bbc_hascode - unknown action";
static char text_bb_aire[8] CCM1Q_DATA_AT(text_bb_aire) = "bb_aire";
static char text_unknown_action_2[20] CCM1Q_DATA_AT(text_unknown_action_2) = "unknown action - 2";
static char text_restore_action_context[24] CCM1Q_DATA_AT(text_restore_action_context) = "restore_action_context";
static char text_initgen[8] CCM1Q_DATA_AT(text_initgen) = "initgen";
static char text_invalid_static_initializer[28] CCM1Q_DATA_AT(text_invalid_static_initializer) = "invalid static initializer";
static char text_bb_chgreg_type[20] CCM1Q_DATA_AT(text_bb_chgreg_type) = "bb_chgreg - type";
static char text_bb_chgreg[12] CCM1Q_DATA_AT(text_bb_chgreg) = "bb_chgreg";
static char text_bbl_split_bn[16] CCM1Q_DATA_AT(text_bbl_split_bn) = "bbl_split: bn=";
static char text_an[8] CCM1Q_DATA_AT(text_an) = ", an=";
static char bbl_split_trace_end[4] CCM1Q_DATA_AT(bbl_split_trace_end) = "\n";
static char text_bbl_ebcc_bn[16] CCM1Q_DATA_AT(text_bbl_ebcc_bn) = "bbl_ebcc: bn=";
static char text_en[8] CCM1Q_DATA_AT(text_en) = ", en=";
static char bbl_ebcc_trace_end[4] CCM1Q_DATA_AT(bbl_ebcc_trace_end) = "\n";
static char text_bbl_ebcc[12] CCM1Q_DATA_AT(text_bbl_ebcc) = "bbl_ebcc";
static char text_bbl_beg_bn[16] CCM1Q_DATA_AT(text_bbl_beg_bn) = "bbl_beg: bn=";
static char bbl_beg_trace_end[4] CCM1Q_DATA_AT(bbl_beg_trace_end) = "\n";
static char text_bbl_aexp_bn[16] CCM1Q_DATA_AT(text_bbl_aexp_bn) = "bbl_aexp: bn=";
static char text_en_2[8] CCM1Q_DATA_AT(text_en_2) = ", en=";
static char bbl_aexp_trace_end[4] CCM1Q_DATA_AT(bbl_aexp_trace_end) = "\n";
static char text_bbl_aexp[16] CCM1Q_DATA_AT(text_bbl_aexp) = "bbl_aexp";
static char truncation_warning[48] CCM1Q_DATA_AT(truncation_warning) = "\005" "%struncation possible\000\000\003%scasting to %s";
static char implicit_cast_warning[24] CCM1Q_DATA_AT(implicit_cast_warning) = "\004" "%scasting to %s";
static char text_stoo_many_arguments[24] CCM1Q_DATA_AT(text_stoo_many_arguments) = "%stoo many arguments";
static char text_has_effects_d[16] CCM1Q_DATA_AT(text_has_effects_d) = "has_effects %d";
static char text_i_only_effects_d[20] CCM1Q_DATA_AT(text_i_only_effects_d) = "i_only_effects %d";
static uint8_t str_no_function_name[4] CCM1Q_DATA_AT(str_no_function_name) = {0};
static char str_function_name_context[12] CCM1Q_DATA_AT(str_function_name_context) = "'%.32s': ";
static char text_argument_d[16] CCM1Q_DATA_AT(text_argument_d) = "argument %d: ";
static char text_sno_conversion_to_enumeration_t[36] CCM1Q_DATA_AT(text_sno_conversion_to_enumeration_t) = "%sno conversion to enumeration type";
static char text_sdifferent_pointer_types[28] CCM1Q_DATA_AT(text_sdifferent_pointer_types) = "%sdifferent pointer types";
static char text_sincompatible_type[20] CCM1Q_DATA_AT(text_sincompatible_type) = "%sincompatible type";
static char text_scasting_to_s[16] CCM1Q_DATA_AT(text_scasting_to_s) = "%scasting to %s";
static char text_sno_conversion_to_s_defined[32] CCM1Q_DATA_AT(text_sno_conversion_to_s_defined) = "%sno conversion to '%s' defined";
static char text_sinvalid_s[16] CCM1Q_DATA_AT(text_sinvalid_s) = "%sinvalid %s";
static char text_sincompatible_type_2[20] CCM1Q_DATA_AT(text_sincompatible_type_2) = "%sincompatible type";
static char text_data_const[8] CCM1Q_DATA_AT(text_data_const) = "const ";
static char text_data_volatile[12] CCM1Q_DATA_AT(text_data_volatile) = "volatile ";
static char text_pointer[8] CCM1Q_DATA_AT(text_pointer) = "pointer";
static char unknown_backend_type_name[4] CCM1Q_DATA_AT(unknown_backend_type_name) = "\077";
static char text_data_const_2[8] CCM1Q_DATA_AT(text_data_const_2) = "const ";
static char text_data_volatile_2[12] CCM1Q_DATA_AT(text_data_volatile_2) = "volatile ";
static char text_data_unsigned[12] CCM1Q_DATA_AT(text_data_unsigned) = "unsigned ";
static char text_argument_cannot_be_void[28] CCM1Q_DATA_AT(text_argument_cannot_be_void) = "argument cannot be void";
static char str_without_prototype[32] CCM1Q_DATA_AT(str_without_prototype) = "\006" "'%s': %s without prototype";
static char text_invalid_type_for_s[24] CCM1Q_DATA_AT(text_invalid_type_for_s) = "invalid type for '%s'";
static char text_cannot_divide_by_zero[24] CCM1Q_DATA_AT(text_cannot_divide_by_zero) = "cannot divide by zero";
static char text_invalid_types_for_compare[32] CCM1Q_DATA_AT(text_invalid_types_for_compare) = "invalid types for compare";
static char text_comparing_pointer_to_integer[32] CCM1Q_DATA_AT(text_comparing_pointer_to_integer) = "comparing pointer to integer";
static char text_stoo_few_arguments[24] CCM1Q_DATA_AT(text_stoo_few_arguments) = "%stoo few arguments";
static int32_t integer_kind_list[5] CCM1Q_DATA_AT(integer_kind_list) = { CCM1Q_TYPE_KIND_CHAR, CCM1Q_TYPE_KIND_SHORT, CCM1Q_TYPE_KIND_INT, CCM1Q_TYPE_KIND_LONG, 0 };
static uint32_t multiply_method_a CCM1Q_DATA_AT(multiply_method_a) = 0;
static uint32_t multiply_method_b CCM1Q_DATA_AT(multiply_method_b) = 0;
static uint8_t str_op_or[20] CCM1Q_DATA_AT(str_op_or) = {
    0x7c, 0x00, 0x00, 0x00, 0x5e, 0x00, 0x00, 0x00, 0x26, 0x00, 0x00, 0x00,
    0x3c, 0x3c, 0x00, 0x00, 0x3e, 0x3e, 0x00, 0x00,
};
static char text_shift_amount_should_be_between_0[40] CCM1Q_DATA_AT(text_shift_amount_should_be_between_0) = "shift amount should be between 0 and %d";
static char str_op_add[4] CCM1Q_DATA_AT(str_op_add) = "+";
static char str_op_mul[4] CCM1Q_DATA_AT(str_op_mul) = "*";
static char text_data_unsigned_2[12] CCM1Q_DATA_AT(text_data_unsigned_2) = "unsigned";
static char text_comparing_different_pointer_type[36] CCM1Q_DATA_AT(text_comparing_different_pointer_type) = "comparing different pointer types";
static char text_bother[8] CCM1Q_DATA_AT(text_bother) = "bother";
static char str_op_div[4] CCM1Q_DATA_AT(str_op_div) = "/";
static char str_op_mod[4] CCM1Q_DATA_AT(str_op_mod) = "%";
static char text_cannot_subtract_pointers_to_diff[44] CCM1Q_DATA_AT(text_cannot_subtract_pointers_to_diff) = "cannot subtract pointers to different types";
static char str_op_sub[4] CCM1Q_DATA_AT(str_op_sub) = "-";
static char text_incompatible_type_right_side_i[40] CCM1Q_DATA_AT(text_incompatible_type_right_side_i) = "incompatible type - right side is void";
static char text_invalid_left_side_for_assignment[36] CCM1Q_DATA_AT(text_invalid_left_side_for_assignment) = "invalid left side for assignment";
static char text_no_conversion_to_enumeration_typ[36] CCM1Q_DATA_AT(text_no_conversion_to_enumeration_typ) = "no conversion to enumeration type";
static char str_op_assign_add[4] CCM1Q_DATA_AT(str_op_assign_add) = "+";
static char str_op_assign_sub[4] CCM1Q_DATA_AT(str_op_assign_sub) = "-";
static char str_op_assign_mod[4] CCM1Q_DATA_AT(str_op_assign_mod) = "%";
static char str_op_assign_mul[4] CCM1Q_DATA_AT(str_op_assign_mul) = "*";
static char str_op_assign_div[4] CCM1Q_DATA_AT(str_op_assign_div) = "/";
static char str_op_assign_lshift[4] CCM1Q_DATA_AT(str_op_assign_lshift) = "<<";
static char str_op_assign_rshift[4] CCM1Q_DATA_AT(str_op_assign_rshift) = ">>";
static char str_op_assign_or[4] CCM1Q_DATA_AT(str_op_assign_or) = "|";
static char str_op_assign_xor[4] CCM1Q_DATA_AT(str_op_assign_xor) = "^";
static char str_op_assign_and[4] CCM1Q_DATA_AT(str_op_assign_and) = "&";
static char text_bassign[8] CCM1Q_DATA_AT(text_bassign) = "bassign";
static uint8_t str_empty_name[4] CCM1Q_DATA_AT(str_empty_name) = {0};
static char text_bcall_no_barg[16] CCM1Q_DATA_AT(text_bcall_no_barg) = "bcall - no barg";
static char str_call[8] CCM1Q_DATA_AT(str_call) = "call";
static uint8_t str_empty_name_3[4] CCM1Q_DATA_AT(str_empty_name_3) = {0};
static char text_different_structure_types_at[36] CCM1Q_DATA_AT(text_different_structure_types_at) = "different structure types at ':'";
static char text_pointers_have_different_types_at[40] CCM1Q_DATA_AT(text_pointers_have_different_types_at) = "pointers have different types at ':'";
static char text_member_pointers_have_different_t[44] CCM1Q_DATA_AT(text_member_pointers_have_different_t) = "member pointers have different types at ':'";
static char text_invalid_type_combination_at[32] CCM1Q_DATA_AT(text_invalid_type_combination_at) = "invalid type combination at ':'";
static uint32_t bitmap_bit_masks[32] CCM1Q_DATA_AT(bitmap_bit_masks) = {
    1u << 0, 1u << 1, 1u << 2, 1u << 3, 1u << 4, 1u << 5, 1u << 6, 1u << 7,
    1u << 8, 1u << 9, 1u << 10, 1u << 11, 1u << 12, 1u << 13, 1u << 14, 1u << 15,
    1u << 16, 1u << 17, 1u << 18, 1u << 19, 1u << 20, 1u << 21, 1u << 22, 1u << 23,
    1u << 24, 1u << 25, 1u << 26, 1u << 27, 1u << 28, 1u << 29, 1u << 30, 1u << 31,
};
static char text_bv_group[12] CCM1Q_DATA_AT(text_bv_group) = "bv_group";
static char text_bv_test[8] CCM1Q_DATA_AT(text_bv_test) = "bv_test";
static char text_bv_test_set[12] CCM1Q_DATA_AT(text_bv_test_set) = "bv_test_set";
static char text_bv_set[8] CCM1Q_DATA_AT(text_bv_set) = "bv_set";
static char text_bv_and_svect[16] CCM1Q_DATA_AT(text_bv_and_svect) = "bv_and - svect";
static char text_bv_and_count[16] CCM1Q_DATA_AT(text_bv_and_count) = "bv_and - count";
static char text_bv_and_dvect[16] CCM1Q_DATA_AT(text_bv_and_dvect) = "bv_and - dvect";
static char text_bv_and_svect_2[16] CCM1Q_DATA_AT(text_bv_and_svect_2) = "bv_and - svect";
static char text_bv_and_count_2[16] CCM1Q_DATA_AT(text_bv_and_count_2) = "bv_and - count";
static char text_bv_and_dvect_2[16] CCM1Q_DATA_AT(text_bv_and_dvect_2) = "bv_and - dvect";
static char text_bv_sub_svect[16] CCM1Q_DATA_AT(text_bv_sub_svect) = "bv_sub - svect";
static char text_bv_sub_count[16] CCM1Q_DATA_AT(text_bv_sub_count) = "bv_sub - count";
static char text_bv_sub_dvect[16] CCM1Q_DATA_AT(text_bv_sub_dvect) = "bv_sub - dvect";
static char text_bv_sub_svect_2[16] CCM1Q_DATA_AT(text_bv_sub_svect_2) = "bv_sub - svect";
static char text_bv_sub_count_2[16] CCM1Q_DATA_AT(text_bv_sub_count_2) = "bv_sub - count";
static char text_bv_is_sub_null_dvect[24] CCM1Q_DATA_AT(text_bv_is_sub_null_dvect) = "bv_is_sub_null - dvect";
static char text_bv_or_svect[16] CCM1Q_DATA_AT(text_bv_or_svect) = "bv_or - svect";
static char text_bv_or_count[16] CCM1Q_DATA_AT(text_bv_or_count) = "bv_or - count";
static char text_bv_or_dvect[16] CCM1Q_DATA_AT(text_bv_or_dvect) = "bv_or - dvect";
static char text_bv_is_and_null_svect[24] CCM1Q_DATA_AT(text_bv_is_and_null_svect) = "bv_is_and_null - svect";
static char text_bv_is_and_null_count[24] CCM1Q_DATA_AT(text_bv_is_and_null_count) = "bv_is_and_null - count";
static char text_bv_is_and_null_dvect[24] CCM1Q_DATA_AT(text_bv_is_and_null_dvect) = "bv_is_and_null - dvect";
static char text_bv_cpy_svect[16] CCM1Q_DATA_AT(text_bv_cpy_svect) = "bv_cpy - svect";
static char text_bv_cpy_count[16] CCM1Q_DATA_AT(text_bv_cpy_count) = "bv_cpy - count";
static char text_bv_cpy_dvect[16] CCM1Q_DATA_AT(text_bv_cpy_dvect) = "bv_cpy - dvect";
static char text_bv_cmp_svect[16] CCM1Q_DATA_AT(text_bv_cmp_svect) = "bv_cmp - svect";
static char text_bv_cmp_count[16] CCM1Q_DATA_AT(text_bv_cmp_count) = "bv_cmp - count";
static char text_bv_cmp_dvect[16] CCM1Q_DATA_AT(text_bv_cmp_dvect) = "bv_cmp - dvect";
static char unreachable_statement_warning[24] CCM1Q_DATA_AT(unreachable_statement_warning) = "\007statement not reached";
static char implicit_int_return_warning[32] CCM1Q_DATA_AT(implicit_int_return_warning) = "\017" "'%s': returning undefined int";
static char text_jump_past_initializer[24] CCM1Q_DATA_AT(text_jump_past_initializer) = "jump past initializer";
static char unreachable_case_warning[40] CCM1Q_DATA_AT(unreachable_case_warning) = "\010unreachable case value: %ld (0x%lX)";
static char no_effect_warning[16] CCM1Q_DATA_AT(no_effect_warning) = "\016" "no effect";
static char text_statement_expected_use_for_n[48] CCM1Q_DATA_AT(text_statement_expected_use_for_n) = "statement expected.  (use ; for null statement)";
static char text_statement_label_s_already_use[48] CCM1Q_DATA_AT(text_statement_label_s_already_use) = "statement label '%s' already used in function";
static char text_missing_while_for_do_stateme[40] CCM1Q_DATA_AT(text_missing_while_for_do_stateme) = "missing 'while' for 'do' statement";
static char text_goto_needs_label_identifier[32] CCM1Q_DATA_AT(text_goto_needs_label_identifier) = "goto needs label identifier";
static char text_switch_expression_must_have_inte[48] CCM1Q_DATA_AT(text_switch_expression_must_have_inte) = "switch expression must have integral type";
static char text_case_or_default_found_outside_al[48] CCM1Q_DATA_AT(text_case_or_default_found_outside_al) = "case or default found outside all switches";
static char text_more_than_dcases[32] CCM1Q_DATA_AT(text_more_than_dcases) = "more than %d cases in a switch";
static char text_case_value_must_be_a_constant_in[56] CCM1Q_DATA_AT(text_case_value_must_be_a_constant_in) = "case value must be a constant integral expression";
static char text_case_value_or_default_already_us[48] CCM1Q_DATA_AT(text_case_value_or_default_already_us) = "case value or default already used in switch";
static char text_break_found_outside_all_switches[48] CCM1Q_DATA_AT(text_break_found_outside_all_switches) = "break found outside all switches and loops";
static char text_continue_found_outside_all_loops[40] CCM1Q_DATA_AT(text_continue_found_outside_all_loops) = "continue found outside all loops";
static char text_no_closing_brace_before_end_of_s[40] CCM1Q_DATA_AT(text_no_closing_brace_before_end_of_s) = "no closing brace before end of source";
static char text_void_function_cannot_return_a_va[40] CCM1Q_DATA_AT(text_void_function_cannot_return_a_va) = "void function cannot return a value";
static char text_statement_after_s_cannot_be_d[44] CCM1Q_DATA_AT(text_statement_after_s_cannot_be_d) = "statement after '%s' cannot be declaration";
static char text_blknest[8] CCM1Q_DATA_AT(text_blknest) = "blknest";
static char keyword_if_text[4] CCM1Q_DATA_AT(keyword_if_text) = "if";
static char keyword_else_text[8] CCM1Q_DATA_AT(keyword_else_text) = "else";
static char text_data_while[8] CCM1Q_DATA_AT(text_data_while) = "while";
static char keyword_do_text[4] CCM1Q_DATA_AT(keyword_do_text) = "do";
static char keyword_for_text[4] CCM1Q_DATA_AT(keyword_for_text) = "for";
static char text_blknest_2[12] CCM1Q_DATA_AT(text_blknest_2) = "blknest 2";
static char text_data_switch[8] CCM1Q_DATA_AT(text_data_switch) = "switch";
static char text_missing_return_expression[28] CCM1Q_DATA_AT(text_missing_return_expression) = "missing return expression";
static char text_return_without_expression[28] CCM1Q_DATA_AT(text_return_without_expression) = "return without expression";
static char text_constructor_cannot_return_a_valu[36] CCM1Q_DATA_AT(text_constructor_cannot_return_a_valu) = "constructor cannot return a value";
static char text_trying_to_return_const_as_a_non[48] CCM1Q_DATA_AT(text_trying_to_return_const_as_a_non) = "trying to return const as a non-const reference";
static char text_call_to_function_s_is_ambiguo[40] CCM1Q_DATA_AT(text_call_to_function_s_is_ambiguo) = "call to function '%s' is ambiguous";
static char text_non_const_function_s_called_f[48] CCM1Q_DATA_AT(text_non_const_function_s_called_f) = "non-const function '%s' called for const object";
static char text_non_volatile_function_s_calle[56] CCM1Q_DATA_AT(text_non_volatile_function_s_calle) = "non-volatile function '%s' called for volatile object";
static char text_pure_virtual_function_s_calle[52] CCM1Q_DATA_AT(text_pure_virtual_function_s_calle) = "pure virtual function '%s' called in constructor";
static char text_insea[8] CCM1Q_DATA_AT(text_insea) = "insea";
static char implicit_object_indirection_name[8] CCM1Q_DATA_AT(implicit_object_indirection_name) = "this";
static char text_number_of_arguments_to_function_e[44] CCM1Q_DATA_AT(text_number_of_arguments_to_function_e) = "number of arguments to function exceeds %d";
static char text_number_of_candidate_functions_ex[44] CCM1Q_DATA_AT(text_number_of_candidate_functions_ex) = "number of candidate functions exceeds %d";
static char text_cxxcall_local[16] CCM1Q_DATA_AT(text_cxxcall_local) = "cxxcall - local";
static char member_call_object_parameter_name[8] CCM1Q_DATA_AT(member_call_object_parameter_name) = "this";
static char text_no_object_for_member_function[36] CCM1Q_DATA_AT(text_no_object_for_member_function) = "no object for member function '%s'";
static char text_vfcall[8] CCM1Q_DATA_AT(text_vfcall) = "vfcall";
static char text_cxxcall_scope[16] CCM1Q_DATA_AT(text_cxxcall_scope) = "cxxcall - scope";
static char text_no_match_for_function_s[32] CCM1Q_DATA_AT(text_no_match_for_function_s) = "no match for function '%s'";

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(str_is_not_accessible, text_s_is_not_accessible, 0)
CCM1Q_DATA_ALIAS(str_is_not_accessible_3, text_s_s_is_not_accessible, 0)
CCM1Q_DATA_ALIAS(str_illegal_access, text_illegal_access_declaration, 0)
CCM1Q_DATA_ALIAS(str_base_class_is_not_accessibl, text_base_class_s_is_not_accessibl, 0)
CCM1Q_DATA_ALIAS(str_not_base_member, text_s_not_a_member_of_base_class, 0)
CCM1Q_DATA_ALIAS(str_overloaded_varying_access, text_s_overloaded_with_varying_acc, 0)
CCM1Q_DATA_ALIAS(str_dfrnd, text_dfrnd, 0)
CCM1Q_DATA_ALIAS(friend_record_name, friend_record_name_storage, 0)
CCM1Q_DATA_ALIAS(str_scope_prefix, str_scope_prefix, 0)
CCM1Q_DATA_ALIAS(expression_action_sequence, expression_action_sequence, 0)
CCM1Q_DATA_ALIAS(str_starting_opt_freq, text_starting_opt_freq, 0)
CCM1Q_DATA_ALIAS(str_opt_freq_no_obj_ndx, text_opt_freq_no_obj_ndx, 0)
CCM1Q_DATA_ALIAS(str_opt_freq_bad_locvar, text_opt_freq_bad_locvar, 0)
CCM1Q_DATA_ALIAS(str_bad_objn_address, text_bad_objn_address, 0)
CCM1Q_DATA_ALIAS(str_ending_opt_freq, text_ending_opt_freq, 0)
CCM1Q_DATA_ALIAS(str_allocating, text_allocating, 0)
CCM1Q_DATA_ALIAS(str_reg, text_reg_s, 0)
CCM1Q_DATA_ALIAS(str_offset, text_offset_ld, 0)
CCM1Q_DATA_ALIAS(str_alloc_reg_scope_not_auto, text_alloc_reg_scope_not_auto, 0)
CCM1Q_DATA_ALIAS(str_allocfreq_null_sn, text_allocfreq_null_sn, 0)
CCM1Q_DATA_ALIAS(str_allocfreq_savings_0, text_allocfreq_savings_0, 0)
CCM1Q_DATA_ALIAS(str_alloc_param, text_alloc_param, 0)
CCM1Q_DATA_ALIAS(str_alloc_locvar, text_alloc_locvar, 0)
CCM1Q_DATA_ALIAS(str_make_lifetimes, text_make_lifetimes, 0)
CCM1Q_DATA_ALIAS(str_make_lifetimes_inv, text_make_lifetimes_inv, 0)
CCM1Q_DATA_ALIAS(str_unknown_action_3, text_unknown_action_3, 0)
CCM1Q_DATA_ALIAS(str_repl_freq_bad_auto_exp, text_repl_freq_bad_auto_exp, 0)
CCM1Q_DATA_ALIAS(str_action_index_lineno_na, text_action_index_ld_lineno_ld_na, 0)
CCM1Q_DATA_ALIAS(str_repl_auto_subvariant_not_alloc, text_repl_auto_subvariant_not_alloc, 0)
CCM1Q_DATA_ALIAS(str_action_index_name, text_action_index_ld_name, 0)
CCM1Q_DATA_ALIAS(str_repl_auto_variant_not_allocate, text_repl_auto_variant_not_allocate, 0)
CCM1Q_DATA_ALIAS(str_repl_auto_bad_class, text_repl_auto_bad_class, 0)
CCM1Q_DATA_ALIAS(str_repl_freq_bad_ent, text_repl_freq_bad_ent, 0)
CCM1Q_DATA_ALIAS(str_repl_auto_bad_optimization, text_repl_auto_bad_optimization, 0)
CCM1Q_DATA_ALIAS(str_repl_freq_bad_offset, text_repl_freq_bad_offset, 0)
CCM1Q_DATA_ALIAS(str_bad_objref_list, text_bad_objref_list, 0)
CCM1Q_DATA_ALIAS(str_repl_local, text_repl_local, 0)
CCM1Q_DATA_ALIAS(str_repl_param, text_repl_param, 0)
CCM1Q_DATA_ALIAS(str_repl_param_2, text_repl_param_2, 0)
CCM1Q_DATA_ALIAS(zero_generated_label_error, text_gensym_0_label_index, 0)
CCM1Q_DATA_ALIAS(str_gnext, text_gnext, 0)
CCM1Q_DATA_ALIAS(str_missing_string, text_missing_string, 0)
CCM1Q_DATA_ALIAS(asm_negative_offset_sign, asm_negative_offset_sign, 0)
CCM1Q_DATA_ALIAS(asm_base_label_prefix, asm_base_label_prefix, 0)
CCM1Q_DATA_ALIAS(str_genasm_bad_symbol, text_genasm_bad_symbol, 0)
CCM1Q_DATA_ALIAS(str_genasm_bad_type, text_genasm_bad_type, 0)
CCM1Q_DATA_ALIAS(asm_marker_line_end, asm_marker_line_end, 0)
CCM1Q_DATA_ALIAS(asm_raw_marker_line_end, asm_raw_marker_line_end, 0)
CCM1Q_DATA_ALIAS(read_statement_allocation_message, read_statement_allocation_text, 0)
CCM1Q_DATA_ALIAS(read_unmasked_statement_allocation_message, read_unmasked_statement_allocation_text, 0)
CCM1Q_DATA_ALIAS(update_statement_allocation_message, update_statement_allocation_text, 0)
CCM1Q_DATA_ALIAS(str_avail_asn_no_ran, text_avail_asn_no_ran, 0)
CCM1Q_DATA_ALIAS(str_avail_asn, text_avail_asn, 0)
CCM1Q_DATA_ALIAS(str_assigning_to_a_variable_declared, text_assigning_to_a_variable_declared, 0)
CCM1Q_DATA_ALIAS(str_cpysnen, text_cpysnen, 0)
CCM1Q_DATA_ALIAS(str_bb_beg, text_bb_beg, 0)
CCM1Q_DATA_ALIAS(str_inserting_expression_in_bb_iexp, text_inserting_expression_in_bb_iexp, 0)
CCM1Q_DATA_ALIAS(bb_iexp_an_trace_end, bb_iexp_an_trace_end, 0)
CCM1Q_DATA_ALIAS(str_presented_to_bb_aen_blk, text_presented_to_bb_aen_blk, 0)
CCM1Q_DATA_ALIAS(str_bb_aen_blk, text_bb_aen_blk, 0)
CCM1Q_DATA_ALIAS(str_bb_aen_blk2, text_bb_aen_blk2, 0)
CCM1Q_DATA_ALIAS(str_bb_aen_blk_bad_side, text_bb_aen_blk_bad_side, 0)
CCM1Q_DATA_ALIAS(str_bb_aen_blk_2, text_bb_aen_blk_2, 0)
CCM1Q_DATA_ALIAS(str_bb_aen_blk_2_bad_side, text_bb_aen_blk_2_bad_side, 0)
CCM1Q_DATA_ALIAS(str_adding_expression_in_bb_iexp_to_a, text_adding_expression_in_bb_iexp_to_a, 0)
CCM1Q_DATA_ALIAS(bb_iexp_trace_end, bb_iexp_trace_end, 0)
CCM1Q_DATA_ALIAS(str_bb_acexp, text_bb_acexp, 0)
CCM1Q_DATA_ALIAS(str_bb_aopen, text_bb_aopen, 0)
CCM1Q_DATA_ALIAS(str_ins_action2_unknown_action, text_ins_action2_unknown_action, 0)
CCM1Q_DATA_ALIAS(str_ins_action2_end_of_list, text_ins_action2_end_of_list, 0)
CCM1Q_DATA_ALIAS(str_ins_action2_unknown_action_3, text_ins_action2_unknown_action_2, 0)
CCM1Q_DATA_ALIAS(str_bb_ebcc_unexpected_side, text_bb_ebcc_unexpected_side, 0)
CCM1Q_DATA_ALIAS(str_bb_ebcc, text_bb_ebcc, 0)
CCM1Q_DATA_ALIAS(str_bb_eret_unexpected_side, text_bb_eret_unexpected_side, 0)
CCM1Q_DATA_ALIAS(str_bb_esw_unexpected_side, text_bb_esw_unexpected_side, 0)
CCM1Q_DATA_ALIAS(str_bbc_hascode_unknown_action, text_bbc_hascode_unknown_action, 0)
CCM1Q_DATA_ALIAS(str_bb_aire, text_bb_aire, 0)
CCM1Q_DATA_ALIAS(str_unknown_action_2, text_unknown_action_2, 0)
CCM1Q_DATA_ALIAS(str_restore_action_context, text_restore_action_context, 0)
CCM1Q_DATA_ALIAS(str_initgen, text_initgen, 0)
CCM1Q_DATA_ALIAS(str_invalid_static_initializer_2, text_invalid_static_initializer, 0)
CCM1Q_DATA_ALIAS(str_bb_chgreg_type, text_bb_chgreg_type, 0)
CCM1Q_DATA_ALIAS(str_bb_chgreg, text_bb_chgreg, 0)
CCM1Q_DATA_ALIAS(str_bbl_split_bn, text_bbl_split_bn, 0)
CCM1Q_DATA_ALIAS(str_an, text_an, 0)
CCM1Q_DATA_ALIAS(bbl_split_trace_end, bbl_split_trace_end, 0)
CCM1Q_DATA_ALIAS(str_bbl_ebcc_bn, text_bbl_ebcc_bn, 0)
CCM1Q_DATA_ALIAS(str_en, text_en, 0)
CCM1Q_DATA_ALIAS(bbl_ebcc_trace_end, bbl_ebcc_trace_end, 0)
CCM1Q_DATA_ALIAS(str_bbl_ebcc, text_bbl_ebcc, 0)
CCM1Q_DATA_ALIAS(str_bbl_beg_bn, text_bbl_beg_bn, 0)
CCM1Q_DATA_ALIAS(bbl_beg_trace_end, bbl_beg_trace_end, 0)
CCM1Q_DATA_ALIAS(str_bbl_aexp_bn, text_bbl_aexp_bn, 0)
CCM1Q_DATA_ALIAS(str_en_3, text_en_2, 0)
CCM1Q_DATA_ALIAS(bbl_aexp_trace_end, bbl_aexp_trace_end, 0)
CCM1Q_DATA_ALIAS(str_bbl_aexp, text_bbl_aexp, 0)
CCM1Q_DATA_ALIAS(truncation_warning, truncation_warning, 0)
CCM1Q_DATA_ALIAS(implicit_cast_warning, implicit_cast_warning, 0)
CCM1Q_DATA_ALIAS(str_too_many_arguments, text_stoo_many_arguments, 0)
CCM1Q_DATA_ALIAS(str_has_effects, text_has_effects_d, 0)
CCM1Q_DATA_ALIAS(str_i_only_effects, text_i_only_effects_d, 0)
CCM1Q_DATA_ALIAS(str_no_function_name, str_no_function_name, 0)
CCM1Q_DATA_ALIAS(str_function_name_context, str_function_name_context, 0)
CCM1Q_DATA_ALIAS(str_argument, text_argument_d, 0)
CCM1Q_DATA_ALIAS(str_no_conversion_to_enumeration_t, text_sno_conversion_to_enumeration_t, 0)
CCM1Q_DATA_ALIAS(str_different_pointer_types, text_sdifferent_pointer_types, 0)
CCM1Q_DATA_ALIAS(str_incompatible_type, text_sincompatible_type, 0)
CCM1Q_DATA_ALIAS(str_casting_to, text_scasting_to_s, 0)
CCM1Q_DATA_ALIAS(str_no_conversion_to_defined, text_sno_conversion_to_s_defined, 0)
CCM1Q_DATA_ALIAS(str_invalid, text_sinvalid_s, 0)
CCM1Q_DATA_ALIAS(str_incompatible_type_3, text_sincompatible_type_2, 0)
CCM1Q_DATA_ALIAS(str_const_2, text_data_const, 0)
CCM1Q_DATA_ALIAS(str_volatile_2, text_data_volatile, 0)
CCM1Q_DATA_ALIAS(str_pointer, text_pointer, 0)
CCM1Q_DATA_ALIAS(unknown_backend_type_name, unknown_backend_type_name, 0)
CCM1Q_DATA_ALIAS(str_const_4, text_data_const_2, 0)
CCM1Q_DATA_ALIAS(str_volatile_4, text_data_volatile_2, 0)
CCM1Q_DATA_ALIAS(str_unsigned_2, text_data_unsigned, 0)
CCM1Q_DATA_ALIAS(str_argument_cannot_be_void, text_argument_cannot_be_void, 0)
CCM1Q_DATA_ALIAS(str_without_prototype, str_without_prototype, 0)
CCM1Q_DATA_ALIAS(str_invalid_type_for, text_invalid_type_for_s, 0)
CCM1Q_DATA_ALIAS(str_cannot_divide_by_zero, text_cannot_divide_by_zero, 0)
CCM1Q_DATA_ALIAS(str_invalid_types_for_compare, text_invalid_types_for_compare, 0)
CCM1Q_DATA_ALIAS(str_comparing_pointer_to_integer, text_comparing_pointer_to_integer, 0)
CCM1Q_DATA_ALIAS(str_too_few_arguments, text_stoo_few_arguments, 0)
CCM1Q_DATA_ALIAS(integer_kind_list, integer_kind_list, 0)
CCM1Q_DATA_ALIAS(multiply_method_a, multiply_method_a, 0)
CCM1Q_DATA_ALIAS(multiply_method_b, multiply_method_b, 0)
CCM1Q_DATA_ALIAS(str_op_or, str_op_or, 0)
CCM1Q_DATA_ALIAS(str_op_xor, str_op_or, 4)
CCM1Q_DATA_ALIAS(str_op_and, str_op_or, 8)
CCM1Q_DATA_ALIAS(str_op_lshift, str_op_or, 12)
CCM1Q_DATA_ALIAS(str_op_rshift, str_op_or, 16)
CCM1Q_DATA_ALIAS(str_shift_amount_should_be_between_0, text_shift_amount_should_be_between_0, 0)
CCM1Q_DATA_ALIAS(str_op_add, str_op_add, 0)
CCM1Q_DATA_ALIAS(str_op_mul, str_op_mul, 0)
CCM1Q_DATA_ALIAS(str_unsigned_4, text_data_unsigned_2, 0)
CCM1Q_DATA_ALIAS(str_comparing_different_pointer_type, text_comparing_different_pointer_type, 0)
CCM1Q_DATA_ALIAS(s_bother, text_bother, 0)
CCM1Q_DATA_ALIAS(str_op_div, str_op_div, 0)
CCM1Q_DATA_ALIAS(str_op_mod, str_op_mod, 0)
CCM1Q_DATA_ALIAS(str_cannot_subtract_pointers_to_diff, text_cannot_subtract_pointers_to_diff, 0)
CCM1Q_DATA_ALIAS(str_op_sub, str_op_sub, 0)
CCM1Q_DATA_ALIAS(str_incompatible_type_right_side_i, text_incompatible_type_right_side_i, 0)
CCM1Q_DATA_ALIAS(str_invalid_left_side_for_assignment, text_invalid_left_side_for_assignment, 0)
CCM1Q_DATA_ALIAS(str_no_conversion_to_enumeration_typ, text_no_conversion_to_enumeration_typ, 0)
CCM1Q_DATA_ALIAS(str_op_assign_add, str_op_assign_add, 0)
CCM1Q_DATA_ALIAS(str_op_assign_sub, str_op_assign_sub, 0)
CCM1Q_DATA_ALIAS(str_op_assign_mod, str_op_assign_mod, 0)
CCM1Q_DATA_ALIAS(str_op_assign_mul, str_op_assign_mul, 0)
CCM1Q_DATA_ALIAS(str_op_assign_div, str_op_assign_div, 0)
CCM1Q_DATA_ALIAS(str_op_assign_lshift, str_op_assign_lshift, 0)
CCM1Q_DATA_ALIAS(str_op_assign_rshift, str_op_assign_rshift, 0)
CCM1Q_DATA_ALIAS(str_op_assign_or, str_op_assign_or, 0)
CCM1Q_DATA_ALIAS(str_op_assign_xor, str_op_assign_xor, 0)
CCM1Q_DATA_ALIAS(str_op_assign_and, str_op_assign_and, 0)
CCM1Q_DATA_ALIAS(str_bassign, text_bassign, 0)
CCM1Q_DATA_ALIAS(str_empty_name, str_empty_name, 0)
CCM1Q_DATA_ALIAS(str_bcall_no_barg, text_bcall_no_barg, 0)
CCM1Q_DATA_ALIAS(str_call, str_call, 0)
CCM1Q_DATA_ALIAS(str_empty_name_3, str_empty_name_3, 0)
CCM1Q_DATA_ALIAS(str_different_structure_types_at, text_different_structure_types_at, 0)
CCM1Q_DATA_ALIAS(str_pointers_have_different_types_at, text_pointers_have_different_types_at, 0)
CCM1Q_DATA_ALIAS(str_member_pointers_have_different_t, text_member_pointers_have_different_t, 0)
CCM1Q_DATA_ALIAS(str_invalid_type_combination_at, text_invalid_type_combination_at, 0)
CCM1Q_DATA_ALIAS(bitmap_bit_masks, bitmap_bit_masks, 0)
CCM1Q_DATA_ALIAS(str_bv_test, text_bv_test, 0)
CCM1Q_DATA_ALIAS(invalid_bitmap_index, text_bv_test_set, 0)
CCM1Q_DATA_ALIAS(str_bv_set, text_bv_set, 0)
CCM1Q_DATA_ALIAS(str_bv_and_svect, text_bv_and_svect, 0)
CCM1Q_DATA_ALIAS(str_bv_and_count, text_bv_and_count, 0)
CCM1Q_DATA_ALIAS(str_bv_and_dvect, text_bv_and_dvect, 0)
CCM1Q_DATA_ALIAS(str_bv_and_svect_3, text_bv_and_svect_2, 0)
CCM1Q_DATA_ALIAS(str_bv_and_count_3, text_bv_and_count_2, 0)
CCM1Q_DATA_ALIAS(str_bv_and_dvect_3, text_bv_and_dvect_2, 0)
CCM1Q_DATA_ALIAS(str_bv_sub_svect, text_bv_sub_svect, 0)
CCM1Q_DATA_ALIAS(str_bv_sub_count, text_bv_sub_count, 0)
CCM1Q_DATA_ALIAS(str_bv_sub_dvect, text_bv_sub_dvect, 0)
CCM1Q_DATA_ALIAS(str_bv_sub_svect_3, text_bv_sub_svect_2, 0)
CCM1Q_DATA_ALIAS(str_bv_sub_count_3, text_bv_sub_count_2, 0)
CCM1Q_DATA_ALIAS(str_bv_is_sub_null_dvect, text_bv_is_sub_null_dvect, 0)
CCM1Q_DATA_ALIAS(str_bv_or_svect, text_bv_or_svect, 0)
CCM1Q_DATA_ALIAS(str_bv_or_count, text_bv_or_count, 0)
CCM1Q_DATA_ALIAS(str_bv_or_dvect, text_bv_or_dvect, 0)
CCM1Q_DATA_ALIAS(str_bv_is_and_null_svect, text_bv_is_and_null_svect, 0)
CCM1Q_DATA_ALIAS(str_bv_is_and_null_count, text_bv_is_and_null_count, 0)
CCM1Q_DATA_ALIAS(str_bv_is_and_null_dvect, text_bv_is_and_null_dvect, 0)
CCM1Q_DATA_ALIAS(str_bv_cpy_svect, text_bv_cpy_svect, 0)
CCM1Q_DATA_ALIAS(str_bv_cpy_count, text_bv_cpy_count, 0)
CCM1Q_DATA_ALIAS(str_bv_cpy_dvect, text_bv_cpy_dvect, 0)
CCM1Q_DATA_ALIAS(str_bv_cmp_svect, text_bv_cmp_svect, 0)
CCM1Q_DATA_ALIAS(str_bv_cmp_count, text_bv_cmp_count, 0)
CCM1Q_DATA_ALIAS(str_bv_cmp_dvect, text_bv_cmp_dvect, 0)
CCM1Q_DATA_ALIAS(unreachable_statement_warning, unreachable_statement_warning, 0)
CCM1Q_DATA_ALIAS(implicit_int_return_warning, implicit_int_return_warning, 0)
CCM1Q_DATA_ALIAS(str_jump_past_initializer, text_jump_past_initializer, 0)
CCM1Q_DATA_ALIAS(unreachable_case_warning, unreachable_case_warning, 0)
CCM1Q_DATA_ALIAS(no_effect_warning, no_effect_warning, 0)
CCM1Q_DATA_ALIAS(str_statement_expected_use_for_n, text_statement_expected_use_for_n, 0)
CCM1Q_DATA_ALIAS(str_statement_label_already_use, text_statement_label_s_already_use, 0)
CCM1Q_DATA_ALIAS(str_missing_while_for_do_stateme, text_missing_while_for_do_stateme, 0)
CCM1Q_DATA_ALIAS(str_goto_needs_label_identifier, text_goto_needs_label_identifier, 0)
CCM1Q_DATA_ALIAS(str_switch_expression_must_have_inte, text_switch_expression_must_have_inte, 0)
CCM1Q_DATA_ALIAS(str_case_or_default_found_outside_al, text_case_or_default_found_outside_al, 0)
CCM1Q_DATA_ALIAS(str_case_value_must_be_a_constant_in, text_case_value_must_be_a_constant_in, 0)
CCM1Q_DATA_ALIAS(str_case_value_or_default_already_us, text_case_value_or_default_already_us, 0)
CCM1Q_DATA_ALIAS(str_break_found_outside_all_switches, text_break_found_outside_all_switches, 0)
CCM1Q_DATA_ALIAS(str_continue_found_outside_all_loops, text_continue_found_outside_all_loops, 0)
CCM1Q_DATA_ALIAS(str_no_closing_brace_before_end_of_s, text_no_closing_brace_before_end_of_s, 0)
CCM1Q_DATA_ALIAS(str_void_function_cannot_return_a_va, text_void_function_cannot_return_a_va, 0)
CCM1Q_DATA_ALIAS(str_statement_after_cannot_be_d, text_statement_after_s_cannot_be_d, 0)
CCM1Q_DATA_ALIAS(str_blknest, text_blknest, 0)
CCM1Q_DATA_ALIAS(keyword_if_text, keyword_if_text, 0)
CCM1Q_DATA_ALIAS(keyword_else_text, keyword_else_text, 0)
CCM1Q_DATA_ALIAS(str_while, text_data_while, 0)
CCM1Q_DATA_ALIAS(keyword_do_text, keyword_do_text, 0)
CCM1Q_DATA_ALIAS(keyword_for_text, keyword_for_text, 0)
CCM1Q_DATA_ALIAS(str_blknest_2, text_blknest_2, 0)
CCM1Q_DATA_ALIAS(str_switch, text_data_switch, 0)
CCM1Q_DATA_ALIAS(str_missing_return_expression, text_missing_return_expression, 0)
CCM1Q_DATA_ALIAS(str_return_without_expression, text_return_without_expression, 0)
CCM1Q_DATA_ALIAS(str_constructor_cannot_return_a_valu, text_constructor_cannot_return_a_valu, 0)
CCM1Q_DATA_ALIAS(str_trying_to_return_const_as_a_non, text_trying_to_return_const_as_a_non, 0)
CCM1Q_DATA_ALIAS(str_call_to_function_is_ambiguo, text_call_to_function_s_is_ambiguo, 0)
CCM1Q_DATA_ALIAS(str_non_const_function_called_f, text_non_const_function_s_called_f, 0)
CCM1Q_DATA_ALIAS(str_non_volatile_function_calle, text_non_volatile_function_s_calle, 0)
CCM1Q_DATA_ALIAS(str_pure_virtual_function_calle, text_pure_virtual_function_s_calle, 0)
CCM1Q_DATA_ALIAS(str_insea, text_insea, 0)
CCM1Q_DATA_ALIAS(implicit_object_indirection_name, implicit_object_indirection_name, 0)
CCM1Q_DATA_ALIAS(str_number_of_arguments_to_function_e, text_number_of_arguments_to_function_e, 0)
CCM1Q_DATA_ALIAS(str_number_of_candidate_functions_ex, text_number_of_candidate_functions_ex, 0)
CCM1Q_DATA_ALIAS(str_cxxcall_local, text_cxxcall_local, 0)
CCM1Q_DATA_ALIAS(member_call_object_parameter_name, member_call_object_parameter_name, 0)
CCM1Q_DATA_ALIAS(str_no_object_for_member_function, text_no_object_for_member_function, 0)
CCM1Q_DATA_ALIAS(str_vfcall_2, text_vfcall, 0)
CCM1Q_DATA_ALIAS(str_cxxcall_scope, text_cxxcall_scope, 0)
CCM1Q_DATA_ALIAS(str_no_match_for_function, text_no_match_for_function_s, 0)
