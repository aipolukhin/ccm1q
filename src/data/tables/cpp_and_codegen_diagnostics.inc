/* C++ diagnostics and instruction selection traces. */

static char text_s_inaccessible_base_of_previ[48] CCM1Q_DATA_AT(text_s_inaccessible_base_of_previ) = "'%s' inaccessible; base of previous base";
static char text_name_missing_from_base_class_lis[40] CCM1Q_DATA_AT(text_name_missing_from_base_class_lis) = "name missing from base class list";
static char text_function_member_s_already_def[40] CCM1Q_DATA_AT(text_function_member_s_already_def) = "function member '%s' already defined";
static char text_operator[16] CCM1Q_DATA_AT(text_operator) = "operator=";
static char text_constructor_has_argument_of_its_o[48] CCM1Q_DATA_AT(text_constructor_has_argument_of_its_o) = "constructor has argument of its own class type";
static char text_s_redefined_after_use_in_clas[48] CCM1Q_DATA_AT(text_s_redefined_after_use_in_clas) = "'%s' redefined after use in class declaration";
static char text_multiple_access_specifier_for_ba[44] CCM1Q_DATA_AT(text_multiple_access_specifier_for_ba) = "multiple access specifier for base class";
static char text_base_class_name_expected[28] CCM1Q_DATA_AT(text_base_class_name_expected) = "base class name expected";
static char text_invalid_base_class_name[24] CCM1Q_DATA_AT(text_invalid_base_class_name) = "invalid base class name";
static char text_union_cannot_be_base_class[28] CCM1Q_DATA_AT(text_union_cannot_be_base_class) = "union cannot be base class";
static char anonymous_base_record_name_storage[4] CCM1Q_DATA_AT(anonymous_base_record_name_storage) = {0};
static char text_constructor_destructor_cannot_be[48] CCM1Q_DATA_AT(text_constructor_destructor_cannot_be) = "constructor/destructor cannot be const/volatile";
static char text_constructor_cannot_be_virtual[32] CCM1Q_DATA_AT(text_constructor_cannot_be_virtual) = "constructor cannot be virtual";
static char text_destructor_cannot_be_declared_wi[48] CCM1Q_DATA_AT(text_destructor_cannot_be_declared_wi) = "destructor cannot be declared with arguments";
static char text_tag_name_mismatch_for_destructor[36] CCM1Q_DATA_AT(text_tag_name_mismatch_for_destructor) = "tag name mismatch for destructor";
static char text_function_hides_type_name_s[32] CCM1Q_DATA_AT(text_function_hides_type_name_s) = "function hides type name '%s'";
static char text_constructor_destructor_cannot_be_2[40] CCM1Q_DATA_AT(text_constructor_destructor_cannot_be_2) = "constructor/destructor cannot be static";
static char text_operator_new_delete_cannot_be_vi[40] CCM1Q_DATA_AT(text_operator_new_delete_cannot_be_vi) = "operator new/delete cannot be virtual";
static char str_global_friend_prefix[4] CCM1Q_DATA_AT(str_global_friend_prefix) = "::";
static char text_friend_member_function_s_not_d[40] CCM1Q_DATA_AT(text_friend_member_function_s_not_d) = "friend member function '%s' not defined";
static char str_special_member_delimiter[4] CCM1Q_DATA_AT(str_special_member_delimiter) = "\077";
static char str_destructor_delimiter[4] CCM1Q_DATA_AT(str_destructor_delimiter) = "~";
static char str_pure_specifier_zero[4] CCM1Q_DATA_AT(str_pure_specifier_zero) = "0";
static char text_invalid_pure_virtual_specifier[32] CCM1Q_DATA_AT(text_invalid_pure_virtual_specifier) = "invalid pure virtual specifier";
static char text_pure_specifier_used_for_nonvirtu[44] CCM1Q_DATA_AT(text_pure_specifier_used_for_nonvirtu) = "pure specifier used for nonvirtual function";
static char text_friend_function_s_redefined[32] CCM1Q_DATA_AT(text_friend_function_s_redefined) = "friend function '%s' redefined";
static char text_member_function_for_local_class_m[56] CCM1Q_DATA_AT(text_member_function_for_local_class_m) = "member function for local class must be defined inline";
static char text_specified_tmptr_single_but_tmp[60] CCM1Q_DATA_AT(text_specified_tmptr_single_but_tmp) = "specified -Tmptr=single but -Tmptr=virtual needed for '%s'";
static char text_specified_tmptr_single_but_tmp_2[60] CCM1Q_DATA_AT(text_specified_tmptr_single_but_tmp_2) = "specified -Tmptr=single but -Tmptr=multiple needed for '%s'";
static char text_specified_tmptr_multiple_but_t[64] CCM1Q_DATA_AT(text_specified_tmptr_multiple_but_t) = "specified -Tmptr=multiple but -Tmptr=virtual needed for '%s'";
static char text_maxbases[12] CCM1Q_DATA_AT(text_maxbases) = "maxbases";
static char text_bcloff[8] CCM1Q_DATA_AT(text_bcloff) = "bcloff";
static char text_bcloff_2[8] CCM1Q_DATA_AT(text_bcloff_2) = "bcloff";
static char text_bcl_off_virtual_base_offset_pro[44] CCM1Q_DATA_AT(text_bcl_off_virtual_base_offset_pro) = "bcl_off: virtual base offset problems: %ld";
static char text_vbp_set[8] CCM1Q_DATA_AT(text_vbp_set) = "vbp_set";
static char frame_size_exceeds_short_link_warning_storage[40] CCM1Q_DATA_AT(frame_size_exceeds_short_link_warning_storage) =
    "\037" "function used over 32767 stack bytes";
