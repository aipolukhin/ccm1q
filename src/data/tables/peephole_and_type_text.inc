/* Peephole patterns and type descriptions. */

static char text_l_r_8[12] CCM1Q_DATA_AT(text_l_r_8) = "{$l}{$r}";
static char text_l_r_10[12] CCM1Q_DATA_AT(text_l_r_10) = "{$l}{$r}";
static char text_l_r_12[12] CCM1Q_DATA_AT(text_l_r_12) = "{$l}{$r}";
static char text_l_r_14[12] CCM1Q_DATA_AT(text_l_r_14) = "{$l}{$r}";
static char text_lol[12] CCM1Q_DATA_AT(text_lol) = "$l$($O:$L$)";
static char text_lol_0[12] CCM1Q_DATA_AT(text_lol_0) = "$l$($O:$L$)";
static char text_tok_chr[12] CCM1Q_DATA_AT(text_tok_chr) = "tok_chr";
static char peephole_word_increment_pattern[16] CCM1Q_DATA_AT(peephole_word_increment_pattern) = "SUBQ.W\t#--1,DN\n";
static char peephole_word_test_pattern[16] CCM1Q_DATA_AT(peephole_word_test_pattern) = "TST.W\tDY\n";
static char peephole_compare_decrement_pattern[16] CCM1Q_DATA_AT(peephole_compare_decrement_pattern) = "CMP.W\t#-1,DN\n";
static char peephole_move_decrement_pattern[16] CCM1Q_DATA_AT(peephole_move_decrement_pattern) = "MOVE.W\tDN,DY\n";
static char peephole_increment_destination_pattern[16] CCM1Q_DATA_AT(peephole_increment_destination_pattern) = "ADDQ.W\t#1,DY\n";
static char peephole_compare_increment_pattern[16] CCM1Q_DATA_AT(peephole_compare_increment_pattern) = "CMP.W\t#-1,DN\n";
static char peephole_move_from_address_pattern[16] CCM1Q_DATA_AT(peephole_move_from_address_pattern) = "MOVE.L\tAY,DN\n";
static char peephole_long_test_replacement[16] CCM1Q_DATA_AT(peephole_long_test_replacement) = "\tTST.L\tDN\n";
static char peephole_reverse_long_move_pattern[16] CCM1Q_DATA_AT(peephole_reverse_long_move_pattern) = "MOVE.L\tDM,DN\n";
static char peep_rewrite_text[12] CCM1Q_DATA_AT(peep_rewrite_text) = "\tDBF\tDN,";
static char text_peeplab_bad_state[20] CCM1Q_DATA_AT(text_peeplab_bad_state) = "peeplab - bad state";
static char text_peeplab[8] CCM1Q_DATA_AT(text_peeplab) = "peeplab";
static char text_peepcmts_bad_state[24] CCM1Q_DATA_AT(text_peepcmts_bad_state) = "peepcmts - bad state";
static char text_peepcmtc_bad_state[24] CCM1Q_DATA_AT(text_peepcmtc_bad_state) = "peepcmtc - bad state";
static char text_bne[8] CCM1Q_DATA_AT(text_bne) = "\tBNE\t";
static char text_beq[8] CCM1Q_DATA_AT(text_beq) = "\tBEQ\t";
static char text_bra[8] CCM1Q_DATA_AT(text_bra) = "\tBRA\t";
static char peep_branch_prefix[4] CCM1Q_DATA_AT(peep_branch_prefix) = "\tB";
static char text_move_w_d[12] CCM1Q_DATA_AT(text_move_w_d) = "MOVE.W\tD";
static char peep_move_w_comma_d[4] CCM1Q_DATA_AT(peep_move_w_comma_d) = ",D";
static char text_subq_w_1_d[16] CCM1Q_DATA_AT(text_subq_w_1_d) = "SUBQ.W\t#--1,D";
static char text_move_l_d[12] CCM1Q_DATA_AT(text_move_l_d) = "MOVE.L\tD";
static char peep_move_l_comma_a[4] CCM1Q_DATA_AT(peep_move_l_comma_a) = ",A";
static char text_move_l_d_2[12] CCM1Q_DATA_AT(text_move_l_d_2) = "MOVE.L\tD";
static char peep_move_l_comma_d[4] CCM1Q_DATA_AT(peep_move_l_comma_d) = ",D";
static uint8_t auto_load_flags CCM1Q_DATA_AT(auto_load_flags) = 8;
CCM1Q_ZERO_SPAN(3);
static char text_cpytrklist[16] CCM1Q_DATA_AT(text_cpytrklist) = "; cpytrklist()\n";
static char text_copytlist[16] CCM1Q_DATA_AT(text_copytlist) = "; copytlist\n";
static char text_adding_r_s_rdmem_d_used_l[36] CCM1Q_DATA_AT(text_adding_r_s_rdmem_d_used_l) = ";Adding:  r=%s, rdmem=%d, used=%lx\n";
static char text_settrklist[12] CCM1Q_DATA_AT(text_settrklist) = "settrklist";
static char text_settrklist_theass_regs_0x_lx[36] CCM1Q_DATA_AT(text_settrklist_theass_regs_0x_lx) = ";settrklist: theass.regs = 0x%lx\n";
static char text_settrklist_r_s_rdmem_d_use[40] CCM1Q_DATA_AT(text_settrklist_r_s_rdmem_d_use) = ";settrklist:  r=%s, rdmem=%d, used=%lx\n";
static char text_removing_r_s_rdmem_d_used[40] CCM1Q_DATA_AT(text_removing_r_s_rdmem_d_used) = ";Removing:  r=%s, rdmem=%d, used=%lx\n";
static char text_inveflag_eflag_0x_x[24] CCM1Q_DATA_AT(text_inveflag_eflag_0x_x) = "inveflag( eflag = 0x%x\n";
static char text_inveflag_s[20] CCM1Q_DATA_AT(text_inveflag_s) = "inveflag --> %s \n";
static char text_invexp1_en[16] CCM1Q_DATA_AT(text_invexp1_en) = "invexp1( en = ";
static char invalidated_register_trace_end[4] CCM1Q_DATA_AT(invalidated_register_trace_end) = " )\n";
static char text_invexp1_s[20] CCM1Q_DATA_AT(text_invexp1_s) = "invexp1 --> %s \n";
static char text_invmem_tc_d[20] CCM1Q_DATA_AT(text_invmem_tc_d) = "invmem ( tc = %d )\n";
static char text_tcode_track_en_type_trktc[44] CCM1Q_DATA_AT(text_tcode_track_en_type_trktc) = "tcode( &track->en->type | trktc ) = 0x%x\n";
static char text_chkalias_tcb[16] CCM1Q_DATA_AT(text_chkalias_tcb) = "chkalias - tcb";
static char text_chkalias[12] CCM1Q_DATA_AT(text_chkalias) = "chkalias";
static char text_trkenr[8] CCM1Q_DATA_AT(text_trkenr) = "trkenr";
static char text_trkenr_r_s_rdmem_d_used_l[36] CCM1Q_DATA_AT(text_trkenr_r_s_rdmem_d_used_l) = ";trkenr:  r=%s, rdmem=%d, used=%lx\n";
static char text_trkass[12] CCM1Q_DATA_AT(text_trkass) = "trkass: ";
static char text_trkreg_r_s_en[20] CCM1Q_DATA_AT(text_trkreg_r_s_en) = "trkreg( r=%s, en=";
static char text_dupflg_d_eind_x_regs_lx[36] CCM1Q_DATA_AT(text_dupflg_d_eind_x_regs_lx) = ", dupflg=%d, eind=%x, regs=%lx)\n";
static char text_trkadd[12] CCM1Q_DATA_AT(text_trkadd) = "trkadd: ";
static char text_s_s_not_completely_defined[32] CCM1Q_DATA_AT(text_s_s_not_completely_defined) = "%s '%s' not completely defined";
static char differing_function_argument_size_warning_storage[40] CCM1Q_DATA_AT(differing_function_argument_size_warning_storage) =
    "\026" "'%s' different total argument size";
