/* Operand formatting and assembly listing text. */

static char single_float_word_template[8] CCM1Q_DATA_AT(single_float_word_template) = "{$0:0}";
static char wide_float_word_pair_template[16] CCM1Q_DATA_AT(wide_float_word_pair_template) = "{$0:0}{$0:1}";
static char lowest_set_bit_templates[][4] CCM1Q_DATA_AT(lowest_set_bit_templates) = {
    "$%", "$%", "$%",
    "$%", "$%", "$%",
    "$%", "$%", "$%",
};
static char lowest_clear_bit_templates[][4] CCM1Q_DATA_AT(lowest_clear_bit_templates) = {
    "$~", "$~", "$~",
    "$~", "$~", "$~",
    "$~", "$~", "$~",
};
static char text_r_l[12] CCM1Q_DATA_AT(text_r_l) = "{$r}($l)";
static char text_r_l_2[12] CCM1Q_DATA_AT(text_r_l_2) = "{$r}($l)";
static char text_r_l_4[12] CCM1Q_DATA_AT(text_r_l_4) = "{$r}($l)";
static char text_r_l_6[12] CCM1Q_DATA_AT(text_r_l_6) = "{$r}{$l}";
static char text_r_l_8[12] CCM1Q_DATA_AT(text_r_l_8) = "({$r},$l)";
static char text_lw[8] CCM1Q_DATA_AT(text_lw) = "$l.W";
static char text_ll[8] CCM1Q_DATA_AT(text_ll) = "$l.L";
static char text_l_w_2[8] CCM1Q_DATA_AT(text_l_w_2) = "$l.W*2";
static char text_l_w_4[8] CCM1Q_DATA_AT(text_l_w_4) = "$l.W*4";
static char text_l_w_8[8] CCM1Q_DATA_AT(text_l_w_8) = "$l.W*8";
static char text_l_l_2[8] CCM1Q_DATA_AT(text_l_l_2) = "$l.L*2";
static char text_l_l_4[8] CCM1Q_DATA_AT(text_l_l_4) = "$l.L*4";
static char text_l_l_8[8] CCM1Q_DATA_AT(text_l_l_8) = "$l.L*8";
static char text_data_2_r_l[16] CCM1Q_DATA_AT(text_data_2_r_l) = "{2*$r}(,{$l})";
static char text_data_4_r_l[16] CCM1Q_DATA_AT(text_data_4_r_l) = "{4*$r}(,{$l})";
static char text_data_8_r_l[16] CCM1Q_DATA_AT(text_data_8_r_l) = "{8*$r}(,{$l})";
static char text_l_1_l_2_w_2[20] CCM1Q_DATA_AT(text_l_1_l_2_w_2) = "{$l:1}(,{$l:2.W*2})";
static char text_l_1_l_2_w_4[20] CCM1Q_DATA_AT(text_l_1_l_2_w_4) = "{$l:1}(,{$l:2.W*4})";
static char text_l_1_l_2_w_8[20] CCM1Q_DATA_AT(text_l_1_l_2_w_8) = "{$l:1}(,{$l:2.W*8})";
static char text_data_2_r_l_2[16] CCM1Q_DATA_AT(text_data_2_r_l_2) = "{2*$r}(,{$l})";
static char text_data_4_r_l_2[16] CCM1Q_DATA_AT(text_data_4_r_l_2) = "{4*$r}(,{$l})";
static char text_data_8_r_l_2[16] CCM1Q_DATA_AT(text_data_8_r_l_2) = "{8*$r}(,{$l})";
static char text_l_1_l_2_l_2[20] CCM1Q_DATA_AT(text_l_1_l_2_l_2) = "{$l:1}(,{$l:2.L*2})";
static char text_l_1_l_2_l_4[20] CCM1Q_DATA_AT(text_l_1_l_2_l_4) = "{$l:1}(,{$l:2.L*4})";
static char text_l_1_l_2_l_8[20] CCM1Q_DATA_AT(text_l_1_l_2_l_8) = "{$l:1}(,{$l:2.L*8})";
static char text_r_l_10[12] CCM1Q_DATA_AT(text_r_l_10) = "{$r}(,{$l})";
static char a0_l[12] CCM1Q_DATA_AT(a0_l) = "{0}(,{$l})";
static char text_l1_l2[16] CCM1Q_DATA_AT(text_l1_l2) = "{$l:1}(,{$l:2})";
static char text_r_l_12[12] CCM1Q_DATA_AT(text_r_l_12) = "{$r}(,{$l})";
static char text_r_l_14[12] CCM1Q_DATA_AT(text_r_l_14) = "{$r}(,{$l})";
static char text_r_l_16[12] CCM1Q_DATA_AT(text_r_l_16) = "{$r}({$l},)";
static char a0_l_0[12] CCM1Q_DATA_AT(a0_l_0) = "{0}({$l},)";
static char text_r_l_18[12] CCM1Q_DATA_AT(text_r_l_18) = "{$r}({$l},)";
static char text_r_l_20[12] CCM1Q_DATA_AT(text_r_l_20) = "{$r}({$l},)";
static char text_l_r[8] CCM1Q_DATA_AT(text_l_r) = "$l,$r";
static char text_l_1_l_2_r[16] CCM1Q_DATA_AT(text_l_1_l_2_r) = "{$l:1}($l:2,$r)";
static char text_r_1_l_r_2[16] CCM1Q_DATA_AT(text_r_1_l_r_2) = "{$r:1}($l,$r:2)";
static char text_l_r_2[12] CCM1Q_DATA_AT(text_l_r_2) = "{$l}($r)";
static char a0_l_1[8] CCM1Q_DATA_AT(a0_l_1) = "{0}($l)";
static char text_l_1_l_2_r_2[16] CCM1Q_DATA_AT(text_l_1_l_2_r_2) = "{$l:1}($l:2,$r)";
static char text_r_1_l_r_2_2[16] CCM1Q_DATA_AT(text_r_1_l_r_2_2) = "{$r:1}($l,$r:2)";
static char text_l_r_4[12] CCM1Q_DATA_AT(text_l_r_4) = "{$l}($r)";
static char text_l_1_l_2_r_4[16] CCM1Q_DATA_AT(text_l_1_l_2_r_4) = "{$l:1}($l:2,$r)";
static char text_r_1_l_r_2_4[16] CCM1Q_DATA_AT(text_r_1_l_r_2_4) = "{$r:1}($l,$r:2)";
static char text_l_r_6[12] CCM1Q_DATA_AT(text_l_r_6) = "{$l}($r)";
static char a0_w[8] CCM1Q_DATA_AT(a0_w) = "($0).W";
static char a0_w_0[8] CCM1Q_DATA_AT(a0_w_0) = "($0).W";
static char a0_zpc[12] CCM1Q_DATA_AT(a0_zpc) = "(($0)$z,PC)";
static char indirect_left_operand_template[8] CCM1Q_DATA_AT(indirect_left_operand_template) = "($l)";
static char text_l0[8] CCM1Q_DATA_AT(text_l0) = "$l:0";
static char text_l0_0[8] CCM1Q_DATA_AT(text_l0_0) = "$l:0";
static char text_l0_1[8] CCM1Q_DATA_AT(text_l0_1) = "$l:0";
static char text_l0_2[8] CCM1Q_DATA_AT(text_l0_2) = "$l:0";
static char text_l0_3[8] CCM1Q_DATA_AT(text_l0_3) = "$l:0";
static char text_l0_4[8] CCM1Q_DATA_AT(text_l0_4) = "$l:0";
static char text_l0_5[8] CCM1Q_DATA_AT(text_l0_5) = "$l:0";
static char text_l0_6[8] CCM1Q_DATA_AT(text_l0_6) = "$l:0";
static char text_l0_7[8] CCM1Q_DATA_AT(text_l0_7) = "$l:0";
static char text_l0_8[8] CCM1Q_DATA_AT(text_l0_8) = "$l:0";
static char address_register_indirect_template[8] CCM1Q_DATA_AT(address_register_indirect_template) = "($l)";
static char address_register_indirect_alternate_template[8] CCM1Q_DATA_AT(address_register_indirect_alternate_template) = "($l)";
static char grouped_address_indirect_template[8] CCM1Q_DATA_AT(grouped_address_indirect_template) = "({$l})";
static char a0_5[4] CCM1Q_DATA_AT(a0_5) = "#$0";
static char a0_6[4] CCM1Q_DATA_AT(a0_6) = "#$0";
static char immediate_left_operand_template[4] CCM1Q_DATA_AT(immediate_left_operand_template) = "#$l";
static char a0_7[4] CCM1Q_DATA_AT(a0_7) = "#$0";
static char immediate_left_operand_alternate_template[4] CCM1Q_DATA_AT(immediate_left_operand_alternate_template) = "#$l";
static char a0_8[4] CCM1Q_DATA_AT(a0_8) = "#$0";
static char a0_9[4] CCM1Q_DATA_AT(a0_9) = "#$0";
static char right_operand_size_templates[][4] CCM1Q_DATA_AT(right_operand_size_templates) = {
    "$L", "$L", "$L",
    "$L", "$L", "$L",
    "$L",
};
static char begin_drop_region_marker[4] CCM1Q_DATA_AT(begin_drop_region_marker) = ".++";
static char end_drop_region_marker[4] CCM1Q_DATA_AT(end_drop_region_marker) = ".+-";
static char keep_drop_region_marker[4] CCM1Q_DATA_AT(keep_drop_region_marker) = ".-";
static char keep_nested_drop_region_marker[4] CCM1Q_DATA_AT(keep_nested_drop_region_marker) = ".-";
static char str_compiler_comment_start[4] CCM1Q_DATA_AT(str_compiler_comment_start) = ".++";
static char text_peep_comment_start[20] CCM1Q_DATA_AT(text_peep_comment_start) = "peep: comment start";
static char str_compiler_comment_end[4] CCM1Q_DATA_AT(str_compiler_comment_end) = ".+-";
static char text_peep_comment_end[20] CCM1Q_DATA_AT(text_peep_comment_end) = "peep: comment end";
static char str_compiler_comment_line[4] CCM1Q_DATA_AT(str_compiler_comment_line) = ".-";
static char text_peep_compiler_comments[24] CCM1Q_DATA_AT(text_peep_compiler_comments) = "peep: compiler comments";
static char text_peeper[8] CCM1Q_DATA_AT(text_peeper) = "peeper";
static char str_empty[4] CCM1Q_DATA_AT(str_empty) = {0};

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(single_float_immediate_template, single_float_word_template, 0)
CCM1Q_DATA_ALIAS(wide_float_immediate_template, wide_float_word_pair_template, 0)
CCM1Q_DATA_ALIAS(ref_lowest_set_bit_template_1, lowest_set_bit_templates, 0)
CCM1Q_DATA_ALIAS(ref_lowest_set_bit_template_2, lowest_set_bit_templates, 4)
CCM1Q_DATA_ALIAS(ref_lowest_set_bit_template_3, lowest_set_bit_templates, 8)
CCM1Q_DATA_ALIAS(ref_lowest_set_bit_template_4, lowest_set_bit_templates, 12)
CCM1Q_DATA_ALIAS(ref_lowest_set_bit_template_5, lowest_set_bit_templates, 16)
CCM1Q_DATA_ALIAS(ref_lowest_set_bit_template_6, lowest_set_bit_templates, 20)
CCM1Q_DATA_ALIAS(ref_lowest_set_bit_template_7, lowest_set_bit_templates, 24)
CCM1Q_DATA_ALIAS(ref_lowest_set_bit_template_8, lowest_set_bit_templates, 28)
CCM1Q_DATA_ALIAS(ref_lowest_set_bit_template_9, lowest_set_bit_templates, 32)
CCM1Q_DATA_ALIAS(ref_lowest_clear_bit_template_1, lowest_clear_bit_templates, 0)
CCM1Q_DATA_ALIAS(ref_lowest_clear_bit_template_2, lowest_clear_bit_templates, 4)
CCM1Q_DATA_ALIAS(ref_lowest_clear_bit_template_3, lowest_clear_bit_templates, 8)
CCM1Q_DATA_ALIAS(ref_lowest_clear_bit_template_4, lowest_clear_bit_templates, 12)
CCM1Q_DATA_ALIAS(ref_lowest_clear_bit_template_5, lowest_clear_bit_templates, 16)
CCM1Q_DATA_ALIAS(ref_lowest_clear_bit_template_6, lowest_clear_bit_templates, 20)
CCM1Q_DATA_ALIAS(ref_lowest_clear_bit_template_7, lowest_clear_bit_templates, 24)
CCM1Q_DATA_ALIAS(ref_lowest_clear_bit_template_8, lowest_clear_bit_templates, 28)
CCM1Q_DATA_ALIAS(ref_lowest_clear_bit_template_9, lowest_clear_bit_templates, 32)
CCM1Q_DATA_ALIAS(rl_template, text_r_l, 0)
CCM1Q_DATA_ALIAS(r_l_template, text_r_l_2, 0)
CCM1Q_DATA_ALIAS(rl_1_template, text_r_l_4, 0)
CCM1Q_DATA_ALIAS(rl_2_template, text_r_l_6, 0)
CCM1Q_DATA_ALIAS(r_l_8, text_r_l_8, 0)
CCM1Q_DATA_ALIAS(lw_template, text_lw, 0)
CCM1Q_DATA_ALIAS(ll_template, text_ll, 0)
CCM1Q_DATA_ALIAS(l_w_2_template, text_l_w_2, 0)
CCM1Q_DATA_ALIAS(l_w_4_template, text_l_w_4, 0)
CCM1Q_DATA_ALIAS(l_w_8, text_l_w_8, 0)
CCM1Q_DATA_ALIAS(l_l_2, text_l_l_2, 0)
CCM1Q_DATA_ALIAS(l_l_4, text_l_l_4, 0)
CCM1Q_DATA_ALIAS(l_l_8, text_l_l_8, 0)
CCM1Q_DATA_ALIAS(operand_2_r_l_template, text_data_2_r_l, 0)
CCM1Q_DATA_ALIAS(operand_4_r_l_template, text_data_4_r_l, 0)
CCM1Q_DATA_ALIAS(operand_8_r_l_template, text_data_8_r_l, 0)
CCM1Q_DATA_ALIAS(l_1_l_2_w_2_template, text_l_1_l_2_w_2, 0)
CCM1Q_DATA_ALIAS(l_1_l_2_w_4_template, text_l_1_l_2_w_4, 0)
CCM1Q_DATA_ALIAS(l_1_l_2_w_8_template, text_l_1_l_2_w_8, 0)
CCM1Q_DATA_ALIAS(operand_2_r_l_template_2, text_data_2_r_l_2, 0)
CCM1Q_DATA_ALIAS(operand_4_r_l_template_2, text_data_4_r_l_2, 0)
CCM1Q_DATA_ALIAS(operand_8_r_l_template_2, text_data_8_r_l_2, 0)
CCM1Q_DATA_ALIAS(l_1_l_2_l_2_template, text_l_1_l_2_l_2, 0)
CCM1Q_DATA_ALIAS(l_1_l_2_l_4_template, text_l_1_l_2_l_4, 0)
CCM1Q_DATA_ALIAS(l_1_l_2_l_8_template, text_l_1_l_2_l_8, 0)
CCM1Q_DATA_ALIAS(r_l_template_2, text_r_l_10, 0)
CCM1Q_DATA_ALIAS(a0_l_template, a0_l, 0)
CCM1Q_DATA_ALIAS(scaled_index_displacement_template, text_l1_l2, 0)
CCM1Q_DATA_ALIAS(rl_5_template, text_r_l_12, 0)
CCM1Q_DATA_ALIAS(r_l_template_3, text_r_l_14, 0)
CCM1Q_DATA_ALIAS(rl_7_template, text_r_l_16, 0)
CCM1Q_DATA_ALIAS(a0_l_0_template, a0_l_0, 0)
CCM1Q_DATA_ALIAS(rl_8_template, text_r_l_18, 0)
CCM1Q_DATA_ALIAS(r_l_template_4, text_r_l_20, 0)
CCM1Q_DATA_ALIAS(lr_template, text_l_r, 0)
CCM1Q_DATA_ALIAS(l1_l2_r_template, text_l_1_l_2_r, 0)
CCM1Q_DATA_ALIAS(r1_lr2_template, text_r_1_l_r_2, 0)
CCM1Q_DATA_ALIAS(lr_0_template, text_l_r_2, 0)
CCM1Q_DATA_ALIAS(a0_l_1_template, a0_l_1, 0)
CCM1Q_DATA_ALIAS(l1_l2_r_0_template, text_l_1_l_2_r_2, 0)
CCM1Q_DATA_ALIAS(r1_lr2_0_template, text_r_1_l_r_2_2, 0)
CCM1Q_DATA_ALIAS(lr_1_template, text_l_r_4, 0)
CCM1Q_DATA_ALIAS(l1_l2_r_1_template, text_l_1_l_2_r_4, 0)
CCM1Q_DATA_ALIAS(r1_lr2_1_template, text_r_1_l_r_2_4, 0)
CCM1Q_DATA_ALIAS(lr_2_template, text_l_r_6, 0)
CCM1Q_DATA_ALIAS(a0_w_template, a0_w, 0)
CCM1Q_DATA_ALIAS(a0_w_0_template, a0_w_0, 0)
CCM1Q_DATA_ALIAS(a0_zpc_template, a0_zpc, 0)
CCM1Q_DATA_ALIAS(ref_indirect_left_operand_template, indirect_left_operand_template, 0)
CCM1Q_DATA_ALIAS(l0_template, text_l0, 0)
CCM1Q_DATA_ALIAS(l0_0_template, text_l0_0, 0)
CCM1Q_DATA_ALIAS(l0_1_template, text_l0_1, 0)
CCM1Q_DATA_ALIAS(l0_2_template, text_l0_2, 0)
CCM1Q_DATA_ALIAS(l0_3_template, text_l0_3, 0)
CCM1Q_DATA_ALIAS(l0_4_template, text_l0_4, 0)
CCM1Q_DATA_ALIAS(l0_5_template, text_l0_5, 0)
CCM1Q_DATA_ALIAS(l0_6_template, text_l0_6, 0)
CCM1Q_DATA_ALIAS(l0_7_template, text_l0_7, 0)
CCM1Q_DATA_ALIAS(l0_8_template, text_l0_8, 0)
CCM1Q_DATA_ALIAS(indirect_address_register_template, address_register_indirect_template, 0)
CCM1Q_DATA_ALIAS(alternate_indirect_address_register_template, address_register_indirect_alternate_template, 0)
CCM1Q_DATA_ALIAS(ref_grouped_address_indirect_template, grouped_address_indirect_template, 0)
CCM1Q_DATA_ALIAS(a0_5_template, a0_5, 0)
CCM1Q_DATA_ALIAS(a0_6_template, a0_6, 0)
CCM1Q_DATA_ALIAS(ref_immediate_left_operand_template, immediate_left_operand_template, 0)
CCM1Q_DATA_ALIAS(a0_7_template, a0_7, 0)
CCM1Q_DATA_ALIAS(ref_immediate_left_operand_alternate_template, immediate_left_operand_alternate_template, 0)
CCM1Q_DATA_ALIAS(single_float_zero_immediate_template, a0_8, 0)
CCM1Q_DATA_ALIAS(wide_float_zero_immediate_template, a0_9, 0)
CCM1Q_DATA_ALIAS(single_float_operand_size_template, right_operand_size_templates, 0)
CCM1Q_DATA_ALIAS(preferred_single_float_operand_size_template, right_operand_size_templates, 4)
CCM1Q_DATA_ALIAS(wide_float_operand_size_template, right_operand_size_templates, 8)
CCM1Q_DATA_ALIAS(preferred_wide_float_operand_size_template, right_operand_size_templates, 12)
CCM1Q_DATA_ALIAS(float_operand_size_template, right_operand_size_templates, 16)
CCM1Q_DATA_ALIAS(preferred_float_operand_size_template, right_operand_size_templates, 20)
CCM1Q_DATA_ALIAS(high_priority_float_operand_size_template, right_operand_size_templates, 24)
CCM1Q_DATA_ALIAS(begin_drop_region_marker, begin_drop_region_marker, 0)
CCM1Q_DATA_ALIAS(end_drop_region_marker, end_drop_region_marker, 0)
CCM1Q_DATA_ALIAS(keep_drop_region_marker, keep_drop_region_marker, 0)
CCM1Q_DATA_ALIAS(keep_nested_drop_region_marker, keep_nested_drop_region_marker, 0)
CCM1Q_DATA_ALIAS(str_compiler_comment_start, str_compiler_comment_start, 0)
CCM1Q_DATA_ALIAS(str_peep_comment_start, text_peep_comment_start, 0)
CCM1Q_DATA_ALIAS(str_compiler_comment_end, str_compiler_comment_end, 0)
CCM1Q_DATA_ALIAS(str_peep_comment_end, text_peep_comment_end, 0)
CCM1Q_DATA_ALIAS(str_compiler_comment_line, str_compiler_comment_line, 0)
CCM1Q_DATA_ALIAS(str_peep_compiler_comments, text_peep_compiler_comments, 0)
CCM1Q_DATA_ALIAS(str_peeper, text_peeper, 0)
CCM1Q_DATA_ALIAS(str_empty, str_empty, 0)