static char saved_register_label_prefix[4] CCM1Q_DATA_AT(saved_register_label_prefix) = "_r_";
static char text_stk_2[12] CCM1Q_DATA_AT(text_stk_2) = "\t.STK\t+2\n";
static char text_fmovem_x[12] CCM1Q_DATA_AT(text_fmovem_x) = "\tFMOVEM.X ";
static char text_a7[8] CCM1Q_DATA_AT(text_a7) = ",-(A7)\n";
static char text_movem_l[12] CCM1Q_DATA_AT(text_movem_l) = "\tMOVEM.L\t";
static char text_a7_2[8] CCM1Q_DATA_AT(text_a7_2) = ",-(A7)\n";
static char text_fmovem_x_2[12] CCM1Q_DATA_AT(text_fmovem_x_2) = "\tFMOVEM.X ";
static char text_a7_4[8] CCM1Q_DATA_AT(text_a7_4) = ",-(A7)\n";
static char saved_d0_export_format_text[8] CCM1Q_DATA_AT(saved_d0_export_format_text) = "%s%s%s\n";
static char saved_d0_reservation_format_text[12] CCM1Q_DATA_AT(saved_d0_reservation_format_text) = "%s%s%s4\n";
static char text_move_w_d0_s_s[20] CCM1Q_DATA_AT(text_move_w_d0_s_s) = "\tMOVE.W\tD0,%s%s\n";
static char text_link[8] CCM1Q_DATA_AT(text_link) = "\tLINK";
static char frame_internal_label_prefix[4] CCM1Q_DATA_AT(frame_internal_label_prefix) = ".L";
static char text_a6[8] CCM1Q_DATA_AT(text_a6) = "\tA6,#";
static char text_move_l_a6_a7_move_l_a7_a6[32] CCM1Q_DATA_AT(text_move_l_a6_a7_move_l_a7_a6) = "\tMOVE.L\tA6,-(A7)\n\tMOVE.L\tA7,A6\n";
static char negative_frame_offset_anchor_equate_text[12] CCM1Q_DATA_AT(negative_frame_offset_anchor_equate_text) = "_998\t=\t%%\n";
static char text_subq_l_s_a7[16] CCM1Q_DATA_AT(text_subq_l_s_a7) = "\tSUBQ.L\t#%s,A7\n";
static char text_lea_s_a7_a7[20] CCM1Q_DATA_AT(text_lea_s_a7_a7) = "\tLEA\t-%s(A7),A7\n";
static char text_sub_l_s_a7[16] CCM1Q_DATA_AT(text_sub_l_s_a7) = "\tSUB.L\t#%s,A7\n";
static char stack_directive_anchor_equate_text[12] CCM1Q_DATA_AT(stack_directive_anchor_equate_text) = "_999\t=\t%%\n";
static char text_stk_999[16] CCM1Q_DATA_AT(text_stk_999) = "\n!\t.STK\t_999\n=\n";
static char text_move_w_d0_s_s_2[20] CCM1Q_DATA_AT(text_move_w_d0_s_s_2) = "\tMOVE.W\tD0,%s%s+2\n";
static char text_fmovem_x_a7[20] CCM1Q_DATA_AT(text_fmovem_x_a7) = "\tFMOVEM.X (A7)+,";
static char text_movem_l_a7[16] CCM1Q_DATA_AT(text_movem_l_a7) = "\tMOVEM.L\t(A7)+,";
static char text_fmovem_x_a7_2[20] CCM1Q_DATA_AT(text_fmovem_x_a7_2) = "\tFMOVEM.X (A7)+,";
static char text_unlk_a6[12] CCM1Q_DATA_AT(text_unlk_a6) = "\tUNLK\tA6\n";
static char text_addq_l_s_a7[16] CCM1Q_DATA_AT(text_addq_l_s_a7) = "\tADDQ.L\t#%s,A7\n";
static char text_lea_s_a7_a7_2[16] CCM1Q_DATA_AT(text_lea_s_a7_a7_2) = "\tLEA\t%s(A7),A7\n";
static char text_add_l_s_a7[16] CCM1Q_DATA_AT(text_add_l_s_a7) = "\tADD.L\t#%s,A7\n";
static char text_rte[8] CCM1Q_DATA_AT(text_rte) = "\tRTE\n";
static char text_rtd_s[12] CCM1Q_DATA_AT(text_rtd_s) = "\tRTD\t#%s\n";
static char text_endfrm[8] CCM1Q_DATA_AT(text_endfrm) = "endfrm";
static char text_endfrm_bad_ret[20] CCM1Q_DATA_AT(text_endfrm_bad_ret) = "endfrm - bad ret";
static char text_move_l_a7_a0[20] CCM1Q_DATA_AT(text_move_l_a7_a0) = "\tMOVE.L\t%(A7),A0\n";
static char text_move_l_a7_a0_2[20] CCM1Q_DATA_AT(text_move_l_a7_a0_2) = "\tMOVE.L\t(A7)+,A0\n";
static char text_addq_l_s_a7_2[16] CCM1Q_DATA_AT(text_addq_l_s_a7_2) = "\tADDQ.L\t#%s,A7\n";
static char text_lea_s_a7_a7_4[16] CCM1Q_DATA_AT(text_lea_s_a7_a7_4) = "\tLEA\t%s(A7),A7\n";
static char text_add_l_s_a7_2[16] CCM1Q_DATA_AT(text_add_l_s_a7_2) = "\tADD.L\t#%s,A7\n";
static char text_stk_0[12] CCM1Q_DATA_AT(text_stk_0) = "\t.STK\t0\n";
static char text_jmp_a0[12] CCM1Q_DATA_AT(text_jmp_a0) = "\tJMP\t(A0)\n";
static char text_rts[8] CCM1Q_DATA_AT(text_rts) = "\tRTS\n";
static char branch_always_name[4] CCM1Q_DATA_AT(branch_always_name) = "RA";
static char fp_branch_prefix[4] CCM1Q_DATA_AT(fp_branch_prefix) = "\tFB";
static char branch_prefix[4] CCM1Q_DATA_AT(branch_prefix) = "\tB";
static char text_offmode[8] CCM1Q_DATA_AT(text_offmode) = "offmode";
static char text_t_gror_1[12] CCM1Q_DATA_AT(text_t_gror_1) = "t_gror - 1";
static char text_ror_b_d_s[16] CCM1Q_DATA_AT(text_ror_b_d_s) = "\tROR.B\t#%d,%s\n";
static char text_ro_c_w_d_s[16] CCM1Q_DATA_AT(text_ro_c_w_d_s) = "\tRO%c.W\t#%d,%s\n";
static char text_swap_s[12] CCM1Q_DATA_AT(text_swap_s) = "\tSWAP\t%s\n";
static char text_ro_c_l_d_s[16] CCM1Q_DATA_AT(text_ro_c_l_d_s) = "\tRO%c.L\t#%d,%s\n";
static char text_t_gror_2[12] CCM1Q_DATA_AT(text_t_gror_2) = "t_gror - 2";
static char text_ext_w_s[12] CCM1Q_DATA_AT(text_ext_w_s) = "\tEXT.W\t%s\n";
static char text_and_w_0x_ff_s[20] CCM1Q_DATA_AT(text_and_w_0x_ff_s) = "\tAND.W\t#0xFF,%s\n";
static char text_ext_l_s[12] CCM1Q_DATA_AT(text_ext_l_s) = "\tEXT.L\t%s\n";
static char text_and_w_0x_ffff_s[20] CCM1Q_DATA_AT(text_and_w_0x_ffff_s) = "\tAND.W\t#0xFFFF,%s\n";
static char text_t_gdirect[12] CCM1Q_DATA_AT(text_t_gdirect) = "t_gdirect";
static char text_switch_range_too_large_for_force[40] CCM1Q_DATA_AT(text_switch_range_too_large_for_force) = "Switch range too large for force_direct";
static char text_add_c_s_s[16] CCM1Q_DATA_AT(text_add_c_s_s) = "\tADD.%c\t%s,%s\n";
static char text_add_c_s_s_2[16] CCM1Q_DATA_AT(text_add_c_s_s_2) = "\tADD.%c\t%s,%s\n";
static char text_move_c_s_pc_s_c_s[28] CCM1Q_DATA_AT(text_move_c_s_pc_s_c_s) = "\tMOVE.%c\t_%s(PC,%s.%c),%s\n";
static char text_move_c_s_pc_s_c_d_s[32] CCM1Q_DATA_AT(text_move_c_s_pc_s_c_d_s) = "\tMOVE.%c\t_%s(PC,%s.%c*%d),%s\n";
static char text_jmp_s_pc_s_c[20] CCM1Q_DATA_AT(text_jmp_s_pc_s_c) = "\tJMP\t_%s(PC,%s.%c)\n";
static char long_data_directive_text[8] CCM1Q_DATA_AT(long_data_directive_text) = "DC.L";
static char word_data_directive_text[8] CCM1Q_DATA_AT(word_data_directive_text) = "DC.W";
static char dc_byte_text[8] CCM1Q_DATA_AT(dc_byte_text) = "DC.B";
static char dc_word_text[8] CCM1Q_DATA_AT(dc_word_text) = "DC.W";
static char dc_long_text[8] CCM1Q_DATA_AT(dc_long_text) = "DC.L";
static char text_t_gsdirect[12] CCM1Q_DATA_AT(text_t_gsdirect) = "t_gsdirect";
static char text_move_l_s[16] CCM1Q_DATA_AT(text_move_l_s) = "\tMOVE.L\t#_%s-";
static char text_s_d_s[12] CCM1Q_DATA_AT(text_s_d_s) = "_%s-%d,%s\n";
static char text_move_l_0x_l_x_s[20] CCM1Q_DATA_AT(text_move_l_0x_l_x_s) = "\tMOVE.L\t#0x%lX,%s\n";
static char text_s_addq_l_d_s[20] CCM1Q_DATA_AT(text_s_addq_l_d_s) = "_%s\tADDQ.L\t#%d,%s\n";
static char text_s_cmp_c_s_pc_s_l_s[28] CCM1Q_DATA_AT(text_s_cmp_c_s_pc_s_l_s) = "_%s\tCMP.%c\t_%s(PC,%s.L),%s\n";
static char text_dbls_s_s[16] CCM1Q_DATA_AT(text_dbls_s_s) = "\tDBLS\t%s,_%s\n";
static char text_bne_s[12] CCM1Q_DATA_AT(text_bne_s) = "\tBNE\t_%s\n";
static char text_tmpselect_0x_l_x[16] CCM1Q_DATA_AT(text_tmpselect_0x_l_x) = "tmpselect 0x%lX";
static char text_tmpreg[8] CCM1Q_DATA_AT(text_tmpreg) = "tmpreg";
static char text_noside[8] CCM1Q_DATA_AT(text_noside) = "noside";
static char text_codexp[8] CCM1Q_DATA_AT(text_codexp) = "codexp";
static SdsSwitchCostRow switch_cost_rows_data[] CCM1Q_DATA_AT(switch_cost_rows_data) = {
    {
        .narrow_size_threshold = 255, .narrow_time_threshold = 255,
        .short_shift = {1, 1}, .long_shift = {2, 2},
        .key = {3, 3}, .subtract_base = {2, 1},
        .linear_setup_space = 1, .direct_setup = {7, 7}, .direct_entry_space = 1,
        .run_setup_space = 1, .binary_setup_space = 2, .binary_empty_time = 6,
        .offset_setup = {13, 5}, .offset_reserved = 3,
        .offset_pair_time = 3, .offset_entry_space = 1,
    },
    {
        .narrow_size_threshold = 3, .narrow_time_threshold = 3,
        .short_shift = {1, 1}, .long_shift = {2, 2},
        .key = {3, 3}, .subtract_base = {2, 1},
        .linear_setup_space = 1, .direct_setup = {5, 5}, .direct_entry_space = 1,
        .run_setup_space = 1, .binary_setup_space = 2, .binary_empty_time = 6,
        .offset_setup = {13, 5}, .offset_reserved = 3,
        .offset_pair_time = 3, .offset_entry_space = 1,
    },
    {
        .narrow_size_threshold = 3, .narrow_time_threshold = 3,
        .short_shift = {1, 1}, .long_shift = {2, 2},
        .key = {4, 4}, .subtract_base = {3, 2},
        .linear_setup_space = 1, .direct_setup = {5, 5}, .direct_entry_space = 1,
        .run_setup_space = 1, .binary_setup_space = 2, .binary_empty_time = 8,
        .offset_setup = {13, 5}, .offset_reserved = 3,
        .offset_pair_time = 3, .offset_entry_space = 1,
    },
};
CCM1Q_ZERO_SPAN(4);
static SdsCostPair register_cost_thresholds[] CCM1Q_DATA_AT(register_cost_thresholds) = {
    {8, 36}, {5, 28},
    {8, 36}, {5, 28},
    {8, 40}, {5, 32},
    {8, 186}, {5, 123},
    {8, 192}, {5, 129},
    {8, 36}, {5, 28},
    {8, 40}, {5, 32},
    {0, 0}, {0, 0},
    {4, 24}, {1, 16},
    {4, 24}, {1, 16},
    {4, 24}, {1, 16},
    {4, 128}, {1, 65},
    {4, 128}, {1, 65},
    {4, 24}, {1, 16},
    {4, 24}, {1, 16},
    {0, 0}, {0, 0},
    {10, 36}, {7, 28},
    {10, 36}, {7, 28},
    {10, 36}, {7, 28},
    {8, 32}, {5, 24},
};
static uint8_t expression_spill_cost[8] CCM1Q_DATA_AT(expression_spill_cost) = { 0x06, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00 };
static uint32_t operand_cost_by_class_storage[35] CCM1Q_DATA_AT(operand_cost_by_class_storage) = {
    2, 9, 2, 9, 2, 0x0000000b, 2, 0x0000001a,
    2, 0x0000001a, 4, 0x00000015, 4, 0x00000019, 0, 0,
    2, 9, 2, 9, 2, 0x0000000b, 2, 0x0000001a,
    2, 0x0000001a, 4, 0x00000015, 4, 0x00000019, 0, 0,
    4, 8, 4,
};
static uint32_t branch_size_mode CCM1Q_DATA_AT(branch_size_mode) = 4;
static int32_t occurrence_weight_scales[4] CCM1Q_DATA_AT(occurrence_weight_scales) = {
    4, 8, 2, 4,
};
static uint32_t unary_primary_cost_increment_storage CCM1Q_DATA_AT(unary_primary_cost_increment_storage) = 1;
static uint32_t unary_secondary_cost_increment_storage CCM1Q_DATA_AT(unary_secondary_cost_increment_storage) = 1;
static char text_crunch_en[12] CCM1Q_DATA_AT(text_crunch_en) = "crunch( en=";
static char text_wantpl_0x_l_x_flags_0x_x_jump[68] CCM1Q_DATA_AT(text_wantpl_0x_l_x_flags_0x_x_jump) = ", wantpl=0x%lX, flags=0x%X, jumpp=0x%lX, pop=0x%X, ppls=0x%lX )\n";
static char text_crunch_notcrunched[24] CCM1Q_DATA_AT(text_crunch_notcrunched) = "crunch - notcrunched";
static char text_bad_non_register_return[24] CCM1Q_DATA_AT(text_bad_non_register_return) = "bad non-register return";
static char text_bad_non_register_return_value[32] CCM1Q_DATA_AT(text_bad_non_register_return_value) = "bad non-register return value";
static char text_crunch_no_barg[20] CCM1Q_DATA_AT(text_crunch_no_barg) = "crunch - no barg";
static char text_stk_s[12] CCM1Q_DATA_AT(text_stk_s) = "\t.STK\t-%s\n";
static char text_eqmark_found_in_tree[24] CCM1Q_DATA_AT(text_eqmark_found_in_tree) = "EQMARK found in tree";
static char str_empty_selected_jump[4] CCM1Q_DATA_AT(str_empty_selected_jump) = {0};
static char str_empty_inverted_jump[4] CCM1Q_DATA_AT(str_empty_inverted_jump) = {0};
static char str_empty_second_operand_jump[4] CCM1Q_DATA_AT(str_empty_second_operand_jump) = {0};
static char str_empty_always_jump[4] CCM1Q_DATA_AT(str_empty_always_jump) = {0};
static char str_empty_inverted_jump_2[4] CCM1Q_DATA_AT(str_empty_inverted_jump_2) = {0};
static char str_empty_join_jump[4] CCM1Q_DATA_AT(str_empty_join_jump) = {0};
static char text_crunch_d[12] CCM1Q_DATA_AT(text_crunch_d) = "crunch: %d";
static char text_crunch[8] CCM1Q_DATA_AT(text_crunch) = "crunch";
static char text_ctor_initializer_valid_only_for_c[44] CCM1Q_DATA_AT(text_ctor_initializer_valid_only_for_c) = "ctor-initializer valid only for constructor";
static char text_identifier_expected[20] CCM1Q_DATA_AT(text_identifier_expected) = "identifier expected";
static char text_undefined_member_base_s[28] CCM1Q_DATA_AT(text_undefined_member_base_s) = "undefined member/base '%s'";
static char text_member_base_initializer_s_is_a[44] CCM1Q_DATA_AT(text_member_base_initializer_s_is_a) = "member/base initializer '%s' is ambiguous";
static char text_invalid_member_s_for_initiali[36] CCM1Q_DATA_AT(text_invalid_member_s_for_initiali) = "invalid member '%s' for initializer";
static char text_invalid_base_class_s_for_init[40] CCM1Q_DATA_AT(text_invalid_base_class_s_for_init) = "invalid base class '%s' for initializer";
static char text_too_many_arguments_for_member_in[44] CCM1Q_DATA_AT(text_too_many_arguments_for_member_in) = "too many arguments for member initializer";
static char text_temporary_needed_to_initialize_m[44] CCM1Q_DATA_AT(text_temporary_needed_to_initialize_m) = "temporary needed to initialize member '%s'";
static char text_ctinit[8] CCM1Q_DATA_AT(text_ctinit) = "ctinit";
static char text_virtual_base_initializer_for_abs[52] CCM1Q_DATA_AT(text_virtual_base_initializer_for_abs) = "virtual base initializer for abstract class '%s'";
static char text_ctinit_2[8] CCM1Q_DATA_AT(text_ctinit_2) = "ctinit";
static char text_ctorbgn[8] CCM1Q_DATA_AT(text_ctorbgn) = "ctorbgn";
static char text_cannot_use_initializer_with_a[40] CCM1Q_DATA_AT(text_cannot_use_initializer_with_a) = "cannot use () initializer with array";
static char text_constructor_conversion_ambiguity[44] CCM1Q_DATA_AT(text_constructor_conversion_ambiguity) = "constructor/conversion ambiguity for '%s'";
static char text_no_constructor_defined_for_class[40] CCM1Q_DATA_AT(text_no_constructor_defined_for_class) = "no constructor defined for class '%s'";
static char text_no_copy_constructors_for_s_ac[56] CCM1Q_DATA_AT(text_no_copy_constructors_for_s_ac) = "no copy constructors for '%s' accept const arguments";
static char text_requires_constructor[24] CCM1Q_DATA_AT(text_requires_constructor) = " requires constructor";
static char text_must_be_initialized[24] CCM1Q_DATA_AT(text_must_be_initialized) = " must be initialized";
static char text_virtual_base_s_s[20] CCM1Q_DATA_AT(text_virtual_base_s_s) = "virtual base '%s'%s";
static char text_base_class_s_s[20] CCM1Q_DATA_AT(text_base_class_s_s) = "base class '%s'%s";
static char text_member_class_object_s_s[28] CCM1Q_DATA_AT(text_member_class_object_s_s) = "member class object '%s'%s";
static char text_constructor_for_member_s_inac[44] CCM1Q_DATA_AT(text_constructor_for_member_s_inac) = "constructor for member '%s' inaccessible";
static char text_const_member_s_s[20] CCM1Q_DATA_AT(text_const_member_s_s) = "const member '%s'%s";
static char text_reference_member_s_s[24] CCM1Q_DATA_AT(text_reference_member_s_s) = "reference member '%s'%s";
static char text_ctdsub[8] CCM1Q_DATA_AT(text_ctdsub) = "ctdsub";
static char text_no_default_constructor_defined_f[48] CCM1Q_DATA_AT(text_no_default_constructor_defined_f) = "no default constructor defined for class '%s'";
static char text_assignment_operator[20] CCM1Q_DATA_AT(text_assignment_operator) = "assignment operator";
static char text_copy_constructor[20] CCM1Q_DATA_AT(text_copy_constructor) = "copy constructor";
static char text_can_t_generate_s_for_const_s[44] CCM1Q_DATA_AT(text_can_t_generate_s_for_const_s) = "can't generate %s for const '%s' objects";
static char text_assignment_operator_2[20] CCM1Q_DATA_AT(text_assignment_operator_2) = "assignment operator";
static char text_copy_constructor_2[20] CCM1Q_DATA_AT(text_copy_constructor_2) = "copy constructor";
static char text_can_t_generate_s_for_member_s[36] CCM1Q_DATA_AT(text_can_t_generate_s_for_member_s) = "can't generate %s for member '%s'";
static char text_cpysub[8] CCM1Q_DATA_AT(text_cpysub) = "cpysub";
static char text_cpysub_2[8] CCM1Q_DATA_AT(text_cpysub_2) = "cpysub";
static char text_assignment_operator_4[20] CCM1Q_DATA_AT(text_assignment_operator_4) = "assignment operator";
static char text_copy_constructor_4[20] CCM1Q_DATA_AT(text_copy_constructor_4) = "copy constructor";
static char text_s_for_class_s_is_not_accessi[36] CCM1Q_DATA_AT(text_s_for_class_s_is_not_accessi) = "%s for class '%s' is not accessible";
static char text_too_many_symbols[20] CCM1Q_DATA_AT(text_too_many_symbols) = "too many symbols";
static char text_too_many_expression_nodes[28] CCM1Q_DATA_AT(text_too_many_expression_nodes) = "too many expression nodes";
static char text_too_many_type_parts[20] CCM1Q_DATA_AT(text_too_many_type_parts) = "too many type parts";
static char text_too_many_block_parts[24] CCM1Q_DATA_AT(text_too_many_block_parts) = "too many block parts";
static char text_too_many_function_pragmas[28] CCM1Q_DATA_AT(text_too_many_function_pragmas) = "too many function pragmas";
static char text_too_many_action_parts[24] CCM1Q_DATA_AT(text_too_many_action_parts) = "too many action parts";
static char text_too_many_preds[16] CCM1Q_DATA_AT(text_too_many_preds) = "too many preds";
static char text_too_many_bvchunk[20] CCM1Q_DATA_AT(text_too_many_bvchunk) = "too many bvchunk";
static char text_too_many_loops[16] CCM1Q_DATA_AT(text_too_many_loops) = "too many loops";
static char text_too_many_members[20] CCM1Q_DATA_AT(text_too_many_members) = "too many members";
static char text_too_many_objects[20] CCM1Q_DATA_AT(text_too_many_objects) = "too many objects";
static char text_too_many_objrefs[20] CCM1Q_DATA_AT(text_too_many_objrefs) = "too many objrefs";
static char text_too_many_indexes[20] CCM1Q_DATA_AT(text_too_many_indexes) = "too many indexes";
static char text_too_many_assigns[20] CCM1Q_DATA_AT(text_too_many_assigns) = "too many assigns";
static char text_too_many_tail_merges[24] CCM1Q_DATA_AT(text_too_many_tail_merges) = "too many tail merges";
static char text_not_followed_by_identifier[32] CCM1Q_DATA_AT(text_not_followed_by_identifier) = ":: not followed by identifier";
static char text_type_s_already_defined[32] CCM1Q_DATA_AT(text_type_s_already_defined) = "type '%s' already defined";
static char text_cannot_instantiate_abstract_clas[40] CCM1Q_DATA_AT(text_cannot_instantiate_abstract_clas) = "cannot instantiate abstract class";
static char text_parameter_list_not_sufficiently_d[48] CCM1Q_DATA_AT(text_parameter_list_not_sufficiently_d) = "parameter list not sufficiently different";
static char text_function_differs_only_in_return_t[40] CCM1Q_DATA_AT(text_function_differs_only_in_return_t) = "function differs only in return type";
static char text_conversion_function_cannot_have_a[48] CCM1Q_DATA_AT(text_conversion_function_cannot_have_a) = "conversion function cannot have arguments";
static char text_conversion_function_cannot_have_r[48] CCM1Q_DATA_AT(text_conversion_function_cannot_have_r) = "conversion function cannot have return type";
static char text_maximum_number_of_class_qualifie[48] CCM1Q_DATA_AT(text_maximum_number_of_class_qualifie) = "maximum number of class qualifiers exceeded";
static char text_illegal_use_of_auto_or_parameter[40] CCM1Q_DATA_AT(text_illegal_use_of_auto_or_parameter) = "illegal use of auto or parameter '%s'";
static char language_linkage_count CCM1Q_DATA_AT(language_linkage_count) = 2;
CCM1Q_ZERO_SPAN(7);
static const void * language_linkage_names[2] CCM1Q_DATA_AT(language_linkage_names) = { language_linkage_spellings_data, c_linkage_spelling_data };
static char language_linkage_spellings[8] CCM1Q_DATA_AT(language_linkage_spellings) = "C++\000C";
static char text_invalid_type_name_s_before[36] CCM1Q_DATA_AT(text_invalid_type_name_s_before) = "invalid type name '%s' before ::";
static char text_constructor_destructor_must_be_f[40] CCM1Q_DATA_AT(text_constructor_destructor_must_be_f) = "constructor/destructor must be function";
static char text_constructor_destructor_cannot_ha[48] CCM1Q_DATA_AT(text_constructor_destructor_cannot_ha) = "constructor/destructor cannot have return type";
static char text_illegal_use_of_complement_operat[36] CCM1Q_DATA_AT(text_illegal_use_of_complement_operat) = "illegal use of complement operator";
static char text_undefined_member_s[24] CCM1Q_DATA_AT(text_undefined_member_s) = "undefined member '%s'";
static char member_definition_object_parameter_name[8] CCM1Q_DATA_AT(member_definition_object_parameter_name) = "this";
static char text_s_not_static_or_function_memb[36] CCM1Q_DATA_AT(text_s_not_static_or_function_memb) = "'%s' not static or function member";
static char text_invalid_storage_class_for_member[44] CCM1Q_DATA_AT(text_invalid_storage_class_for_member) = "invalid storage class for member definition";
static char text_static_members_can_be_defined_on[52] CCM1Q_DATA_AT(text_static_members_can_be_defined_on) = "static members can be defined only in global scope";
static char text_tag_not_found_for_typd[24] CCM1Q_DATA_AT(text_tag_not_found_for_typd) = "tag not found for typd";
static char anonymous_typedef_tag_prefix[4] CCM1Q_DATA_AT(anonymous_typedef_tag_prefix) = "%";
static char text_operator_function_cannot_have_de[48] CCM1Q_DATA_AT(text_operator_function_cannot_have_de) = "operator function cannot have default arguments";
static char text_function_s_already_declared_w[48] CCM1Q_DATA_AT(text_function_s_already_declared_w) = "function '%s' already declared with C linkage";
static char str_hidden_this_merge[8] CCM1Q_DATA_AT(str_hidden_this_merge) = "this";
static char text_redefinition_of_default_argument[36] CCM1Q_DATA_AT(text_redefinition_of_default_argument) = "redefinition of default argument";
static char text_default_argument_not_at_end_of_l[36] CCM1Q_DATA_AT(text_default_argument_not_at_end_of_l) = "default argument not at end of list";
static char str_hidden_this_cleanup[8] CCM1Q_DATA_AT(str_hidden_this_cleanup) = "this";
static char text_member_reference_s_s_is_amb[40] CCM1Q_DATA_AT(text_member_reference_s_s_is_amb) = "member reference '%s::%s' is ambiguous";
static char text_base_class_reference_s_s_is[44] CCM1Q_DATA_AT(text_base_class_reference_s_s_is) = "base class reference '%s::%s' is ambiguous";
static char text_missing[12] CCM1Q_DATA_AT(text_missing) = "missing '<'";
static char text_template_declarations_not_proces[40] CCM1Q_DATA_AT(text_template_declarations_not_proces) = "template declarations not processed yet";
static uint32_t cxx_simple_cast_token_count CCM1Q_DATA_AT(cxx_simple_cast_token_count) = 9;
CCM1Q_ZERO_SPAN(4);
static uint8_t cxx_simple_cast_tokens[16] CCM1Q_DATA_AT(cxx_simple_cast_tokens) = {
    TOKEN_KEYWORD_CHAR, TOKEN_KEYWORD_DOUBLE, TOKEN_KEYWORD_FLOAT,
    TOKEN_KEYWORD_INT, TOKEN_KEYWORD_LONG, TOKEN_KEYWORD_SHORT,
    TOKEN_KEYWORD_SIGNED, TOKEN_KEYWORD_UNSIGNED, TOKEN_KEYWORD_VOID,
};
static uint8_t cxx_simple_cast_type_kinds[16] CCM1Q_DATA_AT(cxx_simple_cast_type_kinds) = {
    CCM1Q_TYPE_KIND_CHAR | CCM1Q_TYPE_IMPLICIT_SIGNEDNESS,
    CCM1Q_TYPE_KIND_DOUBLE, CCM1Q_TYPE_KIND_FLOAT,
    CCM1Q_TYPE_KIND_INT | CCM1Q_TYPE_IMPLICIT_SIGNEDNESS,
    CCM1Q_TYPE_KIND_LONG | CCM1Q_TYPE_IMPLICIT_SIGNEDNESS,
    CCM1Q_TYPE_KIND_SHORT | CCM1Q_TYPE_IMPLICIT_SIGNEDNESS,
    CCM1Q_TYPE_KIND_INT, CCM1Q_TYPE_KIND_INT | CCM1Q_TYPE_UNSIGNED, CCM1Q_TYPE_KIND_VOID,
};
static char text_sincompatible_type_for_referenc[40] CCM1Q_DATA_AT(text_sincompatible_type_for_referenc) = "%sincompatible type for reference";
static char text_invalid_pointer_comparison[32] CCM1Q_DATA_AT(text_invalid_pointer_comparison) = "invalid pointer comparison";
static char text_sincompatible_pointer_types[32] CCM1Q_DATA_AT(text_sincompatible_pointer_types) = "%sincompatible pointer types";
static char text_invalid_member_pointer_compariso[40] CCM1Q_DATA_AT(text_invalid_member_pointer_compariso) = "invalid member pointer comparison";
static char text_illegal_member_pointer_conversio[36] CCM1Q_DATA_AT(text_illegal_member_pointer_conversio) = "illegal member pointer conversion";
static char text_cpythis[8] CCM1Q_DATA_AT(text_cpythis) = "cpythis";
static char text_init[8] CCM1Q_DATA_AT(text_init) = "init:";
static char reference_wrapper_tag_name_storage[4] CCM1Q_DATA_AT(reference_wrapper_tag_name_storage) = {0};
static char reference_wrapper_end_name_storage[4] CCM1Q_DATA_AT(reference_wrapper_end_name_storage) = {0};
static char text_sconstructor_conversion_ambigui[44] CCM1Q_DATA_AT(text_sconstructor_conversion_ambigui) = "%sconstructor/conversion ambiguity for '%s'";
static char temporary_reference_name_storage[4] CCM1Q_DATA_AT(temporary_reference_name_storage) = {0};
static char text_too_many_arguments_for_simple_ty[48] CCM1Q_DATA_AT(text_too_many_arguments_for_simple_ty) = "too many arguments for simple type conversion";
static char text_sincompatible_function_pointers[36] CCM1Q_DATA_AT(text_sincompatible_function_pointers) = "%sincompatible function pointers";
static char text_cannot_resolve_cast_of_overloade[48] CCM1Q_DATA_AT(text_cannot_resolve_cast_of_overloade) = "cannot resolve cast of overloaded function '%s'";
static char text_cannot_convert_virtual_base_to_d[48] CCM1Q_DATA_AT(text_cannot_convert_virtual_base_to_d) = "cannot convert virtual base to derived class";
static char text_cxxcast_base[16] CCM1Q_DATA_AT(text_cxxcast_base) = "cxxcast: base";
static char text_scannot_use_static_member_funct[44] CCM1Q_DATA_AT(text_scannot_use_static_member_funct) = "%scannot use static member function address";
static char text_scannot_take_address_of_destruc[36] CCM1Q_DATA_AT(text_scannot_take_address_of_destruc) = "%scannot take address of destructor";
static char text_scannot_use_nonstatic_member_fu[48] CCM1Q_DATA_AT(text_scannot_use_nonstatic_member_fu) = "%scannot use nonstatic member function address";
static char text_cxxfptr[8] CCM1Q_DATA_AT(text_cxxfptr) = "cxxfptr";
static char text_inappropriate_use_of_address_of_t[52] CCM1Q_DATA_AT(text_inappropriate_use_of_address_of_t) = "inappropriate use of address of temporary object";
static char str_main_symbol[8] CCM1Q_DATA_AT(str_main_symbol) = "main";
static char text_cannot_call_or_take_address_of[40] CCM1Q_DATA_AT(text_cannot_call_or_take_address_of) = "cannot call or take address of 'main'";
static char text_cxaddr[8] CCM1Q_DATA_AT(text_cxaddr) = "cxaddr";
static char text_returning_reference_to_temporary[36] CCM1Q_DATA_AT(text_returning_reference_to_temporary) = "returning reference to temporary";
static char text_returning_reference_to_auto[28] CCM1Q_DATA_AT(text_returning_reference_to_auto) = "returning reference to auto";
static char text_qualified_name_exceeds_255_chara[40] CCM1Q_DATA_AT(text_qualified_name_exceeds_255_chara) = "qualified name exceeds 255 characters";
static char str_qualified_friend_separator[4] CCM1Q_DATA_AT(str_qualified_friend_separator) = "::";
static char text_bldmcql_s[12] CCM1Q_DATA_AT(text_bldmcql_s) = "bldmcql: %s";
static char text_qualified_name_exceeds_255_chara_2[40] CCM1Q_DATA_AT(text_qualified_name_exceeds_255_chara_2) = "qualified name exceeds 255 characters";
static char str_class_scope_separator[4] CCM1Q_DATA_AT(str_class_scope_separator) = "::";
static char text_getibclacc[12] CCM1Q_DATA_AT(text_getibclacc) = "getibclacc";
static char str_hidden_this_parameter[8] CCM1Q_DATA_AT(str_hidden_this_parameter) = "this";
static char str_hidden_this_index[8] CCM1Q_DATA_AT(str_hidden_this_index) = "this";
static char text_vlookup[8] CCM1Q_DATA_AT(text_vlookup) = "vlookup";
static char implicit_object_lookup_name[8] CCM1Q_DATA_AT(implicit_object_lookup_name) = "this";
static char encoded_argument_object_name[12] CCM1Q_DATA_AT(encoded_argument_object_name) = "this";
static char cxx_cast_start_tokens CCM1Q_DATA_AT(cxx_cast_start_tokens) = 0x45;
static char text_jnrsvw_95_f_q_z_l[23] CCM1Q_DATA_AT(text_jnrsvw_95_f_q_z_l) = "JNRSVW^_95F`qZ]L";
static char cxx_builtin_type_tokens CCM1Q_DATA_AT(cxx_builtin_type_tokens) = 0x45;
static char text_jnrsvw_2[15] CCM1Q_DATA_AT(text_jnrsvw_2) = "JNRSVW^_";
static char cxx_noninitializer_prefix_tokens CCM1Q_DATA_AT(cxx_noninitializer_prefix_tokens) = 0x42;
static char text_q_flmst_tyz[15] CCM1Q_DATA_AT(text_q_flmst_tyz) = "qFLMstTYZ\\]~`";
static char text_rmvid[8] CCM1Q_DATA_AT(text_rmvid) = "rmvid";
static char text_vlget[8] CCM1Q_DATA_AT(text_vlget) = "vlget";
static char text_vlput[8] CCM1Q_DATA_AT(text_vlput) = "vlput";
static char text_vlspl[8] CCM1Q_DATA_AT(text_vlspl) = "vlspl";
static char text_ungetstok[12] CCM1Q_DATA_AT(text_ungetstok) = "ungetstok";
static char text_addstok[12] CCM1Q_DATA_AT(text_addstok) = "addstok";
static char unused_value_warning[44] CCM1Q_DATA_AT(unused_value_warning) = "\024" "'%s' is assigned a value that is not used";
static char text_deadcode_removal[20] CCM1Q_DATA_AT(text_deadcode_removal) = "deadcode removal: ";
static char newline_text[8] CCM1Q_DATA_AT(newline_text) = "\n";
static char text_identifier_s_redefined[32] CCM1Q_DATA_AT(text_identifier_s_redefined) = "identifier '%s' redefined";
static char text_inconsistent_linkage_for_s[32] CCM1Q_DATA_AT(text_inconsistent_linkage_for_s) = "inconsistent linkage for '%s'";
static char text_inline_applies_only_to_functio[40] CCM1Q_DATA_AT(text_inline_applies_only_to_functio) = "'inline' applies only to functions";
static char text_operator_applies_only_to_funct[40] CCM1Q_DATA_AT(text_operator_applies_only_to_funct) = "'operator' applies only to functions";
static char text_member_s_redefined[24] CCM1Q_DATA_AT(text_member_s_redefined) = "member '%s' redefined";
static char text_type_mismatch_on_s[24] CCM1Q_DATA_AT(text_type_mismatch_on_s) = "type mismatch on '%s'";
static char text_file_scope_identifiers_cannot_be[40] CCM1Q_DATA_AT(text_file_scope_identifiers_cannot_be) = "file scope identifiers cannot be auto";
static char text_register_storage_class_invalid[32] CCM1Q_DATA_AT(text_register_storage_class_invalid) = "register storage class invalid";
static char text_global_register_not_defined_on_c[48] CCM1Q_DATA_AT(text_global_register_not_defined_on_c) = "global register not defined on command line";
static char text_global_register_of_invalid_type[32] CCM1Q_DATA_AT(text_global_register_of_invalid_type) = "global register of invalid type";
static char text_cannot_declare_functions_in_data[48] CCM1Q_DATA_AT(text_cannot_declare_functions_in_data) = "cannot declare functions in data definition";
static char text_cannot_declare_one_function_insi[48] CCM1Q_DATA_AT(text_cannot_declare_one_function_insi) = "cannot declare one function inside another";
static char text_using_previous_type_for_s[32] CCM1Q_DATA_AT(text_using_previous_type_for_s) = "using previous type for '%s'";
static char text_s_valid_only_inside_class[32] CCM1Q_DATA_AT(text_s_valid_only_inside_class) = "'%s' valid only inside class";
static char text_missing_initializer_for_const[40] CCM1Q_DATA_AT(text_missing_initializer_for_const) = "missing initializer for const '%s'";
static char text_reference_must_be_initialized[32] CCM1Q_DATA_AT(text_reference_must_be_initialized) = "reference must be initialized";
static char text_name_missing_for_declaration[32] CCM1Q_DATA_AT(text_name_missing_for_declaration) = "name missing for declaration";
static char text_invalid_enum_value[20] CCM1Q_DATA_AT(text_invalid_enum_value) = "invalid enum value";
static uint8_t register_grouping_keys_initialized_storage CCM1Q_DATA_AT(register_grouping_keys_initialized_storage) = 0;
CCM1Q_ZERO_SPAN(3);
static char text_fcnargmrg_no_barg1[24] CCM1Q_DATA_AT(text_fcnargmrg_no_barg1) = "fcnargmrg - no barg1";
static char text_fcnargmrg_no_barg2[24] CCM1Q_DATA_AT(text_fcnargmrg_no_barg2) = "fcnargmrg - no barg2";
static char text_fcnargmrg_xxx_cbp[20] CCM1Q_DATA_AT(text_fcnargmrg_xxx_cbp) = "fcnargmrg - xxxCBp";
static char text_fcnargmrg_bad_category[28] CCM1Q_DATA_AT(text_fcnargmrg_bad_category) = "fcnargmrg - bad category";
static char text_fcnargtyp_no_barg1[24] CCM1Q_DATA_AT(text_fcnargtyp_no_barg1) = "fcnargtyp - no barg1";
static char text_fcnargtyp_no_barg2[24] CCM1Q_DATA_AT(text_fcnargtyp_no_barg2) = "fcnargtyp - no barg2";
static char text_fcnargtyp_xxx_cbp[20] CCM1Q_DATA_AT(text_fcnargtyp_xxx_cbp) = "fcnargtyp - xxxCBp";
static char text_fcnargtyp_bad_category[28] CCM1Q_DATA_AT(text_fcnargtyp_bad_category) = "fcnargtyp - bad category";
static char text_virtual[8] CCM1Q_DATA_AT(text_virtual) = "virtual";
static char text_friend[8] CCM1Q_DATA_AT(text_friend) = "friend";
static char text_templates_must_be_declared_globa[36] CCM1Q_DATA_AT(text_templates_must_be_declared_globa) = "templates must be declared globally";
static char text_skipping_garbage[20] CCM1Q_DATA_AT(text_skipping_garbage) = "skipping garbage";
static char text_missing_explicit_argument_list[32] CCM1Q_DATA_AT(text_missing_explicit_argument_list) = "missing explicit argument list";
static char text_extern_function_cannot_be_inl[40] CCM1Q_DATA_AT(text_extern_function_cannot_be_inl) = "'extern' function cannot be 'inline'";
static char text_function_declared_both_extern_an[44] CCM1Q_DATA_AT(text_function_declared_both_extern_an) = "function declared both extern and static";
static char text_local_static_function_declaratio[36] CCM1Q_DATA_AT(text_local_static_function_declaratio) = "local static function declaration";
static char text_initializer_invalid_for_extern[32] CCM1Q_DATA_AT(text_initializer_invalid_for_extern) = "initializer invalid for extern";
static char text_invalid_type_declaration[28] CCM1Q_DATA_AT(text_invalid_type_declaration) = "invalid type declaration";
static char text_static_extern_must_apply_to_obje[36] CCM1Q_DATA_AT(text_static_extern_must_apply_to_obje) = "static/extern must apply to object";
static char text_cannot_use_initializer_with_a_2[44] CCM1Q_DATA_AT(text_cannot_use_initializer_with_a_2) = "cannot use () initializer with aggregate";
static char anonymous_name_a[4] CCM1Q_DATA_AT(anonymous_name_a) = {0};
static char anonymous_name_b[4] CCM1Q_DATA_AT(anonymous_name_b) = {0};
static char anonymous_name_c[4] CCM1Q_DATA_AT(anonymous_name_c) = {0};
static char text_invalid_enum_list[20] CCM1Q_DATA_AT(text_invalid_enum_list) = "invalid enum list";
static char text_enum_values_overflowed[24] CCM1Q_DATA_AT(text_enum_values_overflowed) = "enum values overflowed";
static char text_missing_enum_member_after_comma[36] CCM1Q_DATA_AT(text_missing_enum_member_after_comma) = "missing enum member after comma";
static char text_type_declaration_nested_too_deep[36] CCM1Q_DATA_AT(text_type_declaration_nested_too_deep) = "type declaration nested too deep";
static char implicit_object_parameter_name[8] CCM1Q_DATA_AT(implicit_object_parameter_name) = "this";
static char text_array_of_references_not_allowed[32] CCM1Q_DATA_AT(text_array_of_references_not_allowed) = "array of references not allowed";
static char text_pointer_to_reference_not_allowed[36] CCM1Q_DATA_AT(text_pointer_to_reference_not_allowed) = "pointer to reference not allowed";
static char text_reference_to_reference_not_allow[36] CCM1Q_DATA_AT(text_reference_to_reference_not_allow) = "reference to reference not allowed";
static char text_functions_cannot_return_arrays[32] CCM1Q_DATA_AT(text_functions_cannot_return_arrays) = "functions cannot return arrays";
static char text_functions_cannot_return_function[36] CCM1Q_DATA_AT(text_functions_cannot_return_function) = "functions cannot return functions";
static char text_total_array_size_is_too_large[32] CCM1Q_DATA_AT(text_total_array_size_is_too_large) = "total array size is too large";
static char text_arrays_of_functions_not_allowed[32] CCM1Q_DATA_AT(text_arrays_of_functions_not_allowed) = "arrays of functions not allowed";
static char text_this_9[8] CCM1Q_DATA_AT(text_this_9) = "this";
static char copied_parameter_name_storage[4] CCM1Q_DATA_AT(copied_parameter_name_storage) = {0};
static char text_in_declarator_not_followed_by_i[44] CCM1Q_DATA_AT(text_in_declarator_not_followed_by_i) = "~ in declarator not followed by identifier";
static char text_identifier_s_not_followed_by[52] CCM1Q_DATA_AT(text_identifier_s_not_followed_by) = "identifier '%s' not followed by :: in declaration";
static char text_in_declarator_not_followed_by_i_2[44] CCM1Q_DATA_AT(text_in_declarator_not_followed_by_i_2) = "~ in declarator not followed by identifier";
static char text_specified_tmptr_single_but_tmp_4[60] CCM1Q_DATA_AT(text_specified_tmptr_single_but_tmp_4) = "specified -Tmptr=single but -Tmptr=multiple needed for '%s'";
static char text_specified_tmptr_single_but_tmp_6[60] CCM1Q_DATA_AT(text_specified_tmptr_single_but_tmp_6) = "specified -Tmptr=single but -Tmptr=virtual needed for '%s'";
static char virtual_member_pointer_declaration_required_text[64] CCM1Q_DATA_AT(virtual_member_pointer_declaration_required_text) = "specified -Tmptr=multiple but -Tmptr=virtual needed for '%s'";
static char text_abstract_declarator_contains_s[36] CCM1Q_DATA_AT(text_abstract_declarator_contains_s) = "abstract declarator contains '%s'";
static char text_operator_not_valid_in_this_decla[40] CCM1Q_DATA_AT(text_operator_not_valid_in_this_decla) = "operator not valid in this declarator";
static char text_dimension_must_be_integral[28] CCM1Q_DATA_AT(text_dimension_must_be_integral) = "dimension must be integral";
static char text_dimension_must_be_integral_const[36] CCM1Q_DATA_AT(text_dimension_must_be_integral_const) = "dimension must be integral constant";
static char text_dimension_must_be_positive_use_l[40] CCM1Q_DATA_AT(text_dimension_must_be_positive_use_l) = "dimension must be positive (use long)";
static char text_dimension_too_large[20] CCM1Q_DATA_AT(text_dimension_too_large) = "dimension too large";
static char text_old_style_function_definition_is[44] CCM1Q_DATA_AT(text_old_style_function_definition_is) = "old-style function definition is obsolete";
static char text_old_style_function_definition_il[52] CCM1Q_DATA_AT(text_old_style_function_definition_il) = "old-style function definition illegal for members";
static char text_missing_identifier_in_declarator[36] CCM1Q_DATA_AT(text_missing_identifier_in_declarator) = "missing identifier in declarator";
static char text_find_dfst[12] CCM1Q_DATA_AT(text_find_dfst) = "find_dfst";
static char text_invalid_global_register_request[32] CCM1Q_DATA_AT(text_invalid_global_register_request) = "invalid global register request";
static char text_system[12] CCM1Q_DATA_AT(text_system) = "<system>";
static char text_starget_s_flags_s[24] CCM1Q_DATA_AT(text_starget_s_flags_s) = "%starget=%s,flags=%s";
static char text_symlength_d[16] CCM1Q_DATA_AT(text_symlength_d) = ",symlength=%d\n";
static char text_schar_d_short_d_int_d_long[56] CCM1Q_DATA_AT(text_schar_d_short_d_int_d_long) = "%schar=%d,short=%d,int=%d,long=%d,float=%d,double=%d\n";
static char text_sldouble_d_ptrd_d_ptrf_d_siz[52] CCM1Q_DATA_AT(text_sldouble_d_ptrd_d_ptrf_d_siz) = "%sldouble=%d,ptrd=%d,ptrf=%d,sizeof=%d,cver=0x%x\n";
static char text_duplicate_expressions[24] CCM1Q_DATA_AT(text_duplicate_expressions) = "Duplicate Expressions";
static char text_list_0[8] CCM1Q_DATA_AT(text_list_0) = "list=0\n";
static char text_build_dom_branch[24] CCM1Q_DATA_AT(text_build_dom_branch) = "build_dom_branch";
static char text_invalid_use_of_complement_operat[40] CCM1Q_DATA_AT(text_invalid_use_of_complement_operat) = "invalid use of complement operator";
static char text_destructor_name_mismatch[32] CCM1Q_DATA_AT(text_destructor_name_mismatch) = "destructor name mismatch";
static char text_member_expected_after[32] CCM1Q_DATA_AT(text_member_expected_after) = "member expected after ->";
static char text_erroneous_type_destructor_specif[36] CCM1Q_DATA_AT(text_erroneous_type_destructor_specif) = "erroneous type destructor specifier";
static char text_cxxdstr[8] CCM1Q_DATA_AT(text_cxxdstr) = "cxxdstr";
static char text_uncltmp[8] CCM1Q_DATA_AT(text_uncltmp) = "uncltmp";
static char text_dtsubo[8] CCM1Q_DATA_AT(text_dtsubo) = "dtsubo";
static char text_dtdobj[8] CCM1Q_DATA_AT(text_dtdobj) = "dtdobj";
static char text_hashen[8] CCM1Q_DATA_AT(text_hashen) = "hashen";
static char text_is_opc[8] CCM1Q_DATA_AT(text_is_opc) = "is_opc";
static char text_eval_en_unknown_unary_op[28] CCM1Q_DATA_AT(text_eval_en_unknown_unary_op) = "eval_en: unknown unary op";
static char text_eval_en_unknown_binary_op[32] CCM1Q_DATA_AT(text_eval_en_unknown_binary_op) = "eval_en: unknown binary op";
static char text_undeclared_symbol_s[24] CCM1Q_DATA_AT(text_undeclared_symbol_s) = "undeclared symbol '%s'";
static char text_storage_class_invalid_in_type_na[40] CCM1Q_DATA_AT(text_storage_class_invalid_in_type_na) = "storage class invalid in type name";
static char text_type_definition_not_allowed_in_t[48] CCM1Q_DATA_AT(text_type_definition_not_allowed_in_t) = "type definition not allowed in this context";
static char text_structure_should_precede_member[40] CCM1Q_DATA_AT(text_structure_should_precede_member) = "structure should precede .member";
static char text_structure_pointer_should_precede[48] CCM1Q_DATA_AT(text_structure_pointer_should_precede) = "structure pointer should precede ->member";
static char text_need_member_after_or[32] CCM1Q_DATA_AT(text_need_member_after_or) = "need member after . or ->";
static char text_s_has_no_member_s[24] CCM1Q_DATA_AT(text_s_has_no_member_s) = "%s has no member '%s'";
static char text_expected_function_to_left_of_par[48] CCM1Q_DATA_AT(text_expected_function_to_left_of_par) = "expected function to left of parenthesis";
static char text_s_constant_invalid_or_overflow[40] CCM1Q_DATA_AT(text_s_constant_invalid_or_overflow) = "%s: constant invalid or overflowed";
static char text_invalid_use_of_de[32] CCM1Q_DATA_AT(text_invalid_use_of_de) = "invalid use of 'defined'";

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(str_inaccessible_base_of_previ, text_s_inaccessible_base_of_previ, 0)
CCM1Q_DATA_ALIAS(str_name_missing_from_base_class_lis, text_name_missing_from_base_class_lis, 0)
CCM1Q_DATA_ALIAS(str_function_member_already_def, text_function_member_s_already_def, 0)
CCM1Q_DATA_ALIAS(str_operator_2, text_operator, 0)
CCM1Q_DATA_ALIAS(str_constructor_has_argument_of_its_o, text_constructor_has_argument_of_its_o, 0)
CCM1Q_DATA_ALIAS(str_redefined_after_use_in_clas, text_s_redefined_after_use_in_clas, 0)
CCM1Q_DATA_ALIAS(str_multiple_access_specifier_for_ba, text_multiple_access_specifier_for_ba, 0)
CCM1Q_DATA_ALIAS(str_base_class_name_expected, text_base_class_name_expected, 0)
CCM1Q_DATA_ALIAS(str_invalid_base_class_name, text_invalid_base_class_name, 0)
CCM1Q_DATA_ALIAS(str_union_cannot_be_base_class, text_union_cannot_be_base_class, 0)
CCM1Q_DATA_ALIAS(anonymous_base_record_name, anonymous_base_record_name_storage, 0)
CCM1Q_DATA_ALIAS(str_constructor_destructor_cannot_be, text_constructor_destructor_cannot_be, 0)
CCM1Q_DATA_ALIAS(str_constructor_cannot_be_virtual, text_constructor_cannot_be_virtual, 0)
CCM1Q_DATA_ALIAS(str_destructor_cannot_be_declared_wi, text_destructor_cannot_be_declared_wi, 0)
CCM1Q_DATA_ALIAS(str_tag_name_mismatch_for_destructor, text_tag_name_mismatch_for_destructor, 0)
CCM1Q_DATA_ALIAS(str_function_hides_type_name, text_function_hides_type_name_s, 0)
CCM1Q_DATA_ALIAS(str_constructor_destructor_cannot_be_2, text_constructor_destructor_cannot_be_2, 0)
CCM1Q_DATA_ALIAS(str_operator_new_delete_cannot_be_vi, text_operator_new_delete_cannot_be_vi, 0)
CCM1Q_DATA_ALIAS(str_global_friend_prefix, str_global_friend_prefix, 0)
CCM1Q_DATA_ALIAS(str_friend_member_function_not_d, text_friend_member_function_s_not_d, 0)
CCM1Q_DATA_ALIAS(str_special_member_delimiter, str_special_member_delimiter, 0)
CCM1Q_DATA_ALIAS(str_destructor_delimiter, str_destructor_delimiter, 0)
CCM1Q_DATA_ALIAS(str_pure_specifier_zero, str_pure_specifier_zero, 0)
CCM1Q_DATA_ALIAS(str_invalid_pure_virtual_specifier, text_invalid_pure_virtual_specifier, 0)
CCM1Q_DATA_ALIAS(str_pure_specifier_used_for_nonvirtu, text_pure_specifier_used_for_nonvirtu, 0)
CCM1Q_DATA_ALIAS(str_friend_function_redefined, text_friend_function_s_redefined, 0)
CCM1Q_DATA_ALIAS(str_member_function_for_local_class_m, text_member_function_for_local_class_m, 0)
CCM1Q_DATA_ALIAS(str_specified_tmptr_single_but_tmp, text_specified_tmptr_single_but_tmp, 0)
CCM1Q_DATA_ALIAS(str_specified_tmptr_single_but_tmp_2, text_specified_tmptr_single_but_tmp_2, 0)
CCM1Q_DATA_ALIAS(str_specified_tmptr_multiple_but_t_2, text_specified_tmptr_multiple_but_t, 0)
CCM1Q_DATA_ALIAS(str_maxbases, text_maxbases, 0)
CCM1Q_DATA_ALIAS(str_bcloff, text_bcloff, 0)
CCM1Q_DATA_ALIAS(str_bcloff_2, text_bcloff_2, 0)
CCM1Q_DATA_ALIAS(str_bcl_off_virtual_base_offset_pro, text_bcl_off_virtual_base_offset_pro, 0)
CCM1Q_DATA_ALIAS(str_vbp_set, text_vbp_set, 0)
CCM1Q_DATA_ALIAS(frame_size_exceeds_short_link_warning, frame_size_exceeds_short_link_warning_storage, 0)
CCM1Q_DATA_ALIAS(saved_register_label_prefix, saved_register_label_prefix, 0)
CCM1Q_DATA_ALIAS(str_stk_2, text_stk_2, 0)
CCM1Q_DATA_ALIAS(str_fmovem_x, text_fmovem_x, 0)
CCM1Q_DATA_ALIAS(str_a7, text_a7, 0)
CCM1Q_DATA_ALIAS(str_movem_l, text_movem_l, 0)
CCM1Q_DATA_ALIAS(str_a7_3, text_a7_2, 0)
CCM1Q_DATA_ALIAS(str_fmovem_x_3, text_fmovem_x_2, 0)
CCM1Q_DATA_ALIAS(str_a7_5, text_a7_4, 0)
CCM1Q_DATA_ALIAS(saved_d0_export_format, saved_d0_export_format_text, 0)
CCM1Q_DATA_ALIAS(saved_d0_reservation_format, saved_d0_reservation_format_text, 0)
CCM1Q_DATA_ALIAS(str_move_w_d0, text_move_w_d0_s_s, 0)
CCM1Q_DATA_ALIAS(str_link, text_link, 0)
CCM1Q_DATA_ALIAS(frame_internal_label_prefix, frame_internal_label_prefix, 0)
CCM1Q_DATA_ALIAS(str_a6, text_a6, 0)
CCM1Q_DATA_ALIAS(str_move_l_a6_a7_move_l_a7_a6, text_move_l_a6_a7_move_l_a7_a6, 0)
CCM1Q_DATA_ALIAS(negative_frame_offset_anchor_equate, negative_frame_offset_anchor_equate_text, 0)
CCM1Q_DATA_ALIAS(str_subq_l_a7, text_subq_l_s_a7, 0)
CCM1Q_DATA_ALIAS(str_lea_a7_a7, text_lea_s_a7_a7, 0)
CCM1Q_DATA_ALIAS(str_sub_l_a7, text_sub_l_s_a7, 0)
CCM1Q_DATA_ALIAS(stack_directive_anchor_equate, stack_directive_anchor_equate_text, 0)
CCM1Q_DATA_ALIAS(str_stk_999, text_stk_999, 0)
CCM1Q_DATA_ALIAS(str_move_w_d0_2, text_move_w_d0_s_s_2, 0)
CCM1Q_DATA_ALIAS(str_fmovem_x_a7, text_fmovem_x_a7, 0)
CCM1Q_DATA_ALIAS(str_movem_l_a7, text_movem_l_a7, 0)
CCM1Q_DATA_ALIAS(str_fmovem_x_a7_3, text_fmovem_x_a7_2, 0)
CCM1Q_DATA_ALIAS(str_unlk_a6, text_unlk_a6, 0)
CCM1Q_DATA_ALIAS(str_addq_l_a7, text_addq_l_s_a7, 0)
CCM1Q_DATA_ALIAS(str_lea_a7_a7_3, text_lea_s_a7_a7_2, 0)
CCM1Q_DATA_ALIAS(str_add_l_a7, text_add_l_s_a7, 0)
CCM1Q_DATA_ALIAS(str_rte, text_rte, 0)
CCM1Q_DATA_ALIAS(str_rtd, text_rtd_s, 0)
CCM1Q_DATA_ALIAS(str_endfrm, text_endfrm, 0)
CCM1Q_DATA_ALIAS(str_endfrm_bad_ret, text_endfrm_bad_ret, 0)
CCM1Q_DATA_ALIAS(str_move_l_a7_a0, text_move_l_a7_a0, 0)
CCM1Q_DATA_ALIAS(str_move_l_a7_a0_3, text_move_l_a7_a0_2, 0)
CCM1Q_DATA_ALIAS(str_addq_l_a7_3, text_addq_l_s_a7_2, 0)
CCM1Q_DATA_ALIAS(str_lea_a7_a7_5, text_lea_s_a7_a7_4, 0)
CCM1Q_DATA_ALIAS(str_add_l_a7_3, text_add_l_s_a7_2, 0)
CCM1Q_DATA_ALIAS(str_stk_0, text_stk_0, 0)
CCM1Q_DATA_ALIAS(str_jmp_a0, text_jmp_a0, 0)
CCM1Q_DATA_ALIAS(str_rts, text_rts, 0)
CCM1Q_DATA_ALIAS(branch_always_name, branch_always_name, 0)
CCM1Q_DATA_ALIAS(fp_branch_prefix, fp_branch_prefix, 0)
CCM1Q_DATA_ALIAS(branch_prefix, branch_prefix, 0)
CCM1Q_DATA_ALIAS(str_offmode, text_offmode, 0)
CCM1Q_DATA_ALIAS(str_t_gror_1, text_t_gror_1, 0)
CCM1Q_DATA_ALIAS(str_ror_b, text_ror_b_d_s, 0)
CCM1Q_DATA_ALIAS(str_ro_w, text_ro_c_w_d_s, 0)
CCM1Q_DATA_ALIAS(str_swap, text_swap_s, 0)
CCM1Q_DATA_ALIAS(str_ro_l, text_ro_c_l_d_s, 0)
CCM1Q_DATA_ALIAS(str_t_gror_2, text_t_gror_2, 0)
CCM1Q_DATA_ALIAS(str_ext_w, text_ext_w_s, 0)
CCM1Q_DATA_ALIAS(str_and_w_0xff, text_and_w_0x_ff_s, 0)
CCM1Q_DATA_ALIAS(str_ext_l, text_ext_l_s, 0)
CCM1Q_DATA_ALIAS(str_and_w_0xffff, text_and_w_0x_ffff_s, 0)
CCM1Q_DATA_ALIAS(str_t_gdirect, text_t_gdirect, 0)
CCM1Q_DATA_ALIAS(str_switch_range_too_large_for_force, text_switch_range_too_large_for_force, 0)
CCM1Q_DATA_ALIAS(str_add, text_add_c_s_s, 0)
CCM1Q_DATA_ALIAS(str_add_3, text_add_c_s_s_2, 0)
CCM1Q_DATA_ALIAS(str_move_pc, text_move_c_s_pc_s_c_s, 0)
CCM1Q_DATA_ALIAS(str_move_pc_3, text_move_c_s_pc_s_c_d_s, 0)
CCM1Q_DATA_ALIAS(str_jmp_pc, text_jmp_s_pc_s_c, 0)
CCM1Q_DATA_ALIAS(long_data_directive_text, long_data_directive_text, 0)
CCM1Q_DATA_ALIAS(word_data_directive_text, word_data_directive_text, 0)
CCM1Q_DATA_ALIAS(dc_byte_text, dc_byte_text, 0)
CCM1Q_DATA_ALIAS(dc_word_text, dc_word_text, 0)
CCM1Q_DATA_ALIAS(dc_long_text, dc_long_text, 0)
CCM1Q_DATA_ALIAS(str_t_gsdirect, text_t_gsdirect, 0)
CCM1Q_DATA_ALIAS(str_move_l, text_move_l_s, 0)
CCM1Q_DATA_ALIAS(str_empty_6, text_s_d_s, 0)
CCM1Q_DATA_ALIAS(str_move_l_0x, text_move_l_0x_l_x_s, 0)
CCM1Q_DATA_ALIAS(str_addq_l, text_s_addq_l_d_s, 0)
CCM1Q_DATA_ALIAS(str_cmp_pc_l, text_s_cmp_c_s_pc_s_l_s, 0)
CCM1Q_DATA_ALIAS(str_dbls, text_dbls_s_s, 0)
CCM1Q_DATA_ALIAS(str_bne, text_bne_s, 0)
CCM1Q_DATA_ALIAS(str_tmpselect_0x, text_tmpselect_0x_l_x, 0)
CCM1Q_DATA_ALIAS(str_tmpreg, text_tmpreg, 0)
CCM1Q_DATA_ALIAS(str_noside, text_noside, 0)
CCM1Q_DATA_ALIAS(str_codexp, text_codexp, 0)
CCM1Q_DATA_ALIAS(shift_cost_rows, switch_cost_rows_data, 0)
CCM1Q_DATA_ALIAS(cost_threshold_table, register_cost_thresholds, 0)
CCM1Q_DATA_ALIAS(expression_spill_cost, expression_spill_cost, 0)
CCM1Q_DATA_ALIAS(operand_cost_by_class, operand_cost_by_class_storage, 0)
CCM1Q_DATA_ALIAS(branch_size_mode, branch_size_mode, 0)
CCM1Q_DATA_ALIAS(primary_occurrence_scale, occurrence_weight_scales, 8)
CCM1Q_DATA_ALIAS(secondary_occurrence_scale, occurrence_weight_scales, 12)
CCM1Q_DATA_ALIAS(unary_primary_cost_increment, unary_primary_cost_increment_storage, 0)
CCM1Q_DATA_ALIAS(unary_secondary_cost_increment, unary_secondary_cost_increment_storage, 0)
CCM1Q_DATA_ALIAS(str_crunch_en, text_crunch_en, 0)
CCM1Q_DATA_ALIAS(str_wantpl_0x_flags_0x_jump, text_wantpl_0x_l_x_flags_0x_x_jump, 0)
CCM1Q_DATA_ALIAS(str_crunch_notcrunched, text_crunch_notcrunched, 0)
CCM1Q_DATA_ALIAS(str_bad_non_register_return, text_bad_non_register_return, 0)
CCM1Q_DATA_ALIAS(str_bad_non_register_return_value, text_bad_non_register_return_value, 0)
CCM1Q_DATA_ALIAS(str_crunch_no_barg, text_crunch_no_barg, 0)
CCM1Q_DATA_ALIAS(str_stk, text_stk_s, 0)
CCM1Q_DATA_ALIAS(str_eqmark_found_in_tree, text_eqmark_found_in_tree, 0)
CCM1Q_DATA_ALIAS(str_empty_selected_jump, str_empty_selected_jump, 0)
CCM1Q_DATA_ALIAS(str_empty_inverted_jump, str_empty_inverted_jump, 0)
CCM1Q_DATA_ALIAS(str_empty_second_operand_jump, str_empty_second_operand_jump, 0)
CCM1Q_DATA_ALIAS(str_empty_always_jump, str_empty_always_jump, 0)
CCM1Q_DATA_ALIAS(str_empty_inverted_jump_2, str_empty_inverted_jump_2, 0)
CCM1Q_DATA_ALIAS(str_empty_join_jump, str_empty_join_jump, 0)
CCM1Q_DATA_ALIAS(str_crunch, text_crunch_d, 0)
CCM1Q_DATA_ALIAS(str_crunch_3, text_crunch, 0)
CCM1Q_DATA_ALIAS(str_ctor_initializer_valid_only_for_c, text_ctor_initializer_valid_only_for_c, 0)
CCM1Q_DATA_ALIAS(str_identifier_expected, text_identifier_expected, 0)
CCM1Q_DATA_ALIAS(str_undefined_member_base, text_undefined_member_base_s, 0)
CCM1Q_DATA_ALIAS(str_member_base_initializer_is_a, text_member_base_initializer_s_is_a, 0)
CCM1Q_DATA_ALIAS(str_invalid_member_for_initiali, text_invalid_member_s_for_initiali, 0)
CCM1Q_DATA_ALIAS(str_invalid_base_class_for_init, text_invalid_base_class_s_for_init, 0)
CCM1Q_DATA_ALIAS(str_too_many_arguments_for_member_in, text_too_many_arguments_for_member_in, 0)
CCM1Q_DATA_ALIAS(str_temporary_needed_to_initialize_m, text_temporary_needed_to_initialize_m, 0)
CCM1Q_DATA_ALIAS(str_ctinit, text_ctinit, 0)
CCM1Q_DATA_ALIAS(str_virtual_base_initializer_for_abs, text_virtual_base_initializer_for_abs, 0)
CCM1Q_DATA_ALIAS(str_ctinit_2, text_ctinit_2, 0)
CCM1Q_DATA_ALIAS(str_ctorbgn, text_ctorbgn, 0)
CCM1Q_DATA_ALIAS(str_cannot_use_initializer_with_a_2, text_cannot_use_initializer_with_a, 0)
CCM1Q_DATA_ALIAS(str_constructor_conversion_ambiguity, text_constructor_conversion_ambiguity, 0)
CCM1Q_DATA_ALIAS(str_no_constructor_defined_for_class, text_no_constructor_defined_for_class, 0)
CCM1Q_DATA_ALIAS(str_no_copy_constructors_for_ac, text_no_copy_constructors_for_s_ac, 0)
CCM1Q_DATA_ALIAS(str_requires_constructor, text_requires_constructor, 0)
CCM1Q_DATA_ALIAS(str_must_be_initialized, text_must_be_initialized, 0)
CCM1Q_DATA_ALIAS(str_virtual_base, text_virtual_base_s_s, 0)
CCM1Q_DATA_ALIAS(str_base_class, text_base_class_s_s, 0)
CCM1Q_DATA_ALIAS(str_member_class_object, text_member_class_object_s_s, 0)
CCM1Q_DATA_ALIAS(str_constructor_for_member_inac, text_constructor_for_member_s_inac, 0)
CCM1Q_DATA_ALIAS(str_const_member, text_const_member_s_s, 0)
CCM1Q_DATA_ALIAS(str_reference_member, text_reference_member_s_s, 0)
CCM1Q_DATA_ALIAS(str_ctdsub, text_ctdsub, 0)
CCM1Q_DATA_ALIAS(str_no_default_constructor_defined_f, text_no_default_constructor_defined_f, 0)
CCM1Q_DATA_ALIAS(str_assignment_operator, text_assignment_operator, 0)
CCM1Q_DATA_ALIAS(str_copy_constructor, text_copy_constructor, 0)
CCM1Q_DATA_ALIAS(str_can_t_generate_for_const, text_can_t_generate_s_for_const_s, 0)
CCM1Q_DATA_ALIAS(str_assignment_operator_2, text_assignment_operator_2, 0)
CCM1Q_DATA_ALIAS(str_copy_constructor_2, text_copy_constructor_2, 0)
CCM1Q_DATA_ALIAS(str_can_t_generate_for_member, text_can_t_generate_s_for_member_s, 0)
CCM1Q_DATA_ALIAS(str_cpysub, text_cpysub, 0)
CCM1Q_DATA_ALIAS(str_cpysub_2, text_cpysub_2, 0)
CCM1Q_DATA_ALIAS(str_assignment_operator_4, text_assignment_operator_4, 0)
CCM1Q_DATA_ALIAS(str_copy_constructor_4, text_copy_constructor_4, 0)
CCM1Q_DATA_ALIAS(str_for_class_is_not_accessi, text_s_for_class_s_is_not_accessi, 0)
CCM1Q_DATA_ALIAS(str_not_followed_by_identifier, text_not_followed_by_identifier, 0)
CCM1Q_DATA_ALIAS(str_type_already_defined, text_type_s_already_defined, 0)
CCM1Q_DATA_ALIAS(str_cannot_instantiate_abstract_clas, text_cannot_instantiate_abstract_clas, 0)
CCM1Q_DATA_ALIAS(str_parameter_list_not_sufficiently_d, text_parameter_list_not_sufficiently_d, 0)
CCM1Q_DATA_ALIAS(str_function_differs_only_in_return_t, text_function_differs_only_in_return_t, 0)
CCM1Q_DATA_ALIAS(str_conversion_function_cannot_have_a, text_conversion_function_cannot_have_a, 0)
CCM1Q_DATA_ALIAS(str_conversion_function_cannot_have_r, text_conversion_function_cannot_have_r, 0)
CCM1Q_DATA_ALIAS(str_maximum_number_of_class_qualifie, text_maximum_number_of_class_qualifie, 0)
CCM1Q_DATA_ALIAS(str_illegal_use_of_auto_or_parameter, text_illegal_use_of_auto_or_parameter, 0)
CCM1Q_DATA_ALIAS(language_linkage_spellings_data, language_linkage_spellings, 0)
CCM1Q_DATA_ALIAS(c_linkage_spelling_data, language_linkage_spellings, 4)
CCM1Q_DATA_ALIAS(str_invalid_type_name_before, text_invalid_type_name_s_before, 0)
CCM1Q_DATA_ALIAS(str_constructor_destructor_must_be_f, text_constructor_destructor_must_be_f, 0)
CCM1Q_DATA_ALIAS(str_constructor_destructor_cannot_ha, text_constructor_destructor_cannot_ha, 0)
CCM1Q_DATA_ALIAS(str_illegal_use_of_complement_operat, text_illegal_use_of_complement_operat, 0)
CCM1Q_DATA_ALIAS(str_undefined_member, text_undefined_member_s, 0)
CCM1Q_DATA_ALIAS(member_definition_object_parameter_name, member_definition_object_parameter_name, 0)
CCM1Q_DATA_ALIAS(str_not_static_or_function_memb, text_s_not_static_or_function_memb, 0)
CCM1Q_DATA_ALIAS(str_invalid_storage_class_for_member_2, text_invalid_storage_class_for_member, 0)
CCM1Q_DATA_ALIAS(str_static_members_can_be_defined_on, text_static_members_can_be_defined_on, 0)
CCM1Q_DATA_ALIAS(str_tag_not_found_for_typd, text_tag_not_found_for_typd, 0)
CCM1Q_DATA_ALIAS(anonymous_typedef_tag_prefix, anonymous_typedef_tag_prefix, 0)
CCM1Q_DATA_ALIAS(str_operator_function_cannot_have_de, text_operator_function_cannot_have_de, 0)
CCM1Q_DATA_ALIAS(str_function_already_declared_w, text_function_s_already_declared_w, 0)
CCM1Q_DATA_ALIAS(str_hidden_this_merge, str_hidden_this_merge, 0)
CCM1Q_DATA_ALIAS(str_redefinition_of_default_argument, text_redefinition_of_default_argument, 0)
CCM1Q_DATA_ALIAS(str_default_argument_not_at_end_of_l, text_default_argument_not_at_end_of_l, 0)
CCM1Q_DATA_ALIAS(str_hidden_this_cleanup, str_hidden_this_cleanup, 0)
CCM1Q_DATA_ALIAS(str_member_reference_is_amb, text_member_reference_s_s_is_amb, 0)
CCM1Q_DATA_ALIAS(str_base_class_reference_is, text_base_class_reference_s_s_is, 0)
CCM1Q_DATA_ALIAS(str_missing_2, text_missing, 0)
CCM1Q_DATA_ALIAS(str_template_declarations_not_proces, text_template_declarations_not_proces, 0)
CCM1Q_DATA_ALIAS(cxx_simple_cast_token_count, cxx_simple_cast_token_count, 0)
CCM1Q_DATA_ALIAS(cxx_simple_cast_tokens, cxx_simple_cast_tokens, 0)
CCM1Q_DATA_ALIAS(cxx_simple_cast_type_kinds, cxx_simple_cast_type_kinds, 0)
CCM1Q_DATA_ALIAS(str_incompatible_type_for_referenc, text_sincompatible_type_for_referenc, 0)
CCM1Q_DATA_ALIAS(str_invalid_pointer_comparison, text_invalid_pointer_comparison, 0)
CCM1Q_DATA_ALIAS(str_incompatible_pointer_types, text_sincompatible_pointer_types, 0)
CCM1Q_DATA_ALIAS(str_invalid_member_pointer_compariso, text_invalid_member_pointer_compariso, 0)
CCM1Q_DATA_ALIAS(str_illegal_member_pointer_conversio, text_illegal_member_pointer_conversio, 0)
CCM1Q_DATA_ALIAS(str_cpythis, text_cpythis, 0)
CCM1Q_DATA_ALIAS(str_init_2, text_init, 0)
CCM1Q_DATA_ALIAS(reference_wrapper_tag_name, reference_wrapper_tag_name_storage, 0)
CCM1Q_DATA_ALIAS(reference_wrapper_end_name, reference_wrapper_end_name_storage, 0)
CCM1Q_DATA_ALIAS(str_constructor_conversion_ambigui, text_sconstructor_conversion_ambigui, 0)
CCM1Q_DATA_ALIAS(temporary_reference_name, temporary_reference_name_storage, 0)
CCM1Q_DATA_ALIAS(str_too_many_arguments_for_simple_ty, text_too_many_arguments_for_simple_ty, 0)
CCM1Q_DATA_ALIAS(str_incompatible_function_pointers, text_sincompatible_function_pointers, 0)
CCM1Q_DATA_ALIAS(str_cannot_resolve_cast_of_overloade, text_cannot_resolve_cast_of_overloade, 0)
CCM1Q_DATA_ALIAS(str_cannot_convert_virtual_base_to_d, text_cannot_convert_virtual_base_to_d, 0)
CCM1Q_DATA_ALIAS(str_cxxcast_base, text_cxxcast_base, 0)
CCM1Q_DATA_ALIAS(str_cannot_use_static_member_funct, text_scannot_use_static_member_funct, 0)
CCM1Q_DATA_ALIAS(str_cannot_take_address_of_destruc, text_scannot_take_address_of_destruc, 0)
CCM1Q_DATA_ALIAS(str_cannot_use_nonstatic_member_fu, text_scannot_use_nonstatic_member_fu, 0)
CCM1Q_DATA_ALIAS(str_cxxfptr, text_cxxfptr, 0)
CCM1Q_DATA_ALIAS(str_inappropriate_use_of_address_of_t, text_inappropriate_use_of_address_of_t, 0)
CCM1Q_DATA_ALIAS(str_main_symbol, str_main_symbol, 0)
CCM1Q_DATA_ALIAS(str_cannot_call_or_take_address_of, text_cannot_call_or_take_address_of, 0)
CCM1Q_DATA_ALIAS(str_cxaddr, text_cxaddr, 0)
CCM1Q_DATA_ALIAS(str_returning_reference_to_temporary, text_returning_reference_to_temporary, 0)
CCM1Q_DATA_ALIAS(str_returning_reference_to_auto, text_returning_reference_to_auto, 0)
CCM1Q_DATA_ALIAS(str_qualified_name_exceeds_255_chara, text_qualified_name_exceeds_255_chara, 0)
CCM1Q_DATA_ALIAS(str_qualified_friend_separator, str_qualified_friend_separator, 0)
CCM1Q_DATA_ALIAS(str_bldmcql, text_bldmcql_s, 0)
CCM1Q_DATA_ALIAS(str_qualified_name_exceeds_255_chara_3, text_qualified_name_exceeds_255_chara_2, 0)
CCM1Q_DATA_ALIAS(str_class_scope_separator, str_class_scope_separator, 0)
CCM1Q_DATA_ALIAS(str_getibclacc, text_getibclacc, 0)
CCM1Q_DATA_ALIAS(str_hidden_this_parameter, str_hidden_this_parameter, 0)
CCM1Q_DATA_ALIAS(str_hidden_this_index, str_hidden_this_index, 0)
CCM1Q_DATA_ALIAS(str_vlookup, text_vlookup, 0)
CCM1Q_DATA_ALIAS(implicit_object_lookup_name, implicit_object_lookup_name, 0)
CCM1Q_DATA_ALIAS(encoded_argument_object_name, encoded_argument_object_name, 0)
CCM1Q_DATA_ALIAS(cxx_builtin_type_tokens, cxx_builtin_type_tokens, 0)
CCM1Q_DATA_ALIAS(cxx_noninitializer_prefix_tokens, cxx_noninitializer_prefix_tokens, 0)
CCM1Q_DATA_ALIAS(str_rmvid, text_rmvid, 0)
CCM1Q_DATA_ALIAS(str_vlget, text_vlget, 0)
CCM1Q_DATA_ALIAS(str_vlput, text_vlput, 0)
CCM1Q_DATA_ALIAS(str_ungetstok, text_ungetstok, 0)
CCM1Q_DATA_ALIAS(str_addstok, text_addstok, 0)
CCM1Q_DATA_ALIAS(unused_value_warning, unused_value_warning, 0)
CCM1Q_DATA_ALIAS(str_deadcode_removal, text_deadcode_removal, 0)
CCM1Q_DATA_ALIAS(newline_text, newline_text, 0)
CCM1Q_DATA_ALIAS(str_identifier_redefined, text_identifier_s_redefined, 0)
CCM1Q_DATA_ALIAS(str_inconsistent_linkage_for, text_inconsistent_linkage_for_s, 0)
CCM1Q_DATA_ALIAS(str_inline_applies_only_to_functio, text_inline_applies_only_to_functio, 0)
CCM1Q_DATA_ALIAS(str_operator_applies_only_to_funct, text_operator_applies_only_to_funct, 0)
CCM1Q_DATA_ALIAS(str_member_redefined, text_member_s_redefined, 0)
CCM1Q_DATA_ALIAS(str_type_mismatch_on, text_type_mismatch_on_s, 0)
CCM1Q_DATA_ALIAS(str_file_scope_identifiers_cannot_be, text_file_scope_identifiers_cannot_be, 0)
CCM1Q_DATA_ALIAS(str_register_storage_class_invalid, text_register_storage_class_invalid, 0)
CCM1Q_DATA_ALIAS(str_global_register_not_defined_on_c, text_global_register_not_defined_on_c, 0)
CCM1Q_DATA_ALIAS(str_global_register_of_invalid_type, text_global_register_of_invalid_type, 0)
CCM1Q_DATA_ALIAS(str_cannot_declare_functions_in_data, text_cannot_declare_functions_in_data, 0)
CCM1Q_DATA_ALIAS(str_cannot_declare_one_function_insi, text_cannot_declare_one_function_insi, 0)
CCM1Q_DATA_ALIAS(str_using_previous_type_for, text_using_previous_type_for_s, 0)
CCM1Q_DATA_ALIAS(str_valid_only_inside_class, text_s_valid_only_inside_class, 0)
CCM1Q_DATA_ALIAS(str_missing_initializer_for_const, text_missing_initializer_for_const, 0)
CCM1Q_DATA_ALIAS(str_reference_must_be_initialized, text_reference_must_be_initialized, 0)
CCM1Q_DATA_ALIAS(str_name_missing_for_declaration, text_name_missing_for_declaration, 0)
CCM1Q_DATA_ALIAS(str_invalid_enum_value, text_invalid_enum_value, 0)
CCM1Q_DATA_ALIAS(register_grouping_keys_initialized, register_grouping_keys_initialized_storage, 0)
CCM1Q_DATA_ALIAS(str_fcnargmrg_no_barg1, text_fcnargmrg_no_barg1, 0)
CCM1Q_DATA_ALIAS(str_fcnargmrg_no_barg2, text_fcnargmrg_no_barg2, 0)
CCM1Q_DATA_ALIAS(str_fcnargmrg_xxxcbp, text_fcnargmrg_xxx_cbp, 0)
CCM1Q_DATA_ALIAS(str_fcnargmrg_bad_category, text_fcnargmrg_bad_category, 0)
CCM1Q_DATA_ALIAS(str_fcnargtyp_no_barg1, text_fcnargtyp_no_barg1, 0)
CCM1Q_DATA_ALIAS(str_fcnargtyp_no_barg2, text_fcnargtyp_no_barg2, 0)
CCM1Q_DATA_ALIAS(str_fcnargtyp_xxxcbp, text_fcnargtyp_xxx_cbp, 0)
CCM1Q_DATA_ALIAS(str_fcnargtyp_bad_category, text_fcnargtyp_bad_category, 0)
CCM1Q_DATA_ALIAS(str_virtual, text_virtual, 0)
CCM1Q_DATA_ALIAS(str_friend, text_friend, 0)
CCM1Q_DATA_ALIAS(str_templates_must_be_declared_globa, text_templates_must_be_declared_globa, 0)
CCM1Q_DATA_ALIAS(str_skipping_garbage, text_skipping_garbage, 0)
CCM1Q_DATA_ALIAS(str_missing_explicit_argument_list, text_missing_explicit_argument_list, 0)
CCM1Q_DATA_ALIAS(str_extern_function_cannot_be_inl, text_extern_function_cannot_be_inl, 0)
CCM1Q_DATA_ALIAS(str_function_declared_both_extern_an, text_function_declared_both_extern_an, 0)
CCM1Q_DATA_ALIAS(str_local_static_function_declaratio, text_local_static_function_declaratio, 0)
CCM1Q_DATA_ALIAS(str_initializer_invalid_for_extern, text_initializer_invalid_for_extern, 0)
CCM1Q_DATA_ALIAS(str_invalid_type_declaration, text_invalid_type_declaration, 0)
CCM1Q_DATA_ALIAS(str_static_extern_must_apply_to_obje, text_static_extern_must_apply_to_obje, 0)
CCM1Q_DATA_ALIAS(str_cannot_use_initializer_with_a, text_cannot_use_initializer_with_a_2, 0)
CCM1Q_DATA_ALIAS(anonymous_name_a, anonymous_name_a, 0)
CCM1Q_DATA_ALIAS(anonymous_name_b, anonymous_name_b, 0)
CCM1Q_DATA_ALIAS(anonymous_name_c, anonymous_name_c, 0)
CCM1Q_DATA_ALIAS(str_invalid_enum_list, text_invalid_enum_list, 0)
CCM1Q_DATA_ALIAS(str_enum_values_overflowed, text_enum_values_overflowed, 0)
CCM1Q_DATA_ALIAS(str_missing_enum_member_after_comma, text_missing_enum_member_after_comma, 0)
CCM1Q_DATA_ALIAS(str_type_declaration_nested_too_deep, text_type_declaration_nested_too_deep, 0)
CCM1Q_DATA_ALIAS(implicit_object_parameter_name, implicit_object_parameter_name, 0)
CCM1Q_DATA_ALIAS(str_array_of_references_not_allowed, text_array_of_references_not_allowed, 0)
CCM1Q_DATA_ALIAS(str_pointer_to_reference_not_allowed, text_pointer_to_reference_not_allowed, 0)
CCM1Q_DATA_ALIAS(str_reference_to_reference_not_allow, text_reference_to_reference_not_allow, 0)
CCM1Q_DATA_ALIAS(str_functions_cannot_return_arrays, text_functions_cannot_return_arrays, 0)
CCM1Q_DATA_ALIAS(str_functions_cannot_return_function, text_functions_cannot_return_function, 0)
CCM1Q_DATA_ALIAS(str_total_array_size_is_too_large, text_total_array_size_is_too_large, 0)
CCM1Q_DATA_ALIAS(str_arrays_of_functions_not_allowed, text_arrays_of_functions_not_allowed, 0)
CCM1Q_DATA_ALIAS(implicit_this_name, text_this_9, 0)
CCM1Q_DATA_ALIAS(copied_parameter_name, copied_parameter_name_storage, 0)
CCM1Q_DATA_ALIAS(str_in_declarator_not_followed_by_i, text_in_declarator_not_followed_by_i, 0)
CCM1Q_DATA_ALIAS(str_identifier_not_followed_by, text_identifier_s_not_followed_by, 0)
CCM1Q_DATA_ALIAS(str_in_declarator_not_followed_by_i_3, text_in_declarator_not_followed_by_i_2, 0)
CCM1Q_DATA_ALIAS(str_specified_tmptr_single_but_tmp_4, text_specified_tmptr_single_but_tmp_4, 0)
CCM1Q_DATA_ALIAS(str_specified_tmptr_single_but_tmp_6, text_specified_tmptr_single_but_tmp_6, 0)
CCM1Q_DATA_ALIAS(virtual_member_pointer_declaration_required, virtual_member_pointer_declaration_required_text, 0)
CCM1Q_DATA_ALIAS(str_abstract_declarator_contains, text_abstract_declarator_contains_s, 0)
CCM1Q_DATA_ALIAS(str_operator_not_valid_in_this_decla, text_operator_not_valid_in_this_decla, 0)
CCM1Q_DATA_ALIAS(str_dimension_must_be_integral, text_dimension_must_be_integral, 0)
CCM1Q_DATA_ALIAS(str_dimension_must_be_integral_const, text_dimension_must_be_integral_const, 0)
CCM1Q_DATA_ALIAS(str_dimension_must_be_positive_use_l, text_dimension_must_be_positive_use_l, 0)
CCM1Q_DATA_ALIAS(str_dimension_too_large, text_dimension_too_large, 0)
CCM1Q_DATA_ALIAS(str_old_style_function_definition_is, text_old_style_function_definition_is, 0)
CCM1Q_DATA_ALIAS(str_old_style_function_definition_il, text_old_style_function_definition_il, 0)
CCM1Q_DATA_ALIAS(str_missing_identifier_in_declarator, text_missing_identifier_in_declarator, 0)
CCM1Q_DATA_ALIAS(str_find_dfst, text_find_dfst, 0)
CCM1Q_DATA_ALIAS(str_invalid_global_register_request, text_invalid_global_register_request, 0)
CCM1Q_DATA_ALIAS(str_system, text_system, 0)
CCM1Q_DATA_ALIAS(str_target_flags, text_starget_s_flags_s, 0)
CCM1Q_DATA_ALIAS(str_symlength, text_symlength_d, 0)
CCM1Q_DATA_ALIAS(str_char_short_int_long, text_schar_d_short_d_int_d_long, 0)
CCM1Q_DATA_ALIAS(str_ldouble_ptrd_ptrf_siz, text_sldouble_d_ptrd_d_ptrf_d_siz, 0)
CCM1Q_DATA_ALIAS(duplicate_expressions_message, text_duplicate_expressions, 0)
CCM1Q_DATA_ALIAS(list_off_directive, text_list_0, 0)
CCM1Q_DATA_ALIAS(str_build_dom_branch, text_build_dom_branch, 0)
CCM1Q_DATA_ALIAS(str_invalid_use_of_complement_operat, text_invalid_use_of_complement_operat, 0)
CCM1Q_DATA_ALIAS(str_destructor_name_mismatch, text_destructor_name_mismatch, 0)
CCM1Q_DATA_ALIAS(str_member_expected, text_member_expected_after, 0)
CCM1Q_DATA_ALIAS(str_erroneous_type_destructor, text_erroneous_type_destructor_specif, 0)
CCM1Q_DATA_ALIAS(str_cxxdstr, text_cxxdstr, 0)
CCM1Q_DATA_ALIAS(str_uncltmp, text_uncltmp, 0)
CCM1Q_DATA_ALIAS(str_dtsubo, text_dtsubo, 0)
CCM1Q_DATA_ALIAS(str_dtdobj, text_dtdobj, 0)
CCM1Q_DATA_ALIAS(str_hashen, text_hashen, 0)
CCM1Q_DATA_ALIAS(str_is_opc, text_is_opc, 0)
CCM1Q_DATA_ALIAS(str_eval_en_unknown_unary_op, text_eval_en_unknown_unary_op, 0)
CCM1Q_DATA_ALIAS(str_eval_en_unknown_binary_op, text_eval_en_unknown_binary_op, 0)
CCM1Q_DATA_ALIAS(str_undeclared_symbol, text_undeclared_symbol_s, 0)
CCM1Q_DATA_ALIAS(str_storage_class_invalid_in_type_na, text_storage_class_invalid_in_type_na, 0)
CCM1Q_DATA_ALIAS(str_type_definition_not_allowed_in_t, text_type_definition_not_allowed_in_t, 0)
CCM1Q_DATA_ALIAS(str_structure_should_precede_member, text_structure_should_precede_member, 0)
CCM1Q_DATA_ALIAS(str_structure_pointer_should_precede, text_structure_pointer_should_precede, 0)
CCM1Q_DATA_ALIAS(str_need_member_after_or, text_need_member_after_or, 0)
CCM1Q_DATA_ALIAS(str_has_no_member, text_s_has_no_member_s, 0)
CCM1Q_DATA_ALIAS(str_expected_function_to_left_of_par, text_expected_function_to_left_of_par, 0)
CCM1Q_DATA_ALIAS(str_constant_invalid_or_overflow, text_s_constant_invalid_or_overflow, 0)