static char text_s_variable_being_compared_to_ou[56] CCM1Q_DATA_AT(text_s_variable_being_compared_to_ou) = "%s variable being compared to out-of-range constant";
static char text_cannot_change_ca[36] CCM1Q_DATA_AT(text_cannot_change_ca) = "cannot change calling convention";
static uint32_t char_kind_code CCM1Q_DATA_AT(char_kind_code) = 2;
static uint8_t void_type_header_storage[8] CCM1Q_DATA_AT(void_type_header_storage) = { 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static uint8_t signed_char_type_header[8] CCM1Q_DATA_AT(signed_char_type_header) = { 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static uint8_t shift_count_type[8] CCM1Q_DATA_AT(shift_count_type) = { 0x22, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static uint8_t short_type_header[16] CCM1Q_DATA_AT(short_type_header) = {
    0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x23, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static uint8_t int_type_header[8] CCM1Q_DATA_AT(int_type_header) = { 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static uint8_t unsigned_int_type_header[8] CCM1Q_DATA_AT(unsigned_int_type_header) = { 0x24, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static uint8_t long_type_header[8] CCM1Q_DATA_AT(long_type_header) = { 0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static uint8_t unsigned_long_type_header[32] CCM1Q_DATA_AT(unsigned_long_type_header) = {
    0x25, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static char text_isfcncd_no_barg[20] CCM1Q_DATA_AT(text_isfcncd_no_barg) = "isfcncd - no barg";
static char text_ispvol_not_ptr[20] CCM1Q_DATA_AT(text_ispvol_not_ptr) = "ispvol - not ptr";
static char text_tcode_d[12] CCM1Q_DATA_AT(text_tcode_d) = "tcode %d";
static uint8_t unnamed_incomplete_type_text_storage[4] CCM1Q_DATA_AT(unnamed_incomplete_type_text_storage) = {0};
static char text_invalid_zero_sized_object[28] CCM1Q_DATA_AT(text_invalid_zero_sized_object) = "invalid zero sized object";
static char destination_parameter_object_name[8] CCM1Q_DATA_AT(destination_parameter_object_name) = "this";
static char source_parameter_object_name[8] CCM1Q_DATA_AT(source_parameter_object_name) = "this";
static char remaining_parameter_object_name[8] CCM1Q_DATA_AT(remaining_parameter_object_name) = "this";
static char text_data_signed_3[8] CCM1Q_DATA_AT(text_data_signed_3) = "signed";
static char text_data_unsigned_6[12] CCM1Q_DATA_AT(text_data_unsigned_6) = "unsigned";
static char return_convention_mismatch_warning_storage[32] CCM1Q_DATA_AT(return_convention_mismatch_warning_storage) =
    "\027" "different return conventions";
static char complete_source_argument_context_storage[4] CCM1Q_DATA_AT(complete_source_argument_context_storage) = {0};
static char complete_target_argument_context_storage[4] CCM1Q_DATA_AT(complete_target_argument_context_storage) = {0};
static char incomplete_function_argument_size_warning_storage[36] CCM1Q_DATA_AT(incomplete_function_argument_size_warning_storage) =
    "\030" "'%s' unknown total argument size";
static char empty_target_signature_context_storage[4] CCM1Q_DATA_AT(empty_target_signature_context_storage) = {0};
static char empty_source_signature_context_storage[8] CCM1Q_DATA_AT(empty_source_signature_context_storage) = {0};
static char text_invalid_type_combination[28] CCM1Q_DATA_AT(text_invalid_type_combination) = "invalid type combination";
static char text_tag_s_already_defined[28] CCM1Q_DATA_AT(text_tag_s_already_defined) = "tag '%s' already defined";
static char text_invalid_use_of_type_s[28] CCM1Q_DATA_AT(text_invalid_use_of_type_s) = "invalid use of type '%s'";
static char tag_mark_name_a[4] CCM1Q_DATA_AT(tag_mark_name_a) = {0};
static char text_redefinition_of_tag_s[28] CCM1Q_DATA_AT(text_redefinition_of_tag_s) = "redefinition of tag '%s'";
static char text_invalid_use_of_type_s_2[28] CCM1Q_DATA_AT(text_invalid_use_of_type_s_2) = "invalid use of type '%s'";
static char tag_mark_name_b[4] CCM1Q_DATA_AT(tag_mark_name_b) = {0};
static char text_illegal_use_of_inline[24] CCM1Q_DATA_AT(text_illegal_use_of_inline) = "illegal use of 'inline'";
static char text_linkage_specifier_not_valid_in_t[44] CCM1Q_DATA_AT(text_linkage_specifier_not_valid_in_t) = "linkage specifier not valid in this context";
static char text_unrecognized_linkage_type_specif[36] CCM1Q_DATA_AT(text_unrecognized_linkage_type_specif) = "unrecognized linkage type specifier";
static char text_storage_class_not_combinable_wit[44] CCM1Q_DATA_AT(text_storage_class_not_combinable_wit) = "storage class not combinable with 'inline'";
static char text_template_preceded_by_illegal_s[48] CCM1Q_DATA_AT(text_template_preceded_by_illegal_s) = "'template' preceded by illegal specifier(s)";
static char text_cannot_test_non_scalar_type[32] CCM1Q_DATA_AT(text_cannot_test_non_scalar_type) = "cannot test non-scalar type";
static char text_invalid_operand_to_take_address_o[40] CCM1Q_DATA_AT(text_invalid_operand_to_take_address_o) = "invalid operand to take address of";
static char text_cannot_take_address_of_register[32] CCM1Q_DATA_AT(text_cannot_take_address_of_register) = "cannot take address of register";
static char text_cannot_take_address_of_field[29] CCM1Q_DATA_AT(text_cannot_take_address_of_field) = "cannot take address of field";
CCM1Q_ZERO_SPAN(3);
static char cast_word_to[8] CCM1Q_DATA_AT(cast_word_to) = "to";
static char cast_word_from[8] CCM1Q_DATA_AT(cast_word_from) = "from";
static char text_cannot_cast_s_s[24] CCM1Q_DATA_AT(text_cannot_cast_s_s) = "cannot cast %s %s";
static char text_cannot_convert_between_floats_an[48] CCM1Q_DATA_AT(text_cannot_convert_between_floats_an) = "cannot convert between floats and pointers";

/* Compiler type names in base-kind order. */
static const char * base_type_names[CCM1Q_TYPE_KIND_COUNT] CCM1Q_DATA_AT(base_type_names) = {
    [CCM1Q_TYPE_KIND_UNSPECIFIED] = ref_unspecified_kind_description,
    [CCM1Q_TYPE_KIND_VOID] = ref_void_kind_description,
    [CCM1Q_TYPE_KIND_CHAR] = ref_char_kind_description,
    [CCM1Q_TYPE_KIND_SHORT] = ref_short_kind_description,
    [CCM1Q_TYPE_KIND_INT] = ref_int_kind_description,
    [CCM1Q_TYPE_KIND_LONG] = ref_long_kind_description,
    [CCM1Q_TYPE_KIND_FLOAT] = ref_float_kind_description,
    [CCM1Q_TYPE_KIND_DOUBLE] = ref_double_kind_description,
    [CCM1Q_TYPE_KIND_LONG_DOUBLE] = ref_long_double_kind_description,
    [CCM1Q_TYPE_KIND_ENUM] = ref_enum_kind_description,
    [CCM1Q_TYPE_KIND_STRUCT] = ref_struct_kind_description,
    [CCM1Q_TYPE_KIND_BIT_FIELD] = ref_bit_field_kind_description,
    [CCM1Q_TYPE_KIND_UNION] = ref_union_kind_description,
    [CCM1Q_TYPE_KIND_ALTERNATE_CHAR] = ref_alternate_char_kind_description,
    [CCM1Q_TYPE_KIND_LONG_LONG] = ref_long_long_kind_description,
    [CCM1Q_TYPE_KIND_WIDE_CHAR] = ref_wide_char_kind_description,
};
static uint8_t address_conversion CCM1Q_DATA_AT(address_conversion) = 0;
CCM1Q_ZERO_SPAN(3);
static uint8_t unspecified_kind_description[4] CCM1Q_DATA_AT(unspecified_kind_description) = {0};
static char void_kind_description[8] CCM1Q_DATA_AT(void_kind_description) = "void";
static char char_kind_description[8] CCM1Q_DATA_AT(char_kind_description) = "char";
static char short_kind_description[8] CCM1Q_DATA_AT(short_kind_description) = "short";
static char int_kind_description[4] CCM1Q_DATA_AT(int_kind_description) = "int";
static char long_kind_description[8] CCM1Q_DATA_AT(long_kind_description) = "long";
static char float_kind_description[8] CCM1Q_DATA_AT(float_kind_description) = "float";
static char double_kind_description[8] CCM1Q_DATA_AT(double_kind_description) = "double";
static char long_double_kind_description[12] CCM1Q_DATA_AT(long_double_kind_description) = "long double";
static char enum_kind_description[8] CCM1Q_DATA_AT(enum_kind_description) = "enum";
static char struct_kind_description[8] CCM1Q_DATA_AT(struct_kind_description) = "struct";
static char bit_field_kind_description[4] CCM1Q_DATA_AT(bit_field_kind_description) = "int";
static char union_kind_description[8] CCM1Q_DATA_AT(union_kind_description) = "union";
static char alternate_char_kind_description[8] CCM1Q_DATA_AT(alternate_char_kind_description) = "char";
static char long_long_kind_description[12] CCM1Q_DATA_AT(long_long_kind_description) = "long long";
static char wide_char_kind_description[8] CCM1Q_DATA_AT(wide_char_kind_description) = "wchar_t";
static char text_array[8] CCM1Q_DATA_AT(text_array) = "array";
static char text_function[12] CCM1Q_DATA_AT(text_function) = "function";
static uint8_t str_empty_conversion_warning[4] CCM1Q_DATA_AT(str_empty_conversion_warning) = {0};
static char text_array_2[8] CCM1Q_DATA_AT(text_array_2) = "array";
static char text_function_3[12] CCM1Q_DATA_AT(text_function_3) = "function";
static char text_need_pointer_operand_for_o[40] CCM1Q_DATA_AT(text_need_pointer_operand_for_o) = "need pointer operand for *, ->, or []";
static char str_op_negate[4] CCM1Q_DATA_AT(str_op_negate) = "-";
static char str_op_unary_plus[4] CCM1Q_DATA_AT(str_op_unary_plus) = "+";
static char complement_diagnostic_operator[4] CCM1Q_DATA_AT(complement_diagnostic_operator) = "~";
static char text_need_pointer_operand_for_o_2[40] CCM1Q_DATA_AT(text_need_pointer_operand_for_o_2) = "need pointer operand for *, ->, or []";
static char text_cannot_access_zero_sized_object[32] CCM1Q_DATA_AT(text_cannot_access_zero_sized_object) = "cannot access zero sized object";
static char text_invalid_operand_for_or[32] CCM1Q_DATA_AT(text_invalid_operand_for_or) = "invalid operand for ++ or --";
static char text_typedef_must_declare_a_name[28] CCM1Q_DATA_AT(text_typedef_must_declare_a_name) = "typedef must declare a name";
static char text_anonymous_union_cannot_be_static[40] CCM1Q_DATA_AT(text_anonymous_union_cannot_be_static) = "anonymous union cannot be static member";
static char text_global_anonymous_union_must_be_s[40] CCM1Q_DATA_AT(text_global_anonymous_union_must_be_s) = "global anonymous union must be static";
static char text_function_member_illegal_in_anony[44] CCM1Q_DATA_AT(text_function_member_illegal_in_anony) = "function member illegal in anonymous union";
static char text_private_protected_member_illegal[52] CCM1Q_DATA_AT(text_private_protected_member_illegal) = "private/protected member illegal in anonymous union";
static char text_redefinition_of_tag_s_2[28] CCM1Q_DATA_AT(text_redefinition_of_tag_s_2) = "redefinition of tag '%s'";
static char text_invalid_use_of_type_s_4[28] CCM1Q_DATA_AT(text_invalid_use_of_type_s_4) = "invalid use of type '%s'";
static char text_doanon[8] CCM1Q_DATA_AT(text_doanon) = "doanon";
static char text_doanon_2[8] CCM1Q_DATA_AT(text_doanon_2) = "doanon";
static char text_anonref[8] CCM1Q_DATA_AT(text_anonref) = "anonref";
static char text_union_member_s_is_class_with_c[44] CCM1Q_DATA_AT(text_union_member_s_is_class_with_c) = "union member '%s' is class with constructor";
static char text_union_member_s_is_class_with_d[44] CCM1Q_DATA_AT(text_union_member_s_is_class_with_d) = "union member '%s' is class with destructor";
static char text_union_member_s_is_class_with_a[52] CCM1Q_DATA_AT(text_union_member_s_is_class_with_a) = "union member '%s' is class with assignment operator";
static char text_function_s_differs_from_virtu[56] CCM1Q_DATA_AT(text_function_s_differs_from_virtu) = "function '%s' differs from virtual in return type only";
static char str_may_hide_virtual_function[44] CCM1Q_DATA_AT(str_may_hide_virtual_function) = "\031" "function '%s' may hide virtual function(s)";
static char text_vtpoff[8] CCM1Q_DATA_AT(text_vtpoff) = "vtpoff";
static char text_pvcnt[8] CCM1Q_DATA_AT(text_pvcnt) = "pvcnt";
static char text_vtp_set[8] CCM1Q_DATA_AT(text_vtp_set) = "vtp_set";
static char text_vt_gen[8] CCM1Q_DATA_AT(text_vt_gen) = "vt_gen";
static char text_virtual_function_s_s_is_amb[40] CCM1Q_DATA_AT(text_virtual_function_s_s_is_amb) = "virtual function '%s::%s' is ambiguous";
static char text_vt_gen_2[8] CCM1Q_DATA_AT(text_vt_gen_2) = "vt_gen";
static char str_vtable_pure_entry_prefix[4] CCM1Q_DATA_AT(str_vtable_pure_entry_prefix) = "_";
static char text_vt_gen2[8] CCM1Q_DATA_AT(text_vt_gen2) = "vt_gen2";
static char str_vtable_function_entry_prefix[4] CCM1Q_DATA_AT(str_vtable_function_entry_prefix) = "_";
static char text_pure_error[12] CCM1Q_DATA_AT(text_pure_error) = "_pure_error";
static uint8_t signal_restore CCM1Q_DATA_AT(signal_restore) = 1;
CCM1Q_ZERO_SPAN(7);
static int32_t signal_list CCM1Q_DATA_AT(signal_list) = 2;
CCM1Q_ZERO_SPAN(4);
static uint32_t next_pool_tag_storage CCM1Q_DATA_AT(next_pool_tag_storage) = 0;
static char text_virtual_space[16] CCM1Q_DATA_AT(text_virtual_space) = "virtual space";
static char text_c[8] CCM1Q_DATA_AT(text_c) = "(%c) ";
static uint8_t bad_pool_buffer_size_context_storage[4] CCM1Q_DATA_AT(bad_pool_buffer_size_context_storage) = {0};
static char text_vopen_blksz[12] CCM1Q_DATA_AT(text_vopen_blksz) = "vopen blksz";
static char bad_pool_buffer_size_line_end[4] CCM1Q_DATA_AT(bad_pool_buffer_size_line_end) = "\n";
static char text_c_2[8] CCM1Q_DATA_AT(text_c_2) = "(%c) ";
static uint8_t bad_pool_buffers_per_set_context_storage[4] CCM1Q_DATA_AT(bad_pool_buffers_per_set_context_storage) = {0};
static char text_vopen_bufs_per_set[20] CCM1Q_DATA_AT(text_vopen_bufs_per_set) = "vopen bufs_per_set";
static char bad_pool_capacity_line_end[4] CCM1Q_DATA_AT(bad_pool_capacity_line_end) = "\n";
static char text_c_4[8] CCM1Q_DATA_AT(text_c_4) = "(%c) ";
static uint8_t bad_pool_set_count_context_storage[4] CCM1Q_DATA_AT(bad_pool_set_count_context_storage) = {0};
static char text_vopen_n_sets[16] CCM1Q_DATA_AT(text_vopen_n_sets) = "vopen n_sets";
static char bad_pool_group_power_line_end[4] CCM1Q_DATA_AT(bad_pool_group_power_line_end) = "\n";
static char text_bufd_ptrs[12] CCM1Q_DATA_AT(text_bufd_ptrs) = "bufd ptrs";
static char text_not_enough_memory_for_specified[48] CCM1Q_DATA_AT(text_not_enough_memory_for_specified) = "Not enough memory for specified -M=%ld option";
static char text_c_6[8] CCM1Q_DATA_AT(text_c_6) = "(%c) ";
static uint8_t pool_allocation_limit_context_storage[4] CCM1Q_DATA_AT(pool_allocation_limit_context_storage) = {0};
static char allocate_counted_trace_end[4] CCM1Q_DATA_AT(allocate_counted_trace_end) = "\n";
static char text_c_8[8] CCM1Q_DATA_AT(text_c_8) = "(%c) ";
static char pool_memory_message_prefix_storage[4] CCM1Q_DATA_AT(pool_memory_message_prefix_storage) = {0};
static char text_s_not_enough_memory[24] CCM1Q_DATA_AT(text_s_not_enough_memory) = "%s not enough memory";
static char pool_memory_failure_line_end[4] CCM1Q_DATA_AT(pool_memory_failure_line_end) = "\n";
static char text_n_sets_buf_descrs[20] CCM1Q_DATA_AT(text_n_sets_buf_descrs) = "n_sets buf descrs";
static char text_n_sets_bufs[12] CCM1Q_DATA_AT(text_n_sets_bufs) = "n_sets bufs";
static char text_n_sets_buf_descrs_2[20] CCM1Q_DATA_AT(text_n_sets_buf_descrs_2) = "n_sets buf descrs";
static char text_bufd_ptrs_2[16] CCM1Q_DATA_AT(text_bufd_ptrs_2) = "bufd ptrs - 2";
static char text_c_10[8] CCM1Q_DATA_AT(text_c_10) = "(%c) ";
static char pool_maximum_space_context_storage[4] CCM1Q_DATA_AT(pool_maximum_space_context_storage) = {0};
static char text_s_virtual_space_reached_max_siz[56] CCM1Q_DATA_AT(text_s_virtual_space_reached_max_siz) = "%s virtual space reached max size: use '-M disk=yes'";
static char bufd_ptrs_trace_end[4] CCM1Q_DATA_AT(bufd_ptrs_trace_end) = "\n";
static char text_vfree_l_x_not_a_virtual_in_sp[44] CCM1Q_DATA_AT(text_vfree_l_x_not_a_virtual_in_sp) = "vfree: (%lX) not a virtual in space (%s)\n";
static char text_c_12[8] CCM1Q_DATA_AT(text_c_12) = "(%c) ";
static uint8_t pool_release_context_storage[4] CCM1Q_DATA_AT(pool_release_context_storage) = {0};
static char vfree_trace_end[4] CCM1Q_DATA_AT(vfree_trace_end) = "\n";
static char text_buffers[8] CCM1Q_DATA_AT(text_buffers) = "buffers";
static char text_buf_descrs[12] CCM1Q_DATA_AT(text_buf_descrs) = "buf descrs";
static char text_buf_descr_ptrs[16] CCM1Q_DATA_AT(text_buf_descr_ptrs) = "buf descr ptrs";
static char text_virtual_space_2[16] CCM1Q_DATA_AT(text_virtual_space_2) = "virtual space";
static char text_data_8_8l_x[8] CCM1Q_DATA_AT(text_data_8_8l_x) = "%8.8lX";
static uint8_t identifier_extra_char CCM1Q_DATA_AT(identifier_extra_char) = 0x61;
CCM1Q_ZERO_SPAN(3);
static char hex_format_buffer[17] CCM1Q_DATA_AT(hex_format_buffer) = {0};
static uint8_t hex_format_alignment_padding[3] CCM1Q_DATA_AT(hex_format_alignment_padding) = {0};
static int32_t sign_bit_masks_below CCM1Q_DATA_AT(sign_bit_masks_below) = 0;
static uint32_t sign_bit_masks[34] CCM1Q_DATA_AT(sign_bit_masks) = {
    0x00000000u, 1u << 0, 1u << 1, 1u << 2, 1u << 3, 1u << 4, 1u << 5, 1u << 6,
    1u << 7, 1u << 8, 1u << 9, 1u << 10, 1u << 11, 1u << 12, 1u << 13, 1u << 14,
    1u << 15, 1u << 16, 1u << 17, 1u << 18, 1u << 19, 1u << 20, 1u << 21, 1u << 22,
    1u << 23, 1u << 24, 1u << 25, 1u << 26, 1u << 27, 1u << 28, 1u << 29, 1u << 30,
    1u << 31, 0x00000000u,
};

/* Masks for extracting or extending the low bits of an integer value. */
static uint32_t low_bit_masks[34] CCM1Q_DATA_AT(low_bit_masks) = {
    0x00000000,
    0x00000001,
    0x00000003,
    0x00000007,
    0x0000000f,
    0x0000001f,
    0x0000003f,
    0x0000007f,
    0x000000ff,
    0x000001ff,
    0x000003ff,
    0x000007ff,
    0x00000fff,
    0x00001fff,
    0x00003fff,
    0x00007fff,
    0x0000ffff,
    0x0001ffff,
    0x0003ffff,
    0x0007ffff,
    0x000fffff,
    0x001fffff,
    0x003fffff,
    0x007fffff,
    0x00ffffff,
    0x01ffffff,
    0x03ffffff,
    0x07ffffff,
    0x0fffffff,
    0x1fffffff,
    0x3fffffff,
    0x7fffffff,
    0xffffffff,
    0x00000000,
};

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(l_r_template, text_l_r_8, 0)
CCM1Q_DATA_ALIAS(lr_4_template, text_l_r_10, 0)
CCM1Q_DATA_ALIAS(l_r_template_2, text_l_r_12, 0)
CCM1Q_DATA_ALIAS(lr_6_template, text_l_r_14, 0)
CCM1Q_DATA_ALIAS(signed_bit_field_operand_template, text_lol, 0)
CCM1Q_DATA_ALIAS(unsigned_bit_field_operand_template, text_lol_0, 0)
CCM1Q_DATA_ALIAS(str_tok_chr, text_tok_chr, 0)
CCM1Q_DATA_ALIAS(peephole_word_increment_pattern, peephole_word_increment_pattern, 0)
CCM1Q_DATA_ALIAS(peephole_word_test_pattern, peephole_word_test_pattern, 0)
CCM1Q_DATA_ALIAS(peephole_compare_decrement_pattern, peephole_compare_decrement_pattern, 0)
CCM1Q_DATA_ALIAS(peephole_move_decrement_pattern, peephole_move_decrement_pattern, 0)
CCM1Q_DATA_ALIAS(peephole_increment_destination_pattern, peephole_increment_destination_pattern, 0)
CCM1Q_DATA_ALIAS(peephole_compare_increment_pattern, peephole_compare_increment_pattern, 0)
CCM1Q_DATA_ALIAS(peephole_move_from_address_pattern, peephole_move_from_address_pattern, 0)
CCM1Q_DATA_ALIAS(peephole_long_test_replacement, peephole_long_test_replacement, 0)
CCM1Q_DATA_ALIAS(peephole_reverse_long_move_pattern, peephole_reverse_long_move_pattern, 0)
CCM1Q_DATA_ALIAS(peep_rewrite_text, peep_rewrite_text, 0)
CCM1Q_DATA_ALIAS(str_peeplab_bad_state, text_peeplab_bad_state, 0)
CCM1Q_DATA_ALIAS(str_peeplab, text_peeplab, 0)
CCM1Q_DATA_ALIAS(str_peepcmts_bad_state, text_peepcmts_bad_state, 0)
CCM1Q_DATA_ALIAS(str_peepcmtc_bad_state, text_peepcmtc_bad_state, 0)
CCM1Q_DATA_ALIAS(str_bne_3, text_bne, 0)
CCM1Q_DATA_ALIAS(str_beq, text_beq, 0)
CCM1Q_DATA_ALIAS(str_bra, text_bra, 0)
CCM1Q_DATA_ALIAS(peep_branch_prefix, peep_branch_prefix, 0)
CCM1Q_DATA_ALIAS(str_move_w_d, text_move_w_d, 0)
CCM1Q_DATA_ALIAS(peep_move_w_comma_d, peep_move_w_comma_d, 0)
CCM1Q_DATA_ALIAS(str_subq_w_1_d, text_subq_w_1_d, 0)
CCM1Q_DATA_ALIAS(str_move_l_d, text_move_l_d, 0)
CCM1Q_DATA_ALIAS(peep_move_l_comma_a, peep_move_l_comma_a, 0)
CCM1Q_DATA_ALIAS(str_move_l_d_3, text_move_l_d_2, 0)
CCM1Q_DATA_ALIAS(peep_move_l_comma_d, peep_move_l_comma_d, 0)
CCM1Q_DATA_ALIAS(auto_load_flags, auto_load_flags, 0)
CCM1Q_DATA_ALIAS(str_cpytrklist, text_cpytrklist, 0)
CCM1Q_DATA_ALIAS(str_copytlist, text_copytlist, 0)
CCM1Q_DATA_ALIAS(str_adding_r_rdmem_used, text_adding_r_s_rdmem_d_used_l, 0)
CCM1Q_DATA_ALIAS(str_settrklist, text_settrklist, 0)
CCM1Q_DATA_ALIAS(str_settrklist_theass_regs_0x, text_settrklist_theass_regs_0x_lx, 0)
CCM1Q_DATA_ALIAS(str_settrklist_r_rdmem_use, text_settrklist_r_s_rdmem_d_use, 0)
CCM1Q_DATA_ALIAS(str_removing_r_rdmem_used, text_removing_r_s_rdmem_d_used, 0)
CCM1Q_DATA_ALIAS(str_inveflag_eflag_0x, text_inveflag_eflag_0x_x, 0)
CCM1Q_DATA_ALIAS(str_inveflag, text_inveflag_s, 0)
CCM1Q_DATA_ALIAS(str_invexp1_en, text_invexp1_en, 0)
CCM1Q_DATA_ALIAS(invalidated_register_trace_end, invalidated_register_trace_end, 0)
CCM1Q_DATA_ALIAS(str_invexp1, text_invexp1_s, 0)
CCM1Q_DATA_ALIAS(str_invmem_tc, text_invmem_tc_d, 0)
CCM1Q_DATA_ALIAS(str_tcode_track_en_type_trktc, text_tcode_track_en_type_trktc, 0)
CCM1Q_DATA_ALIAS(str_chkalias_tcb, text_chkalias_tcb, 0)
CCM1Q_DATA_ALIAS(str_chkalias, text_chkalias, 0)
CCM1Q_DATA_ALIAS(str_trkenr, text_trkenr, 0)
CCM1Q_DATA_ALIAS(str_trkenr_r_rdmem_used, text_trkenr_r_s_rdmem_d_used_l, 0)
CCM1Q_DATA_ALIAS(str_trkass, text_trkass, 0)
CCM1Q_DATA_ALIAS(str_trkreg_r_en, text_trkreg_r_s_en, 0)
CCM1Q_DATA_ALIAS(str_dupflg_eind_regs, text_dupflg_d_eind_x_regs_lx, 0)
CCM1Q_DATA_ALIAS(str_trkadd, text_trkadd, 0)
CCM1Q_DATA_ALIAS(str_not_completely_defined, text_s_s_not_completely_defined, 0)
CCM1Q_DATA_ALIAS(differing_function_argument_size_warning, differing_function_argument_size_warning_storage, 0)
CCM1Q_DATA_ALIAS(str_variable_being_compared_to_ou, text_s_variable_being_compared_to_ou, 0)
CCM1Q_DATA_ALIAS(char_kind_code, char_kind_code, 0)
CCM1Q_DATA_ALIAS(void_type_header, void_type_header_storage, 0)
CCM1Q_DATA_ALIAS(signed_char_type_header, signed_char_type_header, 0)
CCM1Q_DATA_ALIAS(shift_count_type, shift_count_type, 0)
CCM1Q_DATA_ALIAS(short_type_header, short_type_header, 0)
CCM1Q_DATA_ALIAS(unsigned_short_type_header, short_type_header, 8)
CCM1Q_DATA_ALIAS(int_type_header, int_type_header, 0)
CCM1Q_DATA_ALIAS(unsigned_int_type_header, unsigned_int_type_header, 0)
CCM1Q_DATA_ALIAS(long_type_header, long_type_header, 0)
CCM1Q_DATA_ALIAS(unsigned_long_type_header, unsigned_long_type_header, 0)
CCM1Q_DATA_ALIAS(str_isfcncd_no_barg, text_isfcncd_no_barg, 0)
CCM1Q_DATA_ALIAS(str_ispvol_not_ptr, text_ispvol_not_ptr, 0)
CCM1Q_DATA_ALIAS(str_tcode, text_tcode_d, 0)
CCM1Q_DATA_ALIAS(unnamed_incomplete_type_text, unnamed_incomplete_type_text_storage, 0)
CCM1Q_DATA_ALIAS(str_invalid_zero_sized_object, text_invalid_zero_sized_object, 0)
CCM1Q_DATA_ALIAS(destination_parameter_object_name, destination_parameter_object_name, 0)
CCM1Q_DATA_ALIAS(source_parameter_object_name, source_parameter_object_name, 0)
CCM1Q_DATA_ALIAS(remaining_parameter_object_name, remaining_parameter_object_name, 0)
CCM1Q_DATA_ALIAS(str_signed, text_data_signed_3, 0)
CCM1Q_DATA_ALIAS(str_unsigned_6, text_data_unsigned_6, 0)
CCM1Q_DATA_ALIAS(return_convention_mismatch_warning, return_convention_mismatch_warning_storage, 0)
CCM1Q_DATA_ALIAS(complete_source_argument_context, complete_source_argument_context_storage, 0)
CCM1Q_DATA_ALIAS(complete_target_argument_context, complete_target_argument_context_storage, 0)
CCM1Q_DATA_ALIAS(incomplete_function_argument_size_warning, incomplete_function_argument_size_warning_storage, 0)
CCM1Q_DATA_ALIAS(empty_target_signature_context, empty_target_signature_context_storage, 0)
CCM1Q_DATA_ALIAS(empty_source_signature_context, empty_source_signature_context_storage, 0)
CCM1Q_DATA_ALIAS(str_invalid_type_combination, text_invalid_type_combination, 0)
CCM1Q_DATA_ALIAS(str_tag_already_defined, text_tag_s_already_defined, 0)
CCM1Q_DATA_ALIAS(str_invalid_use_of_type, text_invalid_use_of_type_s, 0)
CCM1Q_DATA_ALIAS(tag_mark_name_a, tag_mark_name_a, 0)
CCM1Q_DATA_ALIAS(str_redefinition_of_tag, text_redefinition_of_tag_s, 0)
CCM1Q_DATA_ALIAS(str_invalid_use_of_type_3, text_invalid_use_of_type_s_2, 0)
CCM1Q_DATA_ALIAS(tag_mark_name_b, tag_mark_name_b, 0)
CCM1Q_DATA_ALIAS(str_illegal_use_of_inline, text_illegal_use_of_inline, 0)
CCM1Q_DATA_ALIAS(str_linkage_specifier_not_valid_in_t, text_linkage_specifier_not_valid_in_t, 0)
CCM1Q_DATA_ALIAS(str_unrecognized_linkage_type_specif, text_unrecognized_linkage_type_specif, 0)
CCM1Q_DATA_ALIAS(str_storage_class_not_combinable_wit, text_storage_class_not_combinable_wit, 0)
CCM1Q_DATA_ALIAS(str_template_preceded_by_illegal_s, text_template_preceded_by_illegal_s, 0)
CCM1Q_DATA_ALIAS(str_cannot_test_non_scalar_type, text_cannot_test_non_scalar_type, 0)
CCM1Q_DATA_ALIAS(str_invalid_operand_to_take_address_o, text_invalid_operand_to_take_address_o, 0)
CCM1Q_DATA_ALIAS(str_cannot_take_address_of_register, text_cannot_take_address_of_register, 0)
CCM1Q_DATA_ALIAS(str_cannot_take_address_of_field, text_cannot_take_address_of_field, 0)
CCM1Q_DATA_ALIAS(cast_word_to, cast_word_to, 0)
CCM1Q_DATA_ALIAS(cast_word_from, cast_word_from, 0)
CCM1Q_DATA_ALIAS(str_cannot_cast, text_cannot_cast_s_s, 0)
CCM1Q_DATA_ALIAS(str_cannot_convert_between_floats_an, text_cannot_convert_between_floats_an, 0)
CCM1Q_DATA_ALIAS(base_type_names, base_type_names, 0)
CCM1Q_DATA_ALIAS(address_conversion, address_conversion, 0)
CCM1Q_DATA_ALIAS(ref_unspecified_kind_description, unspecified_kind_description, 0)
CCM1Q_DATA_ALIAS(ref_void_kind_description, void_kind_description, 0)
CCM1Q_DATA_ALIAS(ref_char_kind_description, char_kind_description, 0)
CCM1Q_DATA_ALIAS(ref_short_kind_description, short_kind_description, 0)
CCM1Q_DATA_ALIAS(ref_int_kind_description, int_kind_description, 0)
CCM1Q_DATA_ALIAS(ref_long_kind_description, long_kind_description, 0)
CCM1Q_DATA_ALIAS(ref_float_kind_description, float_kind_description, 0)
CCM1Q_DATA_ALIAS(ref_double_kind_description, double_kind_description, 0)
CCM1Q_DATA_ALIAS(ref_long_double_kind_description, long_double_kind_description, 0)
CCM1Q_DATA_ALIAS(ref_enum_kind_description, enum_kind_description, 0)
CCM1Q_DATA_ALIAS(ref_struct_kind_description, struct_kind_description, 0)
CCM1Q_DATA_ALIAS(ref_bit_field_kind_description, bit_field_kind_description, 0)
CCM1Q_DATA_ALIAS(ref_union_kind_description, union_kind_description, 0)
CCM1Q_DATA_ALIAS(ref_alternate_char_kind_description, alternate_char_kind_description, 0)
CCM1Q_DATA_ALIAS(ref_long_long_kind_description, long_long_kind_description, 0)
CCM1Q_DATA_ALIAS(ref_wide_char_kind_description, wide_char_kind_description, 0)
CCM1Q_DATA_ALIAS(str_array, text_array, 0)
CCM1Q_DATA_ALIAS(str_function_3, text_function, 0)
CCM1Q_DATA_ALIAS(str_empty_conversion_warning, str_empty_conversion_warning, 0)
CCM1Q_DATA_ALIAS(str_array_3, text_array_2, 0)
CCM1Q_DATA_ALIAS(str_function_5, text_function_3, 0)
CCM1Q_DATA_ALIAS(str_need_pointer_operand_for_o, text_need_pointer_operand_for_o, 0)
CCM1Q_DATA_ALIAS(str_op_negate, str_op_negate, 0)
CCM1Q_DATA_ALIAS(str_op_unary_plus, str_op_unary_plus, 0)
CCM1Q_DATA_ALIAS(complement_diagnostic_operator, complement_diagnostic_operator, 0)
CCM1Q_DATA_ALIAS(str_need_pointer_operand_for_o_3, text_need_pointer_operand_for_o_2, 0)
CCM1Q_DATA_ALIAS(str_cannot_access_zero_sized_object, text_cannot_access_zero_sized_object, 0)
CCM1Q_DATA_ALIAS(str_invalid_operand_for_or, text_invalid_operand_for_or, 0)
CCM1Q_DATA_ALIAS(str_function_differs_from_virtu, text_function_s_differs_from_virtu, 0)
CCM1Q_DATA_ALIAS(str_may_hide_virtual_function, str_may_hide_virtual_function, 0)
CCM1Q_DATA_ALIAS(str_vtpoff, text_vtpoff, 0)
CCM1Q_DATA_ALIAS(str_pvcnt, text_pvcnt, 0)
CCM1Q_DATA_ALIAS(str_vtp_set, text_vtp_set, 0)
CCM1Q_DATA_ALIAS(str_vt_gen, text_vt_gen, 0)
CCM1Q_DATA_ALIAS(str_virtual_function_is_amb, text_virtual_function_s_s_is_amb, 0)
CCM1Q_DATA_ALIAS(str_vt_gen_2, text_vt_gen_2, 0)
CCM1Q_DATA_ALIAS(str_vtable_pure_entry_prefix, str_vtable_pure_entry_prefix, 0)
CCM1Q_DATA_ALIAS(str_vt_gen2, text_vt_gen2, 0)
CCM1Q_DATA_ALIAS(str_vtable_function_entry_prefix, str_vtable_function_entry_prefix, 0)
CCM1Q_DATA_ALIAS(str_pure_error, text_pure_error, 0)
CCM1Q_DATA_ALIAS(signal_restore, signal_restore, 0)
CCM1Q_DATA_ALIAS(signal_list, signal_list, 0)
CCM1Q_DATA_ALIAS(next_pool_tag, next_pool_tag_storage, 0)
CCM1Q_DATA_ALIAS(str_virtual_space, text_virtual_space, 0)
CCM1Q_DATA_ALIAS(str_empty_26, text_c, 0)
CCM1Q_DATA_ALIAS(bad_pool_buffer_size_context, bad_pool_buffer_size_context_storage, 0)
CCM1Q_DATA_ALIAS(str_vopen_blksz, text_vopen_blksz, 0)
CCM1Q_DATA_ALIAS(bad_pool_buffer_size_line_end, bad_pool_buffer_size_line_end, 0)
CCM1Q_DATA_ALIAS(str_empty_28, text_c_2, 0)
CCM1Q_DATA_ALIAS(bad_pool_buffers_per_set_context, bad_pool_buffers_per_set_context_storage, 0)
CCM1Q_DATA_ALIAS(str_vopen_bufs_per_set, text_vopen_bufs_per_set, 0)
CCM1Q_DATA_ALIAS(bad_pool_capacity_line_end, bad_pool_capacity_line_end, 0)
CCM1Q_DATA_ALIAS(str_empty_30, text_c_4, 0)
CCM1Q_DATA_ALIAS(bad_pool_set_count_context, bad_pool_set_count_context_storage, 0)
CCM1Q_DATA_ALIAS(str_vopen_n_sets, text_vopen_n_sets, 0)
CCM1Q_DATA_ALIAS(bad_pool_group_power_line_end, bad_pool_group_power_line_end, 0)
CCM1Q_DATA_ALIAS(str_bufd_ptrs, text_bufd_ptrs, 0)
CCM1Q_DATA_ALIAS(str_not_enough_memory_for_specified, text_not_enough_memory_for_specified, 0)
CCM1Q_DATA_ALIAS(str_empty_32, text_c_6, 0)
CCM1Q_DATA_ALIAS(pool_allocation_limit_context, pool_allocation_limit_context_storage, 0)
CCM1Q_DATA_ALIAS(allocate_counted_trace_end, allocate_counted_trace_end, 0)
CCM1Q_DATA_ALIAS(pool_memory_message_prefix, pool_memory_message_prefix_storage, 0)
CCM1Q_DATA_ALIAS(str_n_sets_buf_descrs, text_n_sets_buf_descrs, 0)
CCM1Q_DATA_ALIAS(str_n_sets_bufs, text_n_sets_bufs, 0)
CCM1Q_DATA_ALIAS(str_n_sets_buf_descrs_3, text_n_sets_buf_descrs_2, 0)
CCM1Q_DATA_ALIAS(str_bufd_ptrs_2, text_bufd_ptrs_2, 0)
CCM1Q_DATA_ALIAS(str_empty_34, text_c_10, 0)
CCM1Q_DATA_ALIAS(pool_maximum_space_context, pool_maximum_space_context_storage, 0)
CCM1Q_DATA_ALIAS(str_virtual_space_reached_max_siz, text_s_virtual_space_reached_max_siz, 0)
CCM1Q_DATA_ALIAS(bufd_ptrs_trace_end, bufd_ptrs_trace_end, 0)
CCM1Q_DATA_ALIAS(str_vfree_not_a_virtual_in_sp, text_vfree_l_x_not_a_virtual_in_sp, 0)
CCM1Q_DATA_ALIAS(str_empty_36, text_c_12, 0)
CCM1Q_DATA_ALIAS(pool_release_context, pool_release_context_storage, 0)
CCM1Q_DATA_ALIAS(vfree_trace_end, vfree_trace_end, 0)
CCM1Q_DATA_ALIAS(str_buffers, text_buffers, 0)
CCM1Q_DATA_ALIAS(str_buf_descrs, text_buf_descrs, 0)
CCM1Q_DATA_ALIAS(str_buf_descr_ptrs, text_buf_descr_ptrs, 0)
CCM1Q_DATA_ALIAS(str_virtual_space_3, text_virtual_space_2, 0)
CCM1Q_DATA_ALIAS(str_empty_38, text_data_8_8l_x, 0)
CCM1Q_DATA_ALIAS(identifier_extra_char, identifier_extra_char, 0)
CCM1Q_DATA_ALIAS(hex_format_buffer, hex_format_buffer, 0)
CCM1Q_DATA_ALIAS(hex_format_alignment_padding, hex_format_alignment_padding, 0)
CCM1Q_DATA_ALIAS(sign_bit_masks_below, sign_bit_masks_below, 0)
CCM1Q_DATA_ALIAS(sign_bit_masks, sign_bit_masks, 0)
CCM1Q_DATA_ALIAS(low_bit_masks, low_bit_masks, 0)
