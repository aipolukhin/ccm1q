/* Compiler data and initialized state. */
#define CCM1Q_DATA_SECTION ".data"
#include "data_layout.h"
#include "compiler_abi.h"
#include "compiler_operators.h"
#include "driver_lifecycle.h"
#include "driver_options.h"
#include "driver_regions.h"
#include "driver_registers.h"
#include "driver_source.h"
#include "driver_streams.h"
#include "flow_lists.h"
#include "instruction_rules.h"
#include "memory_options.h"
#include "pragma_directives.h"
#include "scanner_keywords.h"
#include "scanner_text.h"
#include "options_file.h"
#include "switch_strategy.h"
#include "target_profile.h"
#include "../runtime/linux/linux_console_tables.h"


extern const char a0_5_template[] __asm__("ccm_link_a0_5");
extern const char a0_6_template[] __asm__("ccm_link_a0_6");
extern const char a0_7_template[] __asm__("ccm_link_a0_7");
extern const char a0_l_0_template[] __asm__("ccm_link_a0_l_0");
extern const char a0_l_1_template[] __asm__("ccm_link_a0_l_1");
extern const char a0_l_template[] __asm__("ccm_link_a0_l");
extern const char a0_s_template[] __asm__("ccm_link_a0_s");
extern const char a0_w_0_template[] __asm__("ccm_link_a0_w_0");
extern const char a0_w_template[] __asm__("ccm_link_a0_w");
extern const char a0_zpc_template[] __asm__("ccm_link_a0_zpc");
extern SdsInstructionRule *add_assign_or_increment_in_place_word_or_long_integers_and_pointers_operand_rules[] __asm__("ccm_link_add_assign_or_increment_in_place_word_or_long_integers_and_pointers_operand_rules_table");
extern SdsInstructionRule *add_assign_or_increment_in_place_word_or_long_integers_and_pointers_operand_rules_2[] __asm__("ccm_link_add_assign_or_increment_in_place_word_or_long_integers_and_pointers_operand_rules_2_table");
extern SdsInstructionRule *add_assign_word_or_long_integers_and_pointers_operand_rules[] __asm__("ccm_link_add_assign_word_or_long_integers_and_pointers_operand_rules_table");
extern SdsInstructionRule *add_assign_word_or_long_integers_and_pointers_operand_rules_2[] __asm__("ccm_link_add_assign_word_or_long_integers_and_pointers_operand_rules_2_table");
extern SdsInstructionRule *add_assign_word_or_long_integers_and_pointers_operand_rules_3[] __asm__("ccm_link_add_assign_word_or_long_integers_and_pointers_operand_rules_3_table");
extern const char add_bll_template[] __asm__("ccm_link_text_add_b_l_l");
extern const char add_brl_template[] __asm__("ccm_link_text_add_b_r_l");
extern const char add_lll_template[] __asm__("ccm_link_text_add_l_l_l");
extern const char add_lrl_template[] __asm__("ccm_link_text_add_l_r_l");
extern SdsInstructionRule *add_or_decrement_in_place_word_or_long_integers_and_pointers_operand_rules[] __asm__("ccm_link_add_or_decrement_in_place_word_or_long_integers_and_pointers_operand_rules_table");
extern SdsInstructionRule *add_or_decrement_in_place_word_or_long_integers_and_pointers_operand_rules_2[] __asm__("ccm_link_add_or_decrement_in_place_word_or_long_integers_and_pointers_operand_rules_2_table");
extern SdsInstructionRule *add_or_delegate_word_or_long_integers_and_pointers_operand_rules[] __asm__("ccm_link_add_or_delegate_word_or_long_integers_and_pointers_operand_rules_table");
extern SdsInstructionRule *add_or_delegate_word_or_long_integers_and_pointers_operand_rules_2[] __asm__("ccm_link_add_or_delegate_word_or_long_integers_and_pointers_operand_rules_2_table");
extern SdsInstructionRule *add_or_delegate_word_or_long_integers_and_pointers_operand_rules_3[] __asm__("ccm_link_add_operand_supplementary_table_9");
extern SdsInstructionRule *add_or_delegate_word_or_long_integers_and_pointers_operand_rules_4[] __asm__("ccm_link_add_operand_supplementary_table_8");
extern SdsInstructionRule *add_or_delegate_word_or_long_integers_and_pointers_operand_rules_5[] __asm__("ccm_link_add_or_delegate_word_or_long_integers_and_pointers_operand_rules_5_table");
extern SdsInstructionRule *add_or_delegate_word_or_long_integers_and_pointers_operand_rules_6[] __asm__("ccm_link_add_or_delegate_word_or_long_integers_and_pointers_operand_rules_6_table");
extern const char add_wll_template[] __asm__("ccm_link_text_add_w_l_l");
extern SdsInstructionRule *add_word_or_long_integers_and_pointers_operand_rules[] __asm__("ccm_link_add_word_or_long_integers_and_pointers_operand_rules_table");
extern SdsInstructionRule *add_word_or_long_integers_and_pointers_operand_rules_2[] __asm__("ccm_link_add_word_or_long_integers_and_pointers_operand_rules_2_table");
extern SdsInstructionRule *add_word_or_long_integers_and_pointers_operand_rules_3[] __asm__("ccm_link_add_word_or_long_integers_and_pointers_operand_rules_3_table");
extern SdsInstructionRule *add_word_or_long_integers_and_pointers_operand_rules_4[] __asm__("ccm_link_add_word_or_long_integers_and_pointers_operand_rules_4_table");
extern SdsInstructionRule *add_word_or_long_integers_and_pointers_operand_rules_5[] __asm__("ccm_link_add_word_or_long_integers_and_pointers_operand_rules_5_table");
extern SdsInstructionRule *add_word_or_long_integers_and_pointers_operand_rules_6[] __asm__("ccm_link_add_word_or_long_integers_and_pointers_operand_rules_6_table");
extern SdsInstructionRule *add_word_or_long_integers_and_pointers_operand_rules_7[] __asm__("ccm_link_add_word_or_long_integers_and_pointers_operand_rules_7_table");
extern SdsInstructionRule *add_word_or_long_integers_and_pointers_operand_rules_8[] __asm__("ccm_link_add_word_or_long_integers_and_pointers_operand_rules_8_table");
extern const char add_wrl_template[] __asm__("ccm_link_text_add_w_r_l");
extern const char addq_brl_0_template[] __asm__("ccm_link_text_addq_b_r_l_2");
extern const char addq_brl_template[] __asm__("ccm_link_text_addq_b_r_l");
extern const char addq_lrl_0_template[] __asm__("ccm_link_text_addq_l_r_l_2");
extern const char addq_lrl_template[] __asm__("ccm_link_text_addq_l_r_l");
extern const char addq_wrl_0_template[] __asm__("ccm_link_text_addq_w_r_l_2");
extern const char addq_wrl_template[] __asm__("ccm_link_text_addq_w_r_l");
extern const char and_b1_r1_l_template[] __asm__("ccm_link_text_and_b_1_r_1_l");
extern const char and_brl_template[] __asm__("ccm_link_text_and_b_r_l");
extern const char and_l0xff_l_template[] __asm__("ccm_link_text_and_l0xff_l");
extern const char and_l0xff_land_w0_0_template[] __asm__("ccm_link_text_and_l_0xff_l_and_w_0xff_r_di_2");
extern const char and_l0xff_land_w0_template[] __asm__("ccm_link_text_and_l_0xff_l_and_w_0xff_r_di");
extern const char and_l0xffff_l_template[] __asm__("ccm_link_text_and_l0xffff_l");
extern const char and_l0xffff_ldiv_0_template[] __asm__("ccm_link_text_and_l_0xffff_l_divu_w_r_l_sw");
extern const char and_l0xffff_ldiv_template[] __asm__("ccm_link_text_and_l_0xffff_l_divu_w_r_l");
extern const char and_l1_r1_l_template[] __asm__("ccm_link_text_and_l_1_r_1_l");
extern const char and_lrl_template[] __asm__("ccm_link_text_and_l_r_l");
extern const char and_w0xff_l_template[] __asm__("ccm_link_text_and_w0xff_l");
extern const char and_w1_r1_l_template[] __asm__("ccm_link_text_and_w_1_r_1_l");
extern const char and_wrl_template[] __asm__("ccm_link_text_and_w_r_l");
extern const char asr_brl_0_template[] __asm__("ccm_link_text_asr_b_r_l_2");
extern const char asr_lrl_0_template[] __asm__("ccm_link_text_asr_l_r_l_2");
extern const char asr_lrl_template[] __asm__("ccm_link_text_asr_l_r_l");
extern const char asr_wl_template[] __asm__("ccm_link_text_asr_w_l");
extern const char asr_wrl_0_template[] __asm__("ccm_link_text_asr_w_r_l_2");
extern const char asr_wrl_template[] __asm__("ccm_link_text_asr_w_r_l");
extern const char bchg_r0x10_lx1_template[] __asm__("ccm_link_text_bchg_r_0x10_l_x1");
extern const char bchg_r0x18_l_template[] __asm__("ccm_link_text_bchg_r_0x18_l");
extern const char bchg_r8_l_template[] __asm__("ccm_link_text_bchg_r_8_l");
extern const char bchg_r8_lx2_template[] __asm__("ccm_link_text_bchg_r_8_l_x2");
extern const char bchg_rl_template[] __asm__("ccm_link_text_bchg_r_l");
extern const char bchg_rlx1_template[] __asm__("ccm_link_text_bchg_r_l_x1");
extern const char bchg_rlx3_template[] __asm__("ccm_link_text_bchg_r_l_x3");
extern const char bclr_r0x10_lx1_template[] __asm__("ccm_link_text_bclr_r_0x10_l_x1");
extern const char bclr_r0x18_l_template[] __asm__("ccm_link_text_bclr_r_0x18_l");
extern const char bclr_r8_l_template[] __asm__("ccm_link_text_bclr_r_8_l");
extern const char bclr_r8_lx2_template[] __asm__("ccm_link_text_bclr_r_8_l_x2");
extern const char bclr_rl_template[] __asm__("ccm_link_text_bclr_r_l");
extern const char bclr_rlx1_template[] __asm__("ccm_link_text_bclr_r_l_x1");
extern const char bclr_rlx3_template[] __asm__("ccm_link_text_bclr_r_l_x3");
extern const char bset_r0x10_lx1_template[] __asm__("ccm_link_text_bset_r_0x10_l_x1");
extern const char bset_r0x18_l_template[] __asm__("ccm_link_text_bset_r_0x18_l");
extern const char bset_r8_l_template[] __asm__("ccm_link_text_bset_r_8_l");
extern const char bset_r8_lx2_template[] __asm__("ccm_link_text_bset_r_8_l_x2");
extern const char bset_rl_template[] __asm__("ccm_link_text_bset_r_l");
extern const char bset_rlx1_template[] __asm__("ccm_link_text_bset_r_l_x1");
extern const char bset_rlx3_template[] __asm__("ccm_link_text_bset_r_l_x3");
extern const char btst_l0x10_rx1_template[] __asm__("ccm_link_text_btst_l_0x10_r_x1");
extern const char btst_l0x18_r_template[] __asm__("ccm_link_text_btst_l_0x18_r");
extern const char btst_l8_r_template[] __asm__("ccm_link_text_btst_l_8_r");
extern const char btst_l8_rx2_template[] __asm__("ccm_link_text_btst_l_8_r_x2");
extern const char btst_lr1_lbeq_sgo_0_template[] __asm__("ccm_link_text_btst_l_r_1_l_beq_s_g_or_w");
extern const char btst_lr1_lbeq_sgo_1_template[] __asm__("ccm_link_text_btst_l_r_1_l_beq_s_g_or_l");
extern const char btst_lr1_lbeq_sgo_template[] __asm__("ccm_link_text_btst_l_r_1_l_beq_s_g_or_b");
extern const char btst_lr_template[] __asm__("ccm_link_text_btst_l_r");
extern const char btst_lrx1_template[] __asm__("ccm_link_text_btst_l_r_x1");
extern const char btst_lrx3_template[] __asm__("ccm_link_text_btst_l_r_x3");
extern const char btst_r0x10_lx1_template[] __asm__("ccm_link_text_btst_r_0x10_l_x1");
extern const char btst_r0x18_l_template[] __asm__("ccm_link_text_btst_r_0x18_l");
extern const char btst_r8_l_template[] __asm__("ccm_link_text_btst_r_8_l");
extern const char btst_r8_lx2_template[] __asm__("ccm_link_text_btst_r_8_l_x2");
extern const char btst_rl_template[] __asm__("ccm_link_text_btst_r_l");
extern const char btst_rlx1_template[] __asm__("ccm_link_text_btst_r_l_x1");
extern const char btst_rlx3_template[] __asm__("ccm_link_text_btst_r_l_x3");
extern const char clr_la7_template[] __asm__("ccm_link_text_clr_la7");
extern const char clr_ll_template[] __asm__("ccm_link_text_clr_l_l");
extern const char clr_wl_template[] __asm__("ccm_link_text_clr_w_l");
extern const char clr_wlmove_br1_lc_template[] __asm__("ccm_link_text_clr_w_l_move_b_r_1_l_clr_w_1");
extern const char clr_wlmove_brl_template[] __asm__("ccm_link_text_clr_w_l_move_b_r_l");
extern const char cmp_brl_template[] __asm__("ccm_link_text_cmp_b_r_l");
extern const char cmp_lrl_template[] __asm__("ccm_link_text_cmp_l_r_l");
extern const char cmp_wrl_0_template[] __asm__("ccm_link_text_cmp_w_r_l_2");
extern const char cmp_wrl_template[] __asm__("ccm_link_text_cmp_w_r_l");
extern SdsInstructionRule *constant_byte_integers_operand_rules[] __asm__("ccm_link_constant_byte_integers_operand_rules_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_10[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_10_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_11[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_11_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_12[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_12_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_13[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_13_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_14[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_14_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_15[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_15_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_16[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_16_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_17[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_17_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_18[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_18_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_19[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_19_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_2[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_2_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_20[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_20_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_21[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_21_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_22[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_22_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_23[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_23_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_24[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_24_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_25[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_25_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_26[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_26_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_27[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_27_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_28[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_28_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_29[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_29_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_3[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_3_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_30[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_30_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_31[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_31_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_32[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_32_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_33[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_33_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_34[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_34_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_4[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_4_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_5[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_5_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_6[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_6_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_7[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_7_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_8[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_8_table");
extern SdsInstructionRule *constant_integers_and_pointers_operand_rules_9[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_9_table");
extern SdsInstructionRule *constant_or_delegate_longs_and_pointers_operand_rules[] __asm__("ccm_link_constant_or_delegate_longs_and_pointers_operand_rules_table");
extern SdsInstructionRule *constant_or_delegate_words_and_pointers_operand_rules[] __asm__("ccm_link_constant_or_delegate_words_and_pointers_operand_rules_table");
extern SdsInstructionRule *constant_or_symbol_integers_and_pointers_operand_rules[] __asm__("ccm_link_constant_or_symbol_integers_and_pointers_operand_rules_table");
extern SdsInstructionRule *convert_longs_and_pointers_operand_rules[] __asm__("ccm_link_convert_longs_and_pointers_operand_rules_table");
extern SdsInstructionRule *convert_or_delegate_longs_and_pointers_operand_rules[] __asm__("ccm_link_convert_or_delegate_longs_and_pointers_operand_rules_table");
extern SdsInstructionRule *convert_signed_integers_operand_rules[] __asm__("ccm_link_convert_signed_integers_operand_rules_table");
extern SdsInstructionRule *convert_signed_integers_operand_rules_2[] __asm__("ccm_link_convert_signed_integers_operand_rules_2_table");
extern SdsInstructionRule *convert_unsigned_integers_and_pointers_operand_rules[] __asm__("ccm_link_convert_unsigned_integers_and_pointers_operand_rules_table");
extern SdsInstructionRule *convert_words_and_pointers_operand_rules[] __asm__("ccm_link_convert_words_and_pointers_operand_rules_table");
extern SdsInstructionRule *delegate_byte_integers_operand_rules[] __asm__("ccm_link_delegate_byte_integers_operand_rules_table");
extern SdsInstructionRule *delegate_byte_integers_operand_rules_2[] __asm__("ccm_link_delegate_byte_integers_operand_rules_2_table");
extern SdsInstructionRule *delegate_function_operand_rules[] __asm__("ccm_link_delegate_function_operand_rules_table");
extern SdsInstructionRule *delegate_integers_and_pointers_operand_rules[] __asm__("ccm_link_delegate_integers_and_pointers_operand_rules_table");
extern SdsInstructionRule *delegate_longs_and_pointers_operand_rules[] __asm__("ccm_link_delegate_operand_supplementary_table");
extern SdsInstructionRule *delegate_longs_and_pointers_operand_rules_2[] __asm__("ccm_link_delegate_longs_and_pointers_operand_rules_2_table");
extern SdsInstructionRule *delegate_longs_and_pointers_operand_rules_3[] __asm__("ccm_link_delegate_longs_and_pointers_operand_rules_3_table");
extern SdsInstructionRule *delegate_longs_and_pointers_operand_rules_4[] __asm__("ccm_link_delegate_longs_and_pointers_operand_rules_4_table");
extern SdsInstructionRule *delegate_longs_and_pointers_operand_rules_5[] __asm__("ccm_link_delegate_longs_and_pointers_operand_rules_5_table");
extern SdsInstructionRule *delegate_longs_and_pointers_operand_rules_6[] __asm__("ccm_link_delegate_longs_and_pointers_operand_rules_6_table");
extern SdsInstructionRule *delegate_longs_and_pointers_operand_rules_7[] __asm__("ccm_link_delegate_operand_supplementary_table_8");
extern SdsInstructionRule *delegate_signed_byte_operand_rules[] __asm__("ccm_link_delegate_signed_byte_operand_rules_table");
extern SdsInstructionRule *delegate_signed_byte_operand_rules_2[] __asm__("ccm_link_delegate_signed_byte_operand_rules_2_table");
extern SdsInstructionRule *delegate_signed_integers_operand_rules[] __asm__("ccm_link_delegate_signed_integers_operand_rules_table");
extern SdsInstructionRule *delegate_signed_long_operand_rules[] __asm__("ccm_link_delegate_signed_long_operand_rules_table");
extern SdsInstructionRule *delegate_signed_long_operand_rules_2[] __asm__("ccm_link_delegate_signed_long_operand_rules_2_table");
extern SdsInstructionRule *delegate_signed_long_operand_rules_3[] __asm__("ccm_link_delegate_signed_long_operand_rules_3_table");
extern SdsInstructionRule *delegate_signed_word_operand_rules[] __asm__("ccm_link_delegate_signed_word_operand_rules_table");
extern SdsInstructionRule *delegate_signed_word_operand_rules_2[] __asm__("ccm_link_delegate_signed_word_operand_rules_2_table");
extern SdsInstructionRule *delegate_signed_word_operand_rules_3[] __asm__("ccm_link_delegate_signed_word_operand_rules_3_table");
extern SdsInstructionRule *delegate_signed_word_operand_rules_4[] __asm__("ccm_link_delegate_signed_word_operand_rules_4_table");
extern SdsInstructionRule *delegate_single_float_operand_rules[] __asm__("ccm_link_delegate_single_float_operand_rules_table");
extern SdsInstructionRule *delegate_unsigned_byte_operand_rules[] __asm__("ccm_link_delegate_unsigned_byte_operand_rules_table");
extern SdsInstructionRule *delegate_unsigned_byte_operand_rules_2[] __asm__("ccm_link_delegate_unsigned_byte_operand_rules_2_table");
extern SdsInstructionRule *delegate_unsigned_integers_and_pointers_operand_rules[] __asm__("ccm_link_delegate_unsigned_integers_and_pointers_operand_rules_table");
extern SdsInstructionRule *delegate_unsigned_longs_and_pointers_operand_rules[] __asm__("ccm_link_delegate_unsigned_longs_and_pointers_operand_rules_table");
extern SdsInstructionRule *delegate_unsigned_longs_and_pointers_operand_rules_2[] __asm__("ccm_link_delegate_unsigned_longs_and_pointers_operand_rules_2_table");
extern SdsInstructionRule *delegate_unsigned_longs_and_pointers_operand_rules_3[] __asm__("ccm_link_delegate_unsigned_longs_and_pointers_operand_rules_3_table");
extern SdsInstructionRule *delegate_unsigned_words_and_pointers_operand_rules[] __asm__("ccm_link_delegate_unsigned_words_and_pointers_operand_rules_table");
extern SdsInstructionRule *delegate_unsigned_words_and_pointers_operand_rules_2[] __asm__("ccm_link_delegate_unsigned_words_and_pointers_operand_rules_2_table");
extern SdsInstructionRule *delegate_unsigned_words_and_pointers_operand_rules_3[] __asm__("ccm_link_delegate_unsigned_words_and_pointers_operand_rules_3_table");
extern SdsInstructionRule *delegate_unsigned_words_and_pointers_operand_rules_4[] __asm__("ccm_link_delegate_unsigned_words_and_pointers_operand_rules_4_table");
extern SdsInstructionRule *delegate_word_or_long_integers_and_pointers_operand_rules[] __asm__("ccm_link_delegate_word_or_long_integers_and_pointers_operand_rules_table");
extern SdsInstructionRule *delegate_word_or_long_integers_and_pointers_operand_rules_2[] __asm__("ccm_link_delegate_word_or_long_integers_and_pointers_operand_rules_2_table");
extern SdsInstructionRule *delegate_word_or_long_integers_and_pointers_operand_rules_3[] __asm__("ccm_link_delegate_word_or_long_integers_and_pointers_operand_rules_3_table");
extern SdsInstructionRule *delegate_word_or_long_integers_and_pointers_operand_rules_4[] __asm__("ccm_link_delegate_word_or_long_integers_and_pointers_operand_rules_4_table");
extern SdsInstructionRule *delegate_words_and_pointers_operand_rules[] __asm__("ccm_link_delegate_words_and_pointers_operand_rules_table");
extern SdsInstructionRule *delegate_words_and_pointers_operand_rules_2[] __asm__("ccm_link_delegate_words_and_pointers_operand_rules_2_table");
extern SdsInstructionRule *delegate_words_and_pointers_operand_rules_3[] __asm__("ccm_link_delegate_words_and_pointers_operand_rules_3_table");
extern SdsInstructionRule *delegate_words_and_pointers_operand_rules_4[] __asm__("ccm_link_delegate_words_and_pointers_operand_rules_4_table");
extern const char ref_left_operand_template[] __asm__("ccm_link_left_operand_template");
extern const char ref_lowest_set_bit_template_7[] __asm__("ccm_link_lowest_set_bit_template_7");
extern const char ref_lowest_set_bit_template_8[] __asm__("ccm_link_lowest_set_bit_template_8");
extern const char ref_lowest_set_bit_template_9[] __asm__("ccm_link_lowest_set_bit_template_9");
extern const char ref_lowest_clear_bit_template_1[] __asm__("ccm_link_lowest_clear_bit_template_1");
extern const char ref_lowest_clear_bit_template_2[] __asm__("ccm_link_lowest_clear_bit_template_2");
extern const char ref_lowest_clear_bit_template_3[] __asm__("ccm_link_lowest_clear_bit_template_3");
extern const char ref_lowest_clear_bit_template_4[] __asm__("ccm_link_lowest_clear_bit_template_4");
extern const char ref_lowest_clear_bit_template_5[] __asm__("ccm_link_lowest_clear_bit_template_5");
extern const char ref_lowest_clear_bit_template_6[] __asm__("ccm_link_lowest_clear_bit_template_6");
extern const char ref_lowest_clear_bit_template_7[] __asm__("ccm_link_lowest_clear_bit_template_7");
extern const char empty_template_2[] __asm__("ccm_link_storage_14");
extern const char ref_lowest_clear_bit_template_8[] __asm__("ccm_link_lowest_clear_bit_template_8");
extern const char ref_lowest_clear_bit_template_9[] __asm__("ccm_link_lowest_clear_bit_template_9");
extern const char ref_indirect_left_operand_template[] __asm__("ccm_link_indirect_left_operand_template");
extern const char ref_immediate_left_operand_template[] __asm__("ccm_link_immediate_left_operand_template");
extern const char empty_template_3[] __asm__("ccm_link_storage_7");
extern const char ref_lowest_set_bit_template_1[] __asm__("ccm_link_lowest_set_bit_template_1");
extern const char ref_lowest_set_bit_template_2[] __asm__("ccm_link_lowest_set_bit_template_2");
extern const char ref_lowest_set_bit_template_3[] __asm__("ccm_link_lowest_set_bit_template_3");
extern const char ref_lowest_set_bit_template_4[] __asm__("ccm_link_lowest_set_bit_template_4");
extern const char ref_lowest_set_bit_template_5[] __asm__("ccm_link_lowest_set_bit_template_5");
extern const char ref_lowest_set_bit_template_6[] __asm__("ccm_link_lowest_set_bit_template_6");
extern const char eor_brl_template[] __asm__("ccm_link_text_eor_b_r_l");
extern const char eor_lrl_template[] __asm__("ccm_link_text_eor_l_r_l");
extern const char eor_wrl_template[] __asm__("ccm_link_text_eor_w_r_l");
extern const char eori_w0x8000_l_template[] __asm__("ccm_link_text_eori_w0x8000_l");
extern const char exg_d0_d1_xlmul_ye_template[] __asm__("ccm_link_text_exg_d0_d1_x_lmul_y_exg_d0_d1");
extern const char ext_ll_template[] __asm__("ccm_link_text_ext_ll");
extern const char ext_lldivs_wrl_template[] __asm__("ccm_link_text_ext_l_l_divs_w_r_l");
extern const char ext_lldivs_wrlsw_template[] __asm__("ccm_link_text_ext_l_l_divs_w_r_l_swap_l");
extern const char ext_wl_template[] __asm__("ccm_link_text_ext_wl");
extern const char ext_wlext_ll_template[] __asm__("ccm_link_text_ext_wlext_ll");
extern const char ext_wlext_llext_w_0_template[] __asm__("ccm_link_text_ext_w_l_ext_l_l_ext_w_r_divs_2");
extern const char ext_wlext_llext_w_template[] __asm__("ccm_link_text_ext_w_l_ext_l_l_ext_w_r_divs");
extern const char imoveq_lr1_zadd_l_template[] __asm__("ccm_link_text_i_moveq_l_r_1_z_add_l_1_l");
extern const char imoveq_lr1_zand_l_template[] __asm__("ccm_link_text_i_moveq_l_r_1_z_and_l_1_l");
extern const char imoveq_lr1_zcmp_l_template[] __asm__("ccm_link_text_i_moveq_l_r_1_z_cmp_l_1_l");
extern const char imoveq_lr1_zeor_l_template[] __asm__("ccm_link_text_i_moveq_l_r_1_z_eor_l_1_l");
extern const char imoveq_lr1_zmove_template[] __asm__("ccm_link_text_i_moveq_l_r_1_z_move_l_1");
extern const char imoveq_lr1_zor_l1_template[] __asm__("ccm_link_text_i_moveq_l_r_1_z_or_l_1_l");
extern const char imoveq_lr1_zsub_l_template[] __asm__("ccm_link_text_i_moveq_l_r_1_z_sub_l_1_l");
extern SdsInstructionRule *indirection_aggregate_or_member_pointer_operand_rules[] __asm__("ccm_link_indirection_aggregate_or_member_pointer_operand_rules_table");
extern SdsInstructionRule *indirection_all_matchable_operand_rules[] __asm__("ccm_link_indirection_all_matchable_operand_rules_table");
extern SdsInstructionRule *indirection_all_matchable_operand_rules_2[] __asm__("ccm_link_indirection_all_matchable_operand_rules_2_table");
extern SdsInstructionRule *indirection_all_matchable_operand_rules_3[] __asm__("ccm_link_indirection_all_matchable_operand_rules_3_table");
extern SdsInstructionRule *indirection_all_matchable_operand_rules_4[] __asm__("ccm_link_indirection_all_matchable_operand_rules_4_table");
extern SdsInstructionRule *indirection_byte_integers_operand_rules[] __asm__("ccm_link_indirection_byte_integers_operand_rules_table");
extern SdsInstructionRule *indirection_floats_operand_rules[] __asm__("ccm_link_indirection_floats_operand_rules_table");
extern SdsInstructionRule *indirection_longs_and_pointers_operand_rules[] __asm__("ccm_link_indirection_longs_and_pointers_operand_rules_table");
extern SdsInstructionRule *indirection_or_delegate_byte_integers_operand_rules[] __asm__("ccm_link_indirection_operand_supplementary_table");
extern SdsInstructionRule *indirection_or_delegate_byte_integers_operand_rules_2[] __asm__("ccm_link_indirection_or_delegate_byte_integers_operand_rules_2_table");
extern SdsInstructionRule *indirection_or_delegate_longs_and_pointers_operand_rules[] __asm__("ccm_link_indirection_operand_supplementary_table_2");
extern SdsInstructionRule *indirection_or_delegate_longs_and_pointers_operand_rules_2[] __asm__("ccm_link_indirection_or_delegate_longs_and_pointers_operand_rules_2_table");
extern SdsInstructionRule *indirection_or_delegate_single_float_operand_rules[] __asm__("ccm_link_indirection_or_delegate_single_float_operand_rules_table");
extern SdsInstructionRule *indirection_or_delegate_words_and_pointers_operand_rules[] __asm__("ccm_link_indirection_or_delegate_words_and_pointers_operand_rules_table");
extern SdsInstructionRule *indirection_or_delegate_words_and_pointers_operand_rules_2[] __asm__("ccm_link_indirection_or_delegate_words_and_pointers_operand_rules_2_table");
extern SdsInstructionRule *indirection_single_float_operand_rules[] __asm__("ccm_link_indirection_single_float_operand_rules_table");
extern SdsInstructionRule *indirection_single_float_operand_rules_2[] __asm__("ccm_link_indirection_single_float_operand_rules_2_table");
extern SdsInstructionRule *indirection_wide_float_operand_rules[] __asm__("ccm_link_indirection_wide_float_operand_rules_table");
extern SdsInstructionRule *indirection_wide_float_operand_rules_2[] __asm__("ccm_link_indirection_wide_float_operand_rules_2_table");
extern SdsInstructionRule *indirection_words_and_pointers_operand_rules[] __asm__("ccm_link_indirection_words_and_pointers_operand_rules_table");
extern const char jsr_l_template[] __asm__("ccm_link_text_jsr_l");
extern const char l0_0_template[] __asm__("ccm_link_text_l0_0");
extern const char l0_1_template[] __asm__("ccm_link_text_l0_1");
extern const char l0_2_template[] __asm__("ccm_link_text_l0_2");
extern const char l0_3_template[] __asm__("ccm_link_text_l0_3");
extern const char l0_4_template[] __asm__("ccm_link_text_l0_4");
extern const char l0_5_template[] __asm__("ccm_link_text_l0_5");
extern const char l0_6_template[] __asm__("ccm_link_text_l0_6");
extern const char l0_7_template[] __asm__("ccm_link_text_l0_7");
extern const char l0_8_template[] __asm__("ccm_link_text_l0_8");
extern const char l0_template[] __asm__("ccm_link_text_l0");
extern const char l1_l2_r_0_template[] __asm__("ccm_link_text_l_1_l_2_r_2");
extern const char l1_l2_r_1_template[] __asm__("ccm_link_text_l_1_l_2_r_4");
extern const char l1_l2_r_template[] __asm__("ccm_link_text_l_1_l_2_r");
extern const char lea_r1_move_l1_l_template[] __asm__("ccm_link_text_lea_r_1_move_l_1_l");
extern const char lea_r1_move_w1_l_template[] __asm__("ccm_link_text_lea_r_1_move_w_1_l");
extern const char lea_rl_template[] __asm__("ccm_link_text_lea_r_l");
extern const char lea_rll_template[] __asm__("ccm_link_text_lea_r_l_l");
extern const char ll_template[] __asm__("ccm_link_text_ll");
extern const char lr_0_template[] __asm__("ccm_link_text_l_r_2");
extern const char lr_1_template[] __asm__("ccm_link_text_l_r_4");
extern const char lr_2_template[] __asm__("ccm_link_text_l_r_6");
extern const char lr_4_template[] __asm__("ccm_link_text_l_r_10");
extern const char lr_6_template[] __asm__("ccm_link_text_l_r_14");
extern const char lr_template[] __asm__("ccm_link_text_l_r");
extern const char lsl_brl_0_template[] __asm__("ccm_link_text_lsl_b_r_l_2");
extern const char lsl_brl_template[] __asm__("ccm_link_text_lsl_b_r_l");
extern const char lsl_lrl_0_template[] __asm__("ccm_link_text_lsl_l_r_l_2");
extern const char lsl_lrl_template[] __asm__("ccm_link_text_lsl_l_r_l");
extern const char lsl_wl_template[] __asm__("ccm_link_text_lsl_w_l");
extern const char lsl_wrl_0_template[] __asm__("ccm_link_text_lsl_w_r_l_2");
extern const char lsl_wrl_template[] __asm__("ccm_link_text_lsl_w_r_l");
extern const char lsr_brl_0_template[] __asm__("ccm_link_text_lsr_b_r_l_2");
extern const char lsr_brl_template[] __asm__("ccm_link_text_lsr_b_r_l");
extern const char lsr_lrl_0_template[] __asm__("ccm_link_text_lsr_l_r_l_2");
extern const char lsr_lrl_template[] __asm__("ccm_link_text_lsr_l_r_l");
extern const char lsr_wl_template[] __asm__("ccm_link_text_lsr_w_l");
extern const char lsr_wrl_0_template[] __asm__("ccm_link_text_lsr_w_r_l_2");
extern const char lsr_wrl_template[] __asm__("ccm_link_text_lsr_w_r_l");
extern const char lw_template[] __asm__("ccm_link_text_lw");
extern const char lz_0_template[] __asm__("ccm_link_text_l_z_2");
extern const char lz_template[] __asm__("ccm_link_text_l_z");
extern const char move_br1_lext_wlm_template[] __asm__("ccm_link_text_move_b_r_1_l_ext_w_l_move_b");
extern const char move_brl_template[] __asm__("ccm_link_text_move_b_r_l");
extern const char move_ll1_template[] __asm__("ccm_link_text_move_ll1");
extern const char move_ll2_a7_move_l_0_template[] __asm__("ccm_link_text_move_l_l_2_a7_move_l_d0_a7");
extern const char move_ll2_a7_move_l_1_template[] __asm__("ccm_link_text_move_l_l_2_a7_move_l_d0_a7_2");
extern const char move_ll41_gmove_l_template[] __asm__("ccm_link_text_move_l_l_4_1_g_move_l_r_z");
extern const char move_lla7_1_template[] __asm__("ccm_link_text_move_lla7_1");
extern const char move_lla7_eori_b0_template[] __asm__("ccm_link_text_move_lla7_eori_b0");
extern const char move_lla7_template[] __asm__("ccm_link_text_move_lla7");
extern const char move_llx4_a7_move_template[] __asm__("ccm_link_text_move_llx4_a7_move");
extern const char move_lrg1_glea_gp_template[] __asm__("ccm_link_text_move_l_r_g_1_g_lea_g_pc_1");
extern const char move_lrglglea_gp_template[] __asm__("ccm_link_text_move_l_r_g_l_g_lea_g_pc_l");
extern const char move_lrl_template[] __asm__("ccm_link_text_move_l_r_l");
extern const char move_wl1_template[] __asm__("ccm_link_text_move_wl1");
extern const char move_wla7_template[] __asm__("ccm_link_text_move_wla7");
extern const char move_wr1_lmuls_wr_template[] __asm__("ccm_link_text_move_w_r_1_l_muls_w_r_2_l");
extern const char move_wr1_lmulu_wr_template[] __asm__("ccm_link_text_move_w_r_1_l_mulu_w_r_2_l");
extern const char move_wrl_0_template[] __asm__("ccm_link_text_move_w_r_l_2");
extern const char move_wrl_template[] __asm__("ccm_link_text_move_w_r_l");
extern const char moveq_l0_lmove_br_template[] __asm__("ccm_link_text_moveq_l_0_l_move_b_r_l");
extern const char moveq_lrl_template[] __asm__("ccm_link_text_moveq_l_r_l");
extern SdsInstructionRule *multiply_bytes_words_and_pointers_operand_rules[] __asm__("ccm_link_multiply_bytes_words_and_pointers_operand_rules_table");
extern SdsInstructionRule *multiply_bytes_words_and_pointers_operand_rules_2[] __asm__("ccm_link_multiply_bytes_words_and_pointers_operand_rules_2_table");
extern SdsInstructionRule *multiply_words_longs_and_pointers_operand_rules[] __asm__("ccm_link_multiply_words_longs_and_pointers_operand_rules_table");
extern SdsInstructionRule *multiply_words_longs_and_pointers_operand_rules_2[] __asm__("ccm_link_multiply_words_longs_and_pointers_operand_rules_2_table");
extern const char mulu_wrl_template[] __asm__("ccm_link_text_mulu_w_r_l");
extern const char neg_bl_template[] __asm__("ccm_link_text_neg_bl");
extern const char neg_ll_template[] __asm__("ccm_link_text_neg_ll");
extern const char neg_wl_template[] __asm__("ccm_link_text_neg_wl");
extern SdsInstructionRule *negate_single_float_operand_rules[] __asm__("ccm_link_negate_single_float_operand_rules_table");
extern SdsInstructionRule *negate_wide_float_operand_rules[] __asm__("ccm_link_negate_wide_float_operand_rules_table");
extern const char not_bl_template[] __asm__("ccm_link_text_not_bl");
extern const char not_ll_template[] __asm__("ccm_link_text_not_ll");
extern const char not_wl_template[] __asm__("ccm_link_text_not_wl");
extern SdsInstructionRule *operand_byte_integers_operand_rules[] __asm__("ccm_link_operand_byte_integers_operand_rules_table");
extern SdsInstructionRule *operand_byte_integers_operand_rules_2[] __asm__("ccm_link_operand_byte_integers_operand_rules_2_table");
extern SdsInstructionRule *operand_integers_and_pointers_operand_rules[] __asm__("ccm_link_operand_integers_and_pointers_operand_rules_table");
extern SdsInstructionRule *operand_integers_and_pointers_operand_rules_2[] __asm__("ccm_link_operand_integers_and_pointers_operand_rules_2_table");
extern SdsInstructionRule *operand_longs_and_pointers_operand_rules[] __asm__("ccm_link_operand_longs_and_pointers_operand_rules_table");
extern SdsInstructionRule *operand_longs_and_pointers_operand_rules_2[] __asm__("ccm_link_operand_longs_and_pointers_operand_rules_2_table");
extern SdsInstructionRule *operand_words_and_pointers_operand_rules[] __asm__("ccm_link_operand_words_and_pointers_operand_rules_table");
extern SdsInstructionRule *operand_words_and_pointers_operand_rules_2[] __asm__("ccm_link_operand_words_and_pointers_operand_rules_2_table");
extern const char or_brl_template[] __asm__("ccm_link_text_or_b_r_l");
extern const char or_lrl_template[] __asm__("ccm_link_text_or_l_r_l");
extern const char or_wrl_template[] __asm__("ccm_link_text_or_w_r_l");
extern SdsInstructionRule *pc_relative_symbol_word_or_long_integers_and_pointers_operand_rules[] __asm__("ccm_link_pc_relative_symbol_word_or_long_integers_and_pointers_operand_rules_table");
extern SdsInstructionRule *pc_relative_symbol_word_or_long_integers_and_pointers_operand_rules_2[] __asm__("ccm_link_pc_relative_symbol_word_or_long_integers_and_pointers_operand_rules_2_table");
extern const char pea_l_template[] __asm__("ccm_link_text_pea_l");
extern const char r1_lr2_0_template[] __asm__("ccm_link_text_r_1_l_r_2_2");
extern const char r1_lr2_1_template[] __asm__("ccm_link_text_r_1_l_r_2_4");
extern const char r1_lr2_template[] __asm__("ccm_link_text_r_1_l_r_2");
extern SdsInstructionRule *register_integers_and_pointers_operand_rules[] __asm__("ccm_link_register_integers_and_pointers_operand_rules_table");
extern SdsInstructionRule *register_integers_and_pointers_operand_rules_2[] __asm__("ccm_link_register_integers_and_pointers_operand_rules_2_table");
extern SdsInstructionRule *register_integers_and_pointers_operand_rules_3[] __asm__("ccm_link_register_integers_and_pointers_operand_rules_3_table");
extern SdsInstructionRule *register_word_or_long_integers_and_pointers_operand_rules[] __asm__("ccm_link_register_word_or_long_integers_and_pointers_operand_rules_table");
extern SdsInstructionRule *register_word_or_long_integers_and_pointers_operand_rules_2[] __asm__("ccm_link_register_word_or_long_integers_and_pointers_operand_rules_2_table");
extern SdsInstructionRule *result_rule_override_operand_rules[] __asm__("ccm_link_result_rule_override");
extern const char rl_1_template[] __asm__("ccm_link_text_r_l_4");
extern const char rl_2_template[] __asm__("ccm_link_text_r_l_6");
extern const char rl_5_template[] __asm__("ccm_link_text_r_l_12");
extern const char rl_7_template[] __asm__("ccm_link_text_r_l_16");
extern const char rl_8_template[] __asm__("ccm_link_text_r_l_18");
extern const char rl_template[] __asm__("ccm_link_text_r_l");
extern const char sub_brl_template[] __asm__("ccm_link_text_sub_b_r_l");
extern const char sub_lll_template[] __asm__("ccm_link_text_sub_l_l_l");
extern const char sub_lrl_template[] __asm__("ccm_link_text_sub_l_r_l");
extern const char sub_wrl_0_template[] __asm__("ccm_link_text_sub_w_r_l_2");
extern const char sub_wrl_template[] __asm__("ccm_link_text_sub_w_r_l");
extern const char subq_brl_0_template[] __asm__("ccm_link_text_subq_b_r_l_2");
extern const char subq_brl_template[] __asm__("ccm_link_text_subq_b_r_l");
extern const char subq_lrl_0_template[] __asm__("ccm_link_text_subq_l_r_l_2");
extern const char subq_lrl_template[] __asm__("ccm_link_text_subq_l_r_l");
extern const char subq_wrl_0_template[] __asm__("ccm_link_text_subq_w_r_l_2");
extern const char subq_wrl_template[] __asm__("ccm_link_text_subq_w_r_l");
extern SdsInstructionRule *symbol_or_constant_words_and_pointers_operand_rules[] __asm__("ccm_link_symbol_or_constant_words_and_pointers_operand_rules_table");
extern SdsInstructionRule *symbol_or_constant_words_and_pointers_operand_rules_2[] __asm__("ccm_link_symbol_or_constant_words_and_pointers_operand_rules_2_table");
extern SdsInstructionRule *symbol_signed_word_operand_rules[] __asm__("ccm_link_symbol_signed_word_operand_rules_table");
extern const char tst_bl_template[] __asm__("ccm_link_text_tst_b_l");
extern const char tst_ll_template[] __asm__("ccm_link_text_tst_l_l");
extern const char tst_wl_template[] __asm__("ccm_link_text_tst_w_l");
extern const char xldivs_y_template[] __asm__("ccm_link_text_x_ldivs_y");
extern const char xldivu_y_template[] __asm__("ccm_link_text_x_ldivu_y");
extern const char xlmods_y_template[] __asm__("ccm_link_text_x_lmods_y");
extern const char xlmodu_y_template[] __asm__("ccm_link_text_x_lmodu_y");
extern const char xlmul_y_template[] __asm__("ccm_link_text_x_lmul_y");
extern const char xnadded_yj2_template[] __asm__("ccm_link_text_x_n_added_y_j2");
extern const char xnaddes_yj2_template[] __asm__("ccm_link_text_x_n_addes_y_j2");
extern const char xncmpd_yj2_tst_wd_template[] __asm__("ccm_link_text_x_n_cmpd_y_j2_tst_w_d0");
extern const char xncmps_yj2_tst_wd_template[] __asm__("ccm_link_text_x_n_cmps_y_j2_tst_w_d0");
extern const char xndived_yj2_template[] __asm__("ccm_link_text_x_n_dived_y_j2");
extern const char xndives_yj2_template[] __asm__("ccm_link_text_x_n_dives_y_j2");
extern const char xndtosl_yj1_template[] __asm__("ccm_link_text_x_n_dtosl_y_j1");
extern const char xnmuled_yj2_template[] __asm__("ccm_link_text_x_n_muled_y_j2");
extern const char xnmules_yj2_template[] __asm__("ccm_link_text_x_n_mules_y_j2");
extern const char xnstosl_yj1_template[] __asm__("ccm_link_text_x_n_stosl_y_j1");
extern const char xnstoul_yj1_template[] __asm__("ccm_link_text_x_n_stoul_y_j1");
extern const char xnsubed_yj2_template[] __asm__("ccm_link_text_x_n_subed_y_j2");
extern const char xnsubes_yj2_template[] __asm__("ccm_link_text_x_n_subes_y_j2");
extern const char xntstd_yj1_tst_bd_template[] __asm__("ccm_link_text_xntstd_yj1_tst_bd");
extern const char xntsts_yj1_tst_bd_template[] __asm__("ccm_link_text_xntsts_yj1_tst_bd");

_Static_assert(sizeof(SdsInstructionRule) == 24, "instruction table entry");
#define RULE(classes, selector, operation, auxiliary, temporary, left, right, text) \
    { (classes), (selector), (operation), (auxiliary), (temporary), (left), (right), (text), 0 }

extern SdsInstructionRule rule_add_assign_forms_choice_1 __asm__("ccm_link_add_assign_forms");
extern SdsInstructionRule rule_add_assign_forms_choice_10 __asm__("ccm_link_add_assign_forms_choice_10");
extern SdsInstructionRule rule_add_assign_forms_choice_11 __asm__("ccm_link_add_assign_forms_choice_11");
extern SdsInstructionRule rule_add_assign_forms_choice_12 __asm__("ccm_link_add_assign_forms_choice_12");
extern SdsInstructionRule rule_add_assign_forms_choice_13 __asm__("ccm_link_add_assign_forms_choice_13");
extern SdsInstructionRule rule_add_assign_forms_choice_14 __asm__("ccm_link_add_assign_forms_choice_14");
extern SdsInstructionRule rule_add_assign_forms_choice_15 __asm__("ccm_link_add_assign_forms_choice_15");
extern SdsInstructionRule rule_add_assign_forms_choice_16 __asm__("ccm_link_add_assign_forms_choice_16");
extern SdsInstructionRule rule_add_assign_forms_choice_17 __asm__("ccm_link_add_assign_forms_choice_17");
extern SdsInstructionRule rule_add_assign_forms_choice_18 __asm__("ccm_link_add_assign_forms_choice_18");
extern SdsInstructionRule rule_add_assign_forms_choice_19 __asm__("ccm_link_add_assign_forms_choice_19");
extern SdsInstructionRule rule_add_assign_forms_choice_2 __asm__("ccm_link_add_assign_forms_choice_2");
extern SdsInstructionRule rule_add_assign_forms_choice_20 __asm__("ccm_link_add_assign_forms_choice_20");
extern SdsInstructionRule rule_add_assign_forms_choice_21 __asm__("ccm_link_add_assign_forms_choice_21");
extern SdsInstructionRule rule_add_assign_forms_choice_22 __asm__("ccm_link_add_assign_forms_choice_22");
extern SdsInstructionRule rule_add_assign_forms_choice_23 __asm__("ccm_link_add_assign_forms_choice_23");
extern SdsInstructionRule rule_add_assign_forms_choice_24 __asm__("ccm_link_add_assign_forms_choice_24");
extern SdsInstructionRule rule_add_assign_forms_choice_25 __asm__("ccm_link_add_assign_forms_choice_25");
extern SdsInstructionRule rule_add_assign_forms_choice_26 __asm__("ccm_link_add_assign_forms_choice_26");
extern SdsInstructionRule rule_add_assign_forms_choice_27 __asm__("ccm_link_add_assign_forms_choice_27");
extern SdsInstructionRule rule_add_assign_forms_choice_28 __asm__("ccm_link_add_assign_forms_choice_28");
extern SdsInstructionRule rule_add_assign_forms_choice_29 __asm__("ccm_link_add_assign_forms_choice_29");
extern SdsInstructionRule rule_add_assign_forms_choice_3 __asm__("ccm_link_add_assign_forms_choice_3");
extern SdsInstructionRule rule_add_assign_forms_choice_4 __asm__("ccm_link_add_assign_forms_choice_4");
extern SdsInstructionRule rule_add_assign_forms_choice_5 __asm__("ccm_link_add_assign_forms_choice_5");
extern SdsInstructionRule rule_add_assign_forms_choice_6 __asm__("ccm_link_add_assign_forms_choice_6");
extern SdsInstructionRule rule_add_assign_forms_choice_7 __asm__("ccm_link_add_assign_forms_choice_7");
extern SdsInstructionRule rule_add_assign_forms_choice_8 __asm__("ccm_link_add_assign_forms_choice_8");
extern SdsInstructionRule rule_add_assign_forms_choice_9 __asm__("ccm_link_add_assign_forms_choice_9");
extern SdsInstructionRule rule_addition_assign_before_postincrement_forms_choice_1 __asm__("ccm_link_addition_assign_before_postincrement_forms");
extern SdsInstructionRule rule_addition_assign_before_postincrement_forms_choice_2 __asm__("ccm_link_addition_assign_before_postincrement_forms_choice_2");
extern SdsInstructionRule rule_addition_assign_before_postincrement_forms_choice_3 __asm__("ccm_link_addition_assign_before_postincrement_forms_choice_3");
extern SdsInstructionRule rule_addition_assign_with_predecrement_forms_choice_1 __asm__("ccm_link_addition_assign_with_predecrement_forms");
extern SdsInstructionRule rule_addition_assign_with_predecrement_forms_choice_2 __asm__("ccm_link_addition_assign_with_predecrement_forms_choice_2");
extern SdsInstructionRule rule_addition_assign_with_predecrement_forms_choice_3 __asm__("ccm_link_addition_assign_with_predecrement_forms_choice_3");
extern SdsInstructionRule rule_addition_with_postincrement_forms_choice_1 __asm__("ccm_link_addition_with_postincrement_forms");
extern SdsInstructionRule rule_addition_with_postincrement_forms_choice_2 __asm__("ccm_link_addition_with_postincrement_forms_choice_2");
extern SdsInstructionRule rule_addition_with_postincrement_forms_choice_3 __asm__("ccm_link_addition_with_postincrement_forms_choice_3");
extern SdsInstructionRule rule_address_postincrement_forms __asm__("ccm_link_address_postincrement_forms");
extern SdsInstructionRule rule_address_predecrement_forms __asm__("ccm_link_address_predecrement_forms");
extern SdsInstructionRule rule_and_assign_forms_choice_1 __asm__("ccm_link_and_assign_forms");
extern SdsInstructionRule rule_and_assign_forms_choice_10 __asm__("ccm_link_and_assign_forms_choice_10");
extern SdsInstructionRule rule_and_assign_forms_choice_11 __asm__("ccm_link_clear_long_bits_0_to_7_rule");
extern SdsInstructionRule rule_and_assign_forms_choice_12 __asm__("ccm_link_clear_long_bits_8_to_15_rule");
extern SdsInstructionRule rule_and_assign_forms_choice_13 __asm__("ccm_link_clear_long_bits_16_to_23_rule");
extern SdsInstructionRule rule_and_assign_forms_choice_14 __asm__("ccm_link_clear_long_bits_24_to_31_rule");
extern SdsInstructionRule rule_and_assign_forms_choice_15 __asm__("ccm_link_and_assign_forms_choice_15");
extern SdsInstructionRule rule_and_assign_forms_choice_16 __asm__("ccm_link_and_assign_forms_choice_16");
extern SdsInstructionRule rule_and_assign_forms_choice_17 __asm__("ccm_link_and_assign_forms_choice_17");
extern SdsInstructionRule rule_and_assign_forms_choice_18 __asm__("ccm_link_and_assign_forms_choice_18");
extern SdsInstructionRule rule_and_assign_forms_choice_2 __asm__("ccm_link_and_assign_forms_choice_2");
extern SdsInstructionRule rule_and_assign_forms_choice_3 __asm__("ccm_link_and_assign_byte_rule");
extern SdsInstructionRule rule_and_assign_forms_choice_4 __asm__("ccm_link_and_assign_forms_choice_4");
extern SdsInstructionRule rule_and_assign_forms_choice_5 __asm__("ccm_link_clear_word_bits_0_to_7_rule");
extern SdsInstructionRule rule_and_assign_forms_choice_6 __asm__("ccm_link_clear_word_bits_8_to_15_rule");
extern SdsInstructionRule rule_and_assign_forms_choice_7 __asm__("ccm_link_and_assign_forms_choice_7");
extern SdsInstructionRule rule_and_assign_forms_choice_8 __asm__("ccm_link_and_assign_forms_choice_8");
extern SdsInstructionRule rule_and_assign_forms_choice_9 __asm__("ccm_link_and_assign_forms_choice_9");
extern SdsInstructionRule rule_block_move_assignment_forms __asm__("ccm_link_block_move_assignment_forms");
extern SdsInstructionRule rule_byte_and_assign_form __asm__("ccm_link_and_assign_supplementary_forms");
extern SdsInstructionRule rule_byte_assign_form __asm__("ccm_link_assign_supplementary_forms");
extern SdsInstructionRule rule_byte_multiplication_expression_forms __asm__("ccm_link_byte_multiplication_expression_forms");
extern SdsInstructionRule rule_byte_multiply_assign_form __asm__("ccm_link_multiply_assign_supplementary_forms");
extern SdsInstructionRule rule_comparison_forms_choice_1 __asm__("ccm_link_comparison_forms");
extern SdsInstructionRule rule_comparison_forms_choice_10 __asm__("ccm_link_comparison_forms_choice_10");
extern SdsInstructionRule rule_comparison_forms_choice_11 __asm__("ccm_link_comparison_forms_choice_11");
extern SdsInstructionRule rule_comparison_forms_choice_12 __asm__("ccm_link_comparison_forms_choice_12");
extern SdsInstructionRule rule_comparison_forms_choice_13 __asm__("ccm_link_comparison_forms_choice_13");
extern SdsInstructionRule rule_comparison_forms_choice_14 __asm__("ccm_link_comparison_forms_choice_14");
extern SdsInstructionRule rule_comparison_forms_choice_15 __asm__("ccm_link_comparison_forms_choice_15");
extern SdsInstructionRule rule_comparison_forms_choice_16 __asm__("ccm_link_comparison_forms_choice_16");
extern SdsInstructionRule rule_comparison_forms_choice_2 __asm__("ccm_link_comparison_forms_choice_2");
extern SdsInstructionRule rule_comparison_forms_choice_3 __asm__("ccm_link_comparison_forms_choice_3");
extern SdsInstructionRule rule_comparison_forms_choice_4 __asm__("ccm_link_comparison_forms_choice_4");
extern SdsInstructionRule rule_comparison_forms_choice_5 __asm__("ccm_link_comparison_forms_choice_5");
extern SdsInstructionRule rule_comparison_forms_choice_6 __asm__("ccm_link_comparison_forms_choice_6");
extern SdsInstructionRule rule_comparison_forms_choice_7 __asm__("ccm_link_comparison_forms_choice_7");
extern SdsInstructionRule rule_comparison_forms_choice_8 __asm__("ccm_link_comparison_forms_choice_8");
extern SdsInstructionRule rule_comparison_forms_choice_9 __asm__("ccm_link_comparison_forms_choice_9");
extern SdsInstructionRule rule_complement_in_place_forms_choice_1 __asm__("ccm_link_complement_in_place_forms");
extern SdsInstructionRule rule_complement_in_place_forms_choice_2 __asm__("ccm_link_complement_in_place_forms_choice_2");
extern SdsInstructionRule rule_complement_in_place_forms_choice_3 __asm__("ccm_link_complement_in_place_forms_choice_3");
extern SdsInstructionRule rule_constant_integers_and_pointers_forms __asm__("ccm_link_constant_integers_and_pointers_forms");
extern SdsInstructionRule rule_constant_integers_and_pointers_forms_2_choice_1 __asm__("ccm_link_constant_integers_and_pointers_forms_2");
extern SdsInstructionRule rule_constant_integers_and_pointers_forms_2_choice_2 __asm__("ccm_link_constant_integers_and_pointers_forms_2_choice_2");
extern SdsInstructionRule rule_constant_integers_and_pointers_forms_3_choice_1 __asm__("ccm_link_constant_integers_and_pointers_forms_3");
extern SdsInstructionRule rule_constant_integers_and_pointers_forms_3_choice_2 __asm__("ccm_link_constant_integers_and_pointers_forms_3_choice_2");
extern SdsInstructionRule rule_constant_integers_and_pointers_forms_3_choice_3 __asm__("ccm_link_constant_integers_and_pointers_forms_3_choice_3");
extern SdsInstructionRule rule_constant_integers_and_pointers_forms_3_choice_4 __asm__("ccm_link_constant_integers_and_pointers_forms_3_choice_4");
extern SdsInstructionRule rule_constant_integers_and_pointers_forms_3_choice_5 __asm__("ccm_link_constant_integers_and_pointers_forms_3_choice_5");
extern SdsInstructionRule rule_constant_integers_and_pointers_forms_3_choice_6 __asm__("ccm_link_constant_integers_and_pointers_forms_3_choice_6");
extern SdsInstructionRule rule_constant_integers_and_pointers_forms_3_choice_7 __asm__("ccm_link_constant_integers_and_pointers_forms_3_choice_7");
extern SdsInstructionRule rule_constant_integers_and_pointers_forms_4 __asm__("ccm_link_constant_integers_and_pointers_forms_4");
extern SdsInstructionRule rule_constant_integers_and_pointers_forms_5_choice_1 __asm__("ccm_link_constant_integers_and_pointers_forms_5");
extern SdsInstructionRule rule_constant_integers_and_pointers_forms_5_choice_2 __asm__("ccm_link_constant_integers_and_pointers_forms_5_choice_2");
extern SdsInstructionRule rule_constant_integers_and_pointers_forms_5_choice_3 __asm__("ccm_link_constant_integers_and_pointers_forms_5_choice_3");
extern SdsInstructionRule rule_constant_integers_and_pointers_forms_5_choice_4 __asm__("ccm_link_constant_integers_and_pointers_forms_5_choice_4");
extern SdsInstructionRule rule_constant_integers_and_pointers_forms_5_choice_5 __asm__("ccm_link_constant_integers_and_pointers_forms_5_choice_5");
extern SdsInstructionRule rule_constant_integers_and_pointers_forms_5_choice_6 __asm__("ccm_link_constant_integers_and_pointers_forms_5_choice_6");
extern SdsInstructionRule rule_constant_integers_and_pointers_forms_6_choice_1 __asm__("ccm_link_constant_integers_and_pointers_forms_6");
extern SdsInstructionRule rule_constant_integers_and_pointers_forms_6_choice_2 __asm__("ccm_link_constant_integers_and_pointers_forms_6_choice_2");
extern SdsInstructionRule rule_constant_integers_and_pointers_forms_6_choice_3 __asm__("ccm_link_constant_integers_and_pointers_forms_6_choice_3");
extern SdsInstructionRule rule_constant_or_delegate_byte_integers_forms_choice_1 __asm__("ccm_link_constant_or_delegate_byte_integers_forms");
extern SdsInstructionRule rule_constant_or_delegate_byte_integers_forms_choice_2 __asm__("ccm_link_constant_or_delegate_byte_integers_forms_choice_2");
extern SdsInstructionRule rule_constant_or_delegate_byte_integers_forms_choice_3 __asm__("ccm_link_constant_or_delegate_byte_integers_forms_choice_3");
extern SdsInstructionRule rule_constant_or_delegate_byte_integers_forms_choice_4 __asm__("ccm_link_constant_or_delegate_byte_integers_forms_choice_4");
extern SdsInstructionRule rule_constant_or_symbol_integers_and_pointers_forms_choice_1 __asm__("ccm_link_constant_or_symbol_integers_and_pointers_forms");
extern SdsInstructionRule rule_constant_or_symbol_integers_and_pointers_forms_choice_10 __asm__("ccm_link_constant_or_symbol_integers_and_pointers_forms_choice_10");
extern SdsInstructionRule rule_constant_or_symbol_integers_and_pointers_forms_choice_11 __asm__("ccm_link_constant_or_symbol_integers_and_pointers_forms_choice_11");
extern SdsInstructionRule rule_constant_or_symbol_integers_and_pointers_forms_choice_12 __asm__("ccm_link_constant_or_symbol_integers_and_pointers_forms_choice_12");
extern SdsInstructionRule rule_constant_or_symbol_integers_and_pointers_forms_choice_13 __asm__("ccm_link_constant_or_symbol_integers_and_pointers_forms_choice_13");
extern SdsInstructionRule rule_constant_or_symbol_integers_and_pointers_forms_choice_14 __asm__("ccm_link_constant_or_symbol_integers_and_pointers_forms_choice_14");
extern SdsInstructionRule rule_constant_or_symbol_integers_and_pointers_forms_choice_15 __asm__("ccm_link_constant_or_symbol_integers_and_pointers_forms_choice_15");
extern SdsInstructionRule rule_constant_or_symbol_integers_and_pointers_forms_choice_16 __asm__("ccm_link_constant_or_symbol_integers_and_pointers_forms_choice_16");
extern SdsInstructionRule rule_constant_or_symbol_integers_and_pointers_forms_choice_17 __asm__("ccm_link_constant_or_symbol_integers_and_pointers_forms_choice_17");
extern SdsInstructionRule rule_constant_or_symbol_integers_and_pointers_forms_choice_18 __asm__("ccm_link_constant_or_symbol_integers_and_pointers_forms_choice_18");
extern SdsInstructionRule rule_constant_or_symbol_integers_and_pointers_forms_choice_19 __asm__("ccm_link_constant_or_symbol_integers_and_pointers_forms_choice_19");
extern SdsInstructionRule rule_constant_or_symbol_integers_and_pointers_forms_choice_2 __asm__("ccm_link_constant_or_symbol_integers_and_pointers_forms_choice_2");
extern SdsInstructionRule rule_constant_or_symbol_integers_and_pointers_forms_choice_3 __asm__("ccm_link_constant_or_symbol_integers_and_pointers_forms_choice_3");
extern SdsInstructionRule rule_constant_or_symbol_integers_and_pointers_forms_choice_4 __asm__("ccm_link_constant_or_symbol_integers_and_pointers_forms_choice_4");
extern SdsInstructionRule rule_constant_or_symbol_integers_and_pointers_forms_choice_5 __asm__("ccm_link_constant_or_symbol_integers_and_pointers_forms_choice_5");
extern SdsInstructionRule rule_constant_or_symbol_integers_and_pointers_forms_choice_6 __asm__("ccm_link_constant_or_symbol_integers_and_pointers_forms_choice_6");
extern SdsInstructionRule rule_constant_or_symbol_integers_and_pointers_forms_choice_7 __asm__("ccm_link_constant_or_symbol_integers_and_pointers_forms_choice_7");
extern SdsInstructionRule rule_constant_or_symbol_integers_and_pointers_forms_choice_8 __asm__("ccm_link_constant_or_symbol_integers_and_pointers_forms_choice_8");
extern SdsInstructionRule rule_constant_or_symbol_integers_and_pointers_forms_choice_9 __asm__("ccm_link_constant_or_symbol_integers_and_pointers_forms_choice_9");
extern SdsInstructionRule rule_convert_longs_and_pointers_forms_choice_1 __asm__("ccm_link_convert_longs_and_pointers_forms");
extern SdsInstructionRule rule_convert_longs_and_pointers_forms_choice_2 __asm__("ccm_link_convert_longs_and_pointers_forms_choice_2");
extern SdsInstructionRule rule_convert_or_delegate_longs_and_pointers_forms_choice_1 __asm__("ccm_link_convert_or_delegate_longs_and_pointers_forms");
extern SdsInstructionRule rule_convert_or_delegate_longs_and_pointers_forms_choice_2 __asm__("ccm_link_convert_or_delegate_longs_and_pointers_forms_choice_2");
extern SdsInstructionRule rule_convert_or_symbol_longs_and_pointers_forms_choice_1 __asm__("ccm_link_convert_or_symbol_longs_and_pointers_forms");
extern SdsInstructionRule rule_convert_or_symbol_longs_and_pointers_forms_choice_2 __asm__("ccm_link_convert_or_symbol_longs_and_pointers_forms_choice_2");
extern SdsInstructionRule rule_convert_signed_integers_forms_choice_1 __asm__("ccm_link_convert_signed_integers_forms");
extern SdsInstructionRule rule_convert_signed_integers_forms_choice_2 __asm__("ccm_link_convert_signed_integers_forms_choice_2");
extern SdsInstructionRule rule_convert_signed_integers_forms_choice_3 __asm__("ccm_link_convert_signed_integers_forms_choice_3");
extern SdsInstructionRule rule_convert_signed_integers_forms_choice_4 __asm__("ccm_link_convert_signed_integers_forms_choice_4");
extern SdsInstructionRule rule_delegate_byte_integers_forms_2_choice_1 __asm__("ccm_link_delegate_byte_integers_forms_2");
extern SdsInstructionRule rule_delegate_byte_integers_forms_2_choice_2 __asm__("ccm_link_delegate_byte_integers_forms_2_choice_2");
extern SdsInstructionRule rule_delegate_byte_integers_forms_2_choice_3 __asm__("ccm_link_delegate_byte_integers_forms_2_choice_3");
extern SdsInstructionRule rule_delegate_byte_integers_forms_2_choice_4 __asm__("ccm_link_delegate_byte_integers_forms_2_choice_4");
extern SdsInstructionRule rule_delegate_byte_integers_forms_3_choice_1 __asm__("ccm_link_delegate_byte_integers_forms_3");
extern SdsInstructionRule rule_delegate_byte_integers_forms_3_choice_2 __asm__("ccm_link_delegate_byte_integers_forms_3_choice_2");
extern SdsInstructionRule rule_delegate_byte_integers_forms_choice_1 __asm__("ccm_link_delegate_byte_integers_forms");
extern SdsInstructionRule rule_delegate_byte_integers_forms_choice_2 __asm__("ccm_link_delegate_byte_integers_forms_choice_2");
extern SdsInstructionRule rule_delegate_byte_integers_forms_choice_3 __asm__("ccm_link_delegate_byte_integers_forms_choice_3");
extern SdsInstructionRule rule_delegate_integers_and_pointers_forms_choice_1 __asm__("ccm_link_delegate_integers_and_pointers_forms");
extern SdsInstructionRule rule_delegate_integers_and_pointers_forms_choice_2 __asm__("ccm_link_scaled_index_long_identity_rule");
extern SdsInstructionRule rule_delegate_longs_and_pointers_forms_2_choice_1 __asm__("ccm_link_delegate_longs_and_pointers_forms_2");
extern SdsInstructionRule rule_delegate_longs_and_pointers_forms_2_choice_2 __asm__("ccm_link_delegate_longs_and_pointers_forms_2_choice_2");
extern SdsInstructionRule rule_delegate_longs_and_pointers_forms_2_choice_3 __asm__("ccm_link_delegate_longs_and_pointers_forms_2_choice_3");
extern SdsInstructionRule rule_delegate_longs_and_pointers_forms_3 __asm__("ccm_link_delegate_longs_and_pointers_forms_3");
extern SdsInstructionRule rule_delegate_longs_and_pointers_forms_4 __asm__("ccm_link_delegate_longs_and_pointers_forms_4");
extern SdsInstructionRule rule_delegate_longs_and_pointers_forms_choice_1 __asm__("ccm_link_delegate_longs_and_pointers_forms");
extern SdsInstructionRule rule_delegate_longs_and_pointers_forms_choice_2 __asm__("ccm_link_delegate_longs_and_pointers_forms_choice_2");
extern SdsInstructionRule rule_delegate_longs_and_pointers_forms_choice_3 __asm__("ccm_link_delegate_longs_and_pointers_forms_choice_3");
extern SdsInstructionRule rule_delegate_signed_byte_forms_choice_1 __asm__("ccm_link_delegate_signed_byte_forms");
extern SdsInstructionRule rule_delegate_signed_byte_forms_choice_2 __asm__("ccm_link_delegate_signed_byte_forms_choice_2");
extern SdsInstructionRule rule_delegate_signed_integers_forms_choice_1 __asm__("ccm_link_delegate_signed_integers_forms");
extern SdsInstructionRule rule_delegate_signed_integers_forms_choice_2 __asm__("ccm_link_delegate_signed_integers_forms_choice_2");
extern SdsInstructionRule rule_delegate_signed_integers_forms_choice_3 __asm__("ccm_link_delegate_signed_integers_forms_choice_3");
extern SdsInstructionRule rule_delegate_signed_integers_forms_choice_4 __asm__("ccm_link_delegate_signed_integers_forms_choice_4");
extern SdsInstructionRule rule_delegate_signed_integers_forms_choice_5 __asm__("ccm_link_delegate_signed_integers_forms_choice_5");
extern SdsInstructionRule rule_delegate_signed_integers_forms_choice_6 __asm__("ccm_link_delegate_signed_integers_forms_choice_6");
extern SdsInstructionRule rule_delegate_signed_integers_forms_choice_7 __asm__("ccm_link_delegate_signed_integers_forms_choice_7");
extern SdsInstructionRule rule_delegate_signed_integers_forms_choice_8 __asm__("ccm_link_delegate_signed_integers_forms_choice_8");
extern SdsInstructionRule rule_delegate_signed_integers_forms_choice_9 __asm__("ccm_link_delegate_signed_integers_forms_choice_9");
extern SdsInstructionRule rule_delegate_signed_word_forms_2_choice_1 __asm__("ccm_link_delegate_signed_word_forms_2");
extern SdsInstructionRule rule_delegate_signed_word_forms_2_choice_2 __asm__("ccm_link_delegate_signed_word_forms_2_choice_2");
extern SdsInstructionRule rule_delegate_signed_word_forms_choice_1 __asm__("ccm_link_delegate_signed_word_forms");
extern SdsInstructionRule rule_delegate_signed_word_forms_choice_2 __asm__("ccm_link_delegate_signed_word_forms_choice_2");
extern SdsInstructionRule rule_delegate_unsigned_byte_forms_choice_1 __asm__("ccm_link_delegate_unsigned_byte_forms");
extern SdsInstructionRule rule_delegate_unsigned_byte_forms_choice_2 __asm__("ccm_link_delegate_unsigned_byte_forms_choice_2");
extern SdsInstructionRule rule_delegate_word_or_long_integers_and_pointers_forms __asm__("ccm_link_delegate_word_or_long_integers_and_pointers_forms");
extern SdsInstructionRule rule_delegate_word_or_long_integers_and_pointers_forms_2_choice_1 __asm__("ccm_link_delegate_word_or_long_integers_and_pointers_forms_2");
extern SdsInstructionRule rule_delegate_word_or_long_integers_and_pointers_forms_2_choice_2 __asm__("ccm_link_delegate_word_or_long_integers_and_pointers_forms_2_choice_2");
extern SdsInstructionRule rule_delegate_word_or_long_integers_and_pointers_forms_2_choice_3 __asm__("ccm_link_delegate_word_or_long_integers_and_pointers_forms_2_choice_3");
extern SdsInstructionRule rule_delegate_word_or_long_integers_and_pointers_forms_2_choice_4 __asm__("ccm_link_delegate_word_or_long_integers_and_pointers_forms_2_choice_4");
extern SdsInstructionRule rule_delegate_words_and_pointers_forms_2_choice_1 __asm__("ccm_link_delegate_words_and_pointers_forms_2");
extern SdsInstructionRule rule_delegate_words_and_pointers_forms_2_choice_2 __asm__("ccm_link_delegate_words_and_pointers_forms_2_choice_2");
extern SdsInstructionRule rule_delegate_words_and_pointers_forms_choice_1 __asm__("ccm_link_delegate_words_and_pointers_forms");
extern SdsInstructionRule rule_delegate_words_and_pointers_forms_choice_2 __asm__("ccm_link_delegate_words_and_pointers_forms_choice_2");
extern SdsInstructionRule rule_delegate_words_and_pointers_forms_choice_3 __asm__("ccm_link_delegate_words_and_pointers_forms_choice_3");
extern SdsInstructionRule rule_direct_move_assignment_forms_choice_1 __asm__("ccm_link_direct_move_assignment_forms");
extern SdsInstructionRule rule_direct_move_assignment_forms_choice_10 __asm__("ccm_link_direct_move_assignment_forms_choice_10");
extern SdsInstructionRule rule_direct_move_assignment_forms_choice_11 __asm__("ccm_link_clear_long_assignment_rule");
extern SdsInstructionRule rule_direct_move_assignment_forms_choice_12 __asm__("ccm_link_direct_move_assignment_forms_choice_12");
extern SdsInstructionRule rule_direct_move_assignment_forms_choice_13 __asm__("ccm_link_direct_move_assignment_forms_choice_13");
extern SdsInstructionRule rule_direct_move_assignment_forms_choice_14 __asm__("ccm_link_direct_move_assignment_forms_choice_14");
extern SdsInstructionRule rule_direct_move_assignment_forms_choice_15 __asm__("ccm_link_direct_move_assignment_forms_choice_15");
extern SdsInstructionRule rule_direct_move_assignment_forms_choice_16 __asm__("ccm_link_direct_move_assignment_forms_choice_16");
extern SdsInstructionRule rule_direct_move_assignment_forms_choice_2 __asm__("ccm_link_direct_move_assignment_forms_choice_2");
extern SdsInstructionRule rule_direct_move_assignment_forms_choice_3 __asm__("ccm_link_direct_move_assignment_forms_choice_3");
extern SdsInstructionRule rule_direct_move_assignment_forms_choice_4 __asm__("ccm_link_clear_word_assignment_rule");
extern SdsInstructionRule rule_direct_move_assignment_forms_choice_5 __asm__("ccm_link_direct_move_assignment_forms_choice_5");
extern SdsInstructionRule rule_direct_move_assignment_forms_choice_6 __asm__("ccm_link_direct_move_assignment_forms_choice_6");
extern SdsInstructionRule rule_direct_move_assignment_forms_choice_7 __asm__("ccm_link_direct_move_assignment_forms_choice_7");
extern SdsInstructionRule rule_direct_move_assignment_forms_choice_8 __asm__("ccm_link_direct_move_assignment_forms_choice_8");
extern SdsInstructionRule rule_direct_move_assignment_forms_choice_9 __asm__("ccm_link_direct_move_assignment_forms_choice_9");
extern SdsInstructionRule rule_displacement_plus_base_forms __asm__("ccm_link_displacement_plus_base_forms");
extern SdsInstructionRule rule_displacement_plus_base_with_index_choice_forms_choice_1 __asm__("ccm_link_displacement_plus_base_with_index_choice_forms");
extern SdsInstructionRule rule_displacement_plus_base_with_index_choice_forms_choice_2 __asm__("ccm_link_displacement_plus_base_with_index_choice_forms_choice_2");
extern SdsInstructionRule rule_displacement_plus_register_forms __asm__("ccm_link_displacement_plus_register_forms");
extern SdsInstructionRule rule_div_assign_forms_choice_1 __asm__("ccm_link_div_assign_forms");
extern SdsInstructionRule rule_div_assign_forms_choice_2 __asm__("ccm_link_div_assign_forms_choice_2");
extern SdsInstructionRule rule_div_assign_forms_choice_3 __asm__("ccm_link_div_assign_forms_choice_3");
extern SdsInstructionRule rule_div_assign_forms_choice_4 __asm__("ccm_link_div_assign_forms_choice_4");
extern SdsInstructionRule rule_div_assign_forms_choice_5 __asm__("ccm_link_div_assign_forms_choice_5");
extern SdsInstructionRule rule_div_assign_forms_choice_6 __asm__("ccm_link_div_assign_forms_choice_6");
extern SdsInstructionRule rule_div_assign_forms_choice_7 __asm__("ccm_link_div_assign_forms_choice_7");
extern SdsInstructionRule rule_div_assign_forms_choice_8 __asm__("ccm_link_div_assign_forms_choice_8");
extern SdsInstructionRule rule_effective_address_assignment_forms_choice_1 __asm__("ccm_link_effective_address_assignment_forms");
extern SdsInstructionRule rule_effective_address_assignment_forms_choice_2 __asm__("ccm_link_effective_address_assignment_forms_choice_2");
extern SdsInstructionRule rule_effective_address_assignment_forms_choice_3 __asm__("ccm_link_effective_address_assignment_forms_choice_3");
extern SdsInstructionRule rule_effective_address_assignment_forms_choice_4 __asm__("ccm_link_effective_address_assignment_forms_choice_4");
extern SdsInstructionRule rule_effective_address_assignment_forms_choice_5 __asm__("ccm_link_effective_address_assignment_forms_choice_5");
extern SdsInstructionRule rule_extend_in_place_forms_choice_1 __asm__("ccm_link_extend_in_place_forms");
extern SdsInstructionRule rule_extend_in_place_forms_choice_10 __asm__("ccm_link_extend_in_place_forms_choice_10");
extern SdsInstructionRule rule_extend_in_place_forms_choice_11 __asm__("ccm_link_extend_in_place_forms_choice_11");
extern SdsInstructionRule rule_extend_in_place_forms_choice_2 __asm__("ccm_link_extend_in_place_forms_choice_2");
extern SdsInstructionRule rule_extend_in_place_forms_choice_3 __asm__("ccm_link_extend_in_place_forms_choice_3");
extern SdsInstructionRule rule_extend_in_place_forms_choice_4 __asm__("ccm_link_extend_in_place_forms_choice_4");
extern SdsInstructionRule rule_extend_in_place_forms_choice_5 __asm__("ccm_link_extend_in_place_forms_choice_5");
extern SdsInstructionRule rule_extend_in_place_forms_choice_6 __asm__("ccm_link_extend_in_place_forms_choice_6");
extern SdsInstructionRule rule_extend_in_place_forms_choice_7 __asm__("ccm_link_extend_in_place_forms_choice_7");
extern SdsInstructionRule rule_extend_in_place_forms_choice_8 __asm__("ccm_link_extend_in_place_forms_choice_8");
extern SdsInstructionRule rule_extend_in_place_forms_choice_9 __asm__("ccm_link_extend_in_place_forms_choice_9");
extern SdsInstructionRule rule_float_to_integer_library_conversion_forms_choice_1 __asm__("ccm_link_float_to_integer_library_conversion_forms");
extern SdsInstructionRule rule_float_to_integer_library_conversion_forms_choice_2 __asm__("ccm_link_float_to_integer_library_conversion_forms_choice_2");
extern SdsInstructionRule rule_float_to_integer_library_conversion_forms_choice_3 __asm__("ccm_link_float_to_integer_library_conversion_forms_choice_3");
extern SdsInstructionRule rule_immediate_displacement_addition_forms __asm__("ccm_link_immediate_displacement_addition_forms");
extern SdsInstructionRule rule_indexed_addition_with_fallback_forms_choice_1 __asm__("ccm_link_indexed_addition_with_fallback_forms");
extern SdsInstructionRule rule_indexed_addition_with_fallback_forms_choice_2 __asm__("ccm_link_indexed_addition_with_fallback_forms_choice_2");
extern SdsInstructionRule rule_indexed_addition_with_fallback_forms_choice_3 __asm__("ccm_link_indexed_addition_with_fallback_forms_choice_3");
extern SdsInstructionRule rule_indexed_addition_with_fallback_forms_choice_4 __asm__("ccm_link_indexed_addition_with_fallback_forms_choice_4");
extern SdsInstructionRule rule_indirection_all_matchable_forms_choice_1 __asm__("ccm_link_indirection_all_matchable_forms");
extern SdsInstructionRule rule_indirection_all_matchable_forms_choice_10 __asm__("ccm_link_indirection_all_matchable_forms_choice_10");
extern SdsInstructionRule rule_indirection_all_matchable_forms_choice_11 __asm__("ccm_link_indirection_all_matchable_forms_choice_11");
extern SdsInstructionRule rule_indirection_all_matchable_forms_choice_12 __asm__("ccm_link_indirection_all_matchable_forms_choice_12");
extern SdsInstructionRule rule_indirection_all_matchable_forms_choice_13 __asm__("ccm_link_indirection_all_matchable_forms_choice_13");
extern SdsInstructionRule rule_indirection_all_matchable_forms_choice_14 __asm__("ccm_link_indirection_all_matchable_forms_choice_14");
extern SdsInstructionRule rule_indirection_all_matchable_forms_choice_15 __asm__("ccm_link_indirection_all_matchable_forms_choice_15");
extern SdsInstructionRule rule_indirection_all_matchable_forms_choice_2 __asm__("ccm_link_indirection_all_matchable_forms_choice_2");
extern SdsInstructionRule rule_indirection_all_matchable_forms_choice_3 __asm__("ccm_link_indirection_all_matchable_forms_choice_3");
extern SdsInstructionRule rule_indirection_all_matchable_forms_choice_4 __asm__("ccm_link_indirection_all_matchable_forms_choice_4");
extern SdsInstructionRule rule_indirection_all_matchable_forms_choice_5 __asm__("ccm_link_indirection_all_matchable_forms_choice_5");
extern SdsInstructionRule rule_indirection_all_matchable_forms_choice_6 __asm__("ccm_link_indirection_all_matchable_forms_choice_6");
extern SdsInstructionRule rule_indirection_all_matchable_forms_choice_7 __asm__("ccm_link_indirection_all_matchable_forms_choice_7");
extern SdsInstructionRule rule_indirection_all_matchable_forms_choice_8 __asm__("ccm_link_indirection_all_matchable_forms_choice_8");
extern SdsInstructionRule rule_indirection_all_matchable_forms_choice_9 __asm__("ccm_link_indirection_all_matchable_forms_choice_9");
extern SdsInstructionRule rule_indirection_byte_integers_forms_choice_1 __asm__("ccm_link_indirection_byte_integers_forms");
extern SdsInstructionRule rule_indirection_byte_integers_forms_choice_2 __asm__("ccm_link_indirection_byte_integers_forms_choice_2");
extern SdsInstructionRule rule_long_assign_form __asm__("ccm_link_assign_supplementary_forms_2");
extern SdsInstructionRule rule_long_assign_form_2 __asm__("ccm_link_assign_supplementary_forms_3");
extern SdsInstructionRule rule_long_assign_form_3 __asm__("ccm_link_assign_or_convert_supplementary_forms");
extern SdsInstructionRule rule_long_delegate_form __asm__("ccm_link_delegate_or_constant_supplementary_forms");
extern SdsInstructionRule rule_long_delegate_form_2 __asm__("ccm_link_delegate_supplementary_forms_4");
extern SdsInstructionRule rule_long_extend_in_place_form __asm__("ccm_link_extend_in_place_supplementary_forms");
extern SdsInstructionRule rule_long_indexed_addition_forms_choice_1 __asm__("ccm_link_long_indexed_addition_forms");
extern SdsInstructionRule rule_long_indexed_addition_forms_choice_2 __asm__("ccm_link_long_indexed_addition_forms_choice_2");
extern SdsInstructionRule rule_long_indexed_addition_forms_choice_3 __asm__("ccm_link_long_indexed_addition_forms_choice_3");
extern SdsInstructionRule rule_long_indirection_form __asm__("ccm_link_indirection_supplementary_forms");
extern SdsInstructionRule rule_long_indirection_form_2 __asm__("ccm_link_indirection_supplementary_forms_2");
extern SdsInstructionRule rule_long_multiply_words_form __asm__("ccm_link_multiply_words_supplementary_forms");
extern SdsInstructionRule rule_mul_assign_forms_choice_1 __asm__("ccm_link_mul_assign_forms");
extern SdsInstructionRule rule_mul_assign_forms_choice_2 __asm__("ccm_link_mul_assign_forms_choice_2");
extern SdsInstructionRule rule_mul_assign_forms_choice_3 __asm__("ccm_link_mul_assign_forms_choice_3");
extern SdsInstructionRule rule_mul_assign_forms_choice_4 __asm__("ccm_link_mul_assign_forms_choice_4");
extern SdsInstructionRule rule_mul_assign_forms_choice_5 __asm__("ccm_link_mul_assign_forms_choice_5");
extern SdsInstructionRule rule_neg_in_place_forms_choice_1 __asm__("ccm_link_neg_in_place_forms");
extern SdsInstructionRule rule_neg_in_place_forms_choice_2 __asm__("ccm_link_neg_in_place_forms_choice_2");
extern SdsInstructionRule rule_neg_in_place_forms_choice_3 __asm__("ccm_link_neg_in_place_forms_choice_3");
extern SdsInstructionRule rule_neg_in_place_forms_choice_4 __asm__("ccm_link_neg_in_place_forms_choice_4");
extern SdsInstructionRule rule_no_value_word_or_long_integers_and_pointers_forms_choice_1 __asm__("ccm_link_no_value_word_or_long_integers_and_pointers_forms");
extern SdsInstructionRule rule_no_value_word_or_long_integers_and_pointers_forms_choice_2 __asm__("ccm_link_no_value_word_or_long_integers_and_pointers_forms_choice_2");
extern SdsInstructionRule rule_no_value_word_or_long_integers_and_pointers_forms_choice_3 __asm__("ccm_link_no_value_word_or_long_integers_and_pointers_forms_choice_3");
extern SdsInstructionRule rule_operand_add_form __asm__("ccm_link_add_supplementary_forms_2");
extern SdsInstructionRule rule_operand_add_form_2 __asm__("ccm_link_scaled_index_forms_supplementary_forms_3");
extern SdsInstructionRule rule_operand_add_form_3 __asm__("ccm_link_add_supplementary_forms_9");
extern SdsInstructionRule rule_operand_add_form_4 __asm__("ccm_link_add_supplementary_forms_10");
extern SdsInstructionRule rule_operand_add_form_5 __asm__("ccm_link_add_supplementary_forms_11");
extern SdsInstructionRule rule_operand_assign_form __asm__("ccm_link_assign_supplementary_forms_3_choice_2");
extern SdsInstructionRule rule_operand_assign_form_10 __asm__("ccm_link_assign_supplementary_forms_3_choice_11");
extern SdsInstructionRule rule_operand_assign_form_11 __asm__("ccm_link_assign_supplementary_forms_3_choice_12");
extern SdsInstructionRule rule_operand_assign_form_12 __asm__("ccm_link_assign_supplementary_forms_3_choice_13");
extern SdsInstructionRule rule_operand_assign_form_13 __asm__("ccm_link_assign_supplementary_forms_3_choice_14");
extern SdsInstructionRule rule_operand_assign_form_14 __asm__("ccm_link_assign_supplementary_forms_3_choice_15");
extern SdsInstructionRule rule_operand_assign_form_15 __asm__("ccm_link_assign_supplementary_forms_3_choice_16");
extern SdsInstructionRule rule_operand_assign_form_16 __asm__("ccm_link_assign_or_convert_supplementary_forms_2");
extern SdsInstructionRule rule_operand_assign_form_2 __asm__("ccm_link_assign_supplementary_forms_3_choice_3");
extern SdsInstructionRule rule_operand_assign_form_3 __asm__("ccm_link_assign_supplementary_forms_3_choice_4");
extern SdsInstructionRule rule_operand_assign_form_4 __asm__("ccm_link_assign_supplementary_forms_3_choice_5");
extern SdsInstructionRule rule_operand_assign_form_5 __asm__("ccm_link_assign_supplementary_forms_3_choice_6");
extern SdsInstructionRule rule_operand_assign_form_6 __asm__("ccm_link_assign_supplementary_forms_3_choice_7");
extern SdsInstructionRule rule_operand_assign_form_7 __asm__("ccm_link_assign_supplementary_forms_3_choice_8");
extern SdsInstructionRule rule_operand_assign_form_8 __asm__("ccm_link_assign_supplementary_forms_3_choice_9");
extern SdsInstructionRule rule_operand_assign_form_9 __asm__("ccm_link_assign_supplementary_forms_3_choice_10");
extern SdsInstructionRule rule_operand_constant_form __asm__("ccm_link_constant_supplementary_forms_6");
extern SdsInstructionRule rule_operand_delegate_form __asm__("ccm_link_delegate_supplementary_forms_7_choice_3");
extern SdsInstructionRule rule_operand_delegate_form_2 __asm__("ccm_link_delegate_supplementary_forms_7_choice_4");
extern SdsInstructionRule rule_operand_delegate_form_3 __asm__("ccm_link_delegate_supplementary_forms_7_choice_5");
extern SdsInstructionRule rule_operand_delegate_form_4 __asm__("ccm_link_delegate_supplementary_forms_7_choice_6");
extern SdsInstructionRule rule_operand_delegate_form_5 __asm__("ccm_link_delegate_supplementary_forms_5");
extern SdsInstructionRule rule_operand_divide_form __asm__("ccm_link_divide_supplementary_forms");
extern SdsInstructionRule rule_operand_indirection_form __asm__("ccm_link_indirection_supplementary_forms_3");
extern SdsInstructionRule rule_operand_indirection_form_2 __asm__("ccm_link_indirection_supplementary_forms_3_choice_2");
extern SdsInstructionRule rule_operand_indirection_form_3 __asm__("ccm_link_indirection_supplementary_forms_4_choice_5");
extern SdsInstructionRule rule_operand_indirection_form_4 __asm__("ccm_link_indirection_supplementary_forms_4_choice_6");
extern SdsInstructionRule rule_operand_indirection_form_5 __asm__("ccm_link_indirection_supplementary_forms_4_choice_7");
extern SdsInstructionRule rule_operand_multiply_form __asm__("ccm_link_multiply_supplementary_forms");
extern SdsInstructionRule rule_operand_push_argument_form __asm__("ccm_link_push_argument_supplementary_forms");
extern SdsInstructionRule rule_operand_push_argument_form_10 __asm__("ccm_link_push_argument_supplementary_forms_2_choice_7");
extern SdsInstructionRule rule_operand_push_argument_form_11 __asm__("ccm_link_push_argument_supplementary_forms_2_choice_8");
extern SdsInstructionRule rule_operand_push_argument_form_12 __asm__("ccm_link_push_argument_supplementary_forms_2_choice_9");
extern SdsInstructionRule rule_operand_push_argument_form_13 __asm__("ccm_link_push_argument_supplementary_forms_2_choice_10");
extern SdsInstructionRule rule_operand_push_argument_form_14 __asm__("ccm_link_push_argument_supplementary_forms_2_choice_11");
extern SdsInstructionRule rule_operand_push_argument_form_15 __asm__("ccm_link_push_argument_supplementary_forms_2_choice_12");
extern SdsInstructionRule rule_operand_push_argument_form_16 __asm__("ccm_link_push_argument_supplementary_forms_2_choice_13");
extern SdsInstructionRule rule_operand_push_argument_form_17 __asm__("ccm_link_push_argument_supplementary_forms_2_choice_14");
extern SdsInstructionRule rule_operand_push_argument_form_18 __asm__("ccm_link_push_argument_supplementary_forms_2_choice_15");
extern SdsInstructionRule rule_operand_push_argument_form_19 __asm__("ccm_link_push_argument_supplementary_forms_2_choice_16");
extern SdsInstructionRule rule_operand_push_argument_form_2 __asm__("ccm_link_push_argument_or_negate_supplementary_forms");
extern SdsInstructionRule rule_operand_push_argument_form_20 __asm__("ccm_link_push_argument_supplementary_forms_2_choice_17");
extern SdsInstructionRule rule_operand_push_argument_form_3 __asm__("ccm_link_push_argument_or_negate_supplementary_forms_2");
extern SdsInstructionRule rule_operand_push_argument_form_4 __asm__("ccm_link_push_argument_supplementary_forms_2");
extern SdsInstructionRule rule_operand_push_argument_form_5 __asm__("ccm_link_push_argument_supplementary_forms_2_choice_2");
extern SdsInstructionRule rule_operand_push_argument_form_6 __asm__("ccm_link_push_argument_supplementary_forms_2_choice_3");
extern SdsInstructionRule rule_operand_push_argument_form_7 __asm__("ccm_link_push_argument_supplementary_forms_2_choice_4");
extern SdsInstructionRule rule_operand_push_argument_form_8 __asm__("ccm_link_push_argument_supplementary_forms_2_choice_5");
extern SdsInstructionRule rule_operand_push_argument_form_9 __asm__("ccm_link_push_argument_supplementary_forms_2_choice_6");
extern SdsInstructionRule rule_operand_register_form __asm__("ccm_link_register_rule_d0_override");
extern SdsInstructionRule rule_operand_register_form_10 __asm__("ccm_link_register_supplementary_forms_choice_10");
extern SdsInstructionRule rule_operand_register_form_11 __asm__("ccm_link_register_supplementary_forms_choice_11");
extern SdsInstructionRule rule_operand_register_form_12 __asm__("ccm_link_register_supplementary_forms_choice_12");
extern SdsInstructionRule rule_operand_register_form_13 __asm__("ccm_link_register_supplementary_forms_choice_13");
extern SdsInstructionRule rule_operand_register_form_14 __asm__("ccm_link_register_supplementary_forms_choice_14");
extern SdsInstructionRule rule_operand_register_form_15 __asm__("ccm_link_register_supplementary_forms_choice_15");
extern SdsInstructionRule rule_operand_register_form_16 __asm__("ccm_link_register_supplementary_forms_choice_16");
extern SdsInstructionRule rule_operand_register_form_2 __asm__("ccm_link_count_scratch_rule");
extern SdsInstructionRule rule_operand_register_form_3 __asm__("ccm_link_register_supplementary_forms_choice_3");
extern SdsInstructionRule rule_operand_register_form_4 __asm__("ccm_link_register_supplementary_forms_choice_4");
extern SdsInstructionRule rule_operand_register_form_5 __asm__("ccm_link_register_supplementary_forms_choice_5");
extern SdsInstructionRule rule_operand_register_form_6 __asm__("ccm_link_register_supplementary_forms_choice_6");
extern SdsInstructionRule rule_operand_register_form_7 __asm__("ccm_link_register_supplementary_forms_choice_7");
extern SdsInstructionRule rule_operand_register_form_8 __asm__("ccm_link_register_supplementary_forms_choice_8");
extern SdsInstructionRule rule_operand_register_form_9 __asm__("ccm_link_index_scratch_rule");
extern SdsInstructionRule rule_operand_subtract_form __asm__("ccm_link_subtract_supplementary_forms");
extern SdsInstructionRule rule_operand_test_value_form __asm__("ccm_link_test_value_supplementary_forms");
extern SdsInstructionRule rule_or_assign_forms_choice_1 __asm__("ccm_link_or_assign_forms");
extern SdsInstructionRule rule_or_assign_forms_choice_10 __asm__("ccm_link_or_assign_forms_choice_10");
extern SdsInstructionRule rule_or_assign_forms_choice_11 __asm__("ccm_link_or_assign_forms_choice_11");
extern SdsInstructionRule rule_or_assign_forms_choice_12 __asm__("ccm_link_set_long_bits_0_to_7_rule");
extern SdsInstructionRule rule_or_assign_forms_choice_13 __asm__("ccm_link_set_long_bits_8_to_15_rule");
extern SdsInstructionRule rule_or_assign_forms_choice_14 __asm__("ccm_link_set_long_bits_16_to_23_rule");
extern SdsInstructionRule rule_or_assign_forms_choice_15 __asm__("ccm_link_set_long_bits_24_to_31_rule");
extern SdsInstructionRule rule_or_assign_forms_choice_16 __asm__("ccm_link_or_assign_forms_choice_16");
extern SdsInstructionRule rule_or_assign_forms_choice_17 __asm__("ccm_link_or_assign_forms_choice_17");
extern SdsInstructionRule rule_or_assign_forms_choice_18 __asm__("ccm_link_or_assign_forms_choice_18");
extern SdsInstructionRule rule_or_assign_forms_choice_19 __asm__("ccm_link_or_assign_forms_choice_19");
extern SdsInstructionRule rule_or_assign_forms_choice_2 __asm__("ccm_link_or_assign_byte_alternate_rule");
extern SdsInstructionRule rule_or_assign_forms_choice_3 __asm__("ccm_link_or_assign_forms_choice_3");
extern SdsInstructionRule rule_or_assign_forms_choice_4 __asm__("ccm_link_or_assign_byte_rule");
extern SdsInstructionRule rule_or_assign_forms_choice_5 __asm__("ccm_link_or_assign_forms_choice_5");
extern SdsInstructionRule rule_or_assign_forms_choice_6 __asm__("ccm_link_set_word_bits_0_to_7_rule");
extern SdsInstructionRule rule_or_assign_forms_choice_7 __asm__("ccm_link_set_word_bits_8_to_15_rule");
extern SdsInstructionRule rule_or_assign_forms_choice_8 __asm__("ccm_link_or_assign_forms_choice_8");
extern SdsInstructionRule rule_or_assign_forms_choice_9 __asm__("ccm_link_or_assign_forms_choice_9");
extern SdsInstructionRule rule_pc_relative_symbol_address_forms __asm__("ccm_link_pc_relative_symbol_address_forms");
extern SdsInstructionRule rule_pc_relative_symbol_operand_forms __asm__("ccm_link_pc_relative_symbol_operand_forms");
extern SdsInstructionRule rule_push_argument_scalar_or_aggregate_forms_2 __asm__("ccm_link_push_argument_scalar_or_aggregate_forms_2");
extern SdsInstructionRule rule_push_argument_scalar_or_aggregate_forms_choice_1 __asm__("ccm_link_push_argument_scalar_or_aggregate_forms");
extern SdsInstructionRule rule_push_argument_scalar_or_aggregate_forms_choice_2 __asm__("ccm_link_push_argument_scalar_or_aggregate_forms_choice_2");
extern SdsInstructionRule rule_push_forms_choice_1 __asm__("ccm_link_push_forms");
extern SdsInstructionRule rule_push_forms_choice_2 __asm__("ccm_link_push_forms_choice_2");
extern SdsInstructionRule rule_push_forms_choice_3 __asm__("ccm_link_push_forms_choice_3");
extern SdsInstructionRule rule_push_forms_choice_4 __asm__("ccm_link_push_forms_choice_4");
extern SdsInstructionRule rule_register_pair_addition_forms __asm__("ccm_link_register_pair_addition_forms");
extern SdsInstructionRule rule_remainder_assign_forms_choice_1 __asm__("ccm_link_remainder_assign_forms");
extern SdsInstructionRule rule_remainder_assign_forms_choice_2 __asm__("ccm_link_remainder_assign_forms_choice_2");
extern SdsInstructionRule rule_remainder_assign_forms_choice_3 __asm__("ccm_link_remainder_assign_forms_choice_3");
extern SdsInstructionRule rule_remainder_assign_forms_choice_4 __asm__("ccm_link_remainder_assign_forms_choice_4");
extern SdsInstructionRule rule_remainder_assign_forms_choice_5 __asm__("ccm_link_remainder_assign_forms_choice_5");
extern SdsInstructionRule rule_remainder_assign_forms_choice_6 __asm__("ccm_link_remainder_assign_forms_choice_6");
extern SdsInstructionRule rule_single_float_assign_form __asm__("ccm_link_assign_supplementary_forms_2_choice_2");
extern SdsInstructionRule rule_single_float_assign_form_2 __asm__("ccm_link_assign_supplementary_forms_2_choice_3");
extern SdsInstructionRule rule_single_float_assign_form_3 __asm__("ccm_link_assign_supplementary_forms_8_choice_2");
extern SdsInstructionRule rule_single_float_assign_form_4 __asm__("ccm_link_assign_supplementary_forms_9");
extern SdsInstructionRule rule_single_float_assign_form_5 __asm__("ccm_link_assign_supplementary_forms_9_choice_2");
extern SdsInstructionRule rule_single_float_assign_form_6 __asm__("ccm_link_assign_supplementary_forms_9_choice_3");
extern SdsInstructionRule rule_single_float_assign_form_7 __asm__("ccm_link_assign_supplementary_forms_9_choice_4");
extern SdsInstructionRule rule_single_float_assign_form_8 __asm__("ccm_link_assign_supplementary_forms_9_choice_5");
extern SdsInstructionRule rule_single_float_assign_form_9 __asm__("ccm_link_assign_supplementary_forms_9_choice_6");
extern SdsInstructionRule rule_single_float_constant_form __asm__("ccm_link_constant_supplementary_forms_7_choice_2");
extern SdsInstructionRule rule_single_float_convert_form __asm__("ccm_link_assign_or_convert_supplementary_forms_2_choice_2");
extern SdsInstructionRule rule_single_float_convert_form_2 __asm__("ccm_link_assign_or_convert_supplementary_forms_2_choice_3");
extern SdsInstructionRule rule_single_float_convert_form_3 __asm__("ccm_link_assign_or_convert_supplementary_forms_2_choice_4");
extern SdsInstructionRule rule_single_float_convert_form_4 __asm__("ccm_link_assign_or_convert_supplementary_forms_2_choice_5");
extern SdsInstructionRule rule_single_float_convert_form_5 __asm__("ccm_link_assign_or_convert_supplementary_forms_2_choice_6");
extern SdsInstructionRule rule_single_float_convert_form_6 __asm__("ccm_link_assign_or_convert_supplementary_forms_2_choice_7");
extern SdsInstructionRule rule_single_float_delegate_form __asm__("ccm_link_delegate_supplementary_forms_7");
extern SdsInstructionRule rule_single_float_delegate_form_2 __asm__("ccm_link_delegate_supplementary_forms_4_choice_2");
extern SdsInstructionRule rule_single_float_extend_in_place_form __asm__("ccm_link_extend_in_place_supplementary_forms_choice_2");
extern SdsInstructionRule rule_single_float_indirection_form __asm__("ccm_link_indirection_supplementary_forms_2_choice_2");
extern SdsInstructionRule rule_single_float_indirection_form_2 __asm__("ccm_link_indirection_supplementary_forms_choice_2");
extern SdsInstructionRule rule_single_float_indirection_form_3 __asm__("ccm_link_indirection_supplementary_forms_4");
extern SdsInstructionRule rule_single_float_indirection_form_4 __asm__("ccm_link_indirection_supplementary_forms_4_choice_2");
extern SdsInstructionRule rule_single_float_negate_form __asm__("ccm_link_push_argument_or_negate_supplementary_forms_choice_2");
extern SdsInstructionRule rule_single_float_negate_in_place_form __asm__("ccm_link_negate_in_place_supplementary_forms");
extern SdsInstructionRule rule_sub_assign_forms_choice_1 __asm__("ccm_link_sub_assign_forms");
extern SdsInstructionRule rule_sub_assign_forms_choice_10 __asm__("ccm_link_sub_assign_forms_choice_10");
extern SdsInstructionRule rule_sub_assign_forms_choice_11 __asm__("ccm_link_sub_assign_forms_choice_11");
extern SdsInstructionRule rule_sub_assign_forms_choice_12 __asm__("ccm_link_sub_assign_forms_choice_12");
extern SdsInstructionRule rule_sub_assign_forms_choice_13 __asm__("ccm_link_sub_assign_forms_choice_13");
extern SdsInstructionRule rule_sub_assign_forms_choice_14 __asm__("ccm_link_sub_assign_forms_choice_14");
extern SdsInstructionRule rule_sub_assign_forms_choice_15 __asm__("ccm_link_sub_assign_forms_choice_15");
extern SdsInstructionRule rule_sub_assign_forms_choice_16 __asm__("ccm_link_sub_assign_forms_choice_16");
extern SdsInstructionRule rule_sub_assign_forms_choice_17 __asm__("ccm_link_sub_assign_forms_choice_17");
extern SdsInstructionRule rule_sub_assign_forms_choice_18 __asm__("ccm_link_sub_assign_forms_choice_18");
extern SdsInstructionRule rule_sub_assign_forms_choice_19 __asm__("ccm_link_sub_assign_forms_choice_19");
extern SdsInstructionRule rule_sub_assign_forms_choice_2 __asm__("ccm_link_sub_assign_forms_choice_2");
extern SdsInstructionRule rule_sub_assign_forms_choice_20 __asm__("ccm_link_sub_assign_forms_choice_20");
extern SdsInstructionRule rule_sub_assign_forms_choice_21 __asm__("ccm_link_sub_assign_forms_choice_21");
extern SdsInstructionRule rule_sub_assign_forms_choice_22 __asm__("ccm_link_sub_assign_forms_choice_22");
extern SdsInstructionRule rule_sub_assign_forms_choice_23 __asm__("ccm_link_sub_assign_forms_choice_23");
extern SdsInstructionRule rule_sub_assign_forms_choice_24 __asm__("ccm_link_sub_assign_forms_choice_24");
extern SdsInstructionRule rule_sub_assign_forms_choice_25 __asm__("ccm_link_sub_assign_forms_choice_25");
extern SdsInstructionRule rule_sub_assign_forms_choice_26 __asm__("ccm_link_sub_assign_forms_choice_26");
extern SdsInstructionRule rule_sub_assign_forms_choice_27 __asm__("ccm_link_sub_assign_forms_choice_27");
extern SdsInstructionRule rule_sub_assign_forms_choice_28 __asm__("ccm_link_sub_assign_forms_choice_28");
extern SdsInstructionRule rule_sub_assign_forms_choice_29 __asm__("ccm_link_sub_assign_forms_choice_29");
extern SdsInstructionRule rule_sub_assign_forms_choice_3 __asm__("ccm_link_sub_assign_forms_choice_3");
extern SdsInstructionRule rule_sub_assign_forms_choice_4 __asm__("ccm_link_sub_assign_forms_choice_4");
extern SdsInstructionRule rule_sub_assign_forms_choice_5 __asm__("ccm_link_sub_assign_forms_choice_5");
extern SdsInstructionRule rule_sub_assign_forms_choice_6 __asm__("ccm_link_sub_assign_forms_choice_6");
extern SdsInstructionRule rule_sub_assign_forms_choice_7 __asm__("ccm_link_sub_assign_forms_choice_7");
extern SdsInstructionRule rule_sub_assign_forms_choice_8 __asm__("ccm_link_sub_assign_forms_choice_8");
extern SdsInstructionRule rule_sub_assign_forms_choice_9 __asm__("ccm_link_sub_assign_forms_choice_9");
extern SdsInstructionRule rule_symbol_or_constant_words_and_pointers_forms_choice_1 __asm__("ccm_link_symbol_or_constant_words_and_pointers_forms");
extern SdsInstructionRule rule_symbol_or_constant_words_and_pointers_forms_choice_2 __asm__("ccm_link_symbol_or_constant_words_and_pointers_forms_choice_2");
extern SdsInstructionRule rule_symbol_or_constant_words_and_pointers_forms_choice_3 __asm__("ccm_link_symbol_or_constant_words_and_pointers_forms_choice_3");
extern SdsInstructionRule rule_symbol_or_constant_words_and_pointers_forms_choice_4 __asm__("ccm_link_symbol_or_constant_words_and_pointers_forms_choice_4");
extern SdsInstructionRule rule_symbol_or_constant_words_and_pointers_forms_choice_5 __asm__("ccm_link_symbol_or_constant_words_and_pointers_forms_choice_5");
extern SdsInstructionRule rule_symbol_or_constant_words_and_pointers_forms_choice_6 __asm__("ccm_link_symbol_or_constant_words_and_pointers_forms_choice_6");
extern SdsInstructionRule rule_test_bit_forms_choice_1 __asm__("ccm_link_test_bit_forms");
extern SdsInstructionRule rule_test_bit_forms_choice_10 __asm__("ccm_link_test_bit_forms_choice_10");
extern SdsInstructionRule rule_test_bit_forms_choice_11 __asm__("ccm_link_test_bit_forms_choice_11");
extern SdsInstructionRule rule_test_bit_forms_choice_12 __asm__("ccm_link_test_bit_forms_choice_12");
extern SdsInstructionRule rule_test_bit_forms_choice_13 __asm__("ccm_link_test_bit_forms_choice_13");
extern SdsInstructionRule rule_test_bit_forms_choice_14 __asm__("ccm_link_test_bit_forms_choice_14");
extern SdsInstructionRule rule_test_bit_forms_choice_15 __asm__("ccm_link_test_bit_forms_choice_15");
extern SdsInstructionRule rule_test_bit_forms_choice_16 __asm__("ccm_link_test_bit_forms_choice_16");
extern SdsInstructionRule rule_test_bit_forms_choice_17 __asm__("ccm_link_test_bit_forms_choice_17");
extern SdsInstructionRule rule_test_bit_forms_choice_18 __asm__("ccm_link_test_bit_forms_choice_18");
extern SdsInstructionRule rule_test_bit_forms_choice_2 __asm__("ccm_link_test_bit_forms_choice_2");
extern SdsInstructionRule rule_test_bit_forms_choice_3 __asm__("ccm_link_test_bit_forms_choice_3");
extern SdsInstructionRule rule_test_bit_forms_choice_4 __asm__("ccm_link_test_bit_forms_choice_4");
extern SdsInstructionRule rule_test_bit_forms_choice_5 __asm__("ccm_link_btst_bit_test_rule");
extern SdsInstructionRule rule_test_bit_forms_choice_6 __asm__("ccm_link_test_bit_forms_choice_6");
extern SdsInstructionRule rule_test_bit_forms_choice_7 __asm__("ccm_link_test_bit_forms_choice_7");
extern SdsInstructionRule rule_test_bit_forms_choice_8 __asm__("ccm_link_test_bit_forms_choice_8");
extern SdsInstructionRule rule_test_bit_forms_choice_9 __asm__("ccm_link_test_bit_forms_choice_9");
extern SdsInstructionRule rule_test_forms_choice_1 __asm__("ccm_link_test_forms");
extern SdsInstructionRule rule_test_forms_choice_2 __asm__("ccm_link_test_forms_choice_2");
extern SdsInstructionRule rule_test_forms_choice_3 __asm__("ccm_link_test_forms_choice_3");
extern SdsInstructionRule rule_test_forms_choice_4 __asm__("ccm_link_test_forms_choice_4");
extern SdsInstructionRule rule_test_forms_choice_5 __asm__("ccm_link_test_forms_choice_5");
extern SdsInstructionRule rule_test_forms_choice_6 __asm__("ccm_link_test_forms_choice_6");
extern SdsInstructionRule rule_wide_float_assign_form __asm__("ccm_link_assign_supplementary_forms_2_choice_4");
extern SdsInstructionRule rule_wide_float_assign_form_2 __asm__("ccm_link_assign_supplementary_forms_2_choice_5");
extern SdsInstructionRule rule_wide_float_assign_form_3 __asm__("ccm_link_assign_supplementary_forms_8");
extern SdsInstructionRule rule_wide_float_assign_form_4 __asm__("ccm_link_assign_supplementary_forms_10");
extern SdsInstructionRule rule_wide_float_assign_form_5 __asm__("ccm_link_assign_supplementary_forms_10_choice_2");
extern SdsInstructionRule rule_wide_float_assign_form_6 __asm__("ccm_link_assign_supplementary_forms_10_choice_3");
extern SdsInstructionRule rule_wide_float_assign_form_7 __asm__("ccm_link_assign_supplementary_forms_10_choice_4");
extern SdsInstructionRule rule_wide_float_assign_form_8 __asm__("ccm_link_assign_supplementary_forms_10_choice_5");
extern SdsInstructionRule rule_wide_float_assign_form_9 __asm__("ccm_link_assign_supplementary_forms_10_choice_6");
extern SdsInstructionRule rule_wide_float_constant_form __asm__("ccm_link_constant_supplementary_forms_7_choice_3");
extern SdsInstructionRule rule_wide_float_convert_form __asm__("ccm_link_assign_or_convert_supplementary_forms_choice_2");
extern SdsInstructionRule rule_wide_float_convert_form_2 __asm__("ccm_link_assign_or_convert_supplementary_forms_2_choice_8");
extern SdsInstructionRule rule_wide_float_convert_form_3 __asm__("ccm_link_assign_or_convert_supplementary_forms_2_choice_9");
extern SdsInstructionRule rule_wide_float_convert_form_4 __asm__("ccm_link_assign_or_convert_supplementary_forms_2_choice_10");
extern SdsInstructionRule rule_wide_float_convert_form_5 __asm__("ccm_link_assign_or_convert_supplementary_forms_2_choice_11");
extern SdsInstructionRule rule_wide_float_convert_form_6 __asm__("ccm_link_assign_or_convert_supplementary_forms_2_choice_12");
extern SdsInstructionRule rule_wide_float_convert_form_7 __asm__("ccm_link_assign_or_convert_supplementary_forms_2_choice_13");
extern SdsInstructionRule rule_wide_float_delegate_form __asm__("ccm_link_delegate_supplementary_forms_7_choice_2");
extern SdsInstructionRule rule_wide_float_delegate_form_2 __asm__("ccm_link_delegate_supplementary_forms_4_choice_3");
extern SdsInstructionRule rule_wide_float_extend_in_place_form __asm__("ccm_link_extend_in_place_supplementary_forms_choice_3");
extern SdsInstructionRule rule_wide_float_indirection_form __asm__("ccm_link_indirection_supplementary_forms_4_choice_3");
extern SdsInstructionRule rule_wide_float_indirection_form_2 __asm__("ccm_link_indirection_supplementary_forms_4_choice_4");
extern SdsInstructionRule rule_wide_float_negate_form __asm__("ccm_link_push_argument_or_negate_supplementary_forms_2_choice_2");
extern SdsInstructionRule rule_wide_float_negate_in_place_form __asm__("ccm_link_negate_in_place_supplementary_forms_choice_2");
extern SdsInstructionRule rule_word_convert_form __asm__("ccm_link_convert_supplementary_forms_4");
extern SdsInstructionRule rule_word_indexed_addition_forms_choice_1 __asm__("ccm_link_word_indexed_addition_forms");
extern SdsInstructionRule rule_word_indexed_addition_forms_choice_2 __asm__("ccm_link_word_indexed_addition_forms_choice_2");
extern SdsInstructionRule rule_word_indexed_addition_forms_choice_3 __asm__("ccm_link_word_indexed_addition_forms_choice_3");
extern SdsInstructionRule rule_word_multiplication_expression_forms __asm__("ccm_link_word_multiplication_expression_forms");
extern SdsInstructionRule rule_word_multiply_bytes_form __asm__("ccm_link_multiply_bytes_supplementary_forms");
extern SdsInstructionRule rule_xor_assign_forms_choice_1 __asm__("ccm_link_xor_assign_forms");
extern SdsInstructionRule rule_xor_assign_forms_choice_10 __asm__("ccm_link_toggle_long_bits_0_to_7_rule");
extern SdsInstructionRule rule_xor_assign_forms_choice_11 __asm__("ccm_link_toggle_long_bits_8_to_15_rule");
extern SdsInstructionRule rule_xor_assign_forms_choice_12 __asm__("ccm_link_toggle_long_bits_16_to_23_rule");
extern SdsInstructionRule rule_xor_assign_forms_choice_13 __asm__("ccm_link_toggle_long_bits_24_to_31_rule");
extern SdsInstructionRule rule_xor_assign_forms_choice_14 __asm__("ccm_link_xor_assign_forms_choice_14");
extern SdsInstructionRule rule_xor_assign_forms_choice_15 __asm__("ccm_link_xor_assign_forms_choice_15");
extern SdsInstructionRule rule_xor_assign_forms_choice_16 __asm__("ccm_link_xor_assign_forms_choice_16");
extern SdsInstructionRule rule_xor_assign_forms_choice_2 __asm__("ccm_link_xor_assign_forms_choice_2");
extern SdsInstructionRule rule_xor_assign_forms_choice_3 __asm__("ccm_link_xor_assign_byte_rule");
extern SdsInstructionRule rule_xor_assign_forms_choice_4 __asm__("ccm_link_xor_assign_forms_choice_4");
extern SdsInstructionRule rule_xor_assign_forms_choice_5 __asm__("ccm_link_toggle_word_bits_0_to_7_rule");
extern SdsInstructionRule rule_xor_assign_forms_choice_6 __asm__("ccm_link_toggle_word_bits_8_to_15_rule");
extern SdsInstructionRule rule_xor_assign_forms_choice_7 __asm__("ccm_link_xor_assign_forms_choice_7");
extern SdsInstructionRule rule_xor_assign_forms_choice_8 __asm__("ccm_link_xor_assign_forms_choice_8");
extern SdsInstructionRule rule_xor_assign_forms_choice_9 __asm__("ccm_link_xor_assign_forms_choice_9");
extern SdsInstructionRule rule_zero_extend_byte_assignment_forms_choice_1 __asm__("ccm_link_zero_extend_byte_assignment_forms");
extern SdsInstructionRule rule_zero_extend_byte_assignment_forms_choice_2 __asm__("ccm_link_zero_extend_byte_assignment_forms_choice_2");

extern const char operand_2_r_l_template[] __asm__("ccm_link_text_data_2_r_l");
extern const char operand_2_r_l_template_2[] __asm__("ccm_link_text_data_2_r_l_2");
extern const char operand_4_r_l_template[] __asm__("ccm_link_text_data_4_r_l");
extern const char operand_4_r_l_template_2[] __asm__("ccm_link_text_data_4_r_l_2");
extern const char operand_8_r_l_template[] __asm__("ccm_link_text_data_8_r_l");
extern const char operand_8_r_l_template_2[] __asm__("ccm_link_text_data_8_r_l_2");
extern SdsInstructionRule *add_assign_operand_supplementary_table_2_2[] __asm__("ccm_link_add_assign_operand_supplementary_table_2");
extern SdsInstructionRule *add_assign_operand_supplementary_table_3[] __asm__("ccm_link_add_assign_operand_supplementary_table");
extern SdsInstructionRule *add_operand_supplementary_table_10[] __asm__("ccm_link_add_operand_supplementary_table");
extern SdsInstructionRule *add_operand_supplementary_table_2_2[] __asm__("ccm_link_add_operand_supplementary_table_2");
extern SdsInstructionRule *add_operand_supplementary_table_3_2[] __asm__("ccm_link_add_operand_supplementary_table_3");
extern SdsInstructionRule *add_operand_supplementary_table_4_2[] __asm__("ccm_link_add_operand_supplementary_table_4");
extern SdsInstructionRule *add_operand_supplementary_table_5_2[] __asm__("ccm_link_add_operand_supplementary_table_5");
extern SdsInstructionRule *add_operand_supplementary_table_6_2[] __asm__("ccm_link_add_operand_supplementary_table_6");
extern SdsInstructionRule *add_operand_supplementary_table_7_2[] __asm__("ccm_link_add_operand_supplementary_table_7");
extern const char and_l_0xff_d0_x_z_n_ultod_y_j_template[] __asm__("ccm_link_text_and_l_0xff_d0_x_z_n_ultod_y_j");
extern const char and_l_0xff_d0_x_z_n_ultos_y_j_template[] __asm__("ccm_link_text_and_l_0xff_d0_x_z_n_ultos_y_j");
extern const char and_l_0xffff_d0_x_z_n_ultod_y_template[] __asm__("ccm_link_text_and_l_0xffff_d0_x_z_n_ultod_y");
extern const char and_l_0xffff_d0_x_z_n_ultos_y_template[] __asm__("ccm_link_text_and_l_0xffff_d0_x_z_n_ultos_y");
extern const char asr_b_r_l_template[] __asm__("ccm_link_text_asr_b_r_l");
extern const char bfclr_l_o_l_template[] __asm__("ccm_link_text_bfclr_l_o_l");
extern const char bfexts_r_l_template[] __asm__("ccm_link_text_bfexts_r_l");
extern const char bfextu_r_l_template[] __asm__("ccm_link_text_bfextu_r_l");
extern const char bfins_r_l_o_l_template[] __asm__("ccm_link_text_bfins_r_l_o_l");
extern const char clr_b_l_template[] __asm__("ccm_link_text_clr_b_l");
extern SdsInstructionRule *constant_operand_supplementary_table_10[] __asm__("ccm_link_constant_operand_supplementary_table");
extern SdsInstructionRule *constant_operand_supplementary_table_2_2[] __asm__("ccm_link_constant_operand_supplementary_table_2");
extern SdsInstructionRule *constant_operand_supplementary_table_3_2[] __asm__("ccm_link_constant_operand_supplementary_table_3");
extern SdsInstructionRule *constant_operand_supplementary_table_4_2[] __asm__("ccm_link_constant_operand_supplementary_table_4");
extern SdsInstructionRule *constant_operand_supplementary_table_5_2[] __asm__("ccm_link_constant_operand_supplementary_table_5");
extern SdsInstructionRule *constant_operand_supplementary_table_6_2[] __asm__("ccm_link_constant_operand_supplementary_table_6");
extern SdsInstructionRule *constant_operand_supplementary_table_7_2[] __asm__("ccm_link_constant_operand_supplementary_table_7");
extern SdsInstructionRule *constant_operand_supplementary_table_8_2[] __asm__("ccm_link_constant_operand_supplementary_table_8");
extern SdsInstructionRule *constant_operand_supplementary_table_9_2[] __asm__("ccm_link_constant_operand_supplementary_table_9");
extern SdsInstructionRule *convert_operand_supplementary_table_2_2[] __asm__("ccm_link_convert_operand_supplementary_table_2");
extern SdsInstructionRule *convert_operand_supplementary_table_3_2[] __asm__("ccm_link_convert_operand_supplementary_table_3");
extern SdsInstructionRule *convert_operand_supplementary_table_4_2[] __asm__("ccm_link_convert_operand_supplementary_table_4");
extern SdsInstructionRule *convert_operand_supplementary_table_5_2[] __asm__("ccm_link_convert_operand_supplementary_table_5");
extern SdsInstructionRule *convert_operand_supplementary_table_6_2[] __asm__("ccm_link_convert_operand_supplementary_table_6");
extern SdsInstructionRule *convert_operand_supplementary_table_7[] __asm__("ccm_link_convert_operand_supplementary_table");
extern SdsInstructionRule *delegate_operand_supplementary_table_2_2[] __asm__("ccm_link_delegate_operand_supplementary_table_2");
extern SdsInstructionRule *delegate_operand_supplementary_table_3_2[] __asm__("ccm_link_delegate_operand_supplementary_table_3");
extern SdsInstructionRule *delegate_operand_supplementary_table_4_2[] __asm__("ccm_link_delegate_operand_supplementary_table_4");
extern SdsInstructionRule *delegate_operand_supplementary_table_5_2[] __asm__("ccm_link_delegate_operand_supplementary_table_5");
extern SdsInstructionRule *delegate_operand_supplementary_table_6_2[] __asm__("ccm_link_delegate_operand_supplementary_table_6");
extern SdsInstructionRule *delegate_operand_supplementary_table_7_2[] __asm__("ccm_link_delegate_operand_supplementary_table_7");
extern const char divs_l_r_l_template[] __asm__("ccm_link_text_divs_l_r_l");
extern const char divsl_l_r_1_l_move_l_1_l_template[] __asm__("ccm_link_text_divsl_l_r_1_l_move_l_1_l");
extern const char divu_l_r_l_template[] __asm__("ccm_link_text_divu_l_r_l");
extern const char divul_l_r_1_l_move_l_1_l_template[] __asm__("ccm_link_text_divul_l_r_1_l_move_l_1_l");
extern const char eori_l_0x80000000_l_template[] __asm__("ccm_link_text_eori_l_0x80000000_l");
extern const char ext_l_d0_x_z_n_sltod_y_j1_template[] __asm__("ccm_link_text_ext_l_d0_x_z_n_sltod_y_j1");
extern const char ext_l_d0_x_z_n_sltos_y_j1_template[] __asm__("ccm_link_text_ext_l_d0_x_z_n_sltos_y_j1");
extern const char ext_w_d0_ext_l_d0_x_z_n_sltod_template[] __asm__("ccm_link_text_ext_w_d0_ext_l_d0_x_z_n_sltod");
extern const char ext_w_d0_ext_l_d0_x_z_n_sltos_template[] __asm__("ccm_link_text_ext_w_d0_ext_l_d0_x_z_n_sltos");
extern const char extb_l_d0_x_z_n_sltod_y_j1_template[] __asm__("ccm_link_text_extb_l_d0_x_z_n_sltod_y_j1");
extern const char extb_l_d0_x_z_n_sltos_y_j1_template[] __asm__("ccm_link_text_extb_l_d0_x_z_n_sltos_y_j1");
extern const char extb_l_l_ext_w_r_divs_w_r_l_s_template[] __asm__("ccm_link_text_extb_l_l_ext_w_r_divs_w_r_l_s");
extern const char extb_l_l_ext_w_r_divs_w_r_l_template[] __asm__("ccm_link_text_extb_l_l_ext_w_r_divs_w_r_l");
extern const char fadd_s_r_l_template[] __asm__("ccm_link_text_fadd_s_r_l");
extern const char fadd_x_r_l_template[] __asm__("ccm_link_text_fadd_x_r_l");
extern const char fdiv_s_r_l_template[] __asm__("ccm_link_text_fdiv_s_r_l");
extern const char fdiv_x_r_l_template[] __asm__("ccm_link_text_fdiv_x_r_l");
extern const char fmul_s_r_l_template[] __asm__("ccm_link_text_fmul_s_r_l");
extern const char fmul_x_r_l_template[] __asm__("ccm_link_text_fmul_x_r_l");
extern const char fneg_x_l_template[] __asm__("ccm_link_text_fneg_x_l");
extern const char fsub_s_r_l_template[] __asm__("ccm_link_text_fsub_s_r_l");
extern const char fsub_x_r_l_template[] __asm__("ccm_link_text_fsub_x_r_l");
extern const char ftst_d_l_template[] __asm__("ccm_link_text_ftst_d_l");
extern const char ftst_s_l_template[] __asm__("ccm_link_text_ftst_s_l");
extern const char ftst_x_l_template[] __asm__("ccm_link_text_ftst_x_l");
extern const char l_1_l_2_l_2_template[] __asm__("ccm_link_text_l_1_l_2_l_2");
extern const char l_1_l_2_l_4_template[] __asm__("ccm_link_text_l_1_l_2_l_4");
extern const char l_1_l_2_l_8_template[] __asm__("ccm_link_text_l_1_l_2_l_8");
extern const char l_1_l_2_w_2_template[] __asm__("ccm_link_text_l_1_l_2_w_2");
extern const char l_1_l_2_w_4_template[] __asm__("ccm_link_text_l_1_l_2_w_4");
extern const char l_1_l_2_w_8_template[] __asm__("ccm_link_text_l_1_l_2_w_8");
extern const char l_r_template[] __asm__("ccm_link_text_l_r_8");
extern const char l_r_template_2[] __asm__("ccm_link_text_l_r_12");
extern const char l_w_2_template[] __asm__("ccm_link_text_l_w_2");
extern const char l_w_4_template[] __asm__("ccm_link_text_l_w_4");
extern const char move_b_r_z_1_l_1_move_b_template[] __asm__("ccm_link_text_move_b_r_z_1_l_1_move_b");
extern const char move_b_r_z_1_l_1_move_b_template_2[] __asm__("ccm_link_text_move_b_r_z_1_l_1_move_b_2");
extern const char move_b_r_z_1_l_1_move_b_template_3[] __asm__("ccm_link_text_move_b_r_z_1_l_1_move_b_4");
extern const char move_l_l_1_1_g_move_b_r_z_template[] __asm__("ccm_link_text_move_l_l_1_1_g_move_b_r_z");
extern const char move_l_l_1_g_move_b_r_z_1_template[] __asm__("ccm_link_text_move_l_l_1_g_move_b_r_z_1");
extern const char move_l_l_2_4_1_1_g_move_template[] __asm__("ccm_link_text_move_l_l_2_4_1_1_g_move");
extern const char move_l_l_2_4_1_g_move_l_template[] __asm__("ccm_link_text_move_l_l_2_4_1_g_move_l");
extern const char move_l_l_2_a7_move_l_d0_a7_template[] __asm__("ccm_link_text_move_l_l_2_a7_move_l_d0_a7_4");
extern const char move_l_l_4_1_1_g_move_l_template[] __asm__("ccm_link_text_move_l_l_4_1_1_g_move_l");
extern const char move_l_r_1_l_move_l_r_2_l_template[] __asm__("ccm_link_text_move_l_r_1_l_move_l_r_2_l");
extern const char move_l_r_g_1_g_lea_g_pc_1_template[] __asm__("ccm_link_text_move_l_r_g_1_g_lea_g_pc_1_2");
extern const char move_l_r_l_move_l_r_x4_l_x4_template[] __asm__("ccm_link_text_move_l_r_l_move_l_r_x4_l_x4");
extern const char move_l_r_l_template[] __asm__("ccm_link_text_move_l_r_l_2");
extern const char move_l_r_z_1_l_1_move_l_template[] __asm__("ccm_link_text_move_l_r_z_1_l_1_move_l");
extern const char move_l_r_z_1_l_1_move_l_template_2[] __asm__("ccm_link_text_move_l_r_z_1_l_1_move_l_2");
extern const char move_l_r_z_1_l_1_move_l_template_3[] __asm__("ccm_link_text_move_l_r_z_1_l_1_move_l_4");
extern const char move_l_r_z_1_l_1_move_w_template[] __asm__("ccm_link_text_move_l_r_z_1_l_1_move_w");
extern const char moveq_l_0_l_move_w_r_l_template[] __asm__("ccm_link_text_moveq_l_0_l_move_w_r_l");
extern const char mulu_l_r_l_template[] __asm__("ccm_link_text_mulu_l_r_l");
extern SdsInstructionRule *operand_add_assign_or_increment_in_place_rules_2[] __asm__("ccm_link_operand_add_assign_or_increment_in_place_rules");
extern SdsInstructionRule *operand_add_or_decrement_in_place_rules_2[] __asm__("ccm_link_operand_add_or_decrement_in_place_rules");
extern SdsInstructionRule *operand_add_rules_2[] __asm__("ccm_link_operand_add_rules");
extern SdsInstructionRule *operand_alternatives_rules_2[] __asm__("ccm_link_operand_alternatives_rules");
extern SdsInstructionRule *operand_constant_rules_2_2[] __asm__("ccm_link_operand_constant_rules_2");
extern SdsInstructionRule *operand_constant_rules_3_2[] __asm__("ccm_link_operand_constant_rules_3");
extern SdsInstructionRule *operand_constant_rules_4[] __asm__("ccm_link_operand_constant_rules");
extern SdsInstructionRule *operand_convert_rules_10_2[] __asm__("ccm_link_operand_convert_rules_10");
extern SdsInstructionRule *operand_convert_rules_11_2[] __asm__("ccm_link_operand_convert_rules_11");
extern SdsInstructionRule *operand_convert_rules_12_2[] __asm__("ccm_link_operand_convert_rules_12");
extern SdsInstructionRule *operand_convert_rules_13_2[] __asm__("ccm_link_operand_convert_rules_13");
extern SdsInstructionRule *operand_convert_rules_14_2[] __asm__("ccm_link_operand_convert_rules_14");
extern SdsInstructionRule *operand_convert_rules_15_2[] __asm__("ccm_link_operand_convert_rules_15");
extern SdsInstructionRule *operand_convert_rules_16[] __asm__("ccm_link_operand_convert_rules");
extern SdsInstructionRule *operand_convert_rules_2_2[] __asm__("ccm_link_operand_convert_rules_2");
extern SdsInstructionRule *operand_convert_rules_3_2[] __asm__("ccm_link_operand_convert_rules_3");
extern SdsInstructionRule *operand_convert_rules_4_2[] __asm__("ccm_link_operand_convert_rules_4");
extern SdsInstructionRule *operand_convert_rules_5_2[] __asm__("ccm_link_operand_convert_rules_5");
extern SdsInstructionRule *operand_convert_rules_6_2[] __asm__("ccm_link_operand_convert_rules_6");
extern SdsInstructionRule *operand_convert_rules_7_2[] __asm__("ccm_link_operand_convert_rules_7");
extern SdsInstructionRule *operand_convert_rules_8_2[] __asm__("ccm_link_operand_convert_rules_8");
extern SdsInstructionRule *operand_convert_rules_9_2[] __asm__("ccm_link_operand_convert_rules_9");
extern SdsInstructionRule *operand_delegate_rules_10_2[] __asm__("ccm_link_operand_delegate_rules_10");
extern SdsInstructionRule *operand_delegate_rules_11_2[] __asm__("ccm_link_operand_delegate_rules_11");
extern SdsInstructionRule *operand_delegate_rules_12[] __asm__("ccm_link_operand_delegate_rules");
extern SdsInstructionRule *operand_delegate_rules_2_2[] __asm__("ccm_link_operand_delegate_rules_2");
extern SdsInstructionRule *operand_delegate_rules_3_2[] __asm__("ccm_link_operand_delegate_rules_3");
extern SdsInstructionRule *operand_delegate_rules_4_2[] __asm__("ccm_link_operand_delegate_rules_4");
extern SdsInstructionRule *operand_delegate_rules_5_2[] __asm__("ccm_link_operand_delegate_rules_5");
extern SdsInstructionRule *operand_delegate_rules_6_2[] __asm__("ccm_link_operand_delegate_rules_6");
extern SdsInstructionRule *operand_delegate_rules_7_2[] __asm__("ccm_link_operand_delegate_rules_7");
extern SdsInstructionRule *operand_delegate_rules_8_2[] __asm__("ccm_link_operand_delegate_rules_8");
extern SdsInstructionRule *operand_delegate_rules_9_2[] __asm__("ccm_link_operand_delegate_rules_9");
extern SdsInstructionRule *operand_divide_rules_2[] __asm__("ccm_link_operand_divide_rules");
extern SdsInstructionRule *operand_indirection_or_delegate_rules_2[] __asm__("ccm_link_operand_indirection_or_delegate_rules");
extern SdsInstructionRule *operand_indirection_rules_2_2[] __asm__("ccm_link_operand_indirection_rules_2");
extern SdsInstructionRule *operand_indirection_rules_3_2[] __asm__("ccm_link_operand_indirection_rules_3");
extern SdsInstructionRule *operand_indirection_rules_4_2[] __asm__("ccm_link_operand_indirection_rules_4");
extern SdsInstructionRule *operand_indirection_rules_5_2[] __asm__("ccm_link_operand_indirection_rules_5");
extern SdsInstructionRule *operand_indirection_rules_6[] __asm__("ccm_link_operand_indirection_rules");
extern SdsInstructionRule *operand_multiply_rules_2[] __asm__("ccm_link_operand_multiply_rules");
extern SdsInstructionRule *operand_no_value_rules_2_2[] __asm__("ccm_link_operand_no_value_rules_2");
extern SdsInstructionRule *operand_no_value_rules_3_2[] __asm__("ccm_link_operand_no_value_rules_3");
extern SdsInstructionRule *operand_no_value_rules_4[] __asm__("ccm_link_operand_no_value_rules");
extern SdsInstructionRule *operand_register_rules_2[] __asm__("ccm_link_operand_register_rules");
extern SdsInstructionRule *operand_subtract_rules_2[] __asm__("ccm_link_operand_subtract_rules");
extern SdsInstructionRule *operand_symbol_or_constant_rules_2[] __asm__("ccm_link_operand_symbol_or_constant_rules");
extern SdsInstructionRule *operand_symbol_or_pc_relative_symbol_rules_2[] __asm__("ccm_link_operand_symbol_or_pc_relative_symbol_rules");
extern const char operand_template[] __asm__("ccm_link_a00");
extern const char ref_right_operand_size_template_3[] __asm__("ccm_link_right_operand_size_template_3");
extern const char ref_right_operand_size_template_4[] __asm__("ccm_link_right_operand_size_template_4");
extern const char ref_right_operand_size_template_5[] __asm__("ccm_link_right_operand_size_template_5");
extern const char ref_right_operand_size_template_6[] __asm__("ccm_link_right_operand_size_template_6");
extern const char ref_right_operand_size_template_7[] __asm__("ccm_link_right_operand_size_template_7");
extern const char operand_template_15[] __asm__("ccm_link_text_bftst_lol");
extern const char operand_template_16[] __asm__("ccm_link_text_extb_ll");
extern const char operand_template_17[] __asm__("ccm_link_text_move_bla7");
extern const char operand_template_18[] __asm__("ccm_link_text_move_lla7_0");
extern const char operand_template_19[] __asm__("ccm_link_storage_113");
extern const char operand_template_2[] __asm__("ccm_link_a0001");
extern const char operand_template_20[] __asm__("ccm_link_text_move_ll2_a7_move_l");
extern const char operand_template_21[] __asm__("ccm_link_left_operand_suffix_template");
extern const char operand_template_22[] __asm__("ccm_link_text_move_llx4_a7_move_0");
extern const char operand_template_23[] __asm__("ccm_link_text_sub_lma7_move_blx");
extern const char operand_template_24[] __asm__("ccm_link_text_sub_lma7_move_blx_0");
extern const char operand_template_25[] __asm__("ccm_link_text_sub_l4_a7_move_blx");
extern const char operand_template_26[] __asm__("ccm_link_text_sub_l4_a7_move_blx_0");
extern const char operand_template_27[] __asm__("ccm_link_text_sub_llm1_m1_a7_mov");
extern const char operand_template_28[] __asm__("ccm_link_text_sub_llm1_m1_a7_mov_0");
extern const char operand_template_29[] __asm__("ccm_link_text_sub_lma7_move_wlx");
extern const char operand_template_3[] __asm__("ccm_link_text_l1_l2");
extern const char operand_template_30[] __asm__("ccm_link_text_sub_lma7_move_wlx_0");
extern const char operand_template_31[] __asm__("ccm_link_text_move_llx4_a7_move_1");
extern const char operand_template_32[] __asm__("ccm_link_text_sub_lma7_move_wlx_1");
extern const char operand_template_33[] __asm__("ccm_link_text_move_llx8_a7_move");
extern const char operand_template_34[] __asm__("ccm_link_text_sub_llm1_m1_a7_mov_1");
extern const char operand_template_35[] __asm__("ccm_link_text_sub_llm1_m1_a7_mov_2");
extern const char operand_template_36[] __asm__("ccm_link_text_sub_lla7_move_la7");
extern const char operand_template_37[] __asm__("ccm_link_text_sub_lla7_move_la7_0");
extern const char operand_template_38[] __asm__("ccm_link_text_lol");
extern const char operand_template_39[] __asm__("ccm_link_text_lol_0");
extern const char ref_grouped_address_indirect_template[] __asm__("ccm_link_grouped_address_indirect_template");
extern const char ref_immediate_left_operand_alternate_template[] __asm__("ccm_link_immediate_left_operand_alternate_template");
extern const char operand_template_6[] __asm__("ccm_link_a0_8");
extern const char operand_template_7[] __asm__("ccm_link_a0_9");
extern const char ref_right_operand_size_template_1[] __asm__("ccm_link_right_operand_size_template_1");
extern const char ref_right_operand_size_template_2[] __asm__("ccm_link_right_operand_size_template_2");
extern const char r_l_template[] __asm__("ccm_link_text_r_l_2");
extern const char r_l_template_2[] __asm__("ccm_link_text_r_l_10");
extern const char r_l_template_3[] __asm__("ccm_link_text_r_l_14");
extern const char r_l_template_4[] __asm__("ccm_link_text_r_l_20");
extern SdsInstructionRule *register_operand_supplementary_table_2[] __asm__("ccm_link_register_operand_supplementary_table");
extern SdsInstructionRule rule_add_assign_supplementary_forms __asm__("ccm_link_add_assign_supplementary_forms");
extern SdsInstructionRule rule_add_assign_supplementary_forms_2 __asm__("ccm_link_add_assign_supplementary_forms_2");
extern SdsInstructionRule rule_add_supplementary_forms __asm__("ccm_link_add_supplementary_forms");
extern SdsInstructionRule rule_add_supplementary_forms_3 __asm__("ccm_link_add_supplementary_forms_3");
extern SdsInstructionRule rule_add_supplementary_forms_4 __asm__("ccm_link_add_supplementary_forms_4");
extern SdsInstructionRule rule_add_supplementary_forms_5 __asm__("ccm_link_add_supplementary_forms_5");
extern SdsInstructionRule rule_add_supplementary_forms_6 __asm__("ccm_link_add_supplementary_forms_6");
extern SdsInstructionRule rule_add_supplementary_forms_7 __asm__("ccm_link_add_supplementary_forms_7");
extern SdsInstructionRule rule_add_supplementary_forms_8 __asm__("ccm_link_add_supplementary_forms_8");
extern SdsInstructionRule rule_assign_or_convert_supplementary_forms_choice_3 __asm__("ccm_link_assign_or_convert_supplementary_forms_choice_3");
extern SdsInstructionRule rule_assign_supplementary_forms_4_choice_1 __asm__("ccm_link_assign_supplementary_forms_4");
extern SdsInstructionRule rule_assign_supplementary_forms_4_choice_2 __asm__("ccm_link_assign_supplementary_forms_4_choice_2");
extern SdsInstructionRule rule_assign_supplementary_forms_5_choice_1 __asm__("ccm_link_assign_supplementary_forms_5");
extern SdsInstructionRule rule_assign_supplementary_forms_5_choice_2 __asm__("ccm_link_assign_supplementary_forms_5_choice_2");
extern SdsInstructionRule rule_assign_supplementary_forms_6_choice_1 __asm__("ccm_link_assign_supplementary_forms_6");
extern SdsInstructionRule rule_assign_supplementary_forms_6_choice_2 __asm__("ccm_link_assign_supplementary_forms_6_choice_2");
extern SdsInstructionRule rule_assign_supplementary_forms_7_choice_1 __asm__("ccm_link_assign_supplementary_forms_7");
extern SdsInstructionRule rule_assign_supplementary_forms_7_choice_2 __asm__("ccm_link_assign_supplementary_forms_7_choice_2");
extern SdsInstructionRule rule_bit_field_test_forms_choice_1 __asm__("ccm_link_bit_field_test_forms");
extern SdsInstructionRule rule_bit_field_test_forms_choice_10 __asm__("ccm_link_bit_field_test_forms_choice_10");
extern SdsInstructionRule rule_bit_field_test_forms_choice_11 __asm__("ccm_link_bit_field_test_forms_choice_11");
extern SdsInstructionRule rule_bit_field_test_forms_choice_12 __asm__("ccm_link_bit_field_test_forms_choice_12");
extern SdsInstructionRule rule_bit_field_test_forms_choice_2 __asm__("ccm_link_bit_field_test_forms_choice_2");
extern SdsInstructionRule rule_bit_field_test_forms_choice_3 __asm__("ccm_link_bit_field_test_forms_choice_3");
extern SdsInstructionRule rule_bit_field_test_forms_choice_4 __asm__("ccm_link_bit_field_test_forms_choice_4");
extern SdsInstructionRule rule_bit_field_test_forms_choice_5 __asm__("ccm_link_bit_field_test_forms_choice_5");
extern SdsInstructionRule rule_bit_field_test_forms_choice_6 __asm__("ccm_link_bit_field_test_forms_choice_6");
extern SdsInstructionRule rule_bit_field_test_forms_choice_7 __asm__("ccm_link_bit_field_test_forms_choice_7");
extern SdsInstructionRule rule_bit_field_test_forms_choice_8 __asm__("ccm_link_bit_field_test_forms_choice_8");
extern SdsInstructionRule rule_bit_field_test_forms_choice_9 __asm__("ccm_link_bit_field_test_forms_choice_9");
extern SdsInstructionRule rule_byte_multiplication_result_forms_choice_1 __asm__("ccm_link_byte_multiplication_result_forms");
extern SdsInstructionRule rule_byte_multiplication_result_forms_choice_2 __asm__("ccm_link_byte_multiplication_result_forms_choice_2");
extern SdsInstructionRule rule_call_no_arguments_supplementary_forms __asm__("ccm_link_call_no_arguments_supplementary_forms");
extern SdsInstructionRule rule_call_with_result_address_forms __asm__("ccm_link_call_with_result_address_forms");
extern SdsInstructionRule rule_call_with_result_address_supplementary_forms __asm__("ccm_link_call_with_result_address_supplementary_forms");
extern SdsInstructionRule rule_call_without_arguments_forms __asm__("ccm_link_call_without_arguments_forms");
extern SdsInstructionRule rule_constant_supplementary_forms __asm__("ccm_link_constant_supplementary_forms");
extern SdsInstructionRule rule_constant_supplementary_forms_2 __asm__("ccm_link_constant_supplementary_forms_2");
extern SdsInstructionRule rule_constant_supplementary_forms_3 __asm__("ccm_link_constant_supplementary_forms_3");
extern SdsInstructionRule rule_constant_supplementary_forms_4 __asm__("ccm_link_constant_supplementary_forms_4");
extern SdsInstructionRule rule_constant_supplementary_forms_5 __asm__("ccm_link_constant_supplementary_forms_5");
extern SdsInstructionRule rule_constant_supplementary_forms_6_choice_2 __asm__("ccm_link_constant_supplementary_forms_6_choice_2");
extern SdsInstructionRule rule_constant_supplementary_forms_7_choice_1 __asm__("ccm_link_constant_supplementary_forms_7");
extern SdsInstructionRule rule_convert_supplementary_forms __asm__("ccm_link_convert_supplementary_forms");
extern SdsInstructionRule rule_convert_supplementary_forms_2 __asm__("ccm_link_convert_supplementary_forms_2");
extern SdsInstructionRule rule_convert_supplementary_forms_3 __asm__("ccm_link_convert_supplementary_forms_3");
extern SdsInstructionRule rule_convert_supplementary_forms_5 __asm__("ccm_link_convert_supplementary_forms_5");
extern SdsInstructionRule rule_convert_supplementary_forms_6 __asm__("ccm_link_convert_supplementary_forms_6");
extern SdsInstructionRule rule_delegate_or_constant_supplementary_forms_choice_2 __asm__("ccm_link_delegate_or_constant_supplementary_forms_choice_2");
extern SdsInstructionRule rule_delegate_or_constant_supplementary_forms_choice_3 __asm__("ccm_link_delegate_or_constant_supplementary_forms_choice_3");
extern SdsInstructionRule rule_delegate_supplementary_forms __asm__("ccm_link_delegate_supplementary_forms");
extern SdsInstructionRule rule_delegate_supplementary_forms_10_choice_1 __asm__("ccm_link_delegate_supplementary_forms_10");
extern SdsInstructionRule rule_delegate_supplementary_forms_10_choice_2 __asm__("ccm_link_delegate_supplementary_forms_10_choice_2");
extern SdsInstructionRule rule_delegate_supplementary_forms_2 __asm__("ccm_link_delegate_supplementary_forms_2");
extern SdsInstructionRule rule_delegate_supplementary_forms_3 __asm__("ccm_link_delegate_supplementary_forms_3");
extern SdsInstructionRule rule_delegate_supplementary_forms_6 __asm__("ccm_link_delegate_supplementary_forms_6");
extern SdsInstructionRule rule_delegate_supplementary_forms_7_choice_7 __asm__("ccm_link_delegate_supplementary_forms_7_choice_7");
extern SdsInstructionRule rule_delegate_supplementary_forms_8 __asm__("ccm_link_delegate_supplementary_forms_8");
extern SdsInstructionRule rule_delegate_supplementary_forms_9 __asm__("ccm_link_delegate_supplementary_forms_9");
extern SdsInstructionRule rule_delegate_word_or_long_integers_and_pointers_forms_2_choice_5 __asm__("ccm_link_delegate_word_or_long_integers_and_pointers_forms_2_choice_5");
extern SdsInstructionRule rule_delegate_word_or_long_integers_and_pointers_forms_2_choice_6 __asm__("ccm_link_delegate_word_or_long_integers_and_pointers_forms_2_choice_6");
extern SdsInstructionRule rule_delegate_word_or_long_integers_and_pointers_forms_2_choice_7 __asm__("ccm_link_delegate_word_or_long_integers_and_pointers_forms_2_choice_7");
extern SdsInstructionRule rule_delegate_word_or_long_integers_and_pointers_forms_2_choice_8 __asm__("ccm_link_delegate_word_or_long_integers_and_pointers_forms_2_choice_8");
extern SdsInstructionRule rule_displacement_plus_base_with_suppressed_index_forms __asm__("ccm_link_displacement_plus_base_with_suppressed_index_forms");
extern SdsInstructionRule rule_displacement_plus_suppressed_base_index_forms __asm__("ccm_link_displacement_plus_suppressed_base_index_forms");
extern SdsInstructionRule rule_indirection_supplementary_forms_2_choice_3 __asm__("ccm_link_indirection_supplementary_forms_2_choice_3");
extern SdsInstructionRule rule_indirection_supplementary_forms_choice_3 __asm__("ccm_link_indirection_supplementary_forms_choice_3");
extern SdsInstructionRule rule_register_supplementary_forms_choice_17 __asm__("ccm_link_alternate_result_register_rule");
extern SdsInstructionRule rule_register_supplementary_forms_choice_18 __asm__("ccm_link_register_supplementary_forms_choice_18");
extern SdsInstructionRule rule_register_supplementary_forms_choice_19 __asm__("ccm_link_register_supplementary_forms_choice_19");
extern SdsInstructionRule rule_register_supplementary_forms_choice_20 __asm__("ccm_link_register_supplementary_forms_choice_20");
extern SdsInstructionRule rule_register_supplementary_forms_choice_21 __asm__("ccm_link_register_supplementary_forms_choice_21");
extern SdsInstructionRule rule_register_supplementary_forms_choice_22 __asm__("ccm_link_register_supplementary_forms_choice_22");
extern SdsInstructionRule rule_register_supplementary_forms_choice_23 __asm__("ccm_link_register_supplementary_forms_choice_23");
extern SdsInstructionRule rule_register_supplementary_forms_choice_24 __asm__("ccm_link_register_supplementary_forms_choice_24");
extern SdsInstructionRule rule_shift_left_assign_forms_choice_1 __asm__("ccm_link_shift_left_assign_forms");
extern SdsInstructionRule rule_shift_left_assign_forms_choice_10 __asm__("ccm_link_shift_left_assign_forms_choice_10");
extern SdsInstructionRule rule_shift_left_assign_forms_choice_2 __asm__("ccm_link_shift_left_assign_forms_choice_2");
extern SdsInstructionRule rule_shift_left_assign_forms_choice_3 __asm__("ccm_link_shift_left_assign_forms_choice_3");
extern SdsInstructionRule rule_shift_left_assign_forms_choice_4 __asm__("ccm_link_shift_left_assign_forms_choice_4");
extern SdsInstructionRule rule_shift_left_assign_forms_choice_5 __asm__("ccm_link_shift_left_assign_forms_choice_5");
extern SdsInstructionRule rule_shift_left_assign_forms_choice_6 __asm__("ccm_link_shift_left_assign_forms_choice_6");
extern SdsInstructionRule rule_shift_left_assign_forms_choice_7 __asm__("ccm_link_shift_left_assign_forms_choice_7");
extern SdsInstructionRule rule_shift_left_assign_forms_choice_8 __asm__("ccm_link_shift_left_assign_forms_choice_8");
extern SdsInstructionRule rule_shift_left_assign_forms_choice_9 __asm__("ccm_link_shift_left_assign_forms_choice_9");
extern SdsInstructionRule rule_shift_left_supplementary_forms __asm__("ccm_link_shift_left_supplementary_forms");
extern SdsInstructionRule rule_shift_left_supplementary_forms_2 __asm__("ccm_link_shift_left_supplementary_forms_2");
extern SdsInstructionRule rule_shift_left_supplementary_forms_3 __asm__("ccm_link_shift_left_supplementary_forms_3");
extern SdsInstructionRule rule_shift_left_supplementary_forms_4 __asm__("ccm_link_shift_left_supplementary_forms_4");
extern SdsInstructionRule rule_shift_left_supplementary_forms_5 __asm__("ccm_link_shift_left_supplementary_forms_5");
extern SdsInstructionRule rule_shift_left_supplementary_forms_6 __asm__("ccm_link_shift_left_supplementary_forms_6");
extern SdsInstructionRule rule_shift_right_assign_forms_choice_1 __asm__("ccm_link_shift_right_assign_forms");
extern SdsInstructionRule rule_shift_right_assign_forms_choice_10 __asm__("ccm_link_shift_right_assign_forms_choice_10");
extern SdsInstructionRule rule_shift_right_assign_forms_choice_11 __asm__("ccm_link_shift_right_assign_forms_choice_11");
extern SdsInstructionRule rule_shift_right_assign_forms_choice_12 __asm__("ccm_link_shift_right_assign_forms_choice_12");
extern SdsInstructionRule rule_shift_right_assign_forms_choice_13 __asm__("ccm_link_shift_right_assign_forms_choice_13");
extern SdsInstructionRule rule_shift_right_assign_forms_choice_2 __asm__("ccm_link_shift_right_assign_forms_choice_2");
extern SdsInstructionRule rule_shift_right_assign_forms_choice_3 __asm__("ccm_link_shift_right_assign_forms_choice_3");
extern SdsInstructionRule rule_shift_right_assign_forms_choice_4 __asm__("ccm_link_shift_right_assign_forms_choice_4");
extern SdsInstructionRule rule_shift_right_assign_forms_choice_5 __asm__("ccm_link_shift_right_assign_forms_choice_5");
extern SdsInstructionRule rule_shift_right_assign_forms_choice_6 __asm__("ccm_link_shift_right_assign_forms_choice_6");
extern SdsInstructionRule rule_shift_right_assign_forms_choice_7 __asm__("ccm_link_shift_right_assign_forms_choice_7");
extern SdsInstructionRule rule_shift_right_assign_forms_choice_8 __asm__("ccm_link_shift_right_assign_forms_choice_8");
extern SdsInstructionRule rule_shift_right_assign_forms_choice_9 __asm__("ccm_link_shift_right_assign_forms_choice_9");
extern SdsInstructionRule rule_shift_right_assign_supplementary_forms __asm__("ccm_link_shift_right_assign_supplementary_forms");
extern SdsInstructionRule rule_word_multiplication_result_forms_choice_1 __asm__("ccm_link_word_multiplication_result_forms");
extern SdsInstructionRule rule_word_multiplication_result_forms_choice_2 __asm__("ccm_link_word_multiplication_result_forms_choice_2");
extern SdsInstructionRule *shift_left_operand_supplementary_table_2[] __asm__("ccm_link_shift_left_operand_supplementary_table");
extern const char x_l_y_template[] __asm__("ccm_link_text_x_l_y");
extern const char x_n_addd_y_j3_template[] __asm__("ccm_link_text_x_n_addd_y_j3");
extern const char x_n_adds_y_j3_template[] __asm__("ccm_link_text_x_n_adds_y_j3");
extern const char x_n_divd_y_j3_template[] __asm__("ccm_link_text_x_n_divd_y_j3");
extern const char x_n_divs_y_j3_template[] __asm__("ccm_link_text_x_n_divs_y_j3");
extern const char x_n_dtos_y_j2_template[] __asm__("ccm_link_text_x_n_dtos_y_j2");
extern const char x_n_dtoul_y_j1_template[] __asm__("ccm_link_text_x_n_dtoul_y_j1");
extern const char x_n_muld_y_j3_template[] __asm__("ccm_link_text_x_n_muld_y_j3");
extern const char x_n_muls_y_j3_template[] __asm__("ccm_link_text_x_n_muls_y_j3");
extern const char x_n_stod_y_j2_template[] __asm__("ccm_link_text_x_n_stod_y_j2");
extern const char x_n_subd_y_j3_template[] __asm__("ccm_link_text_x_n_subd_y_j3");
extern const char x_n_subs_y_j3_template[] __asm__("ccm_link_text_x_n_subs_y_j3");
extern const char x_z_n_sltod_y_j1_template[] __asm__("ccm_link_text_x_z_n_sltod_y_j1");
extern const char x_z_n_sltos_y_j1_template[] __asm__("ccm_link_text_x_z_n_sltos_y_j1");
extern const char x_z_n_ultod_y_j1_template[] __asm__("ccm_link_text_x_z_n_ultod_y_j1");
extern const char x_z_n_ultos_y_j1_template[] __asm__("ccm_link_text_x_z_n_ultos_y_j1");

extern const char operand_template_10[] __asm__("ccm_link_text_fs_clneg_bl");
extern const char operand_template_11[] __asm__("ccm_link_text_fs_clneg_blext_wl");
extern const char operand_template_12[] __asm__("ccm_link_text_fs_clneg_blext_wl_0");
extern const char operand_template_13[] __asm__("ccm_link_text_fb_cgmoveq_l0_lbr");
extern const char operand_template_14[] __asm__("ccm_link_text_fs_clneg_blextb_l");
extern const char operand_template_4[] __asm__("ccm_link_text_sclneg_bl");
extern const char operand_template_5[] __asm__("ccm_link_text_sclneg_blext_wl");
extern const char operand_template_8[] __asm__("ccm_link_text_sclneg_blext_wle");
extern const char operand_template_9[] __asm__("ccm_link_text_sclneg_blextb_ll");
extern SdsInstructionRule rule_integer_byte_condition_value_form __asm__("ccm_link_integer_byte_condition_value_form");
extern SdsInstructionRule rule_integer_word_condition_value_form __asm__("ccm_link_integer_word_condition_value_form");
extern SdsInstructionRule rule_integer_long_condition_value_form __asm__("ccm_link_integer_long_condition_value_form");
extern SdsInstructionRule rule_floating_byte_condition_value_form __asm__("ccm_link_floating_byte_condition_value_form");
extern SdsInstructionRule rule_floating_word_condition_value_form __asm__("ccm_link_floating_word_condition_value_form");
extern SdsInstructionRule rule_floating_long_condition_value_form __asm__("ccm_link_floating_long_condition_value_form");

extern SdsInstructionRule *constant_operand_supplementary_table_11_2[] __asm__("ccm_link_constant_operand_supplementary_table_11");
extern SdsInstructionRule *delegate_operand_supplementary_table_10_2[] __asm__("ccm_link_delegate_operand_supplementary_table_10");
extern SdsInstructionRule *delegate_operand_supplementary_table_9_2[] __asm__("ccm_link_delegate_operand_supplementary_table_9");
extern const char fmove_d_r_l_template[] __asm__("ccm_link_text_fmove_d_r_l");
extern const char fmove_s_r_l_template[] __asm__("ccm_link_text_fmove_s_r_l");
extern const char fmove_s_r_l_template_2[] __asm__("ccm_link_text_fmove_s_r_l_2");
extern const char fmove_x_r_l_template[] __asm__("ccm_link_text_fmove_x_r_l");
extern const char fmovecr_x_0x0f_l_template[] __asm__("ccm_link_text_fmovecr_x_0x0f_l");
extern const char fmovecr_x_0x32_l_template[] __asm__("ccm_link_text_fmovecr_x_0x32_l");
extern SdsInstructionRule *indirection_operand_supplementary_table_3_2[] __asm__("ccm_link_indirection_operand_supplementary_table_3");
extern SdsInstructionRule *indirection_operand_supplementary_table_4_2[] __asm__("ccm_link_indirection_operand_supplementary_table_4");
extern const char move_l_d0_a7_move_l_l_1_d0_f_template[] __asm__("ccm_link_text_move_l_d0_a7_move_l_l_1_d0_f");
extern const char move_l_d0_a7_move_l_l_1_d0_f_template_2[] __asm__("ccm_link_text_move_l_d0_a7_move_l_l_1_d0_f_2");
extern const char operand_template_40[] __asm__("ccm_link_text_fmove_sla7");
extern const char operand_template_41[] __asm__("ccm_link_text_fmove_dla7");
extern SdsInstructionRule rule_constant_supplementary_forms_8 __asm__("ccm_link_constant_supplementary_forms_8");
extern SdsInstructionRule rule_delegate_supplementary_forms_17_choice_1 __asm__("ccm_link_delegate_supplementary_forms_17");
extern SdsInstructionRule rule_delegate_supplementary_forms_17_choice_2 __asm__("ccm_link_delegate_supplementary_forms_17_choice_2");

/* Typed names for targets used by the initializers. */
extern const char ref_target_name_68000[] __asm__("ccm_link_target_name_68000");
extern const char ref_target_name_cpu00[] __asm__("ccm_link_target_name_cpu00");
extern const char ref_target_name_68010[] __asm__("ccm_link_target_name_68010");
extern const char ref_target_name_68020[] __asm__("ccm_link_target_name_68020");
extern const char ref_target_name_68030[] __asm__("ccm_link_target_name_68030");
extern const char ref_target_name_68040[] __asm__("ccm_link_target_name_68040");
extern const char ref_target_name_68060[] __asm__("ccm_link_target_name_68060");
extern const char ref_target_name_mcf5102[] __asm__("ccm_link_target_name_mcf5102");
extern const char ref_target_name_cpu32[] __asm__("ccm_link_target_name_cpu32");
extern const char ref_target_name_cpu32p[] __asm__("ccm_link_target_name_cpu32p");
extern const char ref_target_name_68ec030[] __asm__("ccm_link_target_name_68ec030");
extern const char ref_target_name_68ec040[] __asm__("ccm_link_target_name_68ec040");
extern const char ref_target_name_68lc040[] __asm__("ccm_link_target_name_68lc040");
extern const char ref_target_name_68ec060[] __asm__("ccm_link_target_name_68ec060");
extern const char ref_target_name_68lc060[] __asm__("ccm_link_target_name_68lc060");
extern const char ref_target_name_68hc000[] __asm__("ccm_link_target_name_68hc000");
extern const char ref_target_name_68ec000[] __asm__("ccm_link_target_name_68ec000");
extern const char ref_target_name_68008[] __asm__("ccm_link_target_name_68008");
extern const char ref_target_name_68302[] __asm__("ccm_link_target_name_68302");
extern const char ref_target_name_68306[] __asm__("ccm_link_target_name_68306");
extern const char ref_target_name_68307[] __asm__("ccm_link_target_name_68307");
extern const char ref_target_name_68322[] __asm__("ccm_link_target_name_68322");
extern const char ref_target_name_68328[] __asm__("ccm_link_target_name_68328");
extern const char ref_target_name_68356[] __asm__("ccm_link_target_name_68356");
extern const char ref_target_name_scc68070[] __asm__("ccm_link_target_name_scc68070");
extern const char ref_target_name_tmp68301[] __asm__("ccm_link_target_name_tmp68301");
extern const char ref_target_name_tmp68303[] __asm__("ccm_link_target_name_tmp68303");
extern const char ref_target_name_tmp68305[] __asm__("ccm_link_target_name_tmp68305");
extern const char ref_target_name_68012[] __asm__("ccm_link_target_name_68012");
extern const char ref_target_name_68330[] __asm__("ccm_link_target_name_68330");
extern const char ref_target_name_68331[] __asm__("ccm_link_target_name_68331");
extern const char ref_target_name_68332[] __asm__("ccm_link_target_name_68332");
extern const char ref_target_name_68333[] __asm__("ccm_link_target_name_68333");
extern const char ref_target_name_68f333[] __asm__("ccm_link_target_name_68f333");
extern const char ref_target_name_68334[] __asm__("ccm_link_target_name_68334");
extern const char ref_target_name_68340[] __asm__("ccm_link_target_name_68340");
extern const char ref_target_name_68341[] __asm__("ccm_link_target_name_68341");
extern const char ref_target_name_68349[] __asm__("ccm_link_target_name_68349");
extern const char ref_target_name_68360[] __asm__("ccm_link_target_name_68360");
extern const char ref_target_name_quicc[] __asm__("ccm_link_target_name_quicc");
extern const char ref_target_name_cpu32x[] __asm__("ccm_link_target_name_cpu32x");
extern const char ref_target_name_68ec020[] __asm__("ccm_link_target_name_68ec020");
extern const char ref_target_name_68851[] __asm__("ccm_link_target_name_68851");
extern const char ref_target_name_68881[] __asm__("ccm_link_target_name_68881");
extern const char ref_target_name_68882[] __asm__("ccm_link_target_name_68882");
extern const unsigned short ref_m68000_profile_selectors[] __asm__("ccm_link_m68000_profile_selectors");
extern const unsigned short ref_scc68070_profile_selectors[] __asm__("ccm_link_scc68070_profile_selectors");
extern const unsigned short ref_m68010_profile_selectors[] __asm__("ccm_link_m68010_profile_selectors");
extern const unsigned short ref_m68020_profile_selectors[] __asm__("ccm_link_m68020_profile_selectors");
extern const unsigned short ref_m68030_profile_selectors[] __asm__("ccm_link_m68030_profile_selectors");
extern const unsigned short ref_m68040_profile_selectors[] __asm__("ccm_link_m68040_profile_selectors");
extern const unsigned short ref_m68060_profile_selectors[] __asm__("ccm_link_m68060_profile_selectors");
extern const unsigned short ref_cpu32_profile_selectors[] __asm__("ccm_link_cpu32_profile_selectors");
extern const unsigned short ref_m68330_profile_selectors[] __asm__("ccm_link_m68330_profile_selectors");
extern const unsigned short ref_cpu32p_profile_selectors[] __asm__("ccm_link_cpu32p_profile_selectors");
extern const unsigned short ref_m68349_profile_selectors[] __asm__("ccm_link_m68349_profile_selectors");
extern const unsigned short ref_m68360_profile_selectors[] __asm__("ccm_link_m68360_profile_selectors");
extern const unsigned short ref_m68ec030_profile_selectors[] __asm__("ccm_link_m68ec030_profile_selectors");
extern const unsigned short ref_m68ec040_profile_selectors[] __asm__("ccm_link_m68ec040_profile_selectors");
extern const unsigned short ref_m68lc040_profile_selectors[] __asm__("ccm_link_m68lc040_profile_selectors");
extern const unsigned short ref_m68ec060_profile_selectors[] __asm__("ccm_link_m68ec060_profile_selectors");
extern const unsigned short ref_m68lc060_profile_selectors[] __asm__("ccm_link_m68lc060_profile_selectors");
extern const unsigned short ref_coldfire_base_profile_selectors[] __asm__("ccm_link_coldfire_base_profile_selectors");
extern const unsigned short ref_coldfire_profile_02_selectors[] __asm__("ccm_link_coldfire_profile_02_selectors");
extern const unsigned short ref_coldfire_profile_11_selectors[] __asm__("ccm_link_coldfire_profile_11_selectors");
extern const unsigned short ref_coldfire_profile_12_selectors[] __asm__("ccm_link_coldfire_profile_12_selectors");
extern const unsigned short ref_coldfire_profile_20_selectors[] __asm__("ccm_link_coldfire_profile_20_selectors");
extern const unsigned short ref_mmu_option_selectors[] __asm__("ccm_link_mmu_option_selectors");
extern const unsigned short ref_fpu_option_selectors[] __asm__("ccm_link_fpu_option_selectors");
extern const char ref_text_linearu[] __asm__("ccm_link_text_linearu");
extern __typeof__(*(((SdsSwitchStrategy *)0)->cost.linearu)) callback_jump_table_cost_cost_linearu __asm__("jump_table_cost");
extern __typeof__(*(((SdsSwitchStrategy *)0)->emit.linearu)) callback_switch_linear_emit_linearu __asm__("switch_linear");
extern const char ref_text_direct[] __asm__("ccm_link_text_direct");
extern __typeof__(*(((SdsSwitchStrategy *)0)->cost.direct)) callback_range_table_cost_cost_direct __asm__("range_table_cost");
extern __typeof__(*(((SdsSwitchStrategy *)0)->emit.direct)) callback_switch_direct_emit_direct __asm__("switch_direct");
extern const char ref_text_linears[] __asm__("ccm_link_text_linears");
extern __typeof__(*(((SdsSwitchStrategy *)0)->cost.linears)) callback_run_table_cost_cost_linears __asm__("run_table_cost");
extern __typeof__(*(((SdsSwitchStrategy *)0)->emit.with_result)) callback_switch_linears_emit_with_result __asm__("switch_linears");
extern const char ref_text_binary[] __asm__("ccm_link_text_binary");
extern __typeof__(*(((SdsSwitchStrategy *)0)->cost.binary)) callback_packed_table_cost_cost_binary __asm__("packed_table_cost");
extern __typeof__(*(((SdsSwitchStrategy *)0)->emit.with_result)) callback_switch_binary_emit_with_result __asm__("switch_binary");
extern const char ref_text_sdirect[] __asm__("ccm_link_text_sdirect");
extern __typeof__(*(((SdsSwitchStrategy *)0)->cost.search_direct)) callback_offset_table_cost_cost_search_direct __asm__("offset_table_cost");
extern __typeof__(*(((SdsSwitchStrategy *)0)->emit.search_direct)) callback_switch_sdirect_emit_search_direct __asm__("switch_sdirect");
extern const char ref_text_d0[] __asm__("ccm_link_text_d0");
extern const char ref_text_d1[] __asm__("ccm_link_text_d1");
extern const char ref_text_d2[] __asm__("ccm_link_text_d2");
extern const char ref_text_d3[] __asm__("ccm_link_text_d3");
extern const char ref_text_d4[] __asm__("ccm_link_text_d4");
extern const char ref_text_d5[] __asm__("ccm_link_text_d5");
extern const char ref_text_d6[] __asm__("ccm_link_text_d6");
extern const char ref_text_d7[] __asm__("ccm_link_text_d7");
extern const char ref_text_a0[] __asm__("ccm_link_text_a0");
extern const char ref_text_a1[] __asm__("ccm_link_text_a1");
extern const char ref_text_a2[] __asm__("ccm_link_text_a2");
extern const char ref_text_a3[] __asm__("ccm_link_text_a3");
extern const char ref_text_a4[] __asm__("ccm_link_text_a4");
extern const char ref_text_a5[] __asm__("ccm_link_text_a5");
extern const char ref_text_a6_4[] __asm__("ccm_link_text_a6_4");
extern const char ref_text_a7_6[] __asm__("ccm_link_text_a7_6");
extern const char ref_text_fp0[] __asm__("ccm_link_text_fp0");
extern const char ref_text_fp1[] __asm__("ccm_link_text_fp1");
extern const char ref_text_fp2[] __asm__("ccm_link_text_fp2");
extern const char ref_text_fp3[] __asm__("ccm_link_text_fp3");
extern const char ref_text_fp4[] __asm__("ccm_link_text_fp4");
extern const char ref_text_fp5[] __asm__("ccm_link_text_fp5");
extern const char ref_text_fp6[] __asm__("ccm_link_text_fp6");
extern const char ref_text_fp7[] __asm__("ccm_link_text_fp7");
extern const char ref_text_disk[] __asm__("ccm_link_text_disk");
extern const unsigned char ref_pool_disk_option[] __asm__("ccm_link_pool_disk_option");
extern const char ref_text_max_memory[] __asm__("ccm_link_text_max_memory");
extern const unsigned char ref_requested_virtual_memory_limit[] __asm__("ccm_link_requested_virtual_memory_limit");
extern const char ref_text_scale_minimum[] __asm__("ccm_link_text_scale_minimum");
extern const unsigned char ref_minimum_pool_scale[] __asm__("ccm_link_minimum_pool_scale");
extern const unsigned char ref_data_memory_options[] __asm__("ccm_link_memory_options");
extern const char ref_string_51[] __asm__("ccm_link_storage_38");
extern const char ref_text_eq[] __asm__("ccm_link_text_eq");
extern const char ref_text_ne[] __asm__("ccm_link_text_ne");
extern const char ref_text_lt[] __asm__("ccm_link_text_lt");
extern const char ref_text_ge[] __asm__("ccm_link_text_ge");
extern const char ref_text_gt[] __asm__("ccm_link_text_gt");
extern const char ref_text_le[] __asm__("ccm_link_text_le");
extern const char ref_text_lo[] __asm__("ccm_link_text_lo");
extern const char ref_text_hs[] __asm__("ccm_link_text_hs");
extern const char ref_text_hi[] __asm__("ccm_link_text_hi");
extern const char ref_text_ls[] __asm__("ccm_link_text_ls");
extern const char ref_text_t_0[] __asm__("ccm_link_text_t_0");
extern const char ref_float_condition_false_suffix[] __asm__("ccm_link_float_condition_false_suffix");
extern const char ref_text_eq_0[] __asm__("ccm_link_text_eq_0");
extern const char ref_text_ne_0[] __asm__("ccm_link_text_ne_0");
extern const char ref_text_gt_0[] __asm__("ccm_link_text_gt_0");
extern const char ref_text_ngt[] __asm__("ccm_link_text_ngt");
extern const char ref_text_ge_0[] __asm__("ccm_link_text_ge_0");
extern const char ref_text_nge[] __asm__("ccm_link_text_nge");
extern const char ref_text_lt_0[] __asm__("ccm_link_text_lt_0");
extern const char ref_text_nlt[] __asm__("ccm_link_text_nlt");
extern const char ref_text_le_0[] __asm__("ccm_link_text_le_0");
extern const char ref_text_nle[] __asm__("ccm_link_text_nle");
extern const char ref_string_3[] __asm__("ccm_link_record_bytes_86");
extern const char ref_string_5[] __asm__("ccm_link_storage_25");
extern const char ref_string_7[] __asm__("ccm_link_storage_27");
extern const char ref_string_9[] __asm__("ccm_link_storage_29");
extern const char ref_string_11[] __asm__("ccm_link_storage_31");
extern const char ref_string_13[] __asm__("ccm_link_storage_33");
extern const char ref_string_15[] __asm__("ccm_link_storage_35");
extern const char ref_string_17[] __asm__("ccm_link_storage_37");
extern const char ref_string_19[] __asm__("ccm_link_storage_39");
extern const char ref_string_21[] __asm__("ccm_link_storage_41");
extern const char ref_string_23[] __asm__("ccm_link_storage_43");
extern const char ref_string_25[] __asm__("ccm_link_storage_45");
extern const char ref_string_27[] __asm__("ccm_link_storage_47");
extern const char ref_string_29[] __asm__("ccm_link_storage_49");
extern const char ref_string_31[] __asm__("ccm_link_storage_51");
extern const char ref_string_33[] __asm__("ccm_link_storage_53");
extern const char ref_string_35[] __asm__("ccm_link_storage_55");
extern const char ref_string_37[] __asm__("ccm_link_storage_57");
extern const char ref_string_39[] __asm__("ccm_link_storage_59");
extern const char ref_string_41[] __asm__("ccm_link_storage_61");
extern const char ref_string_43[] __asm__("ccm_link_storage_63");
extern const char ref_string_45[] __asm__("ccm_link_storage_65");
extern const char ref_string_47[] __asm__("ccm_link_storage_67");
extern const char ref_string_49[] __asm__("ccm_link_storage_69");
extern const char ref_string[] __asm__("ccm_link_storage_12");
extern const char ref_text_void_0[] __asm__("ccm_link_text_void_0");
extern const char ref_text_char_0[] __asm__("ccm_link_text_char_0");
extern const char ref_text_data_short[] __asm__("ccm_link_text_data_short");
extern const char ref_text_int_0[] __asm__("ccm_link_text_int_0");
extern const char ref_text_long_0[] __asm__("ccm_link_text_long_0");
extern const char ref_text_data_float[] __asm__("ccm_link_text_data_float");
extern const char ref_text_data_double[] __asm__("ccm_link_text_data_double");
extern const char ref_text_long_double[] __asm__("ccm_link_text_long_double");
extern const char ref_text_code[] __asm__("ccm_link_text_code");
extern const char ref_text_string[] __asm__("ccm_link_text_string");
extern const char ref_text_data_0[] __asm__("ccm_link_text_data_0");
extern const char ref_text_ram[] __asm__("ccm_link_text_ram");
extern const char ref_text_data_const[] __asm__("ccm_link_text_data_const_4");
extern const char ref_text_init_1[] __asm__("ccm_link_text_init_1");
extern const char ref_text_exit_0[] __asm__("ccm_link_text_exit_0");
extern const char ref_text_tags[] __asm__("ccm_link_text_tags");
extern const char ref_unspecified_kind_description[] __asm__("ccm_link_unspecified_kind_description");
extern const char ref_void_kind_description[] __asm__("ccm_link_void_kind_description");
extern const char ref_char_kind_description[] __asm__("ccm_link_char_kind_description");
extern const char ref_short_kind_description[] __asm__("ccm_link_short_kind_description");
extern const char ref_int_kind_description[] __asm__("ccm_link_int_kind_description");
extern const char ref_long_kind_description[] __asm__("ccm_link_long_kind_description");
extern const char ref_float_kind_description[] __asm__("ccm_link_float_kind_description");
extern const char ref_double_kind_description[] __asm__("ccm_link_double_kind_description");
extern const char ref_long_double_kind_description[] __asm__("ccm_link_long_double_kind_description");
extern const char ref_enum_kind_description[] __asm__("ccm_link_enum_kind_description");
extern const char ref_struct_kind_description[] __asm__("ccm_link_struct_kind_description");
extern const char ref_bit_field_kind_description[] __asm__("ccm_link_bit_field_kind_description");
extern const char ref_union_kind_description[] __asm__("ccm_link_union_kind_description");
extern const char ref_alternate_char_kind_description[] __asm__("ccm_link_alternate_char_kind_description");
extern const char ref_long_long_kind_description[] __asm__("ccm_link_long_long_kind_description");
extern const char ref_wide_char_kind_description[] __asm__("ccm_link_wide_char_kind_description");
extern const char ref_text_no_error[] __asm__("ccm_link_text_no_error");
extern const char ref_text_operation_not_permitted[] __asm__("ccm_link_text_operation_not_permitted");
extern const char ref_text_no_such_file_or_directory[] __asm__("ccm_link_text_no_such_file_or_directory");
extern const char ref_text_no_such_process[] __asm__("ccm_link_text_no_such_process");
extern const char ref_text_interrupted_function_call[] __asm__("ccm_link_text_interrupted_function_call");
extern const char ref_text_input_output_error[] __asm__("ccm_link_text_input_output_error");
extern const char ref_text_no_such_device_or_address[] __asm__("ccm_link_text_no_such_device_or_address");
extern const char ref_text_arg_list_too_long[] __asm__("ccm_link_text_arg_list_too_long");
extern const char ref_text_exec_format_error[] __asm__("ccm_link_text_exec_format_error");
extern const char ref_text_bad_file_descriptor[] __asm__("ccm_link_text_bad_file_descriptor");
extern const char ref_text_no_child_processes[] __asm__("ccm_link_text_no_child_processes");
extern const char ref_text_resource_temporarily_unavailable[] __asm__("ccm_link_text_resource_temporarily_unavailable");
extern const char ref_text_not_enough_space[] __asm__("ccm_link_text_not_enough_space");
extern const char ref_text_permission_denied[] __asm__("ccm_link_text_permission_denied");
extern const char ref_text_bad_address[] __asm__("ccm_link_text_bad_address");
extern const char ref_text_unknown_error[] __asm__("ccm_link_text_unknown_error");
extern const char ref_text_resource_device[] __asm__("ccm_link_text_resource_device");
extern const char ref_text_file_exists[] __asm__("ccm_link_text_file_exists");
extern const char ref_text_improper_link[] __asm__("ccm_link_text_improper_link");
extern const char ref_text_no_such_device[] __asm__("ccm_link_text_no_such_device");
extern const char ref_text_not_a_directory[] __asm__("ccm_link_text_not_a_directory");
extern const char ref_text_is_a_directory[] __asm__("ccm_link_text_is_a_directory");
extern const char ref_text_invalid_argument[] __asm__("ccm_link_text_invalid_argument");
extern const char ref_text_too_many_open_files_in_system[] __asm__("ccm_link_text_too_many_open_files_in_system");
extern const char ref_text_too_many_open_files[] __asm__("ccm_link_text_too_many_open_files");
extern const char ref_text_inappropriate_i_o_control_operat[] __asm__("ccm_link_text_inappropriate_i_o_control_operat");
extern const char ref_text_file_too_large[] __asm__("ccm_link_text_file_too_large");
extern const char ref_text_no_space_left_on_device[] __asm__("ccm_link_text_no_space_left_on_device");
extern const char ref_text_invalid_seek[] __asm__("ccm_link_text_invalid_seek");
extern const char ref_text_read_only_file_system[] __asm__("ccm_link_text_read_only_file_system");
extern const char ref_text_too_many_links[] __asm__("ccm_link_text_too_many_links");
extern const char ref_text_broken_pipe[] __asm__("ccm_link_text_broken_pipe");
extern const char ref_text_domain_error[] __asm__("ccm_link_text_domain_error");
extern const char ref_text_result_too_large[] __asm__("ccm_link_text_result_too_large");
extern const char ref_text_resource_deadlock_avoided[] __asm__("ccm_link_text_resource_deadlock_avoided");
extern const char ref_text_filename_too_long[] __asm__("ccm_link_text_filename_too_long");
extern const char ref_text_no_locks_available[] __asm__("ccm_link_text_no_locks_available");
extern const char ref_text_function_not_implemented[] __asm__("ccm_link_text_function_not_implemented");
extern const char ref_text_directory_not_empty[] __asm__("ccm_link_text_directory_not_empty");
extern const char ref_text_illegal_byte_sequence[] __asm__("ccm_link_text_illegal_byte_sequence");
extern const unsigned char ref_data_slot[] __asm__("ccm_link_init_stdio_3");
extern const unsigned char ref_crt_init_clock[] __asm__("ccm_link_init_clock");
extern const unsigned char ref_data_slot_3[] __asm__("ccm_link_end_stdio_3");
extern const unsigned char ref_data_slot_15[] __asm__("ccm_link_terminate_console_3");
extern const char ref_pragma_spelling_srcpath[] __asm__("ccm_link_pragma_spelling_srcpath");
extern short __cdecl ref_pragma_srcpath(void) __asm__("pragma_srcpath");
extern const char ref_pragma_spelling_srcfile[] __asm__("ccm_link_pragma_spelling_srcfile");
extern short __cdecl ref_pragma_srcfile(void) __asm__("pragma_srcfile");
extern const char ref_pragma_spelling_srcdiff[] __asm__("ccm_link_pragma_spelling_srcdiff");
extern short __cdecl ref_pragma_srcdiff(void) __asm__("pragma_srcdiff");
extern const char ref_pragma_spelling_interrupt[] __asm__("ccm_link_pragma_spelling_interrupt");
extern short __cdecl ref_parse_pragma_interrupt(void) __asm__("parse_pragma_interrupt");
extern const char ref_pragma_spelling_maxalign[] __asm__("ccm_link_pragma_spelling_maxalign");
extern short __cdecl ref_pragma_maxalign(void) __asm__("pragma_maxalign");
extern const char ref_pragma_spelling_noreturn[] __asm__("ccm_link_pragma_spelling_noreturn");
extern short __cdecl ref_parse_pragma_noreturn(void) __asm__("parse_pragma_noreturn");
extern const char ref_pragma_spelling_region[] __asm__("ccm_link_pragma_spelling_region");
extern short __cdecl ref_pragma_region_name(void) __asm__("pragma_region_name");
extern const char ref_pragma_spelling_function[] __asm__("ccm_link_pragma_spelling_function");
extern short __cdecl ref_parse_pragma_function(void) __asm__("parse_pragma_function");
extern const char ref_pragma_spelling_stack_cleanup[] __asm__("ccm_link_pragma_spelling_stack_cleanup");
extern short __cdecl ref_parse_pragma_stack_cleanup(void) __asm__("parse_pragma_stack_cleanup");
extern const char ref_pragma_spelling_switch[] __asm__("ccm_link_pragma_spelling_switch");
extern short __cdecl ref_parse_pragma_switch(void) __asm__("parse_pragma_switch");
extern const char ref_pragma_spelling_asm_symbols[] __asm__("ccm_link_pragma_spelling_asm_symbols");
extern short __cdecl ref_parse_pragma_asm_symbols(void) __asm__("parse_pragma_asm_symbols");
extern const char ref_pragma_spelling_minalign[] __asm__("ccm_link_pragma_spelling_minalign");
extern short __cdecl ref_pragma_minalign(void) __asm__("pragma_minalign");
extern const char ref_keyword_auto[] __asm__("ccm_link_keyword_spelling_auto");
extern const char ref_keyword_break[] __asm__("ccm_link_keyword_spelling_break");
extern const char ref_keyword_case[] __asm__("ccm_link_keyword_spelling_case");
extern const char ref_keyword_char[] __asm__("ccm_link_keyword_spelling_char");
extern const char ref_keyword_const[] __asm__("ccm_link_keyword_spelling_const");
extern const char ref_keyword_continue[] __asm__("ccm_link_keyword_spelling_continue");
extern const char ref_keyword_default[] __asm__("ccm_link_keyword_spelling_default");
extern const char ref_keyword_do[] __asm__("ccm_link_keyword_spelling_do");
extern const char ref_keyword_double[] __asm__("ccm_link_keyword_spelling_double");
extern const char ref_keyword_else[] __asm__("ccm_link_keyword_spelling_else");
extern const char ref_keyword_enum[] __asm__("ccm_link_keyword_spelling_enum");
extern const char ref_keyword_extern[] __asm__("ccm_link_keyword_spelling_extern");
extern const char ref_keyword_float[] __asm__("ccm_link_keyword_spelling_float");
extern const char ref_keyword_for[] __asm__("ccm_link_keyword_spelling_for");
extern const char ref_keyword_goto[] __asm__("ccm_link_keyword_spelling_goto");
extern const char ref_keyword_if[] __asm__("ccm_link_keyword_spelling_if");
extern const char ref_keyword_int[] __asm__("ccm_link_keyword_spelling_int");
extern const char ref_keyword_long[] __asm__("ccm_link_keyword_spelling_long");
extern const char ref_keyword_register[] __asm__("ccm_link_keyword_spelling_register");
extern const char ref_keyword_return[] __asm__("ccm_link_keyword_spelling_return");
extern const char ref_keyword_short[] __asm__("ccm_link_keyword_spelling_short");
extern const char ref_keyword_signed[] __asm__("ccm_link_keyword_spelling_signed");
extern const char ref_keyword_sizeof[] __asm__("ccm_link_keyword_spelling_sizeof");
extern const char ref_keyword_static[] __asm__("ccm_link_keyword_spelling_static");
extern const char ref_keyword_struct[] __asm__("ccm_link_keyword_spelling_struct");
extern const char ref_keyword_switch[] __asm__("ccm_link_keyword_spelling_switch");
extern const char ref_keyword_typedef[] __asm__("ccm_link_keyword_spelling_typedef");
extern const char ref_keyword_union[] __asm__("ccm_link_keyword_spelling_union");
extern const char ref_keyword_unsigned[] __asm__("ccm_link_keyword_spelling_unsigned");
extern const char ref_keyword_void[] __asm__("ccm_link_keyword_spelling_void");
extern const char ref_keyword_volatile[] __asm__("ccm_link_keyword_spelling_volatile");
extern const char ref_keyword_while[] __asm__("ccm_link_keyword_spelling_while");
extern const char ref_keyword_asm[] __asm__("ccm_link_keyword_spelling_asm");
extern const char ref_keyword_catch[] __asm__("ccm_link_keyword_spelling_catch");
extern const char ref_keyword_class[] __asm__("ccm_link_keyword_spelling_class");
extern const char ref_keyword_delete[] __asm__("ccm_link_keyword_spelling_delete");
extern const char ref_keyword_friend[] __asm__("ccm_link_keyword_spelling_friend");
extern const char ref_keyword_inline[] __asm__("ccm_link_keyword_spelling_inline");
extern const char ref_keyword_new[] __asm__("ccm_link_keyword_spelling_new");
extern const char ref_keyword_operator[] __asm__("ccm_link_keyword_spelling_operator");
extern const char ref_keyword_private[] __asm__("ccm_link_keyword_spelling_private");
extern const char ref_keyword_protected[] __asm__("ccm_link_keyword_spelling_protected");
extern const char ref_keyword_public[] __asm__("ccm_link_keyword_spelling_public");
extern const char ref_keyword_template[] __asm__("ccm_link_keyword_spelling_template");
extern const char ref_keyword_this[] __asm__("ccm_link_keyword_spelling_this");
extern const char ref_keyword_throw[] __asm__("ccm_link_keyword_spelling_throw");
extern const char ref_keyword_try[] __asm__("ccm_link_keyword_spelling_try");
extern const char ref_keyword_virtual[] __asm__("ccm_link_keyword_spelling_virtual");
extern const unsigned char ref_data_record_bytes[] __asm__("ccm_link_record_bytes_34");
extern const unsigned char ref_data_slot_17[] __asm__("ccm_link_storage_5");
extern const unsigned char ref_a_faddr[] __asm__("ccm_link_text_faddr");
extern const unsigned char ref_a_memoff[] __asm__("ccm_link_text_memoff");
extern const unsigned char ref_a_vbpoff[] __asm__("ccm_link_text_vbpoff");
extern const unsigned char ref_register_rule_d0_override[] __asm__("ccm_link_register_rule_d0_override");
extern const unsigned char ref_count_scratch_rule[] __asm__("ccm_link_count_scratch_rule");
extern const unsigned char ref_index_scratch_rule[] __asm__("ccm_link_index_scratch_rule");
extern const unsigned char ref_data_slot_21[] __asm__("ccm_link_register_supplementary_forms_choice_10");
extern const unsigned char ref_data_slot_23[] __asm__("ccm_link_register_supplementary_forms_choice_11");
extern const unsigned char ref_data_slot_25[] __asm__("ccm_link_register_supplementary_forms_choice_12");
extern const unsigned char ref_data_slot_27[] __asm__("ccm_link_register_supplementary_forms_choice_13");
extern const unsigned char ref_data_slot_29[] __asm__("ccm_link_register_supplementary_forms_choice_14");
extern const unsigned char ref_data_slot_31[] __asm__("ccm_link_register_supplementary_forms_choice_15");
extern const unsigned char ref_data_slot_33[] __asm__("ccm_link_alternate_result_register_rule");
extern const unsigned char ref_data_slot_35[] __asm__("ccm_link_register_supplementary_forms_choice_18");
extern const unsigned char ref_data_slot_37[] __asm__("ccm_link_register_supplementary_forms_choice_19");
extern const unsigned char ref_data_slot_39[] __asm__("ccm_link_register_supplementary_forms_choice_20");
extern const unsigned char ref_data_slot_41[] __asm__("ccm_link_register_supplementary_forms_choice_21");
extern const unsigned char ref_data_slot_43[] __asm__("ccm_link_register_supplementary_forms_choice_22");
extern const unsigned char ref_data_slot_45[] __asm__("ccm_link_register_supplementary_forms_choice_23");
extern const unsigned char ref_data_slot_47[] __asm__("ccm_link_register_supplementary_forms_choice_24");
extern const unsigned char ref_data_register_integers_and_pointers_operand_rules_table[] __asm__("ccm_link_register_integers_and_pointers_operand_rules_table");
extern const unsigned char ref_data_delegate_byte_integers_forms[] __asm__("ccm_link_delegate_byte_integers_forms");
extern const unsigned char ref_data_delegate_longs_and_pointers_forms[] __asm__("ccm_link_delegate_longs_and_pointers_forms");
extern const unsigned char ref_data_register_integers_and_pointers_operand_rules_2_table[] __asm__("ccm_link_register_integers_and_pointers_operand_rules_2_table");
extern const unsigned char ref_data_record_bytes_3[] __asm__("ccm_link_record_bytes_48");
extern const unsigned char ref_data_register_word_or_long_integers_and_pointers_operand_rules_table[] __asm__("ccm_link_register_word_or_long_integers_and_pointers_operand_rules_table");
extern const unsigned char ref_data_delegate_longs_and_pointers_forms_3[] __asm__("ccm_link_delegate_longs_and_pointers_forms_3");
extern const unsigned char ref_data_register_operand_supplementary_table[] __asm__("ccm_link_register_operand_supplementary_table");
extern const unsigned char ref_data_delegate_supplementary_forms_17[] __asm__("ccm_link_delegate_supplementary_forms_17");
extern const unsigned char ref_data_slot_49[] __asm__("ccm_link_delegate_supplementary_forms_17_choice_2");
extern const unsigned char ref_data_storage[] __asm__("ccm_link_storage_14");
extern const unsigned char ref_data_record_bytes_5[] __asm__("ccm_link_record_bytes_50");
extern const unsigned char ref_data_record_bytes_7[] __asm__("ccm_link_record_bytes_52");
extern const unsigned char ref_data_slot_51[] __asm__("ccm_link_storage_9");
extern const unsigned char ref_data_slot_53[] __asm__("ccm_link_storage_11");
extern const unsigned char ref_data_slot_55[] __asm__("ccm_link_storage_13");
extern const unsigned char ref_data_slot_57[] __asm__("ccm_link_storage_15");
extern const unsigned char ref_data_slot_19[] __asm__("ccm_link_storage_7");
extern const unsigned char ref_a0_s[] __asm__("ccm_link_a0_s");
extern const unsigned char ref_a00[] __asm__("ccm_link_a00");
extern const unsigned char ref_a0001[] __asm__("ccm_link_a0001");
extern const unsigned char ref_data_record_bytes_9[] __asm__("ccm_link_record_bytes_62");
extern const unsigned char ref_data_constant_supplementary_forms[] __asm__("ccm_link_constant_supplementary_forms");
extern const unsigned char ref_data_constant_supplementary_forms_2[] __asm__("ccm_link_constant_supplementary_forms_2");
extern const unsigned char ref_data_record_bytes_11[] __asm__("ccm_link_record_bytes_64");
extern const unsigned char ref_data_record_bytes_13[] __asm__("ccm_link_record_bytes_66");
extern const unsigned char ref_data_constant_supplementary_forms_3[] __asm__("ccm_link_constant_supplementary_forms_3");
extern const unsigned char ref_data_constant_supplementary_forms_4[] __asm__("ccm_link_constant_supplementary_forms_4");
extern const unsigned char ref_data_constant_supplementary_forms_5[] __asm__("ccm_link_constant_supplementary_forms_5");
extern const unsigned char ref_data_slot_59[] __asm__("ccm_link_constant_supplementary_forms_6_choice_2");
extern const unsigned char ref_data_constant_supplementary_forms_8[] __asm__("ccm_link_constant_supplementary_forms_8");
extern const unsigned char ref_data_constant_supplementary_forms_7[] __asm__("ccm_link_constant_supplementary_forms_7");
extern const unsigned char ref_data_constant_or_symbol_integers_and_pointers_operand_rules_table[] __asm__("ccm_link_constant_or_symbol_integers_and_pointers_operand_rules_table");
extern const unsigned char ref_a_lz[] __asm__("ccm_link_text_l_z");
extern const unsigned char ref_data_address_postincrement_forms[] __asm__("ccm_link_address_postincrement_forms");
extern const unsigned char ref_data_constant_integers_and_pointers_operand_rules_table[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_table");
extern const unsigned char ref_data_constant_integers_and_pointers_operand_rules_2_table[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_2_table");
extern const unsigned char ref_data_constant_integers_and_pointers_operand_rules_30_table[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_30_table");
extern const unsigned char ref_data_add_assign_supplementary_forms[] __asm__("ccm_link_add_assign_supplementary_forms");
extern const unsigned char ref_data_add_assign_operand_supplementary_table[] __asm__("ccm_link_add_assign_operand_supplementary_table");
extern const unsigned char ref_data_constant_operand_supplementary_table_2[] __asm__("ccm_link_constant_operand_supplementary_table_2");
extern const unsigned char ref_data_add_supplementary_forms[] __asm__("ccm_link_add_supplementary_forms");
extern const unsigned char ref_a_lz_0[] __asm__("ccm_link_text_l_z_2");
extern const unsigned char ref_data_address_predecrement_forms[] __asm__("ccm_link_address_predecrement_forms");
extern const unsigned char ref_data_add_assign_supplementary_forms_2[] __asm__("ccm_link_add_assign_supplementary_forms_2");
extern const unsigned char ref_data_operand_alternatives_rules[] __asm__("ccm_link_operand_alternatives_rules");
extern const unsigned char ref_a_rl_0[] __asm__("ccm_link_text_r_l_2");
extern const unsigned char ref_a_rl_3[] __asm__("ccm_link_text_r_l_8");
extern const unsigned char ref_data_convert_or_delegate_longs_and_pointers_operand_rules_table[] __asm__("ccm_link_convert_or_delegate_longs_and_pointers_operand_rules_table");
extern const unsigned char ref_data_delegate_operand_supplementary_table[] __asm__("ccm_link_delegate_operand_supplementary_table");
extern const unsigned char ref_a_lw2[] __asm__("ccm_link_text_l_w_2");
extern const unsigned char ref_a_lw4[] __asm__("ccm_link_text_l_w_4");
extern const unsigned char ref_data_constant_operand_supplementary_table[] __asm__("ccm_link_constant_operand_supplementary_table");
extern const unsigned char ref_a_lw8[] __asm__("ccm_link_text_l_w_8");
extern const unsigned char ref_a_ll2[] __asm__("ccm_link_text_l_l_2");
extern const unsigned char ref_a_ll4[] __asm__("ccm_link_text_l_l_4");
extern const unsigned char ref_a_ll8[] __asm__("ccm_link_text_l_l_8");
extern const unsigned char ref_data_constant_operand_supplementary_table_3[] __asm__("ccm_link_constant_operand_supplementary_table_3");
extern const unsigned char ref_a2_rl[] __asm__("ccm_link_text_data_2_r_l");
extern const unsigned char ref_data_constant_operand_supplementary_table_4[] __asm__("ccm_link_constant_operand_supplementary_table_4");
extern const unsigned char ref_a4_rl[] __asm__("ccm_link_text_data_4_r_l");
extern const unsigned char ref_data_constant_operand_supplementary_table_5[] __asm__("ccm_link_constant_operand_supplementary_table_5");
extern const unsigned char ref_a8_rl[] __asm__("ccm_link_text_data_8_r_l");
extern const unsigned char ref_data_add_supplementary_forms_3[] __asm__("ccm_link_add_supplementary_forms_3");
extern const unsigned char ref_data_add_supplementary_forms_4[] __asm__("ccm_link_add_supplementary_forms_4");
extern const unsigned char ref_data_add_supplementary_forms_5[] __asm__("ccm_link_add_supplementary_forms_5");
extern const unsigned char ref_data_add_operand_supplementary_table_2[] __asm__("ccm_link_add_operand_supplementary_table_2");
extern const unsigned char ref_data_add_operand_supplementary_table_3[] __asm__("ccm_link_add_operand_supplementary_table_3");
extern const unsigned char ref_data_add_operand_supplementary_table_4[] __asm__("ccm_link_add_operand_supplementary_table_4");
extern const unsigned char ref_data_convert_supplementary_forms[] __asm__("ccm_link_convert_supplementary_forms");
extern const unsigned char ref_data_delegate_supplementary_forms[] __asm__("ccm_link_delegate_supplementary_forms");
extern const unsigned char ref_data_convert_supplementary_forms_2[] __asm__("ccm_link_convert_supplementary_forms_2");
extern const unsigned char ref_data_delegate_supplementary_forms_2[] __asm__("ccm_link_delegate_supplementary_forms_2");
extern const unsigned char ref_data_convert_supplementary_forms_3[] __asm__("ccm_link_convert_supplementary_forms_3");
extern const unsigned char ref_data_delegate_supplementary_forms_3[] __asm__("ccm_link_delegate_supplementary_forms_3");
extern const unsigned char ref_data_convert_operand_supplementary_table[] __asm__("ccm_link_convert_operand_supplementary_table");
extern const unsigned char ref_a_l1_l2_w2[] __asm__("ccm_link_text_l_1_l_2_w_2");
extern const unsigned char ref_data_convert_operand_supplementary_table_2[] __asm__("ccm_link_convert_operand_supplementary_table_2");
extern const unsigned char ref_a_l1_l2_w4[] __asm__("ccm_link_text_l_1_l_2_w_4");
extern const unsigned char ref_data_convert_operand_supplementary_table_3[] __asm__("ccm_link_convert_operand_supplementary_table_3");
extern const unsigned char ref_a_l1_l2_w8[] __asm__("ccm_link_text_l_1_l_2_w_8");
extern const unsigned char ref_a2_rl_0[] __asm__("ccm_link_text_data_2_r_l_2");
extern const unsigned char ref_a4_rl_0[] __asm__("ccm_link_text_data_4_r_l_2");
extern const unsigned char ref_a8_rl_0[] __asm__("ccm_link_text_data_8_r_l_2");
extern const unsigned char ref_data_add_supplementary_forms_6[] __asm__("ccm_link_add_supplementary_forms_6");
extern const unsigned char ref_data_add_supplementary_forms_7[] __asm__("ccm_link_add_supplementary_forms_7");
extern const unsigned char ref_data_add_supplementary_forms_8[] __asm__("ccm_link_add_supplementary_forms_8");
extern const unsigned char ref_data_add_operand_supplementary_table_5[] __asm__("ccm_link_add_operand_supplementary_table_5");
extern const unsigned char ref_a_l1_l2_l2[] __asm__("ccm_link_text_l_1_l_2_l_2");
extern const unsigned char ref_data_add_operand_supplementary_table_6[] __asm__("ccm_link_add_operand_supplementary_table_6");
extern const unsigned char ref_a_l1_l2_l4[] __asm__("ccm_link_text_l_1_l_2_l_4");
extern const unsigned char ref_data_add_operand_supplementary_table_7[] __asm__("ccm_link_add_operand_supplementary_table_7");
extern const unsigned char ref_a_l1_l2_l8[] __asm__("ccm_link_text_l_1_l_2_l_8");
extern const unsigned char ref_data_shift_left_supplementary_forms[] __asm__("ccm_link_shift_left_supplementary_forms");
extern const unsigned char ref_data_shift_left_supplementary_forms_2[] __asm__("ccm_link_shift_left_supplementary_forms_2");
extern const unsigned char ref_data_shift_left_supplementary_forms_3[] __asm__("ccm_link_shift_left_supplementary_forms_3");
extern const unsigned char ref_data_shift_left_supplementary_forms_4[] __asm__("ccm_link_shift_left_supplementary_forms_4");
extern const unsigned char ref_data_shift_left_supplementary_forms_5[] __asm__("ccm_link_shift_left_supplementary_forms_5");
extern const unsigned char ref_data_shift_left_supplementary_forms_6[] __asm__("ccm_link_shift_left_supplementary_forms_6");
extern const unsigned char ref_data_delegate_integers_and_pointers_operand_rules_table[] __asm__("ccm_link_delegate_integers_and_pointers_operand_rules_table");
extern const unsigned char ref_data_constant_integers_and_pointers_operand_rules_8_table[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_8_table");
extern const unsigned char ref_a_rl_4[] __asm__("ccm_link_text_r_l_10");
extern const unsigned char ref_data_shift_left_operand_supplementary_table[] __asm__("ccm_link_shift_left_operand_supplementary_table");
extern const unsigned char ref_a_l1_l2[] __asm__("ccm_link_text_l1_l2");
extern const unsigned char ref_data_delegate_word_or_long_integers_and_pointers_forms[] __asm__("ccm_link_delegate_word_or_long_integers_and_pointers_forms");
extern const unsigned char ref_data_displacement_plus_suppressed_base_index_forms[] __asm__("ccm_link_displacement_plus_suppressed_base_index_forms");
extern const unsigned char ref_data_constant_integers_and_pointers_operand_rules_9_table[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_9_table");
extern const unsigned char ref_a_rl_6[] __asm__("ccm_link_text_r_l_14");
extern const unsigned char ref_data_slot_61[] __asm__("ccm_link_displacement_plus_base_with_index_choice_forms_choice_2");
extern const unsigned char ref_data_displacement_plus_base_with_suppressed_index_forms[] __asm__("ccm_link_displacement_plus_base_with_suppressed_index_forms");
extern const unsigned char ref_a_rl_9[] __asm__("ccm_link_text_r_l_20");
extern const unsigned char ref_data_symbol_or_constant_words_and_pointers_forms[] __asm__("ccm_link_symbol_or_constant_words_and_pointers_forms");
extern const unsigned char ref_data_slot_63[] __asm__("ccm_link_symbol_or_constant_words_and_pointers_forms_choice_3");
extern const unsigned char ref_data_operand_add_or_decrement_in_place_rules[] __asm__("ccm_link_operand_add_or_decrement_in_place_rules");
extern const unsigned char ref_data_add_operand_supplementary_table[] __asm__("ccm_link_add_operand_supplementary_table");
extern const unsigned char ref_data_operand_add_assign_or_increment_in_place_rules[] __asm__("ccm_link_operand_add_assign_or_increment_in_place_rules");
extern const unsigned char ref_data_add_assign_operand_supplementary_table_2[] __asm__("ccm_link_add_assign_operand_supplementary_table_2");
extern const unsigned char ref_data_link_address_3[] __asm__("ccm_link_link_address_7");
extern const unsigned char ref_address_register_indirect_template[] __asm__("ccm_link_address_register_indirect_template");
extern const unsigned char ref_address_register_indirect_alternate_template[] __asm__("ccm_link_address_register_indirect_alternate_template");
extern const unsigned char ref_data_operand_register_rules[] __asm__("ccm_link_operand_register_rules");
extern const unsigned char ref_data_operand_symbol_or_pc_relative_symbol_rules[] __asm__("ccm_link_operand_symbol_or_pc_relative_symbol_rules");
extern const unsigned char ref_data_operand_symbol_or_constant_rules[] __asm__("ccm_link_operand_symbol_or_constant_rules");
extern const unsigned char ref_a0_8[] __asm__("ccm_link_a0_8");
extern const unsigned char ref_a0_9[] __asm__("ccm_link_a0_9");
extern const unsigned char ref_data_slot_73[] __asm__("ccm_link_indirection_all_matchable_forms_choice_14");
extern const unsigned char ref_data_indirection_supplementary_forms[] __asm__("ccm_link_indirection_supplementary_forms");
extern const unsigned char ref_data_indirection_supplementary_forms_2_storage[] __asm__("ccm_link_indirection_supplementary_forms_2_storage");
extern const unsigned char ref_data_slot_83[] __asm__("ccm_link_storage_17");
extern const unsigned char ref_data_slot_71[] __asm__("ccm_link_indirection_all_matchable_forms_choice_11");
extern const unsigned char ref_data_indirection_all_matchable_forms[] __asm__("ccm_link_indirection_all_matchable_forms");
extern const unsigned char ref_data_slot_67[] __asm__("ccm_link_indirection_all_matchable_forms_choice_8");
extern const unsigned char ref_data_slot_65[] __asm__("ccm_link_indirection_all_matchable_forms_choice_4");
extern const unsigned char ref_data_slot_69[] __asm__("ccm_link_indirection_all_matchable_forms_choice_10");
extern const unsigned char ref_data_indirection_all_matchable_operand_rules_table[] __asm__("ccm_link_indirection_all_matchable_operand_rules_table");
extern const unsigned char ref_data_indirection_all_matchable_operand_rules_2_table[] __asm__("ccm_link_indirection_all_matchable_operand_rules_2_table");
extern const unsigned char ref_data_link_addresses[] __asm__("ccm_link_link_addresses_25");
extern const unsigned char ref_data_indirection_all_matchable_operand_rules_3_table[] __asm__("ccm_link_indirection_all_matchable_operand_rules_3_table");
extern const unsigned char ref_data_operand_indirection_rules_2[] __asm__("ccm_link_operand_indirection_rules_2");
extern const unsigned char ref_data_operand_indirection_rules_3[] __asm__("ccm_link_operand_indirection_rules_3");
extern const unsigned char ref_data_indirection_byte_integers_forms[] __asm__("ccm_link_indirection_byte_integers_forms");
extern const unsigned char ref_data_indirection_supplementary_forms_2[] __asm__("ccm_link_indirection_supplementary_forms_2");
extern const unsigned char ref_data_slot_79[] __asm__("ccm_link_indirection_supplementary_forms_2_choice_2");
extern const unsigned char ref_data_slot_75[] __asm__("ccm_link_indirection_supplementary_forms_choice_2");
extern const unsigned char ref_data_delegate_supplementary_forms_7[] __asm__("ccm_link_delegate_supplementary_forms_7");
extern const unsigned char ref_data_slot_105[] __asm__("ccm_link_delegate_supplementary_forms_7_choice_2");
extern const unsigned char ref_data_slot_85[] __asm__("ccm_link_delegate_or_constant_supplementary_forms_choice_2");
extern const unsigned char ref_data_slot_87[] __asm__("ccm_link_delegate_or_constant_supplementary_forms_choice_3");
extern const unsigned char ref_data_slot_81[] __asm__("ccm_link_indirection_supplementary_forms_2_choice_3");
extern const unsigned char ref_data_slot_77[] __asm__("ccm_link_indirection_supplementary_forms_choice_3");
extern const unsigned char ref_data_slot_99[] __asm__("ccm_link_delegate_supplementary_forms_4_choice_2");
extern const unsigned char ref_data_slot_101[] __asm__("ccm_link_delegate_supplementary_forms_4_choice_3");
extern const unsigned char ref_data_operand_byte_integers_operand_rules_table[] __asm__("ccm_link_operand_byte_integers_operand_rules_table");
extern const unsigned char ref_data_operand_longs_and_pointers_operand_rules_2_table[] __asm__("ccm_link_operand_longs_and_pointers_operand_rules_2_table");
extern const unsigned char ref_data_delegate_supplementary_forms_8[] __asm__("ccm_link_delegate_supplementary_forms_8");
extern const unsigned char ref_data_delegate_supplementary_forms_9[] __asm__("ccm_link_delegate_supplementary_forms_9");
extern const unsigned char ref_data_delegate_byte_integers_forms_2[] __asm__("ccm_link_delegate_byte_integers_forms_2");
extern const unsigned char ref_data_indirection_operand_supplementary_table[] __asm__("ccm_link_indirection_operand_supplementary_table");
extern const unsigned char ref_data_slot_109[] __asm__("ccm_link_storage_21");
extern const unsigned char ref_data_record_bytes_15[] __asm__("ccm_link_record_bytes_76");
extern const unsigned char ref_data_indirection_or_delegate_words_and_pointers_operand_rules_2_table[] __asm__("ccm_link_indirection_or_delegate_words_and_pointers_operand_rules_2_table");
extern const unsigned char ref_data_record_bytes_17[] __asm__("ccm_link_record_bytes_78");
extern const unsigned char ref_data_record_bytes_19[] __asm__("ccm_link_record_bytes_80");
extern const unsigned char ref_data_slot_97[] __asm__("ccm_link_delegate_byte_integers_forms_2_choice_4");
extern const unsigned char ref_data_indirection_operand_supplementary_table_2[] __asm__("ccm_link_indirection_operand_supplementary_table_2");
extern const unsigned char ref_data_slot_111[] __asm__("ccm_link_storage_23");
extern const unsigned char ref_data_record_bytes_21[] __asm__("ccm_link_record_bytes_82");
extern const unsigned char ref_data_delegate_supplementary_forms_5_storage[] __asm__("ccm_link_delegate_supplementary_forms_5_storage");
extern const unsigned char ref_data_slot_103[] __asm__("ccm_link_storage_19");
extern const unsigned char ref_data_slot_107[] __asm__("ccm_link_delegate_supplementary_forms_7_choice_7");
extern const unsigned char ref_data_delegate_operand_supplementary_table_4[] __asm__("ccm_link_delegate_operand_supplementary_table_4");
extern const unsigned char ref_data_delegate_supplementary_forms_10[] __asm__("ccm_link_delegate_supplementary_forms_10");
extern const unsigned char ref_data_slot_113[] __asm__("ccm_link_delegate_supplementary_forms_10_choice_2");
extern const unsigned char ref_data_delegate_supplementary_forms_6[] __asm__("ccm_link_delegate_supplementary_forms_6");
extern const unsigned char ref_data_slot_93[] __asm__("ccm_link_delegate_word_or_long_integers_and_pointers_forms_2_choice_7");
extern const unsigned char ref_data_slot_91[] __asm__("ccm_link_delegate_word_or_long_integers_and_pointers_forms_2_choice_6");
extern const unsigned char ref_data_slot_89[] __asm__("ccm_link_delegate_word_or_long_integers_and_pointers_forms_2_choice_5");
extern const unsigned char ref_data_slot_95[] __asm__("ccm_link_delegate_word_or_long_integers_and_pointers_forms_2_choice_8");
extern const unsigned char ref_data_operand_no_value_rules[] __asm__("ccm_link_operand_no_value_rules");
extern const unsigned char ref_data_operand_no_value_rules_2[] __asm__("ccm_link_operand_no_value_rules_2");
extern const unsigned char ref_data_operand_no_value_rules_3[] __asm__("ccm_link_operand_no_value_rules_3");
extern const unsigned char ref_data_link_addresses_3[] __asm__("ccm_link_link_addresses_29");
extern const unsigned char ref_data_link_address_11[] __asm__("ccm_link_link_address_127");
extern const unsigned char ref_data_link_addresses_5[] __asm__("ccm_link_link_addresses_33");
extern const unsigned char ref_data_link_addresses_7[] __asm__("ccm_link_link_addresses_37");
extern const char ref_a68000_0[] __asm__("ccm_link_text_data_68000");
extern const char ref_a68008_0[] __asm__("ccm_link_text_data_68008");
extern const char ref_a68010_0[] __asm__("ccm_link_text_data_68010");
extern const char ref_a68012_0[] __asm__("ccm_link_text_data_68012");
extern const char ref_a68020_0[] __asm__("ccm_link_text_data_68020");
extern const char ref_a68030_0[] __asm__("ccm_link_text_data_68030");
extern const char ref_a68040_0[] __asm__("ccm_link_text_data_68040");
extern const char ref_a68060_0[] __asm__("ccm_link_text_data_68060");
extern const char ref_a_mcf5102_0[] __asm__("ccm_link_text_mcf5102");
extern const char ref_a68302_0[] __asm__("ccm_link_text_data_68302");
extern const char ref_a68306_0[] __asm__("ccm_link_text_data_68306");
extern const char ref_a68307_0[] __asm__("ccm_link_text_data_68307");
extern const char ref_a68322_0[] __asm__("ccm_link_text_data_68322");
extern const char ref_a68328_0[] __asm__("ccm_link_text_data_68328");
extern const char ref_a68356_0[] __asm__("ccm_link_text_data_68356");
extern const char ref_a_cpu32_0[] __asm__("ccm_link_text_cpu32");
extern const char ref_a68330_0[] __asm__("ccm_link_text_data_68330");
extern const char ref_a68331_0[] __asm__("ccm_link_text_data_68331");
extern const char ref_a68332_0[] __asm__("ccm_link_text_data_68332");
extern const char ref_a68f333_0[] __asm__("ccm_link_text_data_68_f333");
extern const char ref_a68334_0[] __asm__("ccm_link_text_data_68334");
extern const char ref_a68340_0[] __asm__("ccm_link_text_data_68340");
extern const char ref_a68341_0[] __asm__("ccm_link_text_data_68341");
extern const char ref_a_cpu32p_0[] __asm__("ccm_link_text_cpu32_p");
extern const char ref_a68349_0[] __asm__("ccm_link_text_data_68349");
extern const char ref_a68360_0[] __asm__("ccm_link_text_data_68360");
extern const char ref_a68hc000_0[] __asm__("ccm_link_text_data_68_hc000");
extern const char ref_a68ec000_0[] __asm__("ccm_link_text_data_68_ec000");
extern const char ref_a68ec020_0[] __asm__("ccm_link_text_data_68_ec020");
extern const char ref_a68ec030_0[] __asm__("ccm_link_text_data_68_ec030");
extern const char ref_a68ec040_0[] __asm__("ccm_link_text_data_68_ec040");
extern const char ref_a68lc040_0[] __asm__("ccm_link_text_data_68_lc040");
extern const char ref_a68ec060_0[] __asm__("ccm_link_text_data_68_ec060");
extern const char ref_a68lc060_0[] __asm__("ccm_link_text_data_68_lc060");
extern const char ref_a_scc68070_0[] __asm__("ccm_link_text_scc68070");
extern const char ref_a_tmp68301_0[] __asm__("ccm_link_text_tmp68301");
extern const char ref_a_tmp68303_0[] __asm__("ccm_link_text_tmp68303");
extern const char ref_a_tmp68305_0[] __asm__("ccm_link_text_tmp68305");
extern const char ref_a68851_0[] __asm__("ccm_link_text_data_68851");
extern const char ref_a68881_0[] __asm__("ccm_link_text_data_68881");
extern const char ref_a68882_0[] __asm__("ccm_link_text_data_68882");
extern const char ref_a6885168881[] __asm__("ccm_link_text_data_68851_68881");
extern const char ref_a6885168882[] __asm__("ccm_link_text_data_68851_68882");
extern const char ref_a_cpu32_1[] __asm__("ccm_link_text_cpu32_3");
extern const char ref_a68330_1[] __asm__("ccm_link_text_data_68330_2");
extern const char ref_a68331_1[] __asm__("ccm_link_text_data_68331_2");
extern const char ref_a68332_1[] __asm__("ccm_link_text_data_68332_2");
extern const char ref_a68f333_1[] __asm__("ccm_link_text_data_68_f333_2");
extern const char ref_a68334_1[] __asm__("ccm_link_text_data_68334_2");
extern const char ref_a68340_1[] __asm__("ccm_link_text_data_68340_2");
extern const char ref_a68341_1[] __asm__("ccm_link_text_data_68341_2");
extern const char ref_a_cpu32p_1[] __asm__("ccm_link_text_cpu32_p_2");
extern const char ref_a68349_1[] __asm__("ccm_link_text_data_68349_2");
extern const char ref_a68360_1[] __asm__("ccm_link_text_data_68360_2");
extern const char ref_a_cpu32x_0[] __asm__("ccm_link_text_cpu32_x");
extern const char ref_a_mcf5200[] __asm__("ccm_link_text_mcf5200");
extern const char ref_a_mcf5202[] __asm__("ccm_link_text_mcf5202");
extern const char ref_a_mcf5203[] __asm__("ccm_link_text_mcf5203");
extern const char ref_a_mcf5204[] __asm__("ccm_link_text_mcf5204");
extern const char ref_a_mcf5206[] __asm__("ccm_link_text_mcf5206");
extern const char ref_a_mcf5206e[] __asm__("ccm_link_text_mcf5206_e");
extern const char ref_a_mcf5307[] __asm__("ccm_link_text_mcf5307");
extern const unsigned char ref_a20[] __asm__("ccm_link_a20");
extern const char size_set_unspecified[] __asm__("ccm_link_unspecified_rule_size_set");
extern const char size_set_byte[] __asm__("ccm_link_rule_size_sets");
extern const char size_set_byte_aligned_word[] __asm__("ccm_link_storage_71");
extern const char size_set_three_bytes[] __asm__("ccm_link_storage_73");
extern const char size_set_byte_aligned_long[] __asm__("ccm_link_storage_75");
extern const char size_set_byte_aligned_block[] __asm__("ccm_link_storage_77");
extern const char size_set_large_byte_aligned_block[] __asm__("ccm_link_storage_79");
extern const char size_set_word[] __asm__("ccm_link_storage_81");
extern const char size_set_long[] __asm__("ccm_link_storage_83");
extern const char size_set_three_words[] __asm__("ccm_link_storage_85");
extern const char size_set_two_longs[] __asm__("ccm_link_storage_87");
extern const char size_set_five_words[] __asm__("ccm_link_storage_89");
extern const char size_set_three_longs[] __asm__("ccm_link_storage_91");
extern const char size_set_word_aligned_block[] __asm__("ccm_link_storage_93");
extern const char size_set_large_word_aligned_block[] __asm__("ccm_link_storage_95");
extern const char size_set_long_aligned_block[] __asm__("ccm_link_storage_97");
extern const char size_set_large_long_aligned_block[] __asm__("ccm_link_storage_99");
extern const char size_set_any[] __asm__("ccm_link_all_rule_sizes");
extern const unsigned char ref_data_storage_3[] __asm__("ccm_link_storage_56");
extern const unsigned char ref_a_align_0[] __asm__("ccm_link_text_align_2");
extern const unsigned char ref_a_ds[] __asm__("ccm_link_text_ds");
extern const unsigned char ref_a_db[] __asm__("ccm_link_text_db");
extern const unsigned char ref_a_dw[] __asm__("ccm_link_text_dw");
extern const unsigned char ref_a_dl[] __asm__("ccm_link_text_dl");
extern const unsigned char ref_a_export[] __asm__("ccm_link_text_export");
extern const unsigned char ref_a_option_0[] __asm__("ccm_link_text_option_2");
extern const unsigned char ref_a_region[] __asm__("ccm_link_text_region");
extern const unsigned char ref_a_nop[] __asm__("ccm_link_text_nop");
extern const unsigned char ref_data_storage_5[] __asm__("ccm_link_storage_58");
extern const unsigned char ref_data_slot_115[] __asm__("ccm_link_storage_101");
extern const unsigned char ref_data_slot_117[] __asm__("ccm_link_storage_103");
extern const unsigned char ref_data_slot_119[] __asm__("ccm_link_storage_105");
extern const unsigned char ref_assembly_record_operand_separator[] __asm__("ccm_link_assembly_record_operand_separator");
extern const unsigned char ref_data_storage_7[] __asm__("ccm_link_storage_60");
extern const unsigned char ref_data_slot_121[] __asm__("ccm_link_storage_107");
extern const unsigned char ref_data_slot_123[] __asm__("ccm_link_storage_109");
extern const unsigned char ref_data_slot_125[] __asm__("ccm_link_storage_111");
extern const unsigned char ref_assembly_label_operand_separator[] __asm__("ccm_link_assembly_label_operand_separator");
extern const unsigned char ref_a_ctor_0[] __asm__("ccm_link_text_ctor_2");
extern const unsigned char ref_a_dtor_0[] __asm__("ccm_link_text_dtor_2");
extern const unsigned char ref_a_copy[] __asm__("ccm_link_text_copy");
extern const unsigned char ref_a_asgn[] __asm__("ccm_link_text_asgn");
extern const unsigned char ref_a_tst_bl[] __asm__("ccm_link_text_tst_b_l");
extern const unsigned char ref_data_indirection_single_float_operand_rules_table[] __asm__("ccm_link_indirection_single_float_operand_rules_table");
extern const unsigned char ref_data_indirection_wide_float_operand_rules_table[] __asm__("ccm_link_indirection_wide_float_operand_rules_table");
extern const unsigned char ref_a_bftst_lol[] __asm__("ccm_link_text_bftst_lol");
extern const unsigned char ref_a_ftst_xl[] __asm__("ccm_link_text_ftst_x_l");
extern const unsigned char ref_data_constant_operand_supplementary_table_8[] __asm__("ccm_link_constant_operand_supplementary_table_8");
extern const unsigned char ref_a_ftst_sl[] __asm__("ccm_link_text_ftst_s_l");
extern const unsigned char ref_data_constant_operand_supplementary_table_9[] __asm__("ccm_link_constant_operand_supplementary_table_9");
extern const unsigned char ref_a_ftst_dl[] __asm__("ccm_link_text_ftst_d_l");
extern const unsigned char ref_data_delegate_words_and_pointers_operand_rules_2_table[] __asm__("ccm_link_delegate_words_and_pointers_operand_rules_2_table");
extern const unsigned char ref_data_delegate_longs_and_pointers_operand_rules_3_table[] __asm__("ccm_link_delegate_longs_and_pointers_operand_rules_3_table");
extern const unsigned char ref_data_delegate_byte_integers_operand_rules_table[] __asm__("ccm_link_delegate_byte_integers_operand_rules_table");
extern const unsigned char ref_data_operand_longs_and_pointers_operand_rules_table[] __asm__("ccm_link_operand_longs_and_pointers_operand_rules_table");
extern const unsigned char ref_data_indirection_floats_operand_rules_table[] __asm__("ccm_link_indirection_floats_operand_rules_table");
extern const unsigned char ref_a_fadd_xrl[] __asm__("ccm_link_text_fadd_x_r_l");
extern const unsigned char ref_data_constant_operand_supplementary_table_7[] __asm__("ccm_link_constant_operand_supplementary_table_7");
extern const unsigned char ref_a_fadd_srl[] __asm__("ccm_link_text_fadd_s_r_l");
extern const unsigned char ref_a_fadd_srl_0[] __asm__("ccm_link_text_fadd_s_r_l_2");
extern const unsigned char ref_a_fadd_drl[] __asm__("ccm_link_text_fadd_d_r_l");
extern const unsigned char ref_a_fsub_xrl[] __asm__("ccm_link_text_fsub_x_r_l");
extern const unsigned char ref_a_fsub_srl[] __asm__("ccm_link_text_fsub_s_r_l");
extern const unsigned char ref_a_fsub_srl_0[] __asm__("ccm_link_text_fsub_s_r_l_2");
extern const unsigned char ref_a_fsub_drl[] __asm__("ccm_link_text_fsub_d_r_l");
extern const unsigned char ref_data_constant_integers_and_pointers_operand_rules_21_table[] __asm__("ccm_link_constant_integers_and_pointers_operand_rules_21_table");
extern const unsigned char ref_data_constant_operand_supplementary_table_6[] __asm__("ccm_link_constant_operand_supplementary_table_6");
extern const unsigned char ref_a_fcmp_xrl[] __asm__("ccm_link_text_fcmp_x_r_l");
extern const unsigned char ref_a_fcmp_srl[] __asm__("ccm_link_text_fcmp_s_r_l");
extern const unsigned char ref_a_fcmp_srl_0[] __asm__("ccm_link_text_fcmp_s_r_l_2");
extern const unsigned char ref_a_fcmp_drl[] __asm__("ccm_link_text_fcmp_d_r_l");
extern const unsigned char ref_a_mulu_wrl[] __asm__("ccm_link_text_mulu_w_r_l");
extern const unsigned char ref_a_mulu_lrl[] __asm__("ccm_link_text_mulu_l_r_l");
extern const unsigned char ref_a_fmul_xrl[] __asm__("ccm_link_text_fmul_x_r_l");
extern const unsigned char ref_a_fmul_srl[] __asm__("ccm_link_text_fmul_s_r_l");
extern const unsigned char ref_a_fmul_srl_0[] __asm__("ccm_link_text_fmul_s_r_l_2");
extern const unsigned char ref_a_fmul_drl[] __asm__("ccm_link_text_fmul_d_r_l");
extern const unsigned char ref_data_delegate_unsigned_words_and_pointers_operand_rules_2_table[] __asm__("ccm_link_delegate_unsigned_words_and_pointers_operand_rules_2_table");
extern const unsigned char ref_data_delegate_unsigned_longs_and_pointers_operand_rules_table[] __asm__("ccm_link_delegate_unsigned_longs_and_pointers_operand_rules_table");
extern const unsigned char ref_data_delegate_signed_byte_operand_rules_table[] __asm__("ccm_link_delegate_signed_byte_operand_rules_table");
extern const unsigned char ref_data_delegate_signed_word_operand_rules_3_table[] __asm__("ccm_link_delegate_signed_word_operand_rules_3_table");
extern const unsigned char ref_data_delegate_signed_long_operand_rules_table[] __asm__("ccm_link_delegate_signed_long_operand_rules_table");
extern const unsigned char ref_a_extb_llext_wrdiv[] __asm__("ccm_link_text_extb_l_l_ext_w_r_divs_w_r_l");
extern const unsigned char ref_data_delegate_unsigned_longs_and_pointers_operand_rules_3_table[] __asm__("ccm_link_delegate_unsigned_longs_and_pointers_operand_rules_3_table");
extern const unsigned char ref_data_delegate_operand_supplementary_table_3[] __asm__("ccm_link_delegate_operand_supplementary_table_3");
extern const unsigned char ref_a_divu_lrl[] __asm__("ccm_link_text_divu_l_r_l");
extern const unsigned char ref_data_delegate_signed_long_operand_rules_3_table[] __asm__("ccm_link_delegate_signed_long_operand_rules_3_table");
extern const unsigned char ref_data_delegate_operand_supplementary_table_2[] __asm__("ccm_link_delegate_operand_supplementary_table_2");
extern const unsigned char ref_a_divs_lrl[] __asm__("ccm_link_text_divs_l_r_l");
extern const unsigned char ref_a_fdiv_xrl[] __asm__("ccm_link_text_fdiv_x_r_l");
extern const unsigned char ref_a_fdiv_srl[] __asm__("ccm_link_text_fdiv_s_r_l");
extern const unsigned char ref_a_fdiv_srl_0[] __asm__("ccm_link_text_fdiv_s_r_l_2");
extern const unsigned char ref_a_fdiv_drl[] __asm__("ccm_link_text_fdiv_d_r_l");
extern const unsigned char ref_a_extb_llext_wrdiv_0[] __asm__("ccm_link_text_extb_l_l_ext_w_r_divs_w_r_l_s");
extern const unsigned char ref_a_divul_lr1_lmove_l[] __asm__("ccm_link_text_divul_l_r_1_l_move_l_1_l");
extern const unsigned char ref_a_divsl_lr1_lmove_l[] __asm__("ccm_link_text_divsl_l_r_1_l_move_l_1_l");
extern const unsigned char ref_a_move_lra7_divul_l[] __asm__("ccm_link_text_move_l_r_a7_divul_l_a7_r");
extern const unsigned char ref_a_move_lra7_divsl_l[] __asm__("ccm_link_text_move_l_r_a7_divsl_l_a7_r");
extern const unsigned char ref_data_shift_left_assign_forms[] __asm__("ccm_link_shift_left_assign_forms");
extern const unsigned char ref_data_slot_127[] __asm__("ccm_link_shift_left_assign_forms_choice_2");
extern const unsigned char ref_data_slot_129[] __asm__("ccm_link_shift_left_assign_forms_choice_3");
extern const unsigned char ref_data_slot_131[] __asm__("ccm_link_shift_left_assign_forms_choice_4");
extern const unsigned char ref_data_slot_133[] __asm__("ccm_link_shift_left_assign_forms_choice_5");
extern const unsigned char ref_data_slot_135[] __asm__("ccm_link_shift_left_assign_forms_choice_6");
extern const unsigned char ref_data_slot_137[] __asm__("ccm_link_shift_left_assign_forms_choice_7");
extern const unsigned char ref_data_slot_139[] __asm__("ccm_link_shift_left_assign_forms_choice_8");
extern const unsigned char ref_data_slot_141[] __asm__("ccm_link_shift_left_assign_forms_choice_9");
extern const unsigned char ref_data_slot_143[] __asm__("ccm_link_shift_left_assign_forms_choice_10");
extern const unsigned char ref_a_asr_brl[] __asm__("ccm_link_text_asr_b_r_l");
extern const unsigned char ref_data_shift_right_assign_supplementary_forms[] __asm__("ccm_link_shift_right_assign_supplementary_forms");
extern const unsigned char ref_data_shift_right_assign_forms[] __asm__("ccm_link_shift_right_assign_forms");
extern const unsigned char ref_data_slot_145[] __asm__("ccm_link_shift_right_assign_forms_choice_2");
extern const unsigned char ref_data_slot_147[] __asm__("ccm_link_shift_right_assign_forms_choice_3");
extern const unsigned char ref_data_slot_149[] __asm__("ccm_link_shift_right_assign_forms_choice_4");
extern const unsigned char ref_data_slot_151[] __asm__("ccm_link_shift_right_assign_forms_choice_5");
extern const unsigned char ref_data_slot_153[] __asm__("ccm_link_shift_right_assign_forms_choice_6");
extern const unsigned char ref_data_slot_155[] __asm__("ccm_link_shift_right_assign_forms_choice_7");
extern const unsigned char ref_data_slot_157[] __asm__("ccm_link_shift_right_assign_forms_choice_8");
extern const unsigned char ref_data_slot_159[] __asm__("ccm_link_shift_right_assign_forms_choice_9");
extern const unsigned char ref_data_slot_161[] __asm__("ccm_link_shift_right_assign_forms_choice_10");
extern const unsigned char ref_data_slot_163[] __asm__("ccm_link_shift_right_assign_forms_choice_11");
extern const unsigned char ref_data_slot_165[] __asm__("ccm_link_shift_right_assign_forms_choice_12");
extern const unsigned char ref_data_slot_167[] __asm__("ccm_link_shift_right_assign_forms_choice_13");
extern const unsigned char ref_data_operand_constant_rules_3[] __asm__("ccm_link_operand_constant_rules_3");
extern const unsigned char ref_a_bclr_rl[] __asm__("ccm_link_text_bclr_r_l");
extern const unsigned char ref_a_eori_w0x8000_l[] __asm__("ccm_link_text_eori_w0x8000_l");
extern const unsigned char ref_data_indirection_or_delegate_single_float_operand_rules_table[] __asm__("ccm_link_indirection_or_delegate_single_float_operand_rules_table");
extern const unsigned char ref_a_eori_l0x8000000[] __asm__("ccm_link_text_eori_l_0x80000000_l");
extern const unsigned char ref_data_operand_delegate_rules_5[] __asm__("ccm_link_operand_delegate_rules_5");
extern const unsigned char ref_a_fneg_xl[] __asm__("ccm_link_text_fneg_x_l");
extern const unsigned char ref_a_extb_ll[] __asm__("ccm_link_text_extb_ll");
extern const unsigned char ref_data_delegate_operand_supplementary_table_9[] __asm__("ccm_link_delegate_operand_supplementary_table_9");
extern const unsigned char ref_data_delegate_operand_supplementary_table_10[] __asm__("ccm_link_delegate_operand_supplementary_table_10");
extern const unsigned char ref_data_bit_field_test_forms[] __asm__("ccm_link_bit_field_test_forms");
extern const unsigned char ref_data_slot_169[] __asm__("ccm_link_bit_field_test_forms_choice_2");
extern const unsigned char ref_data_slot_171[] __asm__("ccm_link_bit_field_test_forms_choice_3");
extern const unsigned char ref_data_slot_173[] __asm__("ccm_link_bit_field_test_forms_choice_4");
extern const unsigned char ref_data_slot_175[] __asm__("ccm_link_bit_field_test_forms_choice_5");
extern const unsigned char ref_data_slot_177[] __asm__("ccm_link_bit_field_test_forms_choice_6");
extern const unsigned char ref_data_slot_179[] __asm__("ccm_link_bit_field_test_forms_choice_7");
extern const unsigned char ref_data_slot_181[] __asm__("ccm_link_bit_field_test_forms_choice_8");
extern const unsigned char ref_data_slot_183[] __asm__("ccm_link_bit_field_test_forms_choice_9");
extern const unsigned char ref_data_slot_185[] __asm__("ccm_link_bit_field_test_forms_choice_10");
extern const unsigned char ref_data_slot_187[] __asm__("ccm_link_bit_field_test_forms_choice_11");
extern const unsigned char ref_data_slot_189[] __asm__("ccm_link_bit_field_test_forms_choice_12");
extern const unsigned char ref_data_operand_indirection_rules[] __asm__("ccm_link_operand_indirection_rules");
extern const unsigned char ref_a_xly[] __asm__("ccm_link_text_x_l_y");
extern const unsigned char ref_data_call_no_arguments_supplementary_forms[] __asm__("ccm_link_call_no_arguments_supplementary_forms");
extern const unsigned char ref_data_call_without_arguments_forms[] __asm__("ccm_link_call_without_arguments_forms");
extern const unsigned char ref_result_rule_override[] __asm__("ccm_link_result_rule_override");
extern const unsigned char ref_data_call_with_result_address_supplementary_forms[] __asm__("ccm_link_call_with_result_address_supplementary_forms");
extern const unsigned char ref_data_call_with_result_address_forms[] __asm__("ccm_link_call_with_result_address_forms");
extern const unsigned char ref_a_move_bla7[] __asm__("ccm_link_text_move_bla7");
extern const unsigned char ref_a_move_lla7[] __asm__("ccm_link_text_move_lla7");
extern const unsigned char ref_data_operand_constant_rules[] __asm__("ccm_link_operand_constant_rules");
extern const unsigned char ref_a_move_lla7_0[] __asm__("ccm_link_text_move_lla7_0");
extern const unsigned char ref_data_slot_191[] __asm__("ccm_link_storage_113");
extern const unsigned char ref_data_operand_constant_rules_2[] __asm__("ccm_link_operand_constant_rules_2");
extern const unsigned char ref_a_move_ll2_a7_move_l[] __asm__("ccm_link_text_move_ll2_a7_move_l");
extern const unsigned char ref_data_left_operand_suffix_template[] __asm__("ccm_link_left_operand_suffix_template");
extern const unsigned char ref_a_move_llx4_a7_move_0[] __asm__("ccm_link_text_move_llx4_a7_move_0");
extern const unsigned char ref_data_operand_delegate_rules_8[] __asm__("ccm_link_operand_delegate_rules_8");
extern const unsigned char ref_a_sub_lma7_move_blx[] __asm__("ccm_link_text_sub_lma7_move_blx");
extern const unsigned char ref_data_operand_delegate_rules_9[] __asm__("ccm_link_operand_delegate_rules_9");
extern const unsigned char ref_a_sub_lma7_move_blx_0[] __asm__("ccm_link_text_sub_lma7_move_blx_0");
extern const unsigned char ref_a_sub_l4_a7_move_blx[] __asm__("ccm_link_text_sub_l4_a7_move_blx");
extern const unsigned char ref_a_sub_l4_a7_move_blx_0[] __asm__("ccm_link_text_sub_l4_a7_move_blx_0");
extern const unsigned char ref_data_indirection_aggregate_or_member_pointer_operand_rules_table[] __asm__("ccm_link_indirection_aggregate_or_member_pointer_operand_rules_table");
extern const unsigned char ref_a_sub_llm1_m1_a7_mov[] __asm__("ccm_link_text_sub_llm1_m1_a7_mov");
extern const unsigned char ref_a_sub_llm1_m1_a7_mov_0[] __asm__("ccm_link_text_sub_llm1_m1_a7_mov_0");
extern const unsigned char ref_a_sub_lma7_move_wlx[] __asm__("ccm_link_text_sub_lma7_move_wlx");
extern const unsigned char ref_a_sub_lma7_move_wlx_0[] __asm__("ccm_link_text_sub_lma7_move_wlx_0");
extern const unsigned char ref_a_move_llx4_a7_move_1[] __asm__("ccm_link_text_move_llx4_a7_move_1");
extern const unsigned char ref_data_operand_delegate_rules_10[] __asm__("ccm_link_operand_delegate_rules_10");
extern const unsigned char ref_a_sub_lma7_move_wlx_1[] __asm__("ccm_link_text_sub_lma7_move_wlx_1");
extern const unsigned char ref_a_move_llx8_a7_move[] __asm__("ccm_link_text_move_llx8_a7_move");
extern const unsigned char ref_a_sub_llm1_m1_a7_mov_1[] __asm__("ccm_link_text_sub_llm1_m1_a7_mov_1");
extern const unsigned char ref_a_sub_llm1_m1_a7_mov_2[] __asm__("ccm_link_text_sub_llm1_m1_a7_mov_2");
extern const unsigned char ref_a_sub_lla7_move_la7[] __asm__("ccm_link_text_sub_lla7_move_la7");
extern const unsigned char ref_a_sub_lla7_move_la7_0[] __asm__("ccm_link_text_sub_lla7_move_la7_0");
extern const unsigned char ref_a_fmove_sla7[] __asm__("ccm_link_text_fmove_sla7");
extern const unsigned char ref_a_fmove_dla7[] __asm__("ccm_link_text_fmove_dla7");
extern const unsigned char ref_a_sclneg_bl[] __asm__("ccm_link_text_sclneg_bl");
extern const unsigned char ref_a_sclneg_blext_wl[] __asm__("ccm_link_text_sclneg_blext_wl");
extern const unsigned char ref_a_sclneg_blext_wle[] __asm__("ccm_link_text_sclneg_blext_wle");
extern const unsigned char ref_data_integer_byte_condition_value_form[] __asm__("ccm_link_integer_byte_condition_value_form");
extern const unsigned char ref_data_integer_word_condition_value_form[] __asm__("ccm_link_integer_word_condition_value_form");
extern const unsigned char ref_data_integer_long_condition_value_form[] __asm__("ccm_link_integer_long_condition_value_form");
extern const unsigned char ref_a_sclneg_blextb_ll[] __asm__("ccm_link_text_sclneg_blextb_ll");
extern const unsigned char ref_a_fs_clneg_bl[] __asm__("ccm_link_text_fs_clneg_bl");
extern const unsigned char ref_a_fs_clneg_blext_wl[] __asm__("ccm_link_text_fs_clneg_blext_wl");
extern const unsigned char ref_a_fs_clneg_blext_wl_0[] __asm__("ccm_link_text_fs_clneg_blext_wl_0");
extern const unsigned char ref_a_fb_cgmoveq_l0_lbr[] __asm__("ccm_link_text_fb_cgmoveq_l0_lbr");
extern const unsigned char ref_data_floating_byte_condition_value_form[] __asm__("ccm_link_floating_byte_condition_value_form");
extern const unsigned char ref_data_floating_word_condition_value_form[] __asm__("ccm_link_floating_word_condition_value_form");
extern const unsigned char ref_data_floating_long_condition_value_form[] __asm__("ccm_link_floating_long_condition_value_form");
extern const unsigned char ref_a_fs_clneg_blextb_l[] __asm__("ccm_link_text_fs_clneg_blextb_l");
extern const unsigned char ref_a_clr_bl[] __asm__("ccm_link_text_clr_b_l");
extern const unsigned char ref_a_moveq_lrl[] __asm__("ccm_link_text_moveq_l_r_l");
extern const unsigned char ref_a_move_brl[] __asm__("ccm_link_text_move_b_r_l");
extern const unsigned char ref_data_indirection_all_matchable_operand_rules_4_table[] __asm__("ccm_link_indirection_all_matchable_operand_rules_4_table");
extern const unsigned char ref_a_clr_wl[] __asm__("ccm_link_text_clr_w_l");
extern const unsigned char ref_a_move_wrl[] __asm__("ccm_link_text_move_w_r_l");
extern const unsigned char ref_a_move_lrl[] __asm__("ccm_link_text_move_l_r_l");
extern const unsigned char ref_a_move_ll2_a7_move_l_2[] __asm__("ccm_link_text_move_l_l_2_a7_move_l_d0_a7_4");
extern const unsigned char ref_data_operand_indirection_or_delegate_rules[] __asm__("ccm_link_operand_indirection_or_delegate_rules");
extern const unsigned char ref_a_move_lrl_0[] __asm__("ccm_link_text_move_l_r_l_2");
extern const unsigned char ref_data_operand_delegate_rules_7[] __asm__("ccm_link_operand_delegate_rules_7");
extern const unsigned char ref_a_move_lr1_lmove_lr[] __asm__("ccm_link_text_move_l_r_1_l_move_l_r_2_l");
extern const unsigned char ref_a_move_lrlmove_lrx[] __asm__("ccm_link_text_move_l_r_l_move_l_r_x4_l_x4");
extern const unsigned char ref_data_pc_relative_symbol_word_or_long_integers_and_pointers_operand_rules_2_table[] __asm__("ccm_link_pc_relative_symbol_word_or_long_integers_and_pointers_operand_rules_2_table");
extern const unsigned char ref_a_move_lrg1_glea_gp_0[] __asm__("ccm_link_text_move_l_r_g_1_g_lea_g_pc_1_2");
extern const unsigned char ref_data_operand_delegate_rules_11[] __asm__("ccm_link_operand_delegate_rules_11");
extern const unsigned char ref_a_move_brz1_l1_move[] __asm__("ccm_link_text_move_b_r_z_1_l_1_move_b");
extern const unsigned char ref_a_move_brz1_l1_move_0[] __asm__("ccm_link_text_move_b_r_z_1_l_1_move_b_2");
extern const unsigned char ref_a_move_brz1_l1_move_1[] __asm__("ccm_link_text_move_b_r_z_1_l_1_move_b_4");
extern const unsigned char ref_a_move_ll11_gmove_b[] __asm__("ccm_link_text_move_l_l_1_1_g_move_b_r_z");
extern const unsigned char ref_a_move_ll1_gmove_br[] __asm__("ccm_link_text_move_l_l_1_g_move_b_r_z_1");
extern const unsigned char ref_a_move_lrz1_l1_move[] __asm__("ccm_link_text_move_l_r_z_1_l_1_move_w");
extern const unsigned char ref_a_move_lrz1_l1_move_0[] __asm__("ccm_link_text_move_l_r_z_1_l_1_move_l");
extern const unsigned char ref_a_move_lrz1_l1_move_1[] __asm__("ccm_link_text_move_l_r_z_1_l_1_move_l_2");
extern const unsigned char ref_a_move_lrz1_l1_move_2[] __asm__("ccm_link_text_move_l_r_z_1_l_1_move_l_4");
extern const unsigned char ref_a_move_ll2411_gmov[] __asm__("ccm_link_text_move_l_l_2_4_1_1_g_move");
extern const unsigned char ref_a_move_ll241_gmove[] __asm__("ccm_link_text_move_l_l_2_4_1_g_move_l");
extern const unsigned char ref_a_move_ll411_gmove[] __asm__("ccm_link_text_move_l_l_4_1_1_g_move_l");
extern const unsigned char ref_data_delegate_operand_supplementary_table_7[] __asm__("ccm_link_delegate_operand_supplementary_table_7");
extern const unsigned char ref_a_bfclr_lol[] __asm__("ccm_link_text_bfclr_l_o_l");
extern const unsigned char ref_a_bfins_rlol[] __asm__("ccm_link_text_bfins_r_l_o_l");
extern const unsigned char ref_a_fmovecr_x0x0f_l[] __asm__("ccm_link_text_fmovecr_x_0x0f_l");
extern const unsigned char ref_data_constant_operand_supplementary_table_11[] __asm__("ccm_link_constant_operand_supplementary_table_11");
extern const unsigned char ref_a_fmovecr_x0x32_l[] __asm__("ccm_link_text_fmovecr_x_0x32_l");
extern const unsigned char ref_a_fmove_srl[] __asm__("ccm_link_text_fmove_s_r_l");
extern const unsigned char ref_data_indirection_operand_supplementary_table_3[] __asm__("ccm_link_indirection_operand_supplementary_table_3");
extern const unsigned char ref_a_fmove_srl_0[] __asm__("ccm_link_text_fmove_s_r_l_2");
extern const unsigned char ref_a_fmove_drl[] __asm__("ccm_link_text_fmove_d_r_l");
extern const unsigned char ref_data_indirection_operand_supplementary_table_4[] __asm__("ccm_link_indirection_operand_supplementary_table_4");
extern const unsigned char ref_a_fmove_xrl[] __asm__("ccm_link_text_fmove_x_r_l");
extern const unsigned char ref_a_move_ld0_a7_move_l[] __asm__("ccm_link_text_move_l_d0_a7_move_l_l_1_d0_f");
extern const unsigned char ref_a_move_ld0_a7_move_l_0[] __asm__("ccm_link_text_move_l_d0_a7_move_l_l_1_d0_f_2");
extern const unsigned char ref_data_operand_indirection_rules_4[] __asm__("ccm_link_operand_indirection_rules_4");
extern const unsigned char ref_data_operand_indirection_rules_5[] __asm__("ccm_link_operand_indirection_rules_5");
extern const unsigned char ref_data_operand_add_rules[] __asm__("ccm_link_operand_add_rules");
extern const unsigned char ref_a_xnadds_yj3[] __asm__("ccm_link_text_x_n_adds_y_j3");
extern const unsigned char ref_a_xnaddd_yj3[] __asm__("ccm_link_text_x_n_addd_y_j3");
extern const unsigned char ref_data_assign_supplementary_forms_4[] __asm__("ccm_link_assign_supplementary_forms_4");
extern const unsigned char ref_data_slot_193[] __asm__("ccm_link_assign_supplementary_forms_4_choice_2");
extern const unsigned char ref_data_operand_subtract_rules[] __asm__("ccm_link_operand_subtract_rules");
extern const unsigned char ref_a_xnsubs_yj3[] __asm__("ccm_link_text_x_n_subs_y_j3");
extern const unsigned char ref_a_xnsubd_yj3[] __asm__("ccm_link_text_x_n_subd_y_j3");
extern const unsigned char ref_data_assign_supplementary_forms_5[] __asm__("ccm_link_assign_supplementary_forms_5");
extern const unsigned char ref_data_slot_195[] __asm__("ccm_link_assign_supplementary_forms_5_choice_2");
extern const unsigned char ref_data_operand_multiply_rules[] __asm__("ccm_link_operand_multiply_rules");
extern const unsigned char ref_a_xnmuls_yj3[] __asm__("ccm_link_text_x_n_muls_y_j3");
extern const unsigned char ref_a_xnmuld_yj3[] __asm__("ccm_link_text_x_n_muld_y_j3");
extern const unsigned char ref_data_assign_supplementary_forms_6[] __asm__("ccm_link_assign_supplementary_forms_6");
extern const unsigned char ref_data_slot_197[] __asm__("ccm_link_assign_supplementary_forms_6_choice_2");
extern const unsigned char ref_data_operand_delegate_rules_6[] __asm__("ccm_link_operand_delegate_rules_6");
extern const unsigned char ref_a_lr_3[] __asm__("ccm_link_text_l_r_8");
extern const unsigned char ref_data_delegate_signed_byte_operand_rules_2_table[] __asm__("ccm_link_delegate_signed_byte_operand_rules_2_table");
extern const unsigned char ref_data_byte_multiplication_result_forms[] __asm__("ccm_link_byte_multiplication_result_forms");
extern const unsigned char ref_data_slot_199[] __asm__("ccm_link_byte_multiplication_result_forms_choice_2");
extern const unsigned char ref_a_lr_5[] __asm__("ccm_link_text_l_r_12");
extern const unsigned char ref_data_word_multiplication_result_forms[] __asm__("ccm_link_word_multiplication_result_forms");
extern const unsigned char ref_data_slot_201[] __asm__("ccm_link_word_multiplication_result_forms_choice_2");
extern const unsigned char ref_data_operand_divide_rules[] __asm__("ccm_link_operand_divide_rules");
extern const unsigned char ref_a_xndivs_yj3[] __asm__("ccm_link_text_x_n_divs_y_j3");
extern const unsigned char ref_a_xndivd_yj3[] __asm__("ccm_link_text_x_n_divd_y_j3");
extern const unsigned char ref_data_assign_supplementary_forms_7[] __asm__("ccm_link_assign_supplementary_forms_7");
extern const unsigned char ref_data_slot_203[] __asm__("ccm_link_assign_supplementary_forms_7_choice_2");
extern const unsigned char ref_data_slot_205[] __asm__("ccm_link_storage_115");
extern const unsigned char ref_data_link_address_13[] __asm__("ccm_link_link_address_141");
extern const unsigned char ref_a_xnnegs_yj2[] __asm__("ccm_link_text_x_n_negs_y_j2");
extern const unsigned char ref_a_xnnegd_yj2[] __asm__("ccm_link_text_x_n_negd_y_j2");
extern const unsigned char ref_data_delegate_unsigned_byte_operand_rules_2_table[] __asm__("ccm_link_delegate_unsigned_byte_operand_rules_2_table");
extern const unsigned char ref_data_operand_convert_rules[] __asm__("ccm_link_operand_convert_rules");
extern const unsigned char ref_a_moveq_l0_lmove_wr[] __asm__("ccm_link_text_moveq_l_0_l_move_w_r_l");
extern const unsigned char ref_data_slot_207[] __asm__("ccm_link_assign_or_convert_supplementary_forms_choice_3");
extern const unsigned char ref_data_operand_convert_rules_2[] __asm__("ccm_link_operand_convert_rules_2");
extern const unsigned char ref_a_xnstod_yj2[] __asm__("ccm_link_text_x_n_stod_y_j2");
extern const unsigned char ref_data_convert_operand_supplementary_table_4[] __asm__("ccm_link_convert_operand_supplementary_table_4");
extern const unsigned char ref_a_xndtos_yj2[] __asm__("ccm_link_text_x_n_dtos_y_j2");
extern const unsigned char ref_data_delegate_signed_integers_operand_rules_table[] __asm__("ccm_link_delegate_signed_integers_operand_rules_table");
extern const unsigned char ref_data_delegate_unsigned_integers_and_pointers_operand_rules_table[] __asm__("ccm_link_delegate_unsigned_integers_and_pointers_operand_rules_table");
extern const unsigned char ref_data_operand_convert_rules_3[] __asm__("ccm_link_operand_convert_rules_3");
extern const unsigned char ref_a_xndtoul_yj1[] __asm__("ccm_link_text_x_n_dtoul_y_j1");
extern const unsigned char ref_data_operand_delegate_rules[] __asm__("ccm_link_operand_delegate_rules");
extern const unsigned char ref_data_operand_delegate_rules_2[] __asm__("ccm_link_operand_delegate_rules_2");
extern const unsigned char ref_data_operand_delegate_rules_3[] __asm__("ccm_link_operand_delegate_rules_3");
extern const unsigned char ref_data_operand_delegate_rules_4[] __asm__("ccm_link_operand_delegate_rules_4");
extern const unsigned char ref_data_operand_convert_rules_4[] __asm__("ccm_link_operand_convert_rules_4");
extern const unsigned char ref_a_ext_wd0_ext_ld0_xz[] __asm__("ccm_link_text_ext_w_d0_ext_l_d0_x_z_n_sltos");
extern const unsigned char ref_data_operand_convert_rules_5[] __asm__("ccm_link_operand_convert_rules_5");
extern const unsigned char ref_a_and_l0xff_d0_xznu[] __asm__("ccm_link_text_and_l_0xff_d0_x_z_n_ultos_y_j");
extern const unsigned char ref_data_operand_convert_rules_6[] __asm__("ccm_link_operand_convert_rules_6");
extern const unsigned char ref_a_ext_ld0_xznsltos[] __asm__("ccm_link_text_ext_l_d0_x_z_n_sltos_y_j1");
extern const unsigned char ref_data_operand_convert_rules_7[] __asm__("ccm_link_operand_convert_rules_7");
extern const unsigned char ref_a_and_l0xffff_d0_xz[] __asm__("ccm_link_text_and_l_0xffff_d0_x_z_n_ultos_y");
extern const unsigned char ref_data_operand_convert_rules_8[] __asm__("ccm_link_operand_convert_rules_8");
extern const unsigned char ref_a_xznsltos_yj1[] __asm__("ccm_link_text_x_z_n_sltos_y_j1");
extern const unsigned char ref_data_operand_convert_rules_9[] __asm__("ccm_link_operand_convert_rules_9");
extern const unsigned char ref_a_xznultos_yj1[] __asm__("ccm_link_text_x_z_n_ultos_y_j1");
extern const unsigned char ref_data_operand_convert_rules_10[] __asm__("ccm_link_operand_convert_rules_10");
extern const unsigned char ref_a_ext_wd0_ext_ld0_xz_0[] __asm__("ccm_link_text_ext_w_d0_ext_l_d0_x_z_n_sltod");
extern const unsigned char ref_data_operand_convert_rules_11[] __asm__("ccm_link_operand_convert_rules_11");
extern const unsigned char ref_a_and_l0xff_d0_xznu_0[] __asm__("ccm_link_text_and_l_0xff_d0_x_z_n_ultod_y_j");
extern const unsigned char ref_data_operand_convert_rules_12[] __asm__("ccm_link_operand_convert_rules_12");
extern const unsigned char ref_a_ext_ld0_xznsltod[] __asm__("ccm_link_text_ext_l_d0_x_z_n_sltod_y_j1");
extern const unsigned char ref_data_operand_convert_rules_13[] __asm__("ccm_link_operand_convert_rules_13");
extern const unsigned char ref_a_and_l0xffff_d0_xz_0[] __asm__("ccm_link_text_and_l_0xffff_d0_x_z_n_ultod_y");
extern const unsigned char ref_data_operand_convert_rules_14[] __asm__("ccm_link_operand_convert_rules_14");
extern const unsigned char ref_a_xznsltod_yj1[] __asm__("ccm_link_text_x_z_n_sltod_y_j1");
extern const unsigned char ref_data_operand_convert_rules_15[] __asm__("ccm_link_operand_convert_rules_15");
extern const unsigned char ref_a_xznultod_yj1[] __asm__("ccm_link_text_x_z_n_ultod_y_j1");
extern const unsigned char ref_a_extb_ld0_xznslto[] __asm__("ccm_link_text_extb_l_d0_x_z_n_sltos_y_j1");
extern const unsigned char ref_a_extb_ld0_xznslto_0[] __asm__("ccm_link_text_extb_l_d0_x_z_n_sltod_y_j1");
extern const unsigned char ref_data_delegate_operand_supplementary_table_5[] __asm__("ccm_link_delegate_operand_supplementary_table_5");
extern const unsigned char ref_a_lol[] __asm__("ccm_link_text_lol");
extern const unsigned char ref_data_delegate_operand_supplementary_table_6[] __asm__("ccm_link_delegate_operand_supplementary_table_6");
extern const unsigned char ref_a_lol_0[] __asm__("ccm_link_text_lol_0");
extern const unsigned char ref_data_convert_supplementary_forms_5[] __asm__("ccm_link_convert_supplementary_forms_5");
extern const unsigned char ref_data_convert_supplementary_forms_6[] __asm__("ccm_link_convert_supplementary_forms_6");
extern const unsigned char ref_data_convert_operand_supplementary_table_5[] __asm__("ccm_link_convert_operand_supplementary_table_5");
extern const unsigned char ref_a_bfexts_rl[] __asm__("ccm_link_text_bfexts_r_l");
extern const unsigned char ref_data_convert_operand_supplementary_table_6[] __asm__("ccm_link_convert_operand_supplementary_table_6");
extern const unsigned char ref_a_bfextu_rl[] __asm__("ccm_link_text_bfextu_r_l");
extern const unsigned char ref_data_bit_field_conversion_rules_supplementary_forms_2_storage[] __asm__("ccm_link_bit_field_conversion_rules_supplementary_forms_2_storage");
extern const unsigned char ref_data_slot_209[] __asm__("ccm_link_storage_117");
extern const unsigned char ref_data_link_address_15[] __asm__("ccm_link_link_address_151");
extern const unsigned char ref_a_fmove_srl_1[] __asm__("ccm_link_text_fmove_s_r_l_4");
extern const unsigned char ref_data_link_address_17[] __asm__("ccm_link_link_address_153");
extern const unsigned char ref_a_fmove_drl_0[] __asm__("ccm_link_text_fmove_d_r_l_2");
extern const unsigned char ref_data_record_bytes_25[] __asm__("ccm_link_record_bytes_108");
extern const unsigned char ref_data_link_address_5[] __asm__("ccm_link_link_address_89");
extern const unsigned char ref_data_link_address_19[] __asm__("ccm_link_link_address_159");
extern const unsigned char ref_a_fintrz_xr1_fmove[] __asm__("ccm_link_text_fintrz_x_r_1_fmove_b_1_l");
extern const unsigned char ref_data_link_address_7[] __asm__("ccm_link_link_address_101");
extern const unsigned char ref_a_fintrz_xr1_fmove_0[] __asm__("ccm_link_text_fintrz_x_r_1_fmove_w_1_l");
extern const unsigned char ref_data_link_address_9[] __asm__("ccm_link_link_address_113");
extern const unsigned char ref_a_fintrz_xr1_fmove_1[] __asm__("ccm_link_text_fintrz_x_r_1_fmove_l_1_l");
extern const unsigned char ref_data_record_bytes_33[] __asm__("ccm_link_record_bytes_116");
extern const unsigned char ref_data_link_address_21[] __asm__("ccm_link_link_address_165");
extern const unsigned char ref_a_fintrz_xr1_fsub_s[] __asm__("ccm_link_text_fintrz_x_r_1_fsub_s_4f_1_fm");
extern const unsigned char ref_data_link_address[] __asm__("ccm_link_link_address");
extern const unsigned char ref_data_record_bytes_39[] __asm__("ccm_link_record_bytes_122");
extern const unsigned char ref_data_record_bytes_41[] __asm__("ccm_link_record_bytes_124");
extern const unsigned char ref_data_link_address_23[] __asm__("ccm_link_link_address_171");
extern const unsigned char ref_a_xfintrz_y[] __asm__("ccm_link_text_x_fintrz_y");
extern const unsigned char ref_data_link_address_25[] __asm__("ccm_link_link_address_177");
extern const unsigned char ref_a_xfuintrz_y[] __asm__("ccm_link_text_x_fuintrz_y");
extern const unsigned char ref_data_slot_213[] __asm__("ccm_link_storage_121");
extern const unsigned char ref_data_slot_215[] __asm__("ccm_link_storage_123");
extern const unsigned char ref_data_slot_217[] __asm__("ccm_link_storage_125");
extern const unsigned char ref_data_slot_219[] __asm__("ccm_link_storage_127");
extern const unsigned char ref_data_slot_221[] __asm__("ccm_link_storage_129");
extern const unsigned char ref_data_slot_223[] __asm__("ccm_link_storage_131");
extern const unsigned char ref_data_link_address_27[] __asm__("ccm_link_link_address_203");
extern const unsigned char ref_a_fmove_brl[] __asm__("ccm_link_text_fmove_b_r_l");
extern const unsigned char ref_data_link_address_29[] __asm__("ccm_link_link_address_205");
extern const unsigned char ref_a_fmove_wrl[] __asm__("ccm_link_text_fmove_w_r_l");
extern const unsigned char ref_data_link_address_31[] __asm__("ccm_link_link_address_207");
extern const unsigned char ref_a_fmove_lrl[] __asm__("ccm_link_text_fmove_l_r_l");
extern const unsigned char ref_data_link_address_33[] __asm__("ccm_link_link_address_209");
extern const unsigned char ref_a_moveq_l01_move_br[] __asm__("ccm_link_text_moveq_l_0_1_move_b_r_1_fmove");
extern const unsigned char ref_data_link_address_35[] __asm__("ccm_link_link_address_211");
extern const unsigned char ref_a_moveq_l01_move_wr[] __asm__("ccm_link_text_moveq_l_0_1_move_w_r_1_fmove");
extern const unsigned char ref_data_link_address_37[] __asm__("ccm_link_link_address_213");
extern const unsigned char ref_a_move_lr1_bchg_l31[] __asm__("ccm_link_text_move_l_r_1_bchg_l_31_1_fmove");
extern const unsigned char ref_data_record_bytes_23[] __asm__("ccm_link_record_bytes_104");
extern const unsigned char ref_data_slot_211[] __asm__("ccm_link_storage_119");
extern const unsigned char ref_data_record_bytes_27[] __asm__("ccm_link_record_bytes_110");
extern const unsigned char ref_data_record_bytes_29[] __asm__("ccm_link_record_bytes_112");
extern const unsigned char ref_data_record_bytes_31[] __asm__("ccm_link_record_bytes_114");
extern const unsigned char ref_data_record_bytes_35[] __asm__("ccm_link_record_bytes_118");
extern const unsigned char ref_data_record_bytes_37[] __asm__("ccm_link_record_bytes_120");
extern const unsigned char ref_data_slot_225[] __asm__("ccm_link_storage_133");
extern const unsigned char ref_data_slot_227[] __asm__("ccm_link_storage_135");
extern const unsigned char ref_data_slot_229[] __asm__("ccm_link_storage_137");
extern const unsigned char ref_data_slot_231[] __asm__("ccm_link_storage_139");
extern const unsigned char ref_data_slot_233[] __asm__("ccm_link_storage_141");
extern const unsigned char ref_data_slot_235[] __asm__("ccm_link_storage_143");
extern const unsigned char ref_data_record_bytes_43[] __asm__("ccm_link_record_bytes_126");
extern const unsigned char ref_data_record_bytes_45[] __asm__("ccm_link_record_bytes_128");
extern const unsigned char ref_data_record_bytes_47[] __asm__("ccm_link_record_bytes_158");
extern const unsigned char ref_a14_oct1998[] __asm__("ccm_link_text_data_14_oct_1998");
extern const unsigned char ref_a_this_tool_is_the_p[] __asm__("ccm_link_text_this_tool_is_the_property_of_sof");
extern const unsigned char ref_a_not_be_viewed_use[] __asm__("ccm_link_text_not_be_viewed_used_or_reproduce");
extern const unsigned char ref_a_all_rights_reser[] __asm__("ccm_link_text_all_rights_reserved_copyright_n");
extern const unsigned char ref_a_waiver_of_rights[] __asm__("ccm_link_text_waiver_of_rights_under_contract_o");
extern const unsigned char ref_copyright_line_indent[] __asm__("ccm_link_copyright_line_indent");
extern const unsigned char ref_a_copyright19821[] __asm__("ccm_link_text_copyright_1982_1998_software_dev");
extern const unsigned char ref_copyright_line_end[] __asm__("ccm_link_copyright_line_end");
extern const unsigned char ref_data_storage_9[] __asm__("ccm_link_storage_630");
extern const unsigned char ref_data_slot_237[] __asm__("ccm_link_storage_145");
extern const unsigned char ref_data_default_pool_options[] __asm__("ccm_link_default_pool_options");
extern const unsigned char ref_quit_pager_success[] __asm__("quit_pager_success");
extern const unsigned char ref_quit_pager_failure[] __asm__("quit_pager_failure");
extern const unsigned char ref_data_slot_239[] __asm__("ccm_link_storage_147");
extern const unsigned char ref_data_slot_241[] __asm__("ccm_link_storage_149");
extern const unsigned char ref_a_true[] __asm__("ccm_link_text_data_true");
extern const unsigned char ref_a_y[] __asm__("ccm_link_text_y");
extern const unsigned char ref_a_off[] __asm__("ccm_link_text_off");
extern const unsigned char ref_a_no_0[] __asm__("ccm_link_text_no_0");
extern const unsigned char ref_a_false[] __asm__("ccm_link_text_data_false");
extern const unsigned char ref_a_n[] __asm__("ccm_link_text_n");
extern const unsigned char ref_data_storage_11[] __asm__("ccm_link_storage_776");
extern const unsigned char ref_data_slot_243[] __asm__("ccm_link_storage_151");
extern const unsigned char ref_data_slot_5[] __asm__("ccm_link_quick_exit_3");
extern const unsigned char ref_a_null[] __asm__("ccm_link_text_null");
extern const unsigned char ref_a_null_0[] __asm__("ccm_link_a_null_0");
extern const unsigned char ref_a_r6002_floating_p[] __asm__("ccm_link_text_r6002_floating_point_not_loade");
extern const unsigned char ref_a_r6008_not_enough[] __asm__("ccm_link_text_r6008_not_enough_space_for_arg");
extern const unsigned char ref_a_r6009_not_enough[] __asm__("ccm_link_text_r6009_not_enough_space_for_env");
extern const unsigned char ref_a_abnormal_progra[] __asm__("ccm_link_text_abnormal_program_termination");
extern const unsigned char ref_a_r6016_not_enough[] __asm__("ccm_link_text_r6016_not_enough_space_for_thr");
extern const unsigned char ref_a_r6017_unexpecte[] __asm__("ccm_link_text_r6017_unexpected_multithread_l");
extern const unsigned char ref_a_r6018_unexpecte[] __asm__("ccm_link_text_r6018_unexpected_heap_error");
extern const unsigned char ref_a_r6019_unable_to_o[] __asm__("ccm_link_text_r6019_unable_to_open_console_d");
extern const unsigned char ref_a_r6024_not_enough[] __asm__("ccm_link_text_r6024_not_enough_space_for_on");
extern const unsigned char ref_a_r6025_pure_virtu[] __asm__("ccm_link_text_r6025_pure_virtual_function_ca");
extern const unsigned char ref_a_r6026_not_enough[] __asm__("ccm_link_text_r6026_not_enough_space_for_std");
extern const unsigned char ref_a_r6027_not_enough[] __asm__("ccm_link_text_r6027_not_enough_space_for_low");
extern const unsigned char ref_a_domain_error_0[] __asm__("ccm_link_text_domain_error_2");
extern const unsigned char ref_a_sing_error[] __asm__("ccm_link_text_sing_error");
extern const unsigned char ref_a_tloss_error[] __asm__("ccm_link_text_tloss_error");
extern const unsigned char ref_runtime_error_line_end[] __asm__("ccm_link_runtime_error_line_end");
extern const unsigned char ref_a_runtime_error[] __asm__("ccm_link_text_runtime_error");
extern const unsigned char ref_crt_fptrap[] __asm__("ccm_link_fptrap");
extern const unsigned char ref_data_record_bytes_49[] __asm__("ccm_link_record_bytes_212");
extern const unsigned char ref_data_slot_245[] __asm__("ccm_link_storage_159");

static uint32_t state_2 CCM1Q_DATA_START(state_2) = 0;
static uint32_t state_4 CCM1Q_DATA_AT(state_4) = 0;
static uint32_t first CCM1Q_DATA_AT(first) = 0;
static const void * link_addresses_5[2] CCM1Q_DATA_AT(link_addresses_5) = { ref_data_slot, ref_crt_init_clock };
static uint32_t end CCM1Q_DATA_AT(end) = 0;
static uint32_t state_6 CCM1Q_DATA_AT(state_6) = 0;
static const void * link_addresses_7[2] CCM1Q_DATA_AT(link_addresses_7) = { ref_data_slot_3, ref_data_slot_15 };
static uint32_t state_8 CCM1Q_DATA_AT(state_8) = 0;
static uint32_t state_10 CCM1Q_DATA_AT(state_10) = 0;
static uint32_t state_12 CCM1Q_DATA_AT(state_12) = 0;
static char text_s_is_not_accessible[24] CCM1Q_DATA_AT(text_s_is_not_accessible) = "'%s' is not accessible";
static char text_s_s_is_not_accessible[32] CCM1Q_DATA_AT(text_s_s_is_not_accessible) = "'%s::%s' is not accessible";
static char text_illegal_access_declaration[32] CCM1Q_DATA_AT(text_illegal_access_declaration) = "illegal access declaration";
static char text_base_class_s_is_not_accessibl[36] CCM1Q_DATA_AT(text_base_class_s_is_not_accessibl) = "base class '%s' is not accessible";
static char text_s_not_a_member_of_base_class[40] CCM1Q_DATA_AT(text_s_not_a_member_of_base_class) = "'%s' not a member of base class '%s'";
static char text_s_overloaded_with_varying_acc[36] CCM1Q_DATA_AT(text_s_overloaded_with_varying_acc) = "'%s' overloaded with varying access";
static char text_dfrnd[8] CCM1Q_DATA_AT(text_dfrnd) = "dfrnd";
static char friend_record_name_storage[4] CCM1Q_DATA_AT(friend_record_name_storage) = {0};
static char str_scope_prefix[4] CCM1Q_DATA_AT(str_scope_prefix) = "::";
static uint32_t sequence CCM1Q_DATA_AT(sequence) = 0;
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
static uint8_t storage_2[4] CCM1Q_DATA_AT(storage_2) = {0};
static char a0[4] CCM1Q_DATA_AT(a0) = "0";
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
static char text_get_ian_asn[12] CCM1Q_DATA_AT(text_get_ian_asn) = "get_ian_asn";
static char text_get_ian_asn_2[12] CCM1Q_DATA_AT(text_get_ian_asn_2) = "get_ian_asn";
static char text_set_ian_asn[12] CCM1Q_DATA_AT(text_set_ian_asn) = "set_ian_asn";
static char text_avail_asn_no_ran[20] CCM1Q_DATA_AT(text_avail_asn_no_ran) = "avail_asn - no ran";
static char text_avail_asn[16] CCM1Q_DATA_AT(text_avail_asn) = "avail_asn";
static uint8_t record_bytes_16[40] CCM1Q_DATA_AT(record_bytes_16) = {
    0x14, 0x27, 0x25, 0x73, 0x27, 0x20, 0x6d, 0x61, 0x79, 0x20, 0x62, 0x65,
    0x20, 0x75, 0x73, 0x65, 0x64, 0x20, 0x62, 0x65, 0x66, 0x6f, 0x72, 0x65,
    0x20, 0x69, 0x6e, 0x69, 0x74, 0x69, 0x61, 0x6c, 0x69, 0x7a, 0x65, 0x64,
    0x00, 0x00, 0x00, 0x00,
};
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
static uint8_t truncation_warning CCM1Q_DATA_AT(truncation_warning) = 5;
static uint8_t record_bytes_18[47] CCM1Q_DATA_AT(record_bytes_18) = {
    0x25, 0x73, 0x74, 0x72, 0x75, 0x6e, 0x63, 0x61, 0x74, 0x69, 0x6f, 0x6e,
    0x20, 0x70, 0x6f, 0x73, 0x73, 0x69, 0x62, 0x6c, 0x65, 0x00, 0x00, 0x03,
    0x25, 0x73, 0x63, 0x61, 0x73, 0x74, 0x69, 0x6e, 0x67, 0x20, 0x74, 0x6f,
    0x20, 0x25, 0x73, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static uint8_t implicit_cast_warning CCM1Q_DATA_AT(implicit_cast_warning) = 4;
static uint8_t record_bytes_20[23] CCM1Q_DATA_AT(record_bytes_20) = {
    0x25, 0x73, 0x63, 0x61, 0x73, 0x74, 0x69, 0x6e, 0x67, 0x20, 0x74, 0x6f,
    0x20, 0x25, 0x73, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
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
static uint8_t str_without_prototype CCM1Q_DATA_AT(str_without_prototype) = 6;
static uint8_t record_bytes_22[31] CCM1Q_DATA_AT(record_bytes_22) = {
    0x27, 0x25, 0x73, 0x27, 0x3a, 0x20, 0x25, 0x73, 0x20, 0x77, 0x69, 0x74,
    0x68, 0x6f, 0x75, 0x74, 0x20, 0x70, 0x72, 0x6f, 0x74, 0x6f, 0x74, 0x79,
    0x70, 0x65, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static char text_invalid_type_for_s[24] CCM1Q_DATA_AT(text_invalid_type_for_s) = "invalid type for '%s'";
static char text_cannot_divide_by_zero[24] CCM1Q_DATA_AT(text_cannot_divide_by_zero) = "cannot divide by zero";
static char text_invalid_types_for_compare[32] CCM1Q_DATA_AT(text_invalid_types_for_compare) = "invalid types for compare";
static char text_comparing_pointer_to_integer[32] CCM1Q_DATA_AT(text_comparing_pointer_to_integer) = "comparing pointer to integer";
static char text_stoo_few_arguments[24] CCM1Q_DATA_AT(text_stoo_few_arguments) = "%stoo few arguments";
static int32_t integer_kind_list CCM1Q_DATA_AT(integer_kind_list) = 2;
static uint8_t record_bytes_24[16] CCM1Q_DATA_AT(record_bytes_24) = {
    0x03, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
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
static int32_t bit_masks_storage CCM1Q_DATA_AT(bit_masks_storage) = 1;
static uint8_t record_bytes_26[124] CCM1Q_DATA_AT(record_bytes_26) = {
    0x02, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00,
    0x10, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00,
    0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00,
    0x00, 0x04, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00,
    0x00, 0x20, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00,
    0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x04, 0x00,
    0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x20, 0x00,
    0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01,
    0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x08,
    0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x40,
    0x00, 0x00, 0x00, 0x80,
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
static uint8_t implicit_int_return_warning CCM1Q_DATA_AT(implicit_int_return_warning) = 0x0f;
static uint8_t record_bytes_28[31] CCM1Q_DATA_AT(record_bytes_28) = {
    0x27, 0x25, 0x73, 0x27, 0x3a, 0x20, 0x72, 0x65, 0x74, 0x75, 0x72, 0x6e,
    0x69, 0x6e, 0x67, 0x20, 0x75, 0x6e, 0x64, 0x65, 0x66, 0x69, 0x6e, 0x65,
    0x64, 0x20, 0x69, 0x6e, 0x74, 0x00, 0x00,
};
static char text_jump_past_initializer[24] CCM1Q_DATA_AT(text_jump_past_initializer) = "jump past initializer";
static char unreachable_case_warning[40] CCM1Q_DATA_AT(unreachable_case_warning) = "\010unreachable case value: %ld (0x%lX)";
static uint8_t no_effect_warning CCM1Q_DATA_AT(no_effect_warning) = 0x0e;
static uint8_t record_bytes_30[15] CCM1Q_DATA_AT(record_bytes_30) = {
    0x6e, 0x6f, 0x20, 0x65, 0x66, 0x66, 0x65, 0x63, 0x74, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
};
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
static char text_this[8] CCM1Q_DATA_AT(text_this) = "this";
static char text_number_of_arguments_to_function_e[44] CCM1Q_DATA_AT(text_number_of_arguments_to_function_e) = "number of arguments to function exceeds %d";
static char text_number_of_candidate_functions_ex[44] CCM1Q_DATA_AT(text_number_of_candidate_functions_ex) = "number of candidate functions exceeds %d";
static char text_cxxcall_local[16] CCM1Q_DATA_AT(text_cxxcall_local) = "cxxcall - local";
static char text_this_0[8] CCM1Q_DATA_AT(text_this_0) = "this";
static char text_no_object_for_member_function[36] CCM1Q_DATA_AT(text_no_object_for_member_function) = "no object for member function '%s'";
static char text_vfcall[8] CCM1Q_DATA_AT(text_vfcall) = "vfcall";
static char text_cxxcall_scope[16] CCM1Q_DATA_AT(text_cxxcall_scope) = "cxxcall - scope";
static char text_no_match_for_function_s[32] CCM1Q_DATA_AT(text_no_match_for_function_s) = "no match for function '%s'";
static char text_file_name_conflict_s[24] CCM1Q_DATA_AT(text_file_name_conflict_s) = "file name conflict '%s'";
static char text_l_or_pragma_invalid_region[32] CCM1Q_DATA_AT(text_l_or_pragma_invalid_region) = "-L or #pragma: invalid region";
static CompilerStream *primary_source_stream CCM1Q_DATA_AT(primary_source_stream) = 0;
static uint8_t suppress_quoted_newline_diagnostic_storage CCM1Q_DATA_AT(suppress_quoted_newline_diagnostic_storage) = 0;
static uint8_t alignment_8[3] CCM1Q_DATA_AT(alignment_8) = {0};
static CompilerStream *options_stream CCM1Q_DATA_AT(options_stream) = 0;
static uint8_t keep_output_flag CCM1Q_DATA_AT(keep_output_flag) = 0;
static uint8_t alignment_10[3] CCM1Q_DATA_AT(alignment_10) = {0};
static uint8_t listing_open CCM1Q_DATA_AT(listing_open) = 0;
static uint8_t alignment_12[3] CCM1Q_DATA_AT(alignment_12) = {0};
static uint8_t output_file_given CCM1Q_DATA_AT(output_file_given) = 0;
static uint8_t alignment_14[3] CCM1Q_DATA_AT(alignment_14) = {0};
static uint32_t ccm1q_active_stream CCM1Q_DATA_AT(ccm1q_active_stream) = 0;
static CompilerStream *final_output CCM1Q_DATA_AT(final_output) = 0;
static uint32_t asm_output CCM1Q_DATA_AT(asm_output) = 0;
static uint8_t ccm1q_output_pending CCM1Q_DATA_AT(ccm1q_output_pending) = 0;
static uint8_t alignment_16[3] CCM1Q_DATA_AT(alignment_16) = {0};
static char *output_file_name CCM1Q_DATA_AT(output_file_name) = 0;
static char *listing_file_name CCM1Q_DATA_AT(listing_file_name) = 0;
static uint32_t total_error_count_storage CCM1Q_DATA_AT(total_error_count_storage) = 0;
static uint32_t reserved_register_mask CCM1Q_DATA_AT(reserved_register_mask) = 0;
static ReservedRegister reserved_register_storage[REGISTER_RESERVATION_LIMIT + 1]
    CCM1Q_DATA_AT(reserved_register_storage) = {{.register_index = -1}};
static int header_line_count_storage CCM1Q_DATA_AT(header_line_count_storage) = 0;
static uint16_t symbol_length_limit CCM1Q_DATA_AT(symbol_length_limit) = 0x00fe;
static uint8_t alignment_18[2] CCM1Q_DATA_AT(alignment_18) = {0};
static uint8_t symbol_length_set CCM1Q_DATA_AT(symbol_length_set) = 0;
static uint8_t alignment_20[7] CCM1Q_DATA_AT(alignment_20) = {0};

/* Standard regions accepted by the section option parser. */
static const char *region_names[REGION_NAME_COUNT + 1] CCM1Q_DATA_AT(region_names) = {
    ref_text_code,
    ref_text_string,
    ref_text_data_0,
    ref_text_ram,
    ref_text_data_const,
    ref_text_init_1,
    ref_text_exit_0,
    ref_text_tags,
    0,
};
static uint8_t third_frame_used CCM1Q_DATA_AT(third_frame_used) = 0;
static uint8_t alignment_22[3] CCM1Q_DATA_AT(alignment_22) = {0};
static uint8_t second_frame_used CCM1Q_DATA_AT(second_frame_used) = 0;
static uint8_t alignment_24[3] CCM1Q_DATA_AT(alignment_24) = {0};
static uint32_t source_file_count_storage CCM1Q_DATA_AT(source_file_count_storage) = 0;
static char *option_cursor_storage CCM1Q_DATA_AT(option_cursor_storage) = 0;
static char text_code[8] CCM1Q_DATA_AT(text_code) = "code";
static char text_string[8] CCM1Q_DATA_AT(text_string) = "string";
static char text_data_0[8] CCM1Q_DATA_AT(text_data_0) = "data";
static char text_ram[4] CCM1Q_DATA_AT(text_ram) = "ram";
static char text_data_const_4[8] CCM1Q_DATA_AT(text_data_const_4) = "const";
static char text_init_1[8] CCM1Q_DATA_AT(text_init_1) = "init";
static char text_exit_0[8] CCM1Q_DATA_AT(text_exit_0) = "exit";
static char text_tags[8] CCM1Q_DATA_AT(text_tags) = "tags";
static char assembly_suffix_text[4] CCM1Q_DATA_AT(assembly_suffix_text) = ".s";
static char standard_stream_name[4] CCM1Q_DATA_AT(standard_stream_name) = "-";
static char text_s_16[4] CCM1Q_DATA_AT(text_s_16) = ".s";
static char standard_output_filename[4] CCM1Q_DATA_AT(standard_output_filename) = "-";
static char ccm1q_source_suffix[4] CCM1Q_DATA_AT(ccm1q_source_suffix) = "src";
static char text_src_0[4] CCM1Q_DATA_AT(text_src_0) = "src";
static char text_usage_s_optfile_source_c[32] CCM1Q_DATA_AT(text_usage_s_optfile_source_c) = "usage: %s optfile source.c ...";
static char text_no_input_file_specified[24] CCM1Q_DATA_AT(text_no_input_file_specified) = "no input file specified";
static char text_cannot_use_o_with_multiple_sour[44] CCM1Q_DATA_AT(text_cannot_use_o_with_multiple_sour) = "cannot use -o with multiple source files";
static char text_more_than_d_r_register_specifi[36] CCM1Q_DATA_AT(text_more_than_d_r_register_specifi) = "more than %d -r register specifiers";
static char text_invalid_register_s_in_r_sp[40] CCM1Q_DATA_AT(text_invalid_register_s_in_r_sp) = "invalid register '%.*s' in -r specifier";
static char text_register_s_already_busy[32] CCM1Q_DATA_AT(text_register_s_already_busy) = "register '%.*s' already busy";
static char text_data_const_6[12] CCM1Q_DATA_AT(text_data_const_6) = "_data_const";
static char text_const_data[12] CCM1Q_DATA_AT(text_const_data) = "_const_data";
static char text_data[8] CCM1Q_DATA_AT(text_data) = "_data";
static char text_data_const_8[8] CCM1Q_DATA_AT(text_data_const_8) = "_const";
static char text_too_many_a_options[20] CCM1Q_DATA_AT(text_too_many_a_options) = "too many -a options";
static char text_source_filename_too_long[28] CCM1Q_DATA_AT(text_source_filename_too_long) = "source filename too long";
static char text_out_of_memory_compile_again_wit[52] CCM1Q_DATA_AT(text_out_of_memory_compile_again_wit) = "Out of memory.  Compile again without the -Q option";
static uint8_t compile_abort_reported CCM1Q_DATA_AT(compile_abort_reported) = 0;
static uint8_t alignment_26[3] CCM1Q_DATA_AT(alignment_26) = {0};
static char text_compile_aborted[16] CCM1Q_DATA_AT(text_compile_aborted) = "compile aborted";
static char text_invalid_pragma_srcpath[24] CCM1Q_DATA_AT(text_invalid_pragma_srcpath) = "invalid #pragma srcpath";
static char text_invalid_pragma_srcfile[24] CCM1Q_DATA_AT(text_invalid_pragma_srcfile) = "invalid #pragma srcfile";
static char text_invalid_pragma_srcdiff[24] CCM1Q_DATA_AT(text_invalid_pragma_srcdiff) = "invalid #pragma srcdiff";
static char text_unable_to_read_s[20] CCM1Q_DATA_AT(text_unable_to_read_s) = "unable to read '%s'";
static uint32_t source_position_depth_storage CCM1Q_DATA_AT(source_position_depth_storage) = 0;
static uint32_t current_source_line_storage CCM1Q_DATA_AT(current_source_line_storage) = 1;
static uint32_t current_character_line_storage CCM1Q_DATA_AT(current_character_line_storage) = 1;
static uint32_t source_at_line_start_storage CCM1Q_DATA_AT(source_at_line_start_storage) = 1;
static char text_src_push[12] CCM1Q_DATA_AT(text_src_push) = "src_push";
static uint32_t listing_stream CCM1Q_DATA_AT(listing_stream) = 0;
static char text_out_align[12] CCM1Q_DATA_AT(text_out_align) = "out_align";
static char text_out_spaces[12] CCM1Q_DATA_AT(text_out_spaces) = "out_spaces";
static char text_out_char[12] CCM1Q_DATA_AT(text_out_char) = "out_char";
static char text_out_token[16] CCM1Q_DATA_AT(text_out_token) = "out_token";
static char text_missing_parenthesis[24] CCM1Q_DATA_AT(text_missing_parenthesis) = "missing parenthesis";
static char text_extra_tokens_on_pragma_line[32] CCM1Q_DATA_AT(text_extra_tokens_on_pragma_line) = "extra tokens on #pragma line";
static char text_invalid_pragma_argument[32] CCM1Q_DATA_AT(text_invalid_pragma_argument) = "invalid #pragma argument";
static char text_invalid_pragma_delimeter[28] CCM1Q_DATA_AT(text_invalid_pragma_delimeter) = "invalid #pragma delimeter";
static char text_pragma_interrupt_not_allowed_i[60] CCM1Q_DATA_AT(text_pragma_interrupt_not_allowed_i) = "\"pragma interrupt\" not allowed inside a class definition";
static char text_pragma_region_not_allowed_insi[48] CCM1Q_DATA_AT(text_pragma_region_not_allowed_insi) = "\"pragma region\" not allowed inside a function";
static char empty_pragma_text[4] CCM1Q_DATA_AT(empty_pragma_text) = {0};
static char text_numeric_token_overflows_buffer[36] CCM1Q_DATA_AT(text_numeric_token_overflows_buffer) = "numeric token overflows buffer";
static uint32_t token_storage_pool_handle CCM1Q_DATA_AT(token_storage_pool_handle) = 0;
static uint32_t symbol_pool CCM1Q_DATA_AT(symbol_pool) = 0;
static uint32_t node_pool CCM1Q_DATA_AT(node_pool) = 0;
static uint32_t type_part_pool CCM1Q_DATA_AT(type_part_pool) = 0;
static uint32_t block_part_pool CCM1Q_DATA_AT(block_part_pool) = 0;
static uint32_t saved_token_pool CCM1Q_DATA_AT(saved_token_pool) = 0;
static uint32_t action_part_pool CCM1Q_DATA_AT(action_part_pool) = 0;
static uint32_t predecessor_pool CCM1Q_DATA_AT(predecessor_pool) = 0;
static uint32_t pool CCM1Q_DATA_AT(pool) = 0;
static uint32_t loop_pool CCM1Q_DATA_AT(loop_pool) = 0;
static uint32_t member_pool CCM1Q_DATA_AT(member_pool) = 0;
static uint32_t bitmap_pool_storage CCM1Q_DATA_AT(bitmap_pool_storage) = 0;
static uint32_t ccm_owner_pool CCM1Q_DATA_AT(ccm_owner_pool) = 0;
static uint32_t object_reference_pool CCM1Q_DATA_AT(object_reference_pool) = 0;
static uint32_t tail_merge_pool CCM1Q_DATA_AT(tail_merge_pool) = 0;
static uint32_t assignment_pool CCM1Q_DATA_AT(assignment_pool) = 0;

/* Initial allocator pool configuration. */
static SdsVirtualPoolOptions default_pool_options[17] CCM1Q_DATA_AT(default_pool_options) = {
    { .block_size = 1024, .buffers_per_set = 2, .set_count = 4 },
    { .block_size = 1024, .buffers_per_set = 2, .set_count = 32 },
    { .block_size = 1024, .buffers_per_set = 2, .set_count = 32 },
    { .block_size = 512, .buffers_per_set = 2, .set_count = 2 },
    { .block_size = 1024, .buffers_per_set = 2, .set_count = 8 },
    { .block_size = 512, .buffers_per_set = 2, .set_count = 2 },
    { .block_size = 1024, .buffers_per_set = 2, .set_count = 8 },
    { .block_size = 256, .buffers_per_set = 2, .set_count = 2 },
    { .block_size = 256, .buffers_per_set = 2, .set_count = 4 },
    { .block_size = 1024, .buffers_per_set = 2, .set_count = 4 },
    { .block_size = 2048, .buffers_per_set = 2, .set_count = 16 },
    { .block_size = 256, .buffers_per_set = 2, .set_count = 4 },
    { .block_size = 256, .buffers_per_set = 2, .set_count = 4 },
    { .block_size = 1024, .buffers_per_set = 2, .set_count = 4 },
    { .block_size = 1024, .buffers_per_set = 2, .set_count = 4 },
    { .block_size = 1024, .buffers_per_set = 2, .set_count = 2 },
    {0},
};
static uint8_t storage_4[2] CCM1Q_DATA_AT(storage_4) = {0};

/* Fixed allocation used when minimum memory is requested. */
static SdsVirtualPoolOptions fixed_pool_options[17] CCM1Q_DATA_AT(fixed_pool_options) = {
    { .block_size = 1024, .buffers_per_set = 2, .set_count = 2 },
    { .block_size = 256, .buffers_per_set = 2, .set_count = 2 },
    { .block_size = 128, .buffers_per_set = 2, .set_count = 2 },
    { .block_size = 256, .buffers_per_set = 2, .set_count = 2 },
    { .block_size = 512, .buffers_per_set = 2, .set_count = 2 },
    { .block_size = 256, .buffers_per_set = 2, .set_count = 2 },
    { .block_size = 256, .buffers_per_set = 2, .set_count = 2 },
    { .block_size = 256, .buffers_per_set = 2, .set_count = 2 },
    { .block_size = 256, .buffers_per_set = 2, .set_count = 2 },
    { .block_size = 1024, .buffers_per_set = 2, .set_count = 2 },
    { .block_size = 2048, .buffers_per_set = 2, .set_count = 2 },
    { .block_size = 128, .buffers_per_set = 2, .set_count = 2 },
    { .block_size = 128, .buffers_per_set = 2, .set_count = 2 },
    { .block_size = 256, .buffers_per_set = 2, .set_count = 2 },
    { .block_size = 256, .buffers_per_set = 2, .set_count = 2 },
    { .block_size = 256, .buffers_per_set = 2, .set_count = 2 },
    {0},
};
static uint8_t storage_6[2] CCM1Q_DATA_AT(storage_6) = {0};
static char text_too_many_definitions[24] CCM1Q_DATA_AT(text_too_many_definitions) = "too many definitions";
static char text_virtual_space_real_size_in_bytes[40] CCM1Q_DATA_AT(text_virtual_space_real_size_in_bytes) = "Virtual Space    Real size in bytes\n";
static char text_storage[40] CCM1Q_DATA_AT(text_storage) = "=============    ==================\n";
static char text_v_tokens_ld[24] CCM1Q_DATA_AT(text_v_tokens_ld) = "v_tokens         %ld\n";
static char text_v_syms_ld[24] CCM1Q_DATA_AT(text_v_syms_ld) = "v_syms           %ld\n";
static char text_v_enode_ld[24] CCM1Q_DATA_AT(text_v_enode_ld) = "v_enode          %ld\n";
static char text_v_typev_ld[24] CCM1Q_DATA_AT(text_v_typev_ld) = "v_typev          %ld\n";
static char text_v_block_ld[24] CCM1Q_DATA_AT(text_v_block_ld) = "v_block          %ld\n";
static char text_v_func_ld[24] CCM1Q_DATA_AT(text_v_func_ld) = "v_func           %ld\n";
static char text_v_action_ld[24] CCM1Q_DATA_AT(text_v_action_ld) = "v_action         %ld\n";
static char text_v_preds_ld[24] CCM1Q_DATA_AT(text_v_preds_ld) = "v_preds          %ld\n";
static char text_v_index_ld[24] CCM1Q_DATA_AT(text_v_index_ld) = "v_index          %ld\n";
static char text_v_assigns_ld[24] CCM1Q_DATA_AT(text_v_assigns_ld) = "v_assigns        %ld\n";
static char text_v_bvchunk_ld[24] CCM1Q_DATA_AT(text_v_bvchunk_ld) = "v_bvchunk        %ld\n";
static char text_v_loop_ld[24] CCM1Q_DATA_AT(text_v_loop_ld) = "v_loop           %ld\n";
static char text_v_members_ld[24] CCM1Q_DATA_AT(text_v_members_ld) = "v_members        %ld\n";
static char text_v_objects_ld[24] CCM1Q_DATA_AT(text_v_objects_ld) = "v_objects        %ld\n";
static char text_v_objrefs_ld[24] CCM1Q_DATA_AT(text_v_objrefs_ld) = "v_objrefs        %ld\n";
static char text_v_tmrg_ld[24] CCM1Q_DATA_AT(text_v_tmrg_ld) = "v_tmrg           %ld\n";
static uint8_t names_to_save CCM1Q_DATA_AT(names_to_save) = 1;
static uint8_t alignment_28[3] CCM1Q_DATA_AT(alignment_28) = {0};
static uint32_t scanned_token CCM1Q_DATA_AT(scanned_token) = 0;
static uint32_t include_stack CCM1Q_DATA_AT(include_stack) = 0;
static uint32_t listing_stack CCM1Q_DATA_AT(listing_stack) = 0;
static uint32_t presumed_name_depth CCM1Q_DATA_AT(presumed_name_depth) = 0;
static uint8_t alignment_30[4] CCM1Q_DATA_AT(alignment_30) = {0};
static char presumed_file_name_storage[SOURCE_NAME_STORAGE] CCM1Q_DATA_AT(presumed_file_name_storage) = {0};
static char source_file_name_storage[SOURCE_NAME_STORAGE] CCM1Q_DATA_AT(source_file_name_storage) = {0};
static char srcpath_directory CCM1Q_DATA_AT(srcpath_directory) = 0;
static uint8_t storage_8[1027] CCM1Q_DATA_AT(storage_8) = {0};
static uint32_t listing_line_offset CCM1Q_DATA_AT(listing_line_offset) = 0;
static uint32_t listing_last_line CCM1Q_DATA_AT(listing_last_line) = 0;
static uint32_t source_listing_stream CCM1Q_DATA_AT(source_listing_stream) = 0;
static uint8_t source_listing_open CCM1Q_DATA_AT(source_listing_open) = 0;
static uint8_t alignment_32[3] CCM1Q_DATA_AT(alignment_32) = {0};
static uint8_t copy_source_spacing CCM1Q_DATA_AT(copy_source_spacing) = 0;
static uint8_t alignment_34[3] CCM1Q_DATA_AT(alignment_34) = {0};
static uint8_t copy_source_comments CCM1Q_DATA_AT(copy_source_comments) = 0;
static uint8_t alignment_36[3] CCM1Q_DATA_AT(alignment_36) = {0};
static uint8_t scanning_header_name CCM1Q_DATA_AT(scanning_header_name) = 0;
static uint8_t alignment_38[3] CCM1Q_DATA_AT(alignment_38) = {0};
static PragmaDirective pragma_dispatch_table[] CCM1Q_DATA_AT(pragma_dispatch_table) = {
    { ref_pragma_spelling_srcpath, ref_pragma_srcpath },
    { ref_pragma_spelling_srcfile, ref_pragma_srcfile },
    { ref_pragma_spelling_srcdiff, ref_pragma_srcdiff },
    { ref_pragma_spelling_interrupt, ref_parse_pragma_interrupt },
    { ref_pragma_spelling_maxalign, ref_pragma_maxalign },
    { ref_pragma_spelling_noreturn, ref_parse_pragma_noreturn },
    { ref_pragma_spelling_region, ref_pragma_region_name },
    { ref_pragma_spelling_function, ref_parse_pragma_function },
    { ref_pragma_spelling_stack_cleanup, ref_parse_pragma_stack_cleanup },
    { ref_pragma_spelling_switch, ref_parse_pragma_switch },
    { ref_pragma_spelling_asm_symbols, ref_parse_pragma_asm_symbols },
    { ref_pragma_spelling_minalign, ref_pragma_minalign },
    { 0, 0 }
};
/* The final entry ends the scan without an extra length parameter. */
static ScannerKeyword keyword_storage[] CCM1Q_DATA_AT(keyword_storage) = {
    { ref_keyword_auto, TOKEN_KEYWORD_AUTO, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_break, TOKEN_KEYWORD_BREAK, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_case, TOKEN_KEYWORD_CASE, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_char, TOKEN_KEYWORD_CHAR, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_const, TOKEN_KEYWORD_CONST, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_continue, TOKEN_KEYWORD_CONTINUE, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_default, TOKEN_KEYWORD_DEFAULT, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_do, TOKEN_KEYWORD_DO, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_double, TOKEN_KEYWORD_DOUBLE, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_else, TOKEN_KEYWORD_ELSE, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_enum, TOKEN_KEYWORD_ENUM, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_extern, TOKEN_KEYWORD_EXTERN, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_float, TOKEN_KEYWORD_FLOAT, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_for, TOKEN_KEYWORD_FOR, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_goto, TOKEN_KEYWORD_GOTO, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_if, TOKEN_KEYWORD_IF, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_int, TOKEN_KEYWORD_INT, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_long, TOKEN_KEYWORD_LONG, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_register, TOKEN_KEYWORD_REGISTER, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_return, TOKEN_KEYWORD_RETURN, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_short, TOKEN_KEYWORD_SHORT, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_signed, TOKEN_KEYWORD_SIGNED, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_sizeof, TOKEN_KEYWORD_SIZEOF, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_static, TOKEN_KEYWORD_STATIC, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_struct, TOKEN_KEYWORD_STRUCT, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_switch, TOKEN_KEYWORD_SWITCH, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_typedef, TOKEN_KEYWORD_TYPEDEF, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_union, TOKEN_KEYWORD_UNION, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_unsigned, TOKEN_KEYWORD_UNSIGNED, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_void, TOKEN_KEYWORD_VOID, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_volatile, TOKEN_KEYWORD_VOLATILE, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_while, TOKEN_KEYWORD_WHILE, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_asm, TOKEN_KEYWORD_ASM, KEYWORD_C_EXTENSION | KEYWORD_CXX, 0 },
    { ref_keyword_catch, TOKEN_KEYWORD_CATCH, KEYWORD_CXX, 0 },
    { ref_keyword_class, TOKEN_KEYWORD_CLASS, KEYWORD_CXX, 0 },
    { ref_keyword_delete, TOKEN_KEYWORD_DELETE, KEYWORD_CXX, 0 },
    { ref_keyword_friend, TOKEN_KEYWORD_FRIEND, KEYWORD_CXX, 0 },
    { ref_keyword_inline, TOKEN_KEYWORD_INLINE, KEYWORD_CXX, 0 },
    { ref_keyword_new, TOKEN_KEYWORD_NEW, KEYWORD_CXX, 0 },
    { ref_keyword_operator, TOKEN_KEYWORD_OPERATOR, KEYWORD_CXX, 0 },
    { ref_keyword_private, TOKEN_KEYWORD_PRIVATE, KEYWORD_CXX, 0 },
    { ref_keyword_protected, TOKEN_KEYWORD_PROTECTED, KEYWORD_CXX, 0 },
    { ref_keyword_public, TOKEN_KEYWORD_PUBLIC, KEYWORD_CXX, 0 },
    { ref_keyword_template, TOKEN_KEYWORD_TEMPLATE, KEYWORD_CXX, 0 },
    { ref_keyword_this, TOKEN_KEYWORD_THIS, KEYWORD_CXX, 0 },
    { ref_keyword_throw, TOKEN_KEYWORD_THROW, KEYWORD_CXX, 0 },
    { ref_keyword_try, TOKEN_KEYWORD_TRY, KEYWORD_CXX, 0 },
    { ref_keyword_virtual, TOKEN_KEYWORD_VIRTUAL, KEYWORD_CXX, 0 },
    { 0, TOKEN_NONE, 0, 0 },
};
static char pragma_spelling_srcpath[8] CCM1Q_DATA_AT(pragma_spelling_srcpath) = "srcpath";
static char pragma_spelling_srcfile[8] CCM1Q_DATA_AT(pragma_spelling_srcfile) = "srcfile";
static char pragma_spelling_srcdiff[8] CCM1Q_DATA_AT(pragma_spelling_srcdiff) = "srcdiff";
static char pragma_spelling_interrupt[12] CCM1Q_DATA_AT(pragma_spelling_interrupt) = "interrupt";
static char pragma_spelling_maxalign[12] CCM1Q_DATA_AT(pragma_spelling_maxalign) = "maxalign";
static char pragma_spelling_noreturn[12] CCM1Q_DATA_AT(pragma_spelling_noreturn) = "noreturn";
static char pragma_spelling_region[8] CCM1Q_DATA_AT(pragma_spelling_region) = "region";
static char pragma_spelling_function[12] CCM1Q_DATA_AT(pragma_spelling_function) = "function";
static char pragma_spelling_stack_cleanup[16] CCM1Q_DATA_AT(pragma_spelling_stack_cleanup) = "stack_cleanup";
static char pragma_spelling_switch[8] CCM1Q_DATA_AT(pragma_spelling_switch) = "switch";
static char pragma_spelling_asm_symbols[12] CCM1Q_DATA_AT(pragma_spelling_asm_symbols) = "asm_symbols";
static char pragma_spelling_minalign[12] CCM1Q_DATA_AT(pragma_spelling_minalign) = "minalign";
static char keyword_spelling_auto[8] CCM1Q_DATA_AT(keyword_spelling_auto) = "auto";
static char keyword_spelling_break[8] CCM1Q_DATA_AT(keyword_spelling_break) = "break";
static char keyword_spelling_case[8] CCM1Q_DATA_AT(keyword_spelling_case) = "case";
static char keyword_spelling_char[8] CCM1Q_DATA_AT(keyword_spelling_char) = "char";
static char keyword_spelling_const[8] CCM1Q_DATA_AT(keyword_spelling_const) = "const";
static char keyword_spelling_continue[12] CCM1Q_DATA_AT(keyword_spelling_continue) = "continue";
static char keyword_spelling_default[8] CCM1Q_DATA_AT(keyword_spelling_default) = "default";
static char keyword_spelling_do[4] CCM1Q_DATA_AT(keyword_spelling_do) = "do";
static char keyword_spelling_double[8] CCM1Q_DATA_AT(keyword_spelling_double) = "double";
static char keyword_spelling_else[8] CCM1Q_DATA_AT(keyword_spelling_else) = "else";
static char keyword_spelling_enum[8] CCM1Q_DATA_AT(keyword_spelling_enum) = "enum";
static char keyword_spelling_extern[8] CCM1Q_DATA_AT(keyword_spelling_extern) = "extern";
static char keyword_spelling_float[8] CCM1Q_DATA_AT(keyword_spelling_float) = "float";
static char keyword_spelling_for[4] CCM1Q_DATA_AT(keyword_spelling_for) = "for";
static char keyword_spelling_goto[8] CCM1Q_DATA_AT(keyword_spelling_goto) = "goto";
static char keyword_spelling_if[4] CCM1Q_DATA_AT(keyword_spelling_if) = "if";
static char keyword_spelling_int[4] CCM1Q_DATA_AT(keyword_spelling_int) = "int";
static char keyword_spelling_long[8] CCM1Q_DATA_AT(keyword_spelling_long) = "long";
static char keyword_spelling_register[12] CCM1Q_DATA_AT(keyword_spelling_register) = "register";
static char keyword_spelling_return[8] CCM1Q_DATA_AT(keyword_spelling_return) = "return";
static char keyword_spelling_short[8] CCM1Q_DATA_AT(keyword_spelling_short) = "short";
static char keyword_spelling_signed[8] CCM1Q_DATA_AT(keyword_spelling_signed) = "signed";
static char keyword_spelling_sizeof[8] CCM1Q_DATA_AT(keyword_spelling_sizeof) = "sizeof";
static char keyword_spelling_static[8] CCM1Q_DATA_AT(keyword_spelling_static) = "static";
static char keyword_spelling_struct[8] CCM1Q_DATA_AT(keyword_spelling_struct) = "struct";
static char keyword_spelling_switch[8] CCM1Q_DATA_AT(keyword_spelling_switch) = "switch";
static char keyword_spelling_typedef[8] CCM1Q_DATA_AT(keyword_spelling_typedef) = "typedef";
static char keyword_spelling_union[8] CCM1Q_DATA_AT(keyword_spelling_union) = "union";
static char keyword_spelling_unsigned[12] CCM1Q_DATA_AT(keyword_spelling_unsigned) = "unsigned";
static char keyword_spelling_void[8] CCM1Q_DATA_AT(keyword_spelling_void) = "void";
static char keyword_spelling_volatile[12] CCM1Q_DATA_AT(keyword_spelling_volatile) = "volatile";
static char keyword_spelling_while[8] CCM1Q_DATA_AT(keyword_spelling_while) = "while";
static char keyword_spelling_asm[4] CCM1Q_DATA_AT(keyword_spelling_asm) = "asm";
static char keyword_spelling_catch[8] CCM1Q_DATA_AT(keyword_spelling_catch) = "catch";
static char keyword_spelling_class[8] CCM1Q_DATA_AT(keyword_spelling_class) = "class";
static char keyword_spelling_delete[8] CCM1Q_DATA_AT(keyword_spelling_delete) = "delete";
static char keyword_spelling_friend[8] CCM1Q_DATA_AT(keyword_spelling_friend) = "friend";
static char keyword_spelling_inline[8] CCM1Q_DATA_AT(keyword_spelling_inline) = "inline";
static char keyword_spelling_new[4] CCM1Q_DATA_AT(keyword_spelling_new) = "new";
static char keyword_spelling_operator[12] CCM1Q_DATA_AT(keyword_spelling_operator) = "operator";
static char keyword_spelling_private[8] CCM1Q_DATA_AT(keyword_spelling_private) = "private";
static char keyword_spelling_protected[12] CCM1Q_DATA_AT(keyword_spelling_protected) = "protected";
static char keyword_spelling_public[8] CCM1Q_DATA_AT(keyword_spelling_public) = "public";
static char keyword_spelling_template[12] CCM1Q_DATA_AT(keyword_spelling_template) = "template";
static char keyword_spelling_this[8] CCM1Q_DATA_AT(keyword_spelling_this) = "this";
static char keyword_spelling_throw[8] CCM1Q_DATA_AT(keyword_spelling_throw) = "throw";
static char keyword_spelling_try[4] CCM1Q_DATA_AT(keyword_spelling_try) = "try";
static char keyword_spelling_virtual[8] CCM1Q_DATA_AT(keyword_spelling_virtual) = "virtual";
static char text_pragma[8] CCM1Q_DATA_AT(text_pragma) = "pragma";
static char text_line[8] CCM1Q_DATA_AT(text_line) = "line";
static char text_ignored_pragma[16] CCM1Q_DATA_AT(text_ignored_pragma) = "\nignored pragma";
static char text_filename_too_long[20] CCM1Q_DATA_AT(text_filename_too_long) = "filename too long";
static char text_invalid_line_directive[24] CCM1Q_DATA_AT(text_invalid_line_directive) = "Invalid #line directive";
static char text_ungettok[12] CCM1Q_DATA_AT(text_ungettok) = "ungettok";
static char text_took_lu_milliseconds[28] CCM1Q_DATA_AT(text_took_lu_milliseconds) = " - took %lu milliseconds\n";
static char text_vptr[8] CCM1Q_DATA_AT(text_vptr) = ":vptr";
static char text_ivbp[8] CCM1Q_DATA_AT(text_ivbp) = ":ivbp";
static char text_vbst[8] CCM1Q_DATA_AT(text_vbst) = ":vbst";
static char text_vbas[8] CCM1Q_DATA_AT(text_vbas) = ":vbas";
static char text_vboa[8] CCM1Q_DATA_AT(text_vboa) = ":vboa";
static char text_vtbl[8] CCM1Q_DATA_AT(text_vtbl) = ":vtbl";
static char text_ctor[8] CCM1Q_DATA_AT(text_ctor) = ":ctor";
static char text_dtor[8] CCM1Q_DATA_AT(text_dtor) = ":dtor";
static char text_s_specified_as_base_class_mor[48] CCM1Q_DATA_AT(text_s_specified_as_base_class_mor) = "'%s' specified as base class more than once";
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
static char text_r_1[4] CCM1Q_DATA_AT(text_r_1) = "_r_";
static char text_stk_2[12] CCM1Q_DATA_AT(text_stk_2) = "\t.STK\t+2\n";
static char text_fmovem_x[12] CCM1Q_DATA_AT(text_fmovem_x) = "\tFMOVEM.X ";
static char text_a7[8] CCM1Q_DATA_AT(text_a7) = ",-(A7)\n";
static char text_movem_l[12] CCM1Q_DATA_AT(text_movem_l) = "\tMOVEM.L\t";
static char text_a7_2[8] CCM1Q_DATA_AT(text_a7_2) = ",-(A7)\n";
static char text_fmovem_x_2[12] CCM1Q_DATA_AT(text_fmovem_x_2) = "\tFMOVEM.X ";
static char text_a7_4[8] CCM1Q_DATA_AT(text_a7_4) = ",-(A7)\n";
static char text_s_s_s[8] CCM1Q_DATA_AT(text_s_s_s) = "%s%s%s\n";
static char text_s_s_s4[12] CCM1Q_DATA_AT(text_s_s_s4) = "%s%s%s4\n";
static char text_move_w_d0_s_s[20] CCM1Q_DATA_AT(text_move_w_d0_s_s) = "\tMOVE.W\tD0,%s%s\n";
static char text_link[8] CCM1Q_DATA_AT(text_link) = "\tLINK";
static char frame_internal_label_prefix[4] CCM1Q_DATA_AT(frame_internal_label_prefix) = ".L";
static char text_a6[8] CCM1Q_DATA_AT(text_a6) = "\tA6,#";
static char text_move_l_a6_a7_move_l_a7_a6[32] CCM1Q_DATA_AT(text_move_l_a6_a7_move_l_a7_a6) = "\tMOVE.L\tA6,-(A7)\n\tMOVE.L\tA7,A6\n";
static char text_data_998[12] CCM1Q_DATA_AT(text_data_998) = "_998\t=\t%%\n";
static char text_subq_l_s_a7[16] CCM1Q_DATA_AT(text_subq_l_s_a7) = "\tSUBQ.L\t#%s,A7\n";
static char text_lea_s_a7_a7[20] CCM1Q_DATA_AT(text_lea_s_a7_a7) = "\tLEA\t-%s(A7),A7\n";
static char text_sub_l_s_a7[16] CCM1Q_DATA_AT(text_sub_l_s_a7) = "\tSUB.L\t#%s,A7\n";
static char text_data_999[12] CCM1Q_DATA_AT(text_data_999) = "_999\t=\t%%\n";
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
static char text_dc_l[8] CCM1Q_DATA_AT(text_dc_l) = "DC.L";
static char text_dc_w[8] CCM1Q_DATA_AT(text_dc_w) = "DC.W";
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
static uint8_t shift_cost_rows[648] CCM1Q_DATA_AT(shift_cost_rows) = {
    0xff, 0xff, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x02, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00,
    0x03, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00,
    0x07, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00,
    0x0d, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00,
    0x03, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x03, 0x03, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x02, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00,
    0x03, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00,
    0x05, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00,
    0x0d, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00,
    0x03, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x03, 0x03, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x02, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00,
    0x04, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00,
    0x05, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00,
    0x0d, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00,
    0x03, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x24, 0x00, 0x00, 0x00,
    0x05, 0x00, 0x00, 0x00, 0x1c, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00,
    0x24, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x1c, 0x00, 0x00, 0x00,
    0x08, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00,
    0x20, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0xba, 0x00, 0x00, 0x00,
    0x05, 0x00, 0x00, 0x00, 0x7b, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00,
    0xc0, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x81, 0x00, 0x00, 0x00,
    0x08, 0x00, 0x00, 0x00, 0x24, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00,
    0x1c, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00, 0x00,
    0x05, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x04, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x10, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00,
    0x18, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00,
    0x04, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x41, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x41, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00,
    0x18, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00,
    0x04, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00,
    0x24, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x1c, 0x00, 0x00, 0x00,
    0x0a, 0x00, 0x00, 0x00, 0x24, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00,
    0x1c, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x24, 0x00, 0x00, 0x00,
    0x07, 0x00, 0x00, 0x00, 0x1c, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00,
    0x20, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00,
};
static uint8_t coefficients[8] CCM1Q_DATA_AT(coefficients) = { 0x06, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00 };
static uint32_t operand_cost_by_class_storage[35] CCM1Q_DATA_AT(operand_cost_by_class_storage) = {
    2, 9, 2, 9, 2, 0x0000000b, 2, 0x0000001a,
    2, 0x0000001a, 4, 0x00000015, 4, 0x00000019, 0, 0,
    2, 9, 2, 9, 2, 0x0000000b, 2, 0x0000001a,
    2, 0x0000001a, 4, 0x00000015, 4, 0x00000019, 0, 0,
    4, 8, 4,
};
static uint32_t branch_size_mode CCM1Q_DATA_AT(branch_size_mode) = 4;
static uint8_t record_bytes_32[16] CCM1Q_DATA_AT(record_bytes_32) = {
    0x04, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
    0x04, 0x00, 0x00, 0x00,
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
static char byte_table_9 CCM1Q_DATA_AT(byte_table_9) = 2;
static uint8_t alignment_40[7] CCM1Q_DATA_AT(alignment_40) = {0};
static const void * link_addresses_9[2] CCM1Q_DATA_AT(link_addresses_9) = { ref_data_record_bytes, ref_data_slot_17 };
static uint8_t record_bytes_34[8] CCM1Q_DATA_AT(record_bytes_34) = { 0x43, 0x2b, 0x2b, 0x00, 0x43, 0x00, 0x00, 0x00 };
static char text_invalid_type_name_s_before[36] CCM1Q_DATA_AT(text_invalid_type_name_s_before) = "invalid type name '%s' before ::";
static char text_constructor_destructor_must_be_f[40] CCM1Q_DATA_AT(text_constructor_destructor_must_be_f) = "constructor/destructor must be function";
static char text_constructor_destructor_cannot_ha[48] CCM1Q_DATA_AT(text_constructor_destructor_cannot_ha) = "constructor/destructor cannot have return type";
static char text_illegal_use_of_complement_operat[36] CCM1Q_DATA_AT(text_illegal_use_of_complement_operat) = "illegal use of complement operator";
static char text_undefined_member_s[24] CCM1Q_DATA_AT(text_undefined_member_s) = "undefined member '%s'";
static char text_this_1[8] CCM1Q_DATA_AT(text_this_1) = "this";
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
static uint8_t alignment_42[4] CCM1Q_DATA_AT(alignment_42) = {0};
static char cxx_simple_cast_tokens CCM1Q_DATA_AT(cxx_simple_cast_tokens) = 0x45;
static char text_jnrsvw[15] CCM1Q_DATA_AT(text_jnrsvw) = "JNRSVW^_";
static char cxx_simple_cast_type_kinds CCM1Q_DATA_AT(cxx_simple_cast_type_kinds) = 0x12;
static uint8_t record_bytes_36[15] CCM1Q_DATA_AT(record_bytes_36) = {
    0x07, 0x06, 0x14, 0x15, 0x13, 0x04, 0x24, 0x01, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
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
static char text_this_6[8] CCM1Q_DATA_AT(text_this_6) = "this";
static char text_this_7[12] CCM1Q_DATA_AT(text_this_7) = "this";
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
static uint8_t unused_value_warning CCM1Q_DATA_AT(unused_value_warning) = 0x14;
static uint8_t record_bytes_38[43] CCM1Q_DATA_AT(record_bytes_38) = {
    0x27, 0x25, 0x73, 0x27, 0x20, 0x69, 0x73, 0x20, 0x61, 0x73, 0x73, 0x69,
    0x67, 0x6e, 0x65, 0x64, 0x20, 0x61, 0x20, 0x76, 0x61, 0x6c, 0x75, 0x65,
    0x20, 0x74, 0x68, 0x61, 0x74, 0x20, 0x69, 0x73, 0x20, 0x6e, 0x6f, 0x74,
    0x20, 0x75, 0x73, 0x65, 0x64, 0x00, 0x00,
};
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
static uint8_t alignment_44[3] CCM1Q_DATA_AT(alignment_44) = {0};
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
static char text_this_8[8] CCM1Q_DATA_AT(text_this_8) = "this";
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
static char text_specified_tmptr_multiple_but_t_2[64] CCM1Q_DATA_AT(text_specified_tmptr_multiple_but_t_2) = "specified -Tmptr=multiple but -Tmptr=virtual needed for '%s'";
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
static uint8_t unreachable_code_warning CCM1Q_DATA_AT(unreachable_code_warning) = 0x13;
static uint8_t record_bytes_40[31] CCM1Q_DATA_AT(record_bytes_40) = {
    0x75, 0x6e, 0x72, 0x65, 0x61, 0x63, 0x68, 0x61, 0x62, 0x6c, 0x65, 0x20,
    0x63, 0x6f, 0x64, 0x65, 0x20, 0x72, 0x65, 0x6d, 0x6f, 0x76, 0x65, 0x64,
    0x25, 0x73, 0x00, 0x00, 0x00, 0x00, 0x00,
};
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
static char text_mismatch_at_var_index_d_v1_d_v[44] CCM1Q_DATA_AT(text_mismatch_at_var_index_d_v1_d_v) = "\tmismatch at var_index %d:  v1=%d  v2=%d\n";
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
static uint8_t missing_return_warning CCM1Q_DATA_AT(missing_return_warning) = 0x10;
static uint8_t record_bytes_42[39] CCM1Q_DATA_AT(record_bytes_42) = {
    0x27, 0x25, 0x73, 0x27, 0x3a, 0x20, 0x6e, 0x6f, 0x20, 0x66, 0x69, 0x6e,
    0x61, 0x6c, 0x20, 0x72, 0x65, 0x74, 0x75, 0x72, 0x6e, 0x20, 0x73, 0x74,
    0x61, 0x74, 0x65, 0x6d, 0x65, 0x6e, 0x74, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
};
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
static char byte_table_11 CCM1Q_DATA_AT(byte_table_11) = 0x30;
static char a12345678[11] CCM1Q_DATA_AT(a12345678) = "12345678";
static char byte_table_13 CCM1Q_DATA_AT(byte_table_13) = 0x30;
static char a12345678_0[11] CCM1Q_DATA_AT(a12345678_0) = "12345678";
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
static char text_sym_to_objn[12] CCM1Q_DATA_AT(text_sym_to_objn) = "sym_to_objn";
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
static char text_main_2[8] CCM1Q_DATA_AT(text_main_2) = "main";
static char text_definition_4[12] CCM1Q_DATA_AT(text_definition_4) = "definition";
static char text_main_3[8] CCM1Q_DATA_AT(text_main_3) = "main";
static char text_definition_6[12] CCM1Q_DATA_AT(text_definition_6) = "definition";
static char text_function_definition_not_same_as_d_2[44] CCM1Q_DATA_AT(text_function_definition_not_same_as_d_2) = "function definition not same as declaration";
static char text_function_called_before_defined_a[44] CCM1Q_DATA_AT(text_function_called_before_defined_a) = "function called before defined as inline";
static char text_illegal_reference_to_auto_variab[40] CCM1Q_DATA_AT(text_illegal_reference_to_auto_variab) = "illegal reference to auto variable '%s'";
static char text_no_return_value_at_closing_brace_2[36] CCM1Q_DATA_AT(text_no_return_value_at_closing_brace_2) = "no return value at closing brace";
static char text_cxxinlf[8] CCM1Q_DATA_AT(text_cxxinlf) = "cxxinlf";
static char text_cxxinlf_2[8] CCM1Q_DATA_AT(text_cxxinlf_2) = "cxxinlf";
static uint8_t str_inline_used_before_definition CCM1Q_DATA_AT(str_inline_used_before_definition) = 0x1c;
static uint8_t record_bytes_44[47] CCM1Q_DATA_AT(record_bytes_44) = {
    0x69, 0x6e, 0x6c, 0x69, 0x6e, 0x65, 0x20, 0x66, 0x75, 0x6e, 0x63, 0x74,
    0x69, 0x6f, 0x6e, 0x20, 0x27, 0x25, 0x73, 0x27, 0x20, 0x75, 0x73, 0x65,
    0x64, 0x20, 0x62, 0x65, 0x66, 0x6f, 0x72, 0x65, 0x20, 0x64, 0x65, 0x66,
    0x69, 0x6e, 0x69, 0x74, 0x69, 0x6f, 0x6e, 0x00, 0x00, 0x00, 0x00,
};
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
static uint8_t storage_10[4] CCM1Q_DATA_AT(storage_10) = {0};
static char text_data_20s_4d_s[16] CCM1Q_DATA_AT(text_data_20s_4d_s) = "%20s: %4d: %s\n";
static char text_remove_lives[16] CCM1Q_DATA_AT(text_remove_lives) = "remove_lives";
static char text_is_mem_exit[12] CCM1Q_DATA_AT(text_is_mem_exit) = "is_mem_exit";
static char text_is_mem_exit_2[16] CCM1Q_DATA_AT(text_is_mem_exit_2) = "is_mem_exit-2";
static uint8_t asm_symbol_open CCM1Q_DATA_AT(asm_symbol_open) = 0x7b;
static uint8_t alignment_46[3] CCM1Q_DATA_AT(alignment_46) = {0};
static uint8_t asm_symbol_escape CCM1Q_DATA_AT(asm_symbol_escape) = 0x5c;
static uint8_t alignment_48[3] CCM1Q_DATA_AT(alignment_48) = {0};
static uint8_t asm_symbol_close CCM1Q_DATA_AT(asm_symbol_close) = 0x7d;
static uint8_t alignment_50[3] CCM1Q_DATA_AT(alignment_50) = {0};
static uint8_t name_list_kept CCM1Q_DATA_AT(name_list_kept) = 0;
static uint8_t alignment_52[3] CCM1Q_DATA_AT(alignment_52) = {0};
static uint32_t temporaries_count CCM1Q_DATA_AT(temporaries_count) = 0;
static char text_called[8] CCM1Q_DATA_AT(text_called) = "called";
static char text_calling[8] CCM1Q_DATA_AT(text_calling) = "calling";
static char default_asm_symbol_delimiters[4] CCM1Q_DATA_AT(default_asm_symbol_delimiters) = "{}\\";
static char text_doreg[8] CCM1Q_DATA_AT(text_doreg) = "doreg";
static char anonymous_source_label_name_storage[4] CCM1Q_DATA_AT(anonymous_source_label_name_storage) = {0};
static char anonymous_valued_label_name_storage[4] CCM1Q_DATA_AT(anonymous_valued_label_name_storage) = {0};
static char byte_table_15 CCM1Q_DATA_AT(byte_table_15) = 0x30;
static char a12345678_1[11] CCM1Q_DATA_AT(a12345678_1) = "12345678";
static char byte_table_17 CCM1Q_DATA_AT(byte_table_17) = 0x30;
static char a12345678_2[11] CCM1Q_DATA_AT(a12345678_2) = "12345678";
static char byte_table_19 CCM1Q_DATA_AT(byte_table_19) = 0x30;
static char a12345678_3[11] CCM1Q_DATA_AT(a12345678_3) = "12345678";
static char byte_table_21 CCM1Q_DATA_AT(byte_table_21) = 0x30;
static char a12345678_4[11] CCM1Q_DATA_AT(a12345678_4) = "12345678";
static char a0_3[4] CCM1Q_DATA_AT(a0_3) = "0\n";
static char a0_4[4] CCM1Q_DATA_AT(a0_4) = "]0\n";
static char text_missing_c[16] CCM1Q_DATA_AT(text_missing_c) = "missing '%c'";
static char text_frame_off[12] CCM1Q_DATA_AT(text_frame_off) = "frame_off";
static char text_t_d[8] CCM1Q_DATA_AT(text_t_d) = "_t_%d";
static char text_mkinter[8] CCM1Q_DATA_AT(text_mkinter) = "mkinter";
static char text_loop_invariants[20] CCM1Q_DATA_AT(text_loop_invariants) = "Loop Invariants:\n";
static char text_ran_out_of_loop_re[48] CCM1Q_DATA_AT(text_ran_out_of_loop_re) = "\033ran out of loop resources for function '%s'";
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
static uint32_t state_14 CCM1Q_DATA_AT(state_14) = 0;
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
static uint8_t alignment_54[3] CCM1Q_DATA_AT(alignment_54) = {0};
static char text_invalid_member_name_expression[32] CCM1Q_DATA_AT(text_invalid_member_name_expression) = "invalid member name expression";
static char text_cxxfbcl[8] CCM1Q_DATA_AT(text_cxxfbcl) = "cxxfbcl";
static char text_cxxmbcl[8] CCM1Q_DATA_AT(text_cxxmbcl) = "cxxmbcl";
static char text_cannot_convert_member_pointer_of[56] CCM1Q_DATA_AT(text_cannot_convert_member_pointer_of) = "cannot convert member pointer of type '%s' to type '%s'";
static char text_sincompatible_function_pointers_2[36] CCM1Q_DATA_AT(text_sincompatible_function_pointers_2) = "%sincompatible function pointers";
static const void * cxx_member_pointer_field_names CCM1Q_DATA_AT(cxx_member_pointer_field_names) = ref_a_faddr;
static const void * link_addresses_11[2] CCM1Q_DATA_AT(link_addresses_11) = { ref_a_memoff, ref_a_vbpoff };
static char text_faddr[8] CCM1Q_DATA_AT(text_faddr) = "faddr";
static char text_memoff[8] CCM1Q_DATA_AT(text_memoff) = "memoff";
static char text_vbpoff[8] CCM1Q_DATA_AT(text_vbpoff) = "vbpoff";
static char text_specified_tmptr_single_but_tmp_8[60] CCM1Q_DATA_AT(text_specified_tmptr_single_but_tmp_8) = "specified -Tmptr=single but -Tmptr=virtual needed for '%s'";
static char text_specified_tmptr_single_but_tmp_10[60] CCM1Q_DATA_AT(text_specified_tmptr_single_but_tmp_10) = "specified -Tmptr=single but -Tmptr=multiple needed for '%s'";
static char text_specified_tmptr_multiple_but_t_4[64] CCM1Q_DATA_AT(text_specified_tmptr_multiple_but_t_4) = "specified -Tmptr=multiple but -Tmptr=virtual needed for '%s'";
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
static char state_16[4] CCM1Q_DATA_AT(state_16) = {0};
static char definition_index_separator[4] CCM1Q_DATA_AT(definition_index_separator) = ",";
static char text_s_ld[8] CCM1Q_DATA_AT(text_s_ld) = "%s%ld";
static char indexed_action_object_end[4] CCM1Q_DATA_AT(indexed_action_object_end) = "\n";
static char text_ambiguous_conversions_from_class[40] CCM1Q_DATA_AT(text_ambiguous_conversions_from_class) = "ambiguous conversions from class '%s'";
static char text_operator_conversion_ambiguity_fo[48] CCM1Q_DATA_AT(text_operator_conversion_ambiguity_fo) = "operator/conversion ambiguity for class '%s'";
static char text_invalid_operator_function_type[32] CCM1Q_DATA_AT(text_invalid_operator_function_type) = "invalid operator function type";
static char text_wrong_number_of_arguments_for_op[40] CCM1Q_DATA_AT(text_wrong_number_of_arguments_for_op) = "wrong number of arguments for operator";
static char text_conversion_operator_cannot_retur[44] CCM1Q_DATA_AT(text_conversion_operator_cannot_retur) = "conversion operator cannot return function";
static char text_member_operator_function_cannot_b[44] CCM1Q_DATA_AT(text_member_operator_function_cannot_b) = "member operator function cannot be 'static'";
static char text_class_argument_required_for_glob[44] CCM1Q_DATA_AT(text_class_argument_required_for_glob) = "class argument required for global operator";
static char text_conversion_operator_must_be_memb[44] CCM1Q_DATA_AT(text_conversion_operator_must_be_memb) = "conversion operator must be member function";
static char text_return_type_for_operator_new_mus[48] CCM1Q_DATA_AT(text_return_type_for_operator_new_mus) = "return type for operator new must be 'void *'";
static char text_first_argument_to_operator_new_m[48] CCM1Q_DATA_AT(text_first_argument_to_operator_new_m) = "first argument to operator new must be integral";
static char text_return_type_for_operator_delete_m[48] CCM1Q_DATA_AT(text_return_type_for_operator_delete_m) = "return type for operator delete must be 'void'";
static char text_first_argument_to_operator_delet[52] CCM1Q_DATA_AT(text_first_argument_to_operator_delet) = "first argument to operator delete must be 'void *'";
static char text_operator_delete_cannot_be_overlo[40] CCM1Q_DATA_AT(text_operator_delete_cannot_be_overlo) = "operator delete cannot be overloaded";
static char text_operator_delete_takes_exactly_o[48] CCM1Q_DATA_AT(text_operator_delete_takes_exactly_o) = "::operator delete takes exactly one argument";
static char text_second_argument_to_operator_dele[52] CCM1Q_DATA_AT(text_second_argument_to_operator_dele) = "second argument to operator delete must be integral";
static char text_operator_delete_can_have_at_most[48] CCM1Q_DATA_AT(text_operator_delete_can_have_at_most) = "operator delete can have at most two arguments";
static char text_second_argument_for_operat[52] CCM1Q_DATA_AT(text_second_argument_for_operat) = "second argument for ++/-- operator must be 'int'";
static char text_s_must_be_member_function[32] CCM1Q_DATA_AT(text_s_must_be_member_function) = "'%s' must be member function";
static char text_invalid_return_type_for_operato[40] CCM1Q_DATA_AT(text_invalid_return_type_for_operato) = "invalid return type for 'operator->'";
static char text_operator_3[12] CCM1Q_DATA_AT(text_operator_3) = "operator\077";
static char text_s_must_be_member_function_2[32] CCM1Q_DATA_AT(text_s_must_be_member_function_2) = "'%s' must be member function";
static char text_docnvop[8] CCM1Q_DATA_AT(text_docnvop) = "docnvop";
static char str_cxx_operator_new[8] CCM1Q_DATA_AT(str_cxx_operator_new) = " new";
static char str_cxx_operator_delete[8] CCM1Q_DATA_AT(str_cxx_operator_delete) = " delete";
static char str_cxx_operator_plus[4] CCM1Q_DATA_AT(str_cxx_operator_plus) = "+";
static char str_cxx_operator_minus[4] CCM1Q_DATA_AT(str_cxx_operator_minus) = "-";
static char str_cxx_operator_multiply[4] CCM1Q_DATA_AT(str_cxx_operator_multiply) = "*";
static char str_cxx_operator_divide[4] CCM1Q_DATA_AT(str_cxx_operator_divide) = "/";
static char str_cxx_operator_remainder[4] CCM1Q_DATA_AT(str_cxx_operator_remainder) = "%";
static char str_cxx_operator_xor[4] CCM1Q_DATA_AT(str_cxx_operator_xor) = "^";
static char str_cxx_operator_and[4] CCM1Q_DATA_AT(str_cxx_operator_and) = "&";
static char str_cxx_operator_or[4] CCM1Q_DATA_AT(str_cxx_operator_or) = "|";
static char str_cxx_operator_complement[4] CCM1Q_DATA_AT(str_cxx_operator_complement) = "~";
static char str_cxx_operator_logical_not[4] CCM1Q_DATA_AT(str_cxx_operator_logical_not) = "!";
static char str_cxx_operator_assign[4] CCM1Q_DATA_AT(str_cxx_operator_assign) = "=";
static char str_cxx_operator_less_than[4] CCM1Q_DATA_AT(str_cxx_operator_less_than) = "<";
static char str_cxx_operator_greater_than[4] CCM1Q_DATA_AT(str_cxx_operator_greater_than) = ">";
static char str_cxx_operator_add_assign[4] CCM1Q_DATA_AT(str_cxx_operator_add_assign) = "+=";
static char str_cxx_operator_subtract_assign[4] CCM1Q_DATA_AT(str_cxx_operator_subtract_assign) = "-=";
static char str_cxx_operator_multiply_assign[4] CCM1Q_DATA_AT(str_cxx_operator_multiply_assign) = "*=";
static char str_cxx_operator_divide_assign[4] CCM1Q_DATA_AT(str_cxx_operator_divide_assign) = "/=";
static char str_cxx_operator_remainder_assign[4] CCM1Q_DATA_AT(str_cxx_operator_remainder_assign) = "%=";
static char str_cxx_operator_xor_assign[4] CCM1Q_DATA_AT(str_cxx_operator_xor_assign) = "^=";
static char str_cxx_operator_and_assign[4] CCM1Q_DATA_AT(str_cxx_operator_and_assign) = "&=";
static char str_cxx_operator_or_assign[4] CCM1Q_DATA_AT(str_cxx_operator_or_assign) = "|=";
static char str_cxx_operator_left_shift[4] CCM1Q_DATA_AT(str_cxx_operator_left_shift) = "<<";
static char str_cxx_operator_right_shift[4] CCM1Q_DATA_AT(str_cxx_operator_right_shift) = ">>";
static char str_cxx_operator_right_shift_assign[4] CCM1Q_DATA_AT(str_cxx_operator_right_shift_assign) = ">>=";
static char str_cxx_operator_left_shift_assign[4] CCM1Q_DATA_AT(str_cxx_operator_left_shift_assign) = "<<=";
static char str_cxx_operator_equal[4] CCM1Q_DATA_AT(str_cxx_operator_equal) = "==";
static char str_cxx_operator_not_equal[4] CCM1Q_DATA_AT(str_cxx_operator_not_equal) = "!=";
static char str_cxx_operator_less_equal[4] CCM1Q_DATA_AT(str_cxx_operator_less_equal) = "<=";
static char str_cxx_operator_greater_equal[4] CCM1Q_DATA_AT(str_cxx_operator_greater_equal) = ">=";
static char str_cxx_operator_logical_and[4] CCM1Q_DATA_AT(str_cxx_operator_logical_and) = "&&";
static char str_cxx_operator_logical_or[4] CCM1Q_DATA_AT(str_cxx_operator_logical_or) = "||";
static char str_cxx_operator_increment[4] CCM1Q_DATA_AT(str_cxx_operator_increment) = "++";
static char str_cxx_operator_decrement[4] CCM1Q_DATA_AT(str_cxx_operator_decrement) = "--";
static char str_cxx_operator_comma[4] CCM1Q_DATA_AT(str_cxx_operator_comma) = ",";
static char str_cxx_operator_arrow[4] CCM1Q_DATA_AT(str_cxx_operator_arrow) = "->";
static char str_cxx_operator_arrow_star[4] CCM1Q_DATA_AT(str_cxx_operator_arrow_star) = "->*";
static char str_cxx_operator_call[4] CCM1Q_DATA_AT(str_cxx_operator_call) = "()";
static char str_cxx_operator_subscript[4] CCM1Q_DATA_AT(str_cxx_operator_subscript) = "[]";
static char str_cxx_operator_conversion_prefix[12] CCM1Q_DATA_AT(str_cxx_operator_conversion_prefix) = "operator ";
static char text_opname[8] CCM1Q_DATA_AT(text_opname) = "opname";
static char str_cxx_operator_prefix[12] CCM1Q_DATA_AT(str_cxx_operator_prefix) = "operator";
static char str_cxx_conversion_pointer[4] CCM1Q_DATA_AT(str_cxx_conversion_pointer) = "*";
static char str_cxx_conversion_pointer_owner_empty[4] CCM1Q_DATA_AT(str_cxx_conversion_pointer_owner_empty) = {0};
static char str_cxx_conversion_reference[4] CCM1Q_DATA_AT(str_cxx_conversion_reference) = "&";
static char str_cxx_conversion_reference_owner_empty[4] CCM1Q_DATA_AT(str_cxx_conversion_reference_owner_empty) = {0};
static char str_cxx_conversion_member_pointer[4] CCM1Q_DATA_AT(str_cxx_conversion_member_pointer) = "::*";
static char str_cxx_conversion_array_group_open[4] CCM1Q_DATA_AT(str_cxx_conversion_array_group_open) = "(";
static char str_cxx_conversion_array_group_close[4] CCM1Q_DATA_AT(str_cxx_conversion_array_group_close) = ")";
static char str_cxx_conversion_function_group_open[4] CCM1Q_DATA_AT(str_cxx_conversion_function_group_open) = "(";
static char str_cxx_conversion_function_group_close[4] CCM1Q_DATA_AT(str_cxx_conversion_function_group_close) = ")";
static char str_cxx_conversion_member_prefix_separator[4] CCM1Q_DATA_AT(str_cxx_conversion_member_prefix_separator) = ":";
static char str_cxx_conversion_pointer_const[4] CCM1Q_DATA_AT(str_cxx_conversion_pointer_const) = "c";
static char str_cxx_conversion_pointer_volatile[4] CCM1Q_DATA_AT(str_cxx_conversion_pointer_volatile) = "v";
static char str_cxx_conversion_parameter_separator[4] CCM1Q_DATA_AT(str_cxx_conversion_parameter_separator) = ",";
static char str_cxx_conversion_parameter_list_close[4] CCM1Q_DATA_AT(str_cxx_conversion_parameter_list_close) = ")";

/* Built-in type spellings used by the C++ name encoder. */
static const char * cxx_base_type_spellings[9] CCM1Q_DATA_AT(cxx_base_type_spellings) = {
    ref_string,
    ref_text_void_0,
    ref_text_char_0,
    ref_text_data_short,
    ref_text_int_0,
    ref_text_long_0,
    ref_text_data_float,
    ref_text_data_double,
    ref_text_long_double,
};
static uint8_t storage_12[4] CCM1Q_DATA_AT(storage_12) = {0};
static char text_void_0[8] CCM1Q_DATA_AT(text_void_0) = "void";
static char text_char_0[8] CCM1Q_DATA_AT(text_char_0) = "char";
static char text_data_short[8] CCM1Q_DATA_AT(text_data_short) = "short";
static char text_int_0[4] CCM1Q_DATA_AT(text_int_0) = "int";
static char text_long_0[8] CCM1Q_DATA_AT(text_long_0) = "long";
static char text_data_float[8] CCM1Q_DATA_AT(text_data_float) = "float";
static char text_data_double[8] CCM1Q_DATA_AT(text_data_double) = "double";
static char text_long_double[12] CCM1Q_DATA_AT(text_long_double) = "long:double";
static char text_data_const_10[8] CCM1Q_DATA_AT(text_data_const_10) = "const:";
static char text_data_volatile_4[12] CCM1Q_DATA_AT(text_data_volatile_4) = "volatile:";
static char text_data_signed[8] CCM1Q_DATA_AT(text_data_signed) = "signed:";
static char text_data_unsigned_4[12] CCM1Q_DATA_AT(text_data_unsigned_4) = "unsigned:";
static char text_conversion_operator_name_exceeds[48] CCM1Q_DATA_AT(text_conversion_operator_name_exceeds) = "conversion operator name exceeds 255 characters";
static uint8_t storage_14[4] CCM1Q_DATA_AT(storage_14) = {0};
static char left_operand_template[3] CCM1Q_DATA_AT(left_operand_template) = "$l";
static uint8_t record_bytes_46[9] CCM1Q_DATA_AT(record_bytes_46) = { 0x00, 0x24, 0x72, 0x00, 0x00, 0x24, 0x30, 0x00, 0x00 };
static char a0_s[5] CCM1Q_DATA_AT(a0_s) = "$0:s";
static uint8_t storage_16[3] CCM1Q_DATA_AT(storage_16) = {0};
static char text_l_z[8] CCM1Q_DATA_AT(text_l_z) = "($l:z)+";
static char text_l_z_2[8] CCM1Q_DATA_AT(text_l_z_2) = "-($l:z)";
static uint8_t register_supplementary_forms_storage[576] CCM1Q_DATA_AT(register_supplementary_forms_storage) = {
    0xfc, 0x00, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xfc, 0x00, 0x00, 0x00, 0x00, 0x0a, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xfc, 0x00, 0x00, 0x00, 0x00, 0x0a, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xfc, 0x00, 0x00, 0x00, 0x00, 0x0a, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xfc, 0x00, 0x00, 0x00, 0x00, 0x0a, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xfc, 0x00, 0x00, 0x00, 0x00, 0x0a, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xfc, 0x00, 0x00, 0x00, 0x00, 0x0a, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xfc, 0x00, 0x00, 0x00, 0x00, 0x0a, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x0c, 0x30, 0x00, 0x00, 0x0a, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x0c, 0x30, 0x00, 0x00, 0x0a, 0x09, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x0c, 0x30, 0x00, 0x00, 0x0a, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x0c, 0x30, 0x00, 0x00, 0x0a, 0x0b, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x0c, 0x30, 0x00, 0x00, 0x0a, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x0c, 0x30, 0x00, 0x00, 0x0a, 0x0d, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x0c, 0x30, 0x00, 0x00, 0x0a, 0x0e, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x0c, 0x30, 0x00, 0x00, 0x0a, 0x0f, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x03, 0x00, 0x00, 0x00, 0x0a, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x03, 0x00, 0x00, 0x00, 0x0a, 0x11, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x03, 0x00, 0x00, 0x00, 0x0a, 0x12, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x03, 0x00, 0x00, 0x00, 0x0a, 0x13, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x03, 0x00, 0x00, 0x00, 0x0a, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x03, 0x00, 0x00, 0x00, 0x0a, 0x15, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x03, 0x00, 0x00, 0x00, 0x0a, 0x16, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x03, 0x00, 0x00, 0x00, 0x0a, 0x17, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static SdsInstructionRule register_supplementary_forms[] CCM1Q_DATA_AT(register_supplementary_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, 0, 0,
         0, 0, 0),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, 1, 0,
         0, 0, 0),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, 2, 0,
         0, 0, 0),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, 3, 0,
         0, 0, 0),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, 4, 0,
         0, 0, 0),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, 5, 0,
         0, 0, 0),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, 6, 0,
         0, 0, 0),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, 7, 0,
         0, 0, 0),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, 8, 0,
         0, 0, 0),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, 9, 0,
         0, 0, 0),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, 10, 0,
         0, 0, 0),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, 11, 0,
         0, 0, 0),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, 12, 0,
         0, 0, 0),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, 13, 0,
         0, 0, 0),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, 14, 0,
         0, 0, 0),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, 15, 0,
         0, 0, 0),
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, 16, 0,
         0, 0, 0),
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, 17, 0,
         0, 0, 0),
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, 18, 0,
         0, 0, 0),
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, 19, 0,
         0, 0, 0),
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, 20, 0,
         0, 0, 0),
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, 21, 0,
         0, 0, 0),
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, 22, 0,
         0, 0, 0),
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REGISTER, 23, 0,
         0, 0, 0),
};
static SdsInstructionRule *register_integers_and_pointers_operand_rules_2_table[] CCM1Q_DATA_AT(register_integers_and_pointers_operand_rules_2_table) = {
    &rule_operand_register_form,
    0
};
static SdsInstructionRule *register_integers_and_pointers_operand_rules_3_table[] CCM1Q_DATA_AT(register_integers_and_pointers_operand_rules_3_table) = {
    &rule_operand_register_form_2,
    0
};
static SdsInstructionRule *register_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(register_integers_and_pointers_operand_rules_table) = {
    &rule_operand_register_form,
    &rule_operand_register_form_2,
    &rule_operand_register_form_3,
    &rule_operand_register_form_4,
    &rule_operand_register_form_5,
    &rule_operand_register_form_6,
    &rule_operand_register_form_7,
    &rule_operand_register_form_8,
    0
};
static uint8_t register_integers_and_pointers_operand_rules_table_alignment[4] CCM1Q_DATA_AT(register_integers_and_pointers_operand_rules_table_alignment) = {0};
static SdsInstructionRule *register_word_or_long_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(register_word_or_long_integers_and_pointers_operand_rules_table) = {
    &rule_operand_register_form_9,
    &rule_operand_register_form_10,
    &rule_operand_register_form_11,
    &rule_operand_register_form_12,
    &rule_operand_register_form_13,
    &rule_operand_register_form_14,
    &rule_operand_register_form_15,
    &rule_operand_register_form_16,
    0
};
static uint8_t register_word_or_long_integers_and_pointers_operand_rules_table_alignment[4] CCM1Q_DATA_AT(register_word_or_long_integers_and_pointers_operand_rules_table_alignment) = {0};
static const void * link_address CCM1Q_DATA_AT(link_address) = ref_data_slot_33;
static uint8_t alignment_56[4] CCM1Q_DATA_AT(alignment_56) = {0};
static SdsInstructionRule *register_operand_supplementary_table[] CCM1Q_DATA_AT(register_operand_supplementary_table) = {
    &rule_register_supplementary_forms_choice_17,
    &rule_register_supplementary_forms_choice_18,
    &rule_register_supplementary_forms_choice_19,
    &rule_register_supplementary_forms_choice_20,
    &rule_register_supplementary_forms_choice_21,
    &rule_register_supplementary_forms_choice_22,
    &rule_register_supplementary_forms_choice_23,
    &rule_register_supplementary_forms_choice_24,
    0
};
static uint8_t register_operand_supplementary_table_padding[4] CCM1Q_DATA_AT(register_operand_supplementary_table_padding) = {0};
static SdsInstructionRule delegate_byte_integers_forms[] CCM1Q_DATA_AT(delegate_byte_integers_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SIGNED_BYTE, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_UNSIGNED_BYTE, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *delegate_byte_integers_operand_rules_table[] CCM1Q_DATA_AT(delegate_byte_integers_operand_rules_table) = {
    &rule_delegate_byte_integers_forms_choice_1,
    0
};
static SdsInstructionRule *delegate_signed_byte_operand_rules_table[] CCM1Q_DATA_AT(delegate_signed_byte_operand_rules_table) = {
    &rule_delegate_byte_integers_forms_choice_2,
    0
};
static SdsInstructionRule *delegate_unsigned_byte_operand_rules_table[] CCM1Q_DATA_AT(delegate_unsigned_byte_operand_rules_table) = {
    &rule_delegate_byte_integers_forms_choice_3,
    0
};
static SdsInstructionRule delegate_words_and_pointers_forms[] CCM1Q_DATA_AT(delegate_words_and_pointers_forms) = {
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_UNSIGNED_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *delegate_words_and_pointers_operand_rules_2_table[] CCM1Q_DATA_AT(delegate_words_and_pointers_operand_rules_2_table) = {
    &rule_delegate_words_and_pointers_forms_choice_1,
    0
};
static SdsInstructionRule *delegate_signed_word_operand_rules_2_table[] CCM1Q_DATA_AT(delegate_signed_word_operand_rules_2_table) = {
    &rule_delegate_words_and_pointers_forms_choice_2,
    0
};
static SdsInstructionRule *delegate_unsigned_words_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(delegate_unsigned_words_and_pointers_operand_rules_table) = {
    &rule_delegate_words_and_pointers_forms_choice_3,
    0
};
static SdsInstructionRule delegate_longs_and_pointers_forms[] CCM1Q_DATA_AT(delegate_longs_and_pointers_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SIGNED_LONG, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_UNSIGNED_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *delegate_longs_and_pointers_operand_rules_3_table[] CCM1Q_DATA_AT(delegate_longs_and_pointers_operand_rules_3_table) = {
    &rule_delegate_longs_and_pointers_forms_choice_1,
    0
};
static SdsInstructionRule *delegate_signed_long_operand_rules_3_table[] CCM1Q_DATA_AT(delegate_signed_long_operand_rules_3_table) = {
    &rule_delegate_longs_and_pointers_forms_choice_2,
    0
};
static SdsInstructionRule *delegate_unsigned_longs_and_pointers_operand_rules_3_table[] CCM1Q_DATA_AT(delegate_unsigned_longs_and_pointers_operand_rules_3_table) = {
    &rule_delegate_longs_and_pointers_forms_choice_3,
    0
};
static uint8_t record_bytes_48[8] CCM1Q_DATA_AT(record_bytes_48) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_3 CCM1Q_DATA_AT(link_address_3) = ref_data_register_integers_and_pointers_operand_rules_2_table;
static uint8_t alignment_58[4] CCM1Q_DATA_AT(alignment_58) = {0};
static const void * link_address_5 CCM1Q_DATA_AT(link_address_5) = ref_left_operand_template;
static uint8_t alignment_60[4] CCM1Q_DATA_AT(alignment_60) = {0};
static SdsInstructionRule delegate_signed_integers_forms[] CCM1Q_DATA_AT(delegate_signed_integers_forms) = {
    RULE(M68K_CLASSES_SIGNED_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_integers_and_pointers_operand_rules_2, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_UNSIGNED_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_integers_and_pointers_operand_rules_2, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_integers_and_pointers_operand_rules_2, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SIGNED_BYTE, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_integers_and_pointers_operand_rules_2, 0, ref_left_operand_template),
    RULE(M68K_CLASS_UNSIGNED_BYTE, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_integers_and_pointers_operand_rules_2, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_integers_and_pointers_operand_rules_2, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_UNSIGNED_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_integers_and_pointers_operand_rules_2, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SIGNED_LONG, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_integers_and_pointers_operand_rules_2, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_UNSIGNED_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_integers_and_pointers_operand_rules_2, 0, ref_left_operand_template),
};
static const void * link_address_7 CCM1Q_DATA_AT(link_address_7) = ref_data_record_bytes_3;
static uint8_t alignment_62[4] CCM1Q_DATA_AT(alignment_62) = {0};
static SdsInstructionRule *delegate_signed_integers_operand_rules_table[] CCM1Q_DATA_AT(delegate_signed_integers_operand_rules_table) = {
    &rule_delegate_signed_integers_forms_choice_1,
    0
};
static SdsInstructionRule *delegate_unsigned_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(delegate_unsigned_integers_and_pointers_operand_rules_table) = {
    &rule_delegate_signed_integers_forms_choice_2,
    0
};
static SdsInstructionRule *delegate_longs_and_pointers_operand_rules_5_table[] CCM1Q_DATA_AT(delegate_longs_and_pointers_operand_rules_5_table) = {
    &rule_delegate_signed_integers_forms_choice_3,
    0
};
static SdsInstructionRule *operand_delegate_rules[] CCM1Q_DATA_AT(operand_delegate_rules) = {
    &rule_delegate_signed_integers_forms_choice_4,
    0
};
static SdsInstructionRule *operand_delegate_rules_2[] CCM1Q_DATA_AT(operand_delegate_rules_2) = {
    &rule_delegate_signed_integers_forms_choice_5,
    0
};
static SdsInstructionRule *operand_delegate_rules_3[] CCM1Q_DATA_AT(operand_delegate_rules_3) = {
    &rule_delegate_signed_integers_forms_choice_6,
    0
};
static SdsInstructionRule *operand_delegate_rules_4[] CCM1Q_DATA_AT(operand_delegate_rules_4) = {
    &rule_delegate_signed_integers_forms_choice_7,
    0
};
static SdsInstructionRule *delegate_signed_long_operand_rules_table[] CCM1Q_DATA_AT(delegate_signed_long_operand_rules_table) = {
    &rule_delegate_signed_integers_forms_choice_8,
    0
};
static SdsInstructionRule *delegate_unsigned_longs_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(delegate_unsigned_longs_and_pointers_operand_rules_table) = {
    &rule_delegate_signed_integers_forms_choice_9,
    0
};
static SdsInstructionRule delegate_longs_and_pointers_forms_2[] CCM1Q_DATA_AT(delegate_longs_and_pointers_forms_2) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_integers_and_pointers_operand_rules_3, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SIGNED_LONG, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_integers_and_pointers_operand_rules_3, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_UNSIGNED_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_integers_and_pointers_operand_rules_3, 0, ref_left_operand_template),
};
static SdsInstructionRule *delegate_longs_and_pointers_operand_rules_6_table[] CCM1Q_DATA_AT(delegate_longs_and_pointers_operand_rules_6_table) = {
    &rule_delegate_longs_and_pointers_forms_2_choice_1,
    0
};
static SdsInstructionRule *delegate_signed_long_operand_rules_2_table[] CCM1Q_DATA_AT(delegate_signed_long_operand_rules_2_table) = {
    &rule_delegate_longs_and_pointers_forms_2_choice_2,
    0
};
static SdsInstructionRule *delegate_unsigned_longs_and_pointers_operand_rules_2_table[] CCM1Q_DATA_AT(delegate_unsigned_longs_and_pointers_operand_rules_2_table) = {
    &rule_delegate_longs_and_pointers_forms_2_choice_3,
    0
};
static SdsInstructionRule delegate_words_and_pointers_forms_2[] CCM1Q_DATA_AT(delegate_words_and_pointers_forms_2) = {
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *delegate_words_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(delegate_words_and_pointers_operand_rules_table) = {
    &rule_delegate_words_and_pointers_forms_2_choice_1,
    0
};
static SdsInstructionRule delegate_longs_and_pointers_forms_3[] CCM1Q_DATA_AT(delegate_longs_and_pointers_forms_3) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *delegate_longs_and_pointers_operand_rules_2_table[] CCM1Q_DATA_AT(delegate_longs_and_pointers_operand_rules_2_table) = {
    &rule_delegate_longs_and_pointers_forms_3,
    0
};
static SdsInstructionRule *operand_register_rules[] CCM1Q_DATA_AT(operand_register_rules) = {
    &rule_operand_register_form_9,
    &rule_operand_register_form_10,
    0
};
static uint8_t operand_register_rules_alignment[4] CCM1Q_DATA_AT(operand_register_rules_alignment) = {0};
static SdsInstructionRule *register_word_or_long_integers_and_pointers_operand_rules_2_table[] CCM1Q_DATA_AT(register_word_or_long_integers_and_pointers_operand_rules_2_table) = {
    &rule_operand_register_form_15,
    0
};
static SdsInstructionRule *delegate_byte_integers_operand_rules_2_table[] CCM1Q_DATA_AT(delegate_byte_integers_operand_rules_2_table) = {
    &rule_delegate_byte_integers_forms_choice_1,
    0
};
static SdsInstructionRule *delegate_signed_word_operand_rules_table[] CCM1Q_DATA_AT(delegate_signed_word_operand_rules_table) = {
    &rule_delegate_words_and_pointers_forms_choice_2,
    &rule_delegate_words_and_pointers_forms_2_choice_2,
    0
};
static uint8_t delegate_signed_word_operand_rules_table_alignment[4] CCM1Q_DATA_AT(delegate_signed_word_operand_rules_table_alignment) = {0};
static SdsInstructionRule *delegate_words_and_pointers_operand_rules_4_table[] CCM1Q_DATA_AT(delegate_words_and_pointers_operand_rules_4_table) = {
    &rule_delegate_words_and_pointers_forms_choice_1,
    &rule_delegate_words_and_pointers_forms_2_choice_1,
    0
};
static uint8_t delegate_words_and_pointers_operand_rules_4_table_alignment[4] CCM1Q_DATA_AT(delegate_words_and_pointers_operand_rules_4_table_alignment) = {0};
static SdsInstructionRule *delegate_operand_supplementary_table[] CCM1Q_DATA_AT(delegate_operand_supplementary_table) = {
    &rule_delegate_longs_and_pointers_forms_choice_1,
    &rule_delegate_longs_and_pointers_forms_3,
    0
};
static uint8_t delegate_supplementary_forms_17_padding[4] CCM1Q_DATA_AT(delegate_supplementary_forms_17_padding) = {0};
static SdsInstructionRule delegate_supplementary_forms_17[] CCM1Q_DATA_AT(delegate_supplementary_forms_17) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_operand_supplementary_table_2, 0, ref_left_operand_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_operand_supplementary_table_2, 0, ref_left_operand_template),
};
static SdsInstructionRule *delegate_operand_supplementary_table_9[] CCM1Q_DATA_AT(delegate_operand_supplementary_table_9) = {
    &rule_delegate_supplementary_forms_17_choice_1,
    0
};
static SdsInstructionRule *delegate_operand_supplementary_table_10[] CCM1Q_DATA_AT(delegate_operand_supplementary_table_10) = {
    &rule_delegate_supplementary_forms_17_choice_2,
    0
};
static SdsInstructionRule *result_rule_override_operand_rules_table[] CCM1Q_DATA_AT(result_rule_override_operand_rules_table) = {
    &rule_operand_register_form_10,
    0
};
static SdsInstructionRule convert_or_delegate_longs_and_pointers_forms[] CCM1Q_DATA_AT(convert_or_delegate_longs_and_pointers_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         delegate_signed_word_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         delegate_signed_word_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *convert_or_delegate_longs_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(convert_or_delegate_longs_and_pointers_operand_rules_table) = {
    &rule_convert_or_delegate_longs_and_pointers_forms_choice_1,
    &rule_convert_or_delegate_longs_and_pointers_forms_choice_2,
    0
};
static uint8_t convert_or_delegate_longs_and_pointers_operand_rules_table_alignment[4] CCM1Q_DATA_AT(convert_or_delegate_longs_and_pointers_operand_rules_table_alignment) = {0};
static uint8_t record_bytes_50[16] CCM1Q_DATA_AT(record_bytes_50) = {
    0xc0, 0x08, 0x20, 0x00, 0x00, 0x0e, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_9 CCM1Q_DATA_AT(link_address_9) = ref_data_storage;
static uint8_t alignment_64[4] CCM1Q_DATA_AT(alignment_64) = {0};
static uint8_t record_bytes_52[16] CCM1Q_DATA_AT(record_bytes_52) = {
    0xc0, 0x08, 0x20, 0x00, 0x00, 0x0e, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_11 CCM1Q_DATA_AT(link_address_11) = ref_data_storage;
static uint8_t record_bytes_54[20] CCM1Q_DATA_AT(record_bytes_54) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0e, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_13 CCM1Q_DATA_AT(link_address_13) = ref_data_storage;
static uint8_t record_bytes_56[20] CCM1Q_DATA_AT(record_bytes_56) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0e, 0x01, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_15 CCM1Q_DATA_AT(link_address_15) = ref_data_storage;
static uint8_t record_bytes_58[20] CCM1Q_DATA_AT(record_bytes_58) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x0e, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_17 CCM1Q_DATA_AT(link_address_17) = ref_data_storage;
static uint8_t record_bytes_60[20] CCM1Q_DATA_AT(record_bytes_60) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x0e, 0x01, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_19 CCM1Q_DATA_AT(link_address_19) = ref_data_storage;
static uint8_t alignment_66[4] CCM1Q_DATA_AT(alignment_66) = {0};
static SdsInstructionRule no_value_word_or_long_integers_and_pointers_forms[] CCM1Q_DATA_AT(no_value_word_or_long_integers_and_pointers_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_NO_VALUE, 0, 0,
         0, 0, empty_template_2),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_NO_VALUE, 1, 0,
         0, 0, empty_template_2),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_NO_VALUE, 2, 0,
         0, 0, empty_template_2),
};
static const void * link_address_21 CCM1Q_DATA_AT(link_address_21) = ref_data_record_bytes_5;
static uint8_t alignment_68[4] CCM1Q_DATA_AT(alignment_68) = {0};
static const void * link_address_23 CCM1Q_DATA_AT(link_address_23) = ref_data_record_bytes_7;
static uint8_t alignment_70[4] CCM1Q_DATA_AT(alignment_70) = {0};
static const void * link_address_25 CCM1Q_DATA_AT(link_address_25) = ref_data_slot_51;
static uint8_t alignment_72[4] CCM1Q_DATA_AT(alignment_72) = {0};
static const void * link_address_27 CCM1Q_DATA_AT(link_address_27) = ref_data_slot_53;
static uint8_t storage_18[4] CCM1Q_DATA_AT(storage_18) = {0};
static const void * link_address_29 CCM1Q_DATA_AT(link_address_29) = ref_data_slot_55;
static uint8_t alignment_74[4] CCM1Q_DATA_AT(alignment_74) = {0};
static const void * link_address_31 CCM1Q_DATA_AT(link_address_31) = ref_data_slot_57;
static uint8_t alignment_76[4] CCM1Q_DATA_AT(alignment_76) = {0};
static SdsInstructionRule *operand_no_value_rules[] CCM1Q_DATA_AT(operand_no_value_rules) = {
    &rule_no_value_word_or_long_integers_and_pointers_forms_choice_1,
    0
};
static SdsInstructionRule *operand_no_value_rules_2[] CCM1Q_DATA_AT(operand_no_value_rules_2) = {
    &rule_no_value_word_or_long_integers_and_pointers_forms_choice_2,
    0
};
static SdsInstructionRule *operand_no_value_rules_3[] CCM1Q_DATA_AT(operand_no_value_rules_3) = {
    &rule_no_value_word_or_long_integers_and_pointers_forms_choice_3,
    0
};
static SdsInstructionRule constant_integers_and_pointers_forms[] CCM1Q_DATA_AT(constant_integers_and_pointers_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 1, 0,
         0, 0, empty_template_3),
};
static uint8_t record_bytes_62[16] CCM1Q_DATA_AT(record_bytes_62) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_33 CCM1Q_DATA_AT(link_address_33) = ref_data_slot_19;
static uint8_t alignment_78[4] CCM1Q_DATA_AT(alignment_78) = {0};
static SdsInstructionRule constant_integers_and_pointers_forms_2[] CCM1Q_DATA_AT(constant_integers_and_pointers_forms_2) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 3, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 4, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule constant_supplementary_forms[] CCM1Q_DATA_AT(constant_supplementary_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 5, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule constant_integers_and_pointers_forms_3[] CCM1Q_DATA_AT(constant_integers_and_pointers_forms_3) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 6, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 7, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 8, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 9, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 10, 0,
         0, 0, a0_s_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 11, 0,
         0, 0, a0_s_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 12, 0,
         0, 0, a0_s_template),
};
static SdsInstructionRule constant_supplementary_forms_2[] CCM1Q_DATA_AT(constant_supplementary_forms_2) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 13, 0,
         0, 0, a0_s_template),
};
static uint8_t record_bytes_64[16] CCM1Q_DATA_AT(record_bytes_64) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x0e, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_35 CCM1Q_DATA_AT(link_address_35) = ref_data_slot_19;
static uint8_t alignment_80[4] CCM1Q_DATA_AT(alignment_80) = {0};
static SdsInstructionRule constant_integers_and_pointers_forms_4[] CCM1Q_DATA_AT(constant_integers_and_pointers_forms_4) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 15, 0,
         0, 0, empty_template_3),
};
static uint8_t record_bytes_66[16] CCM1Q_DATA_AT(record_bytes_66) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_37 CCM1Q_DATA_AT(link_address_37) = ref_data_slot_19;
static uint8_t alignment_82[4] CCM1Q_DATA_AT(alignment_82) = {0};
static SdsInstructionRule constant_integers_and_pointers_forms_5[] CCM1Q_DATA_AT(constant_integers_and_pointers_forms_5) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 17, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 18, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 19, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 20, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 21, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 22, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule constant_supplementary_forms_3[] CCM1Q_DATA_AT(constant_supplementary_forms_3) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 49, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule constant_supplementary_forms_4[] CCM1Q_DATA_AT(constant_supplementary_forms_4) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 50, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule constant_supplementary_forms_5[] CCM1Q_DATA_AT(constant_supplementary_forms_5) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 51, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule constant_integers_and_pointers_forms_6[] CCM1Q_DATA_AT(constant_integers_and_pointers_forms_6) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 23, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 24, 0,
         0, 0, a0_s_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 25, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule constant_supplementary_forms_6[] CCM1Q_DATA_AT(constant_supplementary_forms_6) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 26, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 27, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule constant_supplementary_forms_8[] CCM1Q_DATA_AT(constant_supplementary_forms_8) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 30, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule constant_supplementary_forms_7[] CCM1Q_DATA_AT(constant_supplementary_forms_7) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 28, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 28, 0,
         0, 0, operand_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 29, 0,
         0, 0, operand_template_2),
};
static SdsInstructionRule constant_or_symbol_integers_and_pointers_forms[] CCM1Q_DATA_AT(constant_or_symbol_integers_and_pointers_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 31, 0,
         0, 0, ref_lowest_set_bit_template_1),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 32, 0,
         0, 0, ref_lowest_set_bit_template_2),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 33, 0,
         0, 0, ref_lowest_set_bit_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 34, 0,
         0, 0, ref_lowest_set_bit_template_4),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 35, 0,
         0, 0, ref_lowest_set_bit_template_5),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 36, 0,
         0, 0, ref_lowest_set_bit_template_6),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 37, 0,
         0, 0, ref_lowest_set_bit_template_7),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 38, 0,
         0, 0, ref_lowest_set_bit_template_8),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 39, 0,
         0, 0, ref_lowest_set_bit_template_9),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 40, 0,
         0, 0, ref_lowest_clear_bit_template_1),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 41, 0,
         0, 0, ref_lowest_clear_bit_template_2),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 42, 0,
         0, 0, ref_lowest_clear_bit_template_3),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 43, 0,
         0, 0, ref_lowest_clear_bit_template_4),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 44, 0,
         0, 0, ref_lowest_clear_bit_template_5),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 45, 0,
         0, 0, ref_lowest_clear_bit_template_6),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 46, 0,
         0, 0, ref_lowest_clear_bit_template_7),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 47, 0,
         0, 0, ref_lowest_clear_bit_template_8),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 48, 0,
         0, 0, ref_lowest_clear_bit_template_9),
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, EXPR_SYMBOL, 0, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule *symbol_signed_word_operand_rules_table[] CCM1Q_DATA_AT(symbol_signed_word_operand_rules_table) = {
    &rule_constant_or_symbol_integers_and_pointers_forms_choice_19,
    0
};
static SdsInstructionRule convert_or_symbol_longs_and_pointers_forms[] CCM1Q_DATA_AT(convert_or_symbol_longs_and_pointers_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         symbol_signed_word_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SYMBOL, 0, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_21_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_21_table) = {
    &rule_constant_integers_and_pointers_forms,
    0
};
static const void * link_address_39 CCM1Q_DATA_AT(link_address_39) = ref_data_record_bytes_9;
static uint8_t alignment_84[4] CCM1Q_DATA_AT(alignment_84) = {0};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_table) = {
    &rule_constant_integers_and_pointers_forms_2_choice_1,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_2_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_2_table) = {
    &rule_constant_integers_and_pointers_forms_2_choice_2,
    0
};
static SdsInstructionRule *constant_operand_supplementary_table[] CCM1Q_DATA_AT(constant_operand_supplementary_table) = {
    &rule_constant_supplementary_forms,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_3_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_3_table) = {
    &rule_constant_integers_and_pointers_forms_3_choice_1,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_30_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_30_table) = {
    &rule_constant_integers_and_pointers_forms_3_choice_2,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_31_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_31_table) = {
    &rule_constant_integers_and_pointers_forms_3_choice_3,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_33_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_33_table) = {
    &rule_constant_integers_and_pointers_forms_3_choice_4,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_4_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_4_table) = {
    &rule_constant_integers_and_pointers_forms_3_choice_5,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_5_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_5_table) = {
    &rule_constant_integers_and_pointers_forms_3_choice_6,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_6_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_6_table) = {
    &rule_constant_integers_and_pointers_forms_3_choice_7,
    0
};
static SdsInstructionRule *constant_operand_supplementary_table_2[] CCM1Q_DATA_AT(constant_operand_supplementary_table_2) = {
    &rule_constant_supplementary_forms_2,
    0
};
static const void * link_address_41 CCM1Q_DATA_AT(link_address_41) = ref_data_record_bytes_11;
static uint8_t alignment_86[4] CCM1Q_DATA_AT(alignment_86) = {0};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_8_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_8_table) = {
    &rule_constant_integers_and_pointers_forms_4,
    0
};
static const void * link_address_43 CCM1Q_DATA_AT(link_address_43) = ref_data_record_bytes_13;
static uint8_t alignment_88[4] CCM1Q_DATA_AT(alignment_88) = {0};
static SdsInstructionRule *operand_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(operand_integers_and_pointers_operand_rules_table) = {
    &rule_constant_integers_and_pointers_forms_5_choice_1,
    &rule_constant_or_symbol_integers_and_pointers_forms_choice_19,
    &rule_convert_or_symbol_longs_and_pointers_forms_choice_1,
    0
};
static SdsInstructionRule *constant_or_symbol_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(constant_or_symbol_integers_and_pointers_operand_rules_table) = {
    &rule_constant_integers_and_pointers_forms_5_choice_2,
    &rule_convert_or_symbol_longs_and_pointers_forms_choice_2,
    0
};
static uint8_t constant_or_symbol_integers_and_pointers_operand_rules_table_alignment[4] CCM1Q_DATA_AT(constant_or_symbol_integers_and_pointers_operand_rules_table_alignment) = {0};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_7_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_7_table) = {
    &rule_constant_integers_and_pointers_forms_5_choice_3,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_9_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_9_table) = {
    &rule_constant_integers_and_pointers_forms_5_choice_4,
    0
};
static SdsInstructionRule *operand_alternatives_rules[] CCM1Q_DATA_AT(operand_alternatives_rules) = {
    &rule_constant_integers_and_pointers_forms_5_choice_5,
    &rule_constant_or_symbol_integers_and_pointers_forms_choice_19,
    &rule_convert_or_symbol_longs_and_pointers_forms_choice_1,
    0
};
static SdsInstructionRule *operand_integers_and_pointers_operand_rules_2_table[] CCM1Q_DATA_AT(operand_integers_and_pointers_operand_rules_2_table) = {
    &rule_constant_integers_and_pointers_forms_5_choice_6,
    &rule_constant_or_symbol_integers_and_pointers_forms_choice_19,
    &rule_convert_or_symbol_longs_and_pointers_forms_choice_1,
    0
};
static SdsInstructionRule *constant_operand_supplementary_table_3[] CCM1Q_DATA_AT(constant_operand_supplementary_table_3) = {
    &rule_constant_supplementary_forms_3,
    0
};
static SdsInstructionRule *constant_operand_supplementary_table_4[] CCM1Q_DATA_AT(constant_operand_supplementary_table_4) = {
    &rule_constant_supplementary_forms_4,
    0
};
static SdsInstructionRule *constant_operand_supplementary_table_5[] CCM1Q_DATA_AT(constant_operand_supplementary_table_5) = {
    &rule_constant_supplementary_forms_5,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_20_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_20_table) = {
    &rule_constant_integers_and_pointers_forms_6_choice_1,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_19_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_19_table) = {
    &rule_constant_integers_and_pointers_forms_6_choice_2,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_32_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_32_table) = {
    &rule_constant_integers_and_pointers_forms_6_choice_3,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_34_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_34_table) = {
    &rule_operand_constant_form,
    0
};
static SdsInstructionRule *constant_operand_supplementary_table_6[] CCM1Q_DATA_AT(constant_operand_supplementary_table_6) = {
    &rule_constant_supplementary_forms_6_choice_2,
    0
};
static SdsInstructionRule *constant_operand_supplementary_table_11[] CCM1Q_DATA_AT(constant_operand_supplementary_table_11) = {
    &rule_constant_supplementary_forms_8,
    0
};
static SdsInstructionRule *constant_operand_supplementary_table_7[] CCM1Q_DATA_AT(constant_operand_supplementary_table_7) = {
    &rule_constant_supplementary_forms_7_choice_1,
    0
};
static SdsInstructionRule *operand_constant_rules[] CCM1Q_DATA_AT(operand_constant_rules) = {
    &rule_single_float_constant_form,
    0
};
static SdsInstructionRule *operand_constant_rules_2[] CCM1Q_DATA_AT(operand_constant_rules_2) = {
    &rule_wide_float_constant_form,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_10_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_10_table) = {
    &rule_constant_or_symbol_integers_and_pointers_forms_choice_1,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_11_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_11_table) = {
    &rule_constant_or_symbol_integers_and_pointers_forms_choice_2,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_12_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_12_table) = {
    &rule_constant_or_symbol_integers_and_pointers_forms_choice_3,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_13_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_13_table) = {
    &rule_constant_or_symbol_integers_and_pointers_forms_choice_4,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_14_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_14_table) = {
    &rule_constant_or_symbol_integers_and_pointers_forms_choice_5,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_15_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_15_table) = {
    &rule_constant_or_symbol_integers_and_pointers_forms_choice_6,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_16_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_16_table) = {
    &rule_constant_or_symbol_integers_and_pointers_forms_choice_7,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_17_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_17_table) = {
    &rule_constant_or_symbol_integers_and_pointers_forms_choice_8,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_18_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_18_table) = {
    &rule_constant_or_symbol_integers_and_pointers_forms_choice_9,
    0
};
static SdsInstructionRule *operand_constant_rules_3[] CCM1Q_DATA_AT(operand_constant_rules_3) = {
    &rule_constant_or_symbol_integers_and_pointers_forms_choice_10,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_22_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_22_table) = {
    &rule_constant_or_symbol_integers_and_pointers_forms_choice_11,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_23_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_23_table) = {
    &rule_constant_or_symbol_integers_and_pointers_forms_choice_12,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_24_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_24_table) = {
    &rule_constant_or_symbol_integers_and_pointers_forms_choice_13,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_25_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_25_table) = {
    &rule_constant_or_symbol_integers_and_pointers_forms_choice_14,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_26_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_26_table) = {
    &rule_constant_or_symbol_integers_and_pointers_forms_choice_15,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_27_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_27_table) = {
    &rule_constant_or_symbol_integers_and_pointers_forms_choice_16,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_28_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_28_table) = {
    &rule_constant_or_symbol_integers_and_pointers_forms_choice_17,
    0
};
static SdsInstructionRule *constant_integers_and_pointers_operand_rules_29_table[] CCM1Q_DATA_AT(constant_integers_and_pointers_operand_rules_29_table) = {
    &rule_constant_or_symbol_integers_and_pointers_forms_choice_18,
    0
};
static SdsInstructionRule address_postincrement_forms[] CCM1Q_DATA_AT(address_postincrement_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DECREMENT_IN_PLACE, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, constant_or_symbol_integers_and_pointers_operand_rules, lz_template),
};
static const void * link_address_45 CCM1Q_DATA_AT(link_address_45) = ref_data_address_postincrement_forms;
static uint8_t alignment_90[4] CCM1Q_DATA_AT(alignment_90) = {0};
static SdsInstructionRule addition_assign_before_postincrement_forms[] CCM1Q_DATA_AT(addition_assign_before_postincrement_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules, ref_left_operand_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_2, ref_left_operand_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_3, ref_left_operand_template),
};
static SdsInstructionRule add_assign_supplementary_forms[] CCM1Q_DATA_AT(add_assign_supplementary_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_30, ref_left_operand_template),
};
static SdsInstructionRule *add_assign_word_or_long_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(add_assign_word_or_long_integers_and_pointers_operand_rules_table) = {
    &rule_addition_assign_before_postincrement_forms_choice_1,
    0
};
static SdsInstructionRule *add_assign_word_or_long_integers_and_pointers_operand_rules_2_table[] CCM1Q_DATA_AT(add_assign_word_or_long_integers_and_pointers_operand_rules_2_table) = {
    &rule_addition_assign_before_postincrement_forms_choice_2,
    0
};
static SdsInstructionRule *add_assign_word_or_long_integers_and_pointers_operand_rules_3_table[] CCM1Q_DATA_AT(add_assign_word_or_long_integers_and_pointers_operand_rules_3_table) = {
    &rule_addition_assign_before_postincrement_forms_choice_3,
    0
};
static SdsInstructionRule *add_assign_operand_supplementary_table[] CCM1Q_DATA_AT(add_assign_operand_supplementary_table) = {
    &rule_add_assign_supplementary_forms,
    0
};
static SdsInstructionRule addition_with_postincrement_forms[] CCM1Q_DATA_AT(addition_with_postincrement_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         add_assign_word_or_long_integers_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_4, lz_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         add_assign_word_or_long_integers_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_5, lz_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         add_assign_word_or_long_integers_and_pointers_operand_rules_3, constant_integers_and_pointers_operand_rules_6, lz_template),
};
static SdsInstructionRule add_supplementary_forms[] CCM1Q_DATA_AT(add_supplementary_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         add_assign_operand_supplementary_table_3, constant_operand_supplementary_table_2_2, lz_template),
};
static SdsInstructionRule *add_or_decrement_in_place_word_or_long_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(add_or_decrement_in_place_word_or_long_integers_and_pointers_operand_rules_table) = {
    &rule_addition_with_postincrement_forms_choice_1,
    &rule_address_postincrement_forms,
    0
};
static uint8_t add_or_decrement_in_place_word_or_long_integers_and_pointers_operand_rules_table_alignment[4] CCM1Q_DATA_AT(add_or_decrement_in_place_word_or_long_integers_and_pointers_operand_rules_table_alignment) = {0};
static SdsInstructionRule *add_or_decrement_in_place_word_or_long_integers_and_pointers_operand_rules_2_table[] CCM1Q_DATA_AT(add_or_decrement_in_place_word_or_long_integers_and_pointers_operand_rules_2_table) = {
    &rule_addition_with_postincrement_forms_choice_2,
    &rule_address_postincrement_forms,
    0
};
static uint8_t add_or_decrement_in_place_word_or_long_integers_and_pointers_operand_rules_2_table_alignment[4] CCM1Q_DATA_AT(add_or_decrement_in_place_word_or_long_integers_and_pointers_operand_rules_2_table_alignment) = {0};
static SdsInstructionRule *operand_add_or_decrement_in_place_rules[] CCM1Q_DATA_AT(operand_add_or_decrement_in_place_rules) = {
    &rule_addition_with_postincrement_forms_choice_3,
    &rule_address_postincrement_forms,
    0
};
static uint8_t operand_add_or_decrement_in_place_rules_alignment[4] CCM1Q_DATA_AT(operand_add_or_decrement_in_place_rules_alignment) = {0};
static SdsInstructionRule *add_operand_supplementary_table[] CCM1Q_DATA_AT(add_operand_supplementary_table) = {
    &rule_add_supplementary_forms,
    &rule_address_postincrement_forms,
    0
};
static uint8_t add_operand_supplementary_table_padding[4] CCM1Q_DATA_AT(add_operand_supplementary_table_padding) = {0};
static SdsInstructionRule address_predecrement_forms[] CCM1Q_DATA_AT(address_predecrement_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_INCREMENT_IN_PLACE, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, constant_or_symbol_integers_and_pointers_operand_rules, lz_0_template),
};
static const void * link_address_47 CCM1Q_DATA_AT(link_address_47) = ref_data_address_predecrement_forms;
static uint8_t alignment_92[4] CCM1Q_DATA_AT(alignment_92) = {0};
static SdsInstructionRule addition_assign_with_predecrement_forms[] CCM1Q_DATA_AT(addition_assign_with_predecrement_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_4, lz_0_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_5, lz_0_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_6, lz_0_template),
};
static SdsInstructionRule add_assign_supplementary_forms_2[] CCM1Q_DATA_AT(add_assign_supplementary_forms_2) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, constant_operand_supplementary_table_2_2, lz_0_template),
};
static SdsInstructionRule *add_assign_or_increment_in_place_word_or_long_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(add_assign_or_increment_in_place_word_or_long_integers_and_pointers_operand_rules_table) = {
    &rule_addition_assign_with_predecrement_forms_choice_1,
    &rule_address_predecrement_forms,
    0
};
static uint8_t add_assign_or_increment_in_place_word_or_long_integers_and_pointers_operand_rules_table_alignment[4] CCM1Q_DATA_AT(add_assign_or_increment_in_place_word_or_long_integers_and_pointers_operand_rules_table_alignment) = {0};
static SdsInstructionRule *add_assign_or_increment_in_place_word_or_long_integers_and_pointers_operand_rules_2_table[] CCM1Q_DATA_AT(add_assign_or_increment_in_place_word_or_long_integers_and_pointers_operand_rules_2_table) = {
    &rule_addition_assign_with_predecrement_forms_choice_2,
    &rule_address_predecrement_forms,
    0
};
static uint8_t add_assign_or_increment_in_place_word_or_long_integers_and_pointers_operand_rules_2_table_alignment[4] CCM1Q_DATA_AT(add_assign_or_increment_in_place_word_or_long_integers_and_pointers_operand_rules_2_table_alignment) = {0};
static SdsInstructionRule *operand_add_assign_or_increment_in_place_rules[] CCM1Q_DATA_AT(operand_add_assign_or_increment_in_place_rules) = {
    &rule_addition_assign_with_predecrement_forms_choice_3,
    &rule_address_predecrement_forms,
    0
};
static uint8_t operand_add_assign_or_increment_in_place_rules_alignment[4] CCM1Q_DATA_AT(operand_add_assign_or_increment_in_place_rules_alignment) = {0};
static SdsInstructionRule *add_assign_operand_supplementary_table_2[] CCM1Q_DATA_AT(add_assign_operand_supplementary_table_2) = {
    &rule_add_assign_supplementary_forms_2,
    &rule_address_predecrement_forms,
    0
};
static uint8_t add_assign_operand_supplementary_table_2_padding[4] CCM1Q_DATA_AT(add_assign_operand_supplementary_table_2_padding) = {0};
static SdsInstructionRule *operand_decrement_in_place_or_increment_in_place_rules[] CCM1Q_DATA_AT(operand_decrement_in_place_or_increment_in_place_rules) = {
    &rule_address_postincrement_forms,
    &rule_address_predecrement_forms,
    0
};
static uint8_t operand_decrement_in_place_or_increment_in_place_rules_alignment[4] CCM1Q_DATA_AT(operand_decrement_in_place_or_increment_in_place_rules_alignment) = {0};
static SdsInstructionRule displacement_plus_base_forms[] CCM1Q_DATA_AT(displacement_plus_base_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, operand_integers_and_pointers_operand_rules, rl_template),
};
static SdsInstructionRule *add_word_or_long_integers_and_pointers_operand_rules_2_table[] CCM1Q_DATA_AT(add_word_or_long_integers_and_pointers_operand_rules_2_table) = {
    &rule_displacement_plus_base_forms,
    0
};
static uint8_t add_supplementary_forms_2_padding[8] CCM1Q_DATA_AT(add_supplementary_forms_2_padding) = {0};
static SdsInstructionRule add_supplementary_forms_2[] CCM1Q_DATA_AT(add_supplementary_forms_2) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, operand_alternatives_rules_2, r_l_template),
};
static SdsInstructionRule *add_word_or_long_integers_and_pointers_operand_rules_3_table[] CCM1Q_DATA_AT(add_word_or_long_integers_and_pointers_operand_rules_3_table) = {
    &rule_operand_add_form,
    0
};
static SdsInstructionRule displacement_plus_register_forms[] CCM1Q_DATA_AT(displacement_plus_register_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, operand_integers_and_pointers_operand_rules_2, rl_1_template),
};
static SdsInstructionRule *add_word_or_long_integers_and_pointers_operand_rules_4_table[] CCM1Q_DATA_AT(add_word_or_long_integers_and_pointers_operand_rules_4_table) = {
    &rule_displacement_plus_register_forms,
    0
};
static SdsInstructionRule immediate_displacement_addition_forms[] CCM1Q_DATA_AT(immediate_displacement_addition_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules_2, constant_or_symbol_integers_and_pointers_operand_rules, rl_2_template),
};
static SdsInstructionRule *add_word_or_long_integers_and_pointers_operand_rules_8_table[] CCM1Q_DATA_AT(add_word_or_long_integers_and_pointers_operand_rules_8_table) = {
    &rule_immediate_displacement_addition_forms,
    0
};
static uint8_t indexed_add_displacement_rule_storage[8] CCM1Q_DATA_AT(indexed_add_displacement_rule_storage) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_13[3] CCM1Q_DATA_AT(link_addresses_13) = { ref_data_register_word_or_long_integers_and_pointers_operand_rules_table, ref_data_constant_or_symbol_integers_and_pointers_operand_rules_table, ref_a_rl_3 };
static uint8_t alignment_94[4] CCM1Q_DATA_AT(alignment_94) = {0};
static SdsInstructionRule delegate_integers_and_pointers_forms[] CCM1Q_DATA_AT(delegate_integers_and_pointers_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         convert_or_delegate_longs_and_pointers_operand_rules, 0, lw_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         delegate_longs_and_pointers_operand_rules, 0, ll_template),
};
static SdsInstructionRule *delegate_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(delegate_integers_and_pointers_operand_rules_table) = {
    &rule_delegate_integers_and_pointers_forms_choice_1,
    &rule_delegate_integers_and_pointers_forms_choice_2,
    0
};
static uint32_t scaled_index_delegate_rule_slot_storage CCM1Q_DATA_AT(scaled_index_delegate_rule_slot_storage) = 0;
static uint32_t long_scale_by_two_rule_slot_storage CCM1Q_DATA_AT(long_scale_by_two_rule_slot_storage) = 0;
static uint32_t long_scale_by_four_rule_slot_storage CCM1Q_DATA_AT(long_scale_by_four_rule_slot_storage) = 0;
static uint32_t long_scale_by_eight_rule_slot_storage CCM1Q_DATA_AT(long_scale_by_eight_rule_slot_storage) = 0;
static uint32_t long_scaled_index_identity_rule_slot_storage CCM1Q_DATA_AT(long_scaled_index_identity_rule_slot_storage) = 0;
static uint8_t scaled_index_forms_supplementary_forms_padding[8] CCM1Q_DATA_AT(scaled_index_forms_supplementary_forms_padding) = {0};
static SdsInstructionRule scaled_index_forms_supplementary_forms[] CCM1Q_DATA_AT(scaled_index_forms_supplementary_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT, 0, 0,
         convert_or_delegate_longs_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules, l_w_2_template),
};
static SdsInstructionRule scaled_index_forms_supplementary_forms_2[] CCM1Q_DATA_AT(scaled_index_forms_supplementary_forms_2) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT, 0, 0,
         convert_or_delegate_longs_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_2, l_w_4_template),
};
static uint8_t word_scale_by_eight_rule_storage[8] CCM1Q_DATA_AT(word_scale_by_eight_rule_storage) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x52, 0x00, 0x00 };
static const void * link_addresses_15[3] CCM1Q_DATA_AT(link_addresses_15) = { ref_data_convert_or_delegate_longs_and_pointers_operand_rules_table, ref_data_constant_operand_supplementary_table, ref_a_lw8 };
static uint8_t alignment_96[4] CCM1Q_DATA_AT(alignment_96) = {0};
static uint8_t long_scale_by_two_rule_storage[8] CCM1Q_DATA_AT(long_scale_by_two_rule_storage) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x52, 0x00, 0x00 };
static const void * link_addresses_17[3] CCM1Q_DATA_AT(link_addresses_17) = { ref_data_delegate_operand_supplementary_table, ref_data_constant_integers_and_pointers_operand_rules_table, ref_a_ll2 };
static uint8_t alignment_98[4] CCM1Q_DATA_AT(alignment_98) = {0};
static uint8_t long_scale_by_four_rule_storage[8] CCM1Q_DATA_AT(long_scale_by_four_rule_storage) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x52, 0x00, 0x00 };
static const void * link_addresses_19[3] CCM1Q_DATA_AT(link_addresses_19) = { ref_data_delegate_operand_supplementary_table, ref_data_constant_integers_and_pointers_operand_rules_2_table, ref_a_ll4 };
static uint8_t alignment_100[4] CCM1Q_DATA_AT(alignment_100) = {0};
static uint8_t long_scale_by_eight_rule_storage[8] CCM1Q_DATA_AT(long_scale_by_eight_rule_storage) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x52, 0x00, 0x00 };
static const void * link_addresses_21[3] CCM1Q_DATA_AT(link_addresses_21) = { ref_data_delegate_operand_supplementary_table, ref_data_constant_operand_supplementary_table, ref_a_ll8 };
static uint8_t alignment_102[4] CCM1Q_DATA_AT(alignment_102) = {0};
static SdsInstructionRule add_supplementary_forms_3[] CCM1Q_DATA_AT(add_supplementary_forms_3) = {
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         convert_or_delegate_longs_and_pointers_operand_rules, constant_operand_supplementary_table_3_2, operand_2_r_l_template),
};
static SdsInstructionRule add_supplementary_forms_4[] CCM1Q_DATA_AT(add_supplementary_forms_4) = {
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         convert_or_delegate_longs_and_pointers_operand_rules, constant_operand_supplementary_table_4_2, operand_4_r_l_template),
};
static SdsInstructionRule add_supplementary_forms_5[] CCM1Q_DATA_AT(add_supplementary_forms_5) = {
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         convert_or_delegate_longs_and_pointers_operand_rules, constant_operand_supplementary_table_5_2, operand_8_r_l_template),
};
static SdsInstructionRule *add_operand_supplementary_table_2[] CCM1Q_DATA_AT(add_operand_supplementary_table_2) = {
    &rule_add_supplementary_forms_3,
    0
};
static SdsInstructionRule *add_operand_supplementary_table_3[] CCM1Q_DATA_AT(add_operand_supplementary_table_3) = {
    &rule_add_supplementary_forms_4,
    0
};
static SdsInstructionRule *add_operand_supplementary_table_4[] CCM1Q_DATA_AT(add_operand_supplementary_table_4) = {
    &rule_add_supplementary_forms_5,
    0
};
static SdsInstructionRule convert_supplementary_forms[] CCM1Q_DATA_AT(convert_supplementary_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         add_operand_supplementary_table_2_2, 0, ref_left_operand_template),
};
static SdsInstructionRule convert_supplementary_forms_2[] CCM1Q_DATA_AT(convert_supplementary_forms_2) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         add_operand_supplementary_table_3_2, 0, ref_left_operand_template),
};
static SdsInstructionRule convert_supplementary_forms_3[] CCM1Q_DATA_AT(convert_supplementary_forms_3) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         add_operand_supplementary_table_4_2, 0, ref_left_operand_template),
};
static SdsInstructionRule delegate_supplementary_forms[] CCM1Q_DATA_AT(delegate_supplementary_forms) = {
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         add_operand_supplementary_table_2_2, 0, ref_left_operand_template),
};
static SdsInstructionRule delegate_supplementary_forms_2[] CCM1Q_DATA_AT(delegate_supplementary_forms_2) = {
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         add_operand_supplementary_table_3_2, 0, ref_left_operand_template),
};
static SdsInstructionRule delegate_supplementary_forms_3[] CCM1Q_DATA_AT(delegate_supplementary_forms_3) = {
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         add_operand_supplementary_table_4_2, 0, ref_left_operand_template),
};
static SdsInstructionRule *convert_operand_supplementary_table[] CCM1Q_DATA_AT(convert_operand_supplementary_table) = {
    &rule_convert_supplementary_forms,
    &rule_delegate_supplementary_forms,
    0
};
static uint8_t convert_operand_supplementary_table_padding[4] CCM1Q_DATA_AT(convert_operand_supplementary_table_padding) = {0};
static SdsInstructionRule *convert_operand_supplementary_table_2[] CCM1Q_DATA_AT(convert_operand_supplementary_table_2) = {
    &rule_convert_supplementary_forms_2,
    &rule_delegate_supplementary_forms_2,
    0
};
static uint8_t convert_operand_supplementary_table_2_padding[4] CCM1Q_DATA_AT(convert_operand_supplementary_table_2_padding) = {0};
static SdsInstructionRule *convert_operand_supplementary_table_3[] CCM1Q_DATA_AT(convert_operand_supplementary_table_3) = {
    &rule_convert_supplementary_forms_3,
    &rule_delegate_supplementary_forms_3,
    0
};
static uint8_t convert_operand_supplementary_table_3_padding[4] CCM1Q_DATA_AT(convert_operand_supplementary_table_3_padding) = {0};
static SdsInstructionRule shift_left_supplementary_forms[] CCM1Q_DATA_AT(shift_left_supplementary_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT, 0, 0,
         convert_operand_supplementary_table_7, constant_integers_and_pointers_operand_rules, l_1_l_2_w_2_template),
};
static SdsInstructionRule shift_left_supplementary_forms_2[] CCM1Q_DATA_AT(shift_left_supplementary_forms_2) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT, 0, 0,
         convert_operand_supplementary_table_2_2, constant_integers_and_pointers_operand_rules_2, l_1_l_2_w_4_template),
};
static SdsInstructionRule shift_left_supplementary_forms_3[] CCM1Q_DATA_AT(shift_left_supplementary_forms_3) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT, 0, 0,
         convert_operand_supplementary_table_3_2, constant_operand_supplementary_table_10, l_1_l_2_w_8_template),
};
static SdsInstructionRule add_supplementary_forms_6[] CCM1Q_DATA_AT(add_supplementary_forms_6) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         delegate_longs_and_pointers_operand_rules, constant_operand_supplementary_table_3_2, operand_2_r_l_template_2),
};
static SdsInstructionRule add_supplementary_forms_7[] CCM1Q_DATA_AT(add_supplementary_forms_7) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         delegate_longs_and_pointers_operand_rules, constant_operand_supplementary_table_4_2, operand_4_r_l_template_2),
};
static SdsInstructionRule add_supplementary_forms_8[] CCM1Q_DATA_AT(add_supplementary_forms_8) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         delegate_longs_and_pointers_operand_rules, constant_operand_supplementary_table_5_2, operand_8_r_l_template_2),
};
static SdsInstructionRule *add_operand_supplementary_table_5[] CCM1Q_DATA_AT(add_operand_supplementary_table_5) = {
    &rule_add_supplementary_forms_6,
    0
};
static SdsInstructionRule *add_operand_supplementary_table_6[] CCM1Q_DATA_AT(add_operand_supplementary_table_6) = {
    &rule_add_supplementary_forms_7,
    0
};
static SdsInstructionRule *add_operand_supplementary_table_7[] CCM1Q_DATA_AT(add_operand_supplementary_table_7) = {
    &rule_add_supplementary_forms_8,
    0
};
static SdsInstructionRule shift_left_supplementary_forms_4[] CCM1Q_DATA_AT(shift_left_supplementary_forms_4) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT, 0, 0,
         add_operand_supplementary_table_5_2, constant_integers_and_pointers_operand_rules, l_1_l_2_l_2_template),
};
static SdsInstructionRule shift_left_supplementary_forms_5[] CCM1Q_DATA_AT(shift_left_supplementary_forms_5) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT, 0, 0,
         add_operand_supplementary_table_6_2, constant_integers_and_pointers_operand_rules_2, l_1_l_2_l_4_template),
};
static SdsInstructionRule shift_left_supplementary_forms_6[] CCM1Q_DATA_AT(shift_left_supplementary_forms_6) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT, 0, 0,
         add_operand_supplementary_table_7_2, constant_operand_supplementary_table_10, l_1_l_2_l_8_template),
};
static SdsInstructionRule *shift_left_operand_supplementary_table[] CCM1Q_DATA_AT(shift_left_operand_supplementary_table) = {
    &rule_shift_left_supplementary_forms,
    &rule_shift_left_supplementary_forms_2,
    &rule_shift_left_supplementary_forms_3,
    &rule_shift_left_supplementary_forms_4,
    &rule_shift_left_supplementary_forms_5,
    &rule_shift_left_supplementary_forms_6,
    0
};
static uint8_t shift_left_operand_supplementary_table_padding[4] CCM1Q_DATA_AT(shift_left_operand_supplementary_table_padding) = {0};
static SdsInstructionRule scaled_index_forms_supplementary_forms_3[] CCM1Q_DATA_AT(scaled_index_forms_supplementary_forms_3) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         delegate_integers_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_8, r_l_template_2),
};
static SdsInstructionRule delegate_word_or_long_integers_and_pointers_forms[] CCM1Q_DATA_AT(delegate_word_or_long_integers_and_pointers_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         delegate_integers_and_pointers_operand_rules, 0, a0_l_template),
};
static SdsInstructionRule scaled_index_forms_supplementary_forms_4[] CCM1Q_DATA_AT(scaled_index_forms_supplementary_forms_4) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         shift_left_operand_supplementary_table_2, 0, operand_template_3),
};
static SdsInstructionRule *add_or_delegate_word_or_long_integers_and_pointers_operand_rules_2_table[] CCM1Q_DATA_AT(add_or_delegate_word_or_long_integers_and_pointers_operand_rules_2_table) = {
    &rule_operand_add_form_2,
    &rule_delegate_word_or_long_integers_and_pointers_forms,
    0
};
static uint8_t alignment_104[4] CCM1Q_DATA_AT(alignment_104) = {0};
static SdsInstructionRule displacement_plus_suppressed_base_index_forms[] CCM1Q_DATA_AT(displacement_plus_suppressed_base_index_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         delegate_integers_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_7, rl_5_template),
};
static SdsInstructionRule *add_operand_supplementary_table_8[] CCM1Q_DATA_AT(add_operand_supplementary_table_8) = {
    &rule_displacement_plus_suppressed_base_index_forms,
    &rule_delegate_word_or_long_integers_and_pointers_forms,
    0
};
static uint8_t add_operand_supplementary_table_8_padding[4] CCM1Q_DATA_AT(add_operand_supplementary_table_8_padding) = {0};
static SdsInstructionRule add_supplementary_forms_9[] CCM1Q_DATA_AT(add_supplementary_forms_9) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         delegate_integers_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_9, r_l_template_3),
};
static SdsInstructionRule *add_or_delegate_word_or_long_integers_and_pointers_operand_rules_6_table[] CCM1Q_DATA_AT(add_or_delegate_word_or_long_integers_and_pointers_operand_rules_6_table) = {
    &rule_operand_add_form_3,
    &rule_delegate_word_or_long_integers_and_pointers_forms,
    0
};
static uint8_t add_or_delegate_word_or_long_integers_and_pointers_operand_rules_6_table_alignment[4] CCM1Q_DATA_AT(add_or_delegate_word_or_long_integers_and_pointers_operand_rules_6_table_alignment) = {0};
static SdsInstructionRule displacement_plus_base_with_index_choice_forms[] CCM1Q_DATA_AT(displacement_plus_base_with_index_choice_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_8, rl_7_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, 0, a0_l_0_template),
};
static SdsInstructionRule *add_or_delegate_word_or_long_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(add_or_delegate_word_or_long_integers_and_pointers_operand_rules_table) = {
    &rule_displacement_plus_base_with_index_choice_forms_choice_1,
    &rule_displacement_plus_base_with_index_choice_forms_choice_2,
    0
};
static uint8_t add_or_delegate_word_or_long_integers_and_pointers_operand_rules_table_alignment[4] CCM1Q_DATA_AT(add_or_delegate_word_or_long_integers_and_pointers_operand_rules_table_alignment) = {0};
static SdsInstructionRule displacement_plus_base_with_suppressed_index_forms[] CCM1Q_DATA_AT(displacement_plus_base_with_suppressed_index_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_7, rl_8_template),
};
static SdsInstructionRule *add_operand_supplementary_table_9[] CCM1Q_DATA_AT(add_operand_supplementary_table_9) = {
    &rule_displacement_plus_base_with_suppressed_index_forms,
    &rule_displacement_plus_base_with_index_choice_forms_choice_2,
    0
};
static uint8_t add_operand_supplementary_table_9_padding[4] CCM1Q_DATA_AT(add_operand_supplementary_table_9_padding) = {0};
static SdsInstructionRule add_supplementary_forms_10[] CCM1Q_DATA_AT(add_supplementary_forms_10) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_9, r_l_template_4),
};
static SdsInstructionRule *add_or_delegate_word_or_long_integers_and_pointers_operand_rules_5_table[] CCM1Q_DATA_AT(add_or_delegate_word_or_long_integers_and_pointers_operand_rules_5_table) = {
    &rule_operand_add_form_4,
    &rule_displacement_plus_base_with_index_choice_forms_choice_2,
    0
};
static uint8_t add_or_delegate_word_or_long_integers_and_pointers_operand_rules_5_table_alignment[4] CCM1Q_DATA_AT(add_or_delegate_word_or_long_integers_and_pointers_operand_rules_5_table_alignment) = {0};
static SdsInstructionRule register_pair_addition_forms[] CCM1Q_DATA_AT(register_pair_addition_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, delegate_integers_and_pointers_operand_rules, lr_template),
};
static SdsInstructionRule *add_word_or_long_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(add_word_or_long_integers_and_pointers_operand_rules_table) = {
    &rule_register_pair_addition_forms,
    0
};
static SdsInstructionRule indexed_addition_with_fallback_forms[] CCM1Q_DATA_AT(indexed_addition_with_fallback_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         add_or_delegate_word_or_long_integers_and_pointers_operand_rules, delegate_integers_and_pointers_operand_rules, l1_l2_r_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, add_or_delegate_word_or_long_integers_and_pointers_operand_rules_2, r1_lr2_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         constant_integers_and_pointers_operand_rules_8, add_word_or_long_integers_and_pointers_operand_rules, lr_0_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         add_word_or_long_integers_and_pointers_operand_rules, 0, a0_l_1_template),
};
static SdsInstructionRule *add_word_or_long_integers_and_pointers_operand_rules_5_table[] CCM1Q_DATA_AT(add_word_or_long_integers_and_pointers_operand_rules_5_table) = {
    &rule_indexed_addition_with_fallback_forms_choice_1,
    &rule_indexed_addition_with_fallback_forms_choice_2,
    &rule_indexed_addition_with_fallback_forms_choice_3,
    0
};
static SdsInstructionRule *delegate_word_or_long_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(delegate_word_or_long_integers_and_pointers_operand_rules_table) = {
    &rule_indexed_addition_with_fallback_forms_choice_4,
    0
};
static SdsInstructionRule word_indexed_addition_forms[] CCM1Q_DATA_AT(word_indexed_addition_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         add_or_delegate_word_or_long_integers_and_pointers_operand_rules_3, delegate_integers_and_pointers_operand_rules, l1_l2_r_0_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, add_or_delegate_word_or_long_integers_and_pointers_operand_rules_4, r1_lr2_0_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         constant_integers_and_pointers_operand_rules_7, add_word_or_long_integers_and_pointers_operand_rules, lr_1_template),
};
static SdsInstructionRule *add_word_or_long_integers_and_pointers_operand_rules_6_table[] CCM1Q_DATA_AT(add_word_or_long_integers_and_pointers_operand_rules_6_table) = {
    &rule_word_indexed_addition_forms_choice_1,
    &rule_word_indexed_addition_forms_choice_2,
    &rule_word_indexed_addition_forms_choice_3,
    0
};
static SdsInstructionRule *delegate_word_or_long_integers_and_pointers_operand_rules_2_table[] CCM1Q_DATA_AT(delegate_word_or_long_integers_and_pointers_operand_rules_2_table) = {
    &rule_indexed_addition_with_fallback_forms_choice_4,
    0
};
static SdsInstructionRule long_indexed_addition_forms[] CCM1Q_DATA_AT(long_indexed_addition_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         add_or_delegate_word_or_long_integers_and_pointers_operand_rules_5, delegate_integers_and_pointers_operand_rules, l1_l2_r_1_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, add_or_delegate_word_or_long_integers_and_pointers_operand_rules_6, r1_lr2_1_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         constant_integers_and_pointers_operand_rules_9, add_word_or_long_integers_and_pointers_operand_rules, lr_2_template),
};
static SdsInstructionRule *add_word_or_long_integers_and_pointers_operand_rules_7_table[] CCM1Q_DATA_AT(add_word_or_long_integers_and_pointers_operand_rules_7_table) = {
    &rule_long_indexed_addition_forms_choice_1,
    &rule_long_indexed_addition_forms_choice_2,
    &rule_long_indexed_addition_forms_choice_3,
    0
};
static SdsInstructionRule *delegate_word_or_long_integers_and_pointers_operand_rules_3_table[] CCM1Q_DATA_AT(delegate_word_or_long_integers_and_pointers_operand_rules_3_table) = {
    &rule_indexed_addition_with_fallback_forms_choice_4,
    0
};
static SdsInstructionRule symbol_or_constant_words_and_pointers_forms[] CCM1Q_DATA_AT(symbol_or_constant_words_and_pointers_forms) = {
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SYMBOL, 0, 0,
         0, 0, a0_w_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SYMBOL, 0, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 16, 0,
         0, 0, a0_w_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 16, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SYMBOL, 0, 0,
         0, 0, empty_template_3),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 18, 0,
         0, 0, empty_template_3),
};
static const void * link_addresses_23[2] CCM1Q_DATA_AT(link_addresses_23) = { ref_data_symbol_or_constant_words_and_pointers_forms, ref_data_slot_63 };
static uint8_t storage_20[8] CCM1Q_DATA_AT(storage_20) = {0};
static SdsInstructionRule *symbol_or_constant_words_and_pointers_operand_rules_2_table[] CCM1Q_DATA_AT(symbol_or_constant_words_and_pointers_operand_rules_2_table) = {
    &rule_symbol_or_constant_words_and_pointers_forms_choice_2,
    &rule_symbol_or_constant_words_and_pointers_forms_choice_4,
    0
};
static uint8_t symbol_or_constant_words_and_pointers_operand_rules_2_table_alignment[4] CCM1Q_DATA_AT(symbol_or_constant_words_and_pointers_operand_rules_2_table_alignment) = {0};
static SdsInstructionRule *operand_symbol_or_constant_rules[] CCM1Q_DATA_AT(operand_symbol_or_constant_rules) = {
    &rule_symbol_or_constant_words_and_pointers_forms_choice_5,
    &rule_symbol_or_constant_words_and_pointers_forms_choice_6,
    0
};
static uint8_t operand_symbol_or_constant_rules_alignment[4] CCM1Q_DATA_AT(operand_symbol_or_constant_rules_alignment) = {0};
static SdsInstructionRule *symbol_or_constant_words_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(symbol_or_constant_words_and_pointers_operand_rules_table) = {
    &rule_symbol_or_constant_words_and_pointers_forms_choice_1,
    &rule_symbol_or_constant_words_and_pointers_forms_choice_5,
    &rule_symbol_or_constant_words_and_pointers_forms_choice_3,
    &rule_symbol_or_constant_words_and_pointers_forms_choice_6,
    0
};
static uint8_t symbol_or_constant_words_and_pointers_operand_rules_table_alignment[4] CCM1Q_DATA_AT(symbol_or_constant_words_and_pointers_operand_rules_table_alignment) = {0};
static SdsInstructionRule pc_relative_symbol_operand_forms[] CCM1Q_DATA_AT(pc_relative_symbol_operand_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_PC_RELATIVE_SYMBOL, 0, 0,
         0, 0, empty_template_3),
};
static SdsInstructionRule *pc_relative_symbol_word_or_long_integers_and_pointers_operand_rules_2_table[] CCM1Q_DATA_AT(pc_relative_symbol_word_or_long_integers_and_pointers_operand_rules_2_table) = {
    &rule_pc_relative_symbol_operand_forms,
    0
};
static SdsInstructionRule *operand_symbol_or_pc_relative_symbol_rules[] CCM1Q_DATA_AT(operand_symbol_or_pc_relative_symbol_rules) = {
    &rule_symbol_or_constant_words_and_pointers_forms_choice_2,
    &rule_symbol_or_constant_words_and_pointers_forms_choice_5,
    &rule_pc_relative_symbol_operand_forms,
    0
};
static SdsInstructionRule pc_relative_symbol_address_forms[] CCM1Q_DATA_AT(pc_relative_symbol_address_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_PC_RELATIVE_SYMBOL, 0, 0,
         0, 0, a0_zpc_template),
};
static SdsInstructionRule *pc_relative_symbol_word_or_long_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(pc_relative_symbol_word_or_long_integers_and_pointers_operand_rules_table) = {
    &rule_pc_relative_symbol_address_forms,
    0
};
static SdsInstructionRule indirection_all_matchable_forms[] CCM1Q_DATA_AT(indirection_all_matchable_forms) = {
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, 0, ref_indirect_left_operand_template),
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 0, 0,
         add_word_or_long_integers_and_pointers_operand_rules_2, 0, l0_template),
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 0, 0,
         add_word_or_long_integers_and_pointers_operand_rules_3, 0, l0_0_template),
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 0, 0,
         add_word_or_long_integers_and_pointers_operand_rules_4, 0, l0_1_template),
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 5, 0,
         add_word_or_long_integers_and_pointers_operand_rules_5, 0, l0_2_template),
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 0, 0,
         delegate_word_or_long_integers_and_pointers_operand_rules, 0, l0_3_template),
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 5, 0,
         add_word_or_long_integers_and_pointers_operand_rules_6, 0, l0_4_template),
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 5, 0,
         add_word_or_long_integers_and_pointers_operand_rules_7, 0, l0_5_template),
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 0, 0,
         delegate_word_or_long_integers_and_pointers_operand_rules_2, 0, l0_6_template),
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 0, 0,
         delegate_word_or_long_integers_and_pointers_operand_rules_3, 0, l0_7_template),
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 0, 0,
         symbol_or_constant_words_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 0, 0,
         add_word_or_long_integers_and_pointers_operand_rules_8, 0, l0_8_template),
    RULE(M68K_CLASSES_ALL_MATCHABLE, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 0, 0,
         pc_relative_symbol_word_or_long_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         add_or_decrement_in_place_word_or_long_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         add_or_decrement_in_place_word_or_long_integers_and_pointers_operand_rules_2, 0, ref_left_operand_template),
};
static SdsInstructionRule indirection_supplementary_forms[] CCM1Q_DATA_AT(indirection_supplementary_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         operand_add_or_decrement_in_place_rules_2, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         operand_add_or_decrement_in_place_rules_2, 0, ref_left_operand_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         add_operand_supplementary_table_10, 0, ref_left_operand_template),
};
static SdsInstructionRule indirection_byte_integers_forms[] CCM1Q_DATA_AT(indirection_byte_integers_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         add_assign_or_increment_in_place_word_or_long_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         add_assign_or_increment_in_place_word_or_long_integers_and_pointers_operand_rules_2, 0, ref_left_operand_template),
};
static SdsInstructionRule indirection_supplementary_forms_2[] CCM1Q_DATA_AT(indirection_supplementary_forms_2) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         operand_add_assign_or_increment_in_place_rules_2, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         operand_add_assign_or_increment_in_place_rules_2, 0, ref_left_operand_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         add_assign_operand_supplementary_table_2_2, 0, ref_left_operand_template),
};
static uint8_t indirection_supplementary_forms_2_storage[8] CCM1Q_DATA_AT(indirection_supplementary_forms_2_storage) = {
    0x00, 0x01, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00,
};
static const void * link_address_49 CCM1Q_DATA_AT(link_address_49) = ref_data_link_address_3;
static uint8_t alignment_106[4] CCM1Q_DATA_AT(alignment_106) = {0};
static const void * link_address_51 CCM1Q_DATA_AT(link_address_51) = ref_address_register_indirect_template;
static uint8_t record_bytes_68[12] CCM1Q_DATA_AT(record_bytes_68) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00 };
static const void * link_address_53 CCM1Q_DATA_AT(link_address_53) = ref_data_link_address_3;
static uint8_t alignment_108[4] CCM1Q_DATA_AT(alignment_108) = {0};
static const void * link_address_55 CCM1Q_DATA_AT(link_address_55) = ref_address_register_indirect_alternate_template;
static uint8_t indirection_supplementary_forms_3_padding[4] CCM1Q_DATA_AT(indirection_supplementary_forms_3_padding) = {0};
static SdsInstructionRule indirection_supplementary_forms_3[] CCM1Q_DATA_AT(indirection_supplementary_forms_3) = {
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_ANY, EXPR_INDIRECTION, 0, 0,
         operand_register_rules_2, 0, ref_grouped_address_indirect_template),
    RULE(M68K_CLASS_FUNCTION, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         operand_symbol_or_pc_relative_symbol_rules_2, 0, ref_left_operand_template),
};
static SdsInstructionRule constant_or_delegate_byte_integers_forms[] CCM1Q_DATA_AT(constant_or_delegate_byte_integers_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 14, 0,
         0, 0, a0_5_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 16, 0,
         0, 0, a0_6_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         symbol_or_constant_words_and_pointers_operand_rules_2, 0, ref_immediate_left_operand_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 18, 0,
         0, 0, a0_7_template),
};
static SdsInstructionRule delegate_or_constant_supplementary_forms[] CCM1Q_DATA_AT(delegate_or_constant_supplementary_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         operand_symbol_or_constant_rules_2, 0, ref_immediate_left_operand_alternate_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 28, 0,
         0, 0, operand_template_6),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONSTANT, 29, 0,
         0, 0, operand_template_7),
};
static SdsInstructionRule delegate_word_or_long_integers_and_pointers_forms_2[] CCM1Q_DATA_AT(delegate_word_or_long_integers_and_pointers_forms_2) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         add_word_or_long_integers_and_pointers_operand_rules_2, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         add_word_or_long_integers_and_pointers_operand_rules_5, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         symbol_or_constant_words_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         pc_relative_symbol_word_or_long_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         add_word_or_long_integers_and_pointers_operand_rules_2, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         add_word_or_long_integers_and_pointers_operand_rules_5, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         symbol_or_constant_words_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         pc_relative_symbol_word_or_long_integers_and_pointers_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *constant_byte_integers_operand_rules_table[] CCM1Q_DATA_AT(constant_byte_integers_operand_rules_table) = {
    &rule_constant_or_delegate_byte_integers_forms_choice_1,
    0
};
static SdsInstructionRule *constant_or_delegate_words_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(constant_or_delegate_words_and_pointers_operand_rules_table) = {
    &rule_constant_or_delegate_byte_integers_forms_choice_2,
    &rule_constant_or_delegate_byte_integers_forms_choice_3,
    0
};
static uint8_t constant_or_delegate_words_and_pointers_operand_rules_table_alignment[4] CCM1Q_DATA_AT(constant_or_delegate_words_and_pointers_operand_rules_table_alignment) = {0};
static SdsInstructionRule *constant_or_delegate_longs_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(constant_or_delegate_longs_and_pointers_operand_rules_table) = {
    &rule_constant_or_delegate_byte_integers_forms_choice_4,
    &rule_long_delegate_form,
    0
};
static uint8_t constant_or_delegate_longs_and_pointers_operand_rules_table_alignment[4] CCM1Q_DATA_AT(constant_or_delegate_longs_and_pointers_operand_rules_table_alignment) = {0};
static SdsInstructionRule *indirection_byte_integers_operand_rules_table[] CCM1Q_DATA_AT(indirection_byte_integers_operand_rules_table) = {
    &rule_indirection_all_matchable_forms_choice_14,
    0
};
static SdsInstructionRule *indirection_words_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(indirection_words_and_pointers_operand_rules_table) = {
    &rule_indirection_all_matchable_forms_choice_15,
    0
};
static SdsInstructionRule *indirection_longs_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(indirection_longs_and_pointers_operand_rules_table) = {
    &rule_long_indirection_form,
    0
};
static const void * link_address_57 CCM1Q_DATA_AT(link_address_57) = ref_data_indirection_supplementary_forms_2_storage;
static uint8_t alignment_110[4] CCM1Q_DATA_AT(alignment_110) = {0};
static const void * link_address_59 CCM1Q_DATA_AT(link_address_59) = ref_data_slot_83;
static uint8_t alignment_112[4] CCM1Q_DATA_AT(alignment_112) = {0};
static SdsInstructionRule *indirection_aggregate_or_member_pointer_operand_rules_table[] CCM1Q_DATA_AT(indirection_aggregate_or_member_pointer_operand_rules_table) = {
    &rule_operand_indirection_form,
    0
};
static SdsInstructionRule *operand_indirection_rules[] CCM1Q_DATA_AT(operand_indirection_rules) = {
    &rule_operand_indirection_form_2,
    0
};
static SdsInstructionRule *indirection_all_matchable_operand_rules_table[] CCM1Q_DATA_AT(indirection_all_matchable_operand_rules_table) = {
    &rule_indirection_all_matchable_forms_choice_11,
    &rule_indirection_all_matchable_forms_choice_5,
    &rule_indirection_all_matchable_forms_choice_2,
    &rule_indirection_all_matchable_forms_choice_6,
    &rule_indirection_all_matchable_forms_choice_1,
    0
};
static SdsInstructionRule *indirection_all_matchable_operand_rules_2_table[] CCM1Q_DATA_AT(indirection_all_matchable_operand_rules_2_table) = {
    &rule_indirection_all_matchable_forms_choice_11,
    &rule_indirection_all_matchable_forms_choice_7,
    &rule_indirection_all_matchable_forms_choice_3,
    &rule_indirection_all_matchable_forms_choice_9,
    &rule_indirection_all_matchable_forms_choice_1,
    0
};
static const void * link_addresses_25[5] CCM1Q_DATA_AT(link_addresses_25) = {
    ref_data_slot_71, ref_data_slot_67, ref_data_slot_65,
    ref_data_slot_69, ref_data_indirection_all_matchable_forms,
};
static uint8_t alignment_114[4] CCM1Q_DATA_AT(alignment_114) = {0};
static SdsInstructionRule *indirection_all_matchable_operand_rules_3_table[] CCM1Q_DATA_AT(indirection_all_matchable_operand_rules_3_table) = {
    &rule_indirection_all_matchable_forms_choice_11,
    &rule_indirection_all_matchable_forms_choice_5,
    &rule_indirection_all_matchable_forms_choice_2,
    &rule_indirection_all_matchable_forms_choice_6,
    &rule_indirection_all_matchable_forms_choice_1,
    &rule_indirection_all_matchable_forms_choice_13,
    0
};
static uint8_t indirection_all_matchable_operand_rules_3_table_alignment[4] CCM1Q_DATA_AT(indirection_all_matchable_operand_rules_3_table_alignment) = {0};
static SdsInstructionRule *operand_indirection_rules_2[] CCM1Q_DATA_AT(operand_indirection_rules_2) = {
    &rule_indirection_all_matchable_forms_choice_11,
    &rule_indirection_all_matchable_forms_choice_7,
    &rule_indirection_all_matchable_forms_choice_3,
    &rule_indirection_all_matchable_forms_choice_9,
    &rule_indirection_all_matchable_forms_choice_1,
    &rule_indirection_all_matchable_forms_choice_13,
    0
};
static uint8_t operand_indirection_rules_2_alignment[4] CCM1Q_DATA_AT(operand_indirection_rules_2_alignment) = {0};
static SdsInstructionRule *operand_indirection_rules_3[] CCM1Q_DATA_AT(operand_indirection_rules_3) = {
    &rule_indirection_all_matchable_forms_choice_11,
    &rule_indirection_all_matchable_forms_choice_8,
    &rule_indirection_all_matchable_forms_choice_4,
    &rule_indirection_all_matchable_forms_choice_10,
    &rule_indirection_all_matchable_forms_choice_1,
    &rule_indirection_all_matchable_forms_choice_13,
    0
};
static uint8_t operand_indirection_rules_3_alignment[4] CCM1Q_DATA_AT(operand_indirection_rules_3_alignment) = {0};
static SdsInstructionRule *indirection_all_matchable_operand_rules_4_table[] CCM1Q_DATA_AT(indirection_all_matchable_operand_rules_4_table) = {
    &rule_indirection_all_matchable_forms_choice_12,
    0
};
static SdsInstructionRule delegate_byte_integers_forms_2[] CCM1Q_DATA_AT(delegate_byte_integers_forms_2) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirection_all_matchable_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirection_all_matchable_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirection_all_matchable_operand_rules_2, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirection_all_matchable_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule delegate_supplementary_forms_4[] CCM1Q_DATA_AT(delegate_supplementary_forms_4) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirection_all_matchable_operand_rules_2, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirection_all_matchable_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirection_all_matchable_operand_rules_2, 0, ref_left_operand_template),
};
static uint8_t delegate_supplementary_forms_4_storage[8] CCM1Q_DATA_AT(delegate_supplementary_forms_4_storage) = {
    0x00, 0x10, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00,
};
static const void * link_address_61 CCM1Q_DATA_AT(link_address_61) = ref_data_indirection_all_matchable_operand_rules_table;
static uint8_t alignment_116[4] CCM1Q_DATA_AT(alignment_116) = {0};
static const void * link_address_63 CCM1Q_DATA_AT(link_address_63) = ref_left_operand_template;
static uint8_t delegate_supplementary_forms_5_padding[4] CCM1Q_DATA_AT(delegate_supplementary_forms_5_padding) = {0};
static SdsInstructionRule delegate_supplementary_forms_5[] CCM1Q_DATA_AT(delegate_supplementary_forms_5) = {
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_ANY, SDS_RULE_DELEGATE, 0, 0,
         indirection_all_matchable_operand_rules, 0, ref_left_operand_template),
};
static uint8_t delegate_supplementary_forms_5_storage[8] CCM1Q_DATA_AT(delegate_supplementary_forms_5_storage) = {
    0x00, 0x00, 0x08, 0x00, 0x11, 0x28, 0x00, 0x00,
};
static const void * link_address_65 CCM1Q_DATA_AT(link_address_65) = ref_data_indirection_all_matchable_operand_rules_2_table;
static uint8_t alignment_118[4] CCM1Q_DATA_AT(alignment_118) = {0};
static const void * link_address_67 CCM1Q_DATA_AT(link_address_67) = ref_left_operand_template;
static uint8_t record_bytes_70[12] CCM1Q_DATA_AT(record_bytes_70) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x11, 0x28, 0x00, 0x00 };
static const void * link_address_69 CCM1Q_DATA_AT(link_address_69) = ref_data_link_addresses;
static uint8_t alignment_120[4] CCM1Q_DATA_AT(alignment_120) = {0};
static const void * link_address_71 CCM1Q_DATA_AT(link_address_71) = ref_left_operand_template;
static uint8_t delegate_supplementary_forms_6_padding[4] CCM1Q_DATA_AT(delegate_supplementary_forms_6_padding) = {0};
static SdsInstructionRule delegate_supplementary_forms_6[] CCM1Q_DATA_AT(delegate_supplementary_forms_6) = {
    RULE(M68K_CLASS_SIGNED_BYTE_BIT_FIELD | M68K_CLASS_SIGNED_WORD_BIT_FIELD | M68K_CLASS_SIGNED_LONG_BIT_FIELD | M68K_CLASS_UNSIGNED_BYTE_BIT_FIELD | M68K_CLASS_UNSIGNED_WORD_BIT_FIELD | M68K_CLASS_UNSIGNED_LONG_BIT_FIELD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirection_all_matchable_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule delegate_byte_integers_forms_3[] CCM1Q_DATA_AT(delegate_byte_integers_forms_3) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirection_all_matchable_operand_rules_3, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirection_all_matchable_operand_rules_3, 0, ref_left_operand_template),
};
static uint8_t record_bytes_72[8] CCM1Q_DATA_AT(record_bytes_72) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_73 CCM1Q_DATA_AT(link_address_73) = ref_data_operand_indirection_rules_2;
static uint8_t alignment_122[4] CCM1Q_DATA_AT(alignment_122) = {0};
static const void * link_address_75 CCM1Q_DATA_AT(link_address_75) = ref_left_operand_template;
static uint8_t alignment_124[4] CCM1Q_DATA_AT(alignment_124) = {0};
static SdsInstructionRule delegate_longs_and_pointers_forms_4[] CCM1Q_DATA_AT(delegate_longs_and_pointers_forms_4) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirection_all_matchable_operand_rules_3, 0, ref_left_operand_template),
};
static uint8_t record_bytes_74[8] CCM1Q_DATA_AT(record_bytes_74) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_77 CCM1Q_DATA_AT(link_address_77) = ref_data_operand_indirection_rules_2;
static uint8_t alignment_126[4] CCM1Q_DATA_AT(alignment_126) = {0};
static const void * link_address_79 CCM1Q_DATA_AT(link_address_79) = ref_left_operand_template;
static uint8_t delegate_supplementary_forms_7_padding[4] CCM1Q_DATA_AT(delegate_supplementary_forms_7_padding) = {0};
static SdsInstructionRule delegate_supplementary_forms_7[] CCM1Q_DATA_AT(delegate_supplementary_forms_7) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirection_all_matchable_operand_rules_3, 0, ref_left_operand_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         operand_indirection_rules_2_2, 0, ref_left_operand_template),
    RULE(M68K_CLASS_FUNCTION, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirection_all_matchable_operand_rules_3, 0, ref_left_operand_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_ANY, SDS_RULE_DELEGATE, 0, 0,
         indirection_all_matchable_operand_rules_3, 0, ref_left_operand_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_ANY, SDS_RULE_DELEGATE, 0, 0,
         operand_indirection_rules_2_2, 0, ref_left_operand_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_ANY, SDS_RULE_DELEGATE, 0, 0,
         operand_indirection_rules_3_2, 0, ref_left_operand_template),
    RULE(M68K_CLASS_SIGNED_BYTE_BIT_FIELD | M68K_CLASS_SIGNED_WORD_BIT_FIELD | M68K_CLASS_SIGNED_LONG_BIT_FIELD | M68K_CLASS_UNSIGNED_BYTE_BIT_FIELD | M68K_CLASS_UNSIGNED_WORD_BIT_FIELD | M68K_CLASS_UNSIGNED_LONG_BIT_FIELD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirection_all_matchable_operand_rules_3, 0, ref_left_operand_template),
};
static SdsInstructionRule *operand_byte_integers_operand_rules_table[] CCM1Q_DATA_AT(operand_byte_integers_operand_rules_table) = {
    &rule_constant_or_delegate_byte_integers_forms_choice_1,
    &rule_indirection_byte_integers_forms_choice_1,
    &rule_indirection_all_matchable_forms_choice_14,
    &rule_delegate_byte_integers_forms_3_choice_1,
    &rule_delegate_byte_integers_forms_choice_1,
    0
};
static SdsInstructionRule *operand_words_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(operand_words_and_pointers_operand_rules_table) = {
    &rule_constant_or_delegate_byte_integers_forms_choice_2,
    &rule_constant_or_delegate_byte_integers_forms_choice_3,
    &rule_indirection_byte_integers_forms_choice_2,
    &rule_indirection_all_matchable_forms_choice_15,
    &rule_delegate_byte_integers_forms_3_choice_2,
    &rule_delegate_words_and_pointers_forms_choice_1,
    &rule_delegate_words_and_pointers_forms_2_choice_1,
    0
};
static SdsInstructionRule *operand_longs_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(operand_longs_and_pointers_operand_rules_table) = {
    &rule_constant_or_delegate_byte_integers_forms_choice_4,
    &rule_long_delegate_form,
    &rule_long_indirection_form_2,
    &rule_long_indirection_form,
    &rule_delegate_longs_and_pointers_forms_4,
    &rule_delegate_longs_and_pointers_forms_choice_1,
    &rule_delegate_longs_and_pointers_forms_3,
    0
};
static SdsInstructionRule *indirection_or_delegate_single_float_operand_rules_table[] CCM1Q_DATA_AT(indirection_or_delegate_single_float_operand_rules_table) = {
    &rule_single_float_indirection_form,
    &rule_single_float_indirection_form_2,
    &rule_single_float_delegate_form,
    0
};
static SdsInstructionRule *delegate_single_float_operand_rules_table[] CCM1Q_DATA_AT(delegate_single_float_operand_rules_table) = {
    &rule_single_float_delegate_form,
    0
};
static SdsInstructionRule *operand_delegate_rules_5[] CCM1Q_DATA_AT(operand_delegate_rules_5) = {
    &rule_wide_float_delegate_form,
    0
};
static SdsInstructionRule *constant_operand_supplementary_table_8[] CCM1Q_DATA_AT(constant_operand_supplementary_table_8) = {
    &rule_delegate_or_constant_supplementary_forms_choice_2,
    &rule_single_float_indirection_form,
    &rule_single_float_indirection_form_2,
    &rule_single_float_delegate_form,
    0
};
static uint8_t constant_operand_supplementary_table_8_padding[4] CCM1Q_DATA_AT(constant_operand_supplementary_table_8_padding) = {0};
static SdsInstructionRule *constant_operand_supplementary_table_9[] CCM1Q_DATA_AT(constant_operand_supplementary_table_9) = {
    &rule_delegate_or_constant_supplementary_forms_choice_3,
    &rule_indirection_supplementary_forms_2_choice_3,
    &rule_indirection_supplementary_forms_choice_3,
    &rule_wide_float_delegate_form,
    0
};
static uint8_t constant_operand_supplementary_table_9_padding[4] CCM1Q_DATA_AT(constant_operand_supplementary_table_9_padding) = {0};
static SdsInstructionRule *indirection_operand_supplementary_table_3[] CCM1Q_DATA_AT(indirection_operand_supplementary_table_3) = {
    &rule_single_float_indirection_form,
    &rule_single_float_indirection_form_2,
    &rule_single_float_delegate_form_2,
    0
};
static SdsInstructionRule *indirection_operand_supplementary_table_4[] CCM1Q_DATA_AT(indirection_operand_supplementary_table_4) = {
    &rule_indirection_supplementary_forms_2_choice_3,
    &rule_indirection_supplementary_forms_choice_3,
    &rule_wide_float_delegate_form_2,
    0
};
static SdsInstructionRule delegate_unsigned_byte_forms[] CCM1Q_DATA_AT(delegate_unsigned_byte_forms) = {
    RULE(M68K_CLASS_UNSIGNED_BYTE, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         operand_byte_integers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_UNSIGNED_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         operand_words_and_pointers_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *delegate_unsigned_byte_operand_rules_2_table[] CCM1Q_DATA_AT(delegate_unsigned_byte_operand_rules_2_table) = {
    &rule_delegate_unsigned_byte_forms_choice_1,
    0
};
static SdsInstructionRule *delegate_unsigned_words_and_pointers_operand_rules_4_table[] CCM1Q_DATA_AT(delegate_unsigned_words_and_pointers_operand_rules_4_table) = {
    &rule_delegate_unsigned_byte_forms_choice_2,
    0
};
static SdsInstructionRule *operand_byte_integers_operand_rules_2_table[] CCM1Q_DATA_AT(operand_byte_integers_operand_rules_2_table) = {
    &rule_constant_or_delegate_byte_integers_forms_choice_1,
    &rule_indirection_byte_integers_forms_choice_1,
    &rule_indirection_all_matchable_forms_choice_14,
    &rule_delegate_byte_integers_forms_3_choice_1,
    &rule_delegate_byte_integers_forms_choice_1,
    0
};
static SdsInstructionRule delegate_signed_byte_forms[] CCM1Q_DATA_AT(delegate_signed_byte_forms) = {
    RULE(M68K_CLASS_SIGNED_BYTE, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         operand_byte_integers_operand_rules_2, 0, ref_left_operand_template),
    RULE(M68K_CLASS_UNSIGNED_BYTE, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         operand_byte_integers_operand_rules_2, 0, ref_left_operand_template),
};
static SdsInstructionRule *delegate_signed_byte_operand_rules_2_table[] CCM1Q_DATA_AT(delegate_signed_byte_operand_rules_2_table) = {
    &rule_delegate_signed_byte_forms_choice_1,
    0
};
static SdsInstructionRule *operand_delegate_rules_6[] CCM1Q_DATA_AT(operand_delegate_rules_6) = {
    &rule_delegate_signed_byte_forms_choice_2,
    0
};
static SdsInstructionRule *operand_words_and_pointers_operand_rules_2_table[] CCM1Q_DATA_AT(operand_words_and_pointers_operand_rules_2_table) = {
    &rule_constant_or_delegate_byte_integers_forms_choice_2,
    &rule_constant_or_delegate_byte_integers_forms_choice_3,
    &rule_indirection_byte_integers_forms_choice_2,
    &rule_indirection_all_matchable_forms_choice_15,
    &rule_delegate_byte_integers_forms_3_choice_2,
    &rule_delegate_words_and_pointers_forms_choice_1,
    0
};
static uint8_t operand_words_and_pointers_operand_rules_2_table_alignment[4] CCM1Q_DATA_AT(operand_words_and_pointers_operand_rules_2_table_alignment) = {0};
static SdsInstructionRule delegate_signed_word_forms[] CCM1Q_DATA_AT(delegate_signed_word_forms) = {
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         operand_words_and_pointers_operand_rules_2, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_UNSIGNED_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         operand_words_and_pointers_operand_rules_2, 0, ref_left_operand_template),
};
static SdsInstructionRule *delegate_signed_word_operand_rules_3_table[] CCM1Q_DATA_AT(delegate_signed_word_operand_rules_3_table) = {
    &rule_delegate_signed_word_forms_choice_1,
    0
};
static SdsInstructionRule *delegate_unsigned_words_and_pointers_operand_rules_2_table[] CCM1Q_DATA_AT(delegate_unsigned_words_and_pointers_operand_rules_2_table) = {
    &rule_delegate_signed_word_forms_choice_2,
    0
};
static SdsInstructionRule *operand_longs_and_pointers_operand_rules_2_table[] CCM1Q_DATA_AT(operand_longs_and_pointers_operand_rules_2_table) = {
    &rule_constant_or_delegate_byte_integers_forms_choice_4,
    &rule_long_delegate_form,
    &rule_long_indirection_form_2,
    &rule_long_indirection_form,
    &rule_delegate_longs_and_pointers_forms_4,
    &rule_delegate_longs_and_pointers_forms_choice_1,
    0
};
static uint8_t operand_longs_and_pointers_operand_rules_2_table_alignment[4] CCM1Q_DATA_AT(operand_longs_and_pointers_operand_rules_2_table_alignment) = {0};
static SdsInstructionRule delegate_supplementary_forms_8[] CCM1Q_DATA_AT(delegate_supplementary_forms_8) = {
    RULE(M68K_CLASS_SIGNED_LONG, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         operand_longs_and_pointers_operand_rules_2, 0, ref_left_operand_template),
};
static SdsInstructionRule delegate_supplementary_forms_9[] CCM1Q_DATA_AT(delegate_supplementary_forms_9) = {
    RULE(M68K_CLASSES_UNSIGNED_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         operand_longs_and_pointers_operand_rules_2, 0, ref_left_operand_template),
};
static SdsInstructionRule *delegate_operand_supplementary_table_2[] CCM1Q_DATA_AT(delegate_operand_supplementary_table_2) = {
    &rule_delegate_supplementary_forms_8,
    0
};
static SdsInstructionRule *delegate_operand_supplementary_table_3[] CCM1Q_DATA_AT(delegate_operand_supplementary_table_3) = {
    &rule_delegate_supplementary_forms_9,
    0
};
static SdsInstructionRule *indirection_operand_supplementary_table[] CCM1Q_DATA_AT(indirection_operand_supplementary_table) = {
    &rule_indirection_byte_integers_forms_choice_1,
    &rule_indirection_all_matchable_forms_choice_14,
    &rule_delegate_byte_integers_forms_2_choice_1,
    &rule_delegate_byte_integers_forms_choice_1,
    0
};
static uint8_t indirection_operand_supplementary_table_storage[12] CCM1Q_DATA_AT(indirection_operand_supplementary_table_storage) = {
    0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00,
};
static const void * link_address_81 CCM1Q_DATA_AT(link_address_81) = ref_data_indirection_operand_supplementary_table;
static uint8_t alignment_128[4] CCM1Q_DATA_AT(alignment_128) = {0};
static const void * link_address_83 CCM1Q_DATA_AT(link_address_83) = ref_left_operand_template;
static uint8_t alignment_130[4] CCM1Q_DATA_AT(alignment_130) = {0};
static uint8_t record_bytes_76[8] CCM1Q_DATA_AT(record_bytes_76) = { 0x08, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_85 CCM1Q_DATA_AT(link_address_85) = ref_data_indirection_operand_supplementary_table;
static uint8_t alignment_132[4] CCM1Q_DATA_AT(alignment_132) = {0};
static const void * link_address_87 CCM1Q_DATA_AT(link_address_87) = ref_left_operand_template;
static uint8_t alignment_134[4] CCM1Q_DATA_AT(alignment_134) = {0};
static const void * link_address_89 CCM1Q_DATA_AT(link_address_89) = ref_data_slot_109;
static uint8_t alignment_136[4] CCM1Q_DATA_AT(alignment_136) = {0};
static const void * link_address_91 CCM1Q_DATA_AT(link_address_91) = ref_data_record_bytes_15;
static uint8_t alignment_138[4] CCM1Q_DATA_AT(alignment_138) = {0};
static SdsInstructionRule *indirection_or_delegate_words_and_pointers_operand_rules_2_table[] CCM1Q_DATA_AT(indirection_or_delegate_words_and_pointers_operand_rules_2_table) = {
    &rule_indirection_byte_integers_forms_choice_2,
    &rule_indirection_all_matchable_forms_choice_15,
    &rule_delegate_byte_integers_forms_2_choice_2,
    &rule_delegate_words_and_pointers_forms_choice_1,
    0
};
static uint8_t indirection_or_delegate_words_and_pointers_operand_rules_2_table_alignment[4] CCM1Q_DATA_AT(indirection_or_delegate_words_and_pointers_operand_rules_2_table_alignment) = {0};
static uint8_t record_bytes_78[8] CCM1Q_DATA_AT(record_bytes_78) = { 0x10, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_93 CCM1Q_DATA_AT(link_address_93) = ref_data_indirection_or_delegate_words_and_pointers_operand_rules_2_table;
static uint8_t alignment_140[4] CCM1Q_DATA_AT(alignment_140) = {0};
static const void * link_address_95 CCM1Q_DATA_AT(link_address_95) = ref_left_operand_template;
static uint8_t alignment_142[4] CCM1Q_DATA_AT(alignment_142) = {0};
static uint8_t record_bytes_80[8] CCM1Q_DATA_AT(record_bytes_80) = { 0x20, 0x04, 0x10, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_97 CCM1Q_DATA_AT(link_address_97) = ref_data_indirection_or_delegate_words_and_pointers_operand_rules_2_table;
static uint8_t alignment_144[4] CCM1Q_DATA_AT(alignment_144) = {0};
static const void * link_address_99 CCM1Q_DATA_AT(link_address_99) = ref_left_operand_template;
static uint8_t storage_22[4] CCM1Q_DATA_AT(storage_22) = {0};
static const void * link_address_101 CCM1Q_DATA_AT(link_address_101) = ref_data_record_bytes_17;
static uint8_t alignment_146[4] CCM1Q_DATA_AT(alignment_146) = {0};
static const void * link_address_103 CCM1Q_DATA_AT(link_address_103) = ref_data_record_bytes_19;
static uint8_t alignment_148[4] CCM1Q_DATA_AT(alignment_148) = {0};
static SdsInstructionRule *indirection_operand_supplementary_table_2[] CCM1Q_DATA_AT(indirection_operand_supplementary_table_2) = {
    &rule_long_indirection_form_2,
    &rule_long_indirection_form,
    &rule_delegate_byte_integers_forms_2_choice_4,
    &rule_delegate_longs_and_pointers_forms_choice_1,
    0
};
static uint8_t indirection_operand_supplementary_table_2_storage[12] CCM1Q_DATA_AT(indirection_operand_supplementary_table_2_storage) = {
    0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00,
};
static const void * link_address_105 CCM1Q_DATA_AT(link_address_105) = ref_data_indirection_operand_supplementary_table_2;
static uint8_t alignment_150[4] CCM1Q_DATA_AT(alignment_150) = {0};
static const void * link_address_107 CCM1Q_DATA_AT(link_address_107) = ref_left_operand_template;
static uint8_t alignment_152[4] CCM1Q_DATA_AT(alignment_152) = {0};
static uint8_t record_bytes_82[8] CCM1Q_DATA_AT(record_bytes_82) = { 0x80, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_109 CCM1Q_DATA_AT(link_address_109) = ref_data_indirection_operand_supplementary_table_2;
static uint8_t alignment_154[4] CCM1Q_DATA_AT(alignment_154) = {0};
static const void * link_address_111 CCM1Q_DATA_AT(link_address_111) = ref_left_operand_template;
static uint8_t alignment_156[4] CCM1Q_DATA_AT(alignment_156) = {0};
static const void * link_address_113 CCM1Q_DATA_AT(link_address_113) = ref_data_slot_111;
static uint8_t alignment_158[4] CCM1Q_DATA_AT(alignment_158) = {0};
static const void * link_address_115 CCM1Q_DATA_AT(link_address_115) = ref_data_record_bytes_21;
static uint8_t alignment_160[4] CCM1Q_DATA_AT(alignment_160) = {0};
static SdsInstructionRule *operand_indirection_or_delegate_rules[] CCM1Q_DATA_AT(operand_indirection_or_delegate_rules) = {
    &rule_single_float_indirection_form,
    &rule_single_float_indirection_form_2,
    &rule_single_float_delegate_form_2,
    0
};
static SdsInstructionRule *operand_delegate_rules_7[] CCM1Q_DATA_AT(operand_delegate_rules_7) = {
    &rule_wide_float_delegate_form_2,
    0
};
static SdsInstructionRule *indirection_or_delegate_byte_integers_operand_rules_2_table[] CCM1Q_DATA_AT(indirection_or_delegate_byte_integers_operand_rules_2_table) = {
    &rule_indirection_byte_integers_forms_choice_1,
    &rule_indirection_all_matchable_forms_choice_14,
    &rule_delegate_byte_integers_forms_2_choice_1,
    0
};
static SdsInstructionRule *indirection_or_delegate_words_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(indirection_or_delegate_words_and_pointers_operand_rules_table) = {
    &rule_indirection_byte_integers_forms_choice_2,
    &rule_indirection_all_matchable_forms_choice_15,
    &rule_delegate_byte_integers_forms_2_choice_2,
    0
};
static SdsInstructionRule *delegate_words_and_pointers_operand_rules_3_table[] CCM1Q_DATA_AT(delegate_words_and_pointers_operand_rules_3_table) = {
    &rule_delegate_byte_integers_forms_2_choice_3,
    0
};
static SdsInstructionRule delegate_signed_word_forms_2[] CCM1Q_DATA_AT(delegate_signed_word_forms_2) = {
    RULE(M68K_CLASS_SIGNED_WORD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirection_or_delegate_words_and_pointers_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_UNSIGNED_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         indirection_or_delegate_words_and_pointers_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *delegate_signed_word_operand_rules_4_table[] CCM1Q_DATA_AT(delegate_signed_word_operand_rules_4_table) = {
    &rule_delegate_signed_word_forms_2_choice_1,
    0
};
static SdsInstructionRule *delegate_unsigned_words_and_pointers_operand_rules_3_table[] CCM1Q_DATA_AT(delegate_unsigned_words_and_pointers_operand_rules_3_table) = {
    &rule_delegate_signed_word_forms_2_choice_2,
    0
};
static SdsInstructionRule *indirection_or_delegate_longs_and_pointers_operand_rules_2_table[] CCM1Q_DATA_AT(indirection_or_delegate_longs_and_pointers_operand_rules_2_table) = {
    &rule_long_indirection_form_2,
    &rule_long_indirection_form,
    &rule_delegate_byte_integers_forms_2_choice_4,
    0
};
static SdsInstructionRule *delegate_longs_and_pointers_operand_rules_4_table[] CCM1Q_DATA_AT(delegate_longs_and_pointers_operand_rules_4_table) = {
    &rule_long_delegate_form_2,
    0
};
static SdsInstructionRule *delegate_function_operand_rules_table[] CCM1Q_DATA_AT(delegate_function_operand_rules_table) = {
    &rule_operand_delegate_form,
    0
};
static SdsInstructionRule *operand_delegate_rules_8[] CCM1Q_DATA_AT(operand_delegate_rules_8) = {
    &rule_operand_delegate_form_2,
    0
};
static SdsInstructionRule *operand_delegate_rules_9[] CCM1Q_DATA_AT(operand_delegate_rules_9) = {
    &rule_operand_delegate_form_3,
    0
};
static SdsInstructionRule *operand_delegate_rules_10[] CCM1Q_DATA_AT(operand_delegate_rules_10) = {
    &rule_operand_delegate_form_4,
    0
};
static SdsInstructionRule *operand_delegate_rules_11[] CCM1Q_DATA_AT(operand_delegate_rules_11) = {
    &rule_operand_delegate_form_5,
    0
};
static const void * link_address_117 CCM1Q_DATA_AT(link_address_117) = ref_data_delegate_supplementary_forms_5_storage;
static uint8_t alignment_162[4] CCM1Q_DATA_AT(alignment_162) = {0};
static const void * link_address_119 CCM1Q_DATA_AT(link_address_119) = ref_data_slot_103;
static uint8_t alignment_164[4] CCM1Q_DATA_AT(alignment_164) = {0};
static SdsInstructionRule *delegate_operand_supplementary_table_4[] CCM1Q_DATA_AT(delegate_operand_supplementary_table_4) = {
    &rule_delegate_supplementary_forms_7_choice_7,
    0
};
static SdsInstructionRule delegate_supplementary_forms_10[] CCM1Q_DATA_AT(delegate_supplementary_forms_10) = {
    RULE(M68K_CLASS_SIGNED_BYTE_BIT_FIELD | M68K_CLASS_SIGNED_WORD_BIT_FIELD | M68K_CLASS_SIGNED_LONG_BIT_FIELD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         delegate_operand_supplementary_table_4_2, 0, ref_left_operand_template),
    RULE(M68K_CLASS_UNSIGNED_BYTE_BIT_FIELD | M68K_CLASS_UNSIGNED_WORD_BIT_FIELD | M68K_CLASS_UNSIGNED_LONG_BIT_FIELD, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         delegate_operand_supplementary_table_4_2, 0, ref_left_operand_template),
};
static SdsInstructionRule *delegate_operand_supplementary_table_5[] CCM1Q_DATA_AT(delegate_operand_supplementary_table_5) = {
    &rule_delegate_supplementary_forms_10_choice_1,
    0
};
static SdsInstructionRule *delegate_operand_supplementary_table_6[] CCM1Q_DATA_AT(delegate_operand_supplementary_table_6) = {
    &rule_delegate_supplementary_forms_10_choice_2,
    0
};
static SdsInstructionRule *delegate_operand_supplementary_table_7[] CCM1Q_DATA_AT(delegate_operand_supplementary_table_7) = {
    &rule_delegate_supplementary_forms_6,
    0
};
static SdsInstructionRule *delegate_word_or_long_integers_and_pointers_operand_rules_4_table[] CCM1Q_DATA_AT(delegate_word_or_long_integers_and_pointers_operand_rules_4_table) = {
    &rule_delegate_word_or_long_integers_and_pointers_forms_2_choice_3,
    &rule_delegate_word_or_long_integers_and_pointers_forms_2_choice_2,
    &rule_delegate_word_or_long_integers_and_pointers_forms_2_choice_1,
    &rule_delegate_word_or_long_integers_and_pointers_forms_2_choice_4,
    0
};
static uint8_t delegate_word_or_long_integers_and_pointers_operand_rules_4_table_alignment[4] CCM1Q_DATA_AT(delegate_word_or_long_integers_and_pointers_operand_rules_4_table_alignment) = {0};
static SdsInstructionRule *delegate_operand_supplementary_table_8[] CCM1Q_DATA_AT(delegate_operand_supplementary_table_8) = {
    &rule_delegate_word_or_long_integers_and_pointers_forms_2_choice_7,
    &rule_delegate_word_or_long_integers_and_pointers_forms_2_choice_6,
    &rule_delegate_word_or_long_integers_and_pointers_forms_2_choice_5,
    &rule_delegate_word_or_long_integers_and_pointers_forms_2_choice_8,
    0
};
static uint8_t delegate_operand_supplementary_table_8_padding[4] CCM1Q_DATA_AT(delegate_operand_supplementary_table_8_padding) = {0};
static SdsInstructionRule indirection_supplementary_forms_4[] CCM1Q_DATA_AT(indirection_supplementary_forms_4) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         operand_no_value_rules_4, 0, ref_right_operand_size_template_1),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         operand_no_value_rules_2_2, 0, ref_right_operand_size_template_2),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         operand_no_value_rules_4, 0, ref_right_operand_size_template_3),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         operand_no_value_rules_2_2, 0, ref_right_operand_size_template_4),
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         operand_no_value_rules_4, 0, ref_right_operand_size_template_5),
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         operand_no_value_rules_2_2, 0, ref_right_operand_size_template_6),
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_INDIRECTION, 0, 0,
         operand_no_value_rules_3_2, 0, ref_right_operand_size_template_7),
};
static SdsInstructionRule *indirection_single_float_operand_rules_table[] CCM1Q_DATA_AT(indirection_single_float_operand_rules_table) = {
    &rule_single_float_indirection_form_3,
    0
};
static SdsInstructionRule *indirection_single_float_operand_rules_2_table[] CCM1Q_DATA_AT(indirection_single_float_operand_rules_2_table) = {
    &rule_single_float_indirection_form_4,
    0
};
static SdsInstructionRule *indirection_wide_float_operand_rules_table[] CCM1Q_DATA_AT(indirection_wide_float_operand_rules_table) = {
    &rule_wide_float_indirection_form,
    0
};
static SdsInstructionRule *indirection_wide_float_operand_rules_2_table[] CCM1Q_DATA_AT(indirection_wide_float_operand_rules_2_table) = {
    &rule_wide_float_indirection_form_2,
    0
};
static SdsInstructionRule *operand_indirection_rules_4[] CCM1Q_DATA_AT(operand_indirection_rules_4) = {
    &rule_operand_indirection_form_3,
    0
};
static SdsInstructionRule *indirection_floats_operand_rules_table[] CCM1Q_DATA_AT(indirection_floats_operand_rules_table) = {
    &rule_operand_indirection_form_4,
    0
};
static SdsInstructionRule *operand_indirection_rules_5[] CCM1Q_DATA_AT(operand_indirection_rules_5) = {
    &rule_operand_indirection_form_5,
    0
};
static const void * link_address_121 CCM1Q_DATA_AT(link_address_121) = ref_data_register_integers_and_pointers_operand_rules_table;
static uint8_t alignment_166[4] CCM1Q_DATA_AT(alignment_166) = {0};
static const void * link_address_123 CCM1Q_DATA_AT(link_address_123) = ref_data_register_word_or_long_integers_and_pointers_operand_rules_table;
static uint8_t alignment_168[4] CCM1Q_DATA_AT(alignment_168) = {0};
static const void * link_addresses_27[2] CCM1Q_DATA_AT(link_addresses_27) = { ref_data_register_integers_and_pointers_operand_rules_table, ref_data_register_word_or_long_integers_and_pointers_operand_rules_table };
static uint8_t storage_24[8] CCM1Q_DATA_AT(storage_24) = {0};
static const void * link_address_125 CCM1Q_DATA_AT(link_address_125) = ref_data_register_operand_supplementary_table;
static uint8_t alignment_170[4] CCM1Q_DATA_AT(alignment_170) = {0};
static const void * link_addresses_29[3] CCM1Q_DATA_AT(link_addresses_29) = { ref_count_scratch_rule, ref_index_scratch_rule, ref_data_slot_21 };
static uint8_t alignment_172[4] CCM1Q_DATA_AT(alignment_172) = {0};
static const void * link_addresses_31[3] CCM1Q_DATA_AT(link_addresses_31) = { ref_data_link_addresses_3, ref_data_link_addresses_3, ref_data_link_addresses_3 };
static uint8_t alignment_174[4] CCM1Q_DATA_AT(alignment_174) = {0};
static const void * link_address_127 CCM1Q_DATA_AT(link_address_127) = ref_index_scratch_rule;
static uint8_t alignment_176[4] CCM1Q_DATA_AT(alignment_176) = {0};
static const void * link_address_129 CCM1Q_DATA_AT(link_address_129) = ref_data_link_address_11;
static uint8_t alignment_178[4] CCM1Q_DATA_AT(alignment_178) = {0};
static const void * link_addresses_33[2] CCM1Q_DATA_AT(link_addresses_33) = { ref_index_scratch_rule, ref_data_slot_21 };
static uint8_t alignment_180[8] CCM1Q_DATA_AT(alignment_180) = {0};
static const void * link_addresses_35[2] CCM1Q_DATA_AT(link_addresses_35) = { ref_data_link_addresses_5, ref_data_link_addresses_5 };
static uint8_t alignment_182[8] CCM1Q_DATA_AT(alignment_182) = {0};
static const void * link_addresses_37[4] CCM1Q_DATA_AT(link_addresses_37) = {
    ref_register_rule_d0_override, ref_count_scratch_rule, ref_index_scratch_rule,
    ref_data_slot_21,
};
static uint8_t storage_26[8] CCM1Q_DATA_AT(storage_26) = {0};
static const void * link_addresses_39[4] CCM1Q_DATA_AT(link_addresses_39) = {
    ref_data_link_addresses_7, ref_data_link_addresses_7, ref_data_link_addresses_7,
    ref_data_link_addresses_7,
};
static uint8_t storage_28[4] CCM1Q_DATA_AT(storage_28) = {0};
static char a00[8] CCM1Q_DATA_AT(a00) = "{$0:0}";
static char a0001[16] CCM1Q_DATA_AT(a0001) = "{$0:0}{$0:1}";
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

/* Processor names and option spellings, in target matching order. */
static SdsTargetEntry target_names[46] CCM1Q_DATA_AT(target_names) = {
    { .name = ref_target_name_68000, .magic = TARGET_MAGIC_M68000,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_cpu00, .magic = TARGET_MAGIC_CPU00,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68010, .magic = TARGET_MAGIC_M68010,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68020, .magic = TARGET_MAGIC_M68020,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68030, .magic = TARGET_MAGIC_M68030,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68040, .magic = TARGET_MAGIC_M68040,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68060, .magic = TARGET_MAGIC_M68060,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_mcf5102, .magic = TARGET_MAGIC_MCF5102,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_cpu32, .magic = TARGET_MAGIC_CPU32,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_cpu32p, .magic = TARGET_MAGIC_CPU32P,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68ec030, .magic = TARGET_MAGIC_M68EC030,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68ec040, .magic = TARGET_MAGIC_M68EC040,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68lc040, .magic = TARGET_MAGIC_M68LC040,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68ec060, .magic = TARGET_MAGIC_M68EC060,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68lc060, .magic = TARGET_MAGIC_M68LC060,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68hc000, .magic = TARGET_MAGIC_M68HC000,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68ec000, .magic = TARGET_MAGIC_M68EC000,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68008, .magic = TARGET_MAGIC_M68008,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68302, .magic = TARGET_MAGIC_M68302,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68306, .magic = TARGET_MAGIC_M68306,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68307, .magic = TARGET_MAGIC_M68307,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68322, .magic = TARGET_MAGIC_M68322,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68328, .magic = TARGET_MAGIC_M68328,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68356, .magic = TARGET_MAGIC_M68356,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_scc68070, .magic = TARGET_MAGIC_SCC68070,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_tmp68301, .magic = TARGET_MAGIC_M68000,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_tmp68303, .magic = TARGET_MAGIC_M68000,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_tmp68305, .magic = TARGET_MAGIC_M68000,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68012, .magic = TARGET_MAGIC_M68010,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68330, .magic = TARGET_MAGIC_M68330,
      .base_processor_magic = TARGET_MAGIC_CPU32,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68331, .magic = TARGET_MAGIC_M68331,
      .base_processor_magic = TARGET_MAGIC_CPU32,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68332, .magic = TARGET_MAGIC_M68332,
      .base_processor_magic = TARGET_MAGIC_CPU32,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68333, .magic = TARGET_MAGIC_M68333,
      .base_processor_magic = TARGET_MAGIC_CPU32,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68f333, .magic = TARGET_MAGIC_M68333,
      .base_processor_magic = TARGET_MAGIC_CPU32,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68334, .magic = TARGET_MAGIC_M68334,
      .base_processor_magic = TARGET_MAGIC_CPU32,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68340, .magic = TARGET_MAGIC_M68340,
      .base_processor_magic = TARGET_MAGIC_CPU32,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68341, .magic = TARGET_MAGIC_M68341,
      .base_processor_magic = TARGET_MAGIC_CPU32,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68349, .magic = TARGET_MAGIC_M68349,
      .base_processor_magic = TARGET_MAGIC_CPU32P,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68360, .magic = TARGET_MAGIC_M68360,
      .base_processor_magic = TARGET_MAGIC_CPU32P,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_quicc, .magic = TARGET_MAGIC_M68360,
      .base_processor_magic = TARGET_MAGIC_CPU32P,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_cpu32x, .magic = TARGET_MAGIC_CPU32X,
      .base_processor_magic = TARGET_MAGIC_CPU32P,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68ec020, .magic = TARGET_MAGIC_M68020,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68851, .magic = TARGET_OPTION_68851,
      .base_processor_magic = 0x0000,
      .is_option = 1, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68881, .magic = TARGET_OPTION_68881,
      .base_processor_magic = 0x0000,
      .is_option = 1, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68882, .magic = TARGET_OPTION_68882,
      .base_processor_magic = 0x0000,
      .is_option = 1, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    {0},
};
static uint16_t target_family_masks[TARGET_FAMILY_COUNT] CCM1Q_DATA_AT(target_family_masks) = {
    [TARGET_FAMILY_M68K] = TARGET_OPTION_68851 | TARGET_OPTION_68881 | TARGET_OPTION_68882,
    [TARGET_FAMILY_COLDFIRE] = TARGET_OPTION_68881,
};
static const char *m68k_processor_help_names[38] CCM1Q_DATA_AT(m68k_processor_help_names) = {
    ref_a68000_0, ref_a68008_0, ref_a68010_0,
    ref_a68012_0, ref_a68020_0, ref_a68030_0,
    ref_a68040_0, ref_a68060_0, ref_a_mcf5102_0,
    ref_a68302_0, ref_a68306_0, ref_a68307_0,
    ref_a68322_0, ref_a68328_0, ref_a68356_0,
    ref_a_cpu32_0, ref_a68330_0, ref_a68331_0,
    ref_a68332_0, ref_a68f333_0, ref_a68334_0,
    ref_a68340_0, ref_a68341_0, ref_a_cpu32p_0,
    ref_a68349_0, ref_a68360_0, ref_a68hc000_0,
    ref_a68ec000_0, ref_a68ec020_0, ref_a68ec030_0,
    ref_a68ec040_0, ref_a68lc040_0, ref_a68ec060_0,
    ref_a68lc060_0, ref_a_scc68070_0, ref_a_tmp68301_0,
    ref_a_tmp68303_0, ref_a_tmp68305_0,
};
static uint8_t alignment_184[8] CCM1Q_DATA_AT(alignment_184) = {0};
static const char *m68k_feature_help_names[5] CCM1Q_DATA_AT(m68k_feature_help_names) = {
    ref_a68851_0, ref_a68881_0, ref_a68882_0,
    ref_a6885168881, ref_a6885168882,
};
static uint8_t alignment_186[4] CCM1Q_DATA_AT(alignment_186) = {0};
static const char *cpu32_processor_help_names[12] CCM1Q_DATA_AT(cpu32_processor_help_names) = {
    ref_a_cpu32_1, ref_a68330_1, ref_a68331_1,
    ref_a68332_1, ref_a68f333_1, ref_a68334_1,
    ref_a68340_1, ref_a68341_1, ref_a_cpu32p_1,
    ref_a68349_1, ref_a68360_1, ref_a_cpu32x_0,
};
static uint8_t alignment_188[8] CCM1Q_DATA_AT(alignment_188) = {0};
static const char *coldfire_processor_help_names[7] CCM1Q_DATA_AT(coldfire_processor_help_names) = {
    ref_a_mcf5200, ref_a_mcf5202, ref_a_mcf5203,
    ref_a_mcf5204, ref_a_mcf5206, ref_a_mcf5206e,
    ref_a_mcf5307,
};
static uint8_t storage_30[12] CCM1Q_DATA_AT(storage_30) = {0};
static int32_t register_part_layout CCM1Q_DATA_AT(register_part_layout) = 0;
static uint8_t alignment_190[4] CCM1Q_DATA_AT(alignment_190) = {0};
static uint8_t record_bytes_84[24] CCM1Q_DATA_AT(record_bytes_84) = {
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x23, 0x01, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static uint32_t byte_order_word CCM1Q_DATA_AT(byte_order_word) = 0x01234567;
static uint8_t alignment_192[4] CCM1Q_DATA_AT(alignment_192) = {0};
/* Processor and feature selectors in profile matching order. */
static unsigned short m68000_profile_selectors[] CCM1Q_DATA_AT(m68000_profile_selectors) = {
    TARGET_MAGIC_M68000, TARGET_MAGIC_CPU00, TARGET_MAGIC_M68HC000, TARGET_MAGIC_M68EC000,
    TARGET_MAGIC_M68008, TARGET_MAGIC_M68302, TARGET_MAGIC_M68306, TARGET_MAGIC_M68307,
    TARGET_MAGIC_M68322, TARGET_MAGIC_M68328, TARGET_MAGIC_M68356, 0,
};
static unsigned short scc68070_profile_selectors[] CCM1Q_DATA_AT(scc68070_profile_selectors) = {
    TARGET_MAGIC_SCC68070, 0,
};
static unsigned short m68010_profile_selectors[] CCM1Q_DATA_AT(m68010_profile_selectors) = {
    TARGET_MAGIC_M68010, 0,
};
static unsigned short m68020_profile_selectors[] CCM1Q_DATA_AT(m68020_profile_selectors) = {
    TARGET_MAGIC_M68020, 0,
};
static unsigned short m68030_profile_selectors[] CCM1Q_DATA_AT(m68030_profile_selectors) = {
    TARGET_MAGIC_M68030, 0,
};
static unsigned short m68040_profile_selectors[] CCM1Q_DATA_AT(m68040_profile_selectors) = {
    TARGET_MAGIC_M68040, 0,
};
static unsigned short m68060_profile_selectors[] CCM1Q_DATA_AT(m68060_profile_selectors) = {
    TARGET_MAGIC_M68060, 0,
};
static unsigned short cpu32_profile_selectors[] CCM1Q_DATA_AT(cpu32_profile_selectors) = {
    TARGET_MAGIC_CPU32, TARGET_MAGIC_M68331, TARGET_MAGIC_M68332, TARGET_MAGIC_M68333,
    TARGET_MAGIC_M68334, 0, 0, 0,
};
static unsigned short m68330_profile_selectors[] CCM1Q_DATA_AT(m68330_profile_selectors) = {
    TARGET_MAGIC_M68330, TARGET_MAGIC_M68340, TARGET_MAGIC_M68341, 0,
};
static unsigned short cpu32p_profile_selectors[] CCM1Q_DATA_AT(cpu32p_profile_selectors) = {
    TARGET_MAGIC_CPU32P, 0,
};
static unsigned short m68349_profile_selectors[] CCM1Q_DATA_AT(m68349_profile_selectors) = {
    TARGET_MAGIC_M68349, 0,
};
static unsigned short m68360_profile_selectors[] CCM1Q_DATA_AT(m68360_profile_selectors) = {
    TARGET_MAGIC_M68360, 0,
};
static unsigned short m68ec030_profile_selectors[] CCM1Q_DATA_AT(m68ec030_profile_selectors) = {
    TARGET_MAGIC_M68EC030, 0,
};
static unsigned short m68ec040_profile_selectors[] CCM1Q_DATA_AT(m68ec040_profile_selectors) = {
    TARGET_MAGIC_M68EC040, TARGET_MAGIC_MCF5102, 0, 0,
};
static unsigned short m68lc040_profile_selectors[] CCM1Q_DATA_AT(m68lc040_profile_selectors) = {
    TARGET_MAGIC_M68LC040, 0,
};
static unsigned short m68ec060_profile_selectors[] CCM1Q_DATA_AT(m68ec060_profile_selectors) = {
    TARGET_MAGIC_M68EC060, 0,
};
static unsigned short m68lc060_profile_selectors[] CCM1Q_DATA_AT(m68lc060_profile_selectors) = {
    TARGET_MAGIC_M68LC060, 0, 0, 0,
};
static unsigned short coldfire_base_profile_selectors[] CCM1Q_DATA_AT(coldfire_base_profile_selectors) = {
    TARGET_MAGIC_DEFAULT_COLDFIRE, 0x0a01, 0, 0,
};
static unsigned short coldfire_profile_02_selectors[] CCM1Q_DATA_AT(coldfire_profile_02_selectors) = {
    0x0a02, 0x0a03, 0, 0,
};
static unsigned short coldfire_profile_11_selectors[] CCM1Q_DATA_AT(coldfire_profile_11_selectors) = {
    0x0a11, 0x0a10, 0, 0,
};
static unsigned short coldfire_profile_12_selectors[] CCM1Q_DATA_AT(coldfire_profile_12_selectors) = {
    0x0a12, 0,
};
static unsigned short coldfire_profile_20_selectors[] CCM1Q_DATA_AT(coldfire_profile_20_selectors) = {
    0x0a20, 0,
};
static unsigned short mmu_option_selectors[] CCM1Q_DATA_AT(mmu_option_selectors) = {
    TARGET_OPTION_68851, 0, 0, 0,
};
static unsigned short fpu_option_selectors[] CCM1Q_DATA_AT(fpu_option_selectors) = {
    TARGET_OPTION_68881, TARGET_OPTION_68882, 0, 0,
};

/* Default CPU profiles selected by the processor magic word. */
static SdsTargetProfileEntry target_processor_profiles[23] CCM1Q_DATA_AT(target_processor_profiles) = {
    { .selectors = ref_m68000_profile_selectors,
      .profile = { .instruction_features = 0x2000, .addressing_features = 0x0001,
                   .auxiliary_features = 0x00000001, .cpu_flags = 0x00000001 } },
    { .selectors = ref_scc68070_profile_selectors,
      .profile = { .instruction_features = 0x2001, .addressing_features = 0x0001,
                   .auxiliary_features = 0x00000001, .cpu_flags = 0x00000001 } },
    { .selectors = ref_m68010_profile_selectors,
      .profile = { .instruction_features = 0x2001, .addressing_features = 0x0001,
                   .auxiliary_features = 0x0000000d, .cpu_flags = 0x0003a021 } },
    { .selectors = ref_m68020_profile_selectors,
      .profile = { .instruction_features = 0x201f, .addressing_features = 0x0007,
                   .auxiliary_features = 0x0000007d, .cpu_flags = 0xf003fbb9 } },
    { .selectors = ref_m68030_profile_selectors,
      .profile = { .instruction_features = 0x201f, .addressing_features = 0x0007,
                   .auxiliary_features = 0x00008f7d, .cpu_flags = 0xf00bfbb1 } },
    { .selectors = ref_m68040_profile_selectors,
      .profile = { .instruction_features = 0x221f, .addressing_features = 0x0007,
                   .auxiliary_features = 0x0007003f, .cpu_flags = 0xf017f7b7 } },
    { .selectors = ref_m68060_profile_selectors,
      .profile = { .instruction_features = 0x23df, .addressing_features = 0x0007,
                   .auxiliary_features = 0x0039002f, .cpu_flags = 0xfb07f7b7 } },
    { .selectors = ref_cpu32_profile_selectors,
      .profile = { .instruction_features = 0x3013, .addressing_features = 0x0003,
                   .auxiliary_features = 0x0000000d, .cpu_flags = 0xf103f261 } },
    { .selectors = ref_m68330_profile_selectors,
      .profile = { .instruction_features = 0x3413, .addressing_features = 0x0003,
                   .auxiliary_features = 0x0000000d, .cpu_flags = 0xf103f261 } },
    { .selectors = ref_cpu32p_profile_selectors,
      .profile = { .instruction_features = 0x301f, .addressing_features = 0x0003,
                   .auxiliary_features = 0x0000000d, .cpu_flags = 0xf103f261 } },
    { .selectors = ref_m68349_profile_selectors,
      .profile = { .instruction_features = 0x341f, .addressing_features = 0x0003,
                   .auxiliary_features = 0x0000000d, .cpu_flags = 0xf103f261 } },
    { .selectors = ref_m68360_profile_selectors,
      .profile = { .instruction_features = 0x3c1f, .addressing_features = 0x0003,
                   .auxiliary_features = 0x0000000d, .cpu_flags = 0xf103f261 } },
    { .selectors = ref_m68ec030_profile_selectors,
      .profile = { .instruction_features = 0x201f, .addressing_features = 0x0007,
                   .auxiliary_features = 0x0000817d, .cpu_flags = 0xf043fbb1 } },
    { .selectors = ref_m68ec040_profile_selectors,
      .profile = { .instruction_features = 0x221f, .addressing_features = 0x0007,
                   .auxiliary_features = 0x0001003d, .cpu_flags = 0xf087f7b1 } },
    { .selectors = ref_m68lc040_profile_selectors,
      .profile = { .instruction_features = 0x221f, .addressing_features = 0x0007,
                   .auxiliary_features = 0x0007003d, .cpu_flags = 0xf017f7b1 } },
    { .selectors = ref_m68ec060_profile_selectors,
      .profile = { .instruction_features = 0x225f, .addressing_features = 0x0007,
                   .auxiliary_features = 0x0031002d, .cpu_flags = 0xf507f7b1 } },
    { .selectors = ref_m68lc060_profile_selectors,
      .profile = { .instruction_features = 0x225f, .addressing_features = 0x0007,
                   .auxiliary_features = 0x0039002d, .cpu_flags = 0xf307f7b1 } },
    { .selectors = ref_coldfire_base_profile_selectors,
      .profile = { .instruction_features = 0x8008, .addressing_features = 0x0007,
                   .auxiliary_features = 0x10000004, .cpu_flags = 0x7081d491 } },
    { .selectors = ref_coldfire_profile_02_selectors,
      .profile = { .instruction_features = 0x8008, .addressing_features = 0x0007,
                   .auxiliary_features = 0x38000024, .cpu_flags = 0x7081d491 } },
    { .selectors = ref_coldfire_profile_11_selectors,
      .profile = { .instruction_features = 0x8008, .addressing_features = 0x0007,
                   .auxiliary_features = 0xf8000024, .cpu_flags = 0x7081d491 } },
    { .selectors = ref_coldfire_profile_12_selectors,
      .profile = { .instruction_features = 0x8008, .addressing_features = 0x0007,
                   .auxiliary_features = 0xfc000024, .cpu_flags = 0x7081d491 } },
    { .selectors = ref_coldfire_profile_20_selectors,
      .profile = { .instruction_features = 0x8008, .addressing_features = 0x0007,
                   .auxiliary_features = 0xfe000024, .cpu_flags = 0x7081d491 } },
    {0},
};
static uint8_t storage_32[4] CCM1Q_DATA_AT(storage_32) = {0};

/* Optional processor features merged into the selected profile. */
static SdsTargetProfileEntry target_option_profiles[3] CCM1Q_DATA_AT(target_option_profiles) = {
    { .selectors = ref_mmu_option_selectors,
      .profile = { .instruction_features = 0x0000, .addressing_features = 0x0000,
                   .auxiliary_features = 0x00007f00, .cpu_flags = 0x00200000 } },
    { .selectors = ref_fpu_option_selectors,
      .profile = { .instruction_features = 0x0020, .addressing_features = 0x0000,
                   .auxiliary_features = 0x00000002, .cpu_flags = 0x08000002 } },
    {0},
};
static uint8_t storage_34[4] CCM1Q_DATA_AT(storage_34) = {0};
static char text_cc68000[8] CCM1Q_DATA_AT(text_cc68000) = "cc68000";

/* Register spelling table in backend register-index order. */
static const char * register_names[25] CCM1Q_DATA_AT(register_names) = {
    ref_text_d0,
    ref_text_d1,
    ref_text_d2,
    ref_text_d3,
    ref_text_d4,
    ref_text_d5,
    ref_text_d6,
    ref_text_d7,
    ref_text_a0,
    ref_text_a1,
    ref_text_a2,
    ref_text_a3,
    ref_text_a4,
    ref_text_a5,
    ref_text_a6_4,
    ref_text_a7_6,
    ref_text_fp0,
    ref_text_fp1,
    ref_text_fp2,
    ref_text_fp3,
    ref_text_fp4,
    ref_text_fp5,
    ref_text_fp6,
    ref_text_fp7,
    0,
};
static uint8_t storage_36[4] CCM1Q_DATA_AT(storage_36) = {0};

/* Branch condition spellings used by the assembly emitter. */
static const char * branch_condition_names[23] CCM1Q_DATA_AT(branch_condition_names) = {
    ref_string_51,
    ref_text_eq,
    ref_text_ne,
    ref_text_lt,
    ref_text_ge,
    ref_text_gt,
    ref_text_le,
    ref_text_lo,
    ref_text_hs,
    ref_text_hi,
    ref_text_ls,
    ref_text_t_0,
    ref_float_condition_false_suffix,
    ref_text_eq_0,
    ref_text_ne_0,
    ref_text_gt_0,
    ref_text_ngt,
    ref_text_ge_0,
    ref_text_nge,
    ref_text_lt_0,
    ref_text_nlt,
    ref_text_le_0,
    ref_text_nle,
};
static uint8_t alignment_194[4] CCM1Q_DATA_AT(alignment_194) = {0};
static const void * link_address_131 CCM1Q_DATA_AT(link_address_131) = ref_a20;
static uint8_t float_rules_flag CCM1Q_DATA_AT(float_rules_flag) = 0;
static uint8_t alignment_196[3] CCM1Q_DATA_AT(alignment_196) = {0};
static uint8_t record_bytes_86[96] CCM1Q_DATA_AT(record_bytes_86) = {
    0x26, 0x30, 0x26, 0x00, 0x26, 0x30, 0x26, 0x00, 0x26, 0x30, 0x26, 0x00,
    0x26, 0x30, 0x26, 0x00, 0x26, 0x30, 0x26, 0x00, 0x26, 0x30, 0x26, 0x00,
    0x26, 0x30, 0x26, 0x00, 0x26, 0x30, 0x26, 0x00, 0x26, 0x30, 0x26, 0x00,
    0x26, 0x30, 0x26, 0x00, 0x26, 0x30, 0x26, 0x00, 0x26, 0x30, 0x26, 0x00,
    0x26, 0x30, 0x26, 0x00, 0x26, 0x30, 0x26, 0x00, 0x26, 0x30, 0x26, 0x00,
    0x26, 0x30, 0x26, 0x00, 0x26, 0x30, 0x26, 0x00, 0x26, 0x30, 0x26, 0x00,
    0x26, 0x30, 0x26, 0x00, 0x26, 0x30, 0x26, 0x00, 0x26, 0x30, 0x26, 0x00,
    0x26, 0x30, 0x26, 0x00, 0x26, 0x30, 0x26, 0x00, 0x26, 0x30, 0x26, 0x00,
};

/* Register placeholders in the same index order as the register names. */
static const char * register_placeholders[24] CCM1Q_DATA_AT(register_placeholders) = {
    ref_string_3,
    ref_string_5,
    ref_string_7,
    ref_string_9,
    ref_string_11,
    ref_string_13,
    ref_string_15,
    ref_string_17,
    ref_string_19,
    ref_string_21,
    ref_string_23,
    ref_string_25,
    ref_string_27,
    ref_string_29,
    ref_string_31,
    ref_string_33,
    ref_string_35,
    ref_string_37,
    ref_string_39,
    ref_string_41,
    ref_string_43,
    ref_string_45,
    ref_string_47,
    ref_string_49,
};
static uint8_t shift_registers_allowed CCM1Q_DATA_AT(shift_registers_allowed) = 1;
static uint8_t alignment_198[3] CCM1Q_DATA_AT(alignment_198) = {0};
static uint8_t register_count CCM1Q_DATA_AT(register_count) = 0x18;
static uint8_t alignment_200[3] CCM1Q_DATA_AT(alignment_200) = {0};
static uint8_t reuse_address_nodes CCM1Q_DATA_AT(reuse_address_nodes) = 1;
static uint8_t alignment_202[3] CCM1Q_DATA_AT(alignment_202) = {0};
static uint8_t shift_assignments_normalized CCM1Q_DATA_AT(shift_assignments_normalized) = 1;
static uint8_t alignment_204[3] CCM1Q_DATA_AT(alignment_204) = {0};
static uint8_t split_constant_compound_assignments CCM1Q_DATA_AT(split_constant_compound_assignments) = 1;
static uint8_t alignment_206[7] CCM1Q_DATA_AT(alignment_206) = {0};
/* Natural object alignment for each size reported by the target type table. */
static char type_alignment_by_size[16] CCM1Q_DATA_AT(type_alignment_by_size) = {
    [0] = 1,
    [1] = 1,
    [2] = 2,
    [4] = 2,
    [8] = 2,
};
static uint8_t record_bytes_88[88] CCM1Q_DATA_AT(record_bytes_88) = {
    0xff, 0xff, 0x02, 0x00, 0x04, 0x00, 0x00, 0x00, 0x01, 0x00, 0xfe, 0xff,
    0x04, 0x00, 0x00, 0x00, 0x02, 0x00, 0xfc, 0xff, 0x00, 0x00, 0x00, 0x00,
    0x02, 0x00, 0xfc, 0xff, 0x00, 0x00, 0x00, 0x00, 0xfc, 0xff, 0x08, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0xf8, 0xff, 0x00, 0x00, 0x00, 0x00,
    0x04, 0x00, 0xf8, 0xff, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0xfc, 0xff,
    0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0xfc, 0xff, 0x00, 0x00, 0x00, 0x00,
    0xfe, 0xff, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0xff, 0x04, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static uint8_t size_type_signed CCM1Q_DATA_AT(size_type_signed) = 1;
static uint8_t alignment_208[3] CCM1Q_DATA_AT(alignment_208) = {0};
static char target_name_68000[8] CCM1Q_DATA_AT(target_name_68000) = "68000";
static char target_name_cpu00[8] CCM1Q_DATA_AT(target_name_cpu00) = "CPU00";
static char target_name_68010[8] CCM1Q_DATA_AT(target_name_68010) = "68010";
static char target_name_68020[8] CCM1Q_DATA_AT(target_name_68020) = "68020";
static char target_name_68030[8] CCM1Q_DATA_AT(target_name_68030) = "68030";
static char target_name_68040[8] CCM1Q_DATA_AT(target_name_68040) = "68040";
static char target_name_68060[8] CCM1Q_DATA_AT(target_name_68060) = "68060";
static char target_name_mcf5102[8] CCM1Q_DATA_AT(target_name_mcf5102) = "MCF5102";
static char target_name_cpu32[8] CCM1Q_DATA_AT(target_name_cpu32) = "CPU32";
static char target_name_cpu32p[8] CCM1Q_DATA_AT(target_name_cpu32p) = "CPU32P";
static char target_name_68ec030[8] CCM1Q_DATA_AT(target_name_68ec030) = "68EC030";
static char target_name_68ec040[8] CCM1Q_DATA_AT(target_name_68ec040) = "68EC040";
static char target_name_68lc040[8] CCM1Q_DATA_AT(target_name_68lc040) = "68LC040";
static char target_name_68ec060[8] CCM1Q_DATA_AT(target_name_68ec060) = "68EC060";
static char target_name_68lc060[8] CCM1Q_DATA_AT(target_name_68lc060) = "68LC060";
static char target_name_68hc000[8] CCM1Q_DATA_AT(target_name_68hc000) = "68HC000";
static char target_name_68ec000[8] CCM1Q_DATA_AT(target_name_68ec000) = "68EC000";
static char target_name_68008[8] CCM1Q_DATA_AT(target_name_68008) = "68008";
static char target_name_68302[8] CCM1Q_DATA_AT(target_name_68302) = "68302";
static char target_name_68306[8] CCM1Q_DATA_AT(target_name_68306) = "68306";
static char target_name_68307[8] CCM1Q_DATA_AT(target_name_68307) = "68307";
static char target_name_68322[8] CCM1Q_DATA_AT(target_name_68322) = "68322";
static char target_name_68328[8] CCM1Q_DATA_AT(target_name_68328) = "68328";
static char target_name_68356[8] CCM1Q_DATA_AT(target_name_68356) = "68356";
static char target_name_scc68070[12] CCM1Q_DATA_AT(target_name_scc68070) = "SCC68070";
static char target_name_tmp68301[12] CCM1Q_DATA_AT(target_name_tmp68301) = "TMP68301";
static char target_name_tmp68303[12] CCM1Q_DATA_AT(target_name_tmp68303) = "TMP68303";
static char target_name_tmp68305[12] CCM1Q_DATA_AT(target_name_tmp68305) = "TMP68305";
static char target_name_68012[8] CCM1Q_DATA_AT(target_name_68012) = "68012";
static char target_name_68330[8] CCM1Q_DATA_AT(target_name_68330) = "68330";
static char target_name_68331[8] CCM1Q_DATA_AT(target_name_68331) = "68331";
static char target_name_68332[8] CCM1Q_DATA_AT(target_name_68332) = "68332";
static char target_name_68333[8] CCM1Q_DATA_AT(target_name_68333) = "68333";
static char target_name_68f333[8] CCM1Q_DATA_AT(target_name_68f333) = "68F333";
static char target_name_68334[8] CCM1Q_DATA_AT(target_name_68334) = "68334";
static char target_name_68340[8] CCM1Q_DATA_AT(target_name_68340) = "68340";
static char target_name_68341[8] CCM1Q_DATA_AT(target_name_68341) = "68341";
static char target_name_68349[8] CCM1Q_DATA_AT(target_name_68349) = "68349";
static char target_name_68360[8] CCM1Q_DATA_AT(target_name_68360) = "68360";
static char target_name_quicc[8] CCM1Q_DATA_AT(target_name_quicc) = "QUICC";
static char target_name_cpu32x[8] CCM1Q_DATA_AT(target_name_cpu32x) = "CPU32X";
static char target_name_68ec020[8] CCM1Q_DATA_AT(target_name_68ec020) = "68EC020";
static char target_name_68851[8] CCM1Q_DATA_AT(target_name_68851) = "68851";
static char target_name_68881[8] CCM1Q_DATA_AT(target_name_68881) = "68881";
static char target_name_68882[8] CCM1Q_DATA_AT(target_name_68882) = "68882";
static char text_data_68000[8] CCM1Q_DATA_AT(text_data_68000) = "68000";
static char text_data_68008[8] CCM1Q_DATA_AT(text_data_68008) = "68008";
static char text_data_68010[8] CCM1Q_DATA_AT(text_data_68010) = "68010";
static char text_data_68012[8] CCM1Q_DATA_AT(text_data_68012) = "68012";
static char text_data_68020[8] CCM1Q_DATA_AT(text_data_68020) = "68020";
static char text_data_68030[8] CCM1Q_DATA_AT(text_data_68030) = "68030";
static char text_data_68040[8] CCM1Q_DATA_AT(text_data_68040) = "68040";
static char text_data_68060[8] CCM1Q_DATA_AT(text_data_68060) = "68060";
static char text_mcf5102[8] CCM1Q_DATA_AT(text_mcf5102) = "MCF5102";
static char text_data_68302[8] CCM1Q_DATA_AT(text_data_68302) = "68302";
static char text_data_68306[8] CCM1Q_DATA_AT(text_data_68306) = "68306";
static char text_data_68307[8] CCM1Q_DATA_AT(text_data_68307) = "68307";
static char text_data_68322[8] CCM1Q_DATA_AT(text_data_68322) = "68322";
static char text_data_68328[8] CCM1Q_DATA_AT(text_data_68328) = "68328";
static char text_data_68356[8] CCM1Q_DATA_AT(text_data_68356) = "68356";
static char text_cpu32[8] CCM1Q_DATA_AT(text_cpu32) = "CPU32";
static char text_data_68330[8] CCM1Q_DATA_AT(text_data_68330) = "68330";
static char text_data_68331[8] CCM1Q_DATA_AT(text_data_68331) = "68331";
static char text_data_68332[8] CCM1Q_DATA_AT(text_data_68332) = "68332";
static char text_data_68_f333[8] CCM1Q_DATA_AT(text_data_68_f333) = "68F333";
static char text_data_68334[8] CCM1Q_DATA_AT(text_data_68334) = "68334";
static char text_data_68340[8] CCM1Q_DATA_AT(text_data_68340) = "68340";
static char text_data_68341[8] CCM1Q_DATA_AT(text_data_68341) = "68341";
static char text_cpu32_p[8] CCM1Q_DATA_AT(text_cpu32_p) = "CPU32P";
static char text_data_68349[8] CCM1Q_DATA_AT(text_data_68349) = "68349";
static char text_data_68360[8] CCM1Q_DATA_AT(text_data_68360) = "68360";
static char text_data_68_hc000[8] CCM1Q_DATA_AT(text_data_68_hc000) = "68HC000";
static char text_data_68_ec000[8] CCM1Q_DATA_AT(text_data_68_ec000) = "68EC000";
static char text_data_68_ec020[8] CCM1Q_DATA_AT(text_data_68_ec020) = "68EC020";
static char text_data_68_ec030[8] CCM1Q_DATA_AT(text_data_68_ec030) = "68EC030";
static char text_data_68_ec040[8] CCM1Q_DATA_AT(text_data_68_ec040) = "68EC040";
static char text_data_68_lc040[8] CCM1Q_DATA_AT(text_data_68_lc040) = "68LC040";
static char text_data_68_ec060[8] CCM1Q_DATA_AT(text_data_68_ec060) = "68EC060";
static char text_data_68_lc060[8] CCM1Q_DATA_AT(text_data_68_lc060) = "68LC060";
static char text_scc68070[12] CCM1Q_DATA_AT(text_scc68070) = "SCC68070";
static char text_tmp68301[12] CCM1Q_DATA_AT(text_tmp68301) = "TMP68301";
static char text_tmp68303[12] CCM1Q_DATA_AT(text_tmp68303) = "TMP68303";
static char text_tmp68305[12] CCM1Q_DATA_AT(text_tmp68305) = "TMP68305";
static char text_data_68851[8] CCM1Q_DATA_AT(text_data_68851) = "68851";
static char text_data_68881[8] CCM1Q_DATA_AT(text_data_68881) = "68881";
static char text_data_68882[8] CCM1Q_DATA_AT(text_data_68882) = "68882";
static char text_data_68851_68881[12] CCM1Q_DATA_AT(text_data_68851_68881) = "68851/68881";
static char text_data_68851_68882[12] CCM1Q_DATA_AT(text_data_68851_68882) = "68851/68882";
static char text_cpu32_3[8] CCM1Q_DATA_AT(text_cpu32_3) = "CPU32";
static char text_data_68330_2[8] CCM1Q_DATA_AT(text_data_68330_2) = "68330";
static char text_data_68331_2[8] CCM1Q_DATA_AT(text_data_68331_2) = "68331";
static char text_data_68332_2[8] CCM1Q_DATA_AT(text_data_68332_2) = "68332";
static char text_data_68_f333_2[8] CCM1Q_DATA_AT(text_data_68_f333_2) = "68F333";
static char text_data_68334_2[8] CCM1Q_DATA_AT(text_data_68334_2) = "68334";
static char text_data_68340_2[8] CCM1Q_DATA_AT(text_data_68340_2) = "68340";
static char text_data_68341_2[8] CCM1Q_DATA_AT(text_data_68341_2) = "68341";
static char text_cpu32_p_2[8] CCM1Q_DATA_AT(text_cpu32_p_2) = "CPU32P";
static char text_data_68349_2[8] CCM1Q_DATA_AT(text_data_68349_2) = "68349";
static char text_data_68360_2[8] CCM1Q_DATA_AT(text_data_68360_2) = "68360";
static char text_cpu32_x[8] CCM1Q_DATA_AT(text_cpu32_x) = "CPU32X";
static char text_mcf5200[8] CCM1Q_DATA_AT(text_mcf5200) = "MCF5200";
static char text_mcf5202[8] CCM1Q_DATA_AT(text_mcf5202) = "MCF5202";
static char text_mcf5203[8] CCM1Q_DATA_AT(text_mcf5203) = "MCF5203";
static char text_mcf5204[8] CCM1Q_DATA_AT(text_mcf5204) = "MCF5204";
static char text_mcf5206[8] CCM1Q_DATA_AT(text_mcf5206) = "MCF5206";
static char text_mcf5206_e[12] CCM1Q_DATA_AT(text_mcf5206_e) = "MCF5206E";
static char text_mcf5307[8] CCM1Q_DATA_AT(text_mcf5307) = "MCF5307";
static char text_d0[4] CCM1Q_DATA_AT(text_d0) = "D0";
static char text_d1[4] CCM1Q_DATA_AT(text_d1) = "D1";
static char text_d2[4] CCM1Q_DATA_AT(text_d2) = "D2";
static char text_d3[4] CCM1Q_DATA_AT(text_d3) = "D3";
static char text_d4[4] CCM1Q_DATA_AT(text_d4) = "D4";
static char text_d5[4] CCM1Q_DATA_AT(text_d5) = "D5";
static char text_d6[4] CCM1Q_DATA_AT(text_d6) = "D6";
static char text_d7[4] CCM1Q_DATA_AT(text_d7) = "D7";
static char text_a0[4] CCM1Q_DATA_AT(text_a0) = "A0";
static char text_a1[4] CCM1Q_DATA_AT(text_a1) = "A1";
static char text_a2[4] CCM1Q_DATA_AT(text_a2) = "A2";
static char text_a3[4] CCM1Q_DATA_AT(text_a3) = "A3";
static char text_a4[4] CCM1Q_DATA_AT(text_a4) = "A4";
static char text_a5[4] CCM1Q_DATA_AT(text_a5) = "A5";
static char text_a6_4[4] CCM1Q_DATA_AT(text_a6_4) = "A6";
static char text_a7_6[4] CCM1Q_DATA_AT(text_a7_6) = "A7";
static char text_fp0[4] CCM1Q_DATA_AT(text_fp0) = "FP0";
static char text_fp1[4] CCM1Q_DATA_AT(text_fp1) = "FP1";
static char text_fp2[4] CCM1Q_DATA_AT(text_fp2) = "FP2";
static char text_fp3[4] CCM1Q_DATA_AT(text_fp3) = "FP3";
static char text_fp4[4] CCM1Q_DATA_AT(text_fp4) = "FP4";
static char text_fp5[4] CCM1Q_DATA_AT(text_fp5) = "FP5";
static char text_fp6[4] CCM1Q_DATA_AT(text_fp6) = "FP6";
static char text_fp7[4] CCM1Q_DATA_AT(text_fp7) = "FP7";
static uint8_t storage_38[4] CCM1Q_DATA_AT(storage_38) = {0};
static char text_eq[4] CCM1Q_DATA_AT(text_eq) = "EQ";
static char text_ne[4] CCM1Q_DATA_AT(text_ne) = "NE";
static char text_lt[4] CCM1Q_DATA_AT(text_lt) = "LT";
static char text_ge[4] CCM1Q_DATA_AT(text_ge) = "GE";
static char text_gt[4] CCM1Q_DATA_AT(text_gt) = "GT";
static char text_le[4] CCM1Q_DATA_AT(text_le) = "LE";
static char text_lo[4] CCM1Q_DATA_AT(text_lo) = "LO";
static char text_hs[4] CCM1Q_DATA_AT(text_hs) = "HS";
static char text_hi[4] CCM1Q_DATA_AT(text_hi) = "HI";
static char text_ls[4] CCM1Q_DATA_AT(text_ls) = "LS";
static char text_t_0[4] CCM1Q_DATA_AT(text_t_0) = "T";
static char float_condition_false_suffix[4] CCM1Q_DATA_AT(float_condition_false_suffix) = "F";
static char text_eq_0[4] CCM1Q_DATA_AT(text_eq_0) = "EQ";
static char text_ne_0[4] CCM1Q_DATA_AT(text_ne_0) = "NE";
static char text_gt_0[4] CCM1Q_DATA_AT(text_gt_0) = "GT";
static char text_ngt[4] CCM1Q_DATA_AT(text_ngt) = "NGT";
static char text_ge_0[4] CCM1Q_DATA_AT(text_ge_0) = "GE";
static char text_nge[4] CCM1Q_DATA_AT(text_nge) = "NGE";
static char text_lt_0[4] CCM1Q_DATA_AT(text_lt_0) = "LT";
static char text_nlt[4] CCM1Q_DATA_AT(text_nlt) = "NLT";
static char text_le_0[4] CCM1Q_DATA_AT(text_le_0) = "LE";
static char text_nle[4] CCM1Q_DATA_AT(text_nle) = "NLE";
static char a20[4] CCM1Q_DATA_AT(a20) = "20";
static char text_trgt_init[12] CCM1Q_DATA_AT(text_trgt_init) = "trgt_init";
static char text_trgt_init_2[12] CCM1Q_DATA_AT(text_trgt_init_2) = "trgt_init";
static char text_align[12] CCM1Q_DATA_AT(text_align) = "\t.ALIGN\t";
static char text_ds_b[8] CCM1Q_DATA_AT(text_ds_b) = "\tDS.B\t";
static char text_dc_b[8] CCM1Q_DATA_AT(text_dc_b) = "\tDC.B\t";
static char text_dc_w_2[8] CCM1Q_DATA_AT(text_dc_w_2) = "\tDC.W\t";
static char text_dc_l_2[8] CCM1Q_DATA_AT(text_dc_l_2) = "\tDC.L\t";
static char text_xdef[8] CCM1Q_DATA_AT(text_xdef) = "\tXDEF\t";
static char text_option[12] CCM1Q_DATA_AT(text_option) = "\t.OPTION\t";
static char text_section[12] CCM1Q_DATA_AT(text_section) = "\tSECTION\t";
static char text_noaligndc[16] CCM1Q_DATA_AT(text_noaligndc) = "\t.NOALIGNDC\n";
static char text_small[12] CCM1Q_DATA_AT(text_small) = "\t.SMALL\n";
static char text_optbrl[12] CCM1Q_DATA_AT(text_optbrl) = "\t.OPTBRL\n";
static char text_s_code_for_a_function_must_fit_i[48] CCM1Q_DATA_AT(text_s_code_for_a_function_must_fit_i) = "%s code for a function must fit in 32K bytes";
static uint8_t a6_form_text_0[4] CCM1Q_DATA_AT(a6_form_text_0) = {0};
static char a6_form_text_1[8] CCM1Q_DATA_AT(a6_form_text_1) = "(A6)";
static uint8_t a6_form_text_4[4] CCM1Q_DATA_AT(a6_form_text_4) = {0};
static char a6_form_text_5[8] CCM1Q_DATA_AT(a6_form_text_5) = "(A6)";
static char a6_form_text_2[4] CCM1Q_DATA_AT(a6_form_text_2) = " ";
static char a6_form_text_3[8] CCM1Q_DATA_AT(a6_form_text_3) = "(A6)";
static uint8_t a6_form_text_6[4] CCM1Q_DATA_AT(a6_form_text_6) = {0};
static char a6_form_text_7[8] CCM1Q_DATA_AT(a6_form_text_7) = "(A6)";
static char text_data_998_2[8] CCM1Q_DATA_AT(text_data_998_2) = "%-_998";
static char a7_form_text_0[4] CCM1Q_DATA_AT(a7_form_text_0) = "%";
static char a7_form_text_1[8] CCM1Q_DATA_AT(a7_form_text_1) = "(A7)";
static char text_data_998_4[8] CCM1Q_DATA_AT(text_data_998_4) = "%-_998";
static char a7_form_text_4[4] CCM1Q_DATA_AT(a7_form_text_4) = "%";
static char a7_form_text_5[8] CCM1Q_DATA_AT(a7_form_text_5) = "(A7)";
static char a7_form_text_2[4] CCM1Q_DATA_AT(a7_form_text_2) = "%+";
static char a7_form_text_3[8] CCM1Q_DATA_AT(a7_form_text_3) = "(A7)";
static char a7_form_text_6[4] CCM1Q_DATA_AT(a7_form_text_6) = "%+";
static char a7_form_text_7[8] CCM1Q_DATA_AT(a7_form_text_7) = "(A7)";
static char call_fragment_x_text[8] CCM1Q_DATA_AT(call_fragment_x_text) = "BSR\t";
static uint8_t call_fragment_y_text[4] CCM1Q_DATA_AT(call_fragment_y_text) = {0};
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
static char a8[2] CCM1Q_DATA_AT(a8) = "8";
static uint8_t record_bytes_90[110] CCM1Q_DATA_AT(record_bytes_90) = {
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00,
};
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
    &rule_operand_register_form_9,
    &rule_operand_register_form_10,
    &rule_operand_register_form_11,
    &rule_operand_register_form_12,
    &rule_operand_register_form_13,
    &rule_operand_register_form_14,
    &rule_operand_register_form_15,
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
static char text_tmpneeds_d[12] CCM1Q_DATA_AT(text_tmpneeds_d) = "tmpneeds %d";
static char text_ld[4] CCM1Q_DATA_AT(text_ld) = "%ld";
static char text_flt_08_08l_x_08_08l_x[24] CCM1Q_DATA_AT(text_flt_08_08l_x_08_08l_x) = "flt:%08.08lX%08.08lX";
static char expression_open_parenthesis[4] CCM1Q_DATA_AT(expression_open_parenthesis) = "( ";
static char text_s_0[8] CCM1Q_DATA_AT(text_s_0) = " %s ";
static char expression_close_parenthesis[4] CCM1Q_DATA_AT(expression_close_parenthesis) = " )";
static char conditional_open_parenthesis[4] CCM1Q_DATA_AT(conditional_open_parenthesis) = "( ";
static char conditional_then_separator[8] CCM1Q_DATA_AT(conditional_then_separator) = " ) \077 (";
static char conditional_else_separator[8] CCM1Q_DATA_AT(conditional_else_separator) = " ) : (";
static char conditional_close_parenthesis[4] CCM1Q_DATA_AT(conditional_close_parenthesis) = " )";
static char text_s_1[4] CCM1Q_DATA_AT(text_s_1) = "%s(";
static char text_enone[8] CCM1Q_DATA_AT(text_enone) = "ENONE";
static char text_estk[8] CCM1Q_DATA_AT(text_estk) = "ESTK";
static char text_econd[8] CCM1Q_DATA_AT(text_econd) = "ECOND:";
static char text_ereg_unchosen[16] CCM1Q_DATA_AT(text_ereg_unchosen) = "EREG:unchosen";
static char text_s_2[8] CCM1Q_DATA_AT(text_s_2) = "& %s";
static char text_pc[8] CCM1Q_DATA_AT(text_pc) = "(pc)";
static char text_ld_0[4] CCM1Q_DATA_AT(text_ld_0) = "%ld";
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
static char text_side[8] CCM1Q_DATA_AT(text_side) = "side";
static char text_data_15s_s_s[16] CCM1Q_DATA_AT(text_data_15s_s_s) = "  %-15s%*s%s";
static char conditional_type_dump_then[4] CCM1Q_DATA_AT(conditional_type_dump_then) = "\077";
static char conditional_type_dump_else[4] CCM1Q_DATA_AT(conditional_type_dump_else) = ":";
static char type_dump_comment_prefix[8] CCM1Q_DATA_AT(type_dump_comment_prefix) = ";   ";
static char type_dump_open_parenthesis[4] CCM1Q_DATA_AT(type_dump_open_parenthesis) = "(";
static char type_dump_close_parenthesis[4] CCM1Q_DATA_AT(type_dump_close_parenthesis) = ")";
static char text_c_0[4] CCM1Q_DATA_AT(text_c_0) = "c";
static char text_v_0[4] CCM1Q_DATA_AT(text_v_0) = "v";
static char type_dump_line_end[4] CCM1Q_DATA_AT(type_dump_line_end) = "\n";
static uint8_t empty_type_dump_suffix_storage[8] CCM1Q_DATA_AT(empty_type_dump_suffix_storage) = {0};
static char type_dump_separator[4] CCM1Q_DATA_AT(type_dump_separator) = " ";
static char text_data_15s_s_s_s[16] CCM1Q_DATA_AT(text_data_15s_s_s_s) = "  %-15s%*s%s%s";
static char block_dump_separator[12] CCM1Q_DATA_AT(block_dump_separator) = "----------\n";
static uint8_t storage_40[4] CCM1Q_DATA_AT(storage_40) = {0};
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
static char state_18[4] CCM1Q_DATA_AT(state_18) = {0};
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
static uint32_t value_6 CCM1Q_DATA_AT(value_6) = ('K' << 16) | ('N' << 8) | 'U';
static char text_poss[8] CCM1Q_DATA_AT(text_poss) = "POSS";
static char text_yes[4] CCM1Q_DATA_AT(text_yes) = "YES";
static char text_no[4] CCM1Q_DATA_AT(text_no) = "NO";
static char text_yesp[8] CCM1Q_DATA_AT(text_yesp) = "YESP";
static char text_move[8] CCM1Q_DATA_AT(text_move) = "MOVE";
static char unknown_object_invariance_text[4] CCM1Q_DATA_AT(unknown_object_invariance_text) = "\077\077\077";
static char text_inv_s[12] CCM1Q_DATA_AT(text_inv_s) = ", inv:%s";
static char text_ss_0[8] CCM1Q_DATA_AT(text_ss_0) = "%s%s";
static char object_flag_separator[4] CCM1Q_DATA_AT(object_flag_separator) = "|";
static char text_bb_clnens_unknown_action_1[32] CCM1Q_DATA_AT(text_bb_clnens_unknown_action_1) = "bb_clnens - unknown action 1";
static char text_bb_chkens_unknown_block_exit_1[36] CCM1Q_DATA_AT(text_bb_chkens_unknown_block_exit_1) = "bb_chkens - unknown block exit 1";
static char text_bb_chkens_unknown_action[28] CCM1Q_DATA_AT(text_bb_chkens_unknown_action) = "bb_chkens - unknown action";
static char text_bb_chkens_unknown_block_exit[32] CCM1Q_DATA_AT(text_bb_chkens_unknown_block_exit) = "bb_chkens - unknown block exit";
static char object_report_heading_rule[12] CCM1Q_DATA_AT(object_report_heading_rule) = "*******\n";
static char text_objects[12] CCM1Q_DATA_AT(text_objects) = "Objects\n";
static char object_report_heading_underline[12] CCM1Q_DATA_AT(object_report_heading_underline) = "*******\n";
static char text_index_ld_4[16] CCM1Q_DATA_AT(text_index_ld_4) = "   Index %ld:";
static char text_var_index_ld[16] CCM1Q_DATA_AT(text_var_index_ld) = " var_index %ld:";
static char text_flags_2[12] CCM1Q_DATA_AT(text_flags_2) = " Flags: ";
static uint8_t storage_42[4] CCM1Q_DATA_AT(storage_42) = {0};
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
static uint8_t storage_44[4] CCM1Q_DATA_AT(storage_44) = {0};
static char text_s_s_ld[12] CCM1Q_DATA_AT(text_s_s_ld) = "_%s%s%ld";
static char definition_report_heading_rule[16] CCM1Q_DATA_AT(definition_report_heading_rule) = "***********\n";
static char text_definitions[16] CCM1Q_DATA_AT(text_definitions) = "Definitions\n";
static char definition_report_heading_underline[16] CCM1Q_DATA_AT(definition_report_heading_underline) = "***********\n";
static char text_free[8] CCM1Q_DATA_AT(text_free) = "(Free) ";
static uint8_t storage_46[4] CCM1Q_DATA_AT(storage_46) = {0};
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
static uint8_t storage_48[4] CCM1Q_DATA_AT(storage_48) = {0};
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
static uint8_t storage_50[4] CCM1Q_DATA_AT(storage_50) = {0};
static char text_invariant_lives_s_s[32] CCM1Q_DATA_AT(text_invariant_lives_s_s) = "   = invariant_lives[ %s%s ]\n";
static char text_invariant_l[68] CCM1Q_DATA_AT(text_invariant_l) = "\n\n********************\nInvariant Load Points\n********************\n";
static char invariant_load_point_address_prefix[4] CCM1Q_DATA_AT(invariant_load_point_address_prefix) = "&";
static uint8_t storage_52[4] CCM1Q_DATA_AT(storage_52) = {0};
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
static uint8_t storage_54[4] CCM1Q_DATA_AT(storage_54) = {0};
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

/* Strategies in the order used to score and emit a switch statement. */
static SdsSwitchStrategy switch_strategies[5] CCM1Q_DATA_AT(switch_strategies) = {
    { .name = ref_text_linearu,
      .cost = { .linearu = callback_jump_table_cost_cost_linearu },
      .emit = { .linearu = callback_switch_linear_emit_linearu },
      .flags = SWITCH_SUPPORTS_FREQUENCY_ORDER },
    { .name = ref_text_direct,
      .cost = { .direct = callback_range_table_cost_cost_direct },
      .emit = { .direct = callback_switch_direct_emit_direct },
      .flags = SWITCH_SUPPORTS_FREQUENCY_ORDER | SWITCH_USES_DIRECT_TABLE },
    { .name = ref_text_linears,
      .cost = { .linears = callback_run_table_cost_cost_linears },
      .emit = { .with_result = callback_switch_linears_emit_with_result },
      .flags = 0 },
    { .name = ref_text_binary,
      .cost = { .binary = callback_packed_table_cost_cost_binary },
      .emit = { .with_result = callback_switch_binary_emit_with_result },
      .flags = 0 },
    { .name = ref_text_sdirect,
      .cost = { .search_direct = callback_offset_table_cost_cost_search_direct },
      .emit = { .search_direct = callback_switch_sdirect_emit_search_direct },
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
static char text_s_9[8] CCM1Q_DATA_AT(text_s_9) = ";%s!";
static char text_forced_to_s[20] CCM1Q_DATA_AT(text_forced_to_s) = "; forced to %s!!";
static char text_cannot_force_switch_to_s[28] CCM1Q_DATA_AT(text_cannot_force_switch_to_s) = "cannot force switch to '%s'";
static char text_forced_back_to_s[24] CCM1Q_DATA_AT(text_forced_back_to_s) = "; forced back to %s!!!";
static char emit_switch_trace_end[4] CCM1Q_DATA_AT(emit_switch_trace_end) = "\n";
static char byte_table_23 CCM1Q_DATA_AT(byte_table_23) = 0x30;
static char a12345678_5[11] CCM1Q_DATA_AT(a12345678_5) = "12345678";
static char byte_table_25 CCM1Q_DATA_AT(byte_table_25) = 0x30;
static char a12345678_6[11] CCM1Q_DATA_AT(a12345678_6) = "12345678";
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
static char text_s_10[8] CCM1Q_DATA_AT(text_s_10) = ",%s\n";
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
static char text_d_28[8] CCM1Q_DATA_AT(text_d_28) = "%d<<28";
static char record_comma_text[4] CCM1Q_DATA_AT(record_comma_text) = ",";
static char text_stdin[8] CCM1Q_DATA_AT(text_stdin) = "stdin";
static char quote_newline_text[4] CCM1Q_DATA_AT(quote_newline_text) = "\"\n";
static char text_main_4[8] CCM1Q_DATA_AT(text_main_4) = "main";
static char text_operator_5[12] CCM1Q_DATA_AT(text_operator_5) = "operator";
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
static const void * assembler_options_text CCM1Q_DATA_AT(assembler_options_text) = ref_data_storage_3;
static const void * align_directive_text CCM1Q_DATA_AT(align_directive_text) = ref_a_align_0;
static const void * ds_b_directive CCM1Q_DATA_AT(ds_b_directive) = ref_a_ds;
static const void * dc_b_directive CCM1Q_DATA_AT(dc_b_directive) = ref_a_db;
static const void * dc_w_directive CCM1Q_DATA_AT(dc_w_directive) = ref_a_dw;
static const void * dc_l_directive CCM1Q_DATA_AT(dc_l_directive) = ref_a_dl;
static const void * export_directive CCM1Q_DATA_AT(export_directive) = ref_a_export;
static const void * option_directive CCM1Q_DATA_AT(option_directive) = ref_a_option_0;
static const void * region_directive CCM1Q_DATA_AT(region_directive) = ref_a_region;
static const void * trailer_line_text CCM1Q_DATA_AT(trailer_line_text) = ref_a_nop;
static uint32_t default_trailer_lines CCM1Q_DATA_AT(default_trailer_lines) = 3;
static uint8_t alignment_210[4] CCM1Q_DATA_AT(alignment_210) = {0};
static const void * a6_offset_forms CCM1Q_DATA_AT(a6_offset_forms) = ref_data_storage_5;
static const void * a6_offset_form_1 CCM1Q_DATA_AT(a6_offset_form_1) = ref_data_slot_115;
static const void * a6_offset_form_2 CCM1Q_DATA_AT(a6_offset_form_2) = ref_data_slot_117;
static const void * a6_offset_form_3 CCM1Q_DATA_AT(a6_offset_form_3) = ref_data_slot_119;
static const void * a6_offset_form_4 CCM1Q_DATA_AT(a6_offset_form_4) = ref_assembly_record_operand_separator;
static uint32_t a6_offset_form_5 CCM1Q_DATA_AT(a6_offset_form_5) = 0;
static uint32_t a6_offset_form_6 CCM1Q_DATA_AT(a6_offset_form_6) = 0;
static uint32_t a6_offset_form_7 CCM1Q_DATA_AT(a6_offset_form_7) = 0;
static const void * a7_offset_forms CCM1Q_DATA_AT(a7_offset_forms) = ref_data_storage_7;
static const void * a7_offset_form_1 CCM1Q_DATA_AT(a7_offset_form_1) = ref_data_slot_121;
static const void * a7_offset_form_2 CCM1Q_DATA_AT(a7_offset_form_2) = ref_data_slot_123;
static const void * a7_offset_form_3 CCM1Q_DATA_AT(a7_offset_form_3) = ref_data_slot_125;
static const void * a7_offset_form_4 CCM1Q_DATA_AT(a7_offset_form_4) = ref_assembly_label_operand_separator;
static uint32_t a7_offset_form_5 CCM1Q_DATA_AT(a7_offset_form_5) = 0;
static uint32_t a7_offset_form_6 CCM1Q_DATA_AT(a7_offset_form_6) = 0;
static uint32_t a7_offset_form_7 CCM1Q_DATA_AT(a7_offset_form_7) = 0;
static uint32_t default_alignment_floor CCM1Q_DATA_AT(default_alignment_floor) = 1;
static uint8_t literal_fold_mode CCM1Q_DATA_AT(literal_fold_mode) = 0;
static uint8_t alignment_212[3] CCM1Q_DATA_AT(alignment_212) = {0};
static uint32_t add_constant_first_threshold CCM1Q_DATA_AT(add_constant_first_threshold) = 1;
static uint8_t narrow_8_allowed CCM1Q_DATA_AT(narrow_8_allowed) = 1;
static uint8_t alignment_214[3] CCM1Q_DATA_AT(alignment_214) = {0};
static uint8_t allow_narrow_unsigned_shift_mode_storage CCM1Q_DATA_AT(allow_narrow_unsigned_shift_mode_storage) = 1;
static uint8_t alignment_216[3] CCM1Q_DATA_AT(alignment_216) = {0};
static uint8_t keep_single_bit_constant_second CCM1Q_DATA_AT(keep_single_bit_constant_second) = 1;
static uint8_t alignment_218[3] CCM1Q_DATA_AT(alignment_218) = {0};
static uint8_t storage_56[4] CCM1Q_DATA_AT(storage_56) = {0};
static char text_align_2[8] CCM1Q_DATA_AT(text_align_2) = "\tALIGN\t";
static char text_ds[8] CCM1Q_DATA_AT(text_ds) = "\tDS\t";
static char text_db[8] CCM1Q_DATA_AT(text_db) = "\tDB\t";
static char text_dw[8] CCM1Q_DATA_AT(text_dw) = "\tDW\t";
static char text_dl[8] CCM1Q_DATA_AT(text_dl) = "\tDL\t";
static char text_export[12] CCM1Q_DATA_AT(text_export) = "\tEXPORT\t";
static char text_option_2[12] CCM1Q_DATA_AT(text_option_2) = "\tOPTION\t";
static char text_region[12] CCM1Q_DATA_AT(text_region) = "\tREGION\t";
static char text_nop[8] CCM1Q_DATA_AT(text_nop) = "\tNOP";
static uint8_t storage_58[16] CCM1Q_DATA_AT(storage_58) = {0};
static char assembly_record_operand_separator[4] CCM1Q_DATA_AT(assembly_record_operand_separator) = " ";
static uint8_t storage_60[16] CCM1Q_DATA_AT(storage_60) = {0};
static char assembly_label_operand_separator[4] CCM1Q_DATA_AT(assembly_label_operand_separator) = " ";
static char text_static_function_s_not_defined[36] CCM1Q_DATA_AT(text_static_function_s_not_defined) = "static function '%s' not defined";
static char text_init_2[8] CCM1Q_DATA_AT(text_init_2) = ":init";
static char str_module_initializer_prefix[4] CCM1Q_DATA_AT(str_module_initializer_prefix) = "_";
static char text_exit[8] CCM1Q_DATA_AT(text_exit) = ":exit";
static char str_module_destructor_prefix[4] CCM1Q_DATA_AT(str_module_destructor_prefix) = "_";
static uint32_t cxx_virtual_cast_thunk_name_table CCM1Q_DATA_AT(cxx_virtual_cast_thunk_name_table) = 0;
static const void * link_addresses_41[4] CCM1Q_DATA_AT(link_addresses_41) = {
    ref_a_ctor_0, ref_a_dtor_0, ref_a_copy,
    ref_a_asgn,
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
static uint8_t cxx_deferred_definition_message CCM1Q_DATA_AT(cxx_deferred_definition_message) = 0x1c;
static uint8_t record_bytes_92[47] CCM1Q_DATA_AT(record_bytes_92) = {
    0x66, 0x75, 0x6e, 0x63, 0x74, 0x69, 0x6f, 0x6e, 0x20, 0x27, 0x25, 0x73,
    0x27, 0x20, 0x63, 0x6f, 0x75, 0x6c, 0x64, 0x20, 0x6e, 0x6f, 0x74, 0x20,
    0x62, 0x65, 0x20, 0x67, 0x65, 0x6e, 0x65, 0x72, 0x61, 0x74, 0x65, 0x64,
    0x20, 0x69, 0x6e, 0x2d, 0x6c, 0x69, 0x6e, 0x65, 0x00, 0x00, 0x00,
};
static char cxx_deferred_destructor_name[4] CCM1Q_DATA_AT(cxx_deferred_destructor_name) = "~";
static char text_vfcall_4[8] CCM1Q_DATA_AT(text_vfcall_4) = "_vfcall";
static char str_virtual_call_helper_parameter[4] CCM1Q_DATA_AT(str_virtual_call_helper_parameter) = {0};
static char text_dovfthk[8] CCM1Q_DATA_AT(text_dovfthk) = "dovfthk";
static char text_this_adj[12] CCM1Q_DATA_AT(text_this_adj) = "_this_adj";
static char str_adjustment_helper_first_parameter[4] CCM1Q_DATA_AT(str_adjustment_helper_first_parameter) = {0};
static char str_adjustment_helper_second_parameter[8] CCM1Q_DATA_AT(str_adjustment_helper_second_parameter) = {0};
static char text_sclneg_bl[18] CCM1Q_DATA_AT(text_sclneg_bl) = "\tS$c\t$l\n\tNEG.B\t$l";
static uint8_t storage_62[6] CCM1Q_DATA_AT(storage_62) = {0};
static char text_sclneg_blext_wl[28] CCM1Q_DATA_AT(text_sclneg_blext_wl) = "\tS$c\t$l\n\tNEG.B\t$l\n\tEXT.W\t$l";
static uint8_t storage_64[4] CCM1Q_DATA_AT(storage_64) = {0};
static char text_sclneg_blext_wle[38] CCM1Q_DATA_AT(text_sclneg_blext_wle) = "\tS$c\t$l\n\tNEG.B\t$l\n\tEXT.W\t$l\n\tEXT.L\t$l";
static uint8_t storage_66[2] CCM1Q_DATA_AT(storage_66) = {0};
static char text_sclneg_blextb_ll[29] CCM1Q_DATA_AT(text_sclneg_blextb_ll) = "\tS$c\t$l\n\tNEG.B\t$l\n\tEXTB.L\t$l";
static uint8_t storage_68[3] CCM1Q_DATA_AT(storage_68) = {0};
static char text_fs_clneg_bl[19] CCM1Q_DATA_AT(text_fs_clneg_bl) = "\tFS$c\t$l\n\tNEG.B\t$l";
static uint8_t storage_70[5] CCM1Q_DATA_AT(storage_70) = {0};
static char text_fs_clneg_blext_wl[29] CCM1Q_DATA_AT(text_fs_clneg_blext_wl) = "\tFS$c\t$l\n\tNEG.B\t$l\n\tEXT.W\t$l";
static uint8_t storage_72[3] CCM1Q_DATA_AT(storage_72) = {0};
static char text_fs_clneg_blext_wl_0[39] CCM1Q_DATA_AT(text_fs_clneg_blext_wl_0) = "\tFS$c\t$l\n\tNEG.B\t$l\n\tEXT.W\t$l\n\tEXT.L\t$l";
static uint8_t storage_74[1] CCM1Q_DATA_AT(storage_74) = {0};
static char text_fs_clneg_blextb_l[30] CCM1Q_DATA_AT(text_fs_clneg_blextb_l) = "\tFS$c\t$l\n\tNEG.B\t$l\n\tEXTB.L\t$l";
static uint8_t storage_76[2] CCM1Q_DATA_AT(storage_76) = {0};
static char text_fb_cgmoveq_l0_lbr[52] CCM1Q_DATA_AT(text_fb_cgmoveq_l0_lbr) = "\tFB$c\t$g\n\tMOVEQ.L\t#0,$l\n\tBRA\t$G\n$g\tMOVEQ.L\t#1,$l\n$G";
static uint8_t storage_78[4] CCM1Q_DATA_AT(storage_78) = {0};
static char text_tst_b_l[10] CCM1Q_DATA_AT(text_tst_b_l) = "\tTST.B\t$l";
static uint8_t storage_80[6] CCM1Q_DATA_AT(storage_80) = {0};
static char text_tst_w_l[10] CCM1Q_DATA_AT(text_tst_w_l) = "\tTST.W\t$l";
static uint8_t storage_82[6] CCM1Q_DATA_AT(storage_82) = {0};
static char text_tst_l_l[10] CCM1Q_DATA_AT(text_tst_l_l) = "\tTST.L\t$l";
static uint8_t storage_84[6] CCM1Q_DATA_AT(storage_84) = {0};
static char text_move_wl1[14] CCM1Q_DATA_AT(text_move_wl1) = "\tMOVE.W\t$l,$1";
static uint8_t storage_86[2] CCM1Q_DATA_AT(storage_86) = {0};
static char text_move_ll1[14] CCM1Q_DATA_AT(text_move_ll1) = "\tMOVE.L\t$l,$1";
static uint8_t storage_88[2] CCM1Q_DATA_AT(storage_88) = {0};
static char text_xntsts_yj1_tst_bd[27] CCM1Q_DATA_AT(text_xntsts_yj1_tst_bd) = "\t$x$N__tsts$y$J1\n\tTST.B\tD0";
static uint8_t storage_90[5] CCM1Q_DATA_AT(storage_90) = {0};
static char text_xntstd_yj1_tst_bd[27] CCM1Q_DATA_AT(text_xntstd_yj1_tst_bd) = "\t$x$N__tstd$y$J1\n\tTST.B\tD0";
static uint8_t storage_92[5] CCM1Q_DATA_AT(storage_92) = {0};
static char text_bftst_lol[19] CCM1Q_DATA_AT(text_bftst_lol) = "\tBFTST\t$l$($O:$L$)";
static uint8_t storage_94[5] CCM1Q_DATA_AT(storage_94) = {0};
static char text_ftst_x_l[11] CCM1Q_DATA_AT(text_ftst_x_l) = "\tFTST.X\t$l";
static uint8_t storage_96[5] CCM1Q_DATA_AT(storage_96) = {0};
static char text_ftst_s_l[11] CCM1Q_DATA_AT(text_ftst_s_l) = "\tFTST.S\t$l";
static uint8_t storage_98[5] CCM1Q_DATA_AT(storage_98) = {0};
static char text_ftst_d_l[11] CCM1Q_DATA_AT(text_ftst_d_l) = "\tFTST.D\t$l";
static uint8_t storage_100[5] CCM1Q_DATA_AT(storage_100) = {0};
static char text_btst_r_l[13] CCM1Q_DATA_AT(text_btst_r_l) = "\tBTST\t#$r,$l";
static uint8_t storage_102[3] CCM1Q_DATA_AT(storage_102) = {0};
static char text_btst_r_8_l[15] CCM1Q_DATA_AT(text_btst_r_8_l) = "\tBTST\t#$r-8,$l";
static uint8_t storage_104[1] CCM1Q_DATA_AT(storage_104) = {0};
static char text_btst_r_l_x1[16] CCM1Q_DATA_AT(text_btst_r_l_x1) = "\tBTST\t#$r,$l:x1";
static char text_btst_r_0x18_l[18] CCM1Q_DATA_AT(text_btst_r_0x18_l) = "\tBTST\t#$r-0x18,$l";
static uint8_t storage_106[6] CCM1Q_DATA_AT(storage_106) = {0};
static char text_btst_r_0x10_l_x1[21] CCM1Q_DATA_AT(text_btst_r_0x10_l_x1) = "\tBTST\t#$r-0x10,$l:x1";
static uint8_t storage_108[3] CCM1Q_DATA_AT(storage_108) = {0};
static char text_btst_r_8_l_x2[18] CCM1Q_DATA_AT(text_btst_r_8_l_x2) = "\tBTST\t#$r-8,$l:x2";
static uint8_t storage_110[6] CCM1Q_DATA_AT(storage_110) = {0};
static char text_btst_r_l_x3[16] CCM1Q_DATA_AT(text_btst_r_l_x3) = "\tBTST\t#$r,$l:x3";
static char text_btst_l_r[13] CCM1Q_DATA_AT(text_btst_l_r) = "\tBTST\t#$l,$r";
static uint8_t storage_112[3] CCM1Q_DATA_AT(storage_112) = {0};
static char text_btst_l_8_r[15] CCM1Q_DATA_AT(text_btst_l_8_r) = "\tBTST\t#$l-8,$r";
static uint8_t storage_114[1] CCM1Q_DATA_AT(storage_114) = {0};
static char text_btst_l_r_x1[16] CCM1Q_DATA_AT(text_btst_l_r_x1) = "\tBTST\t#$l,$r:x1";
static char text_btst_l_0x18_r[18] CCM1Q_DATA_AT(text_btst_l_0x18_r) = "\tBTST\t#$l-0x18,$r";
static uint8_t storage_116[6] CCM1Q_DATA_AT(storage_116) = {0};
static char text_btst_l_0x10_r_x1[21] CCM1Q_DATA_AT(text_btst_l_0x10_r_x1) = "\tBTST\t#$l-0x10,$r:x1";
static uint8_t storage_118[3] CCM1Q_DATA_AT(storage_118) = {0};
static char text_btst_l_8_r_x2[18] CCM1Q_DATA_AT(text_btst_l_8_r_x2) = "\tBTST\t#$l-8,$r:x2";
static uint8_t storage_120[6] CCM1Q_DATA_AT(storage_120) = {0};
static char text_btst_l_r_x3[16] CCM1Q_DATA_AT(text_btst_l_r_x3) = "\tBTST\t#$l,$r:x3";
static char text_subq_b_r_l[16] CCM1Q_DATA_AT(text_subq_b_r_l) = "\tSUBQ.B\t#-$r,$l";
static char text_addq_b_r_l[15] CCM1Q_DATA_AT(text_addq_b_r_l) = "\tADDQ.B\t#$r,$l";
static uint8_t storage_122[1] CCM1Q_DATA_AT(storage_122) = {0};
static char text_add_b_r_l[13] CCM1Q_DATA_AT(text_add_b_r_l) = "\tADD.B\t$r,$l";
static uint8_t storage_124[3] CCM1Q_DATA_AT(storage_124) = {0};
static char text_subq_w_r_l[16] CCM1Q_DATA_AT(text_subq_w_r_l) = "\tSUBQ.W\t#-$r,$l";
static char text_add_w_r_l[13] CCM1Q_DATA_AT(text_add_w_r_l) = "\tADD.W\t$r,$l";
static uint8_t storage_126[3] CCM1Q_DATA_AT(storage_126) = {0};
static char text_addq_w_r_l[15] CCM1Q_DATA_AT(text_addq_w_r_l) = "\tADDQ.W\t#$r,$l";
static uint8_t storage_128[1] CCM1Q_DATA_AT(storage_128) = {0};
static char text_lea_r_l_l[15] CCM1Q_DATA_AT(text_lea_r_l_l) = "\tLEA\t$r($l),$l";
static uint8_t storage_130[1] CCM1Q_DATA_AT(storage_130) = {0};
static char text_subq_l_r_l[16] CCM1Q_DATA_AT(text_subq_l_r_l) = "\tSUBQ.L\t#-$r,$l";
static char text_add_l_r_l[13] CCM1Q_DATA_AT(text_add_l_r_l) = "\tADD.L\t$r,$l";
static uint8_t storage_132[3] CCM1Q_DATA_AT(storage_132) = {0};
static char text_addq_l_r_l[15] CCM1Q_DATA_AT(text_addq_l_r_l) = "\tADDQ.L\t#$r,$l";
static uint8_t storage_134[1] CCM1Q_DATA_AT(storage_134) = {0};
static char text_i_moveq_l_r_1_z_add_l_1_l[33] CCM1Q_DATA_AT(text_i_moveq_l_r_1_z_add_l_1_l) = "$I\tMOVEQ.L\t#$r,$1\n$Z\tADD.L\t$1,$l";
static uint8_t storage_136[7] CCM1Q_DATA_AT(storage_136) = {0};
static char text_x_n_addes_y_j2[18] CCM1Q_DATA_AT(text_x_n_addes_y_j2) = "\t$x$N__addes$y$J2";
static uint8_t storage_138[6] CCM1Q_DATA_AT(storage_138) = {0};
static char text_x_n_added_y_j2[18] CCM1Q_DATA_AT(text_x_n_added_y_j2) = "\t$x$N__added$y$J2";
static uint8_t storage_140[6] CCM1Q_DATA_AT(storage_140) = {0};
static char text_fadd_x_r_l[14] CCM1Q_DATA_AT(text_fadd_x_r_l) = "\tFADD.X\t$r,$l";
static uint8_t storage_142[2] CCM1Q_DATA_AT(storage_142) = {0};
static char text_fadd_s_r_l[15] CCM1Q_DATA_AT(text_fadd_s_r_l) = "\tFADD.S\t#$r,$l";
static uint8_t storage_144[1] CCM1Q_DATA_AT(storage_144) = {0};
static char text_fadd_s_r_l_2[14] CCM1Q_DATA_AT(text_fadd_s_r_l_2) = "\tFADD.S\t$r,$l";
static uint8_t storage_146[2] CCM1Q_DATA_AT(storage_146) = {0};
static char text_fadd_d_r_l[14] CCM1Q_DATA_AT(text_fadd_d_r_l) = "\tFADD.D\t$r,$l";
static uint8_t storage_148[2] CCM1Q_DATA_AT(storage_148) = {0};
static char text_addq_b_r_l_2[16] CCM1Q_DATA_AT(text_addq_b_r_l_2) = "\tADDQ.B\t#-$r,$l";
static char text_subq_b_r_l_2[15] CCM1Q_DATA_AT(text_subq_b_r_l_2) = "\tSUBQ.B\t#$r,$l";
static uint8_t storage_150[1] CCM1Q_DATA_AT(storage_150) = {0};
static char text_sub_b_r_l[13] CCM1Q_DATA_AT(text_sub_b_r_l) = "\tSUB.B\t$r,$l";
static uint8_t storage_152[3] CCM1Q_DATA_AT(storage_152) = {0};
static char text_addq_w_r_l_2[16] CCM1Q_DATA_AT(text_addq_w_r_l_2) = "\tADDQ.W\t#-$r,$l";
static char text_sub_w_r_l[13] CCM1Q_DATA_AT(text_sub_w_r_l) = "\tSUB.W\t$r,$l";
static uint8_t storage_154[3] CCM1Q_DATA_AT(storage_154) = {0};
static char text_subq_w_r_l_2[15] CCM1Q_DATA_AT(text_subq_w_r_l_2) = "\tSUBQ.W\t#$r,$l";
static uint8_t storage_156[1] CCM1Q_DATA_AT(storage_156) = {0};
static char text_sub_w_r_l_2[14] CCM1Q_DATA_AT(text_sub_w_r_l_2) = "\tSUB.W\t#$r,$l";
static uint8_t storage_158[2] CCM1Q_DATA_AT(storage_158) = {0};
static char text_addq_l_r_l_2[16] CCM1Q_DATA_AT(text_addq_l_r_l_2) = "\tADDQ.L\t#-$r,$l";
static char text_sub_l_r_l[13] CCM1Q_DATA_AT(text_sub_l_r_l) = "\tSUB.L\t$r,$l";
static uint8_t storage_160[3] CCM1Q_DATA_AT(storage_160) = {0};
static char text_subq_l_r_l_2[15] CCM1Q_DATA_AT(text_subq_l_r_l_2) = "\tSUBQ.L\t#$r,$l";
static uint8_t storage_162[1] CCM1Q_DATA_AT(storage_162) = {0};
static char text_i_moveq_l_r_1_z_sub_l_1_l[33] CCM1Q_DATA_AT(text_i_moveq_l_r_1_z_sub_l_1_l) = "$I\tMOVEQ.L\t#$r,$1\n$Z\tSUB.L\t$1,$l";
static uint8_t storage_164[7] CCM1Q_DATA_AT(storage_164) = {0};
static char text_x_n_subes_y_j2[18] CCM1Q_DATA_AT(text_x_n_subes_y_j2) = "\t$x$N__subes$y$J2";
static uint8_t storage_166[6] CCM1Q_DATA_AT(storage_166) = {0};
static char text_x_n_subed_y_j2[18] CCM1Q_DATA_AT(text_x_n_subed_y_j2) = "\t$x$N__subed$y$J2";
static uint8_t storage_168[6] CCM1Q_DATA_AT(storage_168) = {0};
static char text_fsub_x_r_l[14] CCM1Q_DATA_AT(text_fsub_x_r_l) = "\tFSUB.X\t$r,$l";
static uint8_t storage_170[2] CCM1Q_DATA_AT(storage_170) = {0};
static char text_fsub_s_r_l[15] CCM1Q_DATA_AT(text_fsub_s_r_l) = "\tFSUB.S\t#$r,$l";
static uint8_t storage_172[1] CCM1Q_DATA_AT(storage_172) = {0};
static char text_fsub_s_r_l_2[14] CCM1Q_DATA_AT(text_fsub_s_r_l_2) = "\tFSUB.S\t$r,$l";
static uint8_t storage_174[2] CCM1Q_DATA_AT(storage_174) = {0};
static char text_fsub_d_r_l[14] CCM1Q_DATA_AT(text_fsub_d_r_l) = "\tFSUB.D\t$r,$l";
static uint8_t storage_176[2] CCM1Q_DATA_AT(storage_176) = {0};
static char text_cmp_b_r_l[13] CCM1Q_DATA_AT(text_cmp_b_r_l) = "\tCMP.B\t$r,$l";
static uint8_t storage_178[3] CCM1Q_DATA_AT(storage_178) = {0};
static char text_cmp_w_r_l[13] CCM1Q_DATA_AT(text_cmp_w_r_l) = "\tCMP.W\t$r,$l";
static uint8_t storage_180[3] CCM1Q_DATA_AT(storage_180) = {0};
static char text_cmp_w_r_l_2[14] CCM1Q_DATA_AT(text_cmp_w_r_l_2) = "\tCMP.W\t#$r,$l";
static uint8_t storage_182[2] CCM1Q_DATA_AT(storage_182) = {0};
static char text_cmp_l_r_l[13] CCM1Q_DATA_AT(text_cmp_l_r_l) = "\tCMP.L\t$r,$l";
static uint8_t storage_184[3] CCM1Q_DATA_AT(storage_184) = {0};
static char text_i_moveq_l_r_1_z_cmp_l_1_l[33] CCM1Q_DATA_AT(text_i_moveq_l_r_1_z_cmp_l_1_l) = "$I\tMOVEQ.L\t#$r,$1\n$Z\tCMP.L\t$1,$l";
static uint8_t storage_186[7] CCM1Q_DATA_AT(storage_186) = {0};
static char text_x_n_cmps_y_j2_tst_w_d0[27] CCM1Q_DATA_AT(text_x_n_cmps_y_j2_tst_w_d0) = "\t$x$N__cmps$y$J2\n\tTST.W\tD0";
static uint8_t storage_188[5] CCM1Q_DATA_AT(storage_188) = {0};
static char text_x_n_cmpd_y_j2_tst_w_d0[27] CCM1Q_DATA_AT(text_x_n_cmpd_y_j2_tst_w_d0) = "\t$x$N__cmpd$y$J2\n\tTST.W\tD0";
static uint8_t storage_190[5] CCM1Q_DATA_AT(storage_190) = {0};
static char text_fcmp_x_r_l[14] CCM1Q_DATA_AT(text_fcmp_x_r_l) = "\tFCMP.X\t$r,$l";
static uint8_t storage_192[2] CCM1Q_DATA_AT(storage_192) = {0};
static char text_fcmp_s_r_l[15] CCM1Q_DATA_AT(text_fcmp_s_r_l) = "\tFCMP.S\t#$r,$l";
static uint8_t storage_194[1] CCM1Q_DATA_AT(storage_194) = {0};
static char text_fcmp_s_r_l_2[14] CCM1Q_DATA_AT(text_fcmp_s_r_l_2) = "\tFCMP.S\t$r,$l";
static uint8_t storage_196[2] CCM1Q_DATA_AT(storage_196) = {0};
static char text_fcmp_d_r_l[14] CCM1Q_DATA_AT(text_fcmp_d_r_l) = "\tFCMP.D\t$r,$l";
static uint8_t storage_198[2] CCM1Q_DATA_AT(storage_198) = {0};
static char text_mulu_w_r_l[14] CCM1Q_DATA_AT(text_mulu_w_r_l) = "\tMULU.W\t$r,$l";
static uint8_t record_bytes_94[18] CCM1Q_DATA_AT(record_bytes_94) = {
    0x00, 0x00, 0x09, 0x4d, 0x55, 0x4c, 0x53, 0x2e, 0x57, 0x09, 0x24, 0x72,
    0x2c, 0x24, 0x6c, 0x00, 0x00, 0x00,
};
static char text_mulu_l_r_l[14] CCM1Q_DATA_AT(text_mulu_l_r_l) = "\tMULU.L\t$r,$l";
static uint8_t storage_200[2] CCM1Q_DATA_AT(storage_200) = {0};
static char text_x_lmul_y[12] CCM1Q_DATA_AT(text_x_lmul_y) = "\t$x__lmul$y";
static uint8_t storage_202[4] CCM1Q_DATA_AT(storage_202) = {0};
static char text_exg_d0_d1_x_lmul_y_exg_d0_d1[34] CCM1Q_DATA_AT(text_exg_d0_d1_x_lmul_y_exg_d0_d1) = "\tEXG\tD0,D1\n\t$x__lmul$y\n\tEXG\tD0,D1";
static uint8_t storage_204[6] CCM1Q_DATA_AT(storage_204) = {0};
static char text_x_n_mules_y_j2[18] CCM1Q_DATA_AT(text_x_n_mules_y_j2) = "\t$x$N__mules$y$J2";
static uint8_t storage_206[6] CCM1Q_DATA_AT(storage_206) = {0};
static char text_x_n_muled_y_j2[18] CCM1Q_DATA_AT(text_x_n_muled_y_j2) = "\t$x$N__muled$y$J2";
static uint8_t storage_208[6] CCM1Q_DATA_AT(storage_208) = {0};
static char text_fmul_x_r_l[14] CCM1Q_DATA_AT(text_fmul_x_r_l) = "\tFMUL.X\t$r,$l";
static uint8_t storage_210[2] CCM1Q_DATA_AT(storage_210) = {0};
static char text_fmul_s_r_l[15] CCM1Q_DATA_AT(text_fmul_s_r_l) = "\tFMUL.S\t#$r,$l";
static uint8_t storage_212[1] CCM1Q_DATA_AT(storage_212) = {0};
static char text_fmul_s_r_l_2[14] CCM1Q_DATA_AT(text_fmul_s_r_l_2) = "\tFMUL.S\t$r,$l";
static uint8_t storage_214[2] CCM1Q_DATA_AT(storage_214) = {0};
static char text_fmul_d_r_l[14] CCM1Q_DATA_AT(text_fmul_d_r_l) = "\tFMUL.D\t$r,$l";
static uint8_t storage_216[2] CCM1Q_DATA_AT(storage_216) = {0};
static char text_and_l_0xff_l_and_w_0xff_r_di[46] CCM1Q_DATA_AT(text_and_l_0xff_l_and_w_0xff_r_di) = "\tAND.L\t#0xff,$l\n\tAND.W\t#0xff,$r\n\tDIVU.W\t$r,$l";
static uint8_t storage_218[2] CCM1Q_DATA_AT(storage_218) = {0};
static char text_and_l_0xffff_l_divu_w_r_l[32] CCM1Q_DATA_AT(text_and_l_0xffff_l_divu_w_r_l) = "\tAND.L\t#0xffff,$l\n\tDIVU.W\t$r,$l";
static char text_x_ldivu_y[13] CCM1Q_DATA_AT(text_x_ldivu_y) = "\t$x__ldivu$y";
static uint8_t storage_220[3] CCM1Q_DATA_AT(storage_220) = {0};
static char text_divu_l_r_l[14] CCM1Q_DATA_AT(text_divu_l_r_l) = "\tDIVU.L\t$r,$l";
static uint8_t storage_222[2] CCM1Q_DATA_AT(storage_222) = {0};
static char text_ext_w_l_ext_l_l_ext_w_r_divs[44] CCM1Q_DATA_AT(text_ext_w_l_ext_l_l_ext_w_r_divs) = "\tEXT.W\t$l\n\tEXT.L\t$l\n\tEXT.W\t$r\n\tDIVS.W\t$r,$l";
static uint8_t storage_224[4] CCM1Q_DATA_AT(storage_224) = {0};
static char text_extb_l_l_ext_w_r_divs_w_r_l[35] CCM1Q_DATA_AT(text_extb_l_l_ext_w_r_divs_w_r_l) = "\tEXTB.L\t$l\n\tEXT.W\t$r\n\tDIVS.W\t$r,$l";
static uint8_t storage_226[5] CCM1Q_DATA_AT(storage_226) = {0};
static char text_ext_l_l_divs_w_r_l[24] CCM1Q_DATA_AT(text_ext_l_l_divs_w_r_l) = "\tEXT.L\t$l\n\tDIVS.W\t$r,$l";
static char text_x_ldivs_y[13] CCM1Q_DATA_AT(text_x_ldivs_y) = "\t$x__ldivs$y";
static uint8_t storage_228[3] CCM1Q_DATA_AT(storage_228) = {0};
static char text_divs_l_r_l[14] CCM1Q_DATA_AT(text_divs_l_r_l) = "\tDIVS.L\t$r,$l";
static uint8_t storage_230[2] CCM1Q_DATA_AT(storage_230) = {0};
static char text_x_n_dives_y_j2[18] CCM1Q_DATA_AT(text_x_n_dives_y_j2) = "\t$x$N__dives$y$J2";
static uint8_t storage_232[6] CCM1Q_DATA_AT(storage_232) = {0};
static char text_x_n_dived_y_j2[18] CCM1Q_DATA_AT(text_x_n_dived_y_j2) = "\t$x$N__dived$y$J2";
static uint8_t storage_234[6] CCM1Q_DATA_AT(storage_234) = {0};
static char text_fdiv_x_r_l[14] CCM1Q_DATA_AT(text_fdiv_x_r_l) = "\tFDIV.X\t$r,$l";
static uint8_t storage_236[2] CCM1Q_DATA_AT(storage_236) = {0};
static char text_fdiv_s_r_l[15] CCM1Q_DATA_AT(text_fdiv_s_r_l) = "\tFDIV.S\t#$r,$l";
static uint8_t storage_238[1] CCM1Q_DATA_AT(storage_238) = {0};
static char text_fdiv_s_r_l_2[14] CCM1Q_DATA_AT(text_fdiv_s_r_l_2) = "\tFDIV.S\t$r,$l";
static uint8_t storage_240[2] CCM1Q_DATA_AT(storage_240) = {0};
static char text_fdiv_d_r_l[14] CCM1Q_DATA_AT(text_fdiv_d_r_l) = "\tFDIV.D\t$r,$l";
static uint8_t storage_242[2] CCM1Q_DATA_AT(storage_242) = {0};
static char text_and_l_0xff_l_and_w_0xff_r_di_2[55] CCM1Q_DATA_AT(text_and_l_0xff_l_and_w_0xff_r_di_2) = "\tAND.L\t#0xff,$l\n\tAND.W\t#0xff,$r\n\tDIVU.W\t$r,$l\n\tSWAP\t$l";
static uint8_t storage_244[1] CCM1Q_DATA_AT(storage_244) = {0};
static char text_and_l_0xffff_l_divu_w_r_l_sw[41] CCM1Q_DATA_AT(text_and_l_0xffff_l_divu_w_r_l_sw) = "\tAND.L\t#0xffff,$l\n\tDIVU.W\t$r,$l\n\tSWAP\t$l";
static uint8_t storage_246[7] CCM1Q_DATA_AT(storage_246) = {0};
static char text_x_lmodu_y[13] CCM1Q_DATA_AT(text_x_lmodu_y) = "\t$x__lmodu$y";
static uint8_t storage_248[3] CCM1Q_DATA_AT(storage_248) = {0};
static char text_divul_l_r_1_l_move_l_1_l[32] CCM1Q_DATA_AT(text_divul_l_r_1_l_move_l_1_l) = "\tDIVUL.L\t$r,$1:$l\n\tMOVE.L\t$1,$l";
static char text_move_l_r_a7_divul_l_a7_r[68] CCM1Q_DATA_AT(text_move_l_r_a7_divul_l_a7_r) = "\tMOVE.L\t$r,-(A7)\n\tDIVUL.L\t(A7),$r:$l\n\tMOVE.L\t$r,$l\n\tMOVE.L\t(A7)+,$r";
static uint8_t storage_250[4] CCM1Q_DATA_AT(storage_250) = {0};
static char text_ext_w_l_ext_l_l_ext_w_r_divs_2[53] CCM1Q_DATA_AT(text_ext_w_l_ext_l_l_ext_w_r_divs_2) = "\tEXT.W\t$l\n\tEXT.L\t$l\n\tEXT.W\t$r\n\tDIVS.W\t$r,$l\n\tSWAP\t$l";
static uint8_t storage_252[3] CCM1Q_DATA_AT(storage_252) = {0};
static char text_extb_l_l_ext_w_r_divs_w_r_l_s[44] CCM1Q_DATA_AT(text_extb_l_l_ext_w_r_divs_w_r_l_s) = "\tEXTB.L\t$l\n\tEXT.W\t$r\n\tDIVS.W\t$r,$l\n\tSWAP\t$l";
static uint8_t storage_254[4] CCM1Q_DATA_AT(storage_254) = {0};
static char text_ext_l_l_divs_w_r_l_swap_l[33] CCM1Q_DATA_AT(text_ext_l_l_divs_w_r_l_swap_l) = "\tEXT.L\t$l\n\tDIVS.W\t$r,$l\n\tSWAP\t$l";
static uint8_t storage_256[7] CCM1Q_DATA_AT(storage_256) = {0};
static char text_x_lmods_y[13] CCM1Q_DATA_AT(text_x_lmods_y) = "\t$x__lmods$y";
static uint8_t storage_258[3] CCM1Q_DATA_AT(storage_258) = {0};
static char text_divsl_l_r_1_l_move_l_1_l[32] CCM1Q_DATA_AT(text_divsl_l_r_1_l_move_l_1_l) = "\tDIVSL.L\t$r,$1:$l\n\tMOVE.L\t$1,$l";
static char text_move_l_r_a7_divsl_l_a7_r[68] CCM1Q_DATA_AT(text_move_l_r_a7_divsl_l_a7_r) = "\tMOVE.L\t$r,-(A7)\n\tDIVSL.L\t(A7),$r:$l\n\tMOVE.L\t$r,$l\n\tMOVE.L\t(A7)+,$r";
static uint8_t storage_260[4] CCM1Q_DATA_AT(storage_260) = {0};
static char text_lsl_b_r_l[13] CCM1Q_DATA_AT(text_lsl_b_r_l) = "\tLSL.B\t$r,$l";
static uint8_t storage_262[3] CCM1Q_DATA_AT(storage_262) = {0};
static char text_add_b_l_l[13] CCM1Q_DATA_AT(text_add_b_l_l) = "\tADD.B\t$l,$l";
static uint8_t storage_264[3] CCM1Q_DATA_AT(storage_264) = {0};
static char text_lsl_b_r_l_2[14] CCM1Q_DATA_AT(text_lsl_b_r_l_2) = "\tLSL.B\t#$r,$l";
static uint8_t storage_266[2] CCM1Q_DATA_AT(storage_266) = {0};
static char text_lsl_w_r_l[13] CCM1Q_DATA_AT(text_lsl_w_r_l) = "\tLSL.W\t$r,$l";
static uint8_t storage_268[3] CCM1Q_DATA_AT(storage_268) = {0};
static char text_add_w_l_l[13] CCM1Q_DATA_AT(text_add_w_l_l) = "\tADD.W\t$l,$l";
static uint8_t storage_270[3] CCM1Q_DATA_AT(storage_270) = {0};
static char text_lsl_w_r_l_2[14] CCM1Q_DATA_AT(text_lsl_w_r_l_2) = "\tLSL.W\t#$r,$l";
static uint8_t storage_272[2] CCM1Q_DATA_AT(storage_272) = {0};
static char text_lsl_w_l[10] CCM1Q_DATA_AT(text_lsl_w_l) = "\tLSL.W\t$l";
static uint8_t storage_274[6] CCM1Q_DATA_AT(storage_274) = {0};
static char text_lsl_l_r_l[13] CCM1Q_DATA_AT(text_lsl_l_r_l) = "\tLSL.L\t$r,$l";
static uint8_t storage_276[3] CCM1Q_DATA_AT(storage_276) = {0};
static char text_add_l_l_l[13] CCM1Q_DATA_AT(text_add_l_l_l) = "\tADD.L\t$l,$l";
static uint8_t storage_278[3] CCM1Q_DATA_AT(storage_278) = {0};
static char text_lsl_l_r_l_2[14] CCM1Q_DATA_AT(text_lsl_l_r_l_2) = "\tLSL.L\t#$r,$l";
static uint8_t storage_280[2] CCM1Q_DATA_AT(storage_280) = {0};
static char text_asr_b_r_l[13] CCM1Q_DATA_AT(text_asr_b_r_l) = "\tASR.B\t$r,$l";
static uint8_t storage_282[3] CCM1Q_DATA_AT(storage_282) = {0};
static char text_asr_b_r_l_2[14] CCM1Q_DATA_AT(text_asr_b_r_l_2) = "\tASR.B\t#$r,$l";
static uint8_t storage_284[2] CCM1Q_DATA_AT(storage_284) = {0};
static char text_lsr_b_r_l[13] CCM1Q_DATA_AT(text_lsr_b_r_l) = "\tLSR.B\t$r,$l";
static uint8_t storage_286[3] CCM1Q_DATA_AT(storage_286) = {0};
static char text_lsr_b_r_l_2[14] CCM1Q_DATA_AT(text_lsr_b_r_l_2) = "\tLSR.B\t#$r,$l";
static uint8_t storage_288[2] CCM1Q_DATA_AT(storage_288) = {0};
static char text_asr_w_r_l[13] CCM1Q_DATA_AT(text_asr_w_r_l) = "\tASR.W\t$r,$l";
static uint8_t storage_290[3] CCM1Q_DATA_AT(storage_290) = {0};
static char text_asr_w_r_l_2[14] CCM1Q_DATA_AT(text_asr_w_r_l_2) = "\tASR.W\t#$r,$l";
static uint8_t storage_292[2] CCM1Q_DATA_AT(storage_292) = {0};
static char text_asr_w_l[10] CCM1Q_DATA_AT(text_asr_w_l) = "\tASR.W\t$l";
static uint8_t storage_294[6] CCM1Q_DATA_AT(storage_294) = {0};
static char text_lsr_w_r_l[13] CCM1Q_DATA_AT(text_lsr_w_r_l) = "\tLSR.W\t$r,$l";
static uint8_t storage_296[3] CCM1Q_DATA_AT(storage_296) = {0};
static char text_lsr_w_r_l_2[14] CCM1Q_DATA_AT(text_lsr_w_r_l_2) = "\tLSR.W\t#$r,$l";
static uint8_t storage_298[2] CCM1Q_DATA_AT(storage_298) = {0};
static char text_lsr_w_l[10] CCM1Q_DATA_AT(text_lsr_w_l) = "\tLSR.W\t$l";
static uint8_t storage_300[6] CCM1Q_DATA_AT(storage_300) = {0};
static char text_asr_l_r_l[13] CCM1Q_DATA_AT(text_asr_l_r_l) = "\tASR.L\t$r,$l";
static uint8_t storage_302[3] CCM1Q_DATA_AT(storage_302) = {0};
static char text_asr_l_r_l_2[14] CCM1Q_DATA_AT(text_asr_l_r_l_2) = "\tASR.L\t#$r,$l";
static uint8_t storage_304[2] CCM1Q_DATA_AT(storage_304) = {0};
static char text_lsr_l_r_l[13] CCM1Q_DATA_AT(text_lsr_l_r_l) = "\tLSR.L\t$r,$l";
static uint8_t storage_306[3] CCM1Q_DATA_AT(storage_306) = {0};
static char text_lsr_l_r_l_2[14] CCM1Q_DATA_AT(text_lsr_l_r_l_2) = "\tLSR.L\t#$r,$l";
static uint8_t storage_308[2] CCM1Q_DATA_AT(storage_308) = {0};
static char text_bclr_r_l[13] CCM1Q_DATA_AT(text_bclr_r_l) = "\tBCLR\t#$r,$l";
static uint8_t storage_310[3] CCM1Q_DATA_AT(storage_310) = {0};
static char text_bclr_r_8_l[15] CCM1Q_DATA_AT(text_bclr_r_8_l) = "\tBCLR\t#$r-8,$l";
static uint8_t storage_312[1] CCM1Q_DATA_AT(storage_312) = {0};
static char text_bclr_r_l_x1[16] CCM1Q_DATA_AT(text_bclr_r_l_x1) = "\tBCLR\t#$r,$l:x1";
static char text_bclr_r_0x18_l[18] CCM1Q_DATA_AT(text_bclr_r_0x18_l) = "\tBCLR\t#$r-0x18,$l";
static uint8_t storage_314[6] CCM1Q_DATA_AT(storage_314) = {0};
static char text_bclr_r_0x10_l_x1[21] CCM1Q_DATA_AT(text_bclr_r_0x10_l_x1) = "\tBCLR\t#$r-0x10,$l:x1";
static uint8_t storage_316[3] CCM1Q_DATA_AT(storage_316) = {0};
static char text_bclr_r_8_l_x2[18] CCM1Q_DATA_AT(text_bclr_r_8_l_x2) = "\tBCLR\t#$r-8,$l:x2";
static uint8_t storage_318[6] CCM1Q_DATA_AT(storage_318) = {0};
static char text_bclr_r_l_x3[16] CCM1Q_DATA_AT(text_bclr_r_l_x3) = "\tBCLR\t#$r,$l:x3";
static char text_and_b_r_l[13] CCM1Q_DATA_AT(text_and_b_r_l) = "\tAND.B\t$r,$l";
static uint8_t storage_320[3] CCM1Q_DATA_AT(storage_320) = {0};
static char text_and_w_r_l[13] CCM1Q_DATA_AT(text_and_w_r_l) = "\tAND.W\t$r,$l";
static uint8_t storage_322[3] CCM1Q_DATA_AT(storage_322) = {0};
static char text_and_l_r_l[13] CCM1Q_DATA_AT(text_and_l_r_l) = "\tAND.L\t$r,$l";
static uint8_t storage_324[3] CCM1Q_DATA_AT(storage_324) = {0};
static char text_i_moveq_l_r_1_z_and_l_1_l[33] CCM1Q_DATA_AT(text_i_moveq_l_r_1_z_and_l_1_l) = "$I\tMOVEQ.L\t#$r,$1\n$Z\tAND.L\t$1,$l";
static uint8_t storage_326[7] CCM1Q_DATA_AT(storage_326) = {0};
static char text_bset_r_l[13] CCM1Q_DATA_AT(text_bset_r_l) = "\tBSET\t#$r,$l";
static uint8_t storage_328[3] CCM1Q_DATA_AT(storage_328) = {0};
static char text_bset_r_8_l[15] CCM1Q_DATA_AT(text_bset_r_8_l) = "\tBSET\t#$r-8,$l";
static uint8_t storage_330[1] CCM1Q_DATA_AT(storage_330) = {0};
static char text_bset_r_l_x1[16] CCM1Q_DATA_AT(text_bset_r_l_x1) = "\tBSET\t#$r,$l:x1";
static char text_bset_r_0x18_l[18] CCM1Q_DATA_AT(text_bset_r_0x18_l) = "\tBSET\t#$r-0x18,$l";
static uint8_t storage_332[6] CCM1Q_DATA_AT(storage_332) = {0};
static char text_bset_r_0x10_l_x1[21] CCM1Q_DATA_AT(text_bset_r_0x10_l_x1) = "\tBSET\t#$r-0x10,$l:x1";
static uint8_t storage_334[3] CCM1Q_DATA_AT(storage_334) = {0};
static char text_bset_r_8_l_x2[18] CCM1Q_DATA_AT(text_bset_r_8_l_x2) = "\tBSET\t#$r-8,$l:x2";
static uint8_t storage_336[6] CCM1Q_DATA_AT(storage_336) = {0};
static char text_bset_r_l_x3[16] CCM1Q_DATA_AT(text_bset_r_l_x3) = "\tBSET\t#$r,$l:x3";
static char text_or_b_r_l[12] CCM1Q_DATA_AT(text_or_b_r_l) = "\tOR.B\t$r,$l";
static uint8_t storage_338[4] CCM1Q_DATA_AT(storage_338) = {0};
static char text_or_w_r_l[12] CCM1Q_DATA_AT(text_or_w_r_l) = "\tOR.W\t$r,$l";
static uint8_t storage_340[4] CCM1Q_DATA_AT(storage_340) = {0};
static char text_or_l_r_l[12] CCM1Q_DATA_AT(text_or_l_r_l) = "\tOR.L\t$r,$l";
static uint8_t storage_342[4] CCM1Q_DATA_AT(storage_342) = {0};
static char text_i_moveq_l_r_1_z_or_l_1_l[32] CCM1Q_DATA_AT(text_i_moveq_l_r_1_z_or_l_1_l) = "$I\tMOVEQ.L\t#$r,$1\n$Z\tOR.L\t$1,$l";
static char text_bchg_r_l[13] CCM1Q_DATA_AT(text_bchg_r_l) = "\tBCHG\t#$r,$l";
static uint8_t storage_344[3] CCM1Q_DATA_AT(storage_344) = {0};
static char text_bchg_r_8_l[15] CCM1Q_DATA_AT(text_bchg_r_8_l) = "\tBCHG\t#$r-8,$l";
static uint8_t storage_346[1] CCM1Q_DATA_AT(storage_346) = {0};
static char text_bchg_r_l_x1[16] CCM1Q_DATA_AT(text_bchg_r_l_x1) = "\tBCHG\t#$r,$l:x1";
static char text_bchg_r_0x18_l[18] CCM1Q_DATA_AT(text_bchg_r_0x18_l) = "\tBCHG\t#$r-0x18,$l";
static uint8_t storage_348[6] CCM1Q_DATA_AT(storage_348) = {0};
static char text_bchg_r_0x10_l_x1[21] CCM1Q_DATA_AT(text_bchg_r_0x10_l_x1) = "\tBCHG\t#$r-0x10,$l:x1";
static uint8_t storage_350[3] CCM1Q_DATA_AT(storage_350) = {0};
static char text_bchg_r_8_l_x2[18] CCM1Q_DATA_AT(text_bchg_r_8_l_x2) = "\tBCHG\t#$r-8,$l:x2";
static uint8_t storage_352[6] CCM1Q_DATA_AT(storage_352) = {0};
static char text_bchg_r_l_x3[16] CCM1Q_DATA_AT(text_bchg_r_l_x3) = "\tBCHG\t#$r,$l:x3";
static char text_eor_b_r_l[13] CCM1Q_DATA_AT(text_eor_b_r_l) = "\tEOR.B\t$r,$l";
static uint8_t storage_354[3] CCM1Q_DATA_AT(storage_354) = {0};
static char text_eor_w_r_l[13] CCM1Q_DATA_AT(text_eor_w_r_l) = "\tEOR.W\t$r,$l";
static uint8_t storage_356[3] CCM1Q_DATA_AT(storage_356) = {0};
static char text_eor_l_r_l[13] CCM1Q_DATA_AT(text_eor_l_r_l) = "\tEOR.L\t$r,$l";
static uint8_t storage_358[3] CCM1Q_DATA_AT(storage_358) = {0};
static char text_i_moveq_l_r_1_z_eor_l_1_l[33] CCM1Q_DATA_AT(text_i_moveq_l_r_1_z_eor_l_1_l) = "$I\tMOVEQ.L\t#$r,$1\n$Z\tEOR.L\t$1,$l";
static uint8_t storage_360[7] CCM1Q_DATA_AT(storage_360) = {0};
static char text_neg_bl[10] CCM1Q_DATA_AT(text_neg_bl) = "\tNEG.B\t$l";
static uint8_t storage_362[6] CCM1Q_DATA_AT(storage_362) = {0};
static char text_neg_wl[10] CCM1Q_DATA_AT(text_neg_wl) = "\tNEG.W\t$l";
static uint8_t storage_364[6] CCM1Q_DATA_AT(storage_364) = {0};
static char text_neg_ll[10] CCM1Q_DATA_AT(text_neg_ll) = "\tNEG.L\t$l";
static uint8_t storage_366[6] CCM1Q_DATA_AT(storage_366) = {0};
static char text_eori_l_0x80000000_l[23] CCM1Q_DATA_AT(text_eori_l_0x80000000_l) = "\tEORI.L\t#0x80000000,$l";
static uint8_t storage_368[1] CCM1Q_DATA_AT(storage_368) = {0};
static char text_eori_w0x8000_l[19] CCM1Q_DATA_AT(text_eori_w0x8000_l) = "\tEORI.W\t#0x8000,$l";
static uint8_t storage_370[5] CCM1Q_DATA_AT(storage_370) = {0};
static char text_fneg_x_l[11] CCM1Q_DATA_AT(text_fneg_x_l) = "\tFNEG.X\t$l";
static uint8_t storage_372[5] CCM1Q_DATA_AT(storage_372) = {0};
static char text_not_bl[10] CCM1Q_DATA_AT(text_not_bl) = "\tNOT.B\t$l";
static uint8_t storage_374[6] CCM1Q_DATA_AT(storage_374) = {0};
static char text_not_wl[10] CCM1Q_DATA_AT(text_not_wl) = "\tNOT.W\t$l";
static uint8_t storage_376[6] CCM1Q_DATA_AT(storage_376) = {0};
static char text_not_ll[10] CCM1Q_DATA_AT(text_not_ll) = "\tNOT.L\t$l";
static uint8_t storage_378[6] CCM1Q_DATA_AT(storage_378) = {0};
static char text_ext_wl[10] CCM1Q_DATA_AT(text_ext_wl) = "\tEXT.W\t$l";
static uint8_t storage_380[6] CCM1Q_DATA_AT(storage_380) = {0};
static char text_ext_wlext_ll[20] CCM1Q_DATA_AT(text_ext_wlext_ll) = "\tEXT.W\t$l\n\tEXT.L\t$l";
static uint8_t storage_382[4] CCM1Q_DATA_AT(storage_382) = {0};
static char text_extb_ll[11] CCM1Q_DATA_AT(text_extb_ll) = "\tEXTB.L\t$l";
static uint8_t storage_384[5] CCM1Q_DATA_AT(storage_384) = {0};
static char text_and_w0xff_l[16] CCM1Q_DATA_AT(text_and_w0xff_l) = "\tAND.W\t#0xff,$l";
static char text_and_l0xff_l[16] CCM1Q_DATA_AT(text_and_l0xff_l) = "\tAND.L\t#0xff,$l";
static char text_ext_ll[10] CCM1Q_DATA_AT(text_ext_ll) = "\tEXT.L\t$l";
static uint8_t storage_386[6] CCM1Q_DATA_AT(storage_386) = {0};
static char text_and_l0xffff_l[18] CCM1Q_DATA_AT(text_and_l0xffff_l) = "\tAND.L\t#0xffff,$l";
static uint8_t storage_388[6] CCM1Q_DATA_AT(storage_388) = {0};
static char text_btst_l_r_1_l_beq_s_g_or_b[87] CCM1Q_DATA_AT(text_btst_l_r_1_l_beq_s_g_or_b) = "\tBTST.L\t#$r-1,$l\n\tBEQ.S\t$g\n\tOR.B\t#~((1<<$r)-1),$l\n\tBRA.S\t$G\n$g\n\tAND.B\t#(1<<$r)-1,$l\n$G";
static uint8_t storage_390[1] CCM1Q_DATA_AT(storage_390) = {0};
static char text_btst_l_r_1_l_beq_s_g_or_w[87] CCM1Q_DATA_AT(text_btst_l_r_1_l_beq_s_g_or_w) = "\tBTST.L\t#$r-1,$l\n\tBEQ.S\t$g\n\tOR.W\t#~((1<<$r)-1),$l\n\tBRA.S\t$G\n$g\n\tAND.W\t#(1<<$r)-1,$l\n$G";
static uint8_t storage_392[1] CCM1Q_DATA_AT(storage_392) = {0};
static char text_btst_l_r_1_l_beq_s_g_or_l[87] CCM1Q_DATA_AT(text_btst_l_r_1_l_beq_s_g_or_l) = "\tBTST.L\t#$r-1,$l\n\tBEQ.S\t$g\n\tOR.L\t#~((1<<$r)-1),$l\n\tBRA.S\t$G\n$g\n\tAND.L\t#(1<<$r)-1,$l\n$G";
static uint8_t storage_394[1] CCM1Q_DATA_AT(storage_394) = {0};
static char text_and_b_1_r_1_l[21] CCM1Q_DATA_AT(text_and_b_1_r_1_l) = "\tAND.B\t#(1<<$r)-1,$l";
static uint8_t storage_396[3] CCM1Q_DATA_AT(storage_396) = {0};
static char text_and_w_1_r_1_l[21] CCM1Q_DATA_AT(text_and_w_1_r_1_l) = "\tAND.W\t#(1<<$r)-1,$l";
static uint8_t storage_398[3] CCM1Q_DATA_AT(storage_398) = {0};
static char text_and_l_1_r_1_l[21] CCM1Q_DATA_AT(text_and_l_1_r_1_l) = "\tAND.L\t#(1<<$r)-1,$l";
static uint8_t storage_400[3] CCM1Q_DATA_AT(storage_400) = {0};
static char text_x_l_y[8] CCM1Q_DATA_AT(text_x_l_y) = "\t$x$l$y";
static char text_jsr_l[8] CCM1Q_DATA_AT(text_jsr_l) = "\tJSR\t$l";
static char text_move_bla7[17] CCM1Q_DATA_AT(text_move_bla7) = "\tMOVE.B\t$l,-(A7)";
static uint8_t storage_402[7] CCM1Q_DATA_AT(storage_402) = {0};
static char text_move_wla7[17] CCM1Q_DATA_AT(text_move_wla7) = "\tMOVE.W\t$l,-(A7)";
static uint8_t storage_404[7] CCM1Q_DATA_AT(storage_404) = {0};
static char text_move_lla7[17] CCM1Q_DATA_AT(text_move_lla7) = "\tMOVE.L\t$l,-(A7)";
static uint8_t storage_406[7] CCM1Q_DATA_AT(storage_406) = {0};
static char text_move_lla7_0[18] CCM1Q_DATA_AT(text_move_lla7_0) = "\tMOVE.L\t#$l,-(A7)";
static uint8_t storage_408[6] CCM1Q_DATA_AT(storage_408) = {0};
static char text_move_ll2_a7_move_l[40] CCM1Q_DATA_AT(text_move_ll2_a7_move_l) = "\tMOVE.L\t#$l:2,-(A7)\n\tMOVE.L\t#$l:1,-(A7)";
static char text_move_lla7_1[17] CCM1Q_DATA_AT(text_move_lla7_1) = "\tMOVE.L\t$l,-(A7)";
static uint8_t storage_410[7] CCM1Q_DATA_AT(storage_410) = {0};
static char text_move_lla7_eori_b0[36] CCM1Q_DATA_AT(text_move_lla7_eori_b0) = "\tMOVE.L\t$l,-(A7)\n\tEORI.B\t#0x80,(A7)";
static uint8_t storage_412[4] CCM1Q_DATA_AT(storage_412) = {0};
static char text_move_llx4_a7_move_0[44] CCM1Q_DATA_AT(text_move_llx4_a7_move_0) = "\tMOVE.L\t$l:x4,-(A7)\n\tMOVE.L\t$l:x0%-4%,-(A7)";
static uint8_t storage_414[4] CCM1Q_DATA_AT(storage_414) = {0};
static char text_move_llx4_a7_move[63] CCM1Q_DATA_AT(text_move_llx4_a7_move) = "\tMOVE.L\t$l:x4,-(A7)\n\tMOVE.L\t$l:x0%-4%,-(A7)\n\tEORI.B\t#0x80,(A7)";
static uint8_t storage_416[1] CCM1Q_DATA_AT(storage_416) = {0};
static char text_fmove_sla7[18] CCM1Q_DATA_AT(text_fmove_sla7) = "\tFMOVE.S\t$l,-(A7)";
static uint8_t storage_418[6] CCM1Q_DATA_AT(storage_418) = {0};
static char text_fmove_dla7[18] CCM1Q_DATA_AT(text_fmove_dla7) = "\tFMOVE.D\t$l,-(A7)";
static uint8_t storage_420[6] CCM1Q_DATA_AT(storage_420) = {0};
static char text_clr_la7[13] CCM1Q_DATA_AT(text_clr_la7) = "\tCLR.L\t-(A7)";
static uint8_t storage_422[3] CCM1Q_DATA_AT(storage_422) = {0};
static char text_pea_l[8] CCM1Q_DATA_AT(text_pea_l) = "\tPEA\t$l";
static char text_sub_lma7_move_blx[38] CCM1Q_DATA_AT(text_sub_lma7_move_blx) = "\tSUB.L\t#$m,A7\n\tMOVE.B\t$l:x0%-$m%,(A7)";
static uint8_t storage_424[2] CCM1Q_DATA_AT(storage_424) = {0};
static char text_sub_lma7_move_wlx[38] CCM1Q_DATA_AT(text_sub_lma7_move_wlx) = "\tSUB.L\t#$m,A7\n\tMOVE.W\t$l:x0%-$m%,(A7)";
static uint8_t storage_426[2] CCM1Q_DATA_AT(storage_426) = {0};
static char text_sub_lma7_move_blx_0[63] CCM1Q_DATA_AT(text_sub_lma7_move_blx_0) = "\tSUB.L\t#$m,A7\n\tMOVE.B\t$l:x0%-$m%,(A7)\n\tMOVE.B\t$l:x1%-$m%,1(A7)";
static uint8_t storage_428[1] CCM1Q_DATA_AT(storage_428) = {0};
static char text_sub_l4_a7_move_blx[84] CCM1Q_DATA_AT(text_sub_l4_a7_move_blx) = "\tSUB.L\t#4,A7\n\tMOVE.B\t$l:x0%-4%,(A7)\n\tMOVE.B\t$l:x1%-4%,1(A7)\n\tMOVE.B\t$l:x2%-4%,2(A7)";
static uint8_t storage_430[4] CCM1Q_DATA_AT(storage_430) = {0};
static char text_sub_l4_a7_move_blx_0[108] CCM1Q_DATA_AT(text_sub_l4_a7_move_blx_0) = "\tSUB.L\t#4,A7\n\tMOVE.B\t$l:x0%-4%,(A7)\n\tMOVE.B\t$l:x1%-4%,1(A7)\n\tMOVE.B\t$l:x2%-4%,2(A7)\n\tMOVE.B\t$l:x3%-4%,3(A7)";
static uint8_t storage_432[4] CCM1Q_DATA_AT(storage_432) = {0};
static char text_sub_llm1_m1_a7_mov[98] CCM1Q_DATA_AT(text_sub_llm1_m1_a7_mov) = "\tSUB.L\t#($L+$m-1)&~($m-1),A7\n\tMOVE.L\tA7,$2\n\tMOVE.L\t#$L-1,$1\n$g\n\tMOVE.B\t($l:z:1)+,($2)+\n\tDBF\t$1,$g";
static uint8_t storage_434[6] CCM1Q_DATA_AT(storage_434) = {0};
static char text_sub_llm1_m1_a7_mov_0[106] CCM1Q_DATA_AT(text_sub_llm1_m1_a7_mov_0) = "\tSUB.L\t#($L+$m-1)&~($m-1),A7\n\tMOVE.L\tA7,$2\n\tMOVE.L\t#$L,$1\n$g\n\tMOVE.B\t($l:z:1)+,($2)+\n\tSUB.L\t#1,$1\n\tBNE\t$g";
static uint8_t storage_436[6] CCM1Q_DATA_AT(storage_436) = {0};
static char text_sub_lma7_move_wlx_0[64] CCM1Q_DATA_AT(text_sub_lma7_move_wlx_0) = "\tSUB.L\t#$m,A7\n\tMOVE.W\t$l:x4%-$m%,0(A7)\n\tMOVE.L\t$l:x0%-$m%,-(A7)";
static char text_sub_lma7_move_wlx_1[92] CCM1Q_DATA_AT(text_sub_lma7_move_wlx_1) = "\tSUB.L\t#$m,A7\n\tMOVE.W\t$l:x8%-$m%,0(A7)\n\tMOVE.L\t$l:x4%-$m%,-(A7)\n \tMOVE.L\t$l:x0%-$m-4%,-(A7)";
static uint8_t storage_438[4] CCM1Q_DATA_AT(storage_438) = {0};
static char text_move_llx4_a7_move_1[44] CCM1Q_DATA_AT(text_move_llx4_a7_move_1) = "\tMOVE.L\t$l:x4,-(A7)\n\tMOVE.L\t$l:x0%-4%,-(A7)";
static uint8_t storage_440[4] CCM1Q_DATA_AT(storage_440) = {0};
static char text_move_llx8_a7_move[68] CCM1Q_DATA_AT(text_move_llx8_a7_move) = "\tMOVE.L\t$l:x8,-(A7)\n\tMOVE.L\t$l:x4%-4%,-(A7)\n\tMOVE.L\t$l:x0%-8%,-(A7)";
static uint8_t storage_442[4] CCM1Q_DATA_AT(storage_442) = {0};
static char text_sub_llm1_m1_a7_mov_1[128] CCM1Q_DATA_AT(text_sub_llm1_m1_a7_mov_1) = "\tSUB.L\t#($L+$m-1)&~($m-1),A7\n\tMOVE.L\tA7,$2\n\tMOVE.L\t#(($L-2)/4)-1,$1\n$g\n\tMOVE.L\t($l:z:1)+,($2)+\n\tDBF\t$1,$g\n\tMOVE.W\t($l:1)+,($2)+";
static char text_sub_llm1_m1_a7_mov_2[134] CCM1Q_DATA_AT(text_sub_llm1_m1_a7_mov_2) = "\tSUB.L\t#($L+$m-1)&~($m-1),A7\n\tMOVE.L\tA7,$2\n\tMOVE.L\t#($L-2)/4,$1\n$g\n\tMOVE.L\t($l:z:1)+,($2)+\n\tSUB.L\t#1,$1\n\tBNE\t$g\n\tMOVE.W\t($l:1)+,($2)+";
static uint8_t storage_444[2] CCM1Q_DATA_AT(storage_444) = {0};
static char text_sub_lla7_move_la7[87] CCM1Q_DATA_AT(text_sub_lla7_move_la7) = "\tSUB.L\t#$L,A7\n\tMOVE.L\tA7,$2\n\tMOVE.L\t#($L/4)-1,$1\n$g\n\tMOVE.L\t($l:z:1)+,($2)+\n\tDBF\t$1,$g";
static uint8_t storage_446[1] CCM1Q_DATA_AT(storage_446) = {0};
static char text_sub_lla7_move_la7_0[93] CCM1Q_DATA_AT(text_sub_lla7_move_la7_0) = "\tSUB.L\t#$L,A7\n\tMOVE.L\tA7,$2\n\tMOVE.L\t#$L/4,$1\n$g\n\tMOVE.L\t($l:z:1)+,($2)+\n\tSUB.L\t#1,$1\n\tBNE\t$g";
static uint8_t test_value_supplementary_forms_padding[3] CCM1Q_DATA_AT(test_value_supplementary_forms_padding) = {0};
static SdsInstructionRule test_value_supplementary_forms[] CCM1Q_DATA_AT(test_value_supplementary_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_VALUE, 2, 0,
         indirection_or_delegate_byte_integers_operand_rules, 0, tst_bl_template),
};
static SdsInstructionRule test_forms[] CCM1Q_DATA_AT(test_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_VALUE, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules_2, 0, tst_wl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_VALUE, 2, 0,
         indirection_or_delegate_longs_and_pointers_operand_rules, 0, tst_ll_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_VALUE, 2, 1,
         delegate_words_and_pointers_operand_rules, 0, move_wl1_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_VALUE, 2, 1,
         delegate_longs_and_pointers_operand_rules_2, 0, move_ll1_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_VALUE, 2, 5,
         indirection_single_float_operand_rules, 0, xntsts_yj1_tst_bd_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_VALUE, 2, 5,
         indirection_wide_float_operand_rules, 0, xntstd_yj1_tst_bd_template),
};
static SdsInstructionRule *test_rules_table[] CCM1Q_DATA_AT(test_rules_table) = {
    &rule_operand_test_value_form,
    &rule_test_forms_choice_1,
    &rule_test_forms_choice_2,
    &rule_test_forms_choice_3,
    &rule_test_forms_choice_4,
    &rule_test_forms_choice_2,
    &rule_test_forms_choice_5,
    &rule_test_forms_choice_6,
    0
};
static uint8_t alignment_220[4] CCM1Q_DATA_AT(alignment_220) = {0};
static SdsInstructionRule bit_field_test_rule_supplementary_forms[] CCM1Q_DATA_AT(bit_field_test_rule_supplementary_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_VALUE, 2, 0,
         delegate_operand_supplementary_table_4_2, 0, operand_template_15),
};
static uint8_t ftst_x_test_rule[8] CCM1Q_DATA_AT(ftst_x_test_rule) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x22, 0x0e, 0x00 };
static const void * link_address_133 CCM1Q_DATA_AT(link_address_133) = ref_data_register_operand_supplementary_table;
static uint8_t alignment_222[4] CCM1Q_DATA_AT(alignment_222) = {0};
static const void * link_address_135 CCM1Q_DATA_AT(link_address_135) = ref_a_ftst_xl;
static uint8_t alignment_224[4] CCM1Q_DATA_AT(alignment_224) = {0};
static SdsInstructionRule fpu_test_rules_supplementary_forms[] CCM1Q_DATA_AT(fpu_test_rules_supplementary_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_VALUE, 14, 0,
         constant_operand_supplementary_table_8_2, 0, ftst_s_l_template),
};
static SdsInstructionRule fpu_test_rules_supplementary_forms_2[] CCM1Q_DATA_AT(fpu_test_rules_supplementary_forms_2) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_VALUE, 14, 0,
         constant_operand_supplementary_table_9_2, 0, ftst_d_l_template),
};
static SdsInstructionRule test_bit_forms[] CCM1Q_DATA_AT(test_bit_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         indirection_or_delegate_byte_integers_operand_rules, constant_integers_and_pointers_operand_rules_10, btst_rl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         constant_integers_and_pointers_operand_rules_10, indirection_or_delegate_byte_integers_operand_rules, btst_lr_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         delegate_words_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_11, btst_rl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         constant_integers_and_pointers_operand_rules_11, delegate_words_and_pointers_operand_rules_2, btst_lr_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         delegate_words_and_pointers_operand_rules_3, constant_integers_and_pointers_operand_rules_12, btst_rlx1_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         delegate_words_and_pointers_operand_rules_3, constant_integers_and_pointers_operand_rules_13, btst_r8_l_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         constant_integers_and_pointers_operand_rules_12, delegate_words_and_pointers_operand_rules_3, btst_lrx1_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         constant_integers_and_pointers_operand_rules_13, delegate_words_and_pointers_operand_rules_3, btst_l8_r_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         delegate_longs_and_pointers_operand_rules_3, constant_integers_and_pointers_operand_rules_14, btst_rl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         constant_integers_and_pointers_operand_rules_14, delegate_longs_and_pointers_operand_rules_3, btst_lr_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         delegate_longs_and_pointers_operand_rules_4, constant_integers_and_pointers_operand_rules_15, btst_rlx3_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         delegate_longs_and_pointers_operand_rules_4, constant_integers_and_pointers_operand_rules_16, btst_r8_lx2_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         delegate_longs_and_pointers_operand_rules_4, constant_integers_and_pointers_operand_rules_17, btst_r0x10_lx1_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         delegate_longs_and_pointers_operand_rules_4, constant_integers_and_pointers_operand_rules_18, btst_r0x18_l_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         constant_integers_and_pointers_operand_rules_15, delegate_longs_and_pointers_operand_rules_4, btst_lrx3_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         constant_integers_and_pointers_operand_rules_16, delegate_longs_and_pointers_operand_rules_4, btst_l8_rx2_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         constant_integers_and_pointers_operand_rules_17, delegate_longs_and_pointers_operand_rules_4, btst_l0x10_rx1_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_TEST_BIT, 2, 0,
         constant_integers_and_pointers_operand_rules_18, delegate_longs_and_pointers_operand_rules_4, btst_l0x18_r_template),
};
static SdsInstructionRule *test_bit_rules_table[] CCM1Q_DATA_AT(test_bit_rules_table) = {
    &rule_test_bit_forms_choice_1,
    &rule_test_bit_forms_choice_2,
    &rule_test_bit_forms_choice_3,
    &rule_test_bit_forms_choice_4,
    &rule_test_bit_forms_choice_9,
    &rule_test_bit_forms_choice_10,
    &rule_test_bit_forms_choice_5,
    &rule_test_bit_forms_choice_6,
    &rule_test_bit_forms_choice_7,
    &rule_test_bit_forms_choice_8,
    &rule_test_bit_forms_choice_11,
    &rule_test_bit_forms_choice_12,
    &rule_test_bit_forms_choice_13,
    &rule_test_bit_forms_choice_14,
    &rule_test_bit_forms_choice_15,
    &rule_test_bit_forms_choice_16,
    &rule_test_bit_forms_choice_17,
    &rule_test_bit_forms_choice_18,
    0
};
static uint8_t test_bit_rules_table_alignment[4] CCM1Q_DATA_AT(test_bit_rules_table_alignment) = {0};
static SdsInstructionRule add_assign_forms[] CCM1Q_DATA_AT(add_assign_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         indirection_or_delegate_byte_integers_operand_rules, constant_integers_and_pointers_operand_rules_19, subq_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         indirection_or_delegate_byte_integers_operand_rules, constant_integers_and_pointers_operand_rules_20, addq_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         delegate_byte_integers_operand_rules, operand_byte_integers_operand_rules, add_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         indirection_or_delegate_byte_integers_operand_rules_2, delegate_byte_integers_operand_rules, add_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         indirection_or_delegate_byte_integers_operand_rules, constant_byte_integers_operand_rules, add_brl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         delegate_words_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_19, subq_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_19, subq_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_19, subq_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         delegate_words_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_20, addq_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_20, addq_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_20, addq_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         delegate_words_and_pointers_operand_rules_2, operand_words_and_pointers_operand_rules, add_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules, operand_words_and_pointers_operand_rules, add_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules, delegate_words_and_pointers_operand_rules_2, add_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules_2, constant_or_delegate_words_and_pointers_operand_rules, add_wrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         delegate_longs_and_pointers_operand_rules_3, constant_integers_and_pointers_operand_rules_19, subq_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_19, subq_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         indirection_or_delegate_longs_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_19, subq_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         delegate_longs_and_pointers_operand_rules_3, constant_integers_and_pointers_operand_rules_20, addq_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_20, addq_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         indirection_or_delegate_longs_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_20, addq_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_2, operand_integers_and_pointers_operand_rules, lea_rll_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         delegate_longs_and_pointers_operand_rules_3, operand_longs_and_pointers_operand_rules, add_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_2, operand_longs_and_pointers_operand_rules, add_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         indirection_or_delegate_longs_and_pointers_operand_rules_2, delegate_longs_and_pointers_operand_rules_3, add_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 9,
         indirection_or_delegate_longs_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_8, imoveq_lr1_zadd_l_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 2, 0,
         indirection_or_delegate_longs_and_pointers_operand_rules, constant_or_delegate_longs_and_pointers_operand_rules, add_lrl_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 5,
         indirection_floats_operand_rules, indirection_single_float_operand_rules, xnaddes_yj2_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 0, 5,
         indirection_floats_operand_rules, indirection_wide_float_operand_rules, xnadded_yj2_template),
};
static SdsInstructionRule *add_assign_rules_table[] CCM1Q_DATA_AT(add_assign_rules_table) = {
    &rule_add_assign_forms_choice_1,
    &rule_add_assign_forms_choice_2,
    &rule_add_assign_forms_choice_3,
    &rule_add_assign_forms_choice_4,
    &rule_add_assign_forms_choice_5,
    &rule_add_assign_forms_choice_6,
    &rule_add_assign_forms_choice_7,
    &rule_add_assign_forms_choice_8,
    &rule_add_assign_forms_choice_9,
    &rule_add_assign_forms_choice_10,
    &rule_add_assign_forms_choice_11,
    &rule_add_assign_forms_choice_12,
    &rule_add_assign_forms_choice_13,
    &rule_add_assign_forms_choice_14,
    &rule_add_assign_forms_choice_15,
    &rule_add_assign_forms_choice_16,
    &rule_add_assign_forms_choice_17,
    &rule_add_assign_forms_choice_18,
    &rule_add_assign_forms_choice_19,
    &rule_add_assign_forms_choice_20,
    &rule_add_assign_forms_choice_21,
    &rule_add_assign_forms_choice_22,
    &rule_add_assign_forms_choice_23,
    &rule_add_assign_forms_choice_24,
    &rule_add_assign_forms_choice_25,
    &rule_add_assign_forms_choice_26,
    &rule_add_assign_forms_choice_27,
    &rule_add_assign_forms_choice_28,
    &rule_add_assign_forms_choice_29,
    0
};
static uint32_t add_assign_rules_30 CCM1Q_DATA_AT(add_assign_rules_30) = 0;
static uint8_t alignment_226[4] CCM1Q_DATA_AT(alignment_226) = {0};
static SdsInstructionRule fpu_add_rules_supplementary_forms[] CCM1Q_DATA_AT(fpu_add_rules_supplementary_forms) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 14, 0,
         register_operand_supplementary_table_2, register_operand_supplementary_table_2, fadd_x_r_l_template),
};
static SdsInstructionRule fpu_add_rules_supplementary_forms_2[] CCM1Q_DATA_AT(fpu_add_rules_supplementary_forms_2) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD_ASSIGN, 14, 0,
         register_operand_supplementary_table_2, constant_operand_supplementary_table_7_2, fadd_s_r_l_template),
};
static uint8_t fadd_s_add_assign_rule[8] CCM1Q_DATA_AT(fadd_s_add_assign_rule) = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x34, 0x0e, 0x00 };
static const void * link_addresses_43[3] CCM1Q_DATA_AT(link_addresses_43) = { ref_data_register_operand_supplementary_table, ref_data_constant_operand_supplementary_table_8, ref_a_fadd_srl_0 };
static uint8_t alignment_228[4] CCM1Q_DATA_AT(alignment_228) = {0};
static uint8_t fadd_d_add_assign_rule[8] CCM1Q_DATA_AT(fadd_d_add_assign_rule) = { 0x00, 0x02, 0x00, 0x00, 0x00, 0x34, 0x0e, 0x00 };
static const void * link_addresses_45[3] CCM1Q_DATA_AT(link_addresses_45) = { ref_data_register_operand_supplementary_table, ref_data_constant_operand_supplementary_table_9, ref_a_fadd_drl };
static uint8_t alignment_230[4] CCM1Q_DATA_AT(alignment_230) = {0};
static SdsInstructionRule sub_assign_forms[] CCM1Q_DATA_AT(sub_assign_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         indirection_or_delegate_byte_integers_operand_rules, constant_integers_and_pointers_operand_rules_19, addq_brl_0_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         indirection_or_delegate_byte_integers_operand_rules, constant_integers_and_pointers_operand_rules_20, subq_brl_0_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         delegate_byte_integers_operand_rules, operand_byte_integers_operand_rules, sub_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         indirection_or_delegate_byte_integers_operand_rules_2, delegate_byte_integers_operand_rules, sub_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         indirection_or_delegate_byte_integers_operand_rules, constant_byte_integers_operand_rules, sub_brl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         delegate_words_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_19, addq_wrl_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_19, addq_wrl_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_19, addq_wrl_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         delegate_words_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_20, subq_wrl_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_20, subq_wrl_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_20, subq_wrl_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         delegate_words_and_pointers_operand_rules_2, operand_words_and_pointers_operand_rules, sub_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules, operand_words_and_pointers_operand_rules, sub_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules, delegate_words_and_pointers_operand_rules_2, sub_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules_2, constant_or_delegate_words_and_pointers_operand_rules, sub_wrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         delegate_longs_and_pointers_operand_rules_3, constant_integers_and_pointers_operand_rules_19, addq_lrl_0_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_19, addq_lrl_0_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         indirection_or_delegate_longs_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_19, addq_lrl_0_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         delegate_longs_and_pointers_operand_rules_3, constant_integers_and_pointers_operand_rules_20, subq_lrl_0_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_20, subq_lrl_0_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         indirection_or_delegate_longs_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_20, subq_lrl_0_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_2, operand_integers_and_pointers_operand_rules, sub_wrl_0_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         delegate_longs_and_pointers_operand_rules_3, operand_longs_and_pointers_operand_rules, sub_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_2, operand_longs_and_pointers_operand_rules, sub_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         indirection_or_delegate_longs_and_pointers_operand_rules_2, delegate_longs_and_pointers_operand_rules_3, sub_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 9,
         indirection_or_delegate_longs_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_8, imoveq_lr1_zsub_l_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 2, 0,
         indirection_or_delegate_longs_and_pointers_operand_rules, constant_or_delegate_longs_and_pointers_operand_rules, sub_lrl_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 0, 5,
         indirection_floats_operand_rules, indirection_single_float_operand_rules, xnsubes_yj2_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 0, 5,
         indirection_floats_operand_rules, indirection_wide_float_operand_rules, xnsubed_yj2_template),
};
static SdsInstructionRule *sub_assign_rules_table[] CCM1Q_DATA_AT(sub_assign_rules_table) = {
    &rule_sub_assign_forms_choice_1,
    &rule_sub_assign_forms_choice_2,
    &rule_sub_assign_forms_choice_3,
    &rule_sub_assign_forms_choice_4,
    &rule_sub_assign_forms_choice_5,
    &rule_sub_assign_forms_choice_6,
    &rule_sub_assign_forms_choice_7,
    &rule_sub_assign_forms_choice_8,
    &rule_sub_assign_forms_choice_9,
    &rule_sub_assign_forms_choice_10,
    &rule_sub_assign_forms_choice_11,
    &rule_sub_assign_forms_choice_12,
    &rule_sub_assign_forms_choice_13,
    &rule_sub_assign_forms_choice_14,
    &rule_sub_assign_forms_choice_15,
    &rule_sub_assign_forms_choice_16,
    &rule_sub_assign_forms_choice_17,
    &rule_sub_assign_forms_choice_18,
    &rule_sub_assign_forms_choice_19,
    &rule_sub_assign_forms_choice_20,
    &rule_sub_assign_forms_choice_21,
    &rule_sub_assign_forms_choice_22,
    &rule_sub_assign_forms_choice_23,
    &rule_sub_assign_forms_choice_24,
    &rule_sub_assign_forms_choice_25,
    &rule_sub_assign_forms_choice_26,
    &rule_sub_assign_forms_choice_27,
    &rule_sub_assign_forms_choice_28,
    &rule_sub_assign_forms_choice_29,
    0
};
static uint32_t sub_assign_rules_30 CCM1Q_DATA_AT(sub_assign_rules_30) = 0;
static uint8_t alignment_232[4] CCM1Q_DATA_AT(alignment_232) = {0};
static SdsInstructionRule fpu_subtract_rules_supplementary_forms[] CCM1Q_DATA_AT(fpu_subtract_rules_supplementary_forms) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 14, 0,
         register_operand_supplementary_table_2, register_operand_supplementary_table_2, fsub_x_r_l_template),
};
static SdsInstructionRule fpu_subtract_rules_supplementary_forms_2[] CCM1Q_DATA_AT(fpu_subtract_rules_supplementary_forms_2) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT_ASSIGN, 14, 0,
         register_operand_supplementary_table_2, constant_operand_supplementary_table_7_2, fsub_s_r_l_template),
};
static uint8_t fsub_s_sub_assign_rule[8] CCM1Q_DATA_AT(fsub_s_sub_assign_rule) = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x35, 0x0e, 0x00 };
static const void * link_addresses_47[3] CCM1Q_DATA_AT(link_addresses_47) = { ref_data_register_operand_supplementary_table, ref_data_constant_operand_supplementary_table_8, ref_a_fsub_srl_0 };
static uint8_t alignment_234[4] CCM1Q_DATA_AT(alignment_234) = {0};
static uint8_t fsub_d_sub_assign_rule[8] CCM1Q_DATA_AT(fsub_d_sub_assign_rule) = { 0x00, 0x02, 0x00, 0x00, 0x00, 0x35, 0x0e, 0x00 };
static const void * link_addresses_49[3] CCM1Q_DATA_AT(link_addresses_49) = { ref_data_register_operand_supplementary_table, ref_data_constant_operand_supplementary_table_9, ref_a_fsub_drl };
static uint8_t alignment_236[4] CCM1Q_DATA_AT(alignment_236) = {0};
static SdsInstructionRule comparison_forms[] CCM1Q_DATA_AT(comparison_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         indirection_or_delegate_byte_integers_operand_rules, constant_integers_and_pointers_operand_rules_21, tst_bl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         indirection_or_delegate_byte_integers_operand_rules, constant_byte_integers_operand_rules, cmp_brl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         delegate_byte_integers_operand_rules_2, operand_byte_integers_operand_rules, cmp_brl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         indirection_byte_integers_operand_rules, indirection_byte_integers_operand_rules, cmp_brl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         indirection_or_delegate_words_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_21, tst_wl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         indirection_or_delegate_words_and_pointers_operand_rules_2, constant_or_delegate_words_and_pointers_operand_rules, cmp_wrl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         delegate_words_and_pointers_operand_rules_4, operand_words_and_pointers_operand_rules, cmp_wrl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         indirection_words_and_pointers_operand_rules, indirection_words_and_pointers_operand_rules, cmp_wrl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         indirection_or_delegate_longs_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_21, tst_ll_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 9,
         delegate_longs_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_8, imoveq_lr1_zcmp_l_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         delegate_longs_and_pointers_operand_rules_2, operand_integers_and_pointers_operand_rules, cmp_wrl_0_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         indirection_or_delegate_longs_and_pointers_operand_rules, constant_or_delegate_longs_and_pointers_operand_rules, cmp_lrl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         delegate_longs_and_pointers_operand_rules, operand_longs_and_pointers_operand_rules, cmp_lrl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         indirection_longs_and_pointers_operand_rules, indirection_longs_and_pointers_operand_rules, cmp_lrl_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 5,
         indirection_single_float_operand_rules_2, indirection_single_float_operand_rules, xncmps_yj2_tst_wd_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 5,
         indirection_wide_float_operand_rules_2, indirection_wide_float_operand_rules, xncmpd_yj2_tst_wd_template),
};
static SdsInstructionRule *comparison_rules_table[] CCM1Q_DATA_AT(comparison_rules_table) = {
    &rule_comparison_forms_choice_1,
    &rule_comparison_forms_choice_2,
    &rule_comparison_forms_choice_3,
    &rule_comparison_forms_choice_4,
    &rule_comparison_forms_choice_5,
    &rule_comparison_forms_choice_6,
    &rule_comparison_forms_choice_7,
    &rule_comparison_forms_choice_8,
    &rule_comparison_forms_choice_9,
    &rule_comparison_forms_choice_10,
    &rule_comparison_forms_choice_11,
    &rule_comparison_forms_choice_12,
    &rule_comparison_forms_choice_13,
    &rule_comparison_forms_choice_14,
    &rule_comparison_forms_choice_15,
    &rule_comparison_forms_choice_16,
    0
};
static uint32_t test_value_rules_17 CCM1Q_DATA_AT(test_value_rules_17) = 0;
static uint32_t test_value_rules_18 CCM1Q_DATA_AT(test_value_rules_18) = 0;
static uint32_t test_value_rules_19 CCM1Q_DATA_AT(test_value_rules_19) = 0;
static uint32_t test_value_rules_20 CCM1Q_DATA_AT(test_value_rules_20) = 0;
static uint8_t alignment_238[4] CCM1Q_DATA_AT(alignment_238) = {0};
static SdsInstructionRule fpu_compare_rules_supplementary_forms[] CCM1Q_DATA_AT(fpu_compare_rules_supplementary_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         register_operand_supplementary_table_2, constant_operand_supplementary_table_6_2, ftst_x_l_template),
};
static SdsInstructionRule fpu_compare_rules_supplementary_forms_2[] CCM1Q_DATA_AT(fpu_compare_rules_supplementary_forms_2) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPARE, 0, 0,
         constant_operand_supplementary_table_8_2, constant_operand_supplementary_table_6_2, ftst_s_l_template),
};
static uint8_t ftst_d_test_value_rule[8] CCM1Q_DATA_AT(ftst_d_test_value_rule) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_51[3] CCM1Q_DATA_AT(link_addresses_51) = { ref_data_constant_operand_supplementary_table_9, ref_data_constant_operand_supplementary_table_6, ref_a_ftst_dl };
static uint8_t alignment_240[4] CCM1Q_DATA_AT(alignment_240) = {0};
static uint8_t fcmp_x_test_value_rule[8] CCM1Q_DATA_AT(fcmp_x_test_value_rule) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_53[3] CCM1Q_DATA_AT(link_addresses_53) = { ref_data_register_operand_supplementary_table, ref_data_register_operand_supplementary_table, ref_a_fcmp_xrl };
static uint8_t alignment_242[4] CCM1Q_DATA_AT(alignment_242) = {0};
static uint8_t fcmp_s_immediate_test_value_rule[8] CCM1Q_DATA_AT(fcmp_s_immediate_test_value_rule) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_55[3] CCM1Q_DATA_AT(link_addresses_55) = { ref_data_register_operand_supplementary_table, ref_data_constant_operand_supplementary_table_7, ref_a_fcmp_srl };
static uint8_t alignment_244[4] CCM1Q_DATA_AT(alignment_244) = {0};
static uint8_t fcmp_s_test_value_rule[8] CCM1Q_DATA_AT(fcmp_s_test_value_rule) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_57[3] CCM1Q_DATA_AT(link_addresses_57) = { ref_data_register_operand_supplementary_table, ref_data_constant_operand_supplementary_table_8, ref_a_fcmp_srl_0 };
static uint8_t alignment_246[4] CCM1Q_DATA_AT(alignment_246) = {0};
static uint8_t fcmp_d_test_value_rule[8] CCM1Q_DATA_AT(fcmp_d_test_value_rule) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_59[3] CCM1Q_DATA_AT(link_addresses_59) = { ref_data_register_operand_supplementary_table, ref_data_constant_operand_supplementary_table_9, ref_a_fcmp_drl };
static uint8_t multiply_assign_supplementary_forms_padding[4] CCM1Q_DATA_AT(multiply_assign_supplementary_forms_padding) = {0};
static SdsInstructionRule multiply_assign_supplementary_forms[] CCM1Q_DATA_AT(multiply_assign_supplementary_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_ASSIGN, 0, 0,
         delegate_byte_integers_operand_rules, delegate_byte_integers_operand_rules, mulu_wrl_template),
};
static SdsInstructionRule mul_assign_forms[] CCM1Q_DATA_AT(mul_assign_forms) = {
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules_2, operand_words_and_pointers_operand_rules_2, mulu_wrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_ASSIGN, 0, 7,
         delegate_longs_and_pointers_operand_rules_5, delegate_longs_and_pointers_operand_rules_6, xlmul_y_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_ASSIGN, 0, 7,
         delegate_longs_and_pointers_operand_rules_6, delegate_longs_and_pointers_operand_rules_5, exg_d0_d1_xlmul_ye_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_ASSIGN, 0, 5,
         indirection_floats_operand_rules, indirection_single_float_operand_rules, xnmules_yj2_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_ASSIGN, 0, 5,
         indirection_floats_operand_rules, indirection_wide_float_operand_rules, xnmuled_yj2_template),
};
static SdsInstructionRule *mul_assign_rules_table[] CCM1Q_DATA_AT(mul_assign_rules_table) = {
    &rule_byte_multiply_assign_form,
    &rule_mul_assign_forms_choice_1,
    &rule_mul_assign_forms_choice_2,
    &rule_mul_assign_forms_choice_3,
    &rule_mul_assign_forms_choice_4,
    &rule_mul_assign_forms_choice_5,
    0
};
static uint32_t mul_assign_rules_7 CCM1Q_DATA_AT(mul_assign_rules_7) = 0;
static uint8_t long_multiply_assign_rules_supplementary_forms_padding[8] CCM1Q_DATA_AT(long_multiply_assign_rules_supplementary_forms_padding) = {0};
static SdsInstructionRule long_multiply_assign_rules_supplementary_forms[] CCM1Q_DATA_AT(long_multiply_assign_rules_supplementary_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_3, operand_longs_and_pointers_operand_rules_2, mulu_l_r_l_template),
};
static SdsInstructionRule fpu_multiply_rules_supplementary_forms[] CCM1Q_DATA_AT(fpu_multiply_rules_supplementary_forms) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_ASSIGN, 14, 0,
         register_operand_supplementary_table_2, register_operand_supplementary_table_2, fmul_x_r_l_template),
};
static SdsInstructionRule fpu_multiply_rules_supplementary_forms_2[] CCM1Q_DATA_AT(fpu_multiply_rules_supplementary_forms_2) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_ASSIGN, 14, 0,
         register_operand_supplementary_table_2, constant_operand_supplementary_table_7_2, fmul_s_r_l_template),
};
static uint8_t fmul_s_mul_assign_rule[8] CCM1Q_DATA_AT(fmul_s_mul_assign_rule) = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x36, 0x0e, 0x00 };
static const void * link_addresses_61[3] CCM1Q_DATA_AT(link_addresses_61) = { ref_data_register_operand_supplementary_table, ref_data_constant_operand_supplementary_table_8, ref_a_fmul_srl_0 };
static uint8_t alignment_248[4] CCM1Q_DATA_AT(alignment_248) = {0};
static uint8_t fmul_d_mul_assign_rule[8] CCM1Q_DATA_AT(fmul_d_mul_assign_rule) = { 0x00, 0x02, 0x00, 0x00, 0x00, 0x36, 0x0e, 0x00 };
static const void * link_addresses_63[3] CCM1Q_DATA_AT(link_addresses_63) = { ref_data_register_operand_supplementary_table, ref_data_constant_operand_supplementary_table_9, ref_a_fmul_drl };
static uint8_t alignment_250[4] CCM1Q_DATA_AT(alignment_250) = {0};
static SdsInstructionRule div_assign_forms[] CCM1Q_DATA_AT(div_assign_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 0, 0,
         delegate_unsigned_byte_operand_rules, delegate_unsigned_byte_operand_rules, and_l0xff_land_w0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 0, 0,
         delegate_unsigned_words_and_pointers_operand_rules, delegate_unsigned_words_and_pointers_operand_rules_2, and_l0xffff_ldiv_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 0, 7,
         delegate_unsigned_longs_and_pointers_operand_rules, delegate_unsigned_longs_and_pointers_operand_rules_2, xldivu_y_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 0, 0,
         delegate_signed_byte_operand_rules, delegate_signed_byte_operand_rules, ext_wlext_llext_w_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 0, 0,
         delegate_signed_word_operand_rules_2, delegate_signed_word_operand_rules_3, ext_lldivs_wrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 0, 7,
         delegate_signed_long_operand_rules, delegate_signed_long_operand_rules_2, xldivs_y_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 0, 5,
         indirection_floats_operand_rules, indirection_single_float_operand_rules, xndives_yj2_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 0, 5,
         indirection_floats_operand_rules, indirection_wide_float_operand_rules, xndived_yj2_template),
};
static SdsInstructionRule *div_assign_rules_table[] CCM1Q_DATA_AT(div_assign_rules_table) = {
    &rule_div_assign_forms_choice_1,
    &rule_div_assign_forms_choice_2,
    &rule_div_assign_forms_choice_3,
    &rule_div_assign_forms_choice_4,
    &rule_div_assign_forms_choice_5,
    &rule_div_assign_forms_choice_6,
    &rule_div_assign_forms_choice_7,
    &rule_div_assign_forms_choice_8,
    0
};
static uint32_t div_assign_rules_9 CCM1Q_DATA_AT(div_assign_rules_9) = 0;
static uint8_t alignment_252[8] CCM1Q_DATA_AT(alignment_252) = {0};
static SdsInstructionRule divide_assign_alternative_supplementary_forms[] CCM1Q_DATA_AT(divide_assign_alternative_supplementary_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 0, 0,
         delegate_signed_byte_operand_rules, delegate_signed_byte_operand_rules, extb_l_l_ext_w_r_divs_w_r_l_template),
};
static SdsInstructionRule long_divide_assign_rules_supplementary_forms[] CCM1Q_DATA_AT(long_divide_assign_rules_supplementary_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 0, 0,
         delegate_unsigned_longs_and_pointers_operand_rules_3, delegate_operand_supplementary_table_3_2, divu_l_r_l_template),
};
static SdsInstructionRule long_divide_assign_rules_supplementary_forms_2[] CCM1Q_DATA_AT(long_divide_assign_rules_supplementary_forms_2) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 0, 0,
         delegate_signed_long_operand_rules_3, delegate_operand_supplementary_table_2_2, divs_l_r_l_template),
};
static SdsInstructionRule fpu_divide_rules_supplementary_forms[] CCM1Q_DATA_AT(fpu_divide_rules_supplementary_forms) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 14, 0,
         register_operand_supplementary_table_2, register_operand_supplementary_table_2, fdiv_x_r_l_template),
};
static SdsInstructionRule fpu_divide_rules_supplementary_forms_2[] CCM1Q_DATA_AT(fpu_divide_rules_supplementary_forms_2) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE_ASSIGN, 14, 0,
         register_operand_supplementary_table_2, constant_operand_supplementary_table_7_2, fdiv_s_r_l_template),
};
static uint8_t fdiv_s_div_assign_rule[8] CCM1Q_DATA_AT(fdiv_s_div_assign_rule) = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x37, 0x0e, 0x00 };
static const void * link_addresses_65[3] CCM1Q_DATA_AT(link_addresses_65) = { ref_data_register_operand_supplementary_table, ref_data_constant_operand_supplementary_table_8, ref_a_fdiv_srl_0 };
static uint8_t alignment_254[4] CCM1Q_DATA_AT(alignment_254) = {0};
static uint8_t fdiv_d_div_assign_rule[8] CCM1Q_DATA_AT(fdiv_d_div_assign_rule) = { 0x00, 0x02, 0x00, 0x00, 0x00, 0x37, 0x0e, 0x00 };
static const void * link_addresses_67[3] CCM1Q_DATA_AT(link_addresses_67) = { ref_data_register_operand_supplementary_table, ref_data_constant_operand_supplementary_table_9, ref_a_fdiv_drl };
static uint8_t alignment_256[4] CCM1Q_DATA_AT(alignment_256) = {0};
static SdsInstructionRule remainder_assign_forms[] CCM1Q_DATA_AT(remainder_assign_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REMAINDER_ASSIGN, 0, 0,
         delegate_unsigned_byte_operand_rules, delegate_unsigned_byte_operand_rules, and_l0xff_land_w0_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REMAINDER_ASSIGN, 0, 0,
         delegate_unsigned_words_and_pointers_operand_rules, delegate_unsigned_words_and_pointers_operand_rules_2, and_l0xffff_ldiv_0_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REMAINDER_ASSIGN, 0, 7,
         delegate_unsigned_longs_and_pointers_operand_rules, delegate_unsigned_longs_and_pointers_operand_rules_2, xlmodu_y_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REMAINDER_ASSIGN, 0, 0,
         delegate_signed_byte_operand_rules, delegate_signed_byte_operand_rules, ext_wlext_llext_w_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REMAINDER_ASSIGN, 0, 0,
         delegate_signed_word_operand_rules_2, delegate_signed_word_operand_rules_3, ext_lldivs_wrlsw_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REMAINDER_ASSIGN, 0, 7,
         delegate_signed_long_operand_rules, delegate_signed_long_operand_rules_2, xlmods_y_template),
};
static SdsInstructionRule *remainder_assign_rules_table[] CCM1Q_DATA_AT(remainder_assign_rules_table) = {
    &rule_remainder_assign_forms_choice_1,
    &rule_remainder_assign_forms_choice_2,
    &rule_remainder_assign_forms_choice_3,
    &rule_remainder_assign_forms_choice_4,
    &rule_remainder_assign_forms_choice_5,
    &rule_remainder_assign_forms_choice_6,
    0
};
static uint32_t signed_long_remainder_stack_rule_slot_storage CCM1Q_DATA_AT(signed_long_remainder_stack_rule_slot_storage) = 0;
static uint8_t alignment_258[8] CCM1Q_DATA_AT(alignment_258) = {0};
static SdsInstructionRule remainder_assign_alternative_supplementary_forms[] CCM1Q_DATA_AT(remainder_assign_alternative_supplementary_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REMAINDER_ASSIGN, 0, 0,
         delegate_signed_byte_operand_rules, delegate_signed_byte_operand_rules, extb_l_l_ext_w_r_divs_w_r_l_s_template),
};
static SdsInstructionRule long_remainder_assign_rules_supplementary_forms[] CCM1Q_DATA_AT(long_remainder_assign_rules_supplementary_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REMAINDER_ASSIGN, 0, 1,
         delegate_unsigned_longs_and_pointers_operand_rules_3, delegate_operand_supplementary_table_3_2, divul_l_r_1_l_move_l_1_l_template),
};
static SdsInstructionRule long_remainder_assign_rules_supplementary_forms_2[] CCM1Q_DATA_AT(long_remainder_assign_rules_supplementary_forms_2) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_REMAINDER_ASSIGN, 0, 1,
         delegate_signed_long_operand_rules_3, delegate_operand_supplementary_table_2_2, divsl_l_r_1_l_move_l_1_l_template),
};
static uint8_t unsigned_long_remainder_stack_rule_storage[8] CCM1Q_DATA_AT(unsigned_long_remainder_stack_rule_storage) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x38, 0x00, 0x00 };
static const void * link_addresses_69[3] CCM1Q_DATA_AT(link_addresses_69) = { ref_data_delegate_unsigned_longs_and_pointers_operand_rules_3_table, ref_data_delegate_unsigned_longs_and_pointers_operand_rules_3_table, ref_a_move_lra7_divul_l };
static uint8_t alignment_260[4] CCM1Q_DATA_AT(alignment_260) = {0};
static uint8_t signed_long_remainder_stack_rule_storage[8] CCM1Q_DATA_AT(signed_long_remainder_stack_rule_storage) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x38, 0x00, 0x00 };
static const void * link_addresses_71[3] CCM1Q_DATA_AT(link_addresses_71) = { ref_data_delegate_signed_long_operand_rules_3_table, ref_data_delegate_signed_long_operand_rules_3_table, ref_a_move_lra7_divsl_l };
static uint8_t alignment_262[4] CCM1Q_DATA_AT(alignment_262) = {0};
static SdsInstructionRule shift_left_assign_forms[] CCM1Q_DATA_AT(shift_left_assign_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT_ASSIGN, 2, 0,
         delegate_byte_integers_operand_rules, register_integers_and_pointers_operand_rules, lsl_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT_ASSIGN, 2, 0,
         delegate_byte_integers_operand_rules, constant_integers_and_pointers_operand_rules, add_bll_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT_ASSIGN, 2, 0,
         delegate_byte_integers_operand_rules, constant_integers_and_pointers_operand_rules_20, lsl_brl_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT_ASSIGN, 2, 0,
         delegate_words_and_pointers_operand_rules_2, register_integers_and_pointers_operand_rules, lsl_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT_ASSIGN, 2, 0,
         delegate_words_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules, add_wll_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT_ASSIGN, 2, 0,
         delegate_words_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_20, lsl_wrl_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT_ASSIGN, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules, lsl_wl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT_ASSIGN, 2, 0,
         delegate_longs_and_pointers_operand_rules_3, register_integers_and_pointers_operand_rules, lsl_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT_ASSIGN, 2, 0,
         delegate_longs_and_pointers_operand_rules_3, constant_integers_and_pointers_operand_rules, add_lll_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_LEFT_ASSIGN, 2, 0,
         delegate_longs_and_pointers_operand_rules_3, constant_integers_and_pointers_operand_rules_20, lsl_lrl_0_template),
};
static SdsInstructionRule *shift_left_assign_rules_supplementary_table[] CCM1Q_DATA_AT(shift_left_assign_rules_supplementary_table) = {
    &rule_shift_left_assign_forms_choice_1,
    &rule_shift_left_assign_forms_choice_2,
    &rule_shift_left_assign_forms_choice_3,
    &rule_shift_left_assign_forms_choice_4,
    &rule_shift_left_assign_forms_choice_5,
    &rule_shift_left_assign_forms_choice_6,
    &rule_shift_left_assign_forms_choice_7,
    &rule_shift_left_assign_forms_choice_8,
    &rule_shift_left_assign_forms_choice_9,
    &rule_shift_left_assign_forms_choice_10,
    0
};
static uint8_t shift_left_assign_rules_supplementary_table_padding[4] CCM1Q_DATA_AT(shift_left_assign_rules_supplementary_table_padding) = {0};
static SdsInstructionRule shift_right_assign_supplementary_forms[] CCM1Q_DATA_AT(shift_right_assign_supplementary_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         delegate_signed_byte_operand_rules, register_integers_and_pointers_operand_rules, asr_b_r_l_template),
};
static SdsInstructionRule shift_right_assign_forms[] CCM1Q_DATA_AT(shift_right_assign_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         delegate_signed_byte_operand_rules, constant_integers_and_pointers_operand_rules_20, asr_brl_0_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         delegate_unsigned_byte_operand_rules, register_integers_and_pointers_operand_rules, lsr_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         delegate_unsigned_byte_operand_rules, constant_integers_and_pointers_operand_rules_20, lsr_brl_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         delegate_signed_word_operand_rules_2, register_integers_and_pointers_operand_rules, asr_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         delegate_signed_word_operand_rules_2, constant_integers_and_pointers_operand_rules_20, asr_wrl_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         delegate_signed_word_operand_rules_4, constant_integers_and_pointers_operand_rules, asr_wl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         delegate_unsigned_words_and_pointers_operand_rules, register_integers_and_pointers_operand_rules, lsr_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         delegate_unsigned_words_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_20, lsr_wrl_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         delegate_unsigned_words_and_pointers_operand_rules_3, constant_integers_and_pointers_operand_rules, lsr_wl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         delegate_signed_long_operand_rules_3, register_integers_and_pointers_operand_rules, asr_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         delegate_signed_long_operand_rules_3, constant_integers_and_pointers_operand_rules_20, asr_lrl_0_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         delegate_unsigned_longs_and_pointers_operand_rules_3, register_integers_and_pointers_operand_rules, lsr_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SHIFT_RIGHT_ASSIGN, 2, 0,
         delegate_unsigned_longs_and_pointers_operand_rules_3, constant_integers_and_pointers_operand_rules_20, lsr_lrl_0_template),
};
static SdsInstructionRule *shift_right_assign_rules_supplementary_table[] CCM1Q_DATA_AT(shift_right_assign_rules_supplementary_table) = {
    &rule_shift_right_assign_supplementary_forms,
    &rule_shift_right_assign_forms_choice_1,
    &rule_shift_right_assign_forms_choice_2,
    &rule_shift_right_assign_forms_choice_3,
    &rule_shift_right_assign_forms_choice_4,
    &rule_shift_right_assign_forms_choice_5,
    &rule_shift_right_assign_forms_choice_6,
    &rule_shift_right_assign_forms_choice_7,
    &rule_shift_right_assign_forms_choice_8,
    &rule_shift_right_assign_forms_choice_9,
    &rule_shift_right_assign_forms_choice_10,
    &rule_shift_right_assign_forms_choice_11,
    &rule_shift_right_assign_forms_choice_12,
    &rule_shift_right_assign_forms_choice_13,
    0
};
static uint8_t shift_right_assign_rules_supplementary_table_padding[4] CCM1Q_DATA_AT(shift_right_assign_rules_supplementary_table_padding) = {0};
static SdsInstructionRule and_assign_supplementary_forms[] CCM1Q_DATA_AT(and_assign_supplementary_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 0, 0,
         indirection_or_delegate_byte_integers_operand_rules, operand_constant_rules_3_2, bclr_rl_template),
};
static SdsInstructionRule and_assign_forms[] CCM1Q_DATA_AT(and_assign_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 2, 0,
         delegate_byte_integers_operand_rules, operand_byte_integers_operand_rules_2, and_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 2, 0,
         indirection_or_delegate_byte_integers_operand_rules_2, delegate_byte_integers_operand_rules, and_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 2, 0,
         indirection_or_delegate_byte_integers_operand_rules, constant_byte_integers_operand_rules, and_brl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_22, bclr_rl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules_3, constant_integers_and_pointers_operand_rules_23, bclr_rlx1_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules_3, constant_integers_and_pointers_operand_rules_24, bclr_r8_l_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 2, 0,
         delegate_words_and_pointers_operand_rules_2, operand_words_and_pointers_operand_rules_2, and_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules, delegate_words_and_pointers_operand_rules_2, and_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules_2, constant_or_delegate_words_and_pointers_operand_rules, and_wrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_3, constant_integers_and_pointers_operand_rules_25, bclr_rl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_4, constant_integers_and_pointers_operand_rules_26, bclr_rlx3_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_4, constant_integers_and_pointers_operand_rules_27, bclr_r8_lx2_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_4, constant_integers_and_pointers_operand_rules_28, bclr_r0x10_lx1_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_4, constant_integers_and_pointers_operand_rules_29, bclr_r0x18_l_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 2, 0,
         delegate_longs_and_pointers_operand_rules_3, operand_longs_and_pointers_operand_rules_2, and_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 2, 0,
         indirection_or_delegate_longs_and_pointers_operand_rules_2, delegate_longs_and_pointers_operand_rules_3, and_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 2, 9,
         indirection_or_delegate_longs_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_8, imoveq_lr1_zand_l_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_AND_ASSIGN, 2, 0,
         indirection_or_delegate_longs_and_pointers_operand_rules, constant_or_delegate_longs_and_pointers_operand_rules, and_lrl_template),
};
static SdsInstructionRule *and_assign_rules_table[] CCM1Q_DATA_AT(and_assign_rules_table) = {
    &rule_byte_and_assign_form,
    &rule_and_assign_forms_choice_1,
    &rule_and_assign_forms_choice_2,
    &rule_and_assign_forms_choice_3,
    &rule_and_assign_forms_choice_4,
    &rule_and_assign_forms_choice_5,
    &rule_and_assign_forms_choice_6,
    &rule_and_assign_forms_choice_7,
    &rule_and_assign_forms_choice_8,
    &rule_and_assign_forms_choice_9,
    &rule_and_assign_forms_choice_10,
    &rule_and_assign_forms_choice_11,
    &rule_and_assign_forms_choice_12,
    &rule_and_assign_forms_choice_13,
    &rule_and_assign_forms_choice_14,
    &rule_and_assign_forms_choice_15,
    &rule_and_assign_forms_choice_16,
    &rule_and_assign_forms_choice_17,
    &rule_and_assign_forms_choice_18,
    0
};
static SdsInstructionRule or_assign_forms[] CCM1Q_DATA_AT(or_assign_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 0, 0,
         indirection_or_delegate_byte_integers_operand_rules, constant_integers_and_pointers_operand_rules_10, bset_rl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 2, 0,
         delegate_byte_integers_operand_rules, operand_byte_integers_operand_rules_2, or_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 2, 0,
         indirection_or_delegate_byte_integers_operand_rules_2, delegate_byte_integers_operand_rules, or_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 2, 0,
         indirection_or_delegate_byte_integers_operand_rules, constant_byte_integers_operand_rules, or_brl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_11, bset_rl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules_3, constant_integers_and_pointers_operand_rules_12, bset_rlx1_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules_3, constant_integers_and_pointers_operand_rules_13, bset_r8_l_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 2, 0,
         delegate_words_and_pointers_operand_rules_2, operand_words_and_pointers_operand_rules_2, or_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules, delegate_words_and_pointers_operand_rules_2, or_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules_2, constant_or_delegate_words_and_pointers_operand_rules, or_wrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_3, constant_integers_and_pointers_operand_rules_14, bset_rl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_4, constant_integers_and_pointers_operand_rules_15, bset_rlx3_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_4, constant_integers_and_pointers_operand_rules_16, bset_r8_lx2_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_4, constant_integers_and_pointers_operand_rules_17, bset_r0x10_lx1_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_4, constant_integers_and_pointers_operand_rules_18, bset_r0x18_l_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 2, 0,
         delegate_longs_and_pointers_operand_rules_3, operand_longs_and_pointers_operand_rules_2, or_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 2, 0,
         indirection_or_delegate_longs_and_pointers_operand_rules_2, delegate_longs_and_pointers_operand_rules_3, or_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 2, 9,
         indirection_or_delegate_longs_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_8, imoveq_lr1_zor_l1_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_OR_ASSIGN, 2, 0,
         indirection_or_delegate_longs_and_pointers_operand_rules, constant_or_delegate_longs_and_pointers_operand_rules, or_lrl_template),
};
static SdsInstructionRule *or_assign_rules_table[] CCM1Q_DATA_AT(or_assign_rules_table) = {
    &rule_or_assign_forms_choice_1,
    &rule_or_assign_forms_choice_2,
    &rule_or_assign_forms_choice_3,
    &rule_or_assign_forms_choice_4,
    &rule_or_assign_forms_choice_5,
    &rule_or_assign_forms_choice_6,
    &rule_or_assign_forms_choice_7,
    &rule_or_assign_forms_choice_8,
    &rule_or_assign_forms_choice_9,
    &rule_or_assign_forms_choice_10,
    &rule_or_assign_forms_choice_11,
    &rule_or_assign_forms_choice_12,
    &rule_or_assign_forms_choice_13,
    &rule_or_assign_forms_choice_14,
    &rule_or_assign_forms_choice_15,
    &rule_or_assign_forms_choice_16,
    &rule_or_assign_forms_choice_17,
    &rule_or_assign_forms_choice_18,
    &rule_or_assign_forms_choice_19,
    0
};
static SdsInstructionRule xor_assign_forms[] CCM1Q_DATA_AT(xor_assign_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 0, 0,
         indirection_or_delegate_byte_integers_operand_rules, constant_integers_and_pointers_operand_rules_10, bchg_rl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 2, 0,
         indirection_or_delegate_byte_integers_operand_rules, delegate_byte_integers_operand_rules, eor_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 2, 0,
         indirection_or_delegate_byte_integers_operand_rules, constant_byte_integers_operand_rules, eor_brl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_11, bchg_rl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules_3, constant_integers_and_pointers_operand_rules_12, bchg_rlx1_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules_3, constant_integers_and_pointers_operand_rules_13, bchg_r8_l_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules_2, delegate_words_and_pointers_operand_rules_2, eor_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules_2, constant_or_delegate_words_and_pointers_operand_rules, eor_wrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_3, constant_integers_and_pointers_operand_rules_14, bchg_rl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_4, constant_integers_and_pointers_operand_rules_15, bchg_rlx3_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_4, constant_integers_and_pointers_operand_rules_16, bchg_r8_lx2_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_4, constant_integers_and_pointers_operand_rules_17, bchg_r0x10_lx1_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_4, constant_integers_and_pointers_operand_rules_18, bchg_r0x18_l_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 2, 0,
         indirection_or_delegate_longs_and_pointers_operand_rules, delegate_longs_and_pointers_operand_rules_3, eor_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 2, 9,
         indirection_or_delegate_longs_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_8, imoveq_lr1_zeor_l_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_XOR_ASSIGN, 2, 0,
         indirection_or_delegate_longs_and_pointers_operand_rules, constant_or_delegate_longs_and_pointers_operand_rules, eor_lrl_template),
};
static SdsInstructionRule *xor_assign_rules_table[] CCM1Q_DATA_AT(xor_assign_rules_table) = {
    &rule_xor_assign_forms_choice_1,
    &rule_xor_assign_forms_choice_2,
    &rule_xor_assign_forms_choice_3,
    &rule_xor_assign_forms_choice_4,
    &rule_xor_assign_forms_choice_5,
    &rule_xor_assign_forms_choice_6,
    &rule_xor_assign_forms_choice_7,
    &rule_xor_assign_forms_choice_8,
    &rule_xor_assign_forms_choice_9,
    &rule_xor_assign_forms_choice_10,
    &rule_xor_assign_forms_choice_11,
    &rule_xor_assign_forms_choice_12,
    &rule_xor_assign_forms_choice_13,
    &rule_xor_assign_forms_choice_14,
    &rule_xor_assign_forms_choice_15,
    &rule_xor_assign_forms_choice_16,
    0
};
static uint8_t xor_assign_rules_table_alignment[4] CCM1Q_DATA_AT(xor_assign_rules_table_alignment) = {0};
static SdsInstructionRule neg_in_place_forms[] CCM1Q_DATA_AT(neg_in_place_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_NEGATE_IN_PLACE, 2, 0,
         indirection_or_delegate_byte_integers_operand_rules, 0, neg_bl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_NEGATE_IN_PLACE, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules_2, 0, neg_wl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_NEGATE_IN_PLACE, 2, 0,
         indirection_or_delegate_longs_and_pointers_operand_rules, 0, neg_ll_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_NEGATE_IN_PLACE, 0, 0,
         delegate_single_float_operand_rules, 0, eori_w0x8000_l_template),
};
static SdsInstructionRule negate_in_place_supplementary_forms[] CCM1Q_DATA_AT(negate_in_place_supplementary_forms) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_NEGATE_IN_PLACE, 0, 0,
         indirection_or_delegate_single_float_operand_rules, 0, eori_l_0x80000000_l_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_NEGATE_IN_PLACE, 0, 0,
         operand_delegate_rules_5_2, 0, eori_w0x8000_l_template),
};
static SdsInstructionRule *neg_in_place_rules_table[] CCM1Q_DATA_AT(neg_in_place_rules_table) = {
    &rule_neg_in_place_forms_choice_1,
    &rule_neg_in_place_forms_choice_2,
    &rule_neg_in_place_forms_choice_3,
    &rule_neg_in_place_forms_choice_4,
    &rule_single_float_negate_in_place_form,
    &rule_wide_float_negate_in_place_form,
    0
};
static uint8_t neg_in_place_rules_table_alignment[4] CCM1Q_DATA_AT(neg_in_place_rules_table_alignment) = {0};
static SdsInstructionRule fpu_negate_rules_supplementary_forms[] CCM1Q_DATA_AT(fpu_negate_rules_supplementary_forms) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_NEGATE_IN_PLACE, 14, 0,
         register_operand_supplementary_table_2, register_operand_supplementary_table_2, fneg_x_l_template),
};
static SdsInstructionRule complement_in_place_forms[] CCM1Q_DATA_AT(complement_in_place_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPLEMENT_IN_PLACE, 2, 0,
         indirection_or_delegate_byte_integers_operand_rules, 0, not_bl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPLEMENT_IN_PLACE, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules_2, 0, not_wl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_COMPLEMENT_IN_PLACE, 2, 0,
         indirection_or_delegate_longs_and_pointers_operand_rules, 0, not_ll_template),
};
static SdsInstructionRule *complement_in_place_rules_table[] CCM1Q_DATA_AT(complement_in_place_rules_table) = {
    &rule_complement_in_place_forms_choice_1,
    &rule_complement_in_place_forms_choice_2,
    &rule_complement_in_place_forms_choice_3,
    0
};
static SdsInstructionRule extend_in_place_forms[] CCM1Q_DATA_AT(extend_in_place_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 0, 0,
         operand_byte_integers_operand_rules, 0, empty_template_2),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 0, 0,
         delegate_words_and_pointers_operand_rules_2, 0, empty_template_2),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 0, 0,
         delegate_longs_and_pointers_operand_rules_3, 0, empty_template_2),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 2, 0,
         delegate_signed_byte_operand_rules, 0, ext_wl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 2, 0,
         delegate_unsigned_byte_operand_rules, 0, and_w0xff_l_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 0, 0,
         operand_words_and_pointers_operand_rules, 0, empty_template_2),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 0, 0,
         delegate_longs_and_pointers_operand_rules, 0, empty_template_2),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 2, 0,
         delegate_signed_byte_operand_rules, 0, ext_wlext_ll_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 2, 0,
         delegate_unsigned_byte_operand_rules, 0, and_l0xff_l_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 2, 0,
         delegate_signed_word_operand_rules_2, 0, ext_ll_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 2, 0,
         delegate_unsigned_words_and_pointers_operand_rules, 0, and_l0xffff_l_template),
};
static SdsInstructionRule extend_in_place_supplementary_forms[] CCM1Q_DATA_AT(extend_in_place_supplementary_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 0, 0,
         operand_longs_and_pointers_operand_rules, 0, empty_template_2),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 0, 0,
         indirection_or_delegate_single_float_operand_rules, 0, empty_template_2),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 0, 0,
         operand_delegate_rules_5_2, 0, empty_template_2),
};
static SdsInstructionRule *extend_in_place_rules_table[] CCM1Q_DATA_AT(extend_in_place_rules_table) = {
    &rule_extend_in_place_forms_choice_1,
    &rule_extend_in_place_forms_choice_2,
    &rule_extend_in_place_forms_choice_3,
    &rule_extend_in_place_forms_choice_4,
    &rule_extend_in_place_forms_choice_5,
    &rule_extend_in_place_forms_choice_6,
    &rule_extend_in_place_forms_choice_7,
    &rule_extend_in_place_forms_choice_8,
    &rule_extend_in_place_forms_choice_9,
    &rule_extend_in_place_forms_choice_10,
    &rule_extend_in_place_forms_choice_11,
    &rule_long_extend_in_place_form,
    &rule_single_float_extend_in_place_form,
    &rule_wide_float_extend_in_place_form,
    0
};
static uint32_t extend_in_place_rules_15 CCM1Q_DATA_AT(extend_in_place_rules_15) = 0;
static uint8_t byte_extension_rule_supplementary_forms_padding[8] CCM1Q_DATA_AT(byte_extension_rule_supplementary_forms_padding) = {0};
static SdsInstructionRule byte_extension_rule_supplementary_forms[] CCM1Q_DATA_AT(byte_extension_rule_supplementary_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 2, 0,
         delegate_signed_byte_operand_rules, 0, operand_template_16),
};
static SdsInstructionRule fpu_extend_rules_supplementary_forms[] CCM1Q_DATA_AT(fpu_extend_rules_supplementary_forms) = {
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 0, 0,
         delegate_operand_supplementary_table_9_2, 0, empty_template_2),
};
static SdsInstructionRule fpu_extend_rules_supplementary_forms_2[] CCM1Q_DATA_AT(fpu_extend_rules_supplementary_forms_2) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_EXTEND_IN_PLACE, 0, 0,
         delegate_operand_supplementary_table_10_2, 0, empty_template_2),
};
static SdsInstructionRule bit_field_test_forms[] CCM1Q_DATA_AT(bit_field_test_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_BIT_FIELD_TEST, 0, 0,
         delegate_signed_byte_operand_rules, constant_integers_and_pointers_operand_rules_30, empty_template_2),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_BIT_FIELD_TEST, 0, 0,
         delegate_unsigned_byte_operand_rules, constant_integers_and_pointers_operand_rules_30, empty_template_2),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_BIT_FIELD_TEST, 2, 0,
         delegate_signed_byte_operand_rules, constant_integers_and_pointers_operand_rules_20, btst_lr1_lbeq_sgo_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_BIT_FIELD_TEST, 2, 0,
         delegate_unsigned_byte_operand_rules, constant_integers_and_pointers_operand_rules_20, and_b1_r1_l_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_BIT_FIELD_TEST, 0, 0,
         delegate_signed_word_operand_rules_2, constant_integers_and_pointers_operand_rules_31, empty_template_2),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_BIT_FIELD_TEST, 0, 0,
         delegate_unsigned_words_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_31, empty_template_2),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_BIT_FIELD_TEST, 2, 0,
         delegate_signed_word_operand_rules_2, constant_integers_and_pointers_operand_rules_32, btst_lr1_lbeq_sgo_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_BIT_FIELD_TEST, 2, 0,
         delegate_unsigned_words_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_32, and_w1_r1_l_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_BIT_FIELD_TEST, 0, 0,
         delegate_signed_long_operand_rules_3, constant_integers_and_pointers_operand_rules_33, empty_template_2),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_BIT_FIELD_TEST, 0, 0,
         delegate_unsigned_longs_and_pointers_operand_rules_3, constant_integers_and_pointers_operand_rules_33, empty_template_2),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_BIT_FIELD_TEST, 2, 0,
         delegate_signed_long_operand_rules_3, constant_integers_and_pointers_operand_rules_34, btst_lr1_lbeq_sgo_1_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_BIT_FIELD_TEST, 2, 0,
         delegate_unsigned_longs_and_pointers_operand_rules_3, constant_integers_and_pointers_operand_rules_34, and_l1_r1_l_template),
};
static SdsInstructionRule *bit_field_test_rules_supplementary_table[] CCM1Q_DATA_AT(bit_field_test_rules_supplementary_table) = {
    &rule_bit_field_test_forms_choice_1,
    &rule_bit_field_test_forms_choice_2,
    &rule_bit_field_test_forms_choice_3,
    &rule_bit_field_test_forms_choice_4,
    &rule_bit_field_test_forms_choice_5,
    &rule_bit_field_test_forms_choice_6,
    &rule_bit_field_test_forms_choice_7,
    &rule_bit_field_test_forms_choice_8,
    &rule_bit_field_test_forms_choice_9,
    &rule_bit_field_test_forms_choice_10,
    &rule_bit_field_test_forms_choice_11,
    &rule_bit_field_test_forms_choice_12,
    0
};
static uint8_t bit_field_test_rules_supplementary_table_padding[4] CCM1Q_DATA_AT(bit_field_test_rules_supplementary_table_padding) = {0};
static SdsInstructionRule call_no_arguments_supplementary_forms[] CCM1Q_DATA_AT(call_no_arguments_supplementary_forms) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_ANY, EXPR_CALL_NO_ARGUMENTS, 0, 7,
         operand_indirection_rules_6, 0, x_l_y_template),
};
static SdsInstructionRule call_without_arguments_forms[] CCM1Q_DATA_AT(call_without_arguments_forms) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_ANY, EXPR_CALL_NO_ARGUMENTS, 0, 0,
         delegate_function_operand_rules, 0, jsr_l_template),
};
static SdsInstructionRule *call_without_arguments_rules_supplementary_table[] CCM1Q_DATA_AT(call_without_arguments_rules_supplementary_table) = {
    &rule_call_no_arguments_supplementary_forms,
    &rule_call_without_arguments_forms,
    0
};
static uint8_t call_without_arguments_rules_supplementary_table_padding[4] CCM1Q_DATA_AT(call_without_arguments_rules_supplementary_table_padding) = {0};
static SdsInstructionRule call_with_result_address_supplementary_forms[] CCM1Q_DATA_AT(call_with_result_address_supplementary_forms) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_ANY, EXPR_CALL_WITH_RESULT_ADDRESS, 0, 7,
         operand_indirection_rules_6, result_rule_override_operand_rules, x_l_y_template),
};
static SdsInstructionRule call_with_result_address_forms[] CCM1Q_DATA_AT(call_with_result_address_forms) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_ANY, EXPR_CALL_WITH_RESULT_ADDRESS, 0, 0,
         delegate_function_operand_rules, result_rule_override_operand_rules, jsr_l_template),
};
static SdsInstructionRule *call_with_result_address_rules_supplementary_table[] CCM1Q_DATA_AT(call_with_result_address_rules_supplementary_table) = {
    &rule_call_with_result_address_supplementary_forms,
    &rule_call_with_result_address_forms,
    0
};
static uint8_t call_with_result_address_rules_supplementary_table_padding[4] CCM1Q_DATA_AT(call_with_result_address_rules_supplementary_table_padding) = {0};
static SdsInstructionRule push_argument_supplementary_forms[] CCM1Q_DATA_AT(push_argument_supplementary_forms) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         operand_byte_integers_operand_rules, 0, operand_template_17),
};
static SdsInstructionRule push_forms[] CCM1Q_DATA_AT(push_forms) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         operand_words_and_pointers_operand_rules, 0, move_wla7_template),
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         constant_integers_and_pointers_operand_rules_21, 0, clr_la7_template),
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         delegate_longs_and_pointers_operand_rules_7, 0, pea_l_template),
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         operand_longs_and_pointers_operand_rules, 0, move_lla7_template),
};
static SdsInstructionRule push_argument_or_negate_supplementary_forms[] CCM1Q_DATA_AT(push_argument_or_negate_supplementary_forms) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         operand_constant_rules_4, 0, operand_template_18),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_NEGATE, 0, 0,
         indirection_or_delegate_single_float_operand_rules, 0, operand_template_19),
};
static SdsInstructionRule *negate_single_float_operand_rules_table[] CCM1Q_DATA_AT(negate_single_float_operand_rules_table) = {
    &rule_single_float_negate_form,
    0
};
static SdsInstructionRule push_argument_scalar_or_aggregate_forms[] CCM1Q_DATA_AT(push_argument_scalar_or_aggregate_forms) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         negate_single_float_operand_rules, 0, move_lla7_eori_b0_template),
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         indirection_or_delegate_single_float_operand_rules, 0, move_lla7_1_template),
};
static SdsInstructionRule push_argument_or_negate_supplementary_forms_2[] CCM1Q_DATA_AT(push_argument_or_negate_supplementary_forms_2) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         operand_constant_rules_2_2, 0, operand_template_20),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_NEGATE, 0, 0,
         operand_delegate_rules_5_2, 0, operand_template_21),
};
static SdsInstructionRule *negate_wide_float_operand_rules_table[] CCM1Q_DATA_AT(negate_wide_float_operand_rules_table) = {
    &rule_wide_float_negate_form,
    0
};
static SdsInstructionRule push_argument_scalar_or_aggregate_forms_2[] CCM1Q_DATA_AT(push_argument_scalar_or_aggregate_forms_2) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         negate_wide_float_operand_rules, 0, move_llx4_a7_move_template),
};
static SdsInstructionRule push_argument_supplementary_forms_2[] CCM1Q_DATA_AT(push_argument_supplementary_forms_2) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         operand_delegate_rules_5_2, 0, operand_template_22),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_BYTE, EXPR_PUSH_ARGUMENT, 0, 0,
         operand_delegate_rules_8_2, 0, operand_template_23),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_BYTE_ALIGNED_WORD, EXPR_PUSH_ARGUMENT, 0, 0,
         operand_delegate_rules_9_2, 0, operand_template_24),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_THREE_BYTES, EXPR_PUSH_ARGUMENT, 0, 0,
         operand_delegate_rules_9_2, 0, operand_template_25),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_BYTE_ALIGNED_LONG, EXPR_PUSH_ARGUMENT, 0, 0,
         operand_delegate_rules_9_2, 0, operand_template_26),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_BYTE_ALIGNED_BLOCK, EXPR_PUSH_ARGUMENT, 0, 2,
         indirection_aggregate_or_member_pointer_operand_rules, 0, operand_template_27),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_LARGE_BYTE_ALIGNED_BLOCK, EXPR_PUSH_ARGUMENT, 0, 2,
         indirection_aggregate_or_member_pointer_operand_rules, 0, operand_template_28),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_WORD, EXPR_PUSH_ARGUMENT, 0, 0,
         operand_delegate_rules_8_2, 0, operand_template_29),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_LONG, EXPR_PUSH_ARGUMENT, 0, 0,
         operand_delegate_rules_8_2, 0, move_lla7_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_THREE_WORDS, EXPR_PUSH_ARGUMENT, 0, 0,
         operand_delegate_rules_9_2, 0, operand_template_30),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_TWO_LONGS, EXPR_PUSH_ARGUMENT, 0, 0,
         operand_delegate_rules_9_2, 0, operand_template_31),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_FIVE_WORDS, EXPR_PUSH_ARGUMENT, 0, 0,
         operand_delegate_rules_10_2, 0, operand_template_32),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_THREE_LONGS, EXPR_PUSH_ARGUMENT, 0, 0,
         operand_delegate_rules_10_2, 0, operand_template_33),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_WORD_ALIGNED_BLOCK, EXPR_PUSH_ARGUMENT, 0, 2,
         indirection_aggregate_or_member_pointer_operand_rules, 0, operand_template_34),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_LARGE_WORD_ALIGNED_BLOCK, EXPR_PUSH_ARGUMENT, 0, 2,
         indirection_aggregate_or_member_pointer_operand_rules, 0, operand_template_35),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_LONG_ALIGNED_BLOCK, EXPR_PUSH_ARGUMENT, 0, 2,
         indirection_aggregate_or_member_pointer_operand_rules, 0, operand_template_36),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_LARGE_LONG_ALIGNED_BLOCK, EXPR_PUSH_ARGUMENT, 0, 2,
         indirection_aggregate_or_member_pointer_operand_rules, 0, operand_template_37),
};
static SdsInstructionRule *pea_push_rule_list_table[] CCM1Q_DATA_AT(pea_push_rule_list_table) = {
    &rule_push_forms_choice_3,
    0
};
static SdsInstructionRule *push_rules_table[] CCM1Q_DATA_AT(push_rules_table) = {
    &rule_operand_push_argument_form,
    &rule_push_forms_choice_1,
    &rule_push_forms_choice_2,
    &rule_push_forms_choice_3,
    &rule_push_forms_choice_4,
    &rule_operand_push_argument_form_2,
    &rule_push_argument_scalar_or_aggregate_forms_choice_1,
    &rule_push_argument_scalar_or_aggregate_forms_choice_2,
    &rule_operand_push_argument_form_3,
    &rule_push_argument_scalar_or_aggregate_forms_2,
    &rule_operand_push_argument_form_4,
    &rule_operand_push_argument_form_5,
    &rule_operand_push_argument_form_6,
    &rule_operand_push_argument_form_7,
    &rule_operand_push_argument_form_8,
    &rule_operand_push_argument_form_9,
    &rule_operand_push_argument_form_10,
    &rule_operand_push_argument_form_11,
    &rule_operand_push_argument_form_12,
    &rule_operand_push_argument_form_13,
    &rule_operand_push_argument_form_14,
    &rule_operand_push_argument_form_15,
    &rule_operand_push_argument_form_16,
    &rule_operand_push_argument_form_17,
    &rule_operand_push_argument_form_18,
    &rule_operand_push_argument_form_19,
    &rule_operand_push_argument_form_20,
    0
};
static uint32_t push_rules_28 CCM1Q_DATA_AT(push_rules_28) = 0;
static uint8_t alignment_264[4] CCM1Q_DATA_AT(alignment_264) = {0};
static SdsInstructionRule fpu_push_rules_supplementary_forms[] CCM1Q_DATA_AT(fpu_push_rules_supplementary_forms) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         delegate_operand_supplementary_table_9_2, 0, operand_template_40),
};
static SdsInstructionRule fpu_push_rules_supplementary_forms_2[] CCM1Q_DATA_AT(fpu_push_rules_supplementary_forms_2) = {
    RULE(M68K_CLASSES_SCALAR_OR_AGGREGATE, RULE_SIZE_SET_UNSPECIFIED, EXPR_PUSH_ARGUMENT, 0, 0,
         delegate_operand_supplementary_table_10_2, 0, operand_template_41),
};
static SdsInstructionRule integer_byte_condition_value_form[] CCM1Q_DATA_AT(integer_byte_condition_value_form) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         delegate_byte_integers_operand_rules, 0, operand_template_4),
};
static SdsInstructionRule integer_word_condition_value_form[] CCM1Q_DATA_AT(integer_word_condition_value_form) = {
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         delegate_words_and_pointers_operand_rules_2, 0, operand_template_5),
};
static SdsInstructionRule integer_long_condition_value_form[] CCM1Q_DATA_AT(integer_long_condition_value_form) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         delegate_longs_and_pointers_operand_rules_3, 0, operand_template_8),
};
static SdsInstructionRule *integer_condition_values[M68K_CONDITION_VALUE_WIDTH_COUNT + 1] CCM1Q_DATA_AT(integer_condition_values) = {
    &rule_integer_byte_condition_value_form,
    &rule_integer_word_condition_value_form,
    &rule_integer_long_condition_value_form,
    0
};
static SdsInstructionRule extended_integer_condition_value_form[] CCM1Q_DATA_AT(extended_integer_condition_value_form) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         delegate_longs_and_pointers_operand_rules_3, 0, operand_template_9),
};
static SdsInstructionRule floating_byte_condition_value_form[] CCM1Q_DATA_AT(floating_byte_condition_value_form) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         delegate_byte_integers_operand_rules, 0, operand_template_10),
};
static SdsInstructionRule floating_word_condition_value_form[] CCM1Q_DATA_AT(floating_word_condition_value_form) = {
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         delegate_words_and_pointers_operand_rules_2, 0, operand_template_11),
};
static SdsInstructionRule floating_long_condition_value_form[] CCM1Q_DATA_AT(floating_long_condition_value_form) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         delegate_longs_and_pointers_operand_rules_3, 0, operand_template_12),
};
static SdsInstructionRule fbcc_byte_condition_value_form[] CCM1Q_DATA_AT(fbcc_byte_condition_value_form) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         delegate_byte_integers_operand_rules, 0, operand_template_13),
};
static SdsInstructionRule fbcc_word_condition_value_form[] CCM1Q_DATA_AT(fbcc_word_condition_value_form) = {
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         delegate_words_and_pointers_operand_rules_2, 0, operand_template_13),
};
static SdsInstructionRule fbcc_long_condition_value_form[] CCM1Q_DATA_AT(fbcc_long_condition_value_form) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         delegate_longs_and_pointers_operand_rules_3, 0, operand_template_13),
};
static SdsInstructionRule *floating_condition_values[M68K_CONDITION_VALUE_WIDTH_COUNT + 1] CCM1Q_DATA_AT(floating_condition_values) = {
    &rule_floating_byte_condition_value_form,
    &rule_floating_word_condition_value_form,
    &rule_floating_long_condition_value_form,
    0
};
static SdsInstructionRule extended_floating_condition_value_form[] CCM1Q_DATA_AT(extended_floating_condition_value_form) = {
    { M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, SDS_RULE_DELEGATE, 0, 0,
         delegate_longs_and_pointers_operand_rules_3, 0, operand_template_14, '$' | ('l' << 8) },
};
static char left_operand_suffix_template[8] CCM1Q_DATA_AT(left_operand_suffix_template) = "$l";
static char text_clr_b_l[10] CCM1Q_DATA_AT(text_clr_b_l) = "\tCLR.B\t$l";
static uint8_t storage_448[6] CCM1Q_DATA_AT(storage_448) = {0};
static char text_clr_w_l[10] CCM1Q_DATA_AT(text_clr_w_l) = "\tCLR.W\t$l";
static uint8_t storage_450[6] CCM1Q_DATA_AT(storage_450) = {0};
static char text_clr_l_l[10] CCM1Q_DATA_AT(text_clr_l_l) = "\tCLR.L\t$l";
static uint8_t storage_452[6] CCM1Q_DATA_AT(storage_452) = {0};
static char text_move_b_r_l[14] CCM1Q_DATA_AT(text_move_b_r_l) = "\tMOVE.B\t$r,$l";
static uint8_t storage_454[2] CCM1Q_DATA_AT(storage_454) = {0};
static char text_move_w_r_l[14] CCM1Q_DATA_AT(text_move_w_r_l) = "\tMOVE.W\t$r,$l";
static uint8_t storage_456[2] CCM1Q_DATA_AT(storage_456) = {0};
static char text_sub_l_l_l[13] CCM1Q_DATA_AT(text_sub_l_l_l) = "\tSUB.L\t$l,$l";
static uint8_t storage_458[3] CCM1Q_DATA_AT(storage_458) = {0};
static char text_move_l_r_l[14] CCM1Q_DATA_AT(text_move_l_r_l) = "\tMOVE.L\t$r,$l";
static uint8_t storage_460[2] CCM1Q_DATA_AT(storage_460) = {0};
static char text_move_w_r_l_2[15] CCM1Q_DATA_AT(text_move_w_r_l_2) = "\tMOVE.W\t#$r,$l";
static uint8_t storage_462[1] CCM1Q_DATA_AT(storage_462) = {0};
static char text_moveq_l_r_l[16] CCM1Q_DATA_AT(text_moveq_l_r_l) = "\tMOVEQ.L\t#$r,$l";
static char text_i_moveq_l_r_1_z_move_l_1[34] CCM1Q_DATA_AT(text_i_moveq_l_r_1_z_move_l_1) = "$I\tMOVEQ.L\t#$r,$1\n$Z\tMOVE.L\t$1,$l";
static uint8_t storage_464[6] CCM1Q_DATA_AT(storage_464) = {0};
static char text_move_l_r_l_2[15] CCM1Q_DATA_AT(text_move_l_r_l_2) = "\tMOVE.L\t#$r,$l";
static uint8_t storage_466[1] CCM1Q_DATA_AT(storage_466) = {0};
static char text_move_l_r_1_l_move_l_r_2_l[37] CCM1Q_DATA_AT(text_move_l_r_1_l_move_l_r_2_l) = "\tMOVE.L\t#$r:1,$l\n\tMOVE.L\t#$r:2,$l:x4";
static uint8_t storage_468[3] CCM1Q_DATA_AT(storage_468) = {0};
static char text_move_l_r_l_move_l_r_x4_l_x4[34] CCM1Q_DATA_AT(text_move_l_r_l_move_l_r_x4_l_x4) = "\tMOVE.L\t$r,$l\n\tMOVE.L\t$r:x4,$l:x4";
static uint8_t storage_470[6] CCM1Q_DATA_AT(storage_470) = {0};
static char text_fmove_s_r_l[15] CCM1Q_DATA_AT(text_fmove_s_r_l) = "\tFMOVE.S\t$r,$l";
static uint8_t storage_472[1] CCM1Q_DATA_AT(storage_472) = {0};
static char text_fmove_s_r_l_2[16] CCM1Q_DATA_AT(text_fmove_s_r_l_2) = "\tFMOVE.S\t#$r,$l";
static char text_fmovecr_x_0x0f_l[20] CCM1Q_DATA_AT(text_fmovecr_x_0x0f_l) = "\tFMOVECR.X #0x0f,$l";
static uint8_t storage_474[4] CCM1Q_DATA_AT(storage_474) = {0};
static char text_fmovecr_x_0x32_l[20] CCM1Q_DATA_AT(text_fmovecr_x_0x32_l) = "\tFMOVECR.X #0x32,$l";
static uint8_t storage_476[4] CCM1Q_DATA_AT(storage_476) = {0};
static char text_fmove_d_r_l[15] CCM1Q_DATA_AT(text_fmove_d_r_l) = "\tFMOVE.D\t$r,$l";
static uint8_t storage_478[1] CCM1Q_DATA_AT(storage_478) = {0};
static char text_fmove_x_r_l[15] CCM1Q_DATA_AT(text_fmove_x_r_l) = "\tFMOVE.X\t$r,$l";
static uint8_t storage_480[1] CCM1Q_DATA_AT(storage_480) = {0};
static char text_lea_r_l[11] CCM1Q_DATA_AT(text_lea_r_l) = "\tLEA\t$r,$l";
static uint8_t storage_482[5] CCM1Q_DATA_AT(storage_482) = {0};
static char text_lea_r_1_move_w_1_l[25] CCM1Q_DATA_AT(text_lea_r_1_move_w_1_l) = "\tLEA\t$r,$1\n\tMOVE.W\t$1,$l";
static uint8_t storage_484[7] CCM1Q_DATA_AT(storage_484) = {0};
static char text_lea_r_1_move_l_1_l[25] CCM1Q_DATA_AT(text_lea_r_1_move_l_1_l) = "\tLEA\t$r,$1\n\tMOVE.L\t$1,$l";
static uint8_t storage_486[7] CCM1Q_DATA_AT(storage_486) = {0};
static char text_move_l_r_g_l_g_lea_g_pc_l[40] CCM1Q_DATA_AT(text_move_l_r_g_l_g_lea_g_pc_l) = "\tMOVE.L\t#$r-$g,$l\n$g\tLEA\t$g(PC,$l.L),$l";
static char text_move_l_r_g_1_g_lea_g_pc_1[54] CCM1Q_DATA_AT(text_move_l_r_g_1_g_lea_g_pc_1) = "\tMOVE.L\t#$r-$g,$1\n$g\tLEA\t$g(PC,$1.L),$1\n\tMOVE.W\t$1,$l";
static uint8_t storage_488[2] CCM1Q_DATA_AT(storage_488) = {0};
static char text_move_l_r_g_1_g_lea_g_pc_1_2[54] CCM1Q_DATA_AT(text_move_l_r_g_1_g_lea_g_pc_1_2) = "\tMOVE.L\t#$r-$g,$1\n$g\tLEA\t$g(PC,$1.L),$1\n\tMOVE.L\t$1,$l";
static uint8_t record_bytes_96[122] CCM1Q_DATA_AT(record_bytes_96) = {
    0x00, 0x00, 0x09, 0x41, 0x4e, 0x44, 0x2e, 0x42, 0x09, 0x23, 0x7e, 0x28,
    0x28, 0x28, 0x31, 0x3c, 0x3c, 0x24, 0x4c, 0x29, 0x2d, 0x31, 0x29, 0x3c,
    0x3c, 0x28, 0x38, 0x2d, 0x24, 0x4f, 0x2d, 0x24, 0x4c, 0x29, 0x29, 0x2c,
    0x24, 0x6c, 0x00, 0x00, 0x00, 0x00, 0x09, 0x41, 0x4e, 0x44, 0x2e, 0x57,
    0x09, 0x23, 0x7e, 0x28, 0x28, 0x28, 0x31, 0x3c, 0x3c, 0x24, 0x4c, 0x29,
    0x2d, 0x31, 0x29, 0x3c, 0x3c, 0x28, 0x30, 0x78, 0x31, 0x30, 0x2d, 0x24,
    0x4f, 0x2d, 0x24, 0x4c, 0x29, 0x29, 0x2c, 0x24, 0x6c, 0x00, 0x09, 0x41,
    0x4e, 0x44, 0x2e, 0x4c, 0x09, 0x23, 0x7e, 0x28, 0x28, 0x28, 0x31, 0x3c,
    0x3c, 0x24, 0x4c, 0x29, 0x2d, 0x31, 0x29, 0x3c, 0x3c, 0x28, 0x30, 0x78,
    0x32, 0x30, 0x2d, 0x24, 0x4f, 0x2d, 0x24, 0x4c, 0x29, 0x29, 0x2c, 0x24,
    0x6c, 0x00,
};
static char text_move_l_l_2_a7_move_l_d0_a7[130] CCM1Q_DATA_AT(text_move_l_l_2_a7_move_l_d0_a7) = "\tMOVE.L\t$l:2,-(A7)\n\tMOVE.L\tD0,-(A7)\n\tMOVE.L\t#$l:1,D0\n\tLEA\t0($l:2,D0.L),$l:2\n\tMOVE.L\t(A7)+,D0\n\tMOVE.B\t$r,($l:2)\n\tMOVE.L\t(A7)+,$l:2";
static uint8_t storage_490[6] CCM1Q_DATA_AT(storage_490) = {0};
static char text_move_l_l_2_a7_move_l_d0_a7_2[130] CCM1Q_DATA_AT(text_move_l_l_2_a7_move_l_d0_a7_2) = "\tMOVE.L\t$l:2,-(A7)\n\tMOVE.L\tD0,-(A7)\n\tMOVE.L\t#$l:1,D0\n\tLEA\t0($l:2,D0.L),$l:2\n\tMOVE.L\t(A7)+,D0\n\tMOVE.W\t$r,($l:2)\n\tMOVE.L\t(A7)+,$l:2";
static uint8_t storage_492[6] CCM1Q_DATA_AT(storage_492) = {0};
static char text_move_l_l_2_a7_move_l_d0_a7_4[130] CCM1Q_DATA_AT(text_move_l_l_2_a7_move_l_d0_a7_4) = "\tMOVE.L\t$l:2,-(A7)\n\tMOVE.L\tD0,-(A7)\n\tMOVE.L\t#$l:1,D0\n\tLEA\t0($l:2,D0.L),$l:2\n\tMOVE.L\t(A7)+,D0\n\tMOVE.L\t$r,($l:2)\n\tMOVE.L\t(A7)+,$l:2";
static uint8_t storage_494[6] CCM1Q_DATA_AT(storage_494) = {0};
static char text_move_l_d0_a7_move_l_l_1_d0_f[76] CCM1Q_DATA_AT(text_move_l_d0_a7_move_l_l_1_d0_f) = "\tMOVE.L\tD0,-(A7)\n\tMOVE.L\t#$l:1,D0\n\tFMOVE.S\t$r,0($l:2,D0.L)\n\tMOVE.L\t(A7)+,D0";
static uint8_t storage_496[4] CCM1Q_DATA_AT(storage_496) = {0};
static char text_move_l_d0_a7_move_l_l_1_d0_f_2[76] CCM1Q_DATA_AT(text_move_l_d0_a7_move_l_l_1_d0_f_2) = "\tMOVE.L\tD0,-(A7)\n\tMOVE.L\t#$l:1,D0\n\tFMOVE.D\t$r,0($l:2,D0.L)\n\tMOVE.L\t(A7)+,D0";
static uint8_t storage_498[4] CCM1Q_DATA_AT(storage_498) = {0};
static char text_move_b_r_z_1_l_1_move_b[68] CCM1Q_DATA_AT(text_move_b_r_z_1_l_1_move_b) = "\tMOVE.B\t($r:z:1)+,($l:1)+\n\tMOVE.B\t($r:1),($l:1)$C\n\tSUBQ.L\t#1,$l:1$Z";
static uint8_t storage_500[4] CCM1Q_DATA_AT(storage_500) = {0};
static char text_move_b_r_z_1_l_1_move_b_2[92] CCM1Q_DATA_AT(text_move_b_r_z_1_l_1_move_b_2) = "\tMOVE.B\t($r:z:1)+,($l:1)+\n\tMOVE.B\t($r:1)+,($l:1)+\n\tMOVE.B\t($r:1),($l:1)$C\n\tSUBQ.L\t#2,$l:1$Z";
static uint8_t storage_502[4] CCM1Q_DATA_AT(storage_502) = {0};
static char text_move_b_r_z_1_l_1_move_b_4[116] CCM1Q_DATA_AT(text_move_b_r_z_1_l_1_move_b_4) = "\tMOVE.B\t($r:z:1)+,($l:1)+\n\tMOVE.B\t($r:1)+,($l:1)+\n\tMOVE.B\t($r:1)+,($l:1)+\n\tMOVE.B\t($r:1),($l:1)$C\n\tSUBQ.L\t#3,$l:1$Z";
static uint8_t storage_504[4] CCM1Q_DATA_AT(storage_504) = {0};
static char text_move_l_l_1_1_g_move_b_r_z[77] CCM1Q_DATA_AT(text_move_l_l_1_1_g_move_b_r_z) = "\tMOVE.L\t#$L-1,$1\n$g\n\tMOVE.B\t($r:z:1)+,($l:1)+\n\tDBF\t$1,$g$C\n\tSUB.L\t#$L,$l:1$Z";
static uint8_t storage_506[3] CCM1Q_DATA_AT(storage_506) = {0};
static char text_move_l_l_1_g_move_b_r_z_1[86] CCM1Q_DATA_AT(text_move_l_l_1_g_move_b_r_z_1) = "\tMOVE.L\t#$L,$1\n$g\n\tMOVE.B\t($r:z:1)+,($l:1)+\n\tSUBQ.L\t#1,$1\n\tBNE\t$g$C\n\tSUB.L\t#$L,$l:1$Z";
static uint8_t storage_508[2] CCM1Q_DATA_AT(storage_508) = {0};
static char text_move_l_r_z_1_l_1_move_w[68] CCM1Q_DATA_AT(text_move_l_r_z_1_l_1_move_w) = "\tMOVE.L\t($r:z:1)+,($l:1)+\n\tMOVE.W\t($r:1),($l:1)$C\n\tSUBQ.L\t#4,$l:1$Z";
static uint8_t storage_510[4] CCM1Q_DATA_AT(storage_510) = {0};
static char text_move_l_r_z_1_l_1_move_l[68] CCM1Q_DATA_AT(text_move_l_r_z_1_l_1_move_l) = "\tMOVE.L\t($r:z:1)+,($l:1)+\n\tMOVE.L\t($r:1),($l:1)$C\n\tSUBQ.L\t#4,$l:1$Z";
static uint8_t storage_512[4] CCM1Q_DATA_AT(storage_512) = {0};
static char text_move_l_r_z_1_l_1_move_l_2[92] CCM1Q_DATA_AT(text_move_l_r_z_1_l_1_move_l_2) = "\tMOVE.L\t($r:z:1)+,($l:1)+\n\tMOVE.L\t($r:1)+,($l:1)+\n\tMOVE.W\t($r:1),($l:1)$C\n\tSUBQ.L\t#8,$l:1$Z";
static uint8_t storage_514[4] CCM1Q_DATA_AT(storage_514) = {0};
static char text_move_l_r_z_1_l_1_move_l_4[92] CCM1Q_DATA_AT(text_move_l_r_z_1_l_1_move_l_4) = "\tMOVE.L\t($r:z:1)+,($l:1)+\n\tMOVE.L\t($r:1)+,($l:1)+\n\tMOVE.L\t($r:1),($l:1)$C\n\tSUBQ.L\t#8,$l:1$Z";
static uint8_t storage_516[4] CCM1Q_DATA_AT(storage_516) = {0};
static char text_move_l_l_2_4_1_1_g_move[109] CCM1Q_DATA_AT(text_move_l_l_2_4_1_1_g_move) = "\tMOVE.L\t#(($L-2)/4)-1,$1\n$g\n\tMOVE.L\t($r:z:1)+,($l:1)+\n\tDBF\t$1,$g\n\tMOVE.W\t($r:1),($l:1)$C\n\tSUB.L\t#$L-2,$l:1$Z";
static uint8_t storage_518[3] CCM1Q_DATA_AT(storage_518) = {0};
static char text_move_l_l_2_4_1_g_move_l[116] CCM1Q_DATA_AT(text_move_l_l_2_4_1_g_move_l) = "\tMOVE.L\t#($L-2)/4,$1\n$g\n\tMOVE.L\t($r:z:1)+,($l:1)+\n\tSUBQ.L\t#1,$1\n\tBNE\t$g\n\tMOVE.W\t($r:1),($l:1)$C\n\tSUB.L\t#$L-2,$l:1$Z";
static uint8_t storage_520[4] CCM1Q_DATA_AT(storage_520) = {0};
static char text_move_l_l_4_1_1_g_move_l[81] CCM1Q_DATA_AT(text_move_l_l_4_1_1_g_move_l) = "\tMOVE.L\t#($L/4)-1,$1\n$g\n\tMOVE.L\t($r:z:1)+,($l:1)+\n\tDBF\t$1,$g$C\n\tSUB.L\t#$L,$l:1$Z";
static uint8_t storage_522[7] CCM1Q_DATA_AT(storage_522) = {0};
static char text_move_l_l_4_1_g_move_l_r_z[88] CCM1Q_DATA_AT(text_move_l_l_4_1_g_move_l_r_z) = "\tMOVE.L\t#$L/4,$1\n$g\n\tMOVE.L\t($r:z:1)+,($l:1)+\n\tSUBQ.L\t#1,$1\n\tBNE\t$g$C\n\tSUB.L\t#$L,$l:1$Z";
static char text_x_n_adds_y_j3[17] CCM1Q_DATA_AT(text_x_n_adds_y_j3) = "\t$x$N__adds$y$J3";
static uint8_t storage_524[7] CCM1Q_DATA_AT(storage_524) = {0};
static char text_x_n_addd_y_j3[17] CCM1Q_DATA_AT(text_x_n_addd_y_j3) = "\t$x$N__addd$y$J3";
static uint8_t storage_526[7] CCM1Q_DATA_AT(storage_526) = {0};
static char text_x_n_subs_y_j3[17] CCM1Q_DATA_AT(text_x_n_subs_y_j3) = "\t$x$N__subs$y$J3";
static uint8_t storage_528[7] CCM1Q_DATA_AT(storage_528) = {0};
static char text_x_n_subd_y_j3[17] CCM1Q_DATA_AT(text_x_n_subd_y_j3) = "\t$x$N__subd$y$J3";
static uint8_t storage_530[7] CCM1Q_DATA_AT(storage_530) = {0};
static char text_x_n_muls_y_j3[17] CCM1Q_DATA_AT(text_x_n_muls_y_j3) = "\t$x$N__muls$y$J3";
static uint8_t storage_532[7] CCM1Q_DATA_AT(storage_532) = {0};
static char text_x_n_muld_y_j3[17] CCM1Q_DATA_AT(text_x_n_muld_y_j3) = "\t$x$N__muld$y$J3";
static uint8_t storage_534[7] CCM1Q_DATA_AT(storage_534) = {0};
static char text_x_n_divs_y_j3[17] CCM1Q_DATA_AT(text_x_n_divs_y_j3) = "\t$x$N__divs$y$J3";
static uint8_t storage_536[7] CCM1Q_DATA_AT(storage_536) = {0};
static char text_x_n_divd_y_j3[17] CCM1Q_DATA_AT(text_x_n_divd_y_j3) = "\t$x$N__divd$y$J3";
static uint8_t storage_538[7] CCM1Q_DATA_AT(storage_538) = {0};
static char text_x_n_negs_y_j2[17] CCM1Q_DATA_AT(text_x_n_negs_y_j2) = "\t$x$N__negs$y$J2";
static uint8_t storage_540[7] CCM1Q_DATA_AT(storage_540) = {0};
static char text_x_n_negd_y_j2[17] CCM1Q_DATA_AT(text_x_n_negd_y_j2) = "\t$x$N__negd$y$J2";
static uint8_t storage_542[7] CCM1Q_DATA_AT(storage_542) = {0};
static char text_x_n_stod_y_j2[17] CCM1Q_DATA_AT(text_x_n_stod_y_j2) = "\t$x$N__stod$y$J2";
static uint8_t storage_544[7] CCM1Q_DATA_AT(storage_544) = {0};
static char text_x_n_dtos_y_j2[17] CCM1Q_DATA_AT(text_x_n_dtos_y_j2) = "\t$x$N__dtos$y$J2";
static uint8_t storage_546[7] CCM1Q_DATA_AT(storage_546) = {0};
static char text_x_n_stosl_y_j1[18] CCM1Q_DATA_AT(text_x_n_stosl_y_j1) = "\t$x$N__stosl$y$J1";
static uint8_t storage_548[6] CCM1Q_DATA_AT(storage_548) = {0};
static char text_x_n_stoul_y_j1[18] CCM1Q_DATA_AT(text_x_n_stoul_y_j1) = "\t$x$N__stoul$y$J1";
static uint8_t storage_550[6] CCM1Q_DATA_AT(storage_550) = {0};
static char text_x_n_dtosl_y_j1[18] CCM1Q_DATA_AT(text_x_n_dtosl_y_j1) = "\t$x$N__dtosl$y$J1";
static uint8_t storage_552[6] CCM1Q_DATA_AT(storage_552) = {0};
static char text_x_n_dtoul_y_j1[18] CCM1Q_DATA_AT(text_x_n_dtoul_y_j1) = "\t$x$N__dtoul$y$J1";
static uint8_t storage_554[6] CCM1Q_DATA_AT(storage_554) = {0};
static char text_ext_w_d0_ext_l_d0_x_z_n_sltos[40] CCM1Q_DATA_AT(text_ext_w_d0_ext_l_d0_x_z_n_sltos) = "\tEXT.W\tD0\n\tEXT.L\tD0\n\t$x:z$N__sltos$y$J1";
static char text_extb_l_d0_x_z_n_sltos_y_j1[31] CCM1Q_DATA_AT(text_extb_l_d0_x_z_n_sltos_y_j1) = "\tEXTB.L\tD0\n\t$x:z$N__sltos$y$J1";
static uint8_t storage_556[1] CCM1Q_DATA_AT(storage_556) = {0};
static char text_and_l_0xff_d0_x_z_n_ultos_y_j[36] CCM1Q_DATA_AT(text_and_l_0xff_d0_x_z_n_ultos_y_j) = "\tAND.L\t#0xff,D0\n\t$x:z$N__ultos$y$J1";
static uint8_t storage_558[4] CCM1Q_DATA_AT(storage_558) = {0};
static char text_ext_l_d0_x_z_n_sltos_y_j1[30] CCM1Q_DATA_AT(text_ext_l_d0_x_z_n_sltos_y_j1) = "\tEXT.L\tD0\n\t$x:z$N__sltos$y$J1";
static uint8_t storage_560[2] CCM1Q_DATA_AT(storage_560) = {0};
static char text_and_l_0xffff_d0_x_z_n_ultos_y[38] CCM1Q_DATA_AT(text_and_l_0xffff_d0_x_z_n_ultos_y) = "\tAND.L\t#0xffff,D0\n\t$x:z$N__ultos$y$J1";
static uint8_t storage_562[2] CCM1Q_DATA_AT(storage_562) = {0};
static char text_x_z_n_sltos_y_j1[20] CCM1Q_DATA_AT(text_x_z_n_sltos_y_j1) = "\t$x:z$N__sltos$y$J1";
static uint8_t storage_564[4] CCM1Q_DATA_AT(storage_564) = {0};
static char text_x_z_n_ultos_y_j1[20] CCM1Q_DATA_AT(text_x_z_n_ultos_y_j1) = "\t$x:z$N__ultos$y$J1";
static uint8_t storage_566[4] CCM1Q_DATA_AT(storage_566) = {0};
static char text_ext_w_d0_ext_l_d0_x_z_n_sltod[40] CCM1Q_DATA_AT(text_ext_w_d0_ext_l_d0_x_z_n_sltod) = "\tEXT.W\tD0\n\tEXT.L\tD0\n\t$x:z$N__sltod$y$J1";
static char text_extb_l_d0_x_z_n_sltod_y_j1[31] CCM1Q_DATA_AT(text_extb_l_d0_x_z_n_sltod_y_j1) = "\tEXTB.L\tD0\n\t$x:z$N__sltod$y$J1";
static uint8_t storage_568[1] CCM1Q_DATA_AT(storage_568) = {0};
static char text_and_l_0xff_d0_x_z_n_ultod_y_j[36] CCM1Q_DATA_AT(text_and_l_0xff_d0_x_z_n_ultod_y_j) = "\tAND.L\t#0xff,D0\n\t$x:z$N__ultod$y$J1";
static uint8_t storage_570[4] CCM1Q_DATA_AT(storage_570) = {0};
static char text_ext_l_d0_x_z_n_sltod_y_j1[30] CCM1Q_DATA_AT(text_ext_l_d0_x_z_n_sltod_y_j1) = "\tEXT.L\tD0\n\t$x:z$N__sltod$y$J1";
static uint8_t storage_572[2] CCM1Q_DATA_AT(storage_572) = {0};
static char text_and_l_0xffff_d0_x_z_n_ultod_y[38] CCM1Q_DATA_AT(text_and_l_0xffff_d0_x_z_n_ultod_y) = "\tAND.L\t#0xffff,D0\n\t$x:z$N__ultod$y$J1";
static uint8_t storage_574[2] CCM1Q_DATA_AT(storage_574) = {0};
static char text_x_z_n_sltod_y_j1[20] CCM1Q_DATA_AT(text_x_z_n_sltod_y_j1) = "\t$x:z$N__sltod$y$J1";
static uint8_t storage_576[4] CCM1Q_DATA_AT(storage_576) = {0};
static char text_x_z_n_ultod_y_j1[20] CCM1Q_DATA_AT(text_x_z_n_ultod_y_j1) = "\t$x:z$N__ultod$y$J1";
static uint8_t storage_578[4] CCM1Q_DATA_AT(storage_578) = {0};
static char text_clr_w_l_move_b_r_l[24] CCM1Q_DATA_AT(text_clr_w_l_move_b_r_l) = "\tCLR.W\t$l\n\tMOVE.B\t$r,$l";
static char text_moveq_l_0_l_move_b_r_l[29] CCM1Q_DATA_AT(text_moveq_l_0_l_move_b_r_l) = "\tMOVEQ.L\t#0,$l\n\tMOVE.B\t$r,$l";
static uint8_t storage_580[3] CCM1Q_DATA_AT(storage_580) = {0};
static char text_moveq_l_0_l_move_w_r_l[29] CCM1Q_DATA_AT(text_moveq_l_0_l_move_w_r_l) = "\tMOVEQ.L\t#0,$l\n\tMOVE.W\t$r,$l";
static uint8_t storage_582[3] CCM1Q_DATA_AT(storage_582) = {0};
static char text_fmove_s_r_l_4[15] CCM1Q_DATA_AT(text_fmove_s_r_l_4) = "\tFMOVE.S\t$r,$l";
static uint8_t storage_584[1] CCM1Q_DATA_AT(storage_584) = {0};
static char text_fmove_d_r_l_2[15] CCM1Q_DATA_AT(text_fmove_d_r_l_2) = "\tFMOVE.D\t$r,$l";
static uint8_t storage_586[1] CCM1Q_DATA_AT(storage_586) = {0};
static char text_fintrz_x_r_1_fmove_b_1_l[31] CCM1Q_DATA_AT(text_fintrz_x_r_1_fmove_b_1_l) = "\tFINTRZ.X $r,$1\n\tFMOVE.B\t$1,$l";
static uint8_t storage_588[1] CCM1Q_DATA_AT(storage_588) = {0};
static char text_fintrz_x_r_1_fmove_w_1_l[31] CCM1Q_DATA_AT(text_fintrz_x_r_1_fmove_w_1_l) = "\tFINTRZ.X $r,$1\n\tFMOVE.W\t$1,$l";
static uint8_t storage_590[1] CCM1Q_DATA_AT(storage_590) = {0};
static char text_fintrz_x_r_1_fmove_l_1_l[31] CCM1Q_DATA_AT(text_fintrz_x_r_1_fmove_l_1_l) = "\tFINTRZ.X $r,$1\n\tFMOVE.L\t$1,$l";
static uint8_t storage_592[1] CCM1Q_DATA_AT(storage_592) = {0};
static char text_fintrz_x_r_1_fsub_s_4f_1_fm[62] CCM1Q_DATA_AT(text_fintrz_x_r_1_fsub_s_4f_1_fm) = "\tFINTRZ.X $r,$1\n\tFSUB.S #:4f,$1\n\tFMOVE.L $1,$l\n\tBCHG.L #31,$l";
static uint8_t storage_594[2] CCM1Q_DATA_AT(storage_594) = {0};
static char text_x_fintrz_y[14] CCM1Q_DATA_AT(text_x_fintrz_y) = "\t$x__fintrz$y";
static uint8_t storage_596[2] CCM1Q_DATA_AT(storage_596) = {0};
static char text_x_fuintrz_y[15] CCM1Q_DATA_AT(text_x_fuintrz_y) = "\t$x__fuintrz$y";
static uint8_t storage_598[1] CCM1Q_DATA_AT(storage_598) = {0};
static char text_fmove_b_r_l[15] CCM1Q_DATA_AT(text_fmove_b_r_l) = "\tFMOVE.B\t$r,$l";
static uint8_t storage_600[1] CCM1Q_DATA_AT(storage_600) = {0};
static char text_fmove_w_r_l[15] CCM1Q_DATA_AT(text_fmove_w_r_l) = "\tFMOVE.W\t$r,$l";
static uint8_t storage_602[1] CCM1Q_DATA_AT(storage_602) = {0};
static char text_fmove_l_r_l[15] CCM1Q_DATA_AT(text_fmove_l_r_l) = "\tFMOVE.L\t$r,$l";
static uint8_t storage_604[1] CCM1Q_DATA_AT(storage_604) = {0};
static char text_moveq_l_0_1_move_b_r_1_fmove[44] CCM1Q_DATA_AT(text_moveq_l_0_1_move_b_r_1_fmove) = "\tMOVEQ.L\t#0,$1\n\tMOVE.B\t$r,$1\n\tFMOVE.L\t$1,$l";
static uint8_t storage_606[4] CCM1Q_DATA_AT(storage_606) = {0};
static char text_moveq_l_0_1_move_w_r_1_fmove[44] CCM1Q_DATA_AT(text_moveq_l_0_1_move_w_r_1_fmove) = "\tMOVEQ.L\t#0,$1\n\tMOVE.W\t$r,$1\n\tFMOVE.L\t$1,$l";
static uint8_t storage_608[4] CCM1Q_DATA_AT(storage_608) = {0};
static char text_move_l_r_1_bchg_l_31_1_fmove[60] CCM1Q_DATA_AT(text_move_l_r_1_bchg_l_31_1_fmove) = "\tMOVE.L $r,$1\n\tBCHG.L #31,$1\n\tFMOVE.L $1,$l\n\tFADD.S #:4f,$l";
static uint8_t storage_610[4] CCM1Q_DATA_AT(storage_610) = {0};
static char text_clr_w_l_move_b_r_1_l_clr_w_1[66] CCM1Q_DATA_AT(text_clr_w_l_move_b_r_1_l_clr_w_1) = "\tCLR.W\t$l\n\tMOVE.B\t$r:1,$l\n\tCLR.W\t$1\n\tMOVE.B\t$r:2,$1\n\tMULU.W\t$1,$l";
static uint8_t storage_612[6] CCM1Q_DATA_AT(storage_612) = {0};
static char text_move_b_r_1_l_ext_w_l_move_b[66] CCM1Q_DATA_AT(text_move_b_r_1_l_ext_w_l_move_b) = "\tMOVE.B\t$r:1,$l\n\tEXT.W\t$l\n\tMOVE.B\t$r:2,$1\n\tEXT.W\t$1\n\tMULU.W\t$1,$l";
static uint8_t storage_614[6] CCM1Q_DATA_AT(storage_614) = {0};
static char text_move_w_r_1_l_mulu_w_r_2_l[32] CCM1Q_DATA_AT(text_move_w_r_1_l_mulu_w_r_2_l) = "\tMOVE.W\t$r:1,$l\n\tMULU.W\t$r:2,$l";
static char text_move_w_r_1_l_muls_w_r_2_l[32] CCM1Q_DATA_AT(text_move_w_r_1_l_muls_w_r_2_l) = "\tMOVE.W\t$r:1,$l\n\tMULS.W\t$r:2,$l";
static char text_bfins_r_l_o_l[22] CCM1Q_DATA_AT(text_bfins_r_l_o_l) = "\tBFINS\t$r,$l$($O:$L$)";
static uint8_t storage_616[2] CCM1Q_DATA_AT(storage_616) = {0};
static char text_bfclr_l_o_l[19] CCM1Q_DATA_AT(text_bfclr_l_o_l) = "\tBFCLR\t$l$($O:$L$)";
static uint8_t storage_618[5] CCM1Q_DATA_AT(storage_618) = {0};
static char text_bfexts_r_l[14] CCM1Q_DATA_AT(text_bfexts_r_l) = "\tBFEXTS\t$r,$l";
static uint8_t storage_620[2] CCM1Q_DATA_AT(storage_620) = {0};
static char text_bfextu_r_l[14] CCM1Q_DATA_AT(text_bfextu_r_l) = "\tBFEXTU\t$r,$l";
static uint8_t assign_supplementary_forms_padding[2] CCM1Q_DATA_AT(assign_supplementary_forms_padding) = {0};
static SdsInstructionRule assign_supplementary_forms[] CCM1Q_DATA_AT(assign_supplementary_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         indirection_or_delegate_byte_integers_operand_rules, constant_integers_and_pointers_operand_rules_21, clr_b_l_template),
};
static SdsInstructionRule direct_move_assignment_forms[] CCM1Q_DATA_AT(direct_move_assignment_forms) = {
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         delegate_byte_integers_operand_rules, constant_integers_and_pointers_operand_rules_8, moveq_lrl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         indirection_or_delegate_byte_integers_operand_rules, operand_byte_integers_operand_rules, move_brl_template),
    RULE(M68K_CLASSES_BYTE_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 255,
         indirection_all_matchable_operand_rules_4, delegate_byte_integers_operand_rules, move_ll2_a7_move_l_0_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_21, clr_wl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         delegate_words_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_8, moveq_lrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         indirection_or_delegate_words_and_pointers_operand_rules_2, operand_words_and_pointers_operand_rules, move_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_21, sub_lll_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         delegate_words_and_pointers_operand_rules, operand_words_and_pointers_operand_rules, move_wrl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 255,
         indirection_all_matchable_operand_rules_4, delegate_words_and_pointers_operand_rules_4, move_ll2_a7_move_l_1_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         delegate_longs_and_pointers_operand_rules_3, constant_integers_and_pointers_operand_rules_8, moveq_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         indirection_or_delegate_longs_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_21, clr_ll_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 9,
         indirection_or_delegate_longs_and_pointers_operand_rules, constant_integers_and_pointers_operand_rules_8, imoveq_lr1_zmove_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         indirection_or_delegate_longs_and_pointers_operand_rules, operand_longs_and_pointers_operand_rules, move_lrl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_2, constant_integers_and_pointers_operand_rules_21, sub_lll_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_2, operand_integers_and_pointers_operand_rules, move_wrl_0_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         delegate_longs_and_pointers_operand_rules_2, operand_longs_and_pointers_operand_rules, move_lrl_template),
};
static SdsInstructionRule assign_supplementary_forms_2[] CCM1Q_DATA_AT(assign_supplementary_forms_2) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 255,
         indirection_all_matchable_operand_rules_4, delegate_longs_and_pointers_operand_rules, move_l_l_2_a7_move_l_d0_a7_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         operand_indirection_or_delegate_rules_2, operand_constant_rules_4, move_l_r_l_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         operand_indirection_or_delegate_rules_2, indirection_or_delegate_single_float_operand_rules, move_lrl_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         operand_delegate_rules_7_2, operand_constant_rules_2_2, move_l_r_1_l_move_l_r_2_l_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         operand_delegate_rules_7_2, operand_delegate_rules_5_2, move_l_r_l_move_l_r_x4_l_x4_template),
};
static SdsInstructionRule effective_address_assignment_forms[] CCM1Q_DATA_AT(effective_address_assignment_forms) = {
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, delegate_word_or_long_integers_and_pointers_operand_rules_4, lea_rl_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 8,
         indirection_or_delegate_words_and_pointers_operand_rules_2, delegate_word_or_long_integers_and_pointers_operand_rules_4, lea_r1_move_w1_l_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 8,
         indirection_or_delegate_longs_and_pointers_operand_rules, delegate_word_or_long_integers_and_pointers_operand_rules_4, lea_r1_move_l1_l_template),
    RULE(M68K_CLASSES_WORD_OR_LONG_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         register_word_or_long_integers_and_pointers_operand_rules, pc_relative_symbol_word_or_long_integers_and_pointers_operand_rules_2, move_lrglglea_gp_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 8,
         indirection_or_delegate_words_and_pointers_operand_rules_2, pc_relative_symbol_word_or_long_integers_and_pointers_operand_rules_2, move_lrg1_glea_gp_template),
};
static SdsInstructionRule assign_supplementary_forms_3[] CCM1Q_DATA_AT(assign_supplementary_forms_3) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 8,
         indirection_or_delegate_longs_and_pointers_operand_rules, pc_relative_symbol_word_or_long_integers_and_pointers_operand_rules_2, move_l_r_g_1_g_lea_g_pc_1_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_BYTE, EXPR_ASSIGN, 0, 0,
         operand_delegate_rules_11_2, operand_delegate_rules_8_2, move_brl_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_BYTE_ALIGNED_WORD, EXPR_ASSIGN, 0, 0,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_b_r_z_1_l_1_move_b_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_THREE_BYTES, EXPR_ASSIGN, 0, 0,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_b_r_z_1_l_1_move_b_template_2),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_BYTE_ALIGNED_LONG, EXPR_ASSIGN, 0, 0,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_b_r_z_1_l_1_move_b_template_3),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_BYTE_ALIGNED_BLOCK, EXPR_ASSIGN, 0, 1,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_l_l_1_1_g_move_b_r_z_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_LARGE_BYTE_ALIGNED_BLOCK, EXPR_ASSIGN, 0, 1,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_l_l_1_g_move_b_r_z_1_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_WORD, EXPR_ASSIGN, 0, 0,
         operand_delegate_rules_11_2, operand_delegate_rules_8_2, move_wrl_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_LONG, EXPR_ASSIGN, 0, 0,
         operand_delegate_rules_11_2, operand_delegate_rules_8_2, move_lrl_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_THREE_WORDS, EXPR_ASSIGN, 0, 0,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_l_r_z_1_l_1_move_w_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_TWO_LONGS, EXPR_ASSIGN, 0, 0,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_l_r_z_1_l_1_move_l_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_FIVE_WORDS, EXPR_ASSIGN, 0, 0,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_l_r_z_1_l_1_move_l_template_2),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_THREE_LONGS, EXPR_ASSIGN, 0, 0,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_l_r_z_1_l_1_move_l_template_3),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_WORD_ALIGNED_BLOCK, EXPR_ASSIGN, 0, 1,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_l_l_2_4_1_1_g_move_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_LARGE_WORD_ALIGNED_BLOCK, EXPR_ASSIGN, 0, 1,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_l_l_2_4_1_g_move_l_template),
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_LONG_ALIGNED_BLOCK, EXPR_ASSIGN, 0, 1,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_l_l_4_1_1_g_move_l_template),
};
static SdsInstructionRule block_move_assignment_forms[] CCM1Q_DATA_AT(block_move_assignment_forms) = {
    RULE(M68K_CLASS_AGGREGATE_OR_MEMBER_POINTER, RULE_SIZE_SET_LARGE_LONG_ALIGNED_BLOCK, EXPR_ASSIGN, 0, 1,
         indirection_aggregate_or_member_pointer_operand_rules, indirection_aggregate_or_member_pointer_operand_rules, move_ll41_gmove_l_template),
};
static SdsInstructionRule *assign_rules_table[] CCM1Q_DATA_AT(assign_rules_table) = {
    &rule_byte_assign_form,
    &rule_direct_move_assignment_forms_choice_1,
    &rule_direct_move_assignment_forms_choice_2,
    &rule_direct_move_assignment_forms_choice_3,
    &rule_direct_move_assignment_forms_choice_4,
    &rule_direct_move_assignment_forms_choice_5,
    &rule_direct_move_assignment_forms_choice_6,
    &rule_direct_move_assignment_forms_choice_7,
    &rule_direct_move_assignment_forms_choice_8,
    &rule_direct_move_assignment_forms_choice_9,
    &rule_direct_move_assignment_forms_choice_10,
    &rule_direct_move_assignment_forms_choice_11,
    &rule_direct_move_assignment_forms_choice_12,
    &rule_direct_move_assignment_forms_choice_13,
    &rule_direct_move_assignment_forms_choice_14,
    &rule_direct_move_assignment_forms_choice_15,
    &rule_direct_move_assignment_forms_choice_16,
    &rule_long_assign_form,
    &rule_single_float_assign_form,
    &rule_single_float_assign_form_2,
    &rule_wide_float_assign_form,
    &rule_wide_float_assign_form_2,
    &rule_effective_address_assignment_forms_choice_1,
    &rule_effective_address_assignment_forms_choice_2,
    &rule_effective_address_assignment_forms_choice_3,
    &rule_effective_address_assignment_forms_choice_4,
    &rule_effective_address_assignment_forms_choice_5,
    &rule_long_assign_form_2,
    &rule_operand_assign_form,
    &rule_operand_assign_form_2,
    &rule_operand_assign_form_3,
    &rule_operand_assign_form_4,
    &rule_operand_assign_form_5,
    &rule_operand_assign_form_6,
    &rule_operand_assign_form_7,
    &rule_operand_assign_form_8,
    &rule_operand_assign_form_9,
    &rule_operand_assign_form_10,
    &rule_operand_assign_form_11,
    &rule_operand_assign_form_12,
    &rule_operand_assign_form_13,
    &rule_operand_assign_form_14,
    &rule_operand_assign_form_15,
    &rule_block_move_assignment_forms,
    &rule_block_move_assignment_forms,
    &rule_block_move_assignment_forms,
    0
};
static uint32_t assign_rules_47 CCM1Q_DATA_AT(assign_rules_47) = 0;
static uint32_t assign_rules_48 CCM1Q_DATA_AT(assign_rules_48) = 0;
static uint32_t assign_rules_49 CCM1Q_DATA_AT(assign_rules_49) = 0;
static uint32_t assign_rules_50 CCM1Q_DATA_AT(assign_rules_50) = 0;
static uint32_t assign_rules_51 CCM1Q_DATA_AT(assign_rules_51) = 0;
static uint32_t assign_rules_52 CCM1Q_DATA_AT(assign_rules_52) = 0;
static uint32_t assign_rules_53 CCM1Q_DATA_AT(assign_rules_53) = 0;
static uint32_t assign_rules_54 CCM1Q_DATA_AT(assign_rules_54) = 0;
static uint32_t assign_rules_55 CCM1Q_DATA_AT(assign_rules_55) = 0;
static uint8_t alignment_266[8] CCM1Q_DATA_AT(alignment_266) = {0};
static SdsInstructionRule bit_field_assignment_rules_supplementary_forms[] CCM1Q_DATA_AT(bit_field_assignment_rules_supplementary_forms) = {
    RULE(M68K_CLASS_SIGNED_BYTE_BIT_FIELD | M68K_CLASS_SIGNED_WORD_BIT_FIELD | M68K_CLASS_SIGNED_LONG_BIT_FIELD | M68K_CLASS_UNSIGNED_BYTE_BIT_FIELD | M68K_CLASS_UNSIGNED_WORD_BIT_FIELD | M68K_CLASS_UNSIGNED_LONG_BIT_FIELD, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 0,
         delegate_operand_supplementary_table_7_2, constant_integers_and_pointers_operand_rules_21, bfclr_l_o_l_template),
};
static SdsInstructionRule bit_field_assignment_rules_supplementary_forms_2[] CCM1Q_DATA_AT(bit_field_assignment_rules_supplementary_forms_2) = {
    RULE(M68K_CLASS_SIGNED_BYTE_BIT_FIELD | M68K_CLASS_SIGNED_WORD_BIT_FIELD | M68K_CLASS_SIGNED_LONG_BIT_FIELD | M68K_CLASS_UNSIGNED_BYTE_BIT_FIELD | M68K_CLASS_UNSIGNED_WORD_BIT_FIELD | M68K_CLASS_UNSIGNED_LONG_BIT_FIELD, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         delegate_operand_supplementary_table_7_2, register_integers_and_pointers_operand_rules, bfins_r_l_o_l_template),
};
static SdsInstructionRule fpu_assign_rules_supplementary_forms[] CCM1Q_DATA_AT(fpu_assign_rules_supplementary_forms) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, 0,
         register_operand_supplementary_table_2, constant_operand_supplementary_table_6_2, fmovecr_x_0x0f_l_template),
};
static SdsInstructionRule fpu_assign_rules_supplementary_forms_2[] CCM1Q_DATA_AT(fpu_assign_rules_supplementary_forms_2) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, 0,
         register_operand_supplementary_table_2, constant_operand_supplementary_table_11_2, fmovecr_x_0x32_l_template),
};
static SdsInstructionRule fpu_assign_rules_supplementary_forms_3[] CCM1Q_DATA_AT(fpu_assign_rules_supplementary_forms_3) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, 0,
         delegate_operand_supplementary_table_9_2, constant_operand_supplementary_table_8_2, fmove_s_r_l_template),
};
static SdsInstructionRule fpu_assign_rules_supplementary_forms_4[] CCM1Q_DATA_AT(fpu_assign_rules_supplementary_forms_4) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, 0,
         indirection_operand_supplementary_table_3_2, delegate_operand_supplementary_table_9_2, fmove_s_r_l_template),
};
static SdsInstructionRule fpu_assign_rules_supplementary_forms_5[] CCM1Q_DATA_AT(fpu_assign_rules_supplementary_forms_5) = {
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, 0,
         delegate_operand_supplementary_table_10_2, constant_operand_supplementary_table_7_2, fmove_s_r_l_template_2),
};
static SdsInstructionRule fpu_assign_rules_supplementary_forms_6[] CCM1Q_DATA_AT(fpu_assign_rules_supplementary_forms_6) = {
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, 0,
         delegate_operand_supplementary_table_10_2, constant_operand_supplementary_table_9_2, fmove_d_r_l_template),
};
static SdsInstructionRule fpu_assign_rules_supplementary_forms_7[] CCM1Q_DATA_AT(fpu_assign_rules_supplementary_forms_7) = {
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, 0,
         indirection_operand_supplementary_table_4_2, delegate_operand_supplementary_table_10_2, fmove_d_r_l_template),
};
static SdsInstructionRule fpu_assign_rules_supplementary_forms_8[] CCM1Q_DATA_AT(fpu_assign_rules_supplementary_forms_8) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 14, 0,
         register_operand_supplementary_table_2, register_operand_supplementary_table_2, fmove_x_r_l_template),
};
static SdsInstructionRule fpu_assign_rules_supplementary_forms_9[] CCM1Q_DATA_AT(fpu_assign_rules_supplementary_forms_9) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 255,
         indirection_all_matchable_operand_rules_4, delegate_operand_supplementary_table_9_2, move_l_d0_a7_move_l_l_1_d0_f_template),
};
static SdsInstructionRule fpu_assign_rules_supplementary_forms_10[] CCM1Q_DATA_AT(fpu_assign_rules_supplementary_forms_10) = {
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 255,
         indirection_all_matchable_operand_rules_4, delegate_operand_supplementary_table_10_2, move_l_d0_a7_move_l_l_1_d0_f_template_2),
};
static uint8_t byte_clear_alternate_assignment_rule_storage[8] CCM1Q_DATA_AT(byte_clear_alternate_assignment_rule_storage) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x33, 0x02, 0x00 };
static const void * link_addresses_73[3] CCM1Q_DATA_AT(link_addresses_73) = { ref_data_delegate_byte_integers_operand_rules_table, ref_data_constant_integers_and_pointers_operand_rules_21_table, ref_a_clr_bl };
static uint8_t alignment_268[4] CCM1Q_DATA_AT(alignment_268) = {0};
static uint8_t word_clear_alternate_assignment_rule_storage[8] CCM1Q_DATA_AT(word_clear_alternate_assignment_rule_storage) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x33, 0x02, 0x00 };
static const void * link_addresses_75[3] CCM1Q_DATA_AT(link_addresses_75) = { ref_data_delegate_words_and_pointers_operand_rules_2_table, ref_data_constant_integers_and_pointers_operand_rules_21_table, ref_a_clr_wl };
static uint8_t alignment_270[4] CCM1Q_DATA_AT(alignment_270) = {0};
static uint8_t move_quick_alternate_assignment_rule_storage[8] CCM1Q_DATA_AT(move_quick_alternate_assignment_rule_storage) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x33, 0x02, 0x00 };
static const void * link_addresses_77[3] CCM1Q_DATA_AT(link_addresses_77) = { ref_data_delegate_longs_and_pointers_operand_rules_3_table, ref_data_constant_integers_and_pointers_operand_rules_21_table, ref_a_moveq_lrl };
static uint8_t add_supplementary_forms_11_padding[4] CCM1Q_DATA_AT(add_supplementary_forms_11_padding) = {0};
static SdsInstructionRule add_supplementary_forms_11[] CCM1Q_DATA_AT(add_supplementary_forms_11) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ADD, 0, 0,
         indirection_floats_operand_rules, operand_indirection_rules_4_2, empty_template_2),
};
static SdsInstructionRule *operand_add_rules[] CCM1Q_DATA_AT(operand_add_rules) = {
    &rule_operand_add_form_5,
    0
};
static SdsInstructionRule assign_supplementary_forms_4[] CCM1Q_DATA_AT(assign_supplementary_forms_4) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 5,
         operand_indirection_rules_5_2, operand_add_rules_2, x_n_adds_y_j3_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 5,
         operand_indirection_rules_5_2, operand_add_rules_2, x_n_addd_y_j3_template),
};
static SdsInstructionRule *addition_rules_supplementary_table[] CCM1Q_DATA_AT(addition_rules_supplementary_table) = {
    &rule_assign_supplementary_forms_4_choice_1,
    &rule_assign_supplementary_forms_4_choice_2,
    0
};
static uint8_t addition_rules_supplementary_table_padding[4] CCM1Q_DATA_AT(addition_rules_supplementary_table_padding) = {0};
static SdsInstructionRule subtract_supplementary_forms[] CCM1Q_DATA_AT(subtract_supplementary_forms) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_SUBTRACT, 0, 0,
         indirection_floats_operand_rules, operand_indirection_rules_4_2, empty_template_2),
};
static SdsInstructionRule *operand_subtract_rules[] CCM1Q_DATA_AT(operand_subtract_rules) = {
    &rule_operand_subtract_form,
    0
};
static SdsInstructionRule assign_supplementary_forms_5[] CCM1Q_DATA_AT(assign_supplementary_forms_5) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 5,
         operand_indirection_rules_5_2, operand_subtract_rules_2, x_n_subs_y_j3_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 5,
         operand_indirection_rules_5_2, operand_subtract_rules_2, x_n_subd_y_j3_template),
};
static SdsInstructionRule *subtraction_rules_supplementary_table[] CCM1Q_DATA_AT(subtraction_rules_supplementary_table) = {
    &rule_assign_supplementary_forms_5_choice_1,
    &rule_assign_supplementary_forms_5_choice_2,
    0
};
static uint8_t subtraction_rules_supplementary_table_padding[4] CCM1Q_DATA_AT(subtraction_rules_supplementary_table_padding) = {0};
static SdsInstructionRule multiply_supplementary_forms[] CCM1Q_DATA_AT(multiply_supplementary_forms) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY, 0, 0,
         indirection_floats_operand_rules, operand_indirection_rules_4_2, empty_template_2),
};
static SdsInstructionRule *operand_multiply_rules[] CCM1Q_DATA_AT(operand_multiply_rules) = {
    &rule_operand_multiply_form,
    0
};
static SdsInstructionRule assign_supplementary_forms_6[] CCM1Q_DATA_AT(assign_supplementary_forms_6) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 5,
         operand_indirection_rules_5_2, operand_multiply_rules_2, x_n_muls_y_j3_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 5,
         operand_indirection_rules_5_2, operand_multiply_rules_2, x_n_muld_y_j3_template),
};
static SdsInstructionRule *multiplication_rules_supplementary_table[] CCM1Q_DATA_AT(multiplication_rules_supplementary_table) = {
    &rule_assign_supplementary_forms_6_choice_1,
    &rule_assign_supplementary_forms_6_choice_2,
    0
};
static uint8_t multiplication_rules_supplementary_table_padding[4] CCM1Q_DATA_AT(multiplication_rules_supplementary_table_padding) = {0};
static SdsInstructionRule multiply_bytes_supplementary_forms[] CCM1Q_DATA_AT(multiply_bytes_supplementary_forms) = {
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_BYTES, 0, 0,
         operand_delegate_rules_6_2, operand_delegate_rules_6_2, l_r_template),
};
static SdsInstructionRule byte_multiplication_expression_forms[] CCM1Q_DATA_AT(byte_multiplication_expression_forms) = {
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_BYTES, 0, 0,
         delegate_signed_byte_operand_rules_2, delegate_signed_byte_operand_rules_2, lr_4_template),
};
static SdsInstructionRule *multiply_bytes_words_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(multiply_bytes_words_and_pointers_operand_rules_table) = {
    &rule_word_multiply_bytes_form,
    0
};
static SdsInstructionRule *multiply_bytes_words_and_pointers_operand_rules_2_table[] CCM1Q_DATA_AT(multiply_bytes_words_and_pointers_operand_rules_2_table) = {
    &rule_byte_multiplication_expression_forms,
    0
};
static SdsInstructionRule byte_multiplication_result_forms[] CCM1Q_DATA_AT(byte_multiplication_result_forms) = {
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 1,
         delegate_words_and_pointers_operand_rules_2, multiply_bytes_words_and_pointers_operand_rules, clr_wlmove_br1_lc_template),
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 1,
         delegate_words_and_pointers_operand_rules_2, multiply_bytes_words_and_pointers_operand_rules_2, move_br1_lext_wlm_template),
};
static SdsInstructionRule *mul_bytes_rules_supplementary_table[] CCM1Q_DATA_AT(mul_bytes_rules_supplementary_table) = {
    &rule_byte_multiplication_result_forms_choice_1,
    &rule_byte_multiplication_result_forms_choice_2,
    0
};
static uint8_t mul_bytes_rules_supplementary_table_padding[4] CCM1Q_DATA_AT(mul_bytes_rules_supplementary_table_padding) = {0};
static SdsInstructionRule multiply_words_supplementary_forms[] CCM1Q_DATA_AT(multiply_words_supplementary_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_WORDS, 0, 0,
         delegate_unsigned_words_and_pointers_operand_rules_2, delegate_unsigned_words_and_pointers_operand_rules_2, l_r_template_2),
};
static SdsInstructionRule word_multiplication_expression_forms[] CCM1Q_DATA_AT(word_multiplication_expression_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_MULTIPLY_WORDS, 0, 0,
         delegate_signed_word_operand_rules_3, delegate_signed_word_operand_rules_3, lr_6_template),
};
static SdsInstructionRule *multiply_words_longs_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(multiply_words_longs_and_pointers_operand_rules_table) = {
    &rule_long_multiply_words_form,
    0
};
static SdsInstructionRule *multiply_words_longs_and_pointers_operand_rules_2_table[] CCM1Q_DATA_AT(multiply_words_longs_and_pointers_operand_rules_2_table) = {
    &rule_word_multiplication_expression_forms,
    0
};
static SdsInstructionRule word_multiplication_result_forms[] CCM1Q_DATA_AT(word_multiplication_result_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         delegate_longs_and_pointers_operand_rules_3, multiply_words_longs_and_pointers_operand_rules, move_wr1_lmulu_wr_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         delegate_longs_and_pointers_operand_rules_3, multiply_words_longs_and_pointers_operand_rules_2, move_wr1_lmuls_wr_template),
};
static SdsInstructionRule *mul_words_rules_supplementary_table[] CCM1Q_DATA_AT(mul_words_rules_supplementary_table) = {
    &rule_word_multiplication_result_forms_choice_1,
    &rule_word_multiplication_result_forms_choice_2,
    0
};
static uint8_t mul_words_rules_supplementary_table_padding[4] CCM1Q_DATA_AT(mul_words_rules_supplementary_table_padding) = {0};
static SdsInstructionRule divide_supplementary_forms[] CCM1Q_DATA_AT(divide_supplementary_forms) = {
    RULE(M68K_CLASSES_FLOATS, RULE_SIZE_SET_UNSPECIFIED, EXPR_DIVIDE, 0, 0,
         indirection_floats_operand_rules, operand_indirection_rules_4_2, empty_template_2),
};
static SdsInstructionRule *operand_divide_rules[] CCM1Q_DATA_AT(operand_divide_rules) = {
    &rule_operand_divide_form,
    0
};
static SdsInstructionRule assign_supplementary_forms_7[] CCM1Q_DATA_AT(assign_supplementary_forms_7) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 5,
         operand_indirection_rules_5_2, operand_divide_rules_2, x_n_divs_y_j3_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 5,
         operand_indirection_rules_5_2, operand_divide_rules_2, x_n_divd_y_j3_template),
};
static SdsInstructionRule *division_rules_supplementary_table[] CCM1Q_DATA_AT(division_rules_supplementary_table) = {
    &rule_assign_supplementary_forms_7_choice_1,
    &rule_assign_supplementary_forms_7_choice_2,
    0
};
static uint8_t division_rules_supplementary_table_storage[44] CCM1Q_DATA_AT(division_rules_supplementary_table_storage) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x03, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00,
};
static const void * link_address_137 CCM1Q_DATA_AT(link_address_137) = ref_data_operand_indirection_rules_4;
static uint8_t alignment_272[4] CCM1Q_DATA_AT(alignment_272) = {0};
static const void * link_address_139 CCM1Q_DATA_AT(link_address_139) = ref_data_storage;
static uint8_t alignment_274[4] CCM1Q_DATA_AT(alignment_274) = {0};
static const void * link_address_141 CCM1Q_DATA_AT(link_address_141) = ref_data_slot_205;
static uint8_t record_bytes_98[12] CCM1Q_DATA_AT(record_bytes_98) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x33, 0x00, 0x05 };
static const void * link_addresses_79[3] CCM1Q_DATA_AT(link_addresses_79) = { ref_data_indirection_floats_operand_rules_table, ref_data_link_address_13, ref_a_xnnegs_yj2 };
static uint8_t record_bytes_100[12] CCM1Q_DATA_AT(record_bytes_100) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x33, 0x00, 0x05 };
static const void * link_addresses_81[3] CCM1Q_DATA_AT(link_addresses_81) = { ref_data_indirection_floats_operand_rules_table, ref_data_link_address_13, ref_a_xnnegd_yj2 };
static uint8_t convert_supplementary_forms_4_padding[4] CCM1Q_DATA_AT(convert_supplementary_forms_4_padding) = {0};
static SdsInstructionRule convert_supplementary_forms_4[] CCM1Q_DATA_AT(convert_supplementary_forms_4) = {
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         delegate_unsigned_byte_operand_rules_2, 0, ref_left_operand_template),
};
static SdsInstructionRule convert_longs_and_pointers_forms[] CCM1Q_DATA_AT(convert_longs_and_pointers_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         delegate_unsigned_byte_operand_rules_2, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         delegate_unsigned_words_and_pointers_operand_rules_4, 0, ref_left_operand_template),
};
static SdsInstructionRule *convert_words_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(convert_words_and_pointers_operand_rules_table) = {
    &rule_word_convert_form,
    0
};
static SdsInstructionRule *convert_longs_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(convert_longs_and_pointers_operand_rules_table) = {
    &rule_convert_longs_and_pointers_forms_choice_1,
    0
};
static SdsInstructionRule *operand_convert_rules[] CCM1Q_DATA_AT(operand_convert_rules) = {
    &rule_convert_longs_and_pointers_forms_choice_2,
    0
};
static SdsInstructionRule zero_extend_byte_assignment_forms[] CCM1Q_DATA_AT(zero_extend_byte_assignment_forms) = {
    RULE(M68K_CLASSES_WORDS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         delegate_words_and_pointers_operand_rules_2, convert_words_and_pointers_operand_rules, clr_wlmove_brl_template),
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         delegate_longs_and_pointers_operand_rules_3, convert_longs_and_pointers_operand_rules, moveq_l0_lmove_br_template),
};
static SdsInstructionRule assign_or_convert_supplementary_forms[] CCM1Q_DATA_AT(assign_or_convert_supplementary_forms) = {
    RULE(M68K_CLASSES_LONGS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         delegate_longs_and_pointers_operand_rules_3, operand_convert_rules_16, moveq_l_0_l_move_w_r_l_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         indirection_single_float_operand_rules, 0, empty_template_2),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         indirection_wide_float_operand_rules, 0, empty_template_2),
};
static SdsInstructionRule *operand_convert_rules_2[] CCM1Q_DATA_AT(operand_convert_rules_2) = {
    &rule_wide_float_convert_form,
    0
};
static SdsInstructionRule *convert_operand_supplementary_table_4[] CCM1Q_DATA_AT(convert_operand_supplementary_table_4) = {
    &rule_assign_or_convert_supplementary_forms_choice_3,
    0
};
static SdsInstructionRule assign_supplementary_forms_8[] CCM1Q_DATA_AT(assign_supplementary_forms_8) = {
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 5,
         indirection_floats_operand_rules, operand_convert_rules_2_2, x_n_stod_y_j2_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 5,
         indirection_floats_operand_rules, convert_operand_supplementary_table_4_2, x_n_dtos_y_j2_template),
};
static SdsInstructionRule convert_signed_integers_forms[] CCM1Q_DATA_AT(convert_signed_integers_forms) = {
    RULE(M68K_CLASSES_SIGNED_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         indirection_single_float_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_UNSIGNED_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         indirection_single_float_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_SIGNED_INTEGERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         indirection_wide_float_operand_rules, 0, ref_left_operand_template),
    RULE(M68K_CLASSES_UNSIGNED_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         indirection_wide_float_operand_rules, 0, ref_left_operand_template),
};
static SdsInstructionRule *convert_signed_integers_operand_rules_table[] CCM1Q_DATA_AT(convert_signed_integers_operand_rules_table) = {
    &rule_convert_signed_integers_forms_choice_1,
    0
};
static SdsInstructionRule *convert_unsigned_integers_and_pointers_operand_rules_table[] CCM1Q_DATA_AT(convert_unsigned_integers_and_pointers_operand_rules_table) = {
    &rule_convert_signed_integers_forms_choice_2,
    0
};
static SdsInstructionRule *convert_signed_integers_operand_rules_2_table[] CCM1Q_DATA_AT(convert_signed_integers_operand_rules_2_table) = {
    &rule_convert_signed_integers_forms_choice_3,
    0
};
static SdsInstructionRule *operand_convert_rules_3[] CCM1Q_DATA_AT(operand_convert_rules_3) = {
    &rule_convert_signed_integers_forms_choice_4,
    0
};
static SdsInstructionRule float_to_integer_library_conversion_forms[] CCM1Q_DATA_AT(float_to_integer_library_conversion_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 3,
         delegate_signed_integers_operand_rules, convert_signed_integers_operand_rules, xnstosl_yj1_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 3,
         delegate_unsigned_integers_and_pointers_operand_rules, convert_unsigned_integers_and_pointers_operand_rules, xnstoul_yj1_template),
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 3,
         delegate_signed_integers_operand_rules, convert_signed_integers_operand_rules_2, xndtosl_yj1_template),
};
static SdsInstructionRule assign_or_convert_supplementary_forms_2[] CCM1Q_DATA_AT(assign_or_convert_supplementary_forms_2) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 3,
         delegate_unsigned_integers_and_pointers_operand_rules, operand_convert_rules_3_2, x_n_dtoul_y_j1_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         operand_delegate_rules_12, 0, empty_template_2),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         operand_delegate_rules_2_2, 0, empty_template_2),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         operand_delegate_rules_3_2, 0, empty_template_2),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         operand_delegate_rules_4_2, 0, empty_template_2),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         delegate_signed_long_operand_rules, 0, empty_template_2),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         delegate_unsigned_longs_and_pointers_operand_rules, 0, empty_template_2),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         operand_delegate_rules_12, 0, empty_template_2),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         operand_delegate_rules_2_2, 0, empty_template_2),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         operand_delegate_rules_3_2, 0, empty_template_2),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         operand_delegate_rules_4_2, 0, empty_template_2),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         delegate_signed_long_operand_rules, 0, empty_template_2),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         delegate_unsigned_longs_and_pointers_operand_rules, 0, empty_template_2),
};
static SdsInstructionRule *operand_convert_rules_4[] CCM1Q_DATA_AT(operand_convert_rules_4) = {
    &rule_single_float_convert_form,
    0
};
static SdsInstructionRule *operand_convert_rules_5[] CCM1Q_DATA_AT(operand_convert_rules_5) = {
    &rule_single_float_convert_form_2,
    0
};
static SdsInstructionRule *operand_convert_rules_6[] CCM1Q_DATA_AT(operand_convert_rules_6) = {
    &rule_single_float_convert_form_3,
    0
};
static SdsInstructionRule *operand_convert_rules_7[] CCM1Q_DATA_AT(operand_convert_rules_7) = {
    &rule_single_float_convert_form_4,
    0
};
static SdsInstructionRule *operand_convert_rules_8[] CCM1Q_DATA_AT(operand_convert_rules_8) = {
    &rule_single_float_convert_form_5,
    0
};
static SdsInstructionRule *operand_convert_rules_9[] CCM1Q_DATA_AT(operand_convert_rules_9) = {
    &rule_single_float_convert_form_6,
    0
};
static SdsInstructionRule *operand_convert_rules_10[] CCM1Q_DATA_AT(operand_convert_rules_10) = {
    &rule_wide_float_convert_form_2,
    0
};
static SdsInstructionRule *operand_convert_rules_11[] CCM1Q_DATA_AT(operand_convert_rules_11) = {
    &rule_wide_float_convert_form_3,
    0
};
static SdsInstructionRule *operand_convert_rules_12[] CCM1Q_DATA_AT(operand_convert_rules_12) = {
    &rule_wide_float_convert_form_4,
    0
};
static SdsInstructionRule *operand_convert_rules_13[] CCM1Q_DATA_AT(operand_convert_rules_13) = {
    &rule_wide_float_convert_form_5,
    0
};
static SdsInstructionRule *operand_convert_rules_14[] CCM1Q_DATA_AT(operand_convert_rules_14) = {
    &rule_wide_float_convert_form_6,
    0
};
static SdsInstructionRule *operand_convert_rules_15[] CCM1Q_DATA_AT(operand_convert_rules_15) = {
    &rule_wide_float_convert_form_7,
    0
};
static SdsInstructionRule assign_supplementary_forms_9[] CCM1Q_DATA_AT(assign_supplementary_forms_9) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 3,
         operand_indirection_rules_4_2, operand_convert_rules_4_2, ext_w_d0_ext_l_d0_x_z_n_sltos_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 3,
         operand_indirection_rules_4_2, operand_convert_rules_5_2, and_l_0xff_d0_x_z_n_ultos_y_j_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 3,
         operand_indirection_rules_4_2, operand_convert_rules_6_2, ext_l_d0_x_z_n_sltos_y_j1_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 3,
         operand_indirection_rules_4_2, operand_convert_rules_7_2, and_l_0xffff_d0_x_z_n_ultos_y_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 3,
         operand_indirection_rules_4_2, operand_convert_rules_8_2, x_z_n_sltos_y_j1_template),
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 3,
         operand_indirection_rules_4_2, operand_convert_rules_9_2, x_z_n_ultos_y_j1_template),
};
static SdsInstructionRule assign_supplementary_forms_10[] CCM1Q_DATA_AT(assign_supplementary_forms_10) = {
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 3,
         operand_indirection_rules_4_2, operand_convert_rules_10_2, ext_w_d0_ext_l_d0_x_z_n_sltod_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 3,
         operand_indirection_rules_4_2, operand_convert_rules_11_2, and_l_0xff_d0_x_z_n_ultod_y_j_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 3,
         operand_indirection_rules_4_2, operand_convert_rules_12_2, ext_l_d0_x_z_n_sltod_y_j1_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 3,
         operand_indirection_rules_4_2, operand_convert_rules_13_2, and_l_0xffff_d0_x_z_n_ultod_y_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 3,
         operand_indirection_rules_4_2, operand_convert_rules_14_2, x_z_n_sltod_y_j1_template),
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 3,
         operand_indirection_rules_4_2, operand_convert_rules_15_2, x_z_n_ultod_y_j1_template),
};
static SdsInstructionRule *convert_expression_rules_table[] CCM1Q_DATA_AT(convert_expression_rules_table) = {
    &rule_zero_extend_byte_assignment_forms_choice_1,
    &rule_zero_extend_byte_assignment_forms_choice_2,
    &rule_long_assign_form_3,
    &rule_long_assign_form_3,
    &rule_long_assign_form_3,
    &rule_wide_float_assign_form_3,
    &rule_single_float_assign_form_3,
    &rule_float_to_integer_library_conversion_forms_choice_1,
    &rule_float_to_integer_library_conversion_forms_choice_2,
    &rule_float_to_integer_library_conversion_forms_choice_3,
    &rule_operand_assign_form_16,
    &rule_single_float_assign_form_4,
    &rule_single_float_assign_form_5,
    &rule_single_float_assign_form_6,
    &rule_single_float_assign_form_7,
    &rule_single_float_assign_form_8,
    &rule_single_float_assign_form_9,
    &rule_wide_float_assign_form_4,
    &rule_wide_float_assign_form_5,
    &rule_wide_float_assign_form_6,
    &rule_wide_float_assign_form_7,
    &rule_wide_float_assign_form_8,
    &rule_wide_float_assign_form_9,
    0
};
static SdsInstructionRule signed_byte_float_conversion_rules_supplementary_forms[] CCM1Q_DATA_AT(signed_byte_float_conversion_rules_supplementary_forms) = {
    RULE(M68K_CLASS_SINGLE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 3,
         operand_indirection_rules_4_2, operand_convert_rules_4_2, extb_l_d0_x_z_n_sltos_y_j1_template),
};
static SdsInstructionRule signed_byte_float_conversion_rules_supplementary_forms_2[] CCM1Q_DATA_AT(signed_byte_float_conversion_rules_supplementary_forms_2) = {
    RULE(M68K_CLASS_WIDE_FLOAT, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 0, 3,
         operand_indirection_rules_4_2, operand_convert_rules_10_2, extb_l_d0_x_z_n_sltod_y_j1_template),
};
static SdsInstructionRule convert_supplementary_forms_5[] CCM1Q_DATA_AT(convert_supplementary_forms_5) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         delegate_operand_supplementary_table_5_2, 0, operand_template_38),
};
static SdsInstructionRule convert_supplementary_forms_6[] CCM1Q_DATA_AT(convert_supplementary_forms_6) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_CONVERT, 0, 0,
         delegate_operand_supplementary_table_6_2, 0, operand_template_39),
};
static SdsInstructionRule *convert_operand_supplementary_table_5[] CCM1Q_DATA_AT(convert_operand_supplementary_table_5) = {
    &rule_convert_supplementary_forms_5,
    0
};
static SdsInstructionRule *convert_operand_supplementary_table_6[] CCM1Q_DATA_AT(convert_operand_supplementary_table_6) = {
    &rule_convert_supplementary_forms_6,
    0
};
static SdsInstructionRule bit_field_conversion_rules_supplementary_forms[] CCM1Q_DATA_AT(bit_field_conversion_rules_supplementary_forms) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         register_integers_and_pointers_operand_rules, convert_operand_supplementary_table_5_2, bfexts_r_l_template),
};
static SdsInstructionRule bit_field_conversion_rules_supplementary_forms_2[] CCM1Q_DATA_AT(bit_field_conversion_rules_supplementary_forms_2) = {
    RULE(M68K_CLASSES_INTEGERS_AND_POINTERS, RULE_SIZE_SET_UNSPECIFIED, EXPR_ASSIGN, 2, 0,
         register_integers_and_pointers_operand_rules, convert_operand_supplementary_table_6_2, bfextu_r_l_template),
};
static uint8_t bit_field_conversion_rules_supplementary_forms_2_storage[8] CCM1Q_DATA_AT(bit_field_conversion_rules_supplementary_forms_2_storage) = {
    0x00, 0x02, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00,
};
static const void * link_address_143 CCM1Q_DATA_AT(link_address_143) = ref_data_constant_operand_supplementary_table_8;
static uint8_t alignment_276[4] CCM1Q_DATA_AT(alignment_276) = {0};
static const void * link_address_145 CCM1Q_DATA_AT(link_address_145) = ref_left_operand_template;
static uint8_t record_bytes_102[12] CCM1Q_DATA_AT(record_bytes_102) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_147 CCM1Q_DATA_AT(link_address_147) = ref_data_constant_operand_supplementary_table_9;
static uint8_t alignment_278[4] CCM1Q_DATA_AT(alignment_278) = {0};
static const void * link_address_149 CCM1Q_DATA_AT(link_address_149) = ref_left_operand_template;
static uint8_t alignment_280[4] CCM1Q_DATA_AT(alignment_280) = {0};
static const void * link_address_151 CCM1Q_DATA_AT(link_address_151) = ref_data_bit_field_conversion_rules_supplementary_forms_2_storage;
static uint8_t alignment_282[4] CCM1Q_DATA_AT(alignment_282) = {0};
static const void * link_address_153 CCM1Q_DATA_AT(link_address_153) = ref_data_slot_209;
static uint8_t alignment_284[4] CCM1Q_DATA_AT(alignment_284) = {0};
static uint8_t record_bytes_104[8] CCM1Q_DATA_AT(record_bytes_104) = { 0x00, 0x02, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x00 };
static const void * link_addresses_83[3] CCM1Q_DATA_AT(link_addresses_83) = { ref_data_delegate_operand_supplementary_table_10, ref_data_link_address_15, ref_a_fmove_srl_1 };
static uint8_t record_bytes_106[12] CCM1Q_DATA_AT(record_bytes_106) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x00 };
static const void * link_addresses_85[3] CCM1Q_DATA_AT(link_addresses_85) = { ref_data_delegate_operand_supplementary_table_9, ref_data_link_address_17, ref_a_fmove_drl_0 };
static uint8_t alignment_286[4] CCM1Q_DATA_AT(alignment_286) = {0};
static uint8_t record_bytes_108[8] CCM1Q_DATA_AT(record_bytes_108) = { 0x54, 0x00, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_155 CCM1Q_DATA_AT(link_address_155) = ref_data_register_operand_supplementary_table;
static uint8_t alignment_288[4] CCM1Q_DATA_AT(alignment_288) = {0};
static const void * link_address_157 CCM1Q_DATA_AT(link_address_157) = ref_left_operand_template;
static uint8_t alignment_290[4] CCM1Q_DATA_AT(alignment_290) = {0};
static const void * link_address_159 CCM1Q_DATA_AT(link_address_159) = ref_data_record_bytes_25;
static uint8_t alignment_292[4] CCM1Q_DATA_AT(alignment_292) = {0};
static uint8_t record_bytes_110[8] CCM1Q_DATA_AT(record_bytes_110) = { 0x54, 0x00, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x06 };
static const void * link_addresses_87[3] CCM1Q_DATA_AT(link_addresses_87) = { ref_data_link_address_5, ref_data_link_address_19, ref_a_fintrz_xr1_fmove };
static uint8_t alignment_294[4] CCM1Q_DATA_AT(alignment_294) = {0};
static uint8_t record_bytes_112[8] CCM1Q_DATA_AT(record_bytes_112) = { 0x54, 0x00, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x06 };
static const void * link_addresses_89[3] CCM1Q_DATA_AT(link_addresses_89) = { ref_data_link_address_7, ref_data_link_address_19, ref_a_fintrz_xr1_fmove_0 };
static uint8_t alignment_296[4] CCM1Q_DATA_AT(alignment_296) = {0};
static uint8_t record_bytes_114[8] CCM1Q_DATA_AT(record_bytes_114) = { 0x54, 0x00, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x06 };
static const void * link_addresses_91[3] CCM1Q_DATA_AT(link_addresses_91) = { ref_data_link_address_9, ref_data_link_address_19, ref_a_fintrz_xr1_fmove_1 };
static uint8_t alignment_298[4] CCM1Q_DATA_AT(alignment_298) = {0};
static uint8_t record_bytes_116[8] CCM1Q_DATA_AT(record_bytes_116) = { 0xa8, 0x0c, 0x30, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_161 CCM1Q_DATA_AT(link_address_161) = ref_data_register_operand_supplementary_table;
static uint8_t alignment_300[4] CCM1Q_DATA_AT(alignment_300) = {0};
static const void * link_address_163 CCM1Q_DATA_AT(link_address_163) = ref_left_operand_template;
static uint8_t alignment_302[4] CCM1Q_DATA_AT(alignment_302) = {0};
static const void * link_address_165 CCM1Q_DATA_AT(link_address_165) = ref_data_record_bytes_33;
static uint8_t alignment_304[4] CCM1Q_DATA_AT(alignment_304) = {0};
static uint8_t record_bytes_118[8] CCM1Q_DATA_AT(record_bytes_118) = { 0x80, 0x08, 0x20, 0x00, 0x00, 0x33, 0x0e, 0x06 };
static const void * link_addresses_93[3] CCM1Q_DATA_AT(link_addresses_93) = { ref_data_delegate_unsigned_integers_and_pointers_operand_rules_table, ref_data_link_address_21, ref_a_fintrz_xr1_fsub_s };
static uint8_t alignment_306[4] CCM1Q_DATA_AT(alignment_306) = {0};
static uint8_t record_bytes_120[8] CCM1Q_DATA_AT(record_bytes_120) = { 0xa8, 0x0c, 0x30, 0x00, 0x00, 0x33, 0x0e, 0x06 };
static const void * link_addresses_95[3] CCM1Q_DATA_AT(link_addresses_95) = { ref_data_delegate_unsigned_integers_and_pointers_operand_rules_table, ref_data_link_address_21, ref_a_fintrz_xr1_fmove_1 };
static uint8_t alignment_308[4] CCM1Q_DATA_AT(alignment_308) = {0};
static uint8_t record_bytes_122[8] CCM1Q_DATA_AT(record_bytes_122) = { 0x54, 0x00, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_167 CCM1Q_DATA_AT(link_address_167) = ref_data_link_address;
static uint8_t alignment_310[4] CCM1Q_DATA_AT(alignment_310) = {0};
static const void * link_address_169 CCM1Q_DATA_AT(link_address_169) = ref_left_operand_template;
static uint8_t alignment_312[4] CCM1Q_DATA_AT(alignment_312) = {0};
static const void * link_address_171 CCM1Q_DATA_AT(link_address_171) = ref_data_record_bytes_39;
static uint8_t alignment_314[4] CCM1Q_DATA_AT(alignment_314) = {0};
static uint8_t record_bytes_124[8] CCM1Q_DATA_AT(record_bytes_124) = { 0xa8, 0x0c, 0x30, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_173 CCM1Q_DATA_AT(link_address_173) = ref_data_link_address;
static uint8_t alignment_316[4] CCM1Q_DATA_AT(alignment_316) = {0};
static const void * link_address_175 CCM1Q_DATA_AT(link_address_175) = ref_left_operand_template;
static uint8_t alignment_318[4] CCM1Q_DATA_AT(alignment_318) = {0};
static const void * link_address_177 CCM1Q_DATA_AT(link_address_177) = ref_data_record_bytes_41;
static uint8_t alignment_320[4] CCM1Q_DATA_AT(alignment_320) = {0};
static uint8_t record_bytes_126[8] CCM1Q_DATA_AT(record_bytes_126) = { 0x54, 0x00, 0x00, 0x00, 0x00, 0x33, 0x00, 0x00 };
static const void * link_addresses_97[3] CCM1Q_DATA_AT(link_addresses_97) = { ref_data_delegate_signed_integers_operand_rules_table, ref_data_link_address_23, ref_a_xfintrz_y };
static uint8_t alignment_322[4] CCM1Q_DATA_AT(alignment_322) = {0};
static uint8_t record_bytes_128[8] CCM1Q_DATA_AT(record_bytes_128) = { 0xa8, 0x0c, 0x30, 0x00, 0x00, 0x33, 0x00, 0x00 };
static const void * link_addresses_99[3] CCM1Q_DATA_AT(link_addresses_99) = { ref_data_delegate_unsigned_integers_and_pointers_operand_rules_table, ref_data_link_address_25, ref_a_xfuintrz_y };
static uint8_t record_bytes_130[12] CCM1Q_DATA_AT(record_bytes_130) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_179 CCM1Q_DATA_AT(link_address_179) = ref_data_delegate_signed_byte_operand_rules_2_table;
static uint8_t alignment_324[4] CCM1Q_DATA_AT(alignment_324) = {0};
static const void * link_address_181 CCM1Q_DATA_AT(link_address_181) = ref_left_operand_template;
static uint8_t record_bytes_132[12] CCM1Q_DATA_AT(record_bytes_132) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_183 CCM1Q_DATA_AT(link_address_183) = ref_data_delegate_signed_word_operand_rules_3_table;
static uint8_t alignment_326[4] CCM1Q_DATA_AT(alignment_326) = {0};
static const void * link_address_185 CCM1Q_DATA_AT(link_address_185) = ref_left_operand_template;
static uint8_t record_bytes_134[12] CCM1Q_DATA_AT(record_bytes_134) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_187 CCM1Q_DATA_AT(link_address_187) = ref_data_delegate_operand_supplementary_table_2;
static uint8_t alignment_328[4] CCM1Q_DATA_AT(alignment_328) = {0};
static const void * link_address_189 CCM1Q_DATA_AT(link_address_189) = ref_left_operand_template;
static uint8_t record_bytes_136[12] CCM1Q_DATA_AT(record_bytes_136) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_191 CCM1Q_DATA_AT(link_address_191) = ref_data_operand_delegate_rules_6;
static uint8_t alignment_330[4] CCM1Q_DATA_AT(alignment_330) = {0};
static const void * link_address_193 CCM1Q_DATA_AT(link_address_193) = ref_left_operand_template;
static uint8_t record_bytes_138[12] CCM1Q_DATA_AT(record_bytes_138) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_195 CCM1Q_DATA_AT(link_address_195) = ref_data_delegate_unsigned_words_and_pointers_operand_rules_2_table;
static uint8_t alignment_332[4] CCM1Q_DATA_AT(alignment_332) = {0};
static const void * link_address_197 CCM1Q_DATA_AT(link_address_197) = ref_left_operand_template;
static uint8_t record_bytes_140[12] CCM1Q_DATA_AT(record_bytes_140) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_199 CCM1Q_DATA_AT(link_address_199) = ref_data_delegate_operand_supplementary_table_3;
static uint8_t alignment_334[4] CCM1Q_DATA_AT(alignment_334) = {0};
static const void * link_address_201 CCM1Q_DATA_AT(link_address_201) = ref_left_operand_template;
static uint8_t alignment_336[4] CCM1Q_DATA_AT(alignment_336) = {0};
static const void * link_address_203 CCM1Q_DATA_AT(link_address_203) = ref_data_slot_213;
static uint8_t alignment_338[4] CCM1Q_DATA_AT(alignment_338) = {0};
static const void * link_address_205 CCM1Q_DATA_AT(link_address_205) = ref_data_slot_215;
static uint8_t alignment_340[4] CCM1Q_DATA_AT(alignment_340) = {0};
static const void * link_address_207 CCM1Q_DATA_AT(link_address_207) = ref_data_slot_217;
static uint8_t alignment_342[4] CCM1Q_DATA_AT(alignment_342) = {0};
static const void * link_address_209 CCM1Q_DATA_AT(link_address_209) = ref_data_slot_219;
static uint8_t alignment_344[4] CCM1Q_DATA_AT(alignment_344) = {0};
static const void * link_address_211 CCM1Q_DATA_AT(link_address_211) = ref_data_slot_221;
static uint8_t alignment_346[4] CCM1Q_DATA_AT(alignment_346) = {0};
static const void * link_address_213 CCM1Q_DATA_AT(link_address_213) = ref_data_slot_223;
static uint8_t record_bytes_142[12] CCM1Q_DATA_AT(record_bytes_142) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x00 };
static const void * link_addresses_101[3] CCM1Q_DATA_AT(link_addresses_101) = { ref_data_register_operand_supplementary_table, ref_data_link_address_27, ref_a_fmove_brl };
static uint8_t record_bytes_144[12] CCM1Q_DATA_AT(record_bytes_144) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x00 };
static const void * link_addresses_103[3] CCM1Q_DATA_AT(link_addresses_103) = { ref_data_register_operand_supplementary_table, ref_data_link_address_29, ref_a_fmove_wrl };
static uint8_t record_bytes_146[12] CCM1Q_DATA_AT(record_bytes_146) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x00 };
static const void * link_addresses_105[3] CCM1Q_DATA_AT(link_addresses_105) = { ref_data_register_operand_supplementary_table, ref_data_link_address_31, ref_a_fmove_lrl };
static uint8_t record_bytes_148[12] CCM1Q_DATA_AT(record_bytes_148) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x01 };
static const void * link_addresses_107[3] CCM1Q_DATA_AT(link_addresses_107) = { ref_data_register_operand_supplementary_table, ref_data_link_address_33, ref_a_moveq_l01_move_br };
static uint8_t record_bytes_150[12] CCM1Q_DATA_AT(record_bytes_150) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x01 };
static const void * link_addresses_109[3] CCM1Q_DATA_AT(link_addresses_109) = { ref_data_register_operand_supplementary_table, ref_data_link_address_35, ref_a_moveq_l01_move_wr };
static uint8_t record_bytes_152[12] CCM1Q_DATA_AT(record_bytes_152) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x01 };
static const void * link_addresses_111[3] CCM1Q_DATA_AT(link_addresses_111) = { ref_data_register_operand_supplementary_table, ref_data_link_address_37, ref_a_move_lr1_bchg_l31 };
static uint8_t alignment_348[4] CCM1Q_DATA_AT(alignment_348) = {0};
static const void * fpu_conversion_rules CCM1Q_DATA_AT(fpu_conversion_rules) = ref_data_record_bytes_23;
static const void * link_address_215 CCM1Q_DATA_AT(link_address_215) = ref_data_slot_211;
static const void * link_addresses_113[11] CCM1Q_DATA_AT(link_addresses_113) = {
    ref_data_record_bytes_27, ref_data_record_bytes_29, ref_data_record_bytes_31,
    ref_data_record_bytes_35, ref_data_record_bytes_37, ref_data_slot_225,
    ref_data_slot_227, ref_data_slot_229, ref_data_slot_231,
    ref_data_slot_233, ref_data_slot_235,
};
static uint8_t alignment_350[4] CCM1Q_DATA_AT(alignment_350) = {0};
static const void * fpu_library_fintrz_conversion_rules CCM1Q_DATA_AT(fpu_library_fintrz_conversion_rules) = ref_data_record_bytes_23;
static const void * link_addresses_115[9] CCM1Q_DATA_AT(link_addresses_115) = {
    ref_data_slot_211, ref_data_record_bytes_43, ref_data_record_bytes_45,
    ref_data_slot_225, ref_data_slot_227, ref_data_slot_229,
    ref_data_slot_231, ref_data_slot_233, ref_data_slot_235,
};
static uint8_t storage_622[4] CCM1Q_DATA_AT(storage_622) = {0};
static char text_l_r_8[12] CCM1Q_DATA_AT(text_l_r_8) = "{$l}{$r}";
static char text_l_r_10[12] CCM1Q_DATA_AT(text_l_r_10) = "{$l}{$r}";
static char text_l_r_12[12] CCM1Q_DATA_AT(text_l_r_12) = "{$l}{$r}";
static char text_l_r_14[12] CCM1Q_DATA_AT(text_l_r_14) = "{$l}{$r}";
static char text_lol[12] CCM1Q_DATA_AT(text_lol) = "$l$($O:$L$)";
static char text_lol_0[12] CCM1Q_DATA_AT(text_lol_0) = "$l$($O:$L$)";
static char text_tok_chr[12] CCM1Q_DATA_AT(text_tok_chr) = "tok_chr";
static char peep_window_text_2[16] CCM1Q_DATA_AT(peep_window_text_2) = "SUBQ.W\t#--1,DN\n";
static char peep_window_text_3[16] CCM1Q_DATA_AT(peep_window_text_3) = "TST.W\tDY\n";
static char peep_window_text_5[16] CCM1Q_DATA_AT(peep_window_text_5) = "CMP.W\t#-1,DN\n";
static char peep_window_text_7[16] CCM1Q_DATA_AT(peep_window_text_7) = "MOVE.W\tDN,DY\n";
static char peep_window_text_8[16] CCM1Q_DATA_AT(peep_window_text_8) = "ADDQ.W\t#1,DY\n";
static char peep_window_text_6[16] CCM1Q_DATA_AT(peep_window_text_6) = "CMP.W\t#-1,DN\n";
static char peep_window_text_11[16] CCM1Q_DATA_AT(peep_window_text_11) = "MOVE.L\tAY,DN\n";
static char peep_rewrite_text_11[16] CCM1Q_DATA_AT(peep_rewrite_text_11) = "\tTST.L\tDN\n";
static char peep_window_text_20_end[16] CCM1Q_DATA_AT(peep_window_text_20_end) = "MOVE.L\tDM,DN\n";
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
static uint8_t alignment_352[3] CCM1Q_DATA_AT(alignment_352) = {0};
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
static char text_this_12[8] CCM1Q_DATA_AT(text_this_12) = "this";
static char text_this_13[8] CCM1Q_DATA_AT(text_this_13) = "this";
static char text_this_14[8] CCM1Q_DATA_AT(text_this_14) = "this";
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
static uint8_t storage_624[3] CCM1Q_DATA_AT(storage_624) = {0};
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
static uint8_t alignment_354[3] CCM1Q_DATA_AT(alignment_354) = {0};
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
static uint8_t str_may_hide_virtual_function CCM1Q_DATA_AT(str_may_hide_virtual_function) = 0x19;
static uint8_t record_bytes_154[43] CCM1Q_DATA_AT(record_bytes_154) = {
    0x66, 0x75, 0x6e, 0x63, 0x74, 0x69, 0x6f, 0x6e, 0x20, 0x27, 0x25, 0x73,
    0x27, 0x20, 0x6d, 0x61, 0x79, 0x20, 0x68, 0x69, 0x64, 0x65, 0x20, 0x76,
    0x69, 0x72, 0x74, 0x75, 0x61, 0x6c, 0x20, 0x66, 0x75, 0x6e, 0x63, 0x74,
    0x69, 0x6f, 0x6e, 0x28, 0x73, 0x29, 0x00,
};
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
static uint8_t alignment_356[7] CCM1Q_DATA_AT(alignment_356) = {0};
static int32_t signal_list CCM1Q_DATA_AT(signal_list) = 2;
static uint8_t alignment_358[4] CCM1Q_DATA_AT(alignment_358) = {0};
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
static uint8_t alignment_360[3] CCM1Q_DATA_AT(alignment_360) = {0};
static char hex_format_buffer[17] CCM1Q_DATA_AT(hex_format_buffer) = {0};
static uint8_t hex_digits_end[3] CCM1Q_DATA_AT(hex_digits_end) = {0};
static int32_t sign_bit_masks_below CCM1Q_DATA_AT(sign_bit_masks_below) = 0;
static int32_t sign_bit_masks CCM1Q_DATA_AT(sign_bit_masks) = 0;
static uint8_t record_bytes_156[132] CCM1Q_DATA_AT(record_bytes_156) = {
    0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00,
    0x08, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00,
    0x40, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00,
    0x00, 0x02, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00,
    0x00, 0x10, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00,
    0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00,
    0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x10, 0x00,
    0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x80, 0x00,
    0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x04,
    0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x20,
    0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00,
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
static const void * release_version CCM1Q_DATA_AT(release_version) = ref_data_record_bytes_47;
static const void * release_date CCM1Q_DATA_AT(release_date) = ref_a14_oct1998;
static char a74_copyright198[63] CCM1Q_DATA_AT(a74_copyright198) = "@(#)7.4 Copyright 1982-1998 Software Development Systems, Inc.";
static uint8_t storage_626[5] CCM1Q_DATA_AT(storage_626) = {0};
static char text_r[4] CCM1Q_DATA_AT(text_r) = "r";
static char str_read_binary_mode[4] CCM1Q_DATA_AT(str_read_binary_mode) = "rb";
static char write_mode_text[4] CCM1Q_DATA_AT(write_mode_text) = "w";
static char text_wb[4] CCM1Q_DATA_AT(text_wb) = "wb";
static char text_a_0[4] CCM1Q_DATA_AT(text_a_0) = "a+";
static char text_ab[4] CCM1Q_DATA_AT(text_ab) = "ab";
static char text_r_0[4] CCM1Q_DATA_AT(text_r_0) = "r+";
static char text_rb[4] CCM1Q_DATA_AT(text_rb) = "r+b";
static char ccm1q_open_mode[4] CCM1Q_DATA_AT(ccm1q_open_mode) = "w+";
static char text_wb_2[4] CCM1Q_DATA_AT(text_wb_2) = "w+b";
static char text_a_1[4] CCM1Q_DATA_AT(text_a_1) = "a+";
static char text_ab_2[4] CCM1Q_DATA_AT(text_ab_2) = "a+b";
static uint32_t reset_page_length CCM1Q_DATA_AT(reset_page_length) = 1;
static uint8_t diagnostic_output_hook_depth_storage CCM1Q_DATA_AT(diagnostic_output_hook_depth_storage) = 0;
static uint8_t alignment_362[7] CCM1Q_DATA_AT(alignment_362) = {0};
static char text_s_from_software_development_sys[48] CCM1Q_DATA_AT(text_s_from_software_development_sys) = "%s from Software Development Systems, Inc.\n\n";
static const void * release_notices[7] CCM1Q_DATA_AT(release_notices) = {
    ref_a_this_tool_is_the_p, ref_a_not_be_viewed_use, ref_a_all_rights_reser,
    ref_a_waiver_of_rights, ref_copyright_line_indent, ref_a_copyright19821,
    ref_copyright_line_end,
};
static uint8_t alignment_364[4] CCM1Q_DATA_AT(alignment_364) = {0};
static uint8_t record_bytes_158[4] CCM1Q_DATA_AT(record_bytes_158) = { 0x37, 0x2e, 0x34, 0x00 };
static char text_data_14_oct_1998[12] CCM1Q_DATA_AT(text_data_14_oct_1998) = "14-Oct-1998";
static char text_this_tool_is_the_property_of_sof[76] CCM1Q_DATA_AT(text_this_tool_is_the_property_of_sof) = "This tool is the property of Software Development Systems, Inc. and may\n";
static char text_not_be_viewed_used_or_reproduce[76] CCM1Q_DATA_AT(text_not_be_viewed_used_or_reproduce) = "not be viewed, used or reproduced except under a valid written license.\n";
static char text_all_rights_reserved_copyright_n[76] CCM1Q_DATA_AT(text_all_rights_reserved_copyright_n) = "All rights reserved.  Copyright notices herein effect no publication or\n";
static char text_waiver_of_rights_under_contract_o[64] CCM1Q_DATA_AT(text_waiver_of_rights_under_contract_o) = "waiver of rights under contract or the law of trade secrets.\n";
static char copyright_line_indent[4] CCM1Q_DATA_AT(copyright_line_indent) = "\t";
static char text_copyright_1982_1998_software_dev[56] CCM1Q_DATA_AT(text_copyright_1982_1998_software_dev) = "Copyright 1982-1998 Software Development Systems, Inc.";
static char copyright_line_end[4] CCM1Q_DATA_AT(copyright_line_end) = "\n";
static char text_release_s_s[24] CCM1Q_DATA_AT(text_release_s_s) = "\n[ Release %s (%s) ]\n";
static char text_release_s[20] CCM1Q_DATA_AT(text_release_s) = "\n[ Release %s ]\n";
static char text_abcdefghijklmnopqrstuvwxyz[28] CCM1Q_DATA_AT(text_abcdefghijklmnopqrstuvwxyz) = "abcdefghijklmnopqrstuvwxyz";
static uint32_t program_path CCM1Q_DATA_AT(program_path) = 0;
static char str_path_variable[8] CCM1Q_DATA_AT(str_path_variable) = "PATH";
static char text_exe[8] CCM1Q_DATA_AT(text_exe) = ".exe";
static char derived_output_name CCM1Q_DATA_AT(derived_output_name) = 0;
static uint8_t storage_628[51] CCM1Q_DATA_AT(storage_628) = {0};
static uint8_t suppress_warnings CCM1Q_DATA_AT(suppress_warnings) = 0;
static uint8_t alignment_366[3] CCM1Q_DATA_AT(alignment_366) = {0};
static uint8_t suppress_info CCM1Q_DATA_AT(suppress_info) = 0;
static uint8_t alignment_368[3] CCM1Q_DATA_AT(alignment_368) = {0};
static uint32_t options_warning_mask CCM1Q_DATA_AT(options_warning_mask) = 0;
static uint32_t enabled_warning_classes CCM1Q_DATA_AT(enabled_warning_classes) = 0;
static int error_count_storage CCM1Q_DATA_AT(error_count_storage) = 0;
static uint32_t warning_count_storage CCM1Q_DATA_AT(warning_count_storage) = 0;
static uint32_t optional_warning_count_storage CCM1Q_DATA_AT(optional_warning_count_storage) = 0;
static uint32_t other_diagnostic_count_storage CCM1Q_DATA_AT(other_diagnostic_count_storage) = 0;
static const void * report_program_name CCM1Q_DATA_AT(report_program_name) = ref_data_storage_9;
static uint8_t show_column CCM1Q_DATA_AT(show_column) = 0;
static uint8_t alignment_370[3] CCM1Q_DATA_AT(alignment_370) = {0};
static uint32_t diagnostic_function_name_storage CCM1Q_DATA_AT(diagnostic_function_name_storage) = 0;
static SourcePositionHook source_position_hook_storage CCM1Q_DATA_AT(source_position_hook_storage) = 0;
static uint32_t resync_hook CCM1Q_DATA_AT(resync_hook) = 0;
static uint32_t fatal_exit_hook_storage CCM1Q_DATA_AT(fatal_exit_hook_storage) = 0;
static const void * alternate_diagnostic_kind_text_storage CCM1Q_DATA_AT(alternate_diagnostic_kind_text_storage) = ref_data_slot_237;
static uint32_t diagnostic_hook_active_storage CCM1Q_DATA_AT(diagnostic_hook_active_storage) = 0;
static uint8_t storage_630[8] CCM1Q_DATA_AT(storage_630) = {0};
static char text_col[4] CCM1Q_DATA_AT(text_col) = "COL";
static char text_error[8] CCM1Q_DATA_AT(text_error) = "error";
static char text_warning[8] CCM1Q_DATA_AT(text_warning) = "warning";
static char text_info[8] CCM1Q_DATA_AT(text_info) = "info";
static char text_other[8] CCM1Q_DATA_AT(text_other) = "other";
static char text_internal[12] CCM1Q_DATA_AT(text_internal) = "internal";
static char diagnostic_stream_start[4] CCM1Q_DATA_AT(diagnostic_stream_start) = "x\n";
static char diagnostic_program_name_colon[4] CCM1Q_DATA_AT(diagnostic_program_name_colon) = ":";
static char diagnostic_location_colon[4] CCM1Q_DATA_AT(diagnostic_location_colon) = ":";
static char diagnostic_prefix_separator[4] CCM1Q_DATA_AT(diagnostic_prefix_separator) = " ";
static char text_d_1[8] CCM1Q_DATA_AT(text_d_1) = "(%d)";
static char diagnostic_kind_separator[4] CCM1Q_DATA_AT(diagnostic_kind_separator) = ": ";
static char diagnostic_function_name_separator[4] CCM1Q_DATA_AT(diagnostic_function_name_separator) = ": ";
static char diagnostic_system_error_separator[4] CCM1Q_DATA_AT(diagnostic_system_error_separator) = ": ";
static char text_internal_xitfcn[20] CCM1Q_DATA_AT(text_internal_xitfcn) = ": internal: xitfcn\n";
static uint8_t temporary_prefix_ready_storage CCM1Q_DATA_AT(temporary_prefix_ready_storage) = 0;
static uint8_t alignment_372[3] CCM1Q_DATA_AT(alignment_372) = {0};
static char text_s_s_tmp[12] CCM1Q_DATA_AT(text_s_s_tmp) = "%.*s%s.tmp";
static char text_data_05_05u[8] CCM1Q_DATA_AT(text_data_05_05u) = "%05.05u";
static char text_tmp[4] CCM1Q_DATA_AT(text_tmp) = "TMP";
static char text_no_malloc_space_tmpset[28] CCM1Q_DATA_AT(text_no_malloc_space_tmpset) = "no malloc space (tmpset)\n";
static uint8_t default_temporary_directory_storage[4] CCM1Q_DATA_AT(default_temporary_directory_storage) = {0};
static char text_no_malloc_space_svtmpnm[32] CCM1Q_DATA_AT(text_no_malloc_space_svtmpnm) = "no malloc space (svtmpnm)\n";
static const void * virtual_pool_options CCM1Q_DATA_AT(virtual_pool_options) = ref_data_default_pool_options;
static uint16_t pool_disk_disabled CCM1Q_DATA_AT(pool_disk_disabled) = 1;
static uint8_t alignment_374[2] CCM1Q_DATA_AT(alignment_374) = {0};
static uint32_t minimum_pool_scale CCM1Q_DATA_AT(minimum_pool_scale) = 0;
static uint8_t alignment_376[4] CCM1Q_DATA_AT(alignment_376) = {0};
static char text_mem_config[16] CCM1Q_DATA_AT(text_mem_config) = "mem_config";
static char text_memory_configur[48] CCM1Q_DATA_AT(text_memory_configur) = "memory configuration options; these may be";
static char text_acomma_separate[48] CCM1Q_DATA_AT(text_acomma_separate) = "a comma separated list of any or all of:";
static char text_disk_yes_no_do_you[48] CCM1Q_DATA_AT(text_disk_yes_no_do_you) = "  disk=[yes|no]    do you wish to swap to disk\077";
static char text_max_memory_nuse_a[56] CCM1Q_DATA_AT(text_max_memory_nuse_a) = "  max_memory=n     use at most 'n' bytes of memory";
static char text_nmay_have_suffix[56] CCM1Q_DATA_AT(text_nmay_have_suffix) = "                   'n' may have suffix of 'K' or 'M'";
static char text_scale_minimum_ps[48] CCM1Q_DATA_AT(text_scale_minimum_ps) = "  scale_minimum=p  scale minimum memory by 'p'";
static char text_pmust_be_apower_o[44] CCM1Q_DATA_AT(text_pmust_be_apower_o) = "                   'p' must be a power of 2";
static uint16_t pool_disk_option CCM1Q_DATA_AT(pool_disk_option) = 0;
static uint8_t alignment_378[2] CCM1Q_DATA_AT(alignment_378) = {0};
static uint32_t requested_virtual_memory_limit CCM1Q_DATA_AT(requested_virtual_memory_limit) = 0;
static uint8_t alignment_380[4] CCM1Q_DATA_AT(alignment_380) = {0};

/* Memory option definitions and destination variables. */
static SdsMultiOptionEntry memory_options[4] CCM1Q_DATA_AT(memory_options) = {
    { .name = (char *)ref_text_disk, .destination = (void *)ref_pool_disk_option, .specified = (char *)0, .append_mode = (char *)0, .flags = 0x0056 },
    { .name = (char *)ref_text_max_memory, .destination = (void *)ref_requested_virtual_memory_limit, .specified = (char *)0, .append_mode = (char *)0, .flags = 0x00a0 },
    { .name = (char *)ref_text_scale_minimum, .destination = (void *)ref_minimum_pool_scale, .specified = (char *)0, .append_mode = (char *)0, .flags = 0x0022 },
    {0},
};

/* Configuration for the memory option list parser. */
static SdsMultiOptionGroup memory_option_groups[2] CCM1Q_DATA_AT(memory_option_groups) = {
    { .letter = 'M', .list_separator = ',', .entries = (SdsMultiOptionEntry *)ref_data_memory_options },
    {0},
};
static char text_option_mhas_inva[36] CCM1Q_DATA_AT(text_option_mhas_inva) = "option -M has invalid multiplier";
static char text_disk[8] CCM1Q_DATA_AT(text_disk) = "disk";
static char text_max_memory[12] CCM1Q_DATA_AT(text_max_memory) = "max_memory";
static char text_scale_minimum[16] CCM1Q_DATA_AT(text_scale_minimum) = "scale_minimum";
static char text_characters_not_allowed_after_mn[36] CCM1Q_DATA_AT(text_characters_not_allowed_after_mn) = "characters not allowed after -Mn";
static char text_scale_minimum_2[16] CCM1Q_DATA_AT(text_scale_minimum_2) = "scale_minimum";
static char text_m_s_must_be_a_power_of_2[28] CCM1Q_DATA_AT(text_m_s_must_be_a_power_of_2) = "-M %s must be a power of 2";
static char text_need_after_the_m_n[24] CCM1Q_DATA_AT(text_need_after_the_m_n) = "need ':' after the -M=n";
static char text_characters_not_allowed_after_m[36] CCM1Q_DATA_AT(text_characters_not_allowed_after_m) = "characters not allowed after -M=n:m";
static char text_m_n_m_m_must_be_a_power_of_2[32] CCM1Q_DATA_AT(text_m_n_m_m_must_be_a_power_of_2) = "-M=n:m, m must be a power of 2";
static char text_maximum_virtual_memory_is_too_lo[36] CCM1Q_DATA_AT(text_maximum_virtual_memory_is_too_lo) = "maximum virtual memory is too low";
static uint16_t target_magic CCM1Q_DATA_AT(target_magic) = 0;
static uint8_t alignment_382[2] CCM1Q_DATA_AT(alignment_382) = {0};
static uint32_t target_index_word CCM1Q_DATA_AT(target_index_word) = 0xffffffff;
static uint8_t target_family_filter CCM1Q_DATA_AT(target_family_filter) = 0;
static uint8_t alignment_384[3] CCM1Q_DATA_AT(alignment_384) = {0};
static char text_m32r[8] CCM1Q_DATA_AT(text_m32r) = "m32r";
static char text_option_c[16] CCM1Q_DATA_AT(text_option_c) = "option -%c: ";
static char text_sunknown_target_40s[28] CCM1Q_DATA_AT(text_sunknown_target_40s) = "%sunknown target '%.40s'";
static char text_m32r_0[8] CCM1Q_DATA_AT(text_m32r_0) = "m32r";
static char text_m32r_1[8] CCM1Q_DATA_AT(text_m32r_1) = "m32r";
static char text_data_0x_x_unknown_target_magic[28] CCM1Q_DATA_AT(text_data_0x_x_unknown_target_magic) = "0x%X: unknown target magic";
static char target_name_path_separator[4] CCM1Q_DATA_AT(target_name_path_separator) = "/";
static char text_m32r_2[8] CCM1Q_DATA_AT(text_m32r_2) = "m32r";
static char text_trgt_strv[12] CCM1Q_DATA_AT(text_trgt_strv) = "trgt_strv";
static char text_s_12[8] CCM1Q_DATA_AT(text_s_12) = "\"%s\"";
static char text_s_13[8] CCM1Q_DATA_AT(text_s_13) = "(%s)";
static char text_line_ld[12] CCM1Q_DATA_AT(text_line_ld) = "line %ld";
static char text_col_d[8] CCM1Q_DATA_AT(text_col_d) = " col %d";
static char line_number_zero_text[8] CCM1Q_DATA_AT(line_number_zero_text) = "    0";
static char line_number_format[8] CCM1Q_DATA_AT(line_number_format) = "%5u";
static uint8_t allow_doubled_quote_storage CCM1Q_DATA_AT(allow_doubled_quote_storage) = 0;
static uint8_t alignment_386[3] CCM1Q_DATA_AT(alignment_386) = {0};
static uint32_t decode_unicode_escape_mode CCM1Q_DATA_AT(decode_unicode_escape_mode) = 0;
static char text_data_0123456789abcdef[17] CCM1Q_DATA_AT(text_data_0123456789abcdef) = "0123456789abcdef";
static uint8_t storage_632[11] CCM1Q_DATA_AT(storage_632) = {0};
static uint32_t virtual_memory_limit CCM1Q_DATA_AT(virtual_memory_limit) = 0;
static uint32_t size CCM1Q_DATA_AT(size) = 0;
static uint8_t minimum_memory_selected CCM1Q_DATA_AT(minimum_memory_selected) = 0;
static uint8_t record_bytes_160[19] CCM1Q_DATA_AT(record_bytes_160) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static char byte_table_27 CCM1Q_DATA_AT(byte_table_27) = 0x30;
static char a123456789abcde[19] CCM1Q_DATA_AT(a123456789abcde) = "123456789ABCDEF";
static const void * pager_quit_callback[2] CCM1Q_DATA_AT(pager_quit_callback) = { ref_quit_pager_success, ref_quit_pager_failure };
static char text_m_o_r_e[16] CCM1Q_DATA_AT(text_m_o_r_e) = "... M O R E ...";
static char pager_clear_prompt_text[20] CCM1Q_DATA_AT(pager_clear_prompt_text) = "\r               \r";
static char text_return_1_line_space_1_page_5[140] CCM1Q_DATA_AT(text_return_1_line_space_1_page_5) = "<return>    1 line\n<space>     1 page\n5<space>    5 lines\n7<return>   7 lines (new page size)\nx           cancel \"more\"\nq           exit\n";
static uint32_t pager_byte_sink CCM1Q_DATA_AT(pager_byte_sink) = 0;
static uint32_t flush_stdout_hook_storage CCM1Q_DATA_AT(flush_stdout_hook_storage) = 0;
static char text_exe_0[8] CCM1Q_DATA_AT(text_exe_0) = ".exe";
static char search_path_directory_separator[4] CCM1Q_DATA_AT(search_path_directory_separator) = "/";
static uint8_t fold_path_case CCM1Q_DATA_AT(fold_path_case) = 1;
static uint8_t alignment_388[3] CCM1Q_DATA_AT(alignment_388) = {0};
static uint32_t put_stderr_char_hook_storage CCM1Q_DATA_AT(put_stderr_char_hook_storage) = 0;
static uint32_t flush_stderr_hook_storage CCM1Q_DATA_AT(flush_stderr_hook_storage) = 0;
static char text_system_error_code_d[24] CCM1Q_DATA_AT(text_system_error_code_d) = "system error code = %d\n";
static char text_s_14[4] CCM1Q_DATA_AT(text_s_14) = "%s\n";
static char text_c_null_list_element[24] CCM1Q_DATA_AT(text_c_null_list_element) = "-%c: null list element";
static char text_c_unknown_s_option[32] CCM1Q_DATA_AT(text_c_unknown_s_option) = "-%c: unknown '%s' option";
static char text_c_multiple_definitions_of_s[48] CCM1Q_DATA_AT(text_c_multiple_definitions_of_s) = "-%c: multiple definitions of '%s' not allowed";
static char text_c_no_definition_given_for_s[40] CCM1Q_DATA_AT(text_c_no_definition_given_for_s) = "-%c: no definition given for '%s'";
static char text_c_can_t_append_with_s[32] CCM1Q_DATA_AT(text_c_can_t_append_with_s) = "-%c: can't append with '%s'";
static char text_c_s_requires_a_number[32] CCM1Q_DATA_AT(text_c_s_requires_a_number) = "-%c: '%s' requires a number";
static char text_c_no_default[16] CCM1Q_DATA_AT(text_c_no_default) = "-%c: no default";
static char text_c_can_t_assign_a_value_to_s[40] CCM1Q_DATA_AT(text_c_can_t_assign_a_value_to_s) = "-%c: can't assign a value to '%s'";
static char text_c_not_in_opt_multi[24] CCM1Q_DATA_AT(text_c_not_in_opt_multi) = "-%c: not in opt_multi";
static char text_c_s_requires_a_boolean_val[40] CCM1Q_DATA_AT(text_c_s_requires_a_boolean_val) = "-%c: '%s' requires a boolean value";
static const void * option_true_spellings CCM1Q_DATA_AT(option_true_spellings) = ref_data_slot_239;
static const void * link_addresses_117[3] CCM1Q_DATA_AT(link_addresses_117) = { ref_data_slot_241, ref_a_true, ref_a_y };
static uint8_t storage_634[8] CCM1Q_DATA_AT(storage_634) = {0};
static const void * option_false_spellings CCM1Q_DATA_AT(option_false_spellings) = ref_a_off;
static const void * link_addresses_119[3] CCM1Q_DATA_AT(link_addresses_119) = { ref_a_no_0, ref_a_false, ref_a_n };
static uint8_t record_bytes_162[12] CCM1Q_DATA_AT(record_bytes_162) = { 0x00, 0x00, 0x00, 0x00, 0x6f, 0x6e, 0x00, 0x00, 0x79, 0x65, 0x73, 0x00 };
static char text_data_true[8] CCM1Q_DATA_AT(text_data_true) = "true";
static char text_y[4] CCM1Q_DATA_AT(text_y) = "y";
static char text_off[4] CCM1Q_DATA_AT(text_off) = "off";
static char text_no_0[4] CCM1Q_DATA_AT(text_no_0) = "no";
static char text_data_false[8] CCM1Q_DATA_AT(text_data_false) = "false";
static char text_n[4] CCM1Q_DATA_AT(text_n) = "n";
static uint8_t empty_option_value[4] CCM1Q_DATA_AT(empty_option_value) = {0};
static uint8_t console_hook_active CCM1Q_DATA_AT(console_hook_active) = 0;
static uint8_t alignment_390[3] CCM1Q_DATA_AT(alignment_390) = {0};
static uint32_t console_state_depth CCM1Q_DATA_AT(console_state_depth) = 0;
static uint8_t console_extended_key_pending CCM1Q_DATA_AT(console_extended_key_pending) = 0;
static uint8_t alignment_392[3] CCM1Q_DATA_AT(alignment_392) = {0};
static int32_t console_retry_ticks CCM1Q_DATA_AT(console_retry_ticks) = 15;
static uint8_t alignment_394[8] CCM1Q_DATA_AT(alignment_394) = {0};
static const void * pager_input_stream CCM1Q_DATA_AT(pager_input_stream) = ref_data_storage_11;
static uint8_t storage_636[4] CCM1Q_DATA_AT(storage_636) = {0};
static const void * link_address_217 CCM1Q_DATA_AT(link_address_217) = ref_data_storage_11;
static uint8_t record_bytes_164[20] CCM1Q_DATA_AT(record_bytes_164) = {
    0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static uint8_t debug_output_file[32] CCM1Q_DATA_AT(debug_output_file) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x02, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static uint8_t error_output_file[32] CCM1Q_DATA_AT(error_output_file) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x02, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static uint8_t storage_638[544] CCM1Q_DATA_AT(storage_638) = {0};
static uint32_t state_20 CCM1Q_DATA_AT(state_20) = 0;
static uint8_t alignment_396[12] CCM1Q_DATA_AT(alignment_396) = {0};
static const void * lib_pctype[2] CCM1Q_DATA_AT(lib_pctype) = { ref_data_slot_243, ref_data_slot_243 };
static uint8_t record_bytes_166[516] CCM1Q_DATA_AT(record_bytes_166) = {
    0x00, 0x00, 0x20, 0x00, 0x20, 0x00, 0x20, 0x00, 0x20, 0x00, 0x20, 0x00,
    0x20, 0x00, 0x20, 0x00, 0x20, 0x00, 0x20, 0x00, 0x28, 0x00, 0x28, 0x00,
    0x28, 0x00, 0x28, 0x00, 0x28, 0x00, 0x20, 0x00, 0x20, 0x00, 0x20, 0x00,
    0x20, 0x00, 0x20, 0x00, 0x20, 0x00, 0x20, 0x00, 0x20, 0x00, 0x20, 0x00,
    0x20, 0x00, 0x20, 0x00, 0x20, 0x00, 0x20, 0x00, 0x20, 0x00, 0x20, 0x00,
    0x20, 0x00, 0x20, 0x00, 0x20, 0x00, 0x48, 0x00, 0x10, 0x00, 0x10, 0x00,
    0x10, 0x00, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00,
    0x10, 0x00, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00,
    0x10, 0x00, 0x84, 0x00, 0x84, 0x00, 0x84, 0x00, 0x84, 0x00, 0x84, 0x00,
    0x84, 0x00, 0x84, 0x00, 0x84, 0x00, 0x84, 0x00, 0x84, 0x00, 0x10, 0x00,
    0x10, 0x00, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00,
    0x81, 0x00, 0x81, 0x00, 0x81, 0x00, 0x81, 0x00, 0x81, 0x00, 0x81, 0x00,
    0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00,
    0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00,
    0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00,
    0x01, 0x00, 0x01, 0x00, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00, 0x10, 0x00,
    0x10, 0x00, 0x10, 0x00, 0x82, 0x00, 0x82, 0x00, 0x82, 0x00, 0x82, 0x00,
    0x82, 0x00, 0x82, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00,
    0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00,
    0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00,
    0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x10, 0x00, 0x10, 0x00,
    0x10, 0x00, 0x10, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static int32_t lib_mb_cur_max CCM1Q_DATA_AT(lib_mb_cur_max) = 1;
static uint8_t record_bytes_168[16] CCM1Q_DATA_AT(record_bytes_168) = {
    0x2e, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static int32_t lib_errno CCM1Q_DATA_AT(lib_errno) = 0;
static int32_t crt_doserrno CCM1Q_DATA_AT(crt_doserrno) = 0;
static uint32_t state_22 CCM1Q_DATA_AT(state_22) = 0;
static uint32_t crt_os_build CCM1Q_DATA_AT(crt_os_build) = 0;
static uint32_t crt_os_version CCM1Q_DATA_AT(crt_os_version) = 0;
static uint32_t crt_os_major CCM1Q_DATA_AT(crt_os_major) = 0;
static uint32_t crt_os_minor CCM1Q_DATA_AT(crt_os_minor) = 0;
static int32_t argc CCM1Q_DATA_AT(argc) = 0;
static uint32_t argv CCM1Q_DATA_AT(argv) = 0;
static uint8_t alignment_398[4] CCM1Q_DATA_AT(alignment_398) = {0};
static uint32_t envp CCM1Q_DATA_AT(envp) = 0;
static uint32_t initial_envp CCM1Q_DATA_AT(initial_envp) = 0;
static uint32_t wide_envp CCM1Q_DATA_AT(wide_envp) = 0;
static uint8_t alignment_400[4] CCM1Q_DATA_AT(alignment_400) = {0};
static uint32_t state_24 CCM1Q_DATA_AT(state_24) = 0;
static uint8_t alignment_402[4] CCM1Q_DATA_AT(alignment_402) = {0};
static uint8_t state_26 CCM1Q_DATA_AT(state_26) = 0;
static uint8_t alignment_404[3] CCM1Q_DATA_AT(alignment_404) = {0};
static uint32_t state_28 CCM1Q_DATA_AT(state_28) = 0;
static uint32_t state_30 CCM1Q_DATA_AT(state_30) = 0;
static uint8_t alignment_406[4] CCM1Q_DATA_AT(alignment_406) = {0};
static uint8_t crt_clock_epoch[12] CCM1Q_DATA_AT(crt_clock_epoch) = {0};
static uint8_t storage_640[4] CCM1Q_DATA_AT(storage_640) = {0};
static uint32_t startup_environment_block CCM1Q_DATA_AT(startup_environment_block) = 0;
static uint8_t alignment_408[4] CCM1Q_DATA_AT(alignment_408) = {0};
static const void * crt_fatal_exit CCM1Q_DATA_AT(crt_fatal_exit) = ref_data_slot_5;
static int32_t crt_error_output_mode CCM1Q_DATA_AT(crt_error_output_mode) = 0;
static int32_t crt_application_type CCM1Q_DATA_AT(crt_application_type) = 1;
static uint32_t crt_interrupt_handler CCM1Q_DATA_AT(crt_interrupt_handler) = 0;
static uint32_t crt_break_handler CCM1Q_DATA_AT(crt_break_handler) = 0;
static uint32_t crt_abort_handler CCM1Q_DATA_AT(crt_abort_handler) = 0;
static uint32_t crt_terminate_handler CCM1Q_DATA_AT(crt_terminate_handler) = 0;
static int32_t crt_console_registered CCM1Q_DATA_AT(crt_console_registered) = 0;

/* Runtime error messages indexed by error number. */
static const char * runtime_error_messages[44] CCM1Q_DATA_AT(runtime_error_messages) = {
    ref_text_no_error,
    ref_text_operation_not_permitted,
    ref_text_no_such_file_or_directory,
    ref_text_no_such_process,
    ref_text_interrupted_function_call,
    ref_text_input_output_error,
    ref_text_no_such_device_or_address,
    ref_text_arg_list_too_long,
    ref_text_exec_format_error,
    ref_text_bad_file_descriptor,
    ref_text_no_child_processes,
    ref_text_resource_temporarily_unavailable,
    ref_text_not_enough_space,
    ref_text_permission_denied,
    ref_text_bad_address,
    ref_text_unknown_error,
    ref_text_resource_device,
    ref_text_file_exists,
    ref_text_improper_link,
    ref_text_no_such_device,
    ref_text_not_a_directory,
    ref_text_is_a_directory,
    ref_text_invalid_argument,
    ref_text_too_many_open_files_in_system,
    ref_text_too_many_open_files,
    ref_text_inappropriate_i_o_control_operat,
    ref_text_unknown_error,
    ref_text_file_too_large,
    ref_text_no_space_left_on_device,
    ref_text_invalid_seek,
    ref_text_read_only_file_system,
    ref_text_too_many_links,
    ref_text_broken_pipe,
    ref_text_domain_error,
    ref_text_result_too_large,
    ref_text_unknown_error,
    ref_text_resource_deadlock_avoided,
    ref_text_unknown_error,
    ref_text_filename_too_long,
    ref_text_no_locks_available,
    ref_text_function_not_implemented,
    ref_text_directory_not_empty,
    ref_text_illegal_byte_sequence,
    ref_text_unknown_error,
};
static uint32_t lib_sys_nerr CCM1Q_DATA_AT(lib_sys_nerr) = 0x0000002b;
static uint8_t alignment_410[4] CCM1Q_DATA_AT(alignment_410) = {0};

/* Console keys with an enhanced scan code. */
static struct extended_key_map extended_key_map[12] CCM1Q_DATA_AT(extended_key_map) = {
    { .scan_code = 0x1c, .code = { { 0x0d, 0x00 }, { 0x0d, 0x00 }, { 0x0a, 0x00 }, { 0x00, 0xa6 } } },
    { .scan_code = 0x35, .code = { { 0x2f, 0x00 }, { 0x3f, 0x00 }, { 0x00, 0x95 }, { 0x00, 0xa4 } } },
    { .scan_code = 0x47, .code = { { 0xe0, 0x47 }, { 0xe0, 0x47 }, { 0xe0, 0x77 }, { 0x00, 0x97 } } },
    { .scan_code = 0x48, .code = { { 0xe0, 0x48 }, { 0xe0, 0x48 }, { 0xe0, 0x8d }, { 0x00, 0x98 } } },
    { .scan_code = 0x49, .code = { { 0xe0, 0x49 }, { 0xe0, 0x49 }, { 0xe0, 0x86 }, { 0x00, 0x99 } } },
    { .scan_code = 0x4b, .code = { { 0xe0, 0x4b }, { 0xe0, 0x4b }, { 0xe0, 0x73 }, { 0x00, 0x9b } } },
    { .scan_code = 0x4d, .code = { { 0xe0, 0x4d }, { 0xe0, 0x4d }, { 0xe0, 0x74 }, { 0x00, 0x9d } } },
    { .scan_code = 0x4f, .code = { { 0xe0, 0x4f }, { 0xe0, 0x4f }, { 0xe0, 0x75 }, { 0x00, 0x9f } } },
    { .scan_code = 0x50, .code = { { 0xe0, 0x50 }, { 0xe0, 0x50 }, { 0xe0, 0x91 }, { 0x00, 0xa0 } } },
    { .scan_code = 0x51, .code = { { 0xe0, 0x51 }, { 0xe0, 0x51 }, { 0xe0, 0x76 }, { 0x00, 0xa1 } } },
    { .scan_code = 0x52, .code = { { 0xe0, 0x52 }, { 0xe0, 0x52 }, { 0xe0, 0x92 }, { 0x00, 0xa2 } } },
    { .scan_code = 0x53, .code = { { 0xe0, 0x53 }, { 0xe0, 0x53 }, { 0xe0, 0x93 }, { 0x00, 0xa3 } } },
};

/* Four escape-code pairs per console scan code. */
static unsigned char normal_key_map[89][4][2] CCM1Q_DATA_AT(normal_key_map) = {
    {0},
    { { 0x1b, 0x00 }, { 0x1b, 0x00 }, { 0x1b, 0x00 }, { 0x00, 0x01 } },
    { { 0x31, 0x00 }, { 0x21, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x78 } },
    { { 0x32, 0x00 }, { 0x40, 0x00 }, { 0x00, 0x03 }, { 0x00, 0x79 } },
    { { 0x33, 0x00 }, { 0x23, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x7a } },
    { { 0x34, 0x00 }, { 0x24, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x7b } },
    { { 0x35, 0x00 }, { 0x25, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x7c } },
    { { 0x36, 0x00 }, { 0x5e, 0x00 }, { 0x1e, 0x00 }, { 0x00, 0x7d } },
    { { 0x37, 0x00 }, { 0x26, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x7e } },
    { { 0x38, 0x00 }, { 0x2a, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x7f } },
    { { 0x39, 0x00 }, { 0x28, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x80 } },
    { { 0x30, 0x00 }, { 0x29, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x81 } },
    { { 0x2d, 0x00 }, { 0x5f, 0x00 }, { 0x1f, 0x00 }, { 0x00, 0x82 } },
    { { 0x3d, 0x00 }, { 0x2b, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x83 } },
    { { 0x08, 0x00 }, { 0x08, 0x00 }, { 0x7f, 0x00 }, { 0x00, 0x0e } },
    { { 0x09, 0x00 }, { 0x00, 0x0f }, { 0x00, 0x94 }, { 0x00, 0x0f } },
    { { 0x71, 0x00 }, { 0x51, 0x00 }, { 0x11, 0x00 }, { 0x00, 0x10 } },
    { { 0x77, 0x00 }, { 0x57, 0x00 }, { 0x17, 0x00 }, { 0x00, 0x11 } },
    { { 0x65, 0x00 }, { 0x45, 0x00 }, { 0x05, 0x00 }, { 0x00, 0x12 } },
    { { 0x72, 0x00 }, { 0x52, 0x00 }, { 0x12, 0x00 }, { 0x00, 0x13 } },
    { { 0x74, 0x00 }, { 0x54, 0x00 }, { 0x14, 0x00 }, { 0x00, 0x14 } },
    { { 0x79, 0x00 }, { 0x59, 0x00 }, { 0x19, 0x00 }, { 0x00, 0x15 } },
    { { 0x75, 0x00 }, { 0x55, 0x00 }, { 0x15, 0x00 }, { 0x00, 0x16 } },
    { { 0x69, 0x00 }, { 0x49, 0x00 }, { 0x09, 0x00 }, { 0x00, 0x17 } },
    { { 0x6f, 0x00 }, { 0x4f, 0x00 }, { 0x0f, 0x00 }, { 0x00, 0x18 } },
    { { 0x70, 0x00 }, { 0x50, 0x00 }, { 0x10, 0x00 }, { 0x00, 0x19 } },
    { { 0x5b, 0x00 }, { 0x7b, 0x00 }, { 0x1b, 0x00 }, { 0x00, 0x1a } },
    { { 0x5d, 0x00 }, { 0x7d, 0x00 }, { 0x1d, 0x00 }, { 0x00, 0x1b } },
    { { 0x0d, 0x00 }, { 0x0d, 0x00 }, { 0x0a, 0x00 }, { 0x00, 0x1c } },
    {0},
    { { 0x61, 0x00 }, { 0x41, 0x00 }, { 0x01, 0x00 }, { 0x00, 0x1e } },
    { { 0x73, 0x00 }, { 0x53, 0x00 }, { 0x13, 0x00 }, { 0x00, 0x1f } },
    { { 0x64, 0x00 }, { 0x44, 0x00 }, { 0x04, 0x00 }, { 0x00, 0x20 } },
    { { 0x66, 0x00 }, { 0x46, 0x00 }, { 0x06, 0x00 }, { 0x00, 0x21 } },
    { { 0x67, 0x00 }, { 0x47, 0x00 }, { 0x07, 0x00 }, { 0x00, 0x22 } },
    { { 0x68, 0x00 }, { 0x48, 0x00 }, { 0x08, 0x00 }, { 0x00, 0x23 } },
    { { 0x6a, 0x00 }, { 0x4a, 0x00 }, { 0x0a, 0x00 }, { 0x00, 0x24 } },
    { { 0x6b, 0x00 }, { 0x4b, 0x00 }, { 0x0b, 0x00 }, { 0x00, 0x25 } },
    { { 0x6c, 0x00 }, { 0x4c, 0x00 }, { 0x0c, 0x00 }, { 0x00, 0x26 } },
    { { 0x3b, 0x00 }, { 0x3a, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x27 } },
    { { 0x27, 0x00 }, { 0x22, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x28 } },
    { { 0x60, 0x00 }, { 0x7e, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x29 } },
    {0},
    { { 0x5c, 0x00 }, { 0x7c, 0x00 }, { 0x1c, 0x00 }, { 0x00, 0x00 } },
    { { 0x7a, 0x00 }, { 0x5a, 0x00 }, { 0x1a, 0x00 }, { 0x00, 0x2c } },
    { { 0x78, 0x00 }, { 0x58, 0x00 }, { 0x18, 0x00 }, { 0x00, 0x2d } },
    { { 0x63, 0x00 }, { 0x43, 0x00 }, { 0x03, 0x00 }, { 0x00, 0x2e } },
    { { 0x76, 0x00 }, { 0x56, 0x00 }, { 0x16, 0x00 }, { 0x00, 0x2f } },
    { { 0x62, 0x00 }, { 0x42, 0x00 }, { 0x02, 0x00 }, { 0x00, 0x30 } },
    { { 0x6e, 0x00 }, { 0x4e, 0x00 }, { 0x0e, 0x00 }, { 0x00, 0x31 } },
    { { 0x6d, 0x00 }, { 0x4d, 0x00 }, { 0x0d, 0x00 }, { 0x00, 0x32 } },
    { { 0x2c, 0x00 }, { 0x3c, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x33 } },
    { { 0x2e, 0x00 }, { 0x3e, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x34 } },
    { { 0x2f, 0x00 }, { 0x3f, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x35 } },
    {0},
    { { 0x2a, 0x00 }, { 0x00, 0x00 }, { 0x72, 0x00 }, { 0x00, 0x00 } },
    {0},
    { { 0x20, 0x00 }, { 0x20, 0x00 }, { 0x20, 0x00 }, { 0x20, 0x00 } },
    {0},
    { { 0x00, 0x3b }, { 0x00, 0x54 }, { 0x00, 0x5e }, { 0x00, 0x68 } },
    { { 0x00, 0x3c }, { 0x00, 0x55 }, { 0x00, 0x5f }, { 0x00, 0x69 } },
    { { 0x00, 0x3d }, { 0x00, 0x56 }, { 0x00, 0x60 }, { 0x00, 0x6a } },
    { { 0x00, 0x3e }, { 0x00, 0x57 }, { 0x00, 0x61 }, { 0x00, 0x6b } },
    { { 0x00, 0x3f }, { 0x00, 0x58 }, { 0x00, 0x62 }, { 0x00, 0x6c } },
    { { 0x00, 0x40 }, { 0x00, 0x59 }, { 0x00, 0x63 }, { 0x00, 0x6d } },
    { { 0x00, 0x41 }, { 0x00, 0x5a }, { 0x00, 0x64 }, { 0x00, 0x6e } },
    { { 0x00, 0x42 }, { 0x00, 0x5b }, { 0x00, 0x65 }, { 0x00, 0x6f } },
    { { 0x00, 0x43 }, { 0x00, 0x5c }, { 0x00, 0x66 }, { 0x00, 0x70 } },
    { { 0x00, 0x44 }, { 0x00, 0x5d }, { 0x00, 0x67 }, { 0x00, 0x71 } },
    {0},
    {0},
    { { 0x00, 0x47 }, { 0x37, 0x00 }, { 0x00, 0x77 }, { 0x00, 0x00 } },
    { { 0x00, 0x48 }, { 0x38, 0x00 }, { 0x00, 0x8d }, { 0x00, 0x00 } },
    { { 0x00, 0x49 }, { 0x39, 0x00 }, { 0x00, 0x84 }, { 0x00, 0x00 } },
    { { 0x00, 0x00 }, { 0x2d, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 } },
    { { 0x00, 0x4b }, { 0x34, 0x00 }, { 0x00, 0x73 }, { 0x00, 0x00 } },
    { { 0x00, 0x00 }, { 0x35, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 } },
    { { 0x00, 0x4d }, { 0x36, 0x00 }, { 0x00, 0x74 }, { 0x00, 0x00 } },
    { { 0x00, 0x00 }, { 0x2b, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 } },
    { { 0x00, 0x4f }, { 0x31, 0x00 }, { 0x00, 0x75 }, { 0x00, 0x00 } },
    { { 0x00, 0x50 }, { 0x32, 0x00 }, { 0x00, 0x91 }, { 0x00, 0x00 } },
    { { 0x00, 0x51 }, { 0x33, 0x00 }, { 0x00, 0x76 }, { 0x00, 0x00 } },
    { { 0x00, 0x52 }, { 0x30, 0x00 }, { 0x00, 0x92 }, { 0x00, 0x00 } },
    { { 0x00, 0x53 }, { 0x2e, 0x00 }, { 0x00, 0x93 }, { 0x00, 0x00 } },
    {0},
    {0},
    {0},
    { { 0xe0, 0x85 }, { 0xe0, 0x87 }, { 0xe0, 0x89 }, { 0xe0, 0x8b } },
    { { 0xe0, 0x86 }, { 0xe0, 0x88 }, { 0xe0, 0x8a }, { 0xe0, 0x8c } },
};
static uint32_t console_pending_byte CCM1Q_DATA_AT(console_pending_byte) = 0xffffffff;
static uint8_t alignment_412[4] CCM1Q_DATA_AT(alignment_412) = {0};
static uint8_t multibyte_types[257] CCM1Q_DATA_AT(multibyte_types) = {0};
static uint8_t storage_642[3] CCM1Q_DATA_AT(storage_642) = {0};
static uint32_t multibyte_code_page CCM1Q_DATA_AT(multibyte_code_page) = 0;
static uint32_t multibyte_locale CCM1Q_DATA_AT(multibyte_locale) = 0;
static uint8_t alignment_414[4] CCM1Q_DATA_AT(alignment_414) = {0};
static uint32_t multibyte_lowercase CCM1Q_DATA_AT(multibyte_lowercase) = 0;
static uint16_t state_32 CCM1Q_DATA_AT(state_32) = 0;
static uint16_t state_34 CCM1Q_DATA_AT(state_34) = 0;
static uint16_t state_36 CCM1Q_DATA_AT(state_36) = 0;
static uint16_t state_38 CCM1Q_DATA_AT(state_38) = 0;
static int32_t multibyte_uses_system_page CCM1Q_DATA_AT(multibyte_uses_system_page) = 0;
static uint8_t multibyte_range_flags CCM1Q_DATA_AT(multibyte_range_flags) = 1;
static uint8_t record_bytes_170[7] CCM1Q_DATA_AT(record_bytes_170) = { 0x02, 0x04, 0x08, 0x00, 0x00, 0x00, 0x00 };
static uint8_t msvc_code_pages[240] CCM1Q_DATA_AT(msvc_code_pages) = {
    0xa4, 0x03, 0x00, 0x00, 0x60, 0x82, 0x79, 0x82, 0x21, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0xa6, 0xdf, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xa1, 0xa5, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x9f, 0xe0, 0xfc,
    0x00, 0x00, 0x00, 0x00, 0x40, 0x7e, 0x80, 0xfc, 0x00, 0x00, 0x00, 0x00,
    0xa8, 0x03, 0x00, 0x00, 0xc1, 0xa3, 0xda, 0xa3, 0x20, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0xfe, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x40, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xb5, 0x03, 0x00, 0x00, 0xc1, 0xa3, 0xda, 0xa3, 0x20, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0xfe, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x41, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xb6, 0x03, 0x00, 0x00, 0xcf, 0xa2, 0xe4, 0xa2, 0x1a, 0x00, 0xe5, 0xa2,
    0xe8, 0xa2, 0x5b, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0xfe, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x40, 0x7e, 0xa1, 0xfe, 0x00, 0x00, 0x00, 0x00,
    0x51, 0x05, 0x00, 0x00, 0x51, 0xda, 0x5e, 0xda, 0x20, 0x00, 0x5f, 0xda,
    0x6a, 0xda, 0x32, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0xd3, 0xd8, 0xde,
    0xe0, 0xf9, 0x00, 0x00, 0x31, 0x7e, 0x81, 0xfe, 0x00, 0x00, 0x00, 0x00,
};
static uint8_t storage_644[8] CCM1Q_DATA_AT(storage_644) = {0};
static const void * link_address_219 CCM1Q_DATA_AT(link_address_219) = ref_a_null;
static const void * link_address_221 CCM1Q_DATA_AT(link_address_221) = ref_a_null_0;
static uint8_t record_bytes_172[12] CCM1Q_DATA_AT(record_bytes_172) = { 0xff, 0xff, 0xff, 0xff, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static uint32_t state_40 CCM1Q_DATA_AT(state_40) = 0;
static uint8_t record_bytes_174[24] CCM1Q_DATA_AT(record_bytes_174) = {
    0x20, 0x05, 0x93, 0x19, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static uint8_t crt_exception_actions[120] CCM1Q_DATA_AT(crt_exception_actions) = {
    0x05, 0x00, 0x00, 0xc0, 0x0b, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x1d, 0x00, 0x00, 0xc0, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x96, 0x00, 0x00, 0xc0, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x8d, 0x00, 0x00, 0xc0, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x8e, 0x00, 0x00, 0xc0, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x8f, 0x00, 0x00, 0xc0, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x90, 0x00, 0x00, 0xc0, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x91, 0x00, 0x00, 0xc0, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x92, 0x00, 0x00, 0xc0, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x93, 0x00, 0x00, 0xc0, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static uint32_t crt_first_floating_action CCM1Q_DATA_AT(crt_first_floating_action) = 3;
static uint32_t crt_floating_action_count CCM1Q_DATA_AT(crt_floating_action_count) = 7;
static uint32_t crt_exception_action_count CCM1Q_DATA_AT(crt_exception_action_count) = 0x0000000a;
static int32_t crt_floating_subcode CCM1Q_DATA_AT(crt_floating_subcode) = 140;
static uint32_t crt_exception_pointers CCM1Q_DATA_AT(crt_exception_pointers) = 0;
static uint8_t alignment_416[4] CCM1Q_DATA_AT(alignment_416) = {0};
static int32_t environment_api_mode CCM1Q_DATA_AT(environment_api_mode) = 0;
static uint8_t alignment_418[4] CCM1Q_DATA_AT(alignment_418) = {0};
static int32_t value_8 CCM1Q_DATA_AT(value_8) = 2;
static const void * link_address_223 CCM1Q_DATA_AT(link_address_223) = ref_a_r6002_floating_p;
static uint8_t record_bytes_176[4] CCM1Q_DATA_AT(record_bytes_176) = { 0x08, 0x00, 0x00, 0x00 };
static const void * link_address_225 CCM1Q_DATA_AT(link_address_225) = ref_a_r6008_not_enough;
static uint8_t record_bytes_178[4] CCM1Q_DATA_AT(record_bytes_178) = { 0x09, 0x00, 0x00, 0x00 };
static const void * link_address_227 CCM1Q_DATA_AT(link_address_227) = ref_a_r6009_not_enough;
static uint8_t record_bytes_180[4] CCM1Q_DATA_AT(record_bytes_180) = { 0x0a, 0x00, 0x00, 0x00 };
static const void * link_address_229 CCM1Q_DATA_AT(link_address_229) = ref_a_abnormal_progra;
static uint8_t record_bytes_182[4] CCM1Q_DATA_AT(record_bytes_182) = { 0x10, 0x00, 0x00, 0x00 };
static const void * link_address_231 CCM1Q_DATA_AT(link_address_231) = ref_a_r6016_not_enough;
static uint8_t record_bytes_184[4] CCM1Q_DATA_AT(record_bytes_184) = { 0x11, 0x00, 0x00, 0x00 };
static const void * link_address_233 CCM1Q_DATA_AT(link_address_233) = ref_a_r6017_unexpecte;
static uint8_t record_bytes_186[4] CCM1Q_DATA_AT(record_bytes_186) = { 0x12, 0x00, 0x00, 0x00 };
static const void * link_address_235 CCM1Q_DATA_AT(link_address_235) = ref_a_r6018_unexpecte;
static uint8_t record_bytes_188[4] CCM1Q_DATA_AT(record_bytes_188) = { 0x13, 0x00, 0x00, 0x00 };
static const void * link_address_237 CCM1Q_DATA_AT(link_address_237) = ref_a_r6019_unable_to_o;
static uint8_t record_bytes_190[4] CCM1Q_DATA_AT(record_bytes_190) = { 0x18, 0x00, 0x00, 0x00 };
static const void * link_address_239 CCM1Q_DATA_AT(link_address_239) = ref_a_r6024_not_enough;
static uint8_t record_bytes_192[4] CCM1Q_DATA_AT(record_bytes_192) = { 0x19, 0x00, 0x00, 0x00 };
static const void * link_address_241 CCM1Q_DATA_AT(link_address_241) = ref_a_r6025_pure_virtu;
static uint8_t record_bytes_194[4] CCM1Q_DATA_AT(record_bytes_194) = { 0x1a, 0x00, 0x00, 0x00 };
static const void * link_address_243 CCM1Q_DATA_AT(link_address_243) = ref_a_r6026_not_enough;
static uint8_t record_bytes_196[4] CCM1Q_DATA_AT(record_bytes_196) = { 0x1b, 0x00, 0x00, 0x00 };
static const void * link_address_245 CCM1Q_DATA_AT(link_address_245) = ref_a_r6027_not_enough;
static uint8_t record_bytes_198[4] CCM1Q_DATA_AT(record_bytes_198) = { 0x78, 0x00, 0x00, 0x00 };
static const void * link_address_247 CCM1Q_DATA_AT(link_address_247) = ref_a_domain_error_0;
static uint8_t record_bytes_200[4] CCM1Q_DATA_AT(record_bytes_200) = { 0x79, 0x00, 0x00, 0x00 };
static const void * link_address_249 CCM1Q_DATA_AT(link_address_249) = ref_a_sing_error;
static uint8_t record_bytes_202[4] CCM1Q_DATA_AT(record_bytes_202) = { 0x7a, 0x00, 0x00, 0x00 };
static const void * link_address_251 CCM1Q_DATA_AT(link_address_251) = ref_a_tloss_error;
static uint8_t record_bytes_204[4] CCM1Q_DATA_AT(record_bytes_204) = { 0xfc, 0x00, 0x00, 0x00 };
static const void * link_address_253 CCM1Q_DATA_AT(link_address_253) = ref_runtime_error_line_end;
static uint8_t record_bytes_206[4] CCM1Q_DATA_AT(record_bytes_206) = { 0xff, 0x00, 0x00, 0x00 };
static const void * link_address_255 CCM1Q_DATA_AT(link_address_255) = ref_a_runtime_error;
static uint32_t crt_message_banner_callback CCM1Q_DATA_AT(crt_message_banner_callback) = 0;
static int32_t crt_new_mode CCM1Q_DATA_AT(crt_new_mode) = 0;
static uint8_t record_bytes_208[4] CCM1Q_DATA_AT(record_bytes_208) = { 0x01, 0x00, 0x00, 0x00 };
static int32_t value_10 CCM1Q_DATA_AT(value_10) = 22;
static uint8_t record_bytes_210[352] CCM1Q_DATA_AT(record_bytes_210) = {
    0x02, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00,
    0x02, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00,
    0x05, 0x00, 0x00, 0x00, 0x0d, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00,
    0x09, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00,
    0x08, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00,
    0x0c, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00,
    0x0b, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00,
    0x16, 0x00, 0x00, 0x00, 0x0d, 0x00, 0x00, 0x00, 0x16, 0x00, 0x00, 0x00,
    0x0f, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00,
    0x0d, 0x00, 0x00, 0x00, 0x11, 0x00, 0x00, 0x00, 0x12, 0x00, 0x00, 0x00,
    0x12, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x21, 0x00, 0x00, 0x00,
    0x0d, 0x00, 0x00, 0x00, 0x35, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
    0x41, 0x00, 0x00, 0x00, 0x0d, 0x00, 0x00, 0x00, 0x43, 0x00, 0x00, 0x00,
    0x02, 0x00, 0x00, 0x00, 0x50, 0x00, 0x00, 0x00, 0x11, 0x00, 0x00, 0x00,
    0x52, 0x00, 0x00, 0x00, 0x0d, 0x00, 0x00, 0x00, 0x53, 0x00, 0x00, 0x00,
    0x0d, 0x00, 0x00, 0x00, 0x57, 0x00, 0x00, 0x00, 0x16, 0x00, 0x00, 0x00,
    0x59, 0x00, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00, 0x6c, 0x00, 0x00, 0x00,
    0x0d, 0x00, 0x00, 0x00, 0x6d, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00,
    0x70, 0x00, 0x00, 0x00, 0x1c, 0x00, 0x00, 0x00, 0x72, 0x00, 0x00, 0x00,
    0x09, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x16, 0x00, 0x00, 0x00,
    0x80, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x81, 0x00, 0x00, 0x00,
    0x0a, 0x00, 0x00, 0x00, 0x82, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00,
    0x83, 0x00, 0x00, 0x00, 0x16, 0x00, 0x00, 0x00, 0x84, 0x00, 0x00, 0x00,
    0x0d, 0x00, 0x00, 0x00, 0x91, 0x00, 0x00, 0x00, 0x29, 0x00, 0x00, 0x00,
    0x9e, 0x00, 0x00, 0x00, 0x0d, 0x00, 0x00, 0x00, 0xa1, 0x00, 0x00, 0x00,
    0x02, 0x00, 0x00, 0x00, 0xa4, 0x00, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00,
    0xa7, 0x00, 0x00, 0x00, 0x0d, 0x00, 0x00, 0x00, 0xb7, 0x00, 0x00, 0x00,
    0x11, 0x00, 0x00, 0x00, 0xce, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
    0xd7, 0x00, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00, 0x18, 0x07, 0x00, 0x00,
    0x0c, 0x00, 0x00, 0x00,
};
static uint32_t h_console_input CCM1Q_DATA_AT(h_console_input) = 0xfffffffe;
static uint32_t h_object CCM1Q_DATA_AT(h_object) = 0xfffffffe;
static uint8_t storage_646[8] CCM1Q_DATA_AT(storage_646) = {0};
static uint32_t ctype_locale CCM1Q_DATA_AT(ctype_locale) = 0;
static uint8_t storage_648[12] CCM1Q_DATA_AT(storage_648) = {0};
static uint32_t locale_code_page CCM1Q_DATA_AT(locale_code_page) = 0;
static uint8_t alignment_420[4] CCM1Q_DATA_AT(alignment_420) = {0};
static const void * link_address_257 CCM1Q_DATA_AT(link_address_257) = ref_crt_fptrap;
static const void * link_addresses_121[2] CCM1Q_DATA_AT(link_addresses_121) = { ref_crt_fptrap, ref_crt_fptrap };
static const void * link_addresses_123[3] CCM1Q_DATA_AT(link_addresses_123) = { ref_crt_fptrap, ref_crt_fptrap, ref_crt_fptrap };
static uint8_t alignment_422[8] CCM1Q_DATA_AT(alignment_422) = {0};
static uint32_t state_42 CCM1Q_DATA_AT(state_42) = 0;
static uint8_t alignment_424[4] CCM1Q_DATA_AT(alignment_424) = {0};
static uint32_t value_12 CCM1Q_DATA_AT(value_12) = 0x00007080;
static uint32_t value_14 CCM1Q_DATA_AT(value_14) = 1;
static uint32_t value_16 CCM1Q_DATA_AT(value_16) = 0xfffff1f0;
static uint8_t alignment_426[4] CCM1Q_DATA_AT(alignment_426) = {0};
static uint8_t record_bytes_212[128] CCM1Q_DATA_AT(record_bytes_212) = {
    0x50, 0x53, 0x54, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x50, 0x44, 0x54, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const void * destination CCM1Q_DATA_AT(destination) = ref_data_record_bytes_49;
static const void * link_address_259 CCM1Q_DATA_AT(link_address_259) = ref_data_slot_245;
static uint32_t state_44 CCM1Q_DATA_AT(state_44) = 0;
static uint8_t alignment_428[4] CCM1Q_DATA_AT(alignment_428) = {0};
static uint32_t value_18 CCM1Q_DATA_AT(value_18) = 0xffffffff;
static uint32_t state_46 CCM1Q_DATA_AT(state_46) = 0;
static uint32_t state_48 CCM1Q_DATA_AT(state_48) = 0;
static uint8_t alignment_430[4] CCM1Q_DATA_AT(alignment_430) = {0};
static uint32_t value_20 CCM1Q_DATA_AT(value_20) = 0xffffffff;
static uint32_t state_50 CCM1Q_DATA_AT(state_50) = 0;
static uint32_t state_52 CCM1Q_DATA_AT(state_52) = 0;
static uint32_t state_54 CCM1Q_DATA_AT(state_54) = 0;
static uint32_t message_box_a CCM1Q_DATA_AT(message_box_a) = 0;
static uint32_t get_active_window CCM1Q_DATA_AT(get_active_window) = 0;
static uint32_t get_last_active_popup CCM1Q_DATA_AT(get_last_active_popup) = 0;
static uint8_t alignment_432[4] CCM1Q_DATA_AT(alignment_432) = {0};
static int32_t case_api_mode CCM1Q_DATA_AT(case_api_mode) = 0;
static uint8_t alignment_434[4] CCM1Q_DATA_AT(alignment_434) = {0};
static int32_t compare_api_mode CCM1Q_DATA_AT(compare_api_mode) = 0;
static uint8_t alignment_436[12] CCM1Q_DATA_AT(alignment_436) = {0};
static uint32_t state_56 CCM1Q_DATA_AT(state_56) = 0;
static uint8_t alignment_438[4] CCM1Q_DATA_AT(alignment_438) = {0};
static uint32_t state_58 CCM1Q_DATA_AT(state_58) = 0;
static uint32_t state_60 CCM1Q_DATA_AT(state_60) = 0;
static uint32_t state_62 CCM1Q_DATA_AT(state_62) = 0;
static uint32_t state_64 CCM1Q_DATA_AT(state_64) = 0;
static uint32_t state_66 CCM1Q_DATA_AT(state_66) = 0;
static uint32_t state_68 CCM1Q_DATA_AT(state_68) = 0;
static uint32_t state_70 CCM1Q_DATA_AT(state_70) = 0;
static uint32_t state_72 CCM1Q_DATA_AT(state_72) = 0;
static uint32_t state_74 CCM1Q_DATA_AT(state_74) = 0;
static int32_t state_76 CCM1Q_DATA_AT(state_76) = 0;
static int32_t value_22 CCM1Q_DATA_AT(value_22) = -1;
static uint8_t record_bytes_214[48] CCM1Q_DATA_AT(record_bytes_214) = {
    0x1e, 0x00, 0x00, 0x00, 0x3b, 0x00, 0x00, 0x00, 0x5a, 0x00, 0x00, 0x00,
    0x78, 0x00, 0x00, 0x00, 0x97, 0x00, 0x00, 0x00, 0xb5, 0x00, 0x00, 0x00,
    0xd4, 0x00, 0x00, 0x00, 0xf3, 0x00, 0x00, 0x00, 0x11, 0x01, 0x00, 0x00,
    0x30, 0x01, 0x00, 0x00, 0x4e, 0x01, 0x00, 0x00, 0x6d, 0x01, 0x00, 0x00,
};
static int32_t state_78 CCM1Q_DATA_AT(state_78) = 0;
static int32_t value_24 CCM1Q_DATA_AT(value_24) = -1;
static uint8_t record_bytes_216[52] CCM1Q_DATA_AT(record_bytes_216) = {
    0x1e, 0x00, 0x00, 0x00, 0x3a, 0x00, 0x00, 0x00, 0x59, 0x00, 0x00, 0x00,
    0x77, 0x00, 0x00, 0x00, 0x96, 0x00, 0x00, 0x00, 0xb4, 0x00, 0x00, 0x00,
    0xd3, 0x00, 0x00, 0x00, 0xf2, 0x00, 0x00, 0x00, 0x10, 0x01, 0x00, 0x00,
    0x2f, 0x01, 0x00, 0x00, 0x4d, 0x01, 0x00, 0x00, 0x6c, 0x01, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static int32_t cxx_deferred_qualified_lookup CCM1Q_DATA_AT(cxx_deferred_qualified_lookup) = 0;
static uint32_t cxx_deferred_receiver_type CCM1Q_DATA_AT(cxx_deferred_receiver_type) = 0;
static uint32_t cxx_deferred_access_member CCM1Q_DATA_AT(cxx_deferred_access_member) = 0;
static int32_t cxx_deferred_static_context CCM1Q_DATA_AT(cxx_deferred_static_context) = 0;
static uint32_t cxx_replaying_access_check CCM1Q_DATA_AT(cxx_replaying_access_check) = 0;
static uint32_t cxx_deferred_declaring_class CCM1Q_DATA_AT(cxx_deferred_declaring_class) = 0;
static int32_t cxx_deferred_inherited_access CCM1Q_DATA_AT(cxx_deferred_inherited_access) = 0;
static uint32_t cxx_deferred_base_path CCM1Q_DATA_AT(cxx_deferred_base_path) = 0;
static uint32_t allocation_list_head CCM1Q_DATA_AT(allocation_list_head) = 0;
static uint32_t ccm1q_cost_head CCM1Q_DATA_AT(ccm1q_cost_head) = 0;
static uint32_t allocation_list_tail CCM1Q_DATA_AT(allocation_list_tail) = 0;
static uint8_t alignment_440[4] CCM1Q_DATA_AT(alignment_440) = {0};
static uint8_t storage_650[16] CCM1Q_DATA_AT(storage_650) = {0};
static uint32_t internal_label_counter CCM1Q_DATA_AT(internal_label_counter) = 0;
static uint8_t alignment_442[4] CCM1Q_DATA_AT(alignment_442) = {0};
static uint32_t last_action_kind CCM1Q_DATA_AT(last_action_kind) = 0;
static uint32_t last_listing_line_number CCM1Q_DATA_AT(last_listing_line_number) = 0;
static uint8_t diagnostic_context_buffer CCM1Q_DATA_AT(diagnostic_context_buffer) = 0;
static uint8_t storage_652[55] CCM1Q_DATA_AT(storage_652) = {0};
static uint8_t type_text_buffer CCM1Q_DATA_AT(type_text_buffer) = 0;
static uint8_t storage_654[55] CCM1Q_DATA_AT(storage_654) = {0};
static uint32_t break_jumps CCM1Q_DATA_AT(break_jumps) = 0;
static int32_t break_block CCM1Q_DATA_AT(break_block) = 0;
static uint16_t break_scope_depth CCM1Q_DATA_AT(break_scope_depth) = 0;
static uint8_t alignment_444[6] CCM1Q_DATA_AT(alignment_444) = {0};
static uint8_t switch_case_type[8] CCM1Q_DATA_AT(switch_case_type) = {0};
static uint8_t switch_case_unsigned CCM1Q_DATA_AT(switch_case_unsigned) = 0;
static uint8_t alignment_446[3] CCM1Q_DATA_AT(alignment_446) = {0};
static int32_t switch_block CCM1Q_DATA_AT(switch_block) = 0;
static uint32_t switch_table CCM1Q_DATA_AT(switch_table) = 0;
static uint32_t switch_value CCM1Q_DATA_AT(switch_value) = 0;
static uint32_t continue_jumps CCM1Q_DATA_AT(continue_jumps) = 0;
static int32_t continue_block CCM1Q_DATA_AT(continue_block) = 0;
static uint16_t continue_scope_depth CCM1Q_DATA_AT(continue_scope_depth) = 0;
static uint8_t alignment_448[2] CCM1Q_DATA_AT(alignment_448) = {0};
static uint32_t switch_default_seen CCM1Q_DATA_AT(switch_default_seen) = 0;
static uint32_t conversion_class_test CCM1Q_DATA_AT(conversion_class_test) = 0;
static uint8_t alignment_450[4] CCM1Q_DATA_AT(alignment_450) = {0};
static uint8_t conversion_best_result_type[8] CCM1Q_DATA_AT(conversion_best_result_type) = {0};
static uint32_t unknown_formal_derivation_initialized_storage CCM1Q_DATA_AT(unknown_formal_derivation_initialized_storage) = 0;
static uint32_t conversion_kind CCM1Q_DATA_AT(conversion_kind) = 0;
static uint8_t conversion_target_type[8] CCM1Q_DATA_AT(conversion_target_type) = {0};
static uint32_t derivation_table_out CCM1Q_DATA_AT(derivation_table_out) = 0;
static uint8_t alignment_452[4] CCM1Q_DATA_AT(alignment_452) = {0};
static char *header_line_storage[ASSEMBLY_HEADER_LINE_LIMIT] CCM1Q_DATA_AT(header_line_storage) = {0};
static int32_t listing_saved_position_storage CCM1Q_DATA_AT(listing_saved_position_storage) = 0;
static uint8_t alignment_454[4] CCM1Q_DATA_AT(alignment_454) = {0};
static uint32_t physical_source_stream_storage CCM1Q_DATA_AT(physical_source_stream_storage) = 0;
static uint8_t alignment_456[4] CCM1Q_DATA_AT(alignment_456) = {0};
static int32_t source_position_stack_storage CCM1Q_DATA_AT(source_position_stack_storage) = 0;
static uint8_t alignment_458[4] CCM1Q_DATA_AT(alignment_458) = {0};
static uint8_t listing_line_cache[508] CCM1Q_DATA_AT(listing_line_cache) = {0};
static uint32_t char_constant_cursor CCM1Q_DATA_AT(char_constant_cursor) = 0;
static uint32_t recording_stream_at_unget_storage CCM1Q_DATA_AT(recording_stream_at_unget_storage) = 0;
static uint32_t char_constant_next_cell CCM1Q_DATA_AT(char_constant_next_cell) = 0;
static uint32_t previous_token_position_storage CCM1Q_DATA_AT(previous_token_position_storage) = 0;
static uint32_t replayed_token_list CCM1Q_DATA_AT(replayed_token_list) = 0;
static uint32_t saved_diagnostic_position CCM1Q_DATA_AT(saved_diagnostic_position) = 0;
static uint8_t alignment_460[4] CCM1Q_DATA_AT(alignment_460) = {0};
static ScannerKeyword *keyword_bucket_storage[KEYWORD_BUCKET_COUNT] CCM1Q_DATA_AT(keyword_bucket_storage) = {0};
static uint32_t spare_token CCM1Q_DATA_AT(spare_token) = 0;
static uint8_t alignment_462[4] CCM1Q_DATA_AT(alignment_462) = {0};
static uint8_t first_token_buffer[112] CCM1Q_DATA_AT(first_token_buffer) = {0};
static int32_t phase_start_time CCM1Q_DATA_AT(phase_start_time) = 0;
static uint8_t alignment_464[4] CCM1Q_DATA_AT(alignment_464) = {0};
static uint8_t cxx_inline_recording_stream[20] CCM1Q_DATA_AT(cxx_inline_recording_stream) = {0};
static uint32_t opcode_present CCM1Q_DATA_AT(opcode_present) = 0;
static uint8_t wanted_opcode CCM1Q_DATA_AT(wanted_opcode) = 0;
static uint8_t alignment_466[3] CCM1Q_DATA_AT(alignment_466) = {0};
static uint32_t register_mask_used CCM1Q_DATA_AT(register_mask_used) = 0;
static uint32_t wanted_register_mask CCM1Q_DATA_AT(wanted_register_mask) = 0;
static uint16_t wanted_node_flags CCM1Q_DATA_AT(wanted_node_flags) = 0;
static uint8_t alignment_468[2] CCM1Q_DATA_AT(alignment_468) = {0};
static uint32_t first_flagged_node CCM1Q_DATA_AT(first_flagged_node) = 0;
static uint32_t found_register_node CCM1Q_DATA_AT(found_register_node) = 0;
static uint32_t flagged_node_count CCM1Q_DATA_AT(flagged_node_count) = 0;
static uint32_t wanted_register_node_value CCM1Q_DATA_AT(wanted_register_node_value) = 0;
static uint32_t tree_node_count CCM1Q_DATA_AT(tree_node_count) = 0;
static uint32_t first_same_expression CCM1Q_DATA_AT(first_same_expression) = 0;
static uint32_t same_expression_target CCM1Q_DATA_AT(same_expression_target) = 0;
static uint32_t same_expression_count CCM1Q_DATA_AT(same_expression_count) = 0;
static int32_t cxx_constructor_initializer_count CCM1Q_DATA_AT(cxx_constructor_initializer_count) = 0;
static uint32_t cxx_constructor_initializer_list CCM1Q_DATA_AT(cxx_constructor_initializer_list) = 0;
static uint8_t cxx_deferred_argument_stream[20] CCM1Q_DATA_AT(cxx_deferred_argument_stream) = {0};
static uint8_t storage_656[516] CCM1Q_DATA_AT(storage_656) = {0};
static uint32_t cxx_active_class_name_buffer CCM1Q_DATA_AT(cxx_active_class_name_buffer) = 0;
static uint8_t alignment_470[4] CCM1Q_DATA_AT(alignment_470) = {0};
static int32_t cxx_lookahead_token_stream[6] CCM1Q_DATA_AT(cxx_lookahead_token_stream) = {0};
static char replay_saved_source_file[1028] CCM1Q_DATA_AT(replay_saved_source_file) = {0};
static uint32_t cxx_lookahead_name_copied CCM1Q_DATA_AT(cxx_lookahead_name_copied) = 0;
static char replay_saved_presumed_file[1032] CCM1Q_DATA_AT(replay_saved_presumed_file) = {0};
static int32_t register_grouping_key_by_class_storage CCM1Q_DATA_AT(register_grouping_key_by_class_storage) = 0;
static uint8_t storage_658[124] CCM1Q_DATA_AT(storage_658) = {0};
static uint32_t derivation_cache CCM1Q_DATA_AT(derivation_cache) = 0;
static uint8_t alignment_472[4] CCM1Q_DATA_AT(alignment_472) = {0};
static uint32_t implicit_derivations_cache CCM1Q_DATA_AT(implicit_derivations_cache) = 0;
static uint8_t storage_660[500] CCM1Q_DATA_AT(storage_660) = {0};
static uint32_t ccm1q_flow_ordinal CCM1Q_DATA_AT(ccm1q_flow_ordinal) = 0;
static uint32_t rule_mode CCM1Q_DATA_AT(rule_mode) = 0;
static uint32_t dominator_root_tail CCM1Q_DATA_AT(dominator_root_tail) = 0;
static int32_t cxx_parameter_destructor_count CCM1Q_DATA_AT(cxx_parameter_destructor_count) = 0;
static SdsSourceScopeOwner *identity_hash_buckets[SDS_IDENTITY_HASH_CAPACITY] CCM1Q_DATA_AT(identity_hash_buckets) = {0};
static uint32_t float_constants_4 CCM1Q_DATA_AT(float_constants_4) = 0;
static uint32_t float_constants_8 CCM1Q_DATA_AT(float_constants_8) = 0;
static uint32_t unreachable_first_line CCM1Q_DATA_AT(unreachable_first_line) = 0;
static int32_t unreachable_last_line CCM1Q_DATA_AT(unreachable_last_line) = 0;
static uint8_t genblk_cleared_flag CCM1Q_DATA_AT(genblk_cleared_flag) = 0;
static uint8_t alignment_474[7] CCM1Q_DATA_AT(alignment_474) = {0};
static uint32_t definition_handle_table_storage CCM1Q_DATA_AT(definition_handle_table_storage) = 0;
static uint8_t storage_662[4] CCM1Q_DATA_AT(storage_662) = {0};
static uint32_t block_handle_chunks[2] CCM1Q_DATA_AT(block_handle_chunks) = {0};
static uint32_t lifetime_handle_chunks[2] CCM1Q_DATA_AT(lifetime_handle_chunks) = {0};
static uint32_t owner_ordinal_limit_storage CCM1Q_DATA_AT(owner_ordinal_limit_storage) = 0;
static uint8_t alignment_476[4] CCM1Q_DATA_AT(alignment_476) = {0};
static uint32_t words CCM1Q_DATA_AT(words) = 0;
static uint8_t storage_664[4] CCM1Q_DATA_AT(storage_664) = {0};
static uint32_t variable_handle_chunks[2] CCM1Q_DATA_AT(variable_handle_chunks) = {0};
static uint32_t object_handle_chunks[2] CCM1Q_DATA_AT(object_handle_chunks) = {0};
static int32_t cxx_saved_member_positions CCM1Q_DATA_AT(cxx_saved_member_positions) = 0;
static uint8_t storage_666[60] CCM1Q_DATA_AT(storage_666) = {0};
static uint32_t cxx_saved_member_replay[5] CCM1Q_DATA_AT(cxx_saved_member_replay) = {0};
static uint32_t cxx_inline_method_static_record CCM1Q_DATA_AT(cxx_inline_method_static_record) = 0;
static uint32_t member_worklist_storage CCM1Q_DATA_AT(member_worklist_storage) = 0;
static uint32_t last_natural_loop_storage CCM1Q_DATA_AT(last_natural_loop_storage) = 0;
static uint8_t storage_668[4] CCM1Q_DATA_AT(storage_668) = {0};
static uint32_t mode_stack_top CCM1Q_DATA_AT(mode_stack_top) = 0;
static uint32_t name_list_head CCM1Q_DATA_AT(name_list_head) = 0;
static uint8_t current_unit_flag_storage CCM1Q_DATA_AT(current_unit_flag_storage) = 0;
static uint8_t alignment_478[3] CCM1Q_DATA_AT(alignment_478) = {0};
static uint32_t invariant_analysis_first_block_storage CCM1Q_DATA_AT(invariant_analysis_first_block_storage) = 0;
static uint8_t alignment_480[4] CCM1Q_DATA_AT(alignment_480) = {0};
static uint8_t loop_definitions_worklist_storage[8] CCM1Q_DATA_AT(loop_definitions_worklist_storage) = {0};
static uint8_t temporary_invariant_queue_storage[8] CCM1Q_DATA_AT(temporary_invariant_queue_storage) = {0};
static uint32_t membership CCM1Q_DATA_AT(membership) = 0;
static uint8_t alignment_482[4] CCM1Q_DATA_AT(alignment_482) = {0};
static uint8_t invariant_queue_storage[8] CCM1Q_DATA_AT(invariant_queue_storage) = {0};
static uint8_t list[8] CCM1Q_DATA_AT(list) = {0};
static uint32_t liveness_sweep_block_list_storage CCM1Q_DATA_AT(liveness_sweep_block_list_storage) = 0;
static uint8_t alignment_484[4] CCM1Q_DATA_AT(alignment_484) = {0};
static uint32_t alias_class_owner_sets_storage CCM1Q_DATA_AT(alias_class_owner_sets_storage) = 0;
static uint8_t storage_670[124] CCM1Q_DATA_AT(storage_670) = {0};
static uint32_t liveness_block_filter_storage CCM1Q_DATA_AT(liveness_block_filter_storage) = 0;
static uint32_t liveness_sweep_header_storage CCM1Q_DATA_AT(liveness_sweep_header_storage) = 0;
static uint8_t member_pointer_helper_function_type_storage[8] CCM1Q_DATA_AT(member_pointer_helper_function_type_storage) = {0};
static int32_t cxx_operator_new_access CCM1Q_DATA_AT(cxx_operator_new_access) = 0;
static uint32_t cxx_operator_new_candidate CCM1Q_DATA_AT(cxx_operator_new_candidate) = 0;
static uint32_t cxx_operator_new_base_path CCM1Q_DATA_AT(cxx_operator_new_base_path) = 0;
static uint32_t cxx_operator_new_lookup_result CCM1Q_DATA_AT(cxx_operator_new_lookup_result) = 0;
static uint8_t vector_delete_type_storage[8] CCM1Q_DATA_AT(vector_delete_type_storage) = {0};
static uint8_t requested_type[8] CCM1Q_DATA_AT(requested_type) = {0};
static uint8_t operator_delete_function_type_storage[8] CCM1Q_DATA_AT(operator_delete_function_type_storage) = {0};
static uint8_t cxx_operator_new_type[8] CCM1Q_DATA_AT(cxx_operator_new_type) = {0};
static uint8_t vector_new_type_storage[8] CCM1Q_DATA_AT(vector_new_type_storage) = {0};
static uint32_t current_use_context CCM1Q_DATA_AT(current_use_context) = 0;
static uint32_t rewrite_use_free_list_storage CCM1Q_DATA_AT(rewrite_use_free_list_storage) = 0;
static uint32_t cxx_operator_conversion_mask CCM1Q_DATA_AT(cxx_operator_conversion_mask) = 0;
static uint8_t cxx_selected_operator_left_rank CCM1Q_DATA_AT(cxx_selected_operator_left_rank) = 0;
static uint8_t cxx_selected_operator_right_rank CCM1Q_DATA_AT(cxx_selected_operator_right_rank) = 0;
static uint8_t alignment_486[2] CCM1Q_DATA_AT(alignment_486) = {0};
static uint32_t cxx_conversion_spelling_diagnosed CCM1Q_DATA_AT(cxx_conversion_spelling_diagnosed) = 0;
static uint8_t alignment_488[4] CCM1Q_DATA_AT(alignment_488) = {0};
static char register_substitution_suffix_buffer_storage[256] CCM1Q_DATA_AT(register_substitution_suffix_buffer_storage) = {0};
static uint8_t peep_pending_text CCM1Q_DATA_AT(peep_pending_text) = 0;
static uint8_t storage_672[255] CCM1Q_DATA_AT(storage_672) = {0};
static uint8_t peep_pending_label CCM1Q_DATA_AT(peep_pending_label) = 0;
static uint8_t storage_674[255] CCM1Q_DATA_AT(storage_674) = {0};
static char peep_input_line[256] CCM1Q_DATA_AT(peep_input_line) = {0};
static char assembler_options_buffer[52] CCM1Q_DATA_AT(assembler_options_buffer) = {0};
static uint8_t pending_increments_initialized CCM1Q_DATA_AT(pending_increments_initialized) = 0;
static uint8_t alignment_490[3] CCM1Q_DATA_AT(alignment_490) = {0};
static uint32_t pending_address_increments CCM1Q_DATA_AT(pending_address_increments) = 0;
static uint32_t pred_chunk_free_list CCM1Q_DATA_AT(pred_chunk_free_list) = 0;
static uint8_t pushed_back_token[56] CCM1Q_DATA_AT(pushed_back_token) = {0};
static uint32_t active_loop_membership_address_storage CCM1Q_DATA_AT(active_loop_membership_address_storage) = 0;
static uint32_t reaching_definitions_block_filter_storage CCM1Q_DATA_AT(reaching_definitions_block_filter_storage) = 0;
static uint32_t current_flow_block_address_storage CCM1Q_DATA_AT(current_flow_block_address_storage) = 0;
static uint8_t alignment_492[4] CCM1Q_DATA_AT(alignment_492) = {0};
static uint32_t ccm_current_node CCM1Q_DATA_AT(ccm_current_node) = 0;
static int32_t ccm_current_rule CCM1Q_DATA_AT(ccm_current_rule) = 0;
static int32_t ccm_internal_name_ids CCM1Q_DATA_AT(ccm_internal_name_ids) = 0;
static uint32_t ccm_output_state_3c CCM1Q_DATA_AT(ccm_output_state_3c) = 0;
static uint32_t ccm_output_state_40 CCM1Q_DATA_AT(ccm_output_state_40) = 0;
static uint32_t ccm_output_state_44 CCM1Q_DATA_AT(ccm_output_state_44) = 0;
static uint8_t ccm_special_temporary_selected CCM1Q_DATA_AT(ccm_special_temporary_selected) = 0;
static uint8_t alignment_494[7] CCM1Q_DATA_AT(alignment_494) = {0};
static uint8_t rputs_forward_text[2048] CCM1Q_DATA_AT(rputs_forward_text) = {0};
static uint32_t ccm_left_operand CCM1Q_DATA_AT(ccm_left_operand) = 0;
static uint8_t alignment_496[4] CCM1Q_DATA_AT(alignment_496) = {0};
static uint8_t rputs_pending CCM1Q_DATA_AT(rputs_pending) = 0;
static uint8_t storage_676[1022] CCM1Q_DATA_AT(storage_676) = {0};
static uint8_t rputs_backward_pending CCM1Q_DATA_AT(rputs_backward_pending) = 0;
static uint32_t ccm_output_cursor CCM1Q_DATA_AT(ccm_output_cursor) = 0;
static uint32_t ccm_temporary_count CCM1Q_DATA_AT(ccm_temporary_count) = 0;
static uint32_t ccm_selected_temporaries CCM1Q_DATA_AT(ccm_selected_temporaries) = 0;
static uint32_t ccm_right_operand CCM1Q_DATA_AT(ccm_right_operand) = 0;
static uint8_t alignment_498[8] CCM1Q_DATA_AT(alignment_498) = {0};
static uint8_t float_operand_text CCM1Q_DATA_AT(float_operand_text) = 0;
static char float_operand_digits[23] CCM1Q_DATA_AT(float_operand_digits) = {0};
static char rule_kind_hex_buffer_storage[24] CCM1Q_DATA_AT(rule_kind_hex_buffer_storage) = {0};
static char second_hex_text_buffer_storage[24] CCM1Q_DATA_AT(second_hex_text_buffer_storage) = {0};
static char first_hex_text_buffer_storage[24] CCM1Q_DATA_AT(first_hex_text_buffer_storage) = {0};
static char operator_hex_buffer_storage[24] CCM1Q_DATA_AT(operator_hex_buffer_storage) = {0};
static char third_hex_text_buffer_storage[24] CCM1Q_DATA_AT(third_hex_text_buffer_storage) = {0};
static uint32_t subexpression_item CCM1Q_DATA_AT(subexpression_item) = 0;
static uint8_t alignment_500[4] CCM1Q_DATA_AT(alignment_500) = {0};
static uint32_t subexpression_head CCM1Q_DATA_AT(subexpression_head) = 0;
static uint32_t subexpression_candidates CCM1Q_DATA_AT(subexpression_candidates) = 0;
static uint8_t unit_mode CCM1Q_DATA_AT(unit_mode) = 0;
static uint8_t current_mode CCM1Q_DATA_AT(current_mode) = 0;
static uint8_t pending_mode_flag CCM1Q_DATA_AT(pending_mode_flag) = 0;
static uint8_t alignment_502[5] CCM1Q_DATA_AT(alignment_502) = {0};
static uint32_t saved_register_bytes CCM1Q_DATA_AT(saved_register_bytes) = 0;
static int16_t scope_number CCM1Q_DATA_AT(scope_number) = 0;
static uint8_t alignment_504[2] CCM1Q_DATA_AT(alignment_504) = {0};
static char object_mode_stack CCM1Q_DATA_AT(object_mode_stack) = 0;
static uint8_t storage_678[63] CCM1Q_DATA_AT(storage_678) = {0};
static uint32_t object_mode_depth CCM1Q_DATA_AT(object_mode_depth) = 0;
static uint8_t alignment_506[4] CCM1Q_DATA_AT(alignment_506) = {0};
static uint8_t encoded_name_buffer CCM1Q_DATA_AT(encoded_name_buffer) = 0;
static uint8_t storage_680[855] CCM1Q_DATA_AT(storage_680) = {0};
static uint32_t scope_stack_base CCM1Q_DATA_AT(scope_stack_base) = 0;
static uint8_t object_mode CCM1Q_DATA_AT(object_mode) = 0;
static uint8_t alignment_508[3] CCM1Q_DATA_AT(alignment_508) = {0};
static int32_t encoded_name_length CCM1Q_DATA_AT(encoded_name_length) = 0;
static uint32_t tail_match_groups CCM1Q_DATA_AT(tail_match_groups) = 0;
static uint32_t tail_match_svstk CCM1Q_DATA_AT(tail_match_svstk) = 0;
static uint8_t alignment_510[4] CCM1Q_DATA_AT(alignment_510) = {0};
static uint8_t saved_warning_suppression CCM1Q_DATA_AT(saved_warning_suppression) = 0;
static uint8_t alignment_512[3] CCM1Q_DATA_AT(alignment_512) = {0};
static uint32_t cxx_virtual_call_thunk_class CCM1Q_DATA_AT(cxx_virtual_call_thunk_class) = 0;
static uint32_t cxx_saved_adjustment_expression CCM1Q_DATA_AT(cxx_saved_adjustment_expression) = 0;
static uint32_t cxx_virtual_call_thunk_member CCM1Q_DATA_AT(cxx_virtual_call_thunk_member) = 0;
static uint8_t saved_info_suppression CCM1Q_DATA_AT(saved_info_suppression) = 0;
static uint8_t alignment_514[3] CCM1Q_DATA_AT(alignment_514) = {0};
static int32_t cxx_virtual_cast_group_count CCM1Q_DATA_AT(cxx_virtual_cast_group_count) = 0;
static uint32_t cxx_deferred_token_replay CCM1Q_DATA_AT(cxx_deferred_token_replay) = 0;
static uint32_t state_80 CCM1Q_DATA_AT(state_80) = 0;
static uint32_t state_82 CCM1Q_DATA_AT(state_82) = 0;
static uint32_t state_84 CCM1Q_DATA_AT(state_84) = 0;
static uint32_t state_86 CCM1Q_DATA_AT(state_86) = 0;
static uint32_t cxx_virtual_call_classes CCM1Q_DATA_AT(cxx_virtual_call_classes) = 0;
static int32_t cxx_virtual_call_thunk_count CCM1Q_DATA_AT(cxx_virtual_call_thunk_count) = 0;
static uint32_t cxx_default_function_derivations CCM1Q_DATA_AT(cxx_default_function_derivations) = 0;
static uint32_t cxx_virtual_cast_thunk_groups CCM1Q_DATA_AT(cxx_virtual_cast_thunk_groups) = 0;
static int32_t cxx_active_thunk_original_method CCM1Q_DATA_AT(cxx_active_thunk_original_method) = 0;
static uint32_t cxx_virtual_call_symbols CCM1Q_DATA_AT(cxx_virtual_call_symbols) = 0;
static int32_t cxx_active_thunk_kind CCM1Q_DATA_AT(cxx_active_thunk_kind) = 0;
static uint32_t spill_closed_records CCM1Q_DATA_AT(spill_closed_records) = 0;
static uint32_t spill_closed_tail_storage CCM1Q_DATA_AT(spill_closed_tail_storage) = 0;
static uint8_t storage_682[16] CCM1Q_DATA_AT(storage_682) = {0};
static uint32_t spill_open_records CCM1Q_DATA_AT(spill_open_records) = 0;
static uint32_t spill_open_tail_storage CCM1Q_DATA_AT(spill_open_tail_storage) = 0;
static uint8_t storage_684[16] CCM1Q_DATA_AT(storage_684) = {0};
static uint32_t token_literal_next_cell_storage CCM1Q_DATA_AT(token_literal_next_cell_storage) = 0;
static uint32_t token_literal_cursor_storage CCM1Q_DATA_AT(token_literal_cursor_storage) = 0;
static uint8_t token_message_buffer[64] CCM1Q_DATA_AT(token_message_buffer) = {0};
static char peep_window_move_l_line[256] CCM1Q_DATA_AT(peep_window_move_l_line) = {0};
static uint32_t peep_window_state CCM1Q_DATA_AT(peep_window_state) = 0;
static uint8_t alignment_516[4] CCM1Q_DATA_AT(alignment_516) = {0};
static char peep_window_move_l_pair_line[256] CCM1Q_DATA_AT(peep_window_move_l_pair_line) = {0};
static uint8_t peep_stage_1 CCM1Q_DATA_AT(peep_stage_1) = 0;
static uint8_t storage_686[511] CCM1Q_DATA_AT(storage_686) = {0};
static uint8_t peep_stage_1_label CCM1Q_DATA_AT(peep_stage_1_label) = 0;
static uint8_t storage_688[23] CCM1Q_DATA_AT(storage_688) = {0};
static uint8_t peep_stage_2 CCM1Q_DATA_AT(peep_stage_2) = 0;
static uint8_t storage_690[511] CCM1Q_DATA_AT(storage_690) = {0};
static uint8_t peep_stage_2_label CCM1Q_DATA_AT(peep_stage_2_label) = 0;
static uint8_t storage_692[23] CCM1Q_DATA_AT(storage_692) = {0};
static uint8_t peep_stage_3 CCM1Q_DATA_AT(peep_stage_3) = 0;
static uint8_t storage_694[511] CCM1Q_DATA_AT(storage_694) = {0};
static uint8_t peep_stage_3_label CCM1Q_DATA_AT(peep_stage_3_label) = 0;
static uint8_t storage_696[23] CCM1Q_DATA_AT(storage_696) = {0};
static uint8_t peep_stage_4 CCM1Q_DATA_AT(peep_stage_4) = 0;
static uint8_t storage_698[511] CCM1Q_DATA_AT(storage_698) = {0};
static uint8_t peep_stage_4_label CCM1Q_DATA_AT(peep_stage_4_label) = 0;
static uint8_t alignment_518[23] CCM1Q_DATA_AT(alignment_518) = {0};
static uint8_t peep_stage_5 CCM1Q_DATA_AT(peep_stage_5) = 0;
static uint8_t alignment_520[511] CCM1Q_DATA_AT(alignment_520) = {0};
static uint8_t peep_stage_5_label CCM1Q_DATA_AT(peep_stage_5_label) = 0;
static uint8_t storage_700[23] CCM1Q_DATA_AT(storage_700) = {0};
static uint8_t peep_stage_6 CCM1Q_DATA_AT(peep_stage_6) = 0;
static uint8_t storage_702[511] CCM1Q_DATA_AT(storage_702) = {0};
static uint8_t peep_stage_6_label CCM1Q_DATA_AT(peep_stage_6_label) = 0;
static uint8_t storage_704[23] CCM1Q_DATA_AT(storage_704) = {0};
static uint8_t peep_stage_7 CCM1Q_DATA_AT(peep_stage_7) = 0;
static uint8_t storage_706[511] CCM1Q_DATA_AT(storage_706) = {0};
static uint8_t peep_stage_7_label CCM1Q_DATA_AT(peep_stage_7_label) = 0;
static uint8_t storage_708[23] CCM1Q_DATA_AT(storage_708) = {0};
static uint8_t peep_stage_8 CCM1Q_DATA_AT(peep_stage_8) = 0;
static uint8_t storage_710[511] CCM1Q_DATA_AT(storage_710) = {0};
static uint8_t peep_stage_8_label CCM1Q_DATA_AT(peep_stage_8_label) = 0;
static uint8_t alignment_522[23] CCM1Q_DATA_AT(alignment_522) = {0};
static char peep_window_move_w_line[256] CCM1Q_DATA_AT(peep_window_move_w_line) = {0};
static char peep_window_subq_line[256] CCM1Q_DATA_AT(peep_window_subq_line) = {0};
static uint8_t peep_stage_10 CCM1Q_DATA_AT(peep_stage_10) = 0;
static uint8_t storage_712[511] CCM1Q_DATA_AT(storage_712) = {0};
static uint8_t peep_stage_10_label CCM1Q_DATA_AT(peep_stage_10_label) = 0;
static uint8_t storage_714[23] CCM1Q_DATA_AT(storage_714) = {0};
static uint8_t peep_stage_11 CCM1Q_DATA_AT(peep_stage_11) = 0;
static uint8_t storage_716[511] CCM1Q_DATA_AT(storage_716) = {0};
static uint8_t peep_stage_11_label CCM1Q_DATA_AT(peep_stage_11_label) = 0;
static uint8_t storage_718[23] CCM1Q_DATA_AT(storage_718) = {0};
static uint8_t peep_stage_20 CCM1Q_DATA_AT(peep_stage_20) = 0;
static uint8_t storage_720[511] CCM1Q_DATA_AT(storage_720) = {0};
static uint8_t peep_stage_20_label CCM1Q_DATA_AT(peep_stage_20_label) = 0;
static uint8_t storage_722[19] CCM1Q_DATA_AT(storage_722) = {0};
static uint32_t reuse_free_entries CCM1Q_DATA_AT(reuse_free_entries) = 0;
static uint32_t reuse_entries CCM1Q_DATA_AT(reuse_entries) = 0;
static uint32_t compare_saw_volatile CCM1Q_DATA_AT(compare_saw_volatile) = 0;
static char integer_kind_storage[CCM1Q_TYPE_KIND_COUNT] CCM1Q_DATA_AT(integer_kind_storage) = {0};
static uint8_t alignment_524[64] CCM1Q_DATA_AT(alignment_524) = {0};
static int32_t poll_hook_argument CCM1Q_DATA_AT(poll_hook_argument) = 0;
static uint32_t poll_hook_pending CCM1Q_DATA_AT(poll_hook_pending) = 0;
static uint8_t poll_hook_immediate CCM1Q_DATA_AT(poll_hook_immediate) = 0;
static uint8_t alignment_526[3] CCM1Q_DATA_AT(alignment_526) = {0};
static uint32_t poll_hook CCM1Q_DATA_AT(poll_hook) = 0;
static uint32_t allocated_bytes CCM1Q_DATA_AT(allocated_bytes) = 0;
static uint8_t alignment_528[4] CCM1Q_DATA_AT(alignment_528) = {0};
static uint32_t power_out_of_range CCM1Q_DATA_AT(power_out_of_range) = 0;
static uint32_t power_inexact CCM1Q_DATA_AT(power_inexact) = 0;
static uint32_t power_value CCM1Q_DATA_AT(power_value) = 0;
static uint32_t power_exponent CCM1Q_DATA_AT(power_exponent) = 0;
static uint32_t page_length CCM1Q_DATA_AT(page_length) = 0;
static uint32_t page_lines_remaining CCM1Q_DATA_AT(page_lines_remaining) = 0;
static uint32_t program_base_offset CCM1Q_DATA_AT(program_base_offset) = 0;
static uint8_t alignment_530[4] CCM1Q_DATA_AT(alignment_530) = {0};
static uint8_t found_program_path CCM1Q_DATA_AT(found_program_path) = 0;
static uint8_t storage_724[1031] CCM1Q_DATA_AT(storage_724) = {0};
static char joined_path_buffer_storage[1032] CCM1Q_DATA_AT(joined_path_buffer_storage) = {0};
static char temporary_basename_storage[16] CCM1Q_DATA_AT(temporary_basename_storage) = {0};
static char temporary_process_digits_storage[8] CCM1Q_DATA_AT(temporary_process_digits_storage) = {0};
static uint32_t destination_2 CCM1Q_DATA_AT(destination_2) = 0;
static uint8_t alignment_532[4] CCM1Q_DATA_AT(alignment_532) = {0};
static uint32_t target_parts CCM1Q_DATA_AT(target_parts) = 0;
static uint8_t storage_726[28] CCM1Q_DATA_AT(storage_726) = {0};
static uint8_t target_name_buffer CCM1Q_DATA_AT(target_name_buffer) = 0;
static uint8_t storage_728[79] CCM1Q_DATA_AT(storage_728) = {0};
static uint32_t string_char_value_storage CCM1Q_DATA_AT(string_char_value_storage) = 0;
static uint8_t string_char_state CCM1Q_DATA_AT(string_char_state) = 0;
static uint8_t alignment_534[3] CCM1Q_DATA_AT(alignment_534) = {0};
static uint8_t console_interrupted CCM1Q_DATA_AT(console_interrupted) = 0;
static uint8_t alignment_536[3] CCM1Q_DATA_AT(alignment_536) = {0};
static uint8_t console_read_can_fail CCM1Q_DATA_AT(console_read_can_fail) = 0;
static uint8_t alignment_538[3] CCM1Q_DATA_AT(alignment_538) = {0};
static int32_t saved_console_read_modes_storage CCM1Q_DATA_AT(saved_console_read_modes_storage) = 0;
static char saved_console_hook_flags_storage CCM1Q_DATA_AT(saved_console_hook_flags_storage) = 0;
static uint8_t alignment_540[19] CCM1Q_DATA_AT(alignment_540) = {0};
static uint32_t previous_console_hook CCM1Q_DATA_AT(previous_console_hook) = 0;
static uint8_t alignment_542[4] CCM1Q_DATA_AT(alignment_542) = {0};
static uint8_t console_time_sample[12] CCM1Q_DATA_AT(console_time_sample) = {0};
static uint8_t storage_730[4] CCM1Q_DATA_AT(storage_730) = {0};
static uint8_t command[260] CCM1Q_DATA_AT(command) = {0};
static uint32_t block CCM1Q_DATA_AT(block) = 0;
static uint32_t lp_find_file_data CCM1Q_DATA_AT(lp_find_file_data) = 0;
static uint32_t h_find_file CCM1Q_DATA_AT(h_find_file) = 0;
static uint32_t runtime_list_tail_address_storage CCM1Q_DATA_AT(runtime_list_tail_address_storage) = 0;
static uint32_t crt_new_handler CCM1Q_DATA_AT(crt_new_handler) = 0;
static uint32_t state_88 CCM1Q_DATA_AT(state_88) = 0;
static uint8_t alignment_544[4] CCM1Q_DATA_AT(alignment_544) = {0};
static uint8_t time_zone_information[172] CCM1Q_DATA_AT(time_zone_information) = {0};
static int32_t cxx_anonymous_member_path_count CCM1Q_DATA_AT(cxx_anonymous_member_path_count) = 0;
static uint32_t cxx_anonymous_member_paths CCM1Q_DATA_AT(cxx_anonymous_member_paths) = 0;
static uint32_t last_declared_tag CCM1Q_DATA_AT(last_declared_tag) = 0;
static uint32_t identifier_pending CCM1Q_DATA_AT(identifier_pending) = 0;
static uint32_t cxx_declaration_seen CCM1Q_DATA_AT(cxx_declaration_seen) = 0;
static uint32_t cxx_class_flags CCM1Q_DATA_AT(cxx_class_flags) = 0;
static uint8_t alignment_546[4] CCM1Q_DATA_AT(alignment_546) = {0};
static uint8_t cxx_access_scope_names[68] CCM1Q_DATA_AT(cxx_access_scope_names) = {0};
static uint32_t specifiers_declared_tag CCM1Q_DATA_AT(specifiers_declared_tag) = 0;
static int32_t cxx_access_scope_kind CCM1Q_DATA_AT(cxx_access_scope_kind) = 0;
static uint32_t cxx_access_symbol CCM1Q_DATA_AT(cxx_access_symbol) = 0;
static uint32_t cxx_access_scope_found CCM1Q_DATA_AT(cxx_access_scope_found) = 0;
static uint32_t char_type_class CCM1Q_DATA_AT(char_type_class) = 0;
static uint32_t shift_count_type_class CCM1Q_DATA_AT(shift_count_type_class) = 0;
static uint32_t clone_dependency_mask CCM1Q_DATA_AT(clone_dependency_mask) = 0;
static uint8_t crunching_stack_pop CCM1Q_DATA_AT(crunching_stack_pop) = 0;
static uint8_t clone_memory_class CCM1Q_DATA_AT(clone_memory_class) = 0;
static uint8_t peep_label_dangling CCM1Q_DATA_AT(peep_label_dangling) = 0;
static uint8_t alignment_548[1] CCM1Q_DATA_AT(alignment_548) = {0};
static uint32_t cxx_static_destructor_list CCM1Q_DATA_AT(cxx_static_destructor_list) = 0;
static uint32_t cxx_static_constructor_list CCM1Q_DATA_AT(cxx_static_constructor_list) = 0;
static uint32_t cxx_deferred_definitions CCM1Q_DATA_AT(cxx_deferred_definitions) = 0;
static uint32_t cxx_referenced_static_functions CCM1Q_DATA_AT(cxx_referenced_static_functions) = 0;
static uint32_t cxx_static_initializers CCM1Q_DATA_AT(cxx_static_initializers) = 0;
static uint32_t cxx_deferred_virtual_thunks CCM1Q_DATA_AT(cxx_deferred_virtual_thunks) = 0;
static uint32_t reserved_registers CCM1Q_DATA_AT(reserved_registers) = 0;
static uint32_t frame_link_bytes CCM1Q_DATA_AT(frame_link_bytes) = 0;
static uint8_t alignment_550[12] CCM1Q_DATA_AT(alignment_550) = {0};
static uint32_t register_mask_storage[TARGET_REGISTER_COUNT] CCM1Q_DATA_AT(register_mask_storage) = {0};
static uint8_t storage_732[160] CCM1Q_DATA_AT(storage_732) = {0};
static int16_t register_type_class_masks CCM1Q_DATA_AT(register_type_class_masks) = 0;
static uint16_t state_90 CCM1Q_DATA_AT(state_90) = 0;
static uint16_t state_92 CCM1Q_DATA_AT(state_92) = 0;
static uint16_t state_94 CCM1Q_DATA_AT(state_94) = 0;
static uint16_t state_96 CCM1Q_DATA_AT(state_96) = 0;
static uint16_t state_98 CCM1Q_DATA_AT(state_98) = 0;
static uint16_t state_100 CCM1Q_DATA_AT(state_100) = 0;
static uint16_t state_102 CCM1Q_DATA_AT(state_102) = 0;
static uint16_t state_104 CCM1Q_DATA_AT(state_104) = 0;
static uint16_t state_106 CCM1Q_DATA_AT(state_106) = 0;
static uint16_t state_108 CCM1Q_DATA_AT(state_108) = 0;
static uint16_t state_110 CCM1Q_DATA_AT(state_110) = 0;
static uint16_t state_112 CCM1Q_DATA_AT(state_112) = 0;
static uint16_t state_114 CCM1Q_DATA_AT(state_114) = 0;
static uint16_t state_116 CCM1Q_DATA_AT(state_116) = 0;
static uint16_t state_118 CCM1Q_DATA_AT(state_118) = 0;
static uint16_t state_120 CCM1Q_DATA_AT(state_120) = 0;
static uint16_t state_122 CCM1Q_DATA_AT(state_122) = 0;
static uint16_t state_124 CCM1Q_DATA_AT(state_124) = 0;
static uint16_t state_126 CCM1Q_DATA_AT(state_126) = 0;
static uint16_t state_128 CCM1Q_DATA_AT(state_128) = 0;
static uint16_t state_130 CCM1Q_DATA_AT(state_130) = 0;
static uint16_t state_132 CCM1Q_DATA_AT(state_132) = 0;
static uint16_t state_134 CCM1Q_DATA_AT(state_134) = 0;
static uint8_t storage_734[80] CCM1Q_DATA_AT(storage_734) = {0};
static int32_t register_rules CCM1Q_DATA_AT(register_rules) = 0;
static uint8_t register_rules_1[296] CCM1Q_DATA_AT(register_rules_1) = {0};
static uint32_t stack_pointer_register CCM1Q_DATA_AT(stack_pointer_register) = 0;
static uint8_t storage_736[44] CCM1Q_DATA_AT(storage_736) = {0};
static uint32_t third_frame_register CCM1Q_DATA_AT(third_frame_register) = 0;
static uint8_t alignment_552[16] CCM1Q_DATA_AT(alignment_552) = {0};
static uint32_t scratch_registers CCM1Q_DATA_AT(scratch_registers) = 0;
static uint32_t formal_area_bias CCM1Q_DATA_AT(formal_area_bias) = 0;
static uint32_t interrupt_saved_registers CCM1Q_DATA_AT(interrupt_saved_registers) = 0;
static uint32_t ccm_internal_stack_adjustment CCM1Q_DATA_AT(ccm_internal_stack_adjustment) = 0;
static uint32_t condition_never_code CCM1Q_DATA_AT(condition_never_code) = 0;
static uint8_t alignment_554[12] CCM1Q_DATA_AT(alignment_554) = {0};
static uint8_t frame_pointer_node[28] CCM1Q_DATA_AT(frame_pointer_node) = {0};
static uint32_t frame_register CCM1Q_DATA_AT(frame_register) = 0;
static uint8_t storage_738[16] CCM1Q_DATA_AT(storage_738) = {0};
static uint32_t function_alignment CCM1Q_DATA_AT(function_alignment) = 0;
static uint8_t alignment_556[12] CCM1Q_DATA_AT(alignment_556) = {0};
static uint8_t second_frame_base_node[28] CCM1Q_DATA_AT(second_frame_base_node) = {0};
static uint32_t second_frame_register CCM1Q_DATA_AT(second_frame_register) = 0;
static uint8_t storage_740[16] CCM1Q_DATA_AT(storage_740) = {0};
static int32_t stack_alignment CCM1Q_DATA_AT(stack_alignment) = 0;
static int32_t branch_always_code CCM1Q_DATA_AT(branch_always_code) = 0;
static uint32_t tail_merged_flag CCM1Q_DATA_AT(tail_merged_flag) = 0;
static uint32_t internal_symbol_tail CCM1Q_DATA_AT(internal_symbol_tail) = 0;
static int32_t identifier_buckets CCM1Q_DATA_AT(identifier_buckets) = 0;
static uint8_t storage_742[1020] CCM1Q_DATA_AT(storage_742) = {0};
static uint32_t register_mask_flagged CCM1Q_DATA_AT(register_mask_flagged) = 0;
static uint32_t scope_stack_top CCM1Q_DATA_AT(scope_stack_top) = 0;
static uint32_t internal_symbol_head CCM1Q_DATA_AT(internal_symbol_head) = 0;
static uint32_t cxx_class_pending_names CCM1Q_DATA_AT(cxx_class_pending_names) = 0;
static uint8_t cxx_class_depth[68] CCM1Q_DATA_AT(cxx_class_depth) = {0};
static uint32_t cxx_current_class CCM1Q_DATA_AT(cxx_current_class) = 0;
static uint32_t cxx_base_classes CCM1Q_DATA_AT(cxx_base_classes) = 0;
static uint32_t member_access_current CCM1Q_DATA_AT(member_access_current) = 0;
static uint32_t cxx_base_flags CCM1Q_DATA_AT(cxx_base_flags) = 0;
static uint32_t cxx_destructor_seen CCM1Q_DATA_AT(cxx_destructor_seen) = 0;
static uint32_t cxx_pending_names CCM1Q_DATA_AT(cxx_pending_names) = 0;
static uint32_t cxx_pending_names_count CCM1Q_DATA_AT(cxx_pending_names_count) = 0;
static uint32_t cxx_class_scopes CCM1Q_DATA_AT(cxx_class_scopes) = 0;
static uint8_t storage_744[60] CCM1Q_DATA_AT(storage_744) = {0};
static uint8_t member_storage_class CCM1Q_DATA_AT(member_storage_class) = 0;
static uint8_t alignment_558[3] CCM1Q_DATA_AT(alignment_558) = {0};
static uint32_t emitted_stack_pop_bytes CCM1Q_DATA_AT(emitted_stack_pop_bytes) = 0;
static uint8_t alignment_560[8] CCM1Q_DATA_AT(alignment_560) = {0};
static int32_t pending_stack_pop_bytes CCM1Q_DATA_AT(pending_stack_pop_bytes) = 0;
static int32_t stack_pop_region_begin CCM1Q_DATA_AT(stack_pop_region_begin) = 0;
static int32_t stack_pop_region_end CCM1Q_DATA_AT(stack_pop_region_end) = 0;
static uint32_t requested_stack_pop_bytes CCM1Q_DATA_AT(requested_stack_pop_bytes) = 0;
static uint32_t duplicate_expression_detected_storage CCM1Q_DATA_AT(duplicate_expression_detected_storage) = 0;
static uint8_t alignment_562[4] CCM1Q_DATA_AT(alignment_562) = {0};
static uint8_t ccm_right_header[8] CCM1Q_DATA_AT(ccm_right_header) = {0};
static uint32_t ccm_fragment_x CCM1Q_DATA_AT(ccm_fragment_x) = 0;
static uint32_t ccm_fragment_y CCM1Q_DATA_AT(ccm_fragment_y) = 0;
static uint8_t ccm_left_header[8] CCM1Q_DATA_AT(ccm_left_header) = {0};
static uint8_t use_special_temporary_mode CCM1Q_DATA_AT(use_special_temporary_mode) = 0;
static uint8_t alignment_564[15] CCM1Q_DATA_AT(alignment_564) = {0};
static uint8_t ccm_output_storage CCM1Q_DATA_AT(ccm_output_storage) = 0;
static uint8_t storage_746[1023] CCM1Q_DATA_AT(storage_746) = {0};
static uint32_t ccm_condition_text CCM1Q_DATA_AT(ccm_condition_text) = 0;
static uint8_t ccm_drop_left_fragment CCM1Q_DATA_AT(ccm_drop_left_fragment) = 0;
static uint8_t alignment_566[3] CCM1Q_DATA_AT(alignment_566) = {0};
static uint32_t ccm_fragment_z CCM1Q_DATA_AT(ccm_fragment_z) = 0;
static char *token_text_cursor_storage CCM1Q_DATA_AT(token_text_cursor_storage) = 0;
static int32_t token_text_room_storage CCM1Q_DATA_AT(token_text_room_storage) = 0;
static SdsScannedTokenText *current_token_storage CCM1Q_DATA_AT(current_token_storage) = 0;
static uint32_t last_token_text_cell CCM1Q_DATA_AT(last_token_text_cell) = 0;
static uint8_t alignment_568[4] CCM1Q_DATA_AT(alignment_568) = {0};
static uint8_t storage_748[4] CCM1Q_DATA_AT(storage_748) = {0};
static char token_spill_buffer_storage[252] CCM1Q_DATA_AT(token_spill_buffer_storage) = {0};
static uint32_t using_token_spill_buffer_storage CCM1Q_DATA_AT(using_token_spill_buffer_storage) = 0;
static uint32_t cxx_default_argument_scope_markers CCM1Q_DATA_AT(cxx_default_argument_scope_markers) = 0;
static int32_t default_argument_count CCM1Q_DATA_AT(default_argument_count) = 0;
static uint8_t in_parameter_list CCM1Q_DATA_AT(in_parameter_list) = 0;
static uint8_t alignment_570[3] CCM1Q_DATA_AT(alignment_570) = {0};
static uint32_t cxx_default_argument_fragments CCM1Q_DATA_AT(cxx_default_argument_fragments) = 0;
static uint8_t alignment_572[12] CCM1Q_DATA_AT(alignment_572) = {0};
static SdsInstructionRule **parent_rule_storage[EXPRESSION_OPCODE_COUNT] CCM1Q_DATA_AT(parent_rule_storage) = {0};
static uint8_t parent_rule_alignment[8] CCM1Q_DATA_AT(parent_rule_alignment) = {0};
static SdsTargetProfile current_target_storage CCM1Q_DATA_AT(current_target_storage) = {0};
static int32_t register_shift_map CCM1Q_DATA_AT(register_shift_map) = 0;
static uint8_t storage_750[92] CCM1Q_DATA_AT(storage_750) = {0};
static int32_t condition_code_map CCM1Q_DATA_AT(condition_code_map) = 0;
static uint32_t condition_inverse_1 CCM1Q_DATA_AT(condition_inverse_1) = 0;
static uint32_t condition_inverse_2 CCM1Q_DATA_AT(condition_inverse_2) = 0;
static uint32_t condition_inverse_3 CCM1Q_DATA_AT(condition_inverse_3) = 0;
static uint32_t condition_inverse_4 CCM1Q_DATA_AT(condition_inverse_4) = 0;
static uint32_t condition_inverse_5 CCM1Q_DATA_AT(condition_inverse_5) = 0;
static uint32_t condition_inverse_6 CCM1Q_DATA_AT(condition_inverse_6) = 0;
static uint32_t condition_inverse_7 CCM1Q_DATA_AT(condition_inverse_7) = 0;
static uint32_t condition_inverse_8 CCM1Q_DATA_AT(condition_inverse_8) = 0;
static uint32_t condition_inverse_9 CCM1Q_DATA_AT(condition_inverse_9) = 0;
static uint32_t condition_inverse_10 CCM1Q_DATA_AT(condition_inverse_10) = 0;
static uint32_t condition_inverse_11 CCM1Q_DATA_AT(condition_inverse_11) = 0;
static uint32_t condition_inverse_12 CCM1Q_DATA_AT(condition_inverse_12) = 0;
static uint32_t condition_inverse_13 CCM1Q_DATA_AT(condition_inverse_13) = 0;
static uint32_t condition_inverse_14 CCM1Q_DATA_AT(condition_inverse_14) = 0;
static uint32_t condition_inverse_15 CCM1Q_DATA_AT(condition_inverse_15) = 0;
static uint32_t condition_inverse_16 CCM1Q_DATA_AT(condition_inverse_16) = 0;
static uint32_t condition_inverse_17 CCM1Q_DATA_AT(condition_inverse_17) = 0;
static uint32_t condition_inverse_18 CCM1Q_DATA_AT(condition_inverse_18) = 0;
static uint32_t condition_inverse_19 CCM1Q_DATA_AT(condition_inverse_19) = 0;
static uint32_t condition_inverse_20 CCM1Q_DATA_AT(condition_inverse_20) = 0;
static uint32_t condition_inverse_21 CCM1Q_DATA_AT(condition_inverse_21) = 0;
static uint32_t condition_inverse_22 CCM1Q_DATA_AT(condition_inverse_22) = 0;
static uint8_t drop_region_open CCM1Q_DATA_AT(drop_region_open) = 0;
static uint8_t alignment_574[3] CCM1Q_DATA_AT(alignment_574) = {0};
static uint32_t cxx_suppress_lifetime_inlining CCM1Q_DATA_AT(cxx_suppress_lifetime_inlining) = 0;
static uint8_t alignment_576[12] CCM1Q_DATA_AT(alignment_576) = {0};
static int16_t opcode_register_operations[EXPRESSION_OPCODE_COUNT] CCM1Q_DATA_AT(opcode_register_operations) = {0};
static uint32_t alignment_floor CCM1Q_DATA_AT(alignment_floor) = 0;
static uint8_t alignment_578[8] CCM1Q_DATA_AT(alignment_578) = {0};
static char opcode_class_flags[EXPRESSION_OPCODE_COUNT] CCM1Q_DATA_AT(opcode_class_flags) = {0};
static uint8_t opcode_class_alignment[2] CCM1Q_DATA_AT(opcode_class_alignment) = {0};
static uint32_t current_section CCM1Q_DATA_AT(current_section) = 0;
static uint32_t last_statement_symbol CCM1Q_DATA_AT(last_statement_symbol) = 0;
static uint32_t alignment_ceiling CCM1Q_DATA_AT(alignment_ceiling) = 0;
static uint32_t loop_roots CCM1Q_DATA_AT(loop_roots) = 0;
static uint32_t cxx_inline_scope_markers CCM1Q_DATA_AT(cxx_inline_scope_markers) = 0;
static uint32_t cxx_inline_fragments CCM1Q_DATA_AT(cxx_inline_fragments) = 0;
static int32_t cxx_saved_inline_count CCM1Q_DATA_AT(cxx_saved_inline_count) = 0;
static uint32_t cxx_inline_owner_records CCM1Q_DATA_AT(cxx_inline_owner_records) = 0;
static uint32_t initializer_pending_count CCM1Q_DATA_AT(initializer_pending_count) = 0;
static uint32_t initializer_not_file_scope CCM1Q_DATA_AT(initializer_not_file_scope) = 0;
static uint32_t initializer_offset CCM1Q_DATA_AT(initializer_offset) = 0;
static uint32_t initializer_symbol CCM1Q_DATA_AT(initializer_symbol) = 0;
static uint32_t initializer_has_code CCM1Q_DATA_AT(initializer_has_code) = 0;
static uint32_t initializer_space_kind CCM1Q_DATA_AT(initializer_space_kind) = 0;
static uint32_t block_set_bits CCM1Q_DATA_AT(block_set_bits) = 0;
static uint32_t membership_set_bits CCM1Q_DATA_AT(membership_set_bits) = 0;
static uint32_t definition_count CCM1Q_DATA_AT(definition_count) = 0;
static uint32_t statement_count CCM1Q_DATA_AT(statement_count) = 0;
static uint32_t membership_count CCM1Q_DATA_AT(membership_count) = 0;
static uint32_t scope_owner_list CCM1Q_DATA_AT(scope_owner_list) = 0;
static uint32_t lifetime_ordinal_count_storage CCM1Q_DATA_AT(lifetime_ordinal_count_storage) = 0;
static uint32_t alias_definition_index_limit_storage CCM1Q_DATA_AT(alias_definition_index_limit_storage) = 0;
static int32_t block_ordinal_count CCM1Q_DATA_AT(block_ordinal_count) = 0;
static uint32_t owner_ordinal_count CCM1Q_DATA_AT(owner_ordinal_count) = 0;
static uint32_t definition_set_bits CCM1Q_DATA_AT(definition_set_bits) = 0;
static uint32_t ccm1q_index_chunks CCM1Q_DATA_AT(ccm1q_index_chunks) = 0;
static uint32_t current_block CCM1Q_DATA_AT(current_block) = 0;
static uint32_t unit_block CCM1Q_DATA_AT(unit_block) = 0;
static uint32_t function_call_count CCM1Q_DATA_AT(function_call_count) = 0;
static uint8_t alignment_580[8] CCM1Q_DATA_AT(alignment_580) = {0};
static uint8_t return_type[8] CCM1Q_DATA_AT(return_type) = {0};
static uint32_t return_rule CCM1Q_DATA_AT(return_rule) = 0;
static uint32_t return_in_memory CCM1Q_DATA_AT(return_in_memory) = 0;
static uint8_t returns_void CCM1Q_DATA_AT(returns_void) = 0;
static uint8_t returns_plain_int CCM1Q_DATA_AT(returns_plain_int) = 0;
static uint8_t alignment_582[2] CCM1Q_DATA_AT(alignment_582) = {0};
static uint32_t frame_temporary_bytes CCM1Q_DATA_AT(frame_temporary_bytes) = 0;
static uint32_t return_location CCM1Q_DATA_AT(return_location) = 0;
static uint32_t ccm_adjusted_negative_constant CCM1Q_DATA_AT(ccm_adjusted_negative_constant) = 0;
static uint8_t shift_registers CCM1Q_DATA_AT(shift_registers) = 0;
static uint8_t frame_pointer_mode CCM1Q_DATA_AT(frame_pointer_mode) = 0;
static uint8_t alignment_584[2] CCM1Q_DATA_AT(alignment_584) = {0};
static uint32_t cxx_static_objects CCM1Q_DATA_AT(cxx_static_objects) = 0;
static uint32_t current_function_symbol CCM1Q_DATA_AT(current_function_symbol) = 0;
static uint32_t return_label CCM1Q_DATA_AT(return_label) = 0;
static uint8_t function_type[8] CCM1Q_DATA_AT(function_type) = {0};
static uint32_t stack_directive_emitted CCM1Q_DATA_AT(stack_directive_emitted) = 0;
static uint32_t frame_object_bytes CCM1Q_DATA_AT(frame_object_bytes) = 0;
static uint8_t temporaries_closed CCM1Q_DATA_AT(temporaries_closed) = 0;
static uint8_t no_effect_reported CCM1Q_DATA_AT(no_effect_reported) = 0;
static uint8_t alignment_586[2] CCM1Q_DATA_AT(alignment_586) = {0};
static uint32_t cxx_call_object CCM1Q_DATA_AT(cxx_call_object) = 0;
static uint32_t cxx_call_object_flags CCM1Q_DATA_AT(cxx_call_object_flags) = 0;
static uint32_t symbol_use_limit_message CCM1Q_DATA_AT(symbol_use_limit_message) = 0;
static uint32_t symbol_use_limit_active CCM1Q_DATA_AT(symbol_use_limit_active) = 0;
static uint16_t symbol_use_limit_position CCM1Q_DATA_AT(symbol_use_limit_position) = 0;
static uint8_t no_pointer_scaling CCM1Q_DATA_AT(no_pointer_scaling) = 0;
static uint8_t alignment_588[1] CCM1Q_DATA_AT(alignment_588) = {0};
static uint32_t cxx_expression_destructor_records CCM1Q_DATA_AT(cxx_expression_destructor_records) = 0;
static uint32_t cxx_local_static_dtors CCM1Q_DATA_AT(cxx_local_static_dtors) = 0;
static int32_t local_frame_bytes CCM1Q_DATA_AT(local_frame_bytes) = 0;
static uint32_t cxx_parameter_destructors CCM1Q_DATA_AT(cxx_parameter_destructors) = 0;
static uint32_t cxx_nested_expression_depth CCM1Q_DATA_AT(cxx_nested_expression_depth) = 0;
static uint32_t cxx_temporaries_pending CCM1Q_DATA_AT(cxx_temporaries_pending) = 0;
static uint32_t dominator_root_head CCM1Q_DATA_AT(dominator_root_head) = 0;
static uint32_t sizeof_result_type CCM1Q_DATA_AT(sizeof_result_type) = 0;
static uint8_t labels_used CCM1Q_DATA_AT(labels_used) = 0;
static uint8_t alignment_590[1] CCM1Q_DATA_AT(alignment_590) = {0};
static uint16_t far_call_mode CCM1Q_DATA_AT(far_call_mode) = 0;
static uint16_t object_size_type_width CCM1Q_DATA_AT(object_size_type_width) = 0;
static uint8_t alignment_592[2] CCM1Q_DATA_AT(alignment_592) = {0};
static uint8_t output_base_name CCM1Q_DATA_AT(output_base_name) = 0;
static uint8_t storage_752[1025] CCM1Q_DATA_AT(storage_752) = {0};
static uint8_t include_unit_flag CCM1Q_DATA_AT(include_unit_flag) = 0;
static uint8_t byte_order_flag CCM1Q_DATA_AT(byte_order_flag) = 0;
static uint32_t pointer_difference_type CCM1Q_DATA_AT(pointer_difference_type) = 0;
static uint8_t alignment_594[8] CCM1Q_DATA_AT(alignment_594) = {0};
static char normalized_opcode_storage[EXPRESSION_OPCODE_COUNT] CCM1Q_DATA_AT(normalized_opcode_storage) = {0};
static uint8_t opcode_storage_padding[2] CCM1Q_DATA_AT(opcode_storage_padding) = {0};
static uint32_t size_type CCM1Q_DATA_AT(size_type) = 0;
static uint16_t data_pointer_width CCM1Q_DATA_AT(data_pointer_width) = 0;
static uint16_t function_pointer_width CCM1Q_DATA_AT(function_pointer_width) = 0;
static uint32_t unit_symbol CCM1Q_DATA_AT(unit_symbol) = 0;
static int16_t type_width_storage[CCM1Q_TYPE_KIND_COUNT] CCM1Q_DATA_AT(type_width_storage) = {0};
static uint32_t ccm1q_flow_head CCM1Q_DATA_AT(ccm1q_flow_head) = 0;
static uint32_t ccm1q_flow_tail CCM1Q_DATA_AT(ccm1q_flow_tail) = 0;
static uint32_t variable_dimension CCM1Q_DATA_AT(variable_dimension) = 0;
static uint32_t cxx_scope_qualifier CCM1Q_DATA_AT(cxx_scope_qualifier) = 0;
static uint8_t cxx_operator_type[8] CCM1Q_DATA_AT(cxx_operator_type) = {0};
static uint8_t storage_754[8] CCM1Q_DATA_AT(storage_754) = {0};
static uint8_t name_lookup_cache[68] CCM1Q_DATA_AT(name_lookup_cache) = {0};
static uint32_t cxx_lookup_pending CCM1Q_DATA_AT(cxx_lookup_pending) = 0;
static int32_t cxx_operator_symbol CCM1Q_DATA_AT(cxx_operator_symbol) = 0;
static int32_t cxx_explicit_scope CCM1Q_DATA_AT(cxx_explicit_scope) = 0;
static uint32_t cxx_constructor_initializer CCM1Q_DATA_AT(cxx_constructor_initializer) = 0;
static uint8_t current_storage_class CCM1Q_DATA_AT(current_storage_class) = 0;
static uint8_t alignment_596[3] CCM1Q_DATA_AT(alignment_596) = {0};
static uint32_t cxx_function_record CCM1Q_DATA_AT(cxx_function_record) = 0;
static uint8_t alignment_598[4] CCM1Q_DATA_AT(alignment_598) = {0};
static int32_t allocation_size CCM1Q_DATA_AT(allocation_size) = 0;
static int32_t registers_taken CCM1Q_DATA_AT(registers_taken) = 0;
static uint32_t token_recording_stream CCM1Q_DATA_AT(token_recording_stream) = 0;
static uint32_t token_replay_list CCM1Q_DATA_AT(token_replay_list) = 0;
static uint32_t cxx_conflicting_base_path CCM1Q_DATA_AT(cxx_conflicting_base_path) = 0;
static uint32_t symbol_out CCM1Q_DATA_AT(symbol_out) = 0;
static uint32_t initializer_aggregate CCM1Q_DATA_AT(initializer_aggregate) = 0;
static int32_t cxx_access_flags CCM1Q_DATA_AT(cxx_access_flags) = 0;
static uint32_t cxx_access_class CCM1Q_DATA_AT(cxx_access_class) = 0;
static uint32_t copy_operation_synthesis_state_storage CCM1Q_DATA_AT(copy_operation_synthesis_state_storage) = 0;
static uint32_t ccm_busy_register_mask CCM1Q_DATA_AT(ccm_busy_register_mask) = 0;
static uint8_t alignment_600[4] CCM1Q_DATA_AT(alignment_600) = {0};
static uint32_t backend_operand_text CCM1Q_DATA_AT(backend_operand_text) = 0;
static uint8_t alignment_602[4] CCM1Q_DATA_AT(alignment_602) = {0};
static uint32_t backend_operand_mask CCM1Q_DATA_AT(backend_operand_mask) = 0;
static uint32_t backend_operand_header_words[2] CCM1Q_DATA_AT(backend_operand_header_words) = {0};
static uint32_t backend_pending_node_bits CCM1Q_DATA_AT(backend_pending_node_bits) = 0;
static uint32_t backend_pending_rule_bits CCM1Q_DATA_AT(backend_pending_rule_bits) = 0;
static uint32_t backend_pending_score_bits CCM1Q_DATA_AT(backend_pending_score_bits) = 0;
static uint32_t conflict_register_mask CCM1Q_DATA_AT(conflict_register_mask) = 0;
static uint8_t alignment_604[12] CCM1Q_DATA_AT(alignment_604) = {0};
static uint32_t backend_auxiliary_operand_text CCM1Q_DATA_AT(backend_auxiliary_operand_text) = 0;
static uint8_t alignment_606[4] CCM1Q_DATA_AT(alignment_606) = {0};
static uint32_t backend_auxiliary_operand_mask CCM1Q_DATA_AT(backend_auxiliary_operand_mask) = 0;
static uint8_t storage_756[8] CCM1Q_DATA_AT(storage_756) = {0};
static uint32_t backend_auxiliary_node_bits CCM1Q_DATA_AT(backend_auxiliary_node_bits) = 0;
static uint32_t backend_auxiliary_rule_bits CCM1Q_DATA_AT(backend_auxiliary_rule_bits) = 0;
static uint32_t backend_auxiliary_score_bits CCM1Q_DATA_AT(backend_auxiliary_score_bits) = 0;
static uint32_t codegen_expression_root CCM1Q_DATA_AT(codegen_expression_root) = 0;
static uint32_t scratch_registers_used CCM1Q_DATA_AT(scratch_registers_used) = 0;
static uint32_t cxx_user_assignment_operator CCM1Q_DATA_AT(cxx_user_assignment_operator) = 0;
static int diagnostic_position_storage CCM1Q_DATA_AT(diagnostic_position_storage) = 0;
static uint32_t diagnostic_position_alternate CCM1Q_DATA_AT(diagnostic_position_alternate) = 0;
static uint8_t saved_name_known CCM1Q_DATA_AT(saved_name_known) = 0;
static uint8_t presumed_name_known CCM1Q_DATA_AT(presumed_name_known) = 0;
static uint8_t alignment_608[10] CCM1Q_DATA_AT(alignment_608) = {0};
static char saved_source_file_name[1040] CCM1Q_DATA_AT(saved_source_file_name) = {0};
static char saved_presumed_name[1026] CCM1Q_DATA_AT(saved_presumed_name) = {0};
static uint8_t position_saved CCM1Q_DATA_AT(position_saved) = 0;
static uint8_t alignment_610[1] CCM1Q_DATA_AT(alignment_610) = {0};
static uint32_t token_position CCM1Q_DATA_AT(token_position) = 0;
static uint8_t storage_758[7] CCM1Q_DATA_AT(storage_758) = {0};
static char ccm_diagnostic_text_prebyte CCM1Q_DATA_AT(ccm_diagnostic_text_prebyte) = 0;
static uint8_t identifier_text CCM1Q_DATA_AT(identifier_text) = 0;
static char identifier_text_second CCM1Q_DATA_AT(identifier_text_second) = 0;
static char state_136 CCM1Q_DATA_AT(state_136) = 0;
static uint8_t storage_760[253] CCM1Q_DATA_AT(storage_760) = {0};
static const char *active_section_name_storage[REGION_NAME_COUNT + 1] CCM1Q_DATA_AT(active_section_name_storage) = {0};
static uint8_t alignment_612[12] CCM1Q_DATA_AT(alignment_612) = {0};
static const char *saved_section_name_storage[REGION_NAME_COUNT + 1] CCM1Q_DATA_AT(saved_section_name_storage) = {0};
static uint8_t alignment_614[12] CCM1Q_DATA_AT(alignment_614) = {0};
static OptionsFileHeader options_file_storage CCM1Q_DATA_AT(options_file_storage) = {0};
static int compile_abort_jump[COMPILER_ABORT_WORDS] CCM1Q_DATA_AT(compile_abort_jump) = {0};
static uint8_t home_frames_wanted CCM1Q_DATA_AT(home_frames_wanted) = 0;
static uint8_t alignment_616[15] CCM1Q_DATA_AT(alignment_616) = {0};
static uint8_t selected_call_ranks_storage CCM1Q_DATA_AT(selected_call_ranks_storage) = 0;
static uint8_t final_operator_right_rank_storage CCM1Q_DATA_AT(final_operator_right_rank_storage) = 0;
static uint8_t storage_762[66] CCM1Q_DATA_AT(storage_762) = {0};
static uint32_t home_frames_off CCM1Q_DATA_AT(home_frames_off) = 0;
static uint8_t alignment_618[8] CCM1Q_DATA_AT(alignment_618) = {0};
static int16_t scope_initializer_counts CCM1Q_DATA_AT(scope_initializer_counts) = 0;
static uint8_t storage_764[126] CCM1Q_DATA_AT(storage_764) = {0};
static uint32_t statement_kinds_seen CCM1Q_DATA_AT(statement_kinds_seen) = 0;
static uint32_t single_expression_record CCM1Q_DATA_AT(single_expression_record) = 0;
static uint32_t label_list CCM1Q_DATA_AT(label_list) = 0;
static uint8_t alignment_620[4] CCM1Q_DATA_AT(alignment_620) = {0};
static int16_t scope_frame_bytes CCM1Q_DATA_AT(scope_frame_bytes) = 0;
static uint8_t storage_766[126] CCM1Q_DATA_AT(storage_766) = {0};
static uint32_t block_nesting_depth CCM1Q_DATA_AT(block_nesting_depth) = 0;
static uint32_t diagnostic_function_symbol CCM1Q_DATA_AT(diagnostic_function_symbol) = 0;
static uint32_t current_block_scope CCM1Q_DATA_AT(current_block_scope) = 0;
static uint8_t has_inline_asm CCM1Q_DATA_AT(has_inline_asm) = 0;
static uint8_t alignment_622[3] CCM1Q_DATA_AT(alignment_622) = {0};
static uint32_t function_block_scope CCM1Q_DATA_AT(function_block_scope) = 0;
static uint32_t const_assignment_allowed CCM1Q_DATA_AT(const_assignment_allowed) = 0;
static uint8_t console_escape_key_storage CCM1Q_DATA_AT(console_escape_key_storage) = 0;
static uint8_t console_cancel_key_storage CCM1Q_DATA_AT(console_cancel_key_storage) = 0;
static uint8_t console_backspace_key_storage CCM1Q_DATA_AT(console_backspace_key_storage) = 0;
static uint8_t alignment_624[1] CCM1Q_DATA_AT(alignment_624) = {0};
static uint32_t member_pointer_index CCM1Q_DATA_AT(member_pointer_index) = 0;
static uint8_t string_numeric_escape_storage CCM1Q_DATA_AT(string_numeric_escape_storage) = 0;
static uint8_t string_escape_overflow_storage CCM1Q_DATA_AT(string_escape_overflow_storage) = 0;
static uint8_t char_constant_quote CCM1Q_DATA_AT(char_constant_quote) = 0;
static uint8_t alignment_626[1] CCM1Q_DATA_AT(alignment_626) = {0};
static uint32_t string_escape_start_storage CCM1Q_DATA_AT(string_escape_start_storage) = 0;
static uint8_t alignment_628[8] CCM1Q_DATA_AT(alignment_628) = {0};
static uint8_t diagnostic_location CCM1Q_DATA_AT(diagnostic_location) = 0;
static uint8_t storage_768[511] CCM1Q_DATA_AT(storage_768) = {0};
static char diagnostic_message CCM1Q_DATA_AT(diagnostic_message) = 0;
static uint8_t storage_770[511] CCM1Q_DATA_AT(storage_770) = {0};
static uint32_t release_banner_hook CCM1Q_DATA_AT(release_banner_hook) = 0;
static uint32_t release_notice_second CCM1Q_DATA_AT(release_notice_second) = 0;
static uint32_t release_notice_first CCM1Q_DATA_AT(release_notice_first) = 0;
static uint32_t release_notice_fourth CCM1Q_DATA_AT(release_notice_fourth) = 0;
static uint32_t release_notice_third CCM1Q_DATA_AT(release_notice_third) = 0;
static uint8_t hex_overflow CCM1Q_DATA_AT(hex_overflow) = 0;
static uint8_t alignment_630[11] CCM1Q_DATA_AT(alignment_630) = {0};
static char ccm_digit_values CCM1Q_DATA_AT(ccm_digit_values) = 0;
static uint8_t storage_772[255] CCM1Q_DATA_AT(storage_772) = {0};
static uint32_t poll_break_counter CCM1Q_DATA_AT(poll_break_counter) = 0;
static uint32_t crt_heap CCM1Q_DATA_AT(crt_heap) = 0;
static uint8_t alignment_632[8] CCM1Q_DATA_AT(alignment_632) = {0};
static int32_t state_138 CCM1Q_DATA_AT(state_138) = 0;
static uint8_t storage_774[252] CCM1Q_DATA_AT(storage_774) = {0};
static uint32_t u_number CCM1Q_DATA_AT(u_number) = 0;
static uint32_t state_140 CCM1Q_DATA_AT(state_140) = 0;
static uint32_t state_142 CCM1Q_DATA_AT(state_142) = 0;
static uint32_t state_144 CCM1Q_DATA_AT(state_144) = 0;
static uint32_t state_146 CCM1Q_DATA_AT(state_146) = 0;
static uint32_t state_148 CCM1Q_DATA_AT(state_148) = 0;
static uint8_t alignment_634[8] CCM1Q_DATA_AT(alignment_634) = {0};
static uint8_t storage_776[4096] CCM1Q_DATA_AT(storage_776) = {0};
static uint32_t count CCM1Q_DATA_AT(count) = 0;

#undef RULE

#include "compiler_data_aliases.inc"
