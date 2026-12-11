/* Compiler data and initialized state at 004a1000. */
#define CCM1Q_DATA_SECTION ".data"
#include "data_layout.h"
#include "ccm1q_raw.h"
#include "memory_options.h"
#include "switch_strategy.h"
#include "target_profile.h"
#include "../runtime/linux/linux_console_tables.h"

/* Typed names for targets used by the initializers. */
extern const char ref_text_data_68000_004ac18c[] __asm__("ccm_735f36383030305f3030346163313863");
extern const char ref_text_cpu00_004ac194[] __asm__("ccm_735f43505530305f3030346163313934");
extern const char ref_text_data_68010_004ac19c[] __asm__("ccm_735f36383031305f3030346163313963");
extern const char ref_a68020_004ac1a4[] __asm__("ccm_4441545f3030346163316134");
extern const char ref_a68030_004ac1ac[] __asm__("ccm_4441545f3030346163316163");
extern const char ref_a68040_004ac1b4[] __asm__("ccm_4441545f3030346163316234");
extern const char ref_a68060_004ac1bc[] __asm__("ccm_4441545f3030346163316263");
extern const char ref_text_mcf5102_004ac1c4[] __asm__("ccm_4441545f3030346163316334");
extern const char ref_text_cpu32_004ac1cc[] __asm__("ccm_4441545f3030346163316363");
extern const char ref_text_cpu32p_004ac1d4[] __asm__("ccm_4441545f3030346163316434");
extern const char ref_a68ec030_004ac1dc[] __asm__("ccm_4441545f3030346163316463");
extern const char ref_a68ec040_004ac1e4[] __asm__("ccm_4441545f3030346163316534");
extern const char ref_a68lc040_004ac1ec[] __asm__("ccm_4441545f3030346163316563");
extern const char ref_a68ec060_004ac1f4[] __asm__("ccm_4441545f3030346163316634");
extern const char ref_a68lc060_004ac1fc[] __asm__("ccm_4441545f3030346163316663");
extern const char ref_a68hc000_004ac204[] __asm__("ccm_4441545f3030346163323034");
extern const char ref_a68ec000_004ac20c[] __asm__("ccm_4441545f3030346163323063");
extern const char ref_a68008_004ac214[] __asm__("ccm_4441545f3030346163323134");
extern const char ref_a68302_004ac21c[] __asm__("ccm_4441545f3030346163323163");
extern const char ref_a68306_004ac224[] __asm__("ccm_4441545f3030346163323234");
extern const char ref_a68307_004ac22c[] __asm__("ccm_4441545f3030346163323263");
extern const char ref_a68322_004ac234[] __asm__("ccm_4441545f3030346163323334");
extern const char ref_a68328_004ac23c[] __asm__("ccm_4441545f3030346163323363");
extern const char ref_a68356_004ac244[] __asm__("ccm_4441545f3030346163323434");
extern const char ref_text_scc68070_004ac24c[] __asm__("ccm_4441545f3030346163323463");
extern const char ref_text_tmp68301_004ac258[] __asm__("ccm_4441545f3030346163323538");
extern const char ref_text_tmp68303_004ac264[] __asm__("ccm_4441545f3030346163323634");
extern const char ref_text_tmp68305_004ac270[] __asm__("ccm_4441545f3030346163323730");
extern const char ref_a68012_004ac27c[] __asm__("ccm_4441545f3030346163323763");
extern const char ref_a68330_004ac284[] __asm__("ccm_4441545f3030346163323834");
extern const char ref_a68331_004ac28c[] __asm__("ccm_4441545f3030346163323863");
extern const char ref_a68332_004ac294[] __asm__("ccm_4441545f3030346163323934");
extern const char ref_a68333_004ac29c[] __asm__("ccm_4441545f3030346163323963");
extern const char ref_a68f333_004ac2a4[] __asm__("ccm_4441545f3030346163326134");
extern const char ref_a68334_004ac2ac[] __asm__("ccm_4441545f3030346163326163");
extern const char ref_a68340_004ac2b4[] __asm__("ccm_4441545f3030346163326234");
extern const char ref_a68341_004ac2bc[] __asm__("ccm_4441545f3030346163326263");
extern const char ref_a68349_004ac2c4[] __asm__("ccm_4441545f3030346163326334");
extern const char ref_a68360_004ac2cc[] __asm__("ccm_4441545f3030346163326363");
extern const char ref_text_quicc_004ac2d4[] __asm__("ccm_4441545f3030346163326434");
extern const char ref_text_cpu32x_004ac2dc[] __asm__("ccm_4441545f3030346163326463");
extern const char ref_a68ec020_004ac2e4[] __asm__("ccm_4441545f3030346163326534");
extern const char ref_a68851_004ac2ec[] __asm__("ccm_4441545f3030346163326563");
extern const char ref_a68881_004ac2f4[] __asm__("ccm_4441545f3030346163326634");
extern const char ref_a68882_004ac2fc[] __asm__("ccm_4441545f3030346163326663");
extern const unsigned short ref_selector_004abcc0_004abcc0[] __asm__("ccm_4441545f3030346162636330");
extern const unsigned short ref_selector_004abcd8_004abcd8[] __asm__("ccm_4441545f3030346162636438");
extern const unsigned short ref_selector_004abcdc_004abcdc[] __asm__("ccm_4441545f3030346162636463");
extern const unsigned short ref_selector_004abce0_004abce0[] __asm__("ccm_4441545f3030346162636530");
extern const unsigned short ref_selector_004abce4_004abce4[] __asm__("ccm_4441545f3030346162636534");
extern const unsigned short ref_selector_004abce8_004abce8[] __asm__("ccm_4441545f3030346162636538");
extern const unsigned short ref_selector_004abcec_004abcec[] __asm__("ccm_4441545f3030346162636563");
extern const unsigned short ref_selector_004abcf0_004abcf0[] __asm__("ccm_4441545f3030346162636630");
extern const unsigned short ref_selector_004abd00_004abd00[] __asm__("ccm_4441545f3030346162643030");
extern const unsigned short ref_selector_004abd08_004abd08[] __asm__("ccm_4441545f3030346162643038");
extern const unsigned short ref_selector_004abd0c_004abd0c[] __asm__("ccm_4441545f3030346162643063");
extern const unsigned short ref_selector_004abd10_004abd10[] __asm__("ccm_4441545f3030346162643130");
extern const unsigned short ref_selector_004abd14_004abd14[] __asm__("ccm_4441545f3030346162643134");
extern const unsigned short ref_selector_004abd18_004abd18[] __asm__("ccm_4441545f3030346162643138");
extern const unsigned short ref_selector_004abd20_004abd20[] __asm__("ccm_4441545f3030346162643230");
extern const unsigned short ref_selector_004abd24_004abd24[] __asm__("ccm_4441545f3030346162643234");
extern const unsigned short ref_selector_004abd28_004abd28[] __asm__("ccm_4441545f3030346162643238");
extern const unsigned short ref_selector_004abd30_004abd30[] __asm__("ccm_4441545f3030346162643330");
extern const unsigned short ref_selector_004abd38_004abd38[] __asm__("ccm_4441545f3030346162643338");
extern const unsigned short ref_selector_004abd40_004abd40[] __asm__("ccm_4441545f3030346162643430");
extern const unsigned short ref_selector_004abd48_004abd48[] __asm__("ccm_4441545f3030346162643438");
extern const unsigned short ref_selector_004abd4c_004abd4c[] __asm__("ccm_4441545f3030346162643463");
extern const unsigned short ref_selector_004abd50_004abd50[] __asm__("ccm_4441545f3030346162643530");
extern const unsigned short ref_selector_004abd58_004abd58[] __asm__("ccm_4441545f3030346162643538");
extern const char ref_text_linearu_004ae324[] __asm__("ccm_735f6c696e656172755f3030346165333234");
extern __typeof__(*(((SdsSwitchStrategy *)0)->cost.linearu)) callback_jump_table_cost_0047afb0_cost_linearu __asm__("ccm_46554e5f3030343761666230");
extern __typeof__(*(((SdsSwitchStrategy *)0)->emit.linearu)) callback_switch_linear_0047b01b_emit_linearu __asm__("ccm_46554e5f3030343762303162");
extern const char ref_text_direct_004ae32c[] __asm__("ccm_735f6469726563745f3030346165333263");
extern __typeof__(*(((SdsSwitchStrategy *)0)->cost.direct)) callback_range_table_cost_00477d50_cost_direct __asm__("ccm_46554e5f3030343737643530");
extern __typeof__(*(((SdsSwitchStrategy *)0)->emit.direct)) callback_switch_direct_00477e54_emit_direct __asm__("ccm_46554e5f3030343737653534");
extern const char ref_text_linears_004ae334[] __asm__("ccm_735f6c696e656172735f3030346165333334");
extern __typeof__(*(((SdsSwitchStrategy *)0)->cost.linears)) callback_run_table_cost_00479800_cost_linears __asm__("ccm_46554e5f3030343739383030");
extern __typeof__(*(((SdsSwitchStrategy *)0)->emit.with_result)) callback_switch_linears_00479adb_emit_with_result __asm__("ccm_46554e5f3030343739616462");
extern const char ref_text_binary_004ae33c[] __asm__("ccm_735f62696e6172795f3030346165333363");
extern __typeof__(*(((SdsSwitchStrategy *)0)->cost.binary)) callback_packed_table_cost_00476c20_cost_binary __asm__("ccm_46554e5f3030343736633230");
extern __typeof__(*(((SdsSwitchStrategy *)0)->emit.with_result)) callback_switch_binary_00476dd8_emit_with_result __asm__("ccm_46554e5f3030343736646438");
extern const char ref_text_sdirect_004ae344[] __asm__("ccm_735f736469726563745f3030346165333434");
extern __typeof__(*(((SdsSwitchStrategy *)0)->cost.search_direct)) callback_offset_table_cost_00478e60_cost_search_direct __asm__("ccm_46554e5f3030343738653630");
extern __typeof__(*(((SdsSwitchStrategy *)0)->emit.search_direct)) callback_switch_sdirect_00479009_emit_search_direct __asm__("ccm_46554e5f3030343739303039");
extern const char ref_text_d0_004ac510[] __asm__("ccm_4441545f3030346163353130");
extern const char ref_text_d1_004ac514[] __asm__("ccm_4441545f3030346163353134");
extern const char ref_text_d2_004ac518[] __asm__("ccm_4441545f3030346163353138");
extern const char ref_text_d3_004ac51c[] __asm__("ccm_4441545f3030346163353163");
extern const char ref_text_d4_004ac520[] __asm__("ccm_4441545f3030346163353230");
extern const char ref_text_d5_004ac524[] __asm__("ccm_4441545f3030346163353234");
extern const char ref_text_d6_004ac528[] __asm__("ccm_4441545f3030346163353238");
extern const char ref_text_d7_004ac52c[] __asm__("ccm_4441545f3030346163353263");
extern const char ref_text_a0_004ac530[] __asm__("ccm_4441545f3030346163353330");
extern const char ref_text_a1_004ac534[] __asm__("ccm_4441545f3030346163353334");
extern const char ref_text_a2_004ac538[] __asm__("ccm_4441545f3030346163353338");
extern const char ref_text_a3_004ac53c[] __asm__("ccm_4441545f3030346163353363");
extern const char ref_text_a4_004ac540[] __asm__("ccm_4441545f3030346163353430");
extern const char ref_text_a5_004ac544[] __asm__("ccm_4441545f3030346163353434");
extern const char ref_text_a6_4_004ac548[] __asm__("ccm_4441545f3030346163353438");
extern const char ref_text_a7_6_004ac54c[] __asm__("ccm_4441545f3030346163353463");
extern const char ref_text_fp0_004ac550[] __asm__("ccm_4441545f3030346163353530");
extern const char ref_text_fp1_004ac554[] __asm__("ccm_4441545f3030346163353534");
extern const char ref_text_fp2_004ac558[] __asm__("ccm_4441545f3030346163353538");
extern const char ref_text_fp3_004ac55c[] __asm__("ccm_4441545f3030346163353563");
extern const char ref_text_fp4_004ac560[] __asm__("ccm_4441545f3030346163353630");
extern const char ref_text_fp5_004ac564[] __asm__("ccm_4441545f3030346163353634");
extern const char ref_text_fp6_004ac568[] __asm__("ccm_4441545f3030346163353638");
extern const char ref_text_fp7_004ac56c[] __asm__("ccm_4441545f3030346163353663");
extern const char ref_text_disk_004b5bd4[] __asm__("ccm_4441545f3030346235626434");
extern const unsigned char ref_pool_disk_option_004b5b3c[] __asm__("ccm_4441545f3030346235623363");
extern const char ref_text_max_memory_004b5bdc[] __asm__("ccm_735f6d61785f6d656d6f72795f3030346235626463");
extern const unsigned char ref_requested_virtual_memory_limit_004b5b40[] __asm__("ccm_4441545f3030346235623430");
extern const char ref_text_scale_minimum_004b5be8[] __asm__("ccm_735f7363616c655f6d696e696d756d5f3030346235626538");
extern const unsigned char ref_minimum_pool_scale_004b59c8[] __asm__("ccm_4441545f3030346235396338");
extern const unsigned char ref_data_004b5b48_004b5b48[] __asm__("ccm_5054525f4441545f3030346235623438");
extern const char ref_string_004ac570_004ac570[] __asm__("ccm_4441545f3030346163353730");
extern const char ref_text_eq_004ac574[] __asm__("ccm_4441545f3030346163353734");
extern const char ref_text_ne_004ac578[] __asm__("ccm_4441545f3030346163353738");
extern const char ref_text_lt_004ac57c[] __asm__("ccm_4441545f3030346163353763");
extern const char ref_text_ge_004ac580[] __asm__("ccm_4441545f3030346163353830");
extern const char ref_text_gt_004ac584[] __asm__("ccm_4441545f3030346163353834");
extern const char ref_text_le_004ac588[] __asm__("ccm_4441545f3030346163353838");
extern const char ref_text_lo_004ac58c[] __asm__("ccm_4441545f3030346163353863");
extern const char ref_text_hs_004ac590[] __asm__("ccm_4441545f3030346163353930");
extern const char ref_text_hi_004ac594[] __asm__("ccm_4441545f3030346163353934");
extern const char ref_text_ls_004ac598[] __asm__("ccm_4441545f3030346163353938");
extern const char ref_text_t_0_004ac59c[] __asm__("ccm_4441545f3030346163353963");
extern const char ref_string_004ac5a0_004ac5a0[] __asm__("ccm_4441545f3030346163356130");
extern const char ref_text_eq_0_004ac5a4[] __asm__("ccm_4441545f3030346163356134");
extern const char ref_text_ne_0_004ac5a8[] __asm__("ccm_4441545f3030346163356138");
extern const char ref_text_gt_0_004ac5ac[] __asm__("ccm_4441545f3030346163356163");
extern const char ref_text_ngt_004ac5b0[] __asm__("ccm_4441545f3030346163356230");
extern const char ref_text_ge_0_004ac5b4[] __asm__("ccm_4441545f3030346163356234");
extern const char ref_text_nge_004ac5b8[] __asm__("ccm_4441545f3030346163356238");
extern const char ref_text_lt_0_004ac5bc[] __asm__("ccm_4441545f3030346163356263");
extern const char ref_text_nlt_004ac5c0[] __asm__("ccm_4441545f3030346163356330");
extern const char ref_text_le_0_004ac5c4[] __asm__("ccm_4441545f3030346163356334");
extern const char ref_text_nle_004ac5c8[] __asm__("ccm_4441545f3030346163356338");
extern const char ref_string_004ac048_004ac048[] __asm__("ccm_4441545f3030346163303438");
extern const char ref_string_004ac04c_004ac04c[] __asm__("ccm_4441545f3030346163303463");
extern const char ref_string_004ac050_004ac050[] __asm__("ccm_4441545f3030346163303530");
extern const char ref_string_004ac054_004ac054[] __asm__("ccm_4441545f3030346163303534");
extern const char ref_string_004ac058_004ac058[] __asm__("ccm_4441545f3030346163303538");
extern const char ref_string_004ac05c_004ac05c[] __asm__("ccm_4441545f3030346163303563");
extern const char ref_string_004ac060_004ac060[] __asm__("ccm_4441545f3030346163303630");
extern const char ref_string_004ac064_004ac064[] __asm__("ccm_4441545f3030346163303634");
extern const char ref_string_004ac068_004ac068[] __asm__("ccm_4441545f3030346163303638");
extern const char ref_string_004ac06c_004ac06c[] __asm__("ccm_4441545f3030346163303663");
extern const char ref_string_004ac070_004ac070[] __asm__("ccm_4441545f3030346163303730");
extern const char ref_string_004ac074_004ac074[] __asm__("ccm_4441545f3030346163303734");
extern const char ref_string_004ac078_004ac078[] __asm__("ccm_4441545f3030346163303738");
extern const char ref_string_004ac07c_004ac07c[] __asm__("ccm_4441545f3030346163303763");
extern const char ref_string_004ac080_004ac080[] __asm__("ccm_4441545f3030346163303830");
extern const char ref_string_004ac084_004ac084[] __asm__("ccm_4441545f3030346163303834");
extern const char ref_string_004ac088_004ac088[] __asm__("ccm_4441545f3030346163303838");
extern const char ref_string_004ac08c_004ac08c[] __asm__("ccm_4441545f3030346163303863");
extern const char ref_string_004ac090_004ac090[] __asm__("ccm_4441545f3030346163303930");
extern const char ref_string_004ac094_004ac094[] __asm__("ccm_4441545f3030346163303934");
extern const char ref_string_004ac098_004ac098[] __asm__("ccm_4441545f3030346163303938");
extern const char ref_string_004ac09c_004ac09c[] __asm__("ccm_4441545f3030346163303963");
extern const char ref_string_004ac0a0_004ac0a0[] __asm__("ccm_4441545f3030346163306130");
extern const char ref_string_004ac0a4_004ac0a4[] __asm__("ccm_4441545f3030346163306134");
extern const char ref_string_004a8cdc_004a8cdc[] __asm__("ccm_4441545f3030346138636463");
extern const char ref_text_void_0_004a8ce0[] __asm__("ccm_4441545f3030346138636530");
extern const char ref_text_char_0_004a8ce8[] __asm__("ccm_4441545f3030346138636538");
extern const char ref_text_data_short_004a8cf0[] __asm__("ccm_735f73686f72745f3030346138636630");
extern const char ref_text_int_0_004a8cf8[] __asm__("ccm_4441545f3030346138636638");
extern const char ref_text_long_0_004a8cfc[] __asm__("ccm_4441545f3030346138636663");
extern const char ref_text_data_float_004a8d04[] __asm__("ccm_735f666c6f61745f3030346138643034");
extern const char ref_text_data_double_004a8d0c[] __asm__("ccm_735f646f75626c655f3030346138643063");
extern const char ref_text_long_double_004a8d14[] __asm__("ccm_735f6c6f6e673a646f75626c655f3030346138643134");
extern const char ref_text_code_004a27a4[] __asm__("ccm_4441545f3030346132376134");
extern const char ref_text_string_004a27ac[] __asm__("ccm_735f737472696e675f3030346132376163");
extern const char ref_text_data_0_004a27b4[] __asm__("ccm_4441545f3030346132376234");
extern const char ref_text_ram_004a27bc[] __asm__("ccm_4441545f3030346132376263");
extern const char ref_text_data_const_004a27c0[] __asm__("ccm_735f636f6e73745f3030346132376330");
extern const char ref_text_init_1_004a27c8[] __asm__("ccm_4441545f3030346132376338");
extern const char ref_text_exit_0_004a27d0[] __asm__("ccm_4441545f3030346132376430");
extern const char ref_text_tags_004a27d8[] __asm__("ccm_4441545f3030346132376438");
extern const char ref_string_004b4ef4_004b4ef4[] __asm__("ccm_4441545f3030346234656634");
extern const char ref_text_void_1_004b4ef8[] __asm__("ccm_4441545f3030346234656638");
extern const char ref_text_char_1_004b4f00[] __asm__("ccm_4441545f3030346234663030");
extern const char ref_text_data_short_004b4f08[] __asm__("ccm_735f73686f72745f3030346234663038");
extern const char ref_text_int_1_004b4f10[] __asm__("ccm_4441545f3030346234663130");
extern const char ref_text_long_1_004b4f14[] __asm__("ccm_4441545f3030346234663134");
extern const char ref_text_data_float_004b4f1c[] __asm__("ccm_735f666c6f61745f3030346234663163");
extern const char ref_text_data_double_004b4f24[] __asm__("ccm_735f646f75626c655f3030346234663234");
extern const char ref_text_long_double_004b4f2c[] __asm__("ccm_735f6c6f6e675f646f75626c655f3030346234663263");
extern const char ref_text_enum_0_004b4f38[] __asm__("ccm_4441545f3030346234663338");
extern const char ref_text_data_struct_004b4f40[] __asm__("ccm_735f7374727563745f3030346234663430");
extern const char ref_text_int_2_004b4f48[] __asm__("ccm_4441545f3030346234663438");
extern const char ref_text_data_union_004b4f4c[] __asm__("ccm_735f756e696f6e5f3030346234663463");
extern const char ref_text_char_2_004b4f54[] __asm__("ccm_4441545f3030346234663534");
extern const char ref_text_long_long_004b4f5c[] __asm__("ccm_735f6c6f6e675f6c6f6e675f3030346234663563");
extern const char ref_text_wchar_t_004b4f68[] __asm__("ccm_735f77636861725f745f3030346234663638");
extern const char ref_text_no_error_004a05e8[] __asm__("ccm_735f4e6f5f6572726f725f3030346130356538");
extern const char ref_text_operation_not_permitted_004a05d0[] __asm__("ccm_735f4f7065726174696f6e5f6e6f745f7065726d69747465645f3030346130356430");
extern const char ref_text_no_such_file_or_directory_004a05b4[] __asm__("ccm_735f4e6f5f737563685f66696c655f6f725f6469726563746f72795f3030346130356234");
extern const char ref_text_no_such_process_004a05a4[] __asm__("ccm_735f4e6f5f737563685f70726f636573735f3030346130356134");
extern const char ref_text_interrupted_function_call_004a0588[] __asm__("ccm_735f496e7465727275707465645f66756e6374696f6e5f63616c6c5f3030346130353838");
extern const char ref_text_input_output_error_004a0574[] __asm__("ccm_735f496e7075742f6f75747075745f6572726f725f3030346130353734");
extern const char ref_text_no_such_device_or_address_004a0558[] __asm__("ccm_735f4e6f5f737563685f6465766963655f6f725f616464726573735f3030346130353538");
extern const char ref_text_arg_list_too_long_004a0544[] __asm__("ccm_735f4172675f6c6973745f746f6f5f6c6f6e675f3030346130353434");
extern const char ref_text_exec_format_error_004a0530[] __asm__("ccm_735f457865635f666f726d61745f6572726f725f3030346130353330");
extern const char ref_text_bad_file_descriptor_004a051c[] __asm__("ccm_735f4261645f66696c655f64657363726970746f725f3030346130353163");
extern const char ref_text_no_child_processes_004a0508[] __asm__("ccm_735f4e6f5f6368696c645f70726f6365737365735f3030346130353038");
extern const char ref_text_resource_temporarily_unavailable_004a04e4[] __asm__("ccm_735f5265736f757263655f74656d706f726172696c795f756e617661696c61626c655f3030346130346534");
extern const char ref_text_not_enough_space_004a04d0[] __asm__("ccm_735f4e6f745f656e6f7567685f73706163655f3030346130346430");
extern const char ref_text_permission_denied_004a04bc[] __asm__("ccm_735f5065726d697373696f6e5f64656e6965645f3030346130346263");
extern const char ref_text_bad_address_004a04b0[] __asm__("ccm_735f4261645f616464726573735f3030346130346230");
extern const char ref_text_unknown_error_004a04a0[] __asm__("ccm_735f556e6b6e6f776e5f6572726f725f3030346130346130");
extern const char ref_text_resource_device_004a0490[] __asm__("ccm_735f5265736f757263655f6465766963655f3030346130343930");
extern const char ref_text_file_exists_004a0484[] __asm__("ccm_735f46696c655f6578697374735f3030346130343834");
extern const char ref_text_improper_link_004a0474[] __asm__("ccm_735f496d70726f7065725f6c696e6b5f3030346130343734");
extern const char ref_text_no_such_device_004a0464[] __asm__("ccm_735f4e6f5f737563685f6465766963655f3030346130343634");
extern const char ref_text_not_a_directory_004a0454[] __asm__("ccm_735f4e6f745f615f6469726563746f72795f3030346130343534");
extern const char ref_text_is_a_directory_004a0444[] __asm__("ccm_735f49735f615f6469726563746f72795f3030346130343434");
extern const char ref_text_invalid_argument_004a0430[] __asm__("ccm_735f496e76616c69645f617267756d656e745f3030346130343330");
extern const char ref_text_too_many_open_files_in_system_004a0410[] __asm__("ccm_735f546f6f5f6d616e795f6f70656e5f66696c65735f696e5f73797374656d5f3030346130343130");
extern const char ref_text_too_many_open_files_004a03fc[] __asm__("ccm_735f546f6f5f6d616e795f6f70656e5f66696c65735f3030346130336663");
extern const char ref_text_inappropriate_i_o_control_operat_004a03d8[] __asm__("ccm_735f496e617070726f7072696174655f492f4f5f636f6e74726f6c5f6f70657261745f3030346130336438");
extern const char ref_text_file_too_large_004a03c8[] __asm__("ccm_735f46696c655f746f6f5f6c617267655f3030346130336338");
extern const char ref_text_no_space_left_on_device_004a03b0[] __asm__("ccm_735f4e6f5f73706163655f6c6566745f6f6e5f6465766963655f3030346130336230");
extern const char ref_text_invalid_seek_004a03a0[] __asm__("ccm_735f496e76616c69645f7365656b5f3030346130336130");
extern const char ref_text_read_only_file_system_004a0388[] __asm__("ccm_735f526561642d6f6e6c795f66696c655f73797374656d5f3030346130333838");
extern const char ref_text_too_many_links_004a0378[] __asm__("ccm_735f546f6f5f6d616e795f6c696e6b735f3030346130333738");
extern const char ref_text_broken_pipe_004a036c[] __asm__("ccm_735f42726f6b656e5f706970655f3030346130333663");
extern const char ref_text_domain_error_004a035c[] __asm__("ccm_735f446f6d61696e5f6572726f725f3030346130333563");
extern const char ref_text_result_too_large_004a0348[] __asm__("ccm_735f526573756c745f746f6f5f6c617267655f3030346130333438");
extern const char ref_text_resource_deadlock_avoided_004a032c[] __asm__("ccm_735f5265736f757263655f646561646c6f636b5f61766f696465645f3030346130333263");
extern const char ref_text_filename_too_long_004a0318[] __asm__("ccm_735f46696c656e616d655f746f6f5f6c6f6e675f3030346130333138");
extern const char ref_text_no_locks_available_004a0304[] __asm__("ccm_735f4e6f5f6c6f636b735f617661696c61626c655f3030346130333034");
extern const char ref_text_function_not_implemented_004a02e8[] __asm__("ccm_735f46756e6374696f6e5f6e6f745f696d706c656d656e7465645f3030346130326538");
extern const char ref_text_directory_not_empty_004a02d4[] __asm__("ccm_735f4469726563746f72795f6e6f745f656d7074795f3030346130326434");
extern const char ref_text_illegal_byte_sequence_004a02bc[] __asm__("ccm_735f496c6c6567616c5f627974655f73657175656e63655f3030346130326263");
extern const unsigned char ref_data_00497110_00497110[] __asm__("ccm_50455f6c6962726172795f3030343937313130");
extern const unsigned char ref_crt_init_clock_00497ef0[] __asm__("ccm_4441545f3030343937656630");
extern const unsigned char ref_data_004971e0_004971e0[] __asm__("ccm_50455f6c6962726172795f3030343937316530");
extern const unsigned char ref_data_0049c210_0049c210[] __asm__("ccm_50455f6c6962726172795f3030343963323130");
extern const unsigned char ref_a_srcpath_004a3d14[] __asm__("ccm_735f737263706174685f3030346133643134");
extern const unsigned char ref_pragma_srcpath_00418ed0[] __asm__("ccm_46554e5f3030343138656430");
extern const unsigned char ref_a_srcfile_004a3d1c[] __asm__("ccm_735f73726366696c655f3030346133643163");
extern const unsigned char ref_pragma_srcfile_00418f7d[] __asm__("ccm_46554e5f3030343138663764");
extern const unsigned char ref_a_srcdiff_004a3d24[] __asm__("ccm_735f737263646966665f3030346133643234");
extern const unsigned char ref_pragma_srcdiff_0041938f[] __asm__("ccm_46554e5f3030343139333866");
extern const unsigned char ref_a_interrupt_004a3d2c[] __asm__("ccm_735f696e746572727570745f3030346133643263");
extern const unsigned char ref_parse_pragma_interrupt_00419d10[] __asm__("ccm_46554e5f3030343139643130");
extern const unsigned char ref_a_maxalign_004a3d38[] __asm__("ccm_735f6d6178616c69676e5f3030346133643338");
extern const unsigned char ref_pragma_maxalign_00419e4e[] __asm__("ccm_46554e5f3030343139653465");
extern const unsigned char ref_a_noreturn_004a3d44[] __asm__("ccm_735f6e6f72657475726e5f3030346133643434");
extern const unsigned char ref_parse_pragma_noreturn_00419ffe[] __asm__("ccm_46554e5f3030343139666665");
extern const unsigned char ref_a_region_0_004a3d50[] __asm__("ccm_735f726567696f6e5f3030346133643530");
extern const unsigned char ref_pragma_region_name_0041a0dc[] __asm__("ccm_46554e5f3030343161306463");
extern const unsigned char ref_a_function_1_004a3d58[] __asm__("ccm_735f66756e6374696f6e5f3030346133643538");
extern const unsigned char ref_parse_pragma_function_0041a1f1[] __asm__("ccm_46554e5f3030343161316631");
extern const unsigned char ref_a_stack_cleanup_004a3d64[] __asm__("ccm_735f737461636b5f636c65616e75705f3030346133643634");
extern const unsigned char ref_parse_pragma_stack_cleanup_0041a437[] __asm__("ccm_46554e5f3030343161343337");
extern const unsigned char ref_a_switch_0_004a3d74[] __asm__("ccm_735f7377697463685f3030346133643734");
extern const unsigned char ref_parse_pragma_switch_0041a2d9[] __asm__("ccm_46554e5f3030343161326439");
extern const unsigned char ref_a_asm_symbols_004a3d7c[] __asm__("ccm_735f61736d5f73796d626f6c735f3030346133643763");
extern const unsigned char ref_parse_pragma_asm_symbols_0041a4ef[] __asm__("ccm_46554e5f3030343161346566");
extern const unsigned char ref_a_minalign_004a3d88[] __asm__("ccm_735f6d696e616c69676e5f3030346133643838");
extern const unsigned char ref_pragma_minalign_00419f26[] __asm__("ccm_46554e5f3030343139663236");
extern const unsigned char ref_a_auto_004a3d94[] __asm__("ccm_4441545f3030346133643934");
extern const unsigned char ref_a_break_004a3d9c[] __asm__("ccm_735f627265616b5f3030346133643963");
extern const unsigned char ref_a_case_004a3da4[] __asm__("ccm_4441545f3030346133646134");
extern const unsigned char ref_a_char_004a3dac[] __asm__("ccm_4441545f3030346133646163");
extern const unsigned char ref_a_const_4_004a3db4[] __asm__("ccm_735f636f6e73745f3030346133646234");
extern const unsigned char ref_a_continue_004a3dbc[] __asm__("ccm_735f636f6e74696e75655f3030346133646263");
extern const unsigned char ref_a_default_0_004a3dc8[] __asm__("ccm_735f64656661756c745f3030346133646338");
extern const unsigned char ref_a_do_0_004a3dd0[] __asm__("ccm_4441545f3030346133646430");
extern const unsigned char ref_a_double_004a3dd4[] __asm__("ccm_735f646f75626c655f3030346133646434");
extern const unsigned char ref_a_else_0_004a3ddc[] __asm__("ccm_4441545f3030346133646463");
extern const unsigned char ref_a_enum_004a3de4[] __asm__("ccm_4441545f3030346133646534");
extern const unsigned char ref_a_extern_0_004a3dec[] __asm__("ccm_735f65787465726e5f3030346133646563");
extern const unsigned char ref_a_float_004a3df4[] __asm__("ccm_735f666c6f61745f3030346133646634");
extern const unsigned char ref_a_for_0_004a3dfc[] __asm__("ccm_4441545f3030346133646663");
extern const unsigned char ref_a_goto_004a3e00[] __asm__("ccm_4441545f3030346133653030");
extern const unsigned char ref_a_if_0_004a3e08[] __asm__("ccm_4441545f3030346133653038");
extern const unsigned char ref_a_int_004a3e0c[] __asm__("ccm_4441545f3030346133653063");
extern const unsigned char ref_a_long_004a3e10[] __asm__("ccm_4441545f3030346133653130");
extern const unsigned char ref_a_register_004a3e18[] __asm__("ccm_735f72656769737465725f3030346133653138");
extern const unsigned char ref_a_return_0_004a3e24[] __asm__("ccm_735f72657475726e5f3030346133653234");
extern const unsigned char ref_a_short_004a3e2c[] __asm__("ccm_735f73686f72745f3030346133653263");
extern const unsigned char ref_a_signed_1_004a3e34[] __asm__("ccm_735f7369676e65645f3030346133653334");
extern const unsigned char ref_a_sizeof_004a3e3c[] __asm__("ccm_735f73697a656f665f3030346133653363");
extern const unsigned char ref_a_static_0_004a3e44[] __asm__("ccm_735f7374617469635f3030346133653434");
extern const unsigned char ref_a_struct_1_004a3e4c[] __asm__("ccm_735f7374727563745f3030346133653463");
extern const unsigned char ref_a_switch_1_004a3e54[] __asm__("ccm_735f7377697463685f3030346133653534");
extern const unsigned char ref_a_typedef_004a3e5c[] __asm__("ccm_735f747970656465665f3030346133653563");
extern const unsigned char ref_a_union_1_004a3e64[] __asm__("ccm_735f756e696f6e5f3030346133653634");
extern const unsigned char ref_a_unsigned_3_004a3e6c[] __asm__("ccm_735f756e7369676e65645f3030346133653663");
extern const unsigned char ref_a_void_004a3e78[] __asm__("ccm_4441545f3030346133653738");
extern const unsigned char ref_a_volatile_2_004a3e80[] __asm__("ccm_735f766f6c6174696c655f3030346133653830");
extern const unsigned char ref_a_while_0_004a3e8c[] __asm__("ccm_735f7768696c655f3030346133653863");
extern const unsigned char ref_a_asm_004a3e94[] __asm__("ccm_4441545f3030346133653934");
extern const unsigned char ref_a_catch_004a3e98[] __asm__("ccm_735f63617463685f3030346133653938");
extern const unsigned char ref_a_class_004a3ea0[] __asm__("ccm_735f636c6173735f3030346133656130");
extern const unsigned char ref_a_delete_0_004a3ea8[] __asm__("ccm_735f64656c6574655f3030346133656138");
extern const unsigned char ref_a_friend_0_004a3eb0[] __asm__("ccm_735f667269656e645f3030346133656230");
extern const unsigned char ref_a_inline_004a3eb8[] __asm__("ccm_735f696e6c696e655f3030346133656238");
extern const unsigned char ref_a_new_0_004a3ec0[] __asm__("ccm_4441545f3030346133656330");
extern const unsigned char ref_a_operator_4_004a3ec4[] __asm__("ccm_735f6f70657261746f725f3030346133656334");
extern const unsigned char ref_a_private_004a3ed0[] __asm__("ccm_735f707269766174655f3030346133656430");
extern const unsigned char ref_a_protected_004a3ed8[] __asm__("ccm_735f70726f7465637465645f3030346133656438");
extern const unsigned char ref_a_public_004a3ee4[] __asm__("ccm_735f7075626c69635f3030346133656534");
extern const unsigned char ref_a_template_004a3eec[] __asm__("ccm_735f74656d706c6174655f3030346133656563");
extern const unsigned char ref_a_this_15_004a3ef8[] __asm__("ccm_4441545f3030346133656638");
extern const unsigned char ref_a_throw_004a3f00[] __asm__("ccm_735f7468726f775f3030346133663030");
extern const unsigned char ref_a_try_004a3f08[] __asm__("ccm_4441545f3030346133663038");
extern const unsigned char ref_a_virtual_0_004a3f0c[] __asm__("ccm_735f7669727475616c5f3030346133663063");
extern const unsigned char ref_data_004a5410_004a5410[] __asm__("ccm_4441545f3030346135343130");
extern const unsigned char ref_data_004a5414_004a5414[] __asm__("ccm_4441545f3030346135343134");
extern const unsigned char ref_a_faddr_004a8284[] __asm__("ccm_735f66616464725f3030346138323834");
extern const unsigned char ref_a_memoff_004a828c[] __asm__("ccm_735f6d656d6f66665f3030346138323863");
extern const unsigned char ref_a_vbpoff_004a8294[] __asm__("ccm_4441545f3030346138323934");
extern const unsigned char ref_register_rule_d0_override_004a8fe0[] __asm__("ccm_4441545f3030346138666530");
extern const unsigned char ref_count_scratch_rule_004a8ff8[] __asm__("ccm_4441545f3030346138666638");
extern const unsigned char ref_data_004a9010_004a9010[] __asm__("ccm_4441545f3030346139303130");
extern const unsigned char ref_data_004a9028_004a9028[] __asm__("ccm_4441545f3030346139303238");
extern const unsigned char ref_data_004a9040_004a9040[] __asm__("ccm_4441545f3030346139303430");
extern const unsigned char ref_data_004a9058_004a9058[] __asm__("ccm_4441545f3030346139303538");
extern const unsigned char ref_data_004a9070_004a9070[] __asm__("ccm_4441545f3030346139303730");
extern const unsigned char ref_data_004a9088_004a9088[] __asm__("ccm_4441545f3030346139303838");
extern const unsigned char ref_index_scratch_rule_004a90a0[] __asm__("ccm_4441545f3030346139306130");
extern const unsigned char ref_data_004a90b8_004a90b8[] __asm__("ccm_4441545f3030346139306238");
extern const unsigned char ref_data_004a90d0_004a90d0[] __asm__("ccm_4441545f3030346139306430");
extern const unsigned char ref_data_004a90e8_004a90e8[] __asm__("ccm_4441545f3030346139306538");
extern const unsigned char ref_data_004a9100_004a9100[] __asm__("ccm_4441545f3030346139313030");
extern const unsigned char ref_data_004a9118_004a9118[] __asm__("ccm_4441545f3030346139313138");
extern const unsigned char ref_data_004a9130_004a9130[] __asm__("ccm_4441545f3030346139313330");
extern const unsigned char ref_data_004a9148_004a9148[] __asm__("ccm_4441545f3030346139313438");
extern const unsigned char ref_data_004a9160_004a9160[] __asm__("ccm_4441545f3030346139313630");
extern const unsigned char ref_data_004a9178_004a9178[] __asm__("ccm_4441545f3030346139313738");
extern const unsigned char ref_data_004a9190_004a9190[] __asm__("ccm_4441545f3030346139313930");
extern const unsigned char ref_data_004a91a8_004a91a8[] __asm__("ccm_4441545f3030346139316138");
extern const unsigned char ref_data_004a91c0_004a91c0[] __asm__("ccm_4441545f3030346139316330");
extern const unsigned char ref_data_004a91d8_004a91d8[] __asm__("ccm_4441545f3030346139316438");
extern const unsigned char ref_data_004a91f0_004a91f0[] __asm__("ccm_4441545f3030346139316630");
extern const unsigned char ref_data_004a9208_004a9208[] __asm__("ccm_4441545f3030346139323038");
extern const unsigned char ref_data_004a9230_004a9230[] __asm__("ccm_5054525f4441545f3030346139323330");
extern const unsigned char ref_data_004a8d7c_004a8d7c[] __asm__("ccm_4441545f3030346138643763");
extern const unsigned char ref_data_004a92b0_004a92b0[] __asm__("ccm_4441545f3030346139326230");
extern const unsigned char ref_data_004a92c8_004a92c8[] __asm__("ccm_4441545f3030346139326338");
extern const unsigned char ref_data_004a92e0_004a92e0[] __asm__("ccm_4441545f3030346139326530");
extern const unsigned char ref_data_004a9310_004a9310[] __asm__("ccm_4441545f3030346139333130");
extern const unsigned char ref_data_004a9328_004a9328[] __asm__("ccm_4441545f3030346139333238");
extern const unsigned char ref_data_004a9340_004a9340[] __asm__("ccm_4441545f3030346139333430");
extern const unsigned char ref_data_004a9370_004a9370[] __asm__("ccm_4441545f3030346139333730");
extern const unsigned char ref_data_004a9388_004a9388[] __asm__("ccm_4441545f3030346139333838");
extern const unsigned char ref_data_004a93a0_004a93a0[] __asm__("ccm_4441545f3030346139336130");
extern const unsigned char ref_data_004a9220_004a9220[] __asm__("ccm_5054525f4441545f3030346139323230");
extern const unsigned char ref_data_004a93d0_004a93d0[] __asm__("ccm_4441545f3030346139336430");
extern const unsigned char ref_data_004a93e8_004a93e8[] __asm__("ccm_4441545f3030346139336538");
extern const unsigned char ref_data_004a9400_004a9400[] __asm__("ccm_4441545f3030346139343030");
extern const unsigned char ref_data_004a9418_004a9418[] __asm__("ccm_4441545f3030346139343138");
extern const unsigned char ref_data_004a9430_004a9430[] __asm__("ccm_4441545f3030346139343330");
extern const unsigned char ref_data_004a9448_004a9448[] __asm__("ccm_4441545f3030346139343438");
extern const unsigned char ref_data_004a9460_004a9460[] __asm__("ccm_4441545f3030346139343630");
extern const unsigned char ref_data_004a9478_004a9478[] __asm__("ccm_4441545f3030346139343738");
extern const unsigned char ref_data_004a9490_004a9490[] __asm__("ccm_4441545f3030346139343930");
extern const unsigned char ref_data_004a94a8_004a94a8[] __asm__("ccm_4441545f3030346139346138");
extern const unsigned char ref_data_004a9228_004a9228[] __asm__("ccm_5054525f4441545f3030346139323238");
extern const unsigned char ref_data_004a9510_004a9510[] __asm__("ccm_4441545f3030346139353130");
extern const unsigned char ref_data_004a9528_004a9528[] __asm__("ccm_4441545f3030346139353238");
extern const unsigned char ref_data_004a9540_004a9540[] __asm__("ccm_4441545f3030346139353430");
extern const unsigned char ref_data_004a9258_004a9258[] __asm__("ccm_5054525f4441545f3030346139323538");
extern const unsigned char ref_data_004a9570_004a9570[] __asm__("ccm_4441545f3030346139353730");
extern const unsigned char ref_data_004a95a8_004a95a8[] __asm__("ccm_4441545f3030346139356138");
extern const unsigned char ref_data_004a9588_004a9588[] __asm__("ccm_4441545f3030346139353838");
extern const unsigned char ref_data_004a9288_004a9288[] __asm__("ccm_5054525f4441545f3030346139323838");
extern const unsigned char ref_data_004a9618_004a9618[] __asm__("ccm_4441545f3030346139363138");
extern const unsigned char ref_data_004a9630_004a9630[] __asm__("ccm_4441545f3030346139363330");
extern const unsigned char ref_data_004a95e8_004a95e8[] __asm__("ccm_5054525f4441545f3030346139356538");
extern const unsigned char ref_data_004a9660_004a9660[] __asm__("ccm_4441545f3030346139363630");
extern const unsigned char ref_data_004a9678_004a9678[] __asm__("ccm_4441545f3030346139363738");
extern const unsigned char ref_data_004a8d78_004a8d78[] __asm__("ccm_4441545f3030346138643738");
extern const unsigned char ref_data_004a96a0_004a96a0[] __asm__("ccm_4441545f3030346139366130");
extern const unsigned char ref_data_004a96b8_004a96b8[] __asm__("ccm_4441545f3030346139366238");
extern const unsigned char ref_data_004a96d0_004a96d0[] __asm__("ccm_4441545f3030346139366430");
extern const unsigned char ref_data_004a96e8_004a96e8[] __asm__("ccm_4441545f3030346139366538");
extern const unsigned char ref_data_004a9700_004a9700[] __asm__("ccm_4441545f3030346139373030");
extern const unsigned char ref_data_004a9718_004a9718[] __asm__("ccm_4441545f3030346139373138");
extern const unsigned char ref_data_004a9730_004a9730[] __asm__("ccm_4441545f3030346139373330");
extern const unsigned char ref_data_004a9748_004a9748[] __asm__("ccm_4441545f3030346139373438");
extern const unsigned char ref_data_004a9760_004a9760[] __asm__("ccm_4441545f3030346139373630");
extern const unsigned char ref_data_004a8d84_004a8d84[] __asm__("ccm_4441545f3030346138643834");
extern const unsigned char ref_a0_s_004a8d88[] __asm__("ccm_4441545f3030346138643838");
extern const unsigned char ref_a00_004ab56c[] __asm__("ccm_4441545f3030346162353663");
extern const unsigned char ref_a0001_004ab574[] __asm__("ccm_4441545f3030346162353734");
extern const unsigned char ref_data_004ab584_004ab584[] __asm__("ccm_4441545f3030346162353834");
extern const unsigned char ref_data_004ab588_004ab588[] __asm__("ccm_4441545f3030346162353838");
extern const unsigned char ref_data_004ab58c_004ab58c[] __asm__("ccm_4441545f3030346162353863");
extern const unsigned char ref_data_004ab590_004ab590[] __asm__("ccm_4441545f3030346162353930");
extern const unsigned char ref_data_004ab594_004ab594[] __asm__("ccm_4441545f3030346162353934");
extern const unsigned char ref_data_004ab598_004ab598[] __asm__("ccm_4441545f3030346162353938");
extern const unsigned char ref_data_004ab59c_004ab59c[] __asm__("ccm_4441545f3030346162353963");
extern const unsigned char ref_data_004ab5a0_004ab5a0[] __asm__("ccm_4441545f3030346162356130");
extern const unsigned char ref_data_004ab5a4_004ab5a4[] __asm__("ccm_4441545f3030346162356134");
extern const unsigned char ref_data_004ab5a8_004ab5a8[] __asm__("ccm_4441545f3030346162356138");
extern const unsigned char ref_data_004ab5ac_004ab5ac[] __asm__("ccm_4441545f3030346162356163");
extern const unsigned char ref_data_004ab5b0_004ab5b0[] __asm__("ccm_4441545f3030346162356230");
extern const unsigned char ref_data_004ab5b4_004ab5b4[] __asm__("ccm_4441545f3030346162356234");
extern const unsigned char ref_data_004ab5b8_004ab5b8[] __asm__("ccm_4441545f3030346162356238");
extern const unsigned char ref_data_004ab5bc_004ab5bc[] __asm__("ccm_4441545f3030346162356263");
extern const unsigned char ref_data_004ab5c0_004ab5c0[] __asm__("ccm_4441545f3030346162356330");
extern const unsigned char ref_data_004ab5c4_004ab5c4[] __asm__("ccm_4441545f3030346162356334");
extern const unsigned char ref_data_004ab5c8_004ab5c8[] __asm__("ccm_4441545f3030346162356338");
extern const unsigned char ref_data_004a9ca0_004a9ca0[] __asm__("ccm_4441545f3030346139636130");
extern const unsigned char ref_data_004a9cb8_004a9cb8[] __asm__("ccm_5054525f4441545f3030346139636238");
extern const unsigned char ref_data_004a97c0_004a97c0[] __asm__("ccm_4441545f3030346139376330");
extern const unsigned char ref_data_004a97d8_004a97d8[] __asm__("ccm_4441545f3030346139376438");
extern const unsigned char ref_data_004a97f0_004a97f0[] __asm__("ccm_4441545f3030346139376630");
extern const unsigned char ref_data_004a9808_004a9808[] __asm__("ccm_4441545f3030346139383038");
extern const unsigned char ref_data_004a9820_004a9820[] __asm__("ccm_4441545f3030346139383230");
extern const unsigned char ref_data_004a9838_004a9838[] __asm__("ccm_4441545f3030346139383338");
extern const unsigned char ref_data_004a9850_004a9850[] __asm__("ccm_4441545f3030346139383530");
extern const unsigned char ref_data_004a9868_004a9868[] __asm__("ccm_4441545f3030346139383638");
extern const unsigned char ref_data_004a9880_004a9880[] __asm__("ccm_4441545f3030346139383830");
extern const unsigned char ref_data_004a9898_004a9898[] __asm__("ccm_4441545f3030346139383938");
extern const unsigned char ref_data_004a98b0_004a98b0[] __asm__("ccm_4441545f3030346139386230");
extern const unsigned char ref_data_004a98c8_004a98c8[] __asm__("ccm_4441545f3030346139386338");
extern const unsigned char ref_data_004a98e0_004a98e0[] __asm__("ccm_4441545f3030346139386530");
extern const unsigned char ref_data_004a98f8_004a98f8[] __asm__("ccm_4441545f3030346139386638");
extern const unsigned char ref_data_004a9910_004a9910[] __asm__("ccm_4441545f3030346139393130");
extern const unsigned char ref_data_004a9928_004a9928[] __asm__("ccm_4441545f3030346139393238");
extern const unsigned char ref_data_004a9940_004a9940[] __asm__("ccm_4441545f3030346139393430");
extern const unsigned char ref_data_004a9cc0_004a9cc0[] __asm__("ccm_4441545f3030346139636330");
extern const unsigned char ref_data_004a9958_004a9958[] __asm__("ccm_4441545f3030346139393538");
extern const unsigned char ref_data_004a9cd8_004a9cd8[] __asm__("ccm_4441545f3030346139636438");
extern const unsigned char ref_data_004a9970_004a9970[] __asm__("ccm_4441545f3030346139393730");
extern const unsigned char ref_data_004a9988_004a9988[] __asm__("ccm_4441545f3030346139393838");
extern const unsigned char ref_data_004a99a0_004a99a0[] __asm__("ccm_4441545f3030346139396130");
extern const unsigned char ref_data_004a99b8_004a99b8[] __asm__("ccm_4441545f3030346139396238");
extern const unsigned char ref_data_004a99d0_004a99d0[] __asm__("ccm_4441545f3030346139396430");
extern const unsigned char ref_data_004a99e8_004a99e8[] __asm__("ccm_4441545f3030346139396538");
extern const unsigned char ref_data_004a9a00_004a9a00[] __asm__("ccm_4441545f3030346139613030");
extern const unsigned char ref_data_004a9a18_004a9a18[] __asm__("ccm_4441545f3030346139613138");
extern const unsigned char ref_data_004a9a30_004a9a30[] __asm__("ccm_4441545f3030346139613330");
extern const unsigned char ref_data_004a9a48_004a9a48[] __asm__("ccm_4441545f3030346139613438");
extern const unsigned char ref_data_004a9a60_004a9a60[] __asm__("ccm_4441545f3030346139613630");
extern const unsigned char ref_data_004a9a78_004a9a78[] __asm__("ccm_4441545f3030346139613738");
extern const unsigned char ref_data_004a9a90_004a9a90[] __asm__("ccm_4441545f3030346139613930");
extern const unsigned char ref_data_004a9aa8_004a9aa8[] __asm__("ccm_4441545f3030346139616138");
extern const unsigned char ref_data_004a9ac0_004a9ac0[] __asm__("ccm_4441545f3030346139616330");
extern const unsigned char ref_data_004a9ad8_004a9ad8[] __asm__("ccm_4441545f3030346139616438");
extern const unsigned char ref_data_004a9af0_004a9af0[] __asm__("ccm_4441545f3030346139616630");
extern const unsigned char ref_data_004a9b08_004a9b08[] __asm__("ccm_4441545f3030346139623038");
extern const unsigned char ref_data_004a9b20_004a9b20[] __asm__("ccm_4441545f3030346139623230");
extern const unsigned char ref_data_004a9b38_004a9b38[] __asm__("ccm_4441545f3030346139623338");
extern const unsigned char ref_data_004a9b50_004a9b50[] __asm__("ccm_4441545f3030346139623530");
extern const unsigned char ref_data_004a9b68_004a9b68[] __asm__("ccm_4441545f3030346139623638");
extern const unsigned char ref_data_004a9b80_004a9b80[] __asm__("ccm_4441545f3030346139623830");
extern const unsigned char ref_data_004a9b98_004a9b98[] __asm__("ccm_4441545f3030346139623938");
extern const unsigned char ref_data_004a9bb0_004a9bb0[] __asm__("ccm_4441545f3030346139626230");
extern const unsigned char ref_data_004a9bc8_004a9bc8[] __asm__("ccm_4441545f3030346139626338");
extern const unsigned char ref_data_004a9be0_004a9be0[] __asm__("ccm_4441545f3030346139626530");
extern const unsigned char ref_data_004a9bf8_004a9bf8[] __asm__("ccm_4441545f3030346139626638");
extern const unsigned char ref_data_004a9c10_004a9c10[] __asm__("ccm_4441545f3030346139633130");
extern const unsigned char ref_data_004a9c28_004a9c28[] __asm__("ccm_4441545f3030346139633238");
extern const unsigned char ref_data_004a9c40_004a9c40[] __asm__("ccm_4441545f3030346139633430");
extern const unsigned char ref_data_004a9c58_004a9c58[] __asm__("ccm_4441545f3030346139633538");
extern const unsigned char ref_data_004a9c70_004a9c70[] __asm__("ccm_4441545f3030346139633730");
extern const unsigned char ref_data_004a9c88_004a9c88[] __asm__("ccm_4441545f3030346139633838");
extern const unsigned char ref_data_004a9d80_004a9d80[] __asm__("ccm_5054525f4441545f3030346139643830");
extern const unsigned char ref_a_lz_004a8d90[] __asm__("ccm_735f28246c3a7a292b5f3030346138643930");
extern const unsigned char ref_data_004a9eb0_004a9eb0[] __asm__("ccm_4441545f3030346139656230");
extern const unsigned char ref_data_004a9d00_004a9d00[] __asm__("ccm_5054525f4441545f3030346139643030");
extern const unsigned char ref_data_004a9d08_004a9d08[] __asm__("ccm_5054525f4441545f3030346139643038");
extern const unsigned char ref_data_004a9d18_004a9d18[] __asm__("ccm_5054525f4441545f3030346139643138");
extern const unsigned char ref_data_004a9d20_004a9d20[] __asm__("ccm_5054525f4441545f3030346139643230");
extern const unsigned char ref_data_004a9ed0_004a9ed0[] __asm__("ccm_4441545f3030346139656430");
extern const unsigned char ref_data_004a9ee8_004a9ee8[] __asm__("ccm_4441545f3030346139656538");
extern const unsigned char ref_data_004a9f00_004a9f00[] __asm__("ccm_4441545f3030346139663030");
extern const unsigned char ref_data_004a9f18_004a9f18[] __asm__("ccm_4441545f3030346139663138");
extern const unsigned char ref_data_004a9f30_004a9f30[] __asm__("ccm_5054525f4441545f3030346139663330");
extern const unsigned char ref_data_004a9d38_004a9d38[] __asm__("ccm_5054525f4441545f3030346139643338");
extern const unsigned char ref_data_004a9f38_004a9f38[] __asm__("ccm_5054525f4441545f3030346139663338");
extern const unsigned char ref_data_004a9d40_004a9d40[] __asm__("ccm_5054525f4441545f3030346139643430");
extern const unsigned char ref_data_004a9f40_004a9f40[] __asm__("ccm_5054525f4441545f3030346139663430");
extern const unsigned char ref_data_004a9d48_004a9d48[] __asm__("ccm_5054525f4441545f3030346139643438");
extern const unsigned char ref_data_004a9f48_004a9f48[] __asm__("ccm_5054525f4441545f3030346139663438");
extern const unsigned char ref_data_004a9d50_004a9d50[] __asm__("ccm_5054525f4441545f3030346139643530");
extern const unsigned char ref_data_004a9f50_004a9f50[] __asm__("ccm_4441545f3030346139663530");
extern const unsigned char ref_data_004a9f68_004a9f68[] __asm__("ccm_4441545f3030346139663638");
extern const unsigned char ref_data_004a9f80_004a9f80[] __asm__("ccm_4441545f3030346139663830");
extern const unsigned char ref_data_004a9f98_004a9f98[] __asm__("ccm_4441545f3030346139663938");
extern const unsigned char ref_a_lz_0_004a8d98[] __asm__("ccm_735f2d28246c3a7a295f3030346138643938");
extern const unsigned char ref_data_004a9ff0_004a9ff0[] __asm__("ccm_4441545f3030346139666630");
extern const unsigned char ref_data_004aa010_004aa010[] __asm__("ccm_4441545f3030346161303130");
extern const unsigned char ref_data_004aa028_004aa028[] __asm__("ccm_4441545f3030346161303238");
extern const unsigned char ref_data_004aa040_004aa040[] __asm__("ccm_4441545f3030346161303430");
extern const unsigned char ref_data_004aa058_004aa058[] __asm__("ccm_4441545f3030346161303538");
extern const unsigned char ref_data_004a9d70_004a9d70[] __asm__("ccm_5054525f4441545f3030346139643730");
extern const unsigned char ref_a_rl_004ab5cc[] __asm__("ccm_735f7b24727d28246c295f3030346162356363");
extern const unsigned char ref_data_004aa0c0_004aa0c0[] __asm__("ccm_4441545f3030346161306330");
extern const unsigned char ref_data_004a9da0_004a9da0[] __asm__("ccm_5054525f4441545f3030346139646130");
extern const unsigned char ref_a_rl_0_004ab5d8[] __asm__("ccm_735f7b24727d28246c295f3030346162356438");
extern const unsigned char ref_data_004aa0e8_004aa0e8[] __asm__("ccm_4441545f3030346161306538");
extern const unsigned char ref_data_004a9db0_004a9db0[] __asm__("ccm_5054525f4441545f3030346139646230");
extern const unsigned char ref_a_rl_1_004ab5e4[] __asm__("ccm_735f7b24727d28246c295f3030346162356534");
extern const unsigned char ref_data_004aa108_004aa108[] __asm__("ccm_4441545f3030346161313038");
extern const unsigned char ref_data_004a95d8_004a95d8[] __asm__("ccm_5054525f4441545f3030346139356438");
extern const unsigned char ref_a_rl_2_004ab5f0[] __asm__("ccm_735f7b24727d7b246c7d5f3030346162356630");
extern const unsigned char ref_data_004aa128_004aa128[] __asm__("ccm_4441545f3030346161313238");
extern const unsigned char ref_a_rl_3_004ab5fc[] __asm__("ccm_735f287b24727d2c246c295f3030346162356663");
extern const unsigned char ref_data_004a9690_004a9690[] __asm__("ccm_5054525f4441545f3030346139363930");
extern const unsigned char ref_a_lw_004ab608[] __asm__("ccm_4441545f3030346162363038");
extern const unsigned char ref_data_004a9608_004a9608[] __asm__("ccm_5054525f4441545f3030346139363038");
extern const unsigned char ref_a_ll_004ab610[] __asm__("ccm_4441545f3030346162363130");
extern const unsigned char ref_data_004aa160_004aa160[] __asm__("ccm_4441545f3030346161313630");
extern const unsigned char ref_data_004aa178_004aa178[] __asm__("ccm_4441545f3030346161313738");
extern const unsigned char ref_a_lw2_004ab618[] __asm__("ccm_735f246c2e572a325f3030346162363138");
extern const unsigned char ref_a_lw4_004ab620[] __asm__("ccm_735f246c2e572a345f3030346162363230");
extern const unsigned char ref_data_004a9d10_004a9d10[] __asm__("ccm_5054525f4441545f3030346139643130");
extern const unsigned char ref_a_lw8_004ab628[] __asm__("ccm_735f246c2e572a385f3030346162363238");
extern const unsigned char ref_a_ll2_004ab630[] __asm__("ccm_735f246c2e4c2a325f3030346162363330");
extern const unsigned char ref_a_ll4_004ab638[] __asm__("ccm_735f246c2e4c2a345f3030346162363338");
extern const unsigned char ref_a_ll8_004ab640[] __asm__("ccm_735f246c2e4c2a385f3030346162363430");
extern const unsigned char ref_data_004a9dc0_004a9dc0[] __asm__("ccm_5054525f4441545f3030346139646330");
extern const unsigned char ref_a2_rl_004ab648[] __asm__("ccm_735f7b322a24727d282c7b246c7d295f3030346162363438");
extern const unsigned char ref_data_004a9dc8_004a9dc8[] __asm__("ccm_5054525f4441545f3030346139646338");
extern const unsigned char ref_a4_rl_004ab658[] __asm__("ccm_735f7b342a24727d282c7b246c7d295f3030346162363538");
extern const unsigned char ref_data_004a9dd0_004a9dd0[] __asm__("ccm_5054525f4441545f3030346139646430");
extern const unsigned char ref_a8_rl_004ab668[] __asm__("ccm_735f7b382a24727d282c7b246c7d295f3030346162363638");
extern const unsigned char ref_data_004aa248_004aa248[] __asm__("ccm_4441545f3030346161323438");
extern const unsigned char ref_data_004aa260_004aa260[] __asm__("ccm_4441545f3030346161323630");
extern const unsigned char ref_data_004aa278_004aa278[] __asm__("ccm_4441545f3030346161323738");
extern const unsigned char ref_data_004aa290_004aa290[] __asm__("ccm_5054525f4441545f3030346161323930");
extern const unsigned char ref_data_004aa298_004aa298[] __asm__("ccm_5054525f4441545f3030346161323938");
extern const unsigned char ref_data_004aa2a0_004aa2a0[] __asm__("ccm_5054525f4441545f3030346161326130");
extern const unsigned char ref_data_004aa2a8_004aa2a8[] __asm__("ccm_4441545f3030346161326138");
extern const unsigned char ref_data_004aa2f0_004aa2f0[] __asm__("ccm_4441545f3030346161326630");
extern const unsigned char ref_data_004aa2c0_004aa2c0[] __asm__("ccm_4441545f3030346161326330");
extern const unsigned char ref_data_004aa308_004aa308[] __asm__("ccm_4441545f3030346161333038");
extern const unsigned char ref_data_004aa2d8_004aa2d8[] __asm__("ccm_4441545f3030346161326438");
extern const unsigned char ref_data_004aa320_004aa320[] __asm__("ccm_4441545f3030346161333230");
extern const unsigned char ref_data_004aa338_004aa338[] __asm__("ccm_5054525f4441545f3030346161333338");
extern const unsigned char ref_a_l1_l2_w2_004ab678[] __asm__("ccm_735f7b246c3a317d282c7b246c3a322e572a327d295f3030346162363738");
extern const unsigned char ref_data_004aa348_004aa348[] __asm__("ccm_5054525f4441545f3030346161333438");
extern const unsigned char ref_a_l1_l2_w4_004ab68c[] __asm__("ccm_735f7b246c3a317d282c7b246c3a322e572a347d295f3030346162363863");
extern const unsigned char ref_data_004aa358_004aa358[] __asm__("ccm_5054525f4441545f3030346161333538");
extern const unsigned char ref_a_l1_l2_w8_004ab6a0[] __asm__("ccm_735f7b246c3a317d282c7b246c3a322e572a387d295f3030346162366130");
extern const unsigned char ref_a2_rl_0_004ab6b4[] __asm__("ccm_735f7b322a24727d282c7b246c7d295f3030346162366234");
extern const unsigned char ref_a4_rl_0_004ab6c4[] __asm__("ccm_735f7b342a24727d282c7b246c7d295f3030346162366334");
extern const unsigned char ref_a8_rl_0_004ab6d4[] __asm__("ccm_735f7b382a24727d282c7b246c7d295f3030346162366434");
extern const unsigned char ref_data_004aa3b0_004aa3b0[] __asm__("ccm_4441545f3030346161336230");
extern const unsigned char ref_data_004aa3c8_004aa3c8[] __asm__("ccm_4441545f3030346161336338");
extern const unsigned char ref_data_004aa3e0_004aa3e0[] __asm__("ccm_4441545f3030346161336530");
extern const unsigned char ref_data_004aa3f8_004aa3f8[] __asm__("ccm_5054525f4441545f3030346161336638");
extern const unsigned char ref_a_l1_l2_l2_004ab6e4[] __asm__("ccm_735f7b246c3a317d282c7b246c3a322e4c2a327d295f3030346162366534");
extern const unsigned char ref_data_004aa400_004aa400[] __asm__("ccm_5054525f4441545f3030346161343030");
extern const unsigned char ref_a_l1_l2_l4_004ab6f8[] __asm__("ccm_735f7b246c3a317d282c7b246c3a322e4c2a347d295f3030346162366638");
extern const unsigned char ref_data_004aa408_004aa408[] __asm__("ccm_5054525f4441545f3030346161343038");
extern const unsigned char ref_a_l1_l2_l8_004ab70c[] __asm__("ccm_735f7b246c3a317d282c7b246c3a322e4c2a387d295f3030346162373063");
extern const unsigned char ref_data_004aa368_004aa368[] __asm__("ccm_4441545f3030346161333638");
extern const unsigned char ref_data_004aa380_004aa380[] __asm__("ccm_4441545f3030346161333830");
extern const unsigned char ref_data_004aa398_004aa398[] __asm__("ccm_4441545f3030346161333938");
extern const unsigned char ref_data_004aa410_004aa410[] __asm__("ccm_4441545f3030346161343130");
extern const unsigned char ref_data_004aa428_004aa428[] __asm__("ccm_4441545f3030346161343238");
extern const unsigned char ref_data_004aa440_004aa440[] __asm__("ccm_4441545f3030346161343430");
extern const unsigned char ref_data_004aa190_004aa190[] __asm__("ccm_5054525f4441545f3030346161313930");
extern const unsigned char ref_data_004a9d60_004a9d60[] __asm__("ccm_5054525f4441545f3030346139643630");
extern const unsigned char ref_a_rl_4_004ab720[] __asm__("ccm_735f7b24727d282c7b246c7d295f3030346162373230");
extern const unsigned char ref_a0_l_004ab72c[] __asm__("ccm_4441545f3030346162373263");
extern const unsigned char ref_data_004aa458_004aa458[] __asm__("ccm_5054525f4441545f3030346161343538");
extern const unsigned char ref_a_l1_l2_004ab738[] __asm__("ccm_4441545f3030346162373338");
extern const unsigned char ref_data_004aa478_004aa478[] __asm__("ccm_4441545f3030346161343738");
extern const unsigned char ref_data_004aa490_004aa490[] __asm__("ccm_4441545f3030346161343930");
extern const unsigned char ref_data_004a9d90_004a9d90[] __asm__("ccm_5054525f4441545f3030346139643930");
extern const unsigned char ref_a_rl_5_004ab748[] __asm__("ccm_735f7b24727d282c7b246c7d295f3030346162373438");
extern const unsigned char ref_data_004aa4d0_004aa4d0[] __asm__("ccm_4441545f3030346161346430");
extern const unsigned char ref_data_004a9d98_004a9d98[] __asm__("ccm_5054525f4441545f3030346139643938");
extern const unsigned char ref_a_rl_6_004ab754[] __asm__("ccm_735f7b24727d282c7b246c7d295f3030346162373534");
extern const unsigned char ref_data_004aa4f8_004aa4f8[] __asm__("ccm_4441545f3030346161346638");
extern const unsigned char ref_a_rl_7_004ab760[] __asm__("ccm_735f7b24727d287b246c7d2c295f3030346162373630");
extern const unsigned char ref_a0_l_0_004ab76c[] __asm__("ccm_4441545f3030346162373663");
extern const unsigned char ref_data_004aa520_004aa520[] __asm__("ccm_4441545f3030346161353230");
extern const unsigned char ref_data_004aa538_004aa538[] __asm__("ccm_4441545f3030346161353338");
extern const unsigned char ref_a_rl_8_004ab778[] __asm__("ccm_735f7b24727d287b246c7d2c295f3030346162373738");
extern const unsigned char ref_data_004aa560_004aa560[] __asm__("ccm_4441545f3030346161353630");
extern const unsigned char ref_a_rl_9_004ab784[] __asm__("ccm_735f7b24727d287b246c7d2c295f3030346162373834");
extern const unsigned char ref_data_004aa588_004aa588[] __asm__("ccm_4441545f3030346161353838");
extern const unsigned char ref_a_lr_004ab790[] __asm__("ccm_735f246c2c24725f3030346162373930");
extern const unsigned char ref_data_004aa5b0_004aa5b0[] __asm__("ccm_4441545f3030346161356230");
extern const unsigned char ref_data_004aa550_004aa550[] __asm__("ccm_5054525f4441545f3030346161353530");
extern const unsigned char ref_a_l1_l2_r_004ab798[] __asm__("ccm_735f7b246c3a317d28246c3a322c2472295f3030346162373938");
extern const unsigned char ref_data_004aa4c0_004aa4c0[] __asm__("ccm_5054525f4441545f3030346161346330");
extern const unsigned char ref_a_r1_lr2_004ab7a8[] __asm__("ccm_735f7b24723a317d28246c2c24723a32295f3030346162376138");
extern const unsigned char ref_data_004aa5c8_004aa5c8[] __asm__("ccm_5054525f4441545f3030346161356338");
extern const unsigned char ref_a_lr_0_004ab7b8[] __asm__("ccm_735f7b246c7d282472295f3030346162376238");
extern const unsigned char ref_a0_l_1_004ab7c4[] __asm__("ccm_4441545f3030346162376334");
extern const unsigned char ref_data_004aa5d0_004aa5d0[] __asm__("ccm_4441545f3030346161356430");
extern const unsigned char ref_data_004aa5e8_004aa5e8[] __asm__("ccm_4441545f3030346161356538");
extern const unsigned char ref_data_004aa600_004aa600[] __asm__("ccm_4441545f3030346161363030");
extern const unsigned char ref_data_004aa618_004aa618[] __asm__("ccm_4441545f3030346161363138");
extern const unsigned char ref_data_004aa578_004aa578[] __asm__("ccm_5054525f4441545f3030346161353738");
extern const unsigned char ref_a_l1_l2_r_0_004ab7cc[] __asm__("ccm_735f7b246c3a317d28246c3a322c2472295f3030346162376363");
extern const unsigned char ref_data_004aa4e8_004aa4e8[] __asm__("ccm_5054525f4441545f3030346161346538");
extern const unsigned char ref_a_r1_lr2_0_004ab7dc[] __asm__("ccm_735f7b24723a317d28246c2c24723a32295f3030346162376463");
extern const unsigned char ref_a_lr_1_004ab7ec[] __asm__("ccm_735f7b246c7d282472295f3030346162376563");
extern const unsigned char ref_data_004aa648_004aa648[] __asm__("ccm_4441545f3030346161363438");
extern const unsigned char ref_data_004aa660_004aa660[] __asm__("ccm_4441545f3030346161363630");
extern const unsigned char ref_data_004aa678_004aa678[] __asm__("ccm_4441545f3030346161363738");
extern const unsigned char ref_data_004aa5a0_004aa5a0[] __asm__("ccm_5054525f4441545f3030346161356130");
extern const unsigned char ref_a_l1_l2_r_1_004ab7f8[] __asm__("ccm_735f7b246c3a317d28246c3a322c2472295f3030346162376638");
extern const unsigned char ref_data_004aa510_004aa510[] __asm__("ccm_5054525f4441545f3030346161353130");
extern const unsigned char ref_a_r1_lr2_1_004ab808[] __asm__("ccm_735f7b24723a317d28246c2c24723a32295f3030346162383038");
extern const unsigned char ref_a_lr_2_004ab818[] __asm__("ccm_735f7b246c7d282472295f3030346162383138");
extern const unsigned char ref_data_004aa6a8_004aa6a8[] __asm__("ccm_4441545f3030346161366138");
extern const unsigned char ref_data_004aa6c0_004aa6c0[] __asm__("ccm_4441545f3030346161366330");
extern const unsigned char ref_data_004aa6d8_004aa6d8[] __asm__("ccm_4441545f3030346161366438");
extern const unsigned char ref_a0_w_004ab824[] __asm__("ccm_4441545f3030346162383234");
extern const unsigned char ref_a0_w_0_004ab82c[] __asm__("ccm_4441545f3030346162383263");
extern const unsigned char ref_data_004aa708_004aa708[] __asm__("ccm_4441545f3030346161373038");
extern const unsigned char ref_data_004aa738_004aa738[] __asm__("ccm_4441545f3030346161373338");
extern const unsigned char ref_data_004aa720_004aa720[] __asm__("ccm_4441545f3030346161373230");
extern const unsigned char ref_data_004aa750_004aa750[] __asm__("ccm_4441545f3030346161373530");
extern const unsigned char ref_data_004aa768_004aa768[] __asm__("ccm_4441545f3030346161373638");
extern const unsigned char ref_data_004aa780_004aa780[] __asm__("ccm_4441545f3030346161373830");
extern const unsigned char ref_data_004aa7e0_004aa7e0[] __asm__("ccm_4441545f3030346161376530");
extern const unsigned char ref_a0_zpc_004ab834[] __asm__("ccm_4441545f3030346162383334");
extern const unsigned char ref_data_004aa810_004aa810[] __asm__("ccm_4441545f3030346161383130");
extern const unsigned char ref_data_004ab840_004ab840[] __asm__("ccm_4441545f3030346162383430");
extern const unsigned char ref_data_004aa0d8_004aa0d8[] __asm__("ccm_5054525f4441545f3030346161306438");
extern const unsigned char ref_a_l0_004ab848[] __asm__("ccm_4441545f3030346162383438");
extern const unsigned char ref_data_004aa100_004aa100[] __asm__("ccm_5054525f4441545f3030346161313030");
extern const unsigned char ref_a_l0_0_004ab850[] __asm__("ccm_4441545f3030346162383530");
extern const unsigned char ref_data_004aa120_004aa120[] __asm__("ccm_5054525f4441545f3030346161313230");
extern const unsigned char ref_a_l0_1_004ab858[] __asm__("ccm_4441545f3030346162383538");
extern const unsigned char ref_data_004aa630_004aa630[] __asm__("ccm_5054525f4441545f3030346161363330");
extern const unsigned char ref_a_l0_2_004ab860[] __asm__("ccm_4441545f3030346162383630");
extern const unsigned char ref_data_004aa640_004aa640[] __asm__("ccm_5054525f4441545f3030346161363430");
extern const unsigned char ref_a_l0_3_004ab868[] __asm__("ccm_4441545f3030346162383638");
extern const unsigned char ref_data_004aa690_004aa690[] __asm__("ccm_5054525f4441545f3030346161363930");
extern const unsigned char ref_a_l0_4_004ab870[] __asm__("ccm_4441545f3030346162383730");
extern const unsigned char ref_data_004aa6f0_004aa6f0[] __asm__("ccm_5054525f4441545f3030346161366630");
extern const unsigned char ref_a_l0_5_004ab878[] __asm__("ccm_4441545f3030346162383738");
extern const unsigned char ref_data_004aa6a0_004aa6a0[] __asm__("ccm_5054525f4441545f3030346161366130");
extern const unsigned char ref_a_l0_6_004ab880[] __asm__("ccm_4441545f3030346162383830");
extern const unsigned char ref_data_004aa700_004aa700[] __asm__("ccm_5054525f4441545f3030346161373030");
extern const unsigned char ref_a_l0_7_004ab888[] __asm__("ccm_4441545f3030346162383838");
extern const unsigned char ref_data_004aa7c8_004aa7c8[] __asm__("ccm_5054525f4441545f3030346161376338");
extern const unsigned char ref_data_004aa140_004aa140[] __asm__("ccm_5054525f4441545f3030346161313430");
extern const unsigned char ref_a_l0_8_004ab890[] __asm__("ccm_4441545f3030346162383930");
extern const unsigned char ref_data_004aa828_004aa828[] __asm__("ccm_5054525f4441545f3030346161383238");
extern const unsigned char ref_data_004a9fb0_004a9fb0[] __asm__("ccm_5054525f4441545f3030346139666230");
extern const unsigned char ref_data_004a9fc0_004a9fc0[] __asm__("ccm_5054525f4441545f3030346139666330");
extern const unsigned char ref_data_004a9fd0_004a9fd0[] __asm__("ccm_5054525f4441545f3030346139666430");
extern const unsigned char ref_data_004a9fe0_004a9fe0[] __asm__("ccm_5054525f4441545f3030346139666530");
extern const unsigned char ref_data_004aa070_004aa070[] __asm__("ccm_5054525f4441545f3030346161303730");
extern const unsigned char ref_data_004aa080_004aa080[] __asm__("ccm_5054525f4441545f3030346161303830");
extern const unsigned char ref_data_004aa090_004aa090[] __asm__("ccm_5054525f4441545f3030346161303930");
extern const unsigned char ref_data_004aa0a0_004aa0a0[] __asm__("ccm_5054525f4441545f3030346161306130");
extern const unsigned char ref_data_004a94c0_004a94c0[] __asm__("ccm_5054525f4441545f3030346139346330");
extern const unsigned char ref_data_004ab898_004ab898[] __asm__("ccm_4441545f3030346162383938");
extern const unsigned char ref_data_004ab8a0_004ab8a0[] __asm__("ccm_4441545f3030346162386130");
extern const unsigned char ref_data_004a95c8_004a95c8[] __asm__("ccm_5054525f4441545f3030346139356338");
extern const unsigned char ref_data_004ab8a8_004ab8a8[] __asm__("ccm_4441545f3030346162386138");
extern const unsigned char ref_data_004aa800_004aa800[] __asm__("ccm_5054525f4441545f3030346161383030");
extern const unsigned char ref_a0_5_004ab8b0[] __asm__("ccm_4441545f3030346162386230");
extern const unsigned char ref_a0_6_004ab8b4[] __asm__("ccm_4441545f3030346162386234");
extern const unsigned char ref_data_004aa7a8_004aa7a8[] __asm__("ccm_5054525f4441545f3030346161376138");
extern const unsigned char ref_data_004ab8b8_004ab8b8[] __asm__("ccm_4441545f3030346162386238");
extern const unsigned char ref_a0_7_004ab8bc[] __asm__("ccm_4441545f3030346162386263");
extern const unsigned char ref_data_004aa7b8_004aa7b8[] __asm__("ccm_5054525f4441545f3030346161376238");
extern const unsigned char ref_data_004ab8c0_004ab8c0[] __asm__("ccm_4441545f3030346162386330");
extern const unsigned char ref_a0_8_004ab8c4[] __asm__("ccm_4441545f3030346162386334");
extern const unsigned char ref_a0_9_004ab8c8[] __asm__("ccm_4441545f3030346162386338");
extern const unsigned char ref_data_004aaab8_004aaab8[] __asm__("ccm_4441545f3030346161616238");
extern const unsigned char ref_data_004aaad0_004aaad0[] __asm__("ccm_4441545f3030346161616430");
extern const unsigned char ref_data_004aaae8_004aaae8[] __asm__("ccm_4441545f3030346161616538");
extern const unsigned char ref_data_004aab00_004aab00[] __asm__("ccm_4441545f3030346161623030");
extern const unsigned char ref_data_004aab18_004aab18[] __asm__("ccm_4441545f3030346161623138");
extern const unsigned char ref_data_004aa968_004aa968[] __asm__("ccm_4441545f3030346161393638");
extern const unsigned char ref_data_004aa980_004aa980[] __asm__("ccm_4441545f3030346161393830");
extern const unsigned char ref_data_004aa998_004aa998[] __asm__("ccm_4441545f3030346161393938");
extern const unsigned char ref_data_004aaa58_004aaa58[] __asm__("ccm_4441545f3030346161613538");
extern const unsigned char ref_data_004aaa70_004aaa70[] __asm__("ccm_4441545f3030346161613730");
extern const unsigned char ref_data_004aaa88_004aaa88[] __asm__("ccm_4441545f3030346161613838");
extern const unsigned char ref_data_004aaaa0_004aaaa0[] __asm__("ccm_4441545f3030346161616130");
extern const unsigned char ref_data_004aa920_004aa920[] __asm__("ccm_4441545f3030346161393230");
extern const unsigned char ref_data_004aa890_004aa890[] __asm__("ccm_4441545f3030346161383930");
extern const unsigned char ref_data_004aa848_004aa848[] __asm__("ccm_4441545f3030346161383438");
extern const unsigned char ref_data_004aa8a8_004aa8a8[] __asm__("ccm_4441545f3030346161386138");
extern const unsigned char ref_data_004aa830_004aa830[] __asm__("ccm_4441545f3030346161383330");
extern const unsigned char ref_data_004aa8c0_004aa8c0[] __asm__("ccm_4441545f3030346161386330");
extern const unsigned char ref_data_004aa860_004aa860[] __asm__("ccm_4441545f3030346161383630");
extern const unsigned char ref_data_004aa8f0_004aa8f0[] __asm__("ccm_4441545f3030346161386630");
extern const unsigned char ref_data_004aa8d8_004aa8d8[] __asm__("ccm_4441545f3030346161386438");
extern const unsigned char ref_data_004aa878_004aa878[] __asm__("ccm_4441545f3030346161383738");
extern const unsigned char ref_data_004aa908_004aa908[] __asm__("ccm_4441545f3030346161393038");
extern const unsigned char ref_data_004aa950_004aa950[] __asm__("ccm_4441545f3030346161393530");
extern const unsigned char ref_data_004aa938_004aa938[] __asm__("ccm_4441545f3030346161393338");
extern const unsigned char ref_data_004aac80_004aac80[] __asm__("ccm_5054525f4441545f3030346161633830");
extern const unsigned char ref_data_004aac98_004aac98[] __asm__("ccm_5054525f4441545f3030346161633938");
extern const unsigned char ref_data_004aacb0_004aacb0[] __asm__("ccm_5054525f4441545f3030346161636230");
extern const unsigned char ref_data_004aacc8_004aacc8[] __asm__("ccm_5054525f4441545f3030346161636338");
extern const unsigned char ref_data_004aace8_004aace8[] __asm__("ccm_5054525f4441545f3030346161636538");
extern const unsigned char ref_data_004aad08_004aad08[] __asm__("ccm_5054525f4441545f3030346161643038");
extern const unsigned char ref_data_004aa9e0_004aa9e0[] __asm__("ccm_4441545f3030346161396530");
extern const unsigned char ref_data_004aae50_004aae50[] __asm__("ccm_4441545f3030346161653530");
extern const unsigned char ref_data_004aa9f8_004aa9f8[] __asm__("ccm_4441545f3030346161396638");
extern const unsigned char ref_data_004aae68_004aae68[] __asm__("ccm_4441545f3030346161653638");
extern const unsigned char ref_data_004aaa10_004aaa10[] __asm__("ccm_4441545f3030346161613130");
extern const unsigned char ref_data_004aae98_004aae98[] __asm__("ccm_4441545f3030346161653938");
extern const unsigned char ref_data_004aaa28_004aaa28[] __asm__("ccm_4441545f3030346161613238");
extern const unsigned char ref_data_004aa9b0_004aa9b0[] __asm__("ccm_4441545f3030346161396230");
extern const unsigned char ref_data_004aaec8_004aaec8[] __asm__("ccm_4441545f3030346161656338");
extern const unsigned char ref_data_004aaee0_004aaee0[] __asm__("ccm_4441545f3030346161656530");
extern const unsigned char ref_data_004aab30_004aab30[] __asm__("ccm_4441545f3030346161623330");
extern const unsigned char ref_data_004aab48_004aab48[] __asm__("ccm_4441545f3030346161623438");
extern const unsigned char ref_data_004aaa40_004aaa40[] __asm__("ccm_4441545f3030346161613430");
extern const unsigned char ref_data_004aa9c8_004aa9c8[] __asm__("ccm_4441545f3030346161396338");
extern const unsigned char ref_data_004aada8_004aada8[] __asm__("ccm_4441545f3030346161646138");
extern const unsigned char ref_data_004aadc0_004aadc0[] __asm__("ccm_4441545f3030346161646330");
extern const unsigned char ref_data_004aaf70_004aaf70[] __asm__("ccm_5054525f4441545f3030346161663730");
extern const unsigned char ref_data_004aaf88_004aaf88[] __asm__("ccm_5054525f4441545f3030346161663838");
extern const unsigned char ref_data_004ab038_004ab038[] __asm__("ccm_4441545f3030346162303338");
extern const unsigned char ref_data_004ab050_004ab050[] __asm__("ccm_4441545f3030346162303530");
extern const unsigned char ref_data_004ab078_004ab078[] __asm__("ccm_5054525f4441545f3030346162303738");
extern const unsigned char ref_data_004ab090_004ab090[] __asm__("ccm_4441545f3030346162303930");
extern const unsigned char ref_data_004ab0a8_004ab0a8[] __asm__("ccm_4441545f3030346162306138");
extern const unsigned char ref_data_004ab0d0_004ab0d0[] __asm__("ccm_5054525f4441545f3030346162306430");
extern const unsigned char ref_data_004ab0f0_004ab0f0[] __asm__("ccm_4441545f3030346162306630");
extern const unsigned char ref_data_004ab108_004ab108[] __asm__("ccm_4441545f3030346162313038");
extern const unsigned char ref_data_004ab130_004ab130[] __asm__("ccm_5054525f4441545f3030346162313330");
extern const unsigned char ref_data_004ab150_004ab150[] __asm__("ccm_4441545f3030346162313530");
extern const unsigned char ref_data_004ab168_004ab168[] __asm__("ccm_4441545f3030346162313638");
extern const unsigned char ref_data_004aad30_004aad30[] __asm__("ccm_4441545f3030346161643330");
extern const unsigned char ref_data_004ab190_004ab190[] __asm__("ccm_5054525f4441545f3030346162313930");
extern const unsigned char ref_data_004ab1a8_004ab1a8[] __asm__("ccm_4441545f3030346162316138");
extern const unsigned char ref_data_004ab1c0_004ab1c0[] __asm__("ccm_4441545f3030346162316330");
extern const unsigned char ref_data_004aad48_004aad48[] __asm__("ccm_4441545f3030346161643438");
extern const unsigned char ref_data_004ab1e8_004ab1e8[] __asm__("ccm_5054525f4441545f3030346162316538");
extern const unsigned char ref_data_004ab200_004ab200[] __asm__("ccm_4441545f3030346162323030");
extern const unsigned char ref_data_004ab218_004ab218[] __asm__("ccm_4441545f3030346162323138");
extern const unsigned char ref_data_004aad78_004aad78[] __asm__("ccm_4441545f3030346161643738");
extern const unsigned char ref_data_004ab240_004ab240[] __asm__("ccm_5054525f4441545f3030346162323430");
extern const unsigned char ref_data_004ab258_004ab258[] __asm__("ccm_4441545f3030346162323538");
extern const unsigned char ref_data_004ab270_004ab270[] __asm__("ccm_4441545f3030346162323730");
extern const unsigned char ref_data_004aad60_004aad60[] __asm__("ccm_4441545f3030346161643630");
extern const unsigned char ref_data_004ab2c0_004ab2c0[] __asm__("ccm_5054525f4441545f3030346162326330");
extern const unsigned char ref_data_004ab2d8_004ab2d8[] __asm__("ccm_4441545f3030346162326438");
extern const unsigned char ref_data_004ab2f0_004ab2f0[] __asm__("ccm_4441545f3030346162326630");
extern const unsigned char ref_data_004aad90_004aad90[] __asm__("ccm_4441545f3030346161643930");
extern const unsigned char ref_data_004aaef8_004aaef8[] __asm__("ccm_4441545f3030346161656638");
extern const unsigned char ref_data_004aaf10_004aaf10[] __asm__("ccm_4441545f3030346161663130");
extern const unsigned char ref_data_004aaf28_004aaf28[] __asm__("ccm_4441545f3030346161663238");
extern const unsigned char ref_data_004aaf40_004aaf40[] __asm__("ccm_4441545f3030346161663430");
extern const unsigned char ref_data_004aadf0_004aadf0[] __asm__("ccm_4441545f3030346161646630");
extern const unsigned char ref_data_004aae08_004aae08[] __asm__("ccm_4441545f3030346161653038");
extern const unsigned char ref_data_004aae20_004aae20[] __asm__("ccm_4441545f3030346161653230");
extern const unsigned char ref_data_004aaf58_004aaf58[] __asm__("ccm_4441545f3030346161663538");
extern const unsigned char ref_data_004ab368_004ab368[] __asm__("ccm_5054525f4441545f3030346162333638");
extern const unsigned char ref_data_004ab370_004ab370[] __asm__("ccm_4441545f3030346162333730");
extern const unsigned char ref_data_004ab388_004ab388[] __asm__("ccm_4441545f3030346162333838");
extern const unsigned char ref_data_004aae38_004aae38[] __asm__("ccm_4441545f3030346161653338");
extern const unsigned char ref_data_004aab90_004aab90[] __asm__("ccm_4441545f3030346161623930");
extern const unsigned char ref_data_004aab78_004aab78[] __asm__("ccm_4441545f3030346161623738");
extern const unsigned char ref_data_004aab60_004aab60[] __asm__("ccm_4441545f3030346161623630");
extern const unsigned char ref_data_004aaba8_004aaba8[] __asm__("ccm_4441545f3030346161626138");
extern const unsigned char ref_data_004aabf0_004aabf0[] __asm__("ccm_4441545f3030346161626630");
extern const unsigned char ref_data_004aabd8_004aabd8[] __asm__("ccm_4441545f3030346161626438");
extern const unsigned char ref_data_004aabc0_004aabc0[] __asm__("ccm_4441545f3030346161626330");
extern const unsigned char ref_data_004aac08_004aac08[] __asm__("ccm_4441545f3030346161633038");
extern const unsigned char ref_data_004a97a8_004a97a8[] __asm__("ccm_5054525f4441545f3030346139376138");
extern const unsigned char ref_data_004ab8cc_004ab8cc[] __asm__("ccm_4441545f3030346162386363");
extern const unsigned char ref_data_004a97b0_004a97b0[] __asm__("ccm_5054525f4441545f3030346139376230");
extern const unsigned char ref_data_004ab8d0_004ab8d0[] __asm__("ccm_4441545f3030346162386430");
extern const unsigned char ref_data_004ab8d4_004ab8d4[] __asm__("ccm_4441545f3030346162386434");
extern const unsigned char ref_data_004ab8d8_004ab8d8[] __asm__("ccm_4441545f3030346162386438");
extern const unsigned char ref_data_004ab8dc_004ab8dc[] __asm__("ccm_4441545f3030346162386463");
extern const unsigned char ref_data_004ab8e0_004ab8e0[] __asm__("ccm_4441545f3030346162386530");
extern const unsigned char ref_data_004a97b8_004a97b8[] __asm__("ccm_5054525f4441545f3030346139376238");
extern const unsigned char ref_data_004ab8e4_004ab8e4[] __asm__("ccm_4441545f3030346162386534");
extern const unsigned char ref_data_004ab3e8_004ab3e8[] __asm__("ccm_4441545f3030346162336538");
extern const unsigned char ref_data_004ab400_004ab400[] __asm__("ccm_4441545f3030346162343030");
extern const unsigned char ref_data_004ab418_004ab418[] __asm__("ccm_4441545f3030346162343138");
extern const unsigned char ref_data_004ab430_004ab430[] __asm__("ccm_4441545f3030346162343330");
extern const unsigned char ref_data_004ab448_004ab448[] __asm__("ccm_4441545f3030346162343438");
extern const unsigned char ref_data_004ab460_004ab460[] __asm__("ccm_4441545f3030346162343630");
extern const unsigned char ref_data_004ab478_004ab478[] __asm__("ccm_4441545f3030346162343738");
extern const unsigned char ref_data_004ab4f0_004ab4f0[] __asm__("ccm_5054525f4441545f3030346162346630");
extern const unsigned char ref_data_004ab510_004ab510[] __asm__("ccm_5054525f4441545f3030346162353130");
extern const unsigned char ref_data_004ab520_004ab520[] __asm__("ccm_5054525f4441545f3030346162353230");
extern const unsigned char ref_data_004ab540_004ab540[] __asm__("ccm_5054525f4441545f3030346162353430");
extern const unsigned char ref_a68000_0_004ac304[] __asm__("ccm_735f36383030305f3030346163333034");
extern const unsigned char ref_a68008_0_004ac30c[] __asm__("ccm_735f36383030385f3030346163333063");
extern const unsigned char ref_a68010_0_004ac314[] __asm__("ccm_735f36383031305f3030346163333134");
extern const unsigned char ref_a68012_0_004ac31c[] __asm__("ccm_735f36383031325f3030346163333163");
extern const unsigned char ref_a68020_0_004ac324[] __asm__("ccm_735f36383032305f3030346163333234");
extern const unsigned char ref_a68030_0_004ac32c[] __asm__("ccm_735f36383033305f3030346163333263");
extern const unsigned char ref_a68040_0_004ac334[] __asm__("ccm_735f36383034305f3030346163333334");
extern const unsigned char ref_a68060_0_004ac33c[] __asm__("ccm_735f36383036305f3030346163333363");
extern const unsigned char ref_a_mcf5102_0_004ac344[] __asm__("ccm_735f4d4346353130325f3030346163333434");
extern const unsigned char ref_a68302_0_004ac34c[] __asm__("ccm_735f36383330325f3030346163333463");
extern const unsigned char ref_a68306_0_004ac354[] __asm__("ccm_735f36383330365f3030346163333534");
extern const unsigned char ref_a68307_0_004ac35c[] __asm__("ccm_735f36383330375f3030346163333563");
extern const unsigned char ref_a68322_0_004ac364[] __asm__("ccm_735f36383332325f3030346163333634");
extern const unsigned char ref_a68328_0_004ac36c[] __asm__("ccm_735f36383332385f3030346163333663");
extern const unsigned char ref_a68356_0_004ac374[] __asm__("ccm_735f36383335365f3030346163333734");
extern const unsigned char ref_a_cpu32_0_004ac37c[] __asm__("ccm_735f43505533325f3030346163333763");
extern const unsigned char ref_a68330_0_004ac384[] __asm__("ccm_735f36383333305f3030346163333834");
extern const unsigned char ref_a68331_0_004ac38c[] __asm__("ccm_735f36383333315f3030346163333863");
extern const unsigned char ref_a68332_0_004ac394[] __asm__("ccm_735f36383333325f3030346163333934");
extern const unsigned char ref_a68f333_0_004ac39c[] __asm__("ccm_735f3638463333335f3030346163333963");
extern const unsigned char ref_a68334_0_004ac3a4[] __asm__("ccm_735f36383333345f3030346163336134");
extern const unsigned char ref_a68340_0_004ac3ac[] __asm__("ccm_735f36383334305f3030346163336163");
extern const unsigned char ref_a68341_0_004ac3b4[] __asm__("ccm_735f36383334315f3030346163336234");
extern const unsigned char ref_a_cpu32p_0_004ac3bc[] __asm__("ccm_735f4350553332505f3030346163336263");
extern const unsigned char ref_a68349_0_004ac3c4[] __asm__("ccm_735f36383334395f3030346163336334");
extern const unsigned char ref_a68360_0_004ac3cc[] __asm__("ccm_735f36383336305f3030346163336363");
extern const unsigned char ref_a68hc000_0_004ac3d4[] __asm__("ccm_735f363848433030305f3030346163336434");
extern const unsigned char ref_a68ec000_0_004ac3dc[] __asm__("ccm_735f363845433030305f3030346163336463");
extern const unsigned char ref_a68ec020_0_004ac3e4[] __asm__("ccm_735f363845433032305f3030346163336534");
extern const unsigned char ref_a68ec030_0_004ac3ec[] __asm__("ccm_735f363845433033305f3030346163336563");
extern const unsigned char ref_a68ec040_0_004ac3f4[] __asm__("ccm_735f363845433034305f3030346163336634");
extern const unsigned char ref_a68lc040_0_004ac3fc[] __asm__("ccm_735f36384c433034305f3030346163336663");
extern const unsigned char ref_a68ec060_0_004ac404[] __asm__("ccm_735f363845433036305f3030346163343034");
extern const unsigned char ref_a68lc060_0_004ac40c[] __asm__("ccm_735f36384c433036305f3030346163343063");
extern const unsigned char ref_a_scc68070_0_004ac414[] __asm__("ccm_735f53434336383037305f3030346163343134");
extern const unsigned char ref_a_tmp68301_0_004ac420[] __asm__("ccm_735f544d5036383330315f3030346163343230");
extern const unsigned char ref_a_tmp68303_0_004ac42c[] __asm__("ccm_735f544d5036383330335f3030346163343263");
extern const unsigned char ref_a_tmp68305_0_004ac438[] __asm__("ccm_735f544d5036383330355f3030346163343338");
extern const unsigned char ref_a68851_0_004ac444[] __asm__("ccm_735f36383835315f3030346163343434");
extern const unsigned char ref_a68881_0_004ac44c[] __asm__("ccm_735f36383838315f3030346163343463");
extern const unsigned char ref_a68882_0_004ac454[] __asm__("ccm_735f36383838325f3030346163343534");
extern const unsigned char ref_a6885168881_004ac45c[] __asm__("ccm_735f36383835312f36383838315f3030346163343563");
extern const unsigned char ref_a6885168882_004ac468[] __asm__("ccm_735f36383835312f36383838325f3030346163343638");
extern const unsigned char ref_a_cpu32_1_004ac474[] __asm__("ccm_735f43505533325f3030346163343734");
extern const unsigned char ref_a68330_1_004ac47c[] __asm__("ccm_735f36383333305f3030346163343763");
extern const unsigned char ref_a68331_1_004ac484[] __asm__("ccm_735f36383333315f3030346163343834");
extern const unsigned char ref_a68332_1_004ac48c[] __asm__("ccm_735f36383333325f3030346163343863");
extern const unsigned char ref_a68f333_1_004ac494[] __asm__("ccm_735f3638463333335f3030346163343934");
extern const unsigned char ref_a68334_1_004ac49c[] __asm__("ccm_735f36383333345f3030346163343963");
extern const unsigned char ref_a68340_1_004ac4a4[] __asm__("ccm_735f36383334305f3030346163346134");
extern const unsigned char ref_a68341_1_004ac4ac[] __asm__("ccm_735f36383334315f3030346163346163");
extern const unsigned char ref_a_cpu32p_1_004ac4b4[] __asm__("ccm_735f4350553332505f3030346163346234");
extern const unsigned char ref_a68349_1_004ac4bc[] __asm__("ccm_735f36383334395f3030346163346263");
extern const unsigned char ref_a68360_1_004ac4c4[] __asm__("ccm_735f36383336305f3030346163346334");
extern const unsigned char ref_a_cpu32x_0_004ac4cc[] __asm__("ccm_735f4350553332585f3030346163346363");
extern const unsigned char ref_a_mcf5200_004ac4d4[] __asm__("ccm_735f4d4346353230305f3030346163346434");
extern const unsigned char ref_a_mcf5202_004ac4dc[] __asm__("ccm_735f4d4346353230325f3030346163346463");
extern const unsigned char ref_a_mcf5203_004ac4e4[] __asm__("ccm_735f4d4346353230335f3030346163346534");
extern const unsigned char ref_a_mcf5204_004ac4ec[] __asm__("ccm_735f4d4346353230345f3030346163346563");
extern const unsigned char ref_a_mcf5206_004ac4f4[] __asm__("ccm_735f4d4346353230365f3030346163346634");
extern const unsigned char ref_a_mcf5206e_004ac4fc[] __asm__("ccm_735f4d434635323036455f3030346163346663");
extern const unsigned char ref_a_mcf5307_004ac508[] __asm__("ccm_735f4d4346353330375f3030346163353038");
extern const unsigned char ref_a20_004ac5cc[] __asm__("ccm_4441545f3030346163356363");
extern const unsigned char ref_data_004ad038_004ad038[] __asm__("ccm_4441545f3030346164303338");
extern const unsigned char ref_data_004acf98_004acf98[] __asm__("ccm_4441545f3030346163663938");
extern const unsigned char ref_data_004acf9c_004acf9c[] __asm__("ccm_4441545f3030346163663963");
extern const unsigned char ref_data_004acfa0_004acfa0[] __asm__("ccm_4441545f3030346163666130");
extern const unsigned char ref_data_004acfa4_004acfa4[] __asm__("ccm_4441545f3030346163666134");
extern const unsigned char ref_data_004acfa8_004acfa8[] __asm__("ccm_4441545f3030346163666138");
extern const unsigned char ref_data_004acfac_004acfac[] __asm__("ccm_4441545f3030346163666163");
extern const unsigned char ref_data_004acfb0_004acfb0[] __asm__("ccm_4441545f3030346163666230");
extern const unsigned char ref_data_004acfb4_004acfb4[] __asm__("ccm_4441545f3030346163666234");
extern const unsigned char ref_data_004acfb8_004acfb8[] __asm__("ccm_4441545f3030346163666238");
extern const unsigned char ref_data_004acfbc_004acfbc[] __asm__("ccm_4441545f3030346163666263");
extern const unsigned char ref_data_004acfc0_004acfc0[] __asm__("ccm_4441545f3030346163666330");
extern const unsigned char ref_data_004acfc4_004acfc4[] __asm__("ccm_4441545f3030346163666334");
extern const unsigned char ref_data_004acfc8_004acfc8[] __asm__("ccm_4441545f3030346163666338");
extern const unsigned char ref_data_004acfcc_004acfcc[] __asm__("ccm_4441545f3030346163666363");
extern const unsigned char ref_data_004acfd0_004acfd0[] __asm__("ccm_4441545f3030346163666430");
extern const unsigned char ref_data_004acfd4_004acfd4[] __asm__("ccm_4441545f3030346163666434");
extern const unsigned char ref_data_004acfd8_004acfd8[] __asm__("ccm_4441545f3030346163666438");
extern const unsigned char ref_data_004ae830_004ae830[] __asm__("ccm_4441545f3030346165383330");
extern const unsigned char ref_a_align_0_004ae834[] __asm__("ccm_735f414c49474e5f3030346165383334");
extern const unsigned char ref_a_ds_004ae83c[] __asm__("ccm_4441545f3030346165383363");
extern const unsigned char ref_a_db_004ae844[] __asm__("ccm_4441545f3030346165383434");
extern const unsigned char ref_a_dw_004ae84c[] __asm__("ccm_4441545f3030346165383463");
extern const unsigned char ref_a_dl_004ae854[] __asm__("ccm_4441545f3030346165383534");
extern const unsigned char ref_a_export_004ae85c[] __asm__("ccm_735f4558504f52545f3030346165383563");
extern const unsigned char ref_a_option_0_004ae868[] __asm__("ccm_735f4f5054494f4e5f3030346165383638");
extern const unsigned char ref_a_region_004ae874[] __asm__("ccm_735f524547494f4e5f3030346165383734");
extern const unsigned char ref_a_nop_004ae880[] __asm__("ccm_4441545f3030346165383830");
extern const unsigned char ref_data_004ae888_004ae888[] __asm__("ccm_4441545f3030346165383838");
extern const unsigned char ref_data_004ae88c_004ae88c[] __asm__("ccm_4441545f3030346165383863");
extern const unsigned char ref_data_004ae890_004ae890[] __asm__("ccm_4441545f3030346165383930");
extern const unsigned char ref_data_004ae894_004ae894[] __asm__("ccm_4441545f3030346165383934");
extern const unsigned char ref_data_004ae898_004ae898[] __asm__("ccm_4441545f3030346165383938");
extern const unsigned char ref_data_004ae89c_004ae89c[] __asm__("ccm_4441545f3030346165383963");
extern const unsigned char ref_data_004ae8a0_004ae8a0[] __asm__("ccm_4441545f3030346165386130");
extern const unsigned char ref_data_004ae8a4_004ae8a4[] __asm__("ccm_4441545f3030346165386134");
extern const unsigned char ref_data_004ae8a8_004ae8a8[] __asm__("ccm_4441545f3030346165386138");
extern const unsigned char ref_data_004ae8ac_004ae8ac[] __asm__("ccm_4441545f3030346165386163");
extern const unsigned char ref_a_ctor_0_004ae900[] __asm__("ccm_735f3a63746f725f3030346165393030");
extern const unsigned char ref_a_dtor_0_004ae908[] __asm__("ccm_735f3a64746f725f3030346165393038");
extern const unsigned char ref_a_copy_004ae910[] __asm__("ccm_735f3a636f70795f3030346165393130");
extern const unsigned char ref_a_asgn_004ae918[] __asm__("ccm_735f3a6173676e5f3030346165393138");
extern const unsigned char ref_a_tst_bl_004aeaf0[] __asm__("ccm_735f5453542e425f246c5f3030346165616630");
extern const unsigned char ref_a_tst_wl_004aeb00[] __asm__("ccm_735f5453542e575f246c5f3030346165623030");
extern const unsigned char ref_a_tst_ll_004aeb10[] __asm__("ccm_735f5453542e4c5f246c5f3030346165623130");
extern const unsigned char ref_data_004a95a0_004a95a0[] __asm__("ccm_5054525f4441545f3030346139356130");
extern const unsigned char ref_a_move_wl1_004aeb20[] __asm__("ccm_4441545f3030346165623230");
extern const unsigned char ref_data_004a95c0_004a95c0[] __asm__("ccm_5054525f4441545f3030346139356330");
extern const unsigned char ref_a_move_ll1_004aeb30[] __asm__("ccm_4441545f3030346165623330");
extern const unsigned char ref_data_004ab490_004ab490[] __asm__("ccm_5054525f4441545f3030346162343930");
extern const unsigned char ref_a_xntsts_yj1_tst_bd_004aeb40[] __asm__("ccm_4441545f3030346165623430");
extern const unsigned char ref_data_004ab4a0_004ab4a0[] __asm__("ccm_5054525f4441545f3030346162346130");
extern const unsigned char ref_a_xntstd_yj1_tst_bd_004aeb60[] __asm__("ccm_4441545f3030346165623630");
extern const unsigned char ref_data_004b0180_004b0180[] __asm__("ccm_4441545f3030346230313830");
extern const unsigned char ref_data_004b0198_004b0198[] __asm__("ccm_4441545f3030346230313938");
extern const unsigned char ref_data_004b01b0_004b01b0[] __asm__("ccm_4441545f3030346230316230");
extern const unsigned char ref_data_004b01c8_004b01c8[] __asm__("ccm_4441545f3030346230316338");
extern const unsigned char ref_data_004b01e0_004b01e0[] __asm__("ccm_4441545f3030346230316530");
extern const unsigned char ref_data_004b01f8_004b01f8[] __asm__("ccm_4441545f3030346230316638");
extern const unsigned char ref_data_004b0210_004b0210[] __asm__("ccm_4441545f3030346230323130");
extern const unsigned char ref_a_bftst_lol_004aeb80[] __asm__("ccm_4441545f3030346165623830");
extern const unsigned char ref_a_ftst_xl_004aeb98[] __asm__("ccm_735f465453542e585f246c5f3030346165623938");
extern const unsigned char ref_data_004aafe8_004aafe8[] __asm__("ccm_5054525f4441545f3030346161666538");
extern const unsigned char ref_a_ftst_sl_004aeba8[] __asm__("ccm_735f465453542e535f246c5f3030346165626138");
extern const unsigned char ref_data_004ab000_004ab000[] __asm__("ccm_5054525f4441545f3030346162303030");
extern const unsigned char ref_a_ftst_dl_004aebb8[] __asm__("ccm_735f465453542e445f246c5f3030346165626238");
extern const unsigned char ref_data_004a9e20_004a9e20[] __asm__("ccm_5054525f4441545f3030346139653230");
extern const unsigned char ref_a_btst_rl_004aebc8[] __asm__("ccm_735f425453545f2324722c246c5f3030346165626338");
extern const unsigned char ref_a_btst_lr_004aec50[] __asm__("ccm_735f425453545f23246c2c24725f3030346165633530");
extern const unsigned char ref_data_004a9358_004a9358[] __asm__("ccm_5054525f4441545f3030346139333538");
extern const unsigned char ref_data_004a9e28_004a9e28[] __asm__("ccm_5054525f4441545f3030346139653238");
extern const unsigned char ref_data_004ab2d0_004ab2d0[] __asm__("ccm_5054525f4441545f3030346162326430");
extern const unsigned char ref_data_004a9e30_004a9e30[] __asm__("ccm_5054525f4441545f3030346139653330");
extern const unsigned char ref_a_btst_rlx1_004aebe8[] __asm__("ccm_735f425453545f2324722c246c3a78315f3030346165626538");
extern const unsigned char ref_data_004a9e38_004a9e38[] __asm__("ccm_5054525f4441545f3030346139653338");
extern const unsigned char ref_a_btst_r8_l_004aebd8[] __asm__("ccm_735f425453545f2324722d382c246c5f3030346165626438");
extern const unsigned char ref_a_btst_lrx1_004aec70[] __asm__("ccm_735f425453545f23246c2c24723a78315f3030346165633730");
extern const unsigned char ref_a_btst_l8_r_004aec60[] __asm__("ccm_735f425453545f23246c2d382c24725f3030346165633630");
extern const unsigned char ref_data_004a93b8_004a93b8[] __asm__("ccm_5054525f4441545f3030346139336238");
extern const unsigned char ref_data_004a9e40_004a9e40[] __asm__("ccm_5054525f4441545f3030346139653430");
extern const unsigned char ref_data_004ab328_004ab328[] __asm__("ccm_5054525f4441545f3030346162333238");
extern const unsigned char ref_data_004a9e48_004a9e48[] __asm__("ccm_5054525f4441545f3030346139653438");
extern const unsigned char ref_a_btst_rlx3_004aec40[] __asm__("ccm_735f425453545f2324722c246c3a78335f3030346165633430");
extern const unsigned char ref_data_004a9e50_004a9e50[] __asm__("ccm_5054525f4441545f3030346139653530");
extern const unsigned char ref_a_btst_r8_lx2_004aec28[] __asm__("ccm_735f425453545f2324722d382c246c3a78325f3030346165633238");
extern const unsigned char ref_data_004a9e58_004a9e58[] __asm__("ccm_5054525f4441545f3030346139653538");
extern const unsigned char ref_a_btst_r0x10_lx1_004aec10[] __asm__("ccm_735f425453545f2324722d307831302c246c3a78315f3030346165633130");
extern const unsigned char ref_data_004a9e60_004a9e60[] __asm__("ccm_5054525f4441545f3030346139653630");
extern const unsigned char ref_a_btst_r0x18_l_004aebf8[] __asm__("ccm_735f425453545f2324722d307831382c246c5f3030346165626638");
extern const unsigned char ref_a_btst_lrx3_004aecc8[] __asm__("ccm_735f425453545f23246c2c24723a78335f3030346165636338");
extern const unsigned char ref_a_btst_l8_rx2_004aecb0[] __asm__("ccm_735f425453545f23246c2d382c24723a78325f3030346165636230");
extern const unsigned char ref_a_btst_l0x10_rx1_004aec98[] __asm__("ccm_735f425453545f23246c2d307831302c24723a78315f3030346165633938");
extern const unsigned char ref_a_btst_l0x18_r_004aec80[] __asm__("ccm_735f425453545f23246c2d307831382c24725f3030346165633830");
extern const unsigned char ref_data_004b02b0_004b02b0[] __asm__("ccm_4441545f3030346230326230");
extern const unsigned char ref_data_004b02c8_004b02c8[] __asm__("ccm_4441545f3030346230326338");
extern const unsigned char ref_data_004b02e0_004b02e0[] __asm__("ccm_4441545f3030346230326530");
extern const unsigned char ref_data_004b02f8_004b02f8[] __asm__("ccm_4441545f3030346230326638");
extern const unsigned char ref_data_004b0370_004b0370[] __asm__("ccm_4441545f3030346230333730");
extern const unsigned char ref_data_004b0388_004b0388[] __asm__("ccm_4441545f3030346230333838");
extern const unsigned char ref_data_004b0310_004b0310[] __asm__("ccm_4441545f3030346230333130");
extern const unsigned char ref_data_004b0328_004b0328[] __asm__("ccm_4441545f3030346230333238");
extern const unsigned char ref_data_004b0340_004b0340[] __asm__("ccm_4441545f3030346230333430");
extern const unsigned char ref_data_004b0358_004b0358[] __asm__("ccm_4441545f3030346230333538");
extern const unsigned char ref_data_004b03a0_004b03a0[] __asm__("ccm_4441545f3030346230336130");
extern const unsigned char ref_data_004b03b8_004b03b8[] __asm__("ccm_4441545f3030346230336238");
extern const unsigned char ref_data_004b03d0_004b03d0[] __asm__("ccm_4441545f3030346230336430");
extern const unsigned char ref_data_004b03e8_004b03e8[] __asm__("ccm_4441545f3030346230336538");
extern const unsigned char ref_data_004b0400_004b0400[] __asm__("ccm_4441545f3030346230343030");
extern const unsigned char ref_data_004b0418_004b0418[] __asm__("ccm_4441545f3030346230343138");
extern const unsigned char ref_data_004b0430_004b0430[] __asm__("ccm_4441545f3030346230343330");
extern const unsigned char ref_data_004b0448_004b0448[] __asm__("ccm_4441545f3030346230343438");
extern const unsigned char ref_data_004a9de0_004a9de0[] __asm__("ccm_5054525f4441545f3030346139646530");
extern const unsigned char ref_a_subq_brl_004aecd8[] __asm__("ccm_735f535542512e425f232d24722c246c5f3030346165636438");
extern const unsigned char ref_data_004a9dd8_004a9dd8[] __asm__("ccm_5054525f4441545f3030346139646438");
extern const unsigned char ref_a_addq_brl_004aece8[] __asm__("ccm_735f414444512e425f2324722c246c5f3030346165636538");
extern const unsigned char ref_data_004a92f8_004a92f8[] __asm__("ccm_5054525f4441545f3030346139326638");
extern const unsigned char ref_a_add_brl_004aecf8[] __asm__("ccm_735f4144442e425f24722c246c5f3030346165636638");
extern const unsigned char ref_data_004ab2b0_004ab2b0[] __asm__("ccm_5054525f4441545f3030346162326230");
extern const unsigned char ref_data_004aac20_004aac20[] __asm__("ccm_5054525f4441545f3030346161633230");
extern const unsigned char ref_a_subq_wrl_004aed08[] __asm__("ccm_735f535542512e575f232d24722c246c5f3030346165643038");
extern const unsigned char ref_a_addq_wrl_004aed28[] __asm__("ccm_735f414444512e575f2324722c246c5f3030346165643238");
extern const unsigned char ref_a_add_wrl_004aed18[] __asm__("ccm_735f4144442e575f24722c246c5f3030346165643138");
extern const unsigned char ref_data_004aac28_004aac28[] __asm__("ccm_5054525f4441545f3030346161633238");
extern const unsigned char ref_a_subq_lrl_004aed48[] __asm__("ccm_735f535542512e4c5f232d24722c246c5f3030346165643438");
extern const unsigned char ref_a_addq_lrl_004aed68[] __asm__("ccm_735f414444512e4c5f2324722c246c5f3030346165643638");
extern const unsigned char ref_a_lea_rll_004aed38[] __asm__("ccm_735f4c45415f247228246c292c246c5f3030346165643338");
extern const unsigned char ref_data_004aafa8_004aafa8[] __asm__("ccm_5054525f4441545f3030346161666138");
extern const unsigned char ref_a_add_lrl_004aed58[] __asm__("ccm_735f4144442e4c5f24722c246c5f3030346165643538");
extern const unsigned char ref_data_004ab318_004ab318[] __asm__("ccm_5054525f4441545f3030346162333138");
extern const unsigned char ref_a_imoveq_lr1_zadd_l_004aed78[] __asm__("ccm_735f24495f4d4f5645512e4c5f2324722c24315f245a5f4144442e4c5f24312c246c5f3030346165643738");
extern const unsigned char ref_data_004aac38_004aac38[] __asm__("ccm_5054525f4441545f3030346161633338");
extern const unsigned char ref_data_004ab4b8_004ab4b8[] __asm__("ccm_5054525f4441545f3030346162346238");
extern const unsigned char ref_a_xnaddes_yj2_004aeda0[] __asm__("ccm_735f2478244e5f5f61646465732479244a325f3030346165646130");
extern const unsigned char ref_a_xnadded_yj2_004aedb8[] __asm__("ccm_735f2478244e5f5f61646465642479244a325f3030346165646238");
extern const unsigned char ref_data_004b04b0_004b04b0[] __asm__("ccm_4441545f3030346230346230");
extern const unsigned char ref_data_004b04c8_004b04c8[] __asm__("ccm_4441545f3030346230346338");
extern const unsigned char ref_data_004b04e0_004b04e0[] __asm__("ccm_4441545f3030346230346530");
extern const unsigned char ref_data_004b04f8_004b04f8[] __asm__("ccm_4441545f3030346230346638");
extern const unsigned char ref_data_004b0510_004b0510[] __asm__("ccm_4441545f3030346230353130");
extern const unsigned char ref_data_004b0528_004b0528[] __asm__("ccm_4441545f3030346230353238");
extern const unsigned char ref_data_004b0540_004b0540[] __asm__("ccm_4441545f3030346230353430");
extern const unsigned char ref_data_004b0558_004b0558[] __asm__("ccm_4441545f3030346230353538");
extern const unsigned char ref_data_004b0570_004b0570[] __asm__("ccm_4441545f3030346230353730");
extern const unsigned char ref_data_004b0588_004b0588[] __asm__("ccm_4441545f3030346230353838");
extern const unsigned char ref_data_004b05a0_004b05a0[] __asm__("ccm_4441545f3030346230356130");
extern const unsigned char ref_data_004b05b8_004b05b8[] __asm__("ccm_4441545f3030346230356238");
extern const unsigned char ref_data_004b05d0_004b05d0[] __asm__("ccm_4441545f3030346230356430");
extern const unsigned char ref_data_004b05e8_004b05e8[] __asm__("ccm_4441545f3030346230356538");
extern const unsigned char ref_data_004b0600_004b0600[] __asm__("ccm_4441545f3030346230363030");
extern const unsigned char ref_data_004b0618_004b0618[] __asm__("ccm_4441545f3030346230363138");
extern const unsigned char ref_data_004b0630_004b0630[] __asm__("ccm_4441545f3030346230363330");
extern const unsigned char ref_data_004b0648_004b0648[] __asm__("ccm_4441545f3030346230363438");
extern const unsigned char ref_data_004b0660_004b0660[] __asm__("ccm_4441545f3030346230363630");
extern const unsigned char ref_data_004b0678_004b0678[] __asm__("ccm_4441545f3030346230363738");
extern const unsigned char ref_data_004b0690_004b0690[] __asm__("ccm_4441545f3030346230363930");
extern const unsigned char ref_data_004b06a8_004b06a8[] __asm__("ccm_4441545f3030346230366138");
extern const unsigned char ref_data_004b06c0_004b06c0[] __asm__("ccm_4441545f3030346230366330");
extern const unsigned char ref_data_004b06d8_004b06d8[] __asm__("ccm_4441545f3030346230366438");
extern const unsigned char ref_data_004b06f0_004b06f0[] __asm__("ccm_4441545f3030346230366630");
extern const unsigned char ref_data_004b0708_004b0708[] __asm__("ccm_4441545f3030346230373038");
extern const unsigned char ref_data_004b0720_004b0720[] __asm__("ccm_4441545f3030346230373230");
extern const unsigned char ref_data_004b0738_004b0738[] __asm__("ccm_4441545f3030346230373338");
extern const unsigned char ref_data_004b0750_004b0750[] __asm__("ccm_4441545f3030346230373530");
extern const unsigned char ref_a_fadd_xrl_004aedd0[] __asm__("ccm_735f464144442e585f24722c246c5f3030346165646430");
extern const unsigned char ref_data_004a9e08_004a9e08[] __asm__("ccm_5054525f4441545f3030346139653038");
extern const unsigned char ref_a_fadd_srl_004aede0[] __asm__("ccm_735f464144442e535f2324722c246c5f3030346165646530");
extern const unsigned char ref_a_fadd_srl_0_004aedf0[] __asm__("ccm_735f464144442e535f24722c246c5f3030346165646630");
extern const unsigned char ref_a_fadd_drl_004aee00[] __asm__("ccm_735f464144442e445f24722c246c5f3030346165653030");
extern const unsigned char ref_a_addq_brl_0_004aee10[] __asm__("ccm_735f414444512e425f232d24722c246c5f3030346165653130");
extern const unsigned char ref_a_subq_brl_0_004aee20[] __asm__("ccm_735f535542512e425f2324722c246c5f3030346165653230");
extern const unsigned char ref_a_sub_brl_004aee30[] __asm__("ccm_735f5355422e425f24722c246c5f3030346165653330");
extern const unsigned char ref_a_addq_wrl_0_004aee40[] __asm__("ccm_735f414444512e575f232d24722c246c5f3030346165653430");
extern const unsigned char ref_a_subq_wrl_0_004aee60[] __asm__("ccm_735f535542512e575f2324722c246c5f3030346165653630");
extern const unsigned char ref_a_sub_wrl_004aee50[] __asm__("ccm_735f5355422e575f24722c246c5f3030346165653530");
extern const unsigned char ref_a_addq_lrl_0_004aee80[] __asm__("ccm_735f414444512e4c5f232d24722c246c5f3030346165653830");
extern const unsigned char ref_a_subq_lrl_0_004aeea0[] __asm__("ccm_735f535542512e4c5f2324722c246c5f3030346165656130");
extern const unsigned char ref_a_sub_wrl_0_004aee70[] __asm__("ccm_735f5355422e575f2324722c246c5f3030346165653730");
extern const unsigned char ref_a_sub_lrl_004aee90[] __asm__("ccm_735f5355422e4c5f24722c246c5f3030346165653930");
extern const unsigned char ref_a_imoveq_lr1_zsub_l_004aeeb0[] __asm__("ccm_735f24495f4d4f5645512e4c5f2324722c24315f245a5f5355422e4c5f24312c246c5f3030346165656230");
extern const unsigned char ref_a_xnsubes_yj2_004aeed8[] __asm__("ccm_735f2478244e5f5f73756265732479244a325f3030346165656438");
extern const unsigned char ref_a_xnsubed_yj2_004aeef0[] __asm__("ccm_735f2478244e5f5f73756265642479244a325f3030346165656630");
extern const unsigned char ref_data_004b0848_004b0848[] __asm__("ccm_4441545f3030346230383438");
extern const unsigned char ref_data_004b0860_004b0860[] __asm__("ccm_4441545f3030346230383630");
extern const unsigned char ref_data_004b0878_004b0878[] __asm__("ccm_4441545f3030346230383738");
extern const unsigned char ref_data_004b0890_004b0890[] __asm__("ccm_4441545f3030346230383930");
extern const unsigned char ref_data_004b08a8_004b08a8[] __asm__("ccm_4441545f3030346230386138");
extern const unsigned char ref_data_004b08c0_004b08c0[] __asm__("ccm_4441545f3030346230386330");
extern const unsigned char ref_data_004b08d8_004b08d8[] __asm__("ccm_4441545f3030346230386438");
extern const unsigned char ref_data_004b08f0_004b08f0[] __asm__("ccm_4441545f3030346230386630");
extern const unsigned char ref_data_004b0908_004b0908[] __asm__("ccm_4441545f3030346230393038");
extern const unsigned char ref_data_004b0920_004b0920[] __asm__("ccm_4441545f3030346230393230");
extern const unsigned char ref_data_004b0938_004b0938[] __asm__("ccm_4441545f3030346230393338");
extern const unsigned char ref_data_004b0950_004b0950[] __asm__("ccm_4441545f3030346230393530");
extern const unsigned char ref_data_004b0968_004b0968[] __asm__("ccm_4441545f3030346230393638");
extern const unsigned char ref_data_004b0980_004b0980[] __asm__("ccm_4441545f3030346230393830");
extern const unsigned char ref_data_004b0998_004b0998[] __asm__("ccm_4441545f3030346230393938");
extern const unsigned char ref_data_004b09b0_004b09b0[] __asm__("ccm_4441545f3030346230396230");
extern const unsigned char ref_data_004b09c8_004b09c8[] __asm__("ccm_4441545f3030346230396338");
extern const unsigned char ref_data_004b09e0_004b09e0[] __asm__("ccm_4441545f3030346230396530");
extern const unsigned char ref_data_004b09f8_004b09f8[] __asm__("ccm_4441545f3030346230396638");
extern const unsigned char ref_data_004b0a10_004b0a10[] __asm__("ccm_4441545f3030346230613130");
extern const unsigned char ref_data_004b0a28_004b0a28[] __asm__("ccm_4441545f3030346230613238");
extern const unsigned char ref_data_004b0a40_004b0a40[] __asm__("ccm_4441545f3030346230613430");
extern const unsigned char ref_data_004b0a58_004b0a58[] __asm__("ccm_4441545f3030346230613538");
extern const unsigned char ref_data_004b0a70_004b0a70[] __asm__("ccm_4441545f3030346230613730");
extern const unsigned char ref_data_004b0a88_004b0a88[] __asm__("ccm_4441545f3030346230613838");
extern const unsigned char ref_data_004b0aa0_004b0aa0[] __asm__("ccm_4441545f3030346230616130");
extern const unsigned char ref_data_004b0ab8_004b0ab8[] __asm__("ccm_4441545f3030346230616238");
extern const unsigned char ref_data_004b0ad0_004b0ad0[] __asm__("ccm_4441545f3030346230616430");
extern const unsigned char ref_data_004b0ae8_004b0ae8[] __asm__("ccm_4441545f3030346230616538");
extern const unsigned char ref_a_fsub_xrl_004aef08[] __asm__("ccm_735f465355422e585f24722c246c5f3030346165663038");
extern const unsigned char ref_a_fsub_srl_004aef18[] __asm__("ccm_735f465355422e535f2324722c246c5f3030346165663138");
extern const unsigned char ref_a_fsub_srl_0_004aef28[] __asm__("ccm_735f465355422e535f24722c246c5f3030346165663238");
extern const unsigned char ref_a_fsub_drl_004aef38[] __asm__("ccm_735f465355422e445f24722c246c5f3030346165663338");
extern const unsigned char ref_data_004a9cf0_004a9cf0[] __asm__("ccm_5054525f4441545f3030346139636630");
extern const unsigned char ref_a_cmp_brl_004aef48[] __asm__("ccm_735f434d502e425f24722c246c5f3030346165663438");
extern const unsigned char ref_data_004a95e0_004a95e0[] __asm__("ccm_5054525f4441545f3030346139356530");
extern const unsigned char ref_data_004aac48_004aac48[] __asm__("ccm_5054525f4441545f3030346161633438");
extern const unsigned char ref_a_cmp_wrl_004aef58[] __asm__("ccm_735f434d502e575f24722c246c5f3030346165663538");
extern const unsigned char ref_data_004a95f8_004a95f8[] __asm__("ccm_5054525f4441545f3030346139356638");
extern const unsigned char ref_data_004aac50_004aac50[] __asm__("ccm_5054525f4441545f3030346161633530");
extern const unsigned char ref_a_imoveq_lr1_zcmp_l_004aef88[] __asm__("ccm_735f24495f4d4f5645512e4c5f2324722c24315f245a5f434d502e4c5f24312c246c5f3030346165663838");
extern const unsigned char ref_a_cmp_wrl_0_004aef68[] __asm__("ccm_735f434d502e575f2324722c246c5f3030346165663638");
extern const unsigned char ref_a_cmp_lrl_004aef78[] __asm__("ccm_735f434d502e4c5f24722c246c5f3030346165663738");
extern const unsigned char ref_data_004aac58_004aac58[] __asm__("ccm_5054525f4441545f3030346161633538");
extern const unsigned char ref_data_004ab498_004ab498[] __asm__("ccm_5054525f4441545f3030346162343938");
extern const unsigned char ref_a_xncmps_yj2_tst_wd_004aefb0[] __asm__("ccm_735f2478244e5f5f636d70732479244a325f5453542e575f44305f3030346165666230");
extern const unsigned char ref_data_004ab4a8_004ab4a8[] __asm__("ccm_5054525f4441545f3030346162346138");
extern const unsigned char ref_a_xncmpd_yj2_tst_wd_004aefd0[] __asm__("ccm_735f2478244e5f5f636d70642479244a325f5453542e575f44305f3030346165666430");
extern const unsigned char ref_data_004b0be0_004b0be0[] __asm__("ccm_4441545f3030346230626530");
extern const unsigned char ref_data_004b0bf8_004b0bf8[] __asm__("ccm_4441545f3030346230626638");
extern const unsigned char ref_data_004b0c10_004b0c10[] __asm__("ccm_4441545f3030346230633130");
extern const unsigned char ref_data_004b0c28_004b0c28[] __asm__("ccm_4441545f3030346230633238");
extern const unsigned char ref_data_004b0c40_004b0c40[] __asm__("ccm_4441545f3030346230633430");
extern const unsigned char ref_data_004b0c58_004b0c58[] __asm__("ccm_4441545f3030346230633538");
extern const unsigned char ref_data_004b0c70_004b0c70[] __asm__("ccm_4441545f3030346230633730");
extern const unsigned char ref_data_004b0c88_004b0c88[] __asm__("ccm_4441545f3030346230633838");
extern const unsigned char ref_data_004b0ca0_004b0ca0[] __asm__("ccm_4441545f3030346230636130");
extern const unsigned char ref_data_004b0cb8_004b0cb8[] __asm__("ccm_4441545f3030346230636238");
extern const unsigned char ref_data_004b0cd0_004b0cd0[] __asm__("ccm_4441545f3030346230636430");
extern const unsigned char ref_data_004b0ce8_004b0ce8[] __asm__("ccm_4441545f3030346230636538");
extern const unsigned char ref_data_004b0d00_004b0d00[] __asm__("ccm_4441545f3030346230643030");
extern const unsigned char ref_data_004b0d18_004b0d18[] __asm__("ccm_4441545f3030346230643138");
extern const unsigned char ref_data_004b0d30_004b0d30[] __asm__("ccm_4441545f3030346230643330");
extern const unsigned char ref_data_004b0d48_004b0d48[] __asm__("ccm_4441545f3030346230643438");
extern const unsigned char ref_data_004a9df8_004a9df8[] __asm__("ccm_5054525f4441545f3030346139646638");
extern const unsigned char ref_a_fcmp_xrl_004aeff0[] __asm__("ccm_735f46434d502e585f24722c246c5f3030346165666630");
extern const unsigned char ref_a_fcmp_srl_004af000[] __asm__("ccm_735f46434d502e535f2324722c246c5f3030346166303030");
extern const unsigned char ref_a_fcmp_srl_0_004af010[] __asm__("ccm_735f46434d502e535f24722c246c5f3030346166303130");
extern const unsigned char ref_a_fcmp_drl_004af020[] __asm__("ccm_735f46434d502e445f24722c246c5f3030346166303230");
extern const unsigned char ref_a_mulu_wrl_004af030[] __asm__("ccm_735f4d554c552e575f24722c246c5f3030346166303330");
extern const unsigned char ref_data_004a94d8_004a94d8[] __asm__("ccm_5054525f4441545f3030346139346438");
extern const unsigned char ref_data_004a9558_004a9558[] __asm__("ccm_5054525f4441545f3030346139353538");
extern const unsigned char ref_a_xlmul_y_004af060[] __asm__("ccm_735f24785f5f6c6d756c24795f3030346166303630");
extern const unsigned char ref_a_exg_d0_d1_xlmul_ye_004af070[] __asm__("ccm_735f4558475f44302c44315f24785f5f6c6d756c24795f4558475f44302c44315f3030346166303730");
extern const unsigned char ref_a_xnmules_yj2_004af098[] __asm__("ccm_735f2478244e5f5f6d756c65732479244a325f3030346166303938");
extern const unsigned char ref_a_xnmuled_yj2_004af0b0[] __asm__("ccm_735f2478244e5f5f6d756c65642479244a325f3030346166306230");
extern const unsigned char ref_data_004b0e60_004b0e60[] __asm__("ccm_4441545f3030346230653630");
extern const unsigned char ref_data_004b0e78_004b0e78[] __asm__("ccm_4441545f3030346230653738");
extern const unsigned char ref_data_004b0e90_004b0e90[] __asm__("ccm_4441545f3030346230653930");
extern const unsigned char ref_data_004b0ea8_004b0ea8[] __asm__("ccm_4441545f3030346230656138");
extern const unsigned char ref_data_004b0ec0_004b0ec0[] __asm__("ccm_4441545f3030346230656330");
extern const unsigned char ref_data_004b0ed8_004b0ed8[] __asm__("ccm_4441545f3030346230656438");
extern const unsigned char ref_a_mulu_lrl_004af050[] __asm__("ccm_735f4d554c552e4c5f24722c246c5f3030346166303530");
extern const unsigned char ref_a_fmul_xrl_004af0c8[] __asm__("ccm_735f464d554c2e585f24722c246c5f3030346166306338");
extern const unsigned char ref_a_fmul_srl_004af0d8[] __asm__("ccm_735f464d554c2e535f2324722c246c5f3030346166306438");
extern const unsigned char ref_a_fmul_srl_0_004af0e8[] __asm__("ccm_735f464d554c2e535f24722c246c5f3030346166306538");
extern const unsigned char ref_a_fmul_drl_004af0f8[] __asm__("ccm_735f464d554c2e445f24722c246c5f3030346166306638");
extern const unsigned char ref_data_004a9308_004a9308[] __asm__("ccm_5054525f4441545f3030346139333038");
extern const unsigned char ref_a_and_l0xff_land_w0_004af108[] __asm__("ccm_735f414e442e4c5f23307866662c246c5f414e442e575f23307866662c24725f44495f3030346166313038");
extern const unsigned char ref_data_004a9368_004a9368[] __asm__("ccm_5054525f4441545f3030346139333638");
extern const unsigned char ref_data_004ab128_004ab128[] __asm__("ccm_5054525f4441545f3030346162313238");
extern const unsigned char ref_a_and_l0xffff_ldiv_004af138[] __asm__("ccm_735f414e442e4c5f233078666666662c246c5f444956552e575f24722c246c5f3030346166313338");
extern const unsigned char ref_data_004a9508_004a9508[] __asm__("ccm_5054525f4441545f3030346139353038");
extern const unsigned char ref_data_004a9568_004a9568[] __asm__("ccm_5054525f4441545f3030346139353638");
extern const unsigned char ref_a_xldivu_y_004af158[] __asm__("ccm_735f24785f5f6c6469767524795f3030346166313538");
extern const unsigned char ref_data_004a9300_004a9300[] __asm__("ccm_5054525f4441545f3030346139333030");
extern const unsigned char ref_a_ext_wlext_llext_w_004af178[] __asm__("ccm_735f4558542e575f246c5f4558542e4c5f246c5f4558542e575f24725f444956532e5f3030346166313738");
extern const unsigned char ref_data_004a9360_004a9360[] __asm__("ccm_5054525f4441545f3030346139333630");
extern const unsigned char ref_data_004ab120_004ab120[] __asm__("ccm_5054525f4441545f3030346162313230");
extern const unsigned char ref_a_ext_lldivs_wrl_004af1d0[] __asm__("ccm_735f4558542e4c5f246c5f444956532e575f24722c246c5f3030346166316430");
extern const unsigned char ref_data_004a9500_004a9500[] __asm__("ccm_5054525f4441545f3030346139353030");
extern const unsigned char ref_data_004a9560_004a9560[] __asm__("ccm_5054525f4441545f3030346139353630");
extern const unsigned char ref_a_xldivs_y_004af1e8[] __asm__("ccm_735f24785f5f6c6469767324795f3030346166316538");
extern const unsigned char ref_a_xndives_yj2_004af208[] __asm__("ccm_735f2478244e5f5f64697665732479244a325f3030346166323038");
extern const unsigned char ref_a_xndived_yj2_004af220[] __asm__("ccm_735f2478244e5f5f64697665642479244a325f3030346166323230");
extern const unsigned char ref_data_004b0f90_004b0f90[] __asm__("ccm_4441545f3030346230663930");
extern const unsigned char ref_data_004b0fa8_004b0fa8[] __asm__("ccm_4441545f3030346230666138");
extern const unsigned char ref_data_004b0fc0_004b0fc0[] __asm__("ccm_4441545f3030346230666330");
extern const unsigned char ref_data_004b0fd8_004b0fd8[] __asm__("ccm_4441545f3030346230666438");
extern const unsigned char ref_data_004b0ff0_004b0ff0[] __asm__("ccm_4441545f3030346230666630");
extern const unsigned char ref_data_004b1008_004b1008[] __asm__("ccm_4441545f3030346231303038");
extern const unsigned char ref_data_004b1020_004b1020[] __asm__("ccm_4441545f3030346231303230");
extern const unsigned char ref_data_004b1038_004b1038[] __asm__("ccm_4441545f3030346231303338");
extern const unsigned char ref_a_extb_llext_wrdiv_004af1a8[] __asm__("ccm_735f455854422e4c5f246c5f4558542e575f24725f444956532e575f24722c246c5f3030346166316138");
extern const unsigned char ref_data_004a93c8_004a93c8[] __asm__("ccm_5054525f4441545f3030346139336338");
extern const unsigned char ref_data_004ab188_004ab188[] __asm__("ccm_5054525f4441545f3030346162313838");
extern const unsigned char ref_a_divu_lrl_004af168[] __asm__("ccm_735f444956552e4c5f24722c246c5f3030346166313638");
extern const unsigned char ref_data_004a93c0_004a93c0[] __asm__("ccm_5054525f4441545f3030346139336330");
extern const unsigned char ref_data_004ab180_004ab180[] __asm__("ccm_5054525f4441545f3030346162313830");
extern const unsigned char ref_a_divs_lrl_004af1f8[] __asm__("ccm_735f444956532e4c5f24722c246c5f3030346166316638");
extern const unsigned char ref_a_fdiv_xrl_004af238[] __asm__("ccm_735f464449562e585f24722c246c5f3030346166323338");
extern const unsigned char ref_a_fdiv_srl_004af248[] __asm__("ccm_735f464449562e535f2324722c246c5f3030346166323438");
extern const unsigned char ref_a_fdiv_srl_0_004af258[] __asm__("ccm_735f464449562e535f24722c246c5f3030346166323538");
extern const unsigned char ref_a_fdiv_drl_004af268[] __asm__("ccm_735f464449562e445f24722c246c5f3030346166323638");
extern const unsigned char ref_a_and_l0xff_land_w0_0_004af278[] __asm__("ccm_735f414e442e4c5f23307866662c246c5f414e442e575f23307866662c24725f44495f3030346166323738");
extern const unsigned char ref_a_and_l0xffff_ldiv_0_004af2b0[] __asm__("ccm_735f414e442e4c5f233078666666662c246c5f444956552e575f24722c246c5f53575f3030346166326230");
extern const unsigned char ref_a_xlmodu_y_004af2e0[] __asm__("ccm_735f24785f5f6c6d6f647524795f3030346166326530");
extern const unsigned char ref_a_ext_wlext_llext_w_0_004af358[] __asm__("ccm_735f4558542e575f246c5f4558542e4c5f246c5f4558542e575f24725f444956532e5f3030346166333538");
extern const unsigned char ref_a_ext_lldivs_wrlsw_004af3c0[] __asm__("ccm_735f4558542e4c5f246c5f444956532e575f24722c246c5f535741505f246c5f3030346166336330");
extern const unsigned char ref_a_xlmods_y_004af3e8[] __asm__("ccm_735f24785f5f6c6d6f647324795f3030346166336538");
extern const unsigned char ref_data_004b1128_004b1128[] __asm__("ccm_4441545f3030346231313238");
extern const unsigned char ref_data_004b1140_004b1140[] __asm__("ccm_4441545f3030346231313430");
extern const unsigned char ref_data_004b1158_004b1158[] __asm__("ccm_4441545f3030346231313538");
extern const unsigned char ref_data_004b1170_004b1170[] __asm__("ccm_4441545f3030346231313730");
extern const unsigned char ref_data_004b1188_004b1188[] __asm__("ccm_4441545f3030346231313838");
extern const unsigned char ref_data_004b11a0_004b11a0[] __asm__("ccm_4441545f3030346231316130");
extern const unsigned char ref_a_extb_llext_wrdiv_0_004af390[] __asm__("ccm_735f455854422e4c5f246c5f4558542e575f24725f444956532e575f24722c246c5f535f3030346166333930");
extern const unsigned char ref_a_divul_lr1_lmove_l_004af2f0[] __asm__("ccm_735f444956554c2e4c5f24722c24313a246c5f4d4f56452e4c5f24312c246c5f3030346166326630");
extern const unsigned char ref_a_divsl_lr1_lmove_l_004af3f8[] __asm__("ccm_735f444956534c2e4c5f24722c24313a246c5f4d4f56452e4c5f24312c246c5f3030346166336638");
extern const unsigned char ref_a_move_lra7_divul_l_004af310[] __asm__("ccm_735f4d4f56452e4c5f24722c2d284137295f444956554c2e4c5f284137292c24723a5f3030346166333130");
extern const unsigned char ref_a_move_lra7_divsl_l_004af418[] __asm__("ccm_735f4d4f56452e4c5f24722c2d284137295f444956534c2e4c5f284137292c24723a5f3030346166343138");
extern const unsigned char ref_a_lsl_brl_004af460[] __asm__("ccm_735f4c534c2e425f24722c246c5f3030346166343630");
extern const unsigned char ref_a_add_bll_004af470[] __asm__("ccm_735f4144442e425f246c2c246c5f3030346166343730");
extern const unsigned char ref_a_lsl_brl_0_004af480[] __asm__("ccm_735f4c534c2e425f2324722c246c5f3030346166343830");
extern const unsigned char ref_a_lsl_wrl_004af490[] __asm__("ccm_735f4c534c2e575f24722c246c5f3030346166343930");
extern const unsigned char ref_a_add_wll_004af4a0[] __asm__("ccm_735f4144442e575f246c2c246c5f3030346166346130");
extern const unsigned char ref_a_lsl_wrl_0_004af4b0[] __asm__("ccm_735f4c534c2e575f2324722c246c5f3030346166346230");
extern const unsigned char ref_a_lsl_wl_004af4c0[] __asm__("ccm_735f4c534c2e575f246c5f3030346166346330");
extern const unsigned char ref_a_lsl_lrl_004af4d0[] __asm__("ccm_735f4c534c2e4c5f24722c246c5f3030346166346430");
extern const unsigned char ref_a_add_lll_004af4e0[] __asm__("ccm_735f4144442e4c5f246c2c246c5f3030346166346530");
extern const unsigned char ref_a_lsl_lrl_0_004af4f0[] __asm__("ccm_735f4c534c2e4c5f2324722c246c5f3030346166346630");
extern const unsigned char ref_data_004b1258_004b1258[] __asm__("ccm_4441545f3030346231323538");
extern const unsigned char ref_data_004b1270_004b1270[] __asm__("ccm_4441545f3030346231323730");
extern const unsigned char ref_data_004b1288_004b1288[] __asm__("ccm_4441545f3030346231323838");
extern const unsigned char ref_data_004b12a0_004b12a0[] __asm__("ccm_4441545f3030346231326130");
extern const unsigned char ref_data_004b12b8_004b12b8[] __asm__("ccm_4441545f3030346231326238");
extern const unsigned char ref_data_004b12d0_004b12d0[] __asm__("ccm_4441545f3030346231326430");
extern const unsigned char ref_data_004b12e8_004b12e8[] __asm__("ccm_4441545f3030346231326538");
extern const unsigned char ref_data_004b1300_004b1300[] __asm__("ccm_4441545f3030346231333030");
extern const unsigned char ref_data_004b1318_004b1318[] __asm__("ccm_4441545f3030346231333138");
extern const unsigned char ref_data_004b1330_004b1330[] __asm__("ccm_4441545f3030346231333330");
extern const unsigned char ref_a_asr_brl_004af500[] __asm__("ccm_735f4153522e425f24722c246c5f3030346166353030");
extern const unsigned char ref_a_asr_brl_0_004af510[] __asm__("ccm_735f4153522e425f2324722c246c5f3030346166353130");
extern const unsigned char ref_a_lsr_brl_004af520[] __asm__("ccm_735f4c53522e425f24722c246c5f3030346166353230");
extern const unsigned char ref_a_lsr_brl_0_004af530[] __asm__("ccm_735f4c53522e425f2324722c246c5f3030346166353330");
extern const unsigned char ref_a_asr_wrl_004af540[] __asm__("ccm_735f4153522e575f24722c246c5f3030346166353430");
extern const unsigned char ref_a_asr_wrl_0_004af550[] __asm__("ccm_735f4153522e575f2324722c246c5f3030346166353530");
extern const unsigned char ref_data_004ab308_004ab308[] __asm__("ccm_5054525f4441545f3030346162333038");
extern const unsigned char ref_a_asr_wl_004af560[] __asm__("ccm_735f4153522e575f246c5f3030346166353630");
extern const unsigned char ref_a_lsr_wrl_004af570[] __asm__("ccm_735f4c53522e575f24722c246c5f3030346166353730");
extern const unsigned char ref_a_lsr_wrl_0_004af580[] __asm__("ccm_735f4c53522e575f2324722c246c5f3030346166353830");
extern const unsigned char ref_data_004ab310_004ab310[] __asm__("ccm_5054525f4441545f3030346162333130");
extern const unsigned char ref_a_lsr_wl_004af590[] __asm__("ccm_735f4c53522e575f246c5f3030346166353930");
extern const unsigned char ref_a_asr_lrl_004af5a0[] __asm__("ccm_735f4153522e4c5f24722c246c5f3030346166356130");
extern const unsigned char ref_a_asr_lrl_0_004af5b0[] __asm__("ccm_735f4153522e4c5f2324722c246c5f3030346166356230");
extern const unsigned char ref_a_lsr_lrl_004af5c0[] __asm__("ccm_735f4c53522e4c5f24722c246c5f3030346166356330");
extern const unsigned char ref_a_lsr_lrl_0_004af5d0[] __asm__("ccm_735f4c53522e4c5f2324722c246c5f3030346166356430");
extern const unsigned char ref_data_004b1378_004b1378[] __asm__("ccm_4441545f3030346231333738");
extern const unsigned char ref_data_004b1390_004b1390[] __asm__("ccm_4441545f3030346231333930");
extern const unsigned char ref_data_004b13a8_004b13a8[] __asm__("ccm_4441545f3030346231336138");
extern const unsigned char ref_data_004b13c0_004b13c0[] __asm__("ccm_4441545f3030346231336330");
extern const unsigned char ref_data_004b13d8_004b13d8[] __asm__("ccm_4441545f3030346231336438");
extern const unsigned char ref_data_004b13f0_004b13f0[] __asm__("ccm_4441545f3030346231336630");
extern const unsigned char ref_data_004b1408_004b1408[] __asm__("ccm_4441545f3030346231343038");
extern const unsigned char ref_data_004b1420_004b1420[] __asm__("ccm_4441545f3030346231343230");
extern const unsigned char ref_data_004b1438_004b1438[] __asm__("ccm_4441545f3030346231343338");
extern const unsigned char ref_data_004b1450_004b1450[] __asm__("ccm_4441545f3030346231343530");
extern const unsigned char ref_data_004b1468_004b1468[] __asm__("ccm_4441545f3030346231343638");
extern const unsigned char ref_data_004b1480_004b1480[] __asm__("ccm_4441545f3030346231343830");
extern const unsigned char ref_data_004b1498_004b1498[] __asm__("ccm_4441545f3030346231343938");
extern const unsigned char ref_data_004b14b0_004b14b0[] __asm__("ccm_4441545f3030346231346230");
extern const unsigned char ref_data_004a9e68_004a9e68[] __asm__("ccm_5054525f4441545f3030346139653638");
extern const unsigned char ref_a_bclr_rl_004af5e0[] __asm__("ccm_735f42434c525f2324722c246c5f3030346166356530");
extern const unsigned char ref_a_and_brl_004af668[] __asm__("ccm_735f414e442e425f24722c246c5f3030346166363638");
extern const unsigned char ref_data_004a9e70_004a9e70[] __asm__("ccm_5054525f4441545f3030346139653730");
extern const unsigned char ref_data_004a9e78_004a9e78[] __asm__("ccm_5054525f4441545f3030346139653738");
extern const unsigned char ref_a_bclr_rlx1_004af600[] __asm__("ccm_735f42434c525f2324722c246c3a78315f3030346166363030");
extern const unsigned char ref_data_004a9e80_004a9e80[] __asm__("ccm_5054525f4441545f3030346139653830");
extern const unsigned char ref_a_bclr_r8_l_004af5f0[] __asm__("ccm_735f42434c525f2324722d382c246c5f3030346166356630");
extern const unsigned char ref_a_and_wrl_004af678[] __asm__("ccm_735f414e442e575f24722c246c5f3030346166363738");
extern const unsigned char ref_data_004a9e88_004a9e88[] __asm__("ccm_5054525f4441545f3030346139653838");
extern const unsigned char ref_data_004a9e90_004a9e90[] __asm__("ccm_5054525f4441545f3030346139653930");
extern const unsigned char ref_a_bclr_rlx3_004af658[] __asm__("ccm_735f42434c525f2324722c246c3a78335f3030346166363538");
extern const unsigned char ref_data_004a9e98_004a9e98[] __asm__("ccm_5054525f4441545f3030346139653938");
extern const unsigned char ref_a_bclr_r8_lx2_004af640[] __asm__("ccm_735f42434c525f2324722d382c246c3a78325f3030346166363430");
extern const unsigned char ref_data_004a9ea0_004a9ea0[] __asm__("ccm_5054525f4441545f3030346139656130");
extern const unsigned char ref_a_bclr_r0x10_lx1_004af628[] __asm__("ccm_735f42434c525f2324722d307831302c246c3a78315f3030346166363238");
extern const unsigned char ref_data_004a9ea8_004a9ea8[] __asm__("ccm_5054525f4441545f3030346139656138");
extern const unsigned char ref_a_bclr_r0x18_l_004af610[] __asm__("ccm_735f42434c525f2324722d307831382c246c5f3030346166363130");
extern const unsigned char ref_a_and_lrl_004af688[] __asm__("ccm_735f414e442e4c5f24722c246c5f3030346166363838");
extern const unsigned char ref_a_imoveq_lr1_zand_l_004af698[] __asm__("ccm_735f24495f4d4f5645512e4c5f2324722c24315f245a5f414e442e4c5f24312c246c5f3030346166363938");
extern const unsigned char ref_data_004b1508_004b1508[] __asm__("ccm_4441545f3030346231353038");
extern const unsigned char ref_data_004b1520_004b1520[] __asm__("ccm_4441545f3030346231353230");
extern const unsigned char ref_data_004b1538_004b1538[] __asm__("ccm_4441545f3030346231353338");
extern const unsigned char ref_data_004b1550_004b1550[] __asm__("ccm_4441545f3030346231353530");
extern const unsigned char ref_data_004b1568_004b1568[] __asm__("ccm_4441545f3030346231353638");
extern const unsigned char ref_data_004b1580_004b1580[] __asm__("ccm_4441545f3030346231353830");
extern const unsigned char ref_data_004b1598_004b1598[] __asm__("ccm_4441545f3030346231353938");
extern const unsigned char ref_data_004b15b0_004b15b0[] __asm__("ccm_4441545f3030346231356230");
extern const unsigned char ref_data_004b15c8_004b15c8[] __asm__("ccm_4441545f3030346231356338");
extern const unsigned char ref_data_004b15e0_004b15e0[] __asm__("ccm_4441545f3030346231356530");
extern const unsigned char ref_data_004b15f8_004b15f8[] __asm__("ccm_4441545f3030346231356638");
extern const unsigned char ref_data_004b1610_004b1610[] __asm__("ccm_4441545f3030346231363130");
extern const unsigned char ref_data_004b1628_004b1628[] __asm__("ccm_4441545f3030346231363238");
extern const unsigned char ref_data_004b1640_004b1640[] __asm__("ccm_4441545f3030346231363430");
extern const unsigned char ref_data_004b1658_004b1658[] __asm__("ccm_4441545f3030346231363538");
extern const unsigned char ref_data_004b1670_004b1670[] __asm__("ccm_4441545f3030346231363730");
extern const unsigned char ref_data_004b1688_004b1688[] __asm__("ccm_4441545f3030346231363838");
extern const unsigned char ref_data_004b16a0_004b16a0[] __asm__("ccm_4441545f3030346231366130");
extern const unsigned char ref_data_004b16b8_004b16b8[] __asm__("ccm_4441545f3030346231366238");
extern const unsigned char ref_a_bset_rl_004af6c0[] __asm__("ccm_735f425345545f2324722c246c5f3030346166366330");
extern const unsigned char ref_a_or_brl_004af748[] __asm__("ccm_735f4f522e425f24722c246c5f3030346166373438");
extern const unsigned char ref_a_bset_rlx1_004af6e0[] __asm__("ccm_735f425345545f2324722c246c3a78315f3030346166366530");
extern const unsigned char ref_a_bset_r8_l_004af6d0[] __asm__("ccm_735f425345545f2324722d382c246c5f3030346166366430");
extern const unsigned char ref_a_or_wrl_004af758[] __asm__("ccm_735f4f522e575f24722c246c5f3030346166373538");
extern const unsigned char ref_a_bset_rlx3_004af738[] __asm__("ccm_735f425345545f2324722c246c3a78335f3030346166373338");
extern const unsigned char ref_a_bset_r8_lx2_004af720[] __asm__("ccm_735f425345545f2324722d382c246c3a78325f3030346166373230");
extern const unsigned char ref_a_bset_r0x10_lx1_004af708[] __asm__("ccm_735f425345545f2324722d307831302c246c3a78315f3030346166373038");
extern const unsigned char ref_a_bset_r0x18_l_004af6f0[] __asm__("ccm_735f425345545f2324722d307831382c246c5f3030346166366630");
extern const unsigned char ref_a_or_lrl_004af768[] __asm__("ccm_735f4f522e4c5f24722c246c5f3030346166373638");
extern const unsigned char ref_a_imoveq_lr1_zor_l1_004af778[] __asm__("ccm_735f24495f4d4f5645512e4c5f2324722c24315f245a5f4f522e4c5f24312c246c5f3030346166373738");
extern const unsigned char ref_data_004b1720_004b1720[] __asm__("ccm_4441545f3030346231373230");
extern const unsigned char ref_data_004b1738_004b1738[] __asm__("ccm_4441545f3030346231373338");
extern const unsigned char ref_data_004b1750_004b1750[] __asm__("ccm_4441545f3030346231373530");
extern const unsigned char ref_data_004b1768_004b1768[] __asm__("ccm_4441545f3030346231373638");
extern const unsigned char ref_data_004b1780_004b1780[] __asm__("ccm_4441545f3030346231373830");
extern const unsigned char ref_data_004b1798_004b1798[] __asm__("ccm_4441545f3030346231373938");
extern const unsigned char ref_data_004b17b0_004b17b0[] __asm__("ccm_4441545f3030346231376230");
extern const unsigned char ref_data_004b17c8_004b17c8[] __asm__("ccm_4441545f3030346231376338");
extern const unsigned char ref_data_004b17e0_004b17e0[] __asm__("ccm_4441545f3030346231376530");
extern const unsigned char ref_data_004b17f8_004b17f8[] __asm__("ccm_4441545f3030346231376638");
extern const unsigned char ref_data_004b1810_004b1810[] __asm__("ccm_4441545f3030346231383130");
extern const unsigned char ref_data_004b1828_004b1828[] __asm__("ccm_4441545f3030346231383238");
extern const unsigned char ref_data_004b1840_004b1840[] __asm__("ccm_4441545f3030346231383430");
extern const unsigned char ref_data_004b1858_004b1858[] __asm__("ccm_4441545f3030346231383538");
extern const unsigned char ref_data_004b1870_004b1870[] __asm__("ccm_4441545f3030346231383730");
extern const unsigned char ref_data_004b1888_004b1888[] __asm__("ccm_4441545f3030346231383838");
extern const unsigned char ref_data_004b18a0_004b18a0[] __asm__("ccm_4441545f3030346231386130");
extern const unsigned char ref_data_004b18b8_004b18b8[] __asm__("ccm_4441545f3030346231386238");
extern const unsigned char ref_data_004b18d0_004b18d0[] __asm__("ccm_4441545f3030346231386430");
extern const unsigned char ref_a_bchg_rl_004af798[] __asm__("ccm_735f424348475f2324722c246c5f3030346166373938");
extern const unsigned char ref_a_eor_brl_004af820[] __asm__("ccm_735f454f522e425f24722c246c5f3030346166383230");
extern const unsigned char ref_a_bchg_rlx1_004af7b8[] __asm__("ccm_735f424348475f2324722c246c3a78315f3030346166376238");
extern const unsigned char ref_a_bchg_r8_l_004af7a8[] __asm__("ccm_735f424348475f2324722d382c246c5f3030346166376138");
extern const unsigned char ref_a_eor_wrl_004af830[] __asm__("ccm_735f454f522e575f24722c246c5f3030346166383330");
extern const unsigned char ref_a_bchg_rlx3_004af810[] __asm__("ccm_735f424348475f2324722c246c3a78335f3030346166383130");
extern const unsigned char ref_a_bchg_r8_lx2_004af7f8[] __asm__("ccm_735f424348475f2324722d382c246c3a78325f3030346166376638");
extern const unsigned char ref_a_bchg_r0x10_lx1_004af7e0[] __asm__("ccm_735f424348475f2324722d307831302c246c3a78315f3030346166376530");
extern const unsigned char ref_a_bchg_r0x18_l_004af7c8[] __asm__("ccm_735f424348475f2324722d307831382c246c5f3030346166376338");
extern const unsigned char ref_a_eor_lrl_004af840[] __asm__("ccm_735f454f522e4c5f24722c246c5f3030346166383430");
extern const unsigned char ref_a_imoveq_lr1_zeor_l_004af850[] __asm__("ccm_735f24495f4d4f5645512e4c5f2324722c24315f245a5f454f522e4c5f24312c246c5f3030346166383530");
extern const unsigned char ref_data_004b1938_004b1938[] __asm__("ccm_4441545f3030346231393338");
extern const unsigned char ref_data_004b1950_004b1950[] __asm__("ccm_4441545f3030346231393530");
extern const unsigned char ref_data_004b1968_004b1968[] __asm__("ccm_4441545f3030346231393638");
extern const unsigned char ref_data_004b1980_004b1980[] __asm__("ccm_4441545f3030346231393830");
extern const unsigned char ref_data_004b1998_004b1998[] __asm__("ccm_4441545f3030346231393938");
extern const unsigned char ref_data_004b19b0_004b19b0[] __asm__("ccm_4441545f3030346231396230");
extern const unsigned char ref_data_004b19c8_004b19c8[] __asm__("ccm_4441545f3030346231396338");
extern const unsigned char ref_data_004b19e0_004b19e0[] __asm__("ccm_4441545f3030346231396530");
extern const unsigned char ref_data_004b19f8_004b19f8[] __asm__("ccm_4441545f3030346231396638");
extern const unsigned char ref_data_004b1a10_004b1a10[] __asm__("ccm_4441545f3030346231613130");
extern const unsigned char ref_data_004b1a28_004b1a28[] __asm__("ccm_4441545f3030346231613238");
extern const unsigned char ref_data_004b1a40_004b1a40[] __asm__("ccm_4441545f3030346231613430");
extern const unsigned char ref_data_004b1a58_004b1a58[] __asm__("ccm_4441545f3030346231613538");
extern const unsigned char ref_data_004b1a70_004b1a70[] __asm__("ccm_4441545f3030346231613730");
extern const unsigned char ref_data_004b1a88_004b1a88[] __asm__("ccm_4441545f3030346231613838");
extern const unsigned char ref_data_004b1aa0_004b1aa0[] __asm__("ccm_4441545f3030346231616130");
extern const unsigned char ref_a_neg_bl_004af878[] __asm__("ccm_4441545f3030346166383738");
extern const unsigned char ref_a_neg_wl_004af888[] __asm__("ccm_4441545f3030346166383838");
extern const unsigned char ref_a_neg_ll_004af898[] __asm__("ccm_4441545f3030346166383938");
extern const unsigned char ref_data_004aafd8_004aafd8[] __asm__("ccm_5054525f4441545f3030346161666438");
extern const unsigned char ref_a_eori_w0x8000_l_004af8c0[] __asm__("ccm_4441545f3030346166386330");
extern const unsigned char ref_data_004aafc8_004aafc8[] __asm__("ccm_5054525f4441545f3030346161666338");
extern const unsigned char ref_a_eori_l0x8000000_004af8a8[] __asm__("ccm_735f454f52492e4c5f23307838303030303030302c246c5f3030346166386138");
extern const unsigned char ref_data_004aafe0_004aafe0[] __asm__("ccm_5054525f4441545f3030346161666530");
extern const unsigned char ref_data_004b1b00_004b1b00[] __asm__("ccm_4441545f3030346231623030");
extern const unsigned char ref_data_004b1b18_004b1b18[] __asm__("ccm_4441545f3030346231623138");
extern const unsigned char ref_data_004b1b30_004b1b30[] __asm__("ccm_4441545f3030346231623330");
extern const unsigned char ref_data_004b1b48_004b1b48[] __asm__("ccm_4441545f3030346231623438");
extern const unsigned char ref_data_004b1b60_004b1b60[] __asm__("ccm_4441545f3030346231623630");
extern const unsigned char ref_data_004b1b78_004b1b78[] __asm__("ccm_4441545f3030346231623738");
extern const unsigned char ref_a_fneg_xl_004af8d8[] __asm__("ccm_735f464e45472e585f246c5f3030346166386438");
extern const unsigned char ref_a_not_bl_004af8e8[] __asm__("ccm_4441545f3030346166386538");
extern const unsigned char ref_a_not_wl_004af8f8[] __asm__("ccm_4441545f3030346166386638");
extern const unsigned char ref_a_not_ll_004af908[] __asm__("ccm_4441545f3030346166393038");
extern const unsigned char ref_data_004b1bc8_004b1bc8[] __asm__("ccm_4441545f3030346231626338");
extern const unsigned char ref_data_004b1be0_004b1be0[] __asm__("ccm_4441545f3030346231626530");
extern const unsigned char ref_data_004b1bf8_004b1bf8[] __asm__("ccm_4441545f3030346231626638");
extern const unsigned char ref_a_ext_wl_004af918[] __asm__("ccm_4441545f3030346166393138");
extern const unsigned char ref_a_and_w0xff_l_004af950[] __asm__("ccm_4441545f3030346166393530");
extern const unsigned char ref_a_ext_wlext_ll_004af928[] __asm__("ccm_4441545f3030346166393238");
extern const unsigned char ref_a_and_l0xff_l_004af960[] __asm__("ccm_4441545f3030346166393630");
extern const unsigned char ref_a_ext_ll_004af970[] __asm__("ccm_4441545f3030346166393730");
extern const unsigned char ref_a_and_l0xffff_l_004af980[] __asm__("ccm_4441545f3030346166393830");
extern const unsigned char ref_data_004b1c20_004b1c20[] __asm__("ccm_4441545f3030346231633230");
extern const unsigned char ref_data_004b1c38_004b1c38[] __asm__("ccm_4441545f3030346231633338");
extern const unsigned char ref_data_004b1c50_004b1c50[] __asm__("ccm_4441545f3030346231633530");
extern const unsigned char ref_data_004b1c68_004b1c68[] __asm__("ccm_4441545f3030346231633638");
extern const unsigned char ref_data_004b1c80_004b1c80[] __asm__("ccm_4441545f3030346231633830");
extern const unsigned char ref_data_004b1c98_004b1c98[] __asm__("ccm_4441545f3030346231633938");
extern const unsigned char ref_data_004b1cb0_004b1cb0[] __asm__("ccm_4441545f3030346231636230");
extern const unsigned char ref_data_004b1cc8_004b1cc8[] __asm__("ccm_4441545f3030346231636338");
extern const unsigned char ref_data_004b1ce0_004b1ce0[] __asm__("ccm_4441545f3030346231636530");
extern const unsigned char ref_data_004b1cf8_004b1cf8[] __asm__("ccm_4441545f3030346231636638");
extern const unsigned char ref_data_004b1d10_004b1d10[] __asm__("ccm_4441545f3030346231643130");
extern const unsigned char ref_data_004b1d28_004b1d28[] __asm__("ccm_4441545f3030346231643238");
extern const unsigned char ref_data_004b1d40_004b1d40[] __asm__("ccm_4441545f3030346231643430");
extern const unsigned char ref_data_004b1d58_004b1d58[] __asm__("ccm_4441545f3030346231643538");
extern const unsigned char ref_a_extb_ll_004af940[] __asm__("ccm_4441545f3030346166393430");
extern const unsigned char ref_data_004a9648_004a9648[] __asm__("ccm_5054525f4441545f3030346139363438");
extern const unsigned char ref_data_004a9650_004a9650[] __asm__("ccm_5054525f4441545f3030346139363530");
extern const unsigned char ref_a_btst_lr1_lbeq_sgo_004af998[] __asm__("ccm_735f425453542e4c5f2324722d312c246c5f4245512e535f24675f4f522e425f237e5f3030346166393938");
extern const unsigned char ref_a_and_b1_r1_l_004afaa0[] __asm__("ccm_735f414e442e425f2328313c3c2472292d312c246c5f3030346166616130");
extern const unsigned char ref_data_004a9d28_004a9d28[] __asm__("ccm_5054525f4441545f3030346139643238");
extern const unsigned char ref_data_004a9de8_004a9de8[] __asm__("ccm_5054525f4441545f3030346139646538");
extern const unsigned char ref_a_btst_lr1_lbeq_sgo_0_004af9f0[] __asm__("ccm_735f425453542e4c5f2324722d312c246c5f4245512e535f24675f4f522e575f237e5f3030346166396630");
extern const unsigned char ref_a_and_w1_r1_l_004afab8[] __asm__("ccm_735f414e442e575f2328313c3c2472292d312c246c5f3030346166616238");
extern const unsigned char ref_data_004a9d30_004a9d30[] __asm__("ccm_5054525f4441545f3030346139643330");
extern const unsigned char ref_data_004a9df0_004a9df0[] __asm__("ccm_5054525f4441545f3030346139646630");
extern const unsigned char ref_a_btst_lr1_lbeq_sgo_1_004afa48[] __asm__("ccm_735f425453542e4c5f2324722d312c246c5f4245512e535f24675f4f522e4c5f237e5f3030346166613438");
extern const unsigned char ref_a_and_l1_r1_l_004afad0[] __asm__("ccm_735f414e442e4c5f2328313c3c2472292d312c246c5f3030346166616430");
extern const unsigned char ref_data_004b1e00_004b1e00[] __asm__("ccm_4441545f3030346231653030");
extern const unsigned char ref_data_004b1e18_004b1e18[] __asm__("ccm_4441545f3030346231653138");
extern const unsigned char ref_data_004b1e30_004b1e30[] __asm__("ccm_4441545f3030346231653330");
extern const unsigned char ref_data_004b1e48_004b1e48[] __asm__("ccm_4441545f3030346231653438");
extern const unsigned char ref_data_004b1e60_004b1e60[] __asm__("ccm_4441545f3030346231653630");
extern const unsigned char ref_data_004b1e78_004b1e78[] __asm__("ccm_4441545f3030346231653738");
extern const unsigned char ref_data_004b1e90_004b1e90[] __asm__("ccm_4441545f3030346231653930");
extern const unsigned char ref_data_004b1ea8_004b1ea8[] __asm__("ccm_4441545f3030346231656138");
extern const unsigned char ref_data_004b1ec0_004b1ec0[] __asm__("ccm_4441545f3030346231656330");
extern const unsigned char ref_data_004b1ed8_004b1ed8[] __asm__("ccm_4441545f3030346231656438");
extern const unsigned char ref_data_004b1ef0_004b1ef0[] __asm__("ccm_4441545f3030346231656630");
extern const unsigned char ref_data_004b1f08_004b1f08[] __asm__("ccm_4441545f3030346231663038");
extern const unsigned char ref_data_004aac78_004aac78[] __asm__("ccm_5054525f4441545f3030346161633738");
extern const unsigned char ref_a_xly_004afae8[] __asm__("ccm_735f2478246c24795f3030346166616538");
extern const unsigned char ref_data_004ab330_004ab330[] __asm__("ccm_5054525f4441545f3030346162333330");
extern const unsigned char ref_a_jsr_l_004afaf0[] __asm__("ccm_735f4a53525f246c5f3030346166616630");
extern const unsigned char ref_data_004b1f58_004b1f58[] __asm__("ccm_4441545f3030346231663538");
extern const unsigned char ref_data_004b1f70_004b1f70[] __asm__("ccm_4441545f3030346231663730");
extern const unsigned char ref_result_rule_override_004a9658[] __asm__("ccm_5054525f4441545f3030346139363538");
extern const unsigned char ref_data_004b1f98_004b1f98[] __asm__("ccm_4441545f3030346231663938");
extern const unsigned char ref_data_004b1fb0_004b1fb0[] __asm__("ccm_4441545f3030346231666230");
extern const unsigned char ref_a_move_bla7_004afaf8[] __asm__("ccm_4441545f3030346166616638");
extern const unsigned char ref_a_move_wla7_004afb10[] __asm__("ccm_4441545f3030346166623130");
extern const unsigned char ref_a_clr_la7_004afc60[] __asm__("ccm_4441545f3030346166633630");
extern const unsigned char ref_data_004ab3d0_004ab3d0[] __asm__("ccm_5054525f4441545f3030346162336430");
extern const unsigned char ref_a_pea_l_004afc70[] __asm__("ccm_4441545f3030346166633730");
extern const unsigned char ref_a_move_lla7_004afb28[] __asm__("ccm_4441545f3030346166623238");
extern const unsigned char ref_data_004a9e10_004a9e10[] __asm__("ccm_5054525f4441545f3030346139653130");
extern const unsigned char ref_a_move_lla7_0_004afb40[] __asm__("ccm_4441545f3030346166623430");
extern const unsigned char ref_data_004b2474_004b2474[] __asm__("ccm_4441545f3030346232343734");
extern const unsigned char ref_data_004b2068_004b2068[] __asm__("ccm_4441545f3030346232303638");
extern const unsigned char ref_data_004b2080_004b2080[] __asm__("ccm_5054525f4441545f3030346232303830");
extern const unsigned char ref_a_move_lla7_eori_b0_004afb98[] __asm__("ccm_4441545f3030346166623938");
extern const unsigned char ref_a_move_lla7_1_004afb80[] __asm__("ccm_4441545f3030346166623830");
extern const unsigned char ref_data_004a9e18_004a9e18[] __asm__("ccm_5054525f4441545f3030346139653138");
extern const unsigned char ref_a_move_ll2_a7_move_l_004afb58[] __asm__("ccm_4441545f3030346166623538");
extern const unsigned char ref_data_004b2478_004b2478[] __asm__("ccm_4441545f3030346232343738");
extern const unsigned char ref_data_004b20d0_004b20d0[] __asm__("ccm_4441545f3030346232306430");
extern const unsigned char ref_data_004b20e8_004b20e8[] __asm__("ccm_5054525f4441545f3030346232306538");
extern const unsigned char ref_a_move_llx4_a7_move_004afbf0[] __asm__("ccm_4441545f3030346166626630");
extern const unsigned char ref_a_move_llx4_a7_move_0_004afbc0[] __asm__("ccm_4441545f3030346166626330");
extern const unsigned char ref_data_004ab338_004ab338[] __asm__("ccm_5054525f4441545f3030346162333338");
extern const unsigned char ref_a_sub_lma7_move_blx_004afc78[] __asm__("ccm_4441545f3030346166633738");
extern const unsigned char ref_data_004ab340_004ab340[] __asm__("ccm_5054525f4441545f3030346162333430");
extern const unsigned char ref_a_sub_lma7_move_blx_0_004afcc8[] __asm__("ccm_4441545f3030346166636338");
extern const unsigned char ref_a_sub_l4_a7_move_blx_004afd08[] __asm__("ccm_4441545f3030346166643038");
extern const unsigned char ref_a_sub_l4_a7_move_blx_0_004afd60[] __asm__("ccm_4441545f3030346166643630");
extern const unsigned char ref_data_004aac70_004aac70[] __asm__("ccm_5054525f4441545f3030346161633730");
extern const unsigned char ref_a_sub_llm1_m1_a7_mov_004afdd0[] __asm__("ccm_4441545f3030346166646430");
extern const unsigned char ref_a_sub_llm1_m1_a7_mov_0_004afe38[] __asm__("ccm_4441545f3030346166653338");
extern const unsigned char ref_a_sub_lma7_move_wlx_004afca0[] __asm__("ccm_4441545f3030346166636130");
extern const unsigned char ref_a_sub_lma7_move_wlx_0_004afea8[] __asm__("ccm_4441545f3030346166656138");
extern const unsigned char ref_a_move_llx4_a7_move_1_004aff48[] __asm__("ccm_4441545f3030346166663438");
extern const unsigned char ref_data_004ab348_004ab348[] __asm__("ccm_5054525f4441545f3030346162333438");
extern const unsigned char ref_a_sub_lma7_move_wlx_1_004afee8[] __asm__("ccm_4441545f3030346166656538");
extern const unsigned char ref_a_move_llx8_a7_move_004aff78[] __asm__("ccm_4441545f3030346166663738");
extern const unsigned char ref_a_sub_llm1_m1_a7_mov_1_004affc0[] __asm__("ccm_4441545f3030346166666330");
extern const unsigned char ref_a_sub_llm1_m1_a7_mov_2_004b0040[] __asm__("ccm_4441545f3030346230303430");
extern const unsigned char ref_a_sub_lla7_move_la7_004b00c8[] __asm__("ccm_4441545f3030346230306338");
extern const unsigned char ref_a_sub_lla7_move_la7_0_004b0120[] __asm__("ccm_4441545f3030346230313230");
extern const unsigned char ref_data_004b2020_004b2020[] __asm__("ccm_4441545f3030346232303230");
extern const unsigned char ref_data_004b1fd8_004b1fd8[] __asm__("ccm_4441545f3030346231666438");
extern const unsigned char ref_data_004b1ff0_004b1ff0[] __asm__("ccm_4441545f3030346231666630");
extern const unsigned char ref_data_004b2008_004b2008[] __asm__("ccm_4441545f3030346232303038");
extern const unsigned char ref_data_004b2038_004b2038[] __asm__("ccm_4441545f3030346232303338");
extern const unsigned char ref_data_004b2050_004b2050[] __asm__("ccm_4441545f3030346232303530");
extern const unsigned char ref_data_004b2088_004b2088[] __asm__("ccm_4441545f3030346232303838");
extern const unsigned char ref_data_004b20a0_004b20a0[] __asm__("ccm_4441545f3030346232306130");
extern const unsigned char ref_data_004b20b8_004b20b8[] __asm__("ccm_4441545f3030346232306238");
extern const unsigned char ref_data_004b20f0_004b20f0[] __asm__("ccm_4441545f3030346232306630");
extern const unsigned char ref_data_004b2108_004b2108[] __asm__("ccm_4441545f3030346232313038");
extern const unsigned char ref_data_004b2120_004b2120[] __asm__("ccm_4441545f3030346232313230");
extern const unsigned char ref_data_004b2138_004b2138[] __asm__("ccm_4441545f3030346232313338");
extern const unsigned char ref_data_004b2150_004b2150[] __asm__("ccm_4441545f3030346232313530");
extern const unsigned char ref_data_004b2168_004b2168[] __asm__("ccm_4441545f3030346232313638");
extern const unsigned char ref_data_004b2180_004b2180[] __asm__("ccm_4441545f3030346232313830");
extern const unsigned char ref_data_004b2198_004b2198[] __asm__("ccm_4441545f3030346232313938");
extern const unsigned char ref_data_004b21b0_004b21b0[] __asm__("ccm_4441545f3030346232316230");
extern const unsigned char ref_data_004b21c8_004b21c8[] __asm__("ccm_4441545f3030346232316338");
extern const unsigned char ref_data_004b21e0_004b21e0[] __asm__("ccm_4441545f3030346232316530");
extern const unsigned char ref_data_004b21f8_004b21f8[] __asm__("ccm_4441545f3030346232316638");
extern const unsigned char ref_data_004b2210_004b2210[] __asm__("ccm_4441545f3030346232323130");
extern const unsigned char ref_data_004b2228_004b2228[] __asm__("ccm_4441545f3030346232323238");
extern const unsigned char ref_data_004b2240_004b2240[] __asm__("ccm_4441545f3030346232323430");
extern const unsigned char ref_data_004b2258_004b2258[] __asm__("ccm_4441545f3030346232323538");
extern const unsigned char ref_data_004b2270_004b2270[] __asm__("ccm_4441545f3030346232323730");
extern const unsigned char ref_data_004b2288_004b2288[] __asm__("ccm_4441545f3030346232323838");
extern const unsigned char ref_a_fmove_sla7_004afc30[] __asm__("ccm_4441545f3030346166633330");
extern const unsigned char ref_a_fmove_dla7_004afc48[] __asm__("ccm_4441545f3030346166633438");
extern const unsigned char ref_a_sclneg_bl_004ae9b8[] __asm__("ccm_4441545f3030346165396238");
extern const unsigned char ref_a_sclneg_blext_wl_004ae9d0[] __asm__("ccm_4441545f3030346165396430");
extern const unsigned char ref_a_sclneg_blext_wle_004ae9f0[] __asm__("ccm_4441545f3030346165396630");
extern const unsigned char ref_data_004b2350_004b2350[] __asm__("ccm_4441545f3030346232333530");
extern const unsigned char ref_data_004b2368_004b2368[] __asm__("ccm_4441545f3030346232333638");
extern const unsigned char ref_data_004b2380_004b2380[] __asm__("ccm_4441545f3030346232333830");
extern const unsigned char ref_a_sclneg_blextb_ll_004aea18[] __asm__("ccm_4441545f3030346165613138");
extern const unsigned char ref_a_fs_clneg_bl_004aea38[] __asm__("ccm_4441545f3030346165613338");
extern const unsigned char ref_a_fs_clneg_blext_wl_004aea50[] __asm__("ccm_4441545f3030346165613530");
extern const unsigned char ref_a_fs_clneg_blext_wl_0_004aea70[] __asm__("ccm_4441545f3030346165613730");
extern const unsigned char ref_a_fb_cgmoveq_l0_lbr_004aeab8[] __asm__("ccm_4441545f3030346165616238");
extern const unsigned char ref_data_004b23c0_004b23c0[] __asm__("ccm_4441545f3030346232336330");
extern const unsigned char ref_data_004b23d8_004b23d8[] __asm__("ccm_4441545f3030346232336438");
extern const unsigned char ref_data_004b23f0_004b23f0[] __asm__("ccm_4441545f3030346232336630");
extern const unsigned char ref_a_fs_clneg_blextb_l_004aea98[] __asm__("ccm_4441545f3030346165613938");
extern const unsigned char ref_a_clr_bl_004b2480[] __asm__("ccm_735f434c522e425f246c5f3030346232343830");
extern const unsigned char ref_a_moveq_lrl_004b2500[] __asm__("ccm_735f4d4f5645512e4c5f2324722c246c5f3030346232353030");
extern const unsigned char ref_a_move_brl_004b24b0[] __asm__("ccm_735f4d4f56452e425f24722c246c5f3030346232346230");
extern const unsigned char ref_data_004aad28_004aad28[] __asm__("ccm_5054525f4441545f3030346161643238");
extern const unsigned char ref_a_move_ll2_a7_move_l_0_004b2768[] __asm__("ccm_735f4d4f56452e4c5f246c3a322c2d284137295f4d4f56452e4c5f44302c2d2841375f3030346232373638");
extern const unsigned char ref_a_clr_wl_004b2490[] __asm__("ccm_735f434c522e575f246c5f3030346232343930");
extern const unsigned char ref_a_move_wrl_004b24c0[] __asm__("ccm_735f4d4f56452e575f24722c246c5f3030346232346330");
extern const unsigned char ref_a_sub_lll_004b24d0[] __asm__("ccm_735f5355422e4c5f246c2c246c5f3030346232346430");
extern const unsigned char ref_a_move_ll2_a7_move_l_1_004b27f0[] __asm__("ccm_735f4d4f56452e4c5f246c3a322c2d284137295f4d4f56452e4c5f44302c2d2841375f3030346232376630");
extern const unsigned char ref_a_clr_ll_004b24a0[] __asm__("ccm_735f434c522e4c5f246c5f3030346232346130");
extern const unsigned char ref_a_imoveq_lr1_zmove_004b2510[] __asm__("ccm_735f24495f4d4f5645512e4c5f2324722c24315f245a5f4d4f56452e4c5f24312c245f3030346232353130");
extern const unsigned char ref_a_move_lrl_004b24e0[] __asm__("ccm_735f4d4f56452e4c5f24722c246c5f3030346232346530");
extern const unsigned char ref_a_move_wrl_0_004b24f0[] __asm__("ccm_735f4d4f56452e575f2324722c246c5f3030346232346630");
extern const unsigned char ref_a_move_ll2_a7_move_l_2_004b2878[] __asm__("ccm_735f4d4f56452e4c5f246c3a322c2d284137295f4d4f56452e4c5f44302c2d2841375f3030346232383738");
extern const unsigned char ref_data_004ab298_004ab298[] __asm__("ccm_5054525f4441545f3030346162323938");
extern const unsigned char ref_a_move_lrl_0_004b2538[] __asm__("ccm_735f4d4f56452e4c5f2324722c246c5f3030346232353338");
extern const unsigned char ref_data_004ab2a8_004ab2a8[] __asm__("ccm_5054525f4441545f3030346162326138");
extern const unsigned char ref_a_move_lr1_lmove_lr_004b2548[] __asm__("ccm_735f4d4f56452e4c5f2324723a312c246c5f4d4f56452e4c5f2324723a322c246c3a5f3030346232353438");
extern const unsigned char ref_a_move_lrlmove_lrx_004b2570[] __asm__("ccm_735f4d4f56452e4c5f24722c246c5f4d4f56452e4c5f24723a78342c246c3a78345f3030346232353730");
extern const unsigned char ref_data_004ab3b8_004ab3b8[] __asm__("ccm_5054525f4441545f3030346162336238");
extern const unsigned char ref_a_lea_rl_004b2608[] __asm__("ccm_735f4c45415f24722c246c5f3030346232363038");
extern const unsigned char ref_a_lea_r1_move_w1_l_004b2618[] __asm__("ccm_735f4c45415f24722c24315f4d4f56452e575f24312c246c5f3030346232363138");
extern const unsigned char ref_a_lea_r1_move_l1_l_004b2638[] __asm__("ccm_735f4c45415f24722c24315f4d4f56452e4c5f24312c246c5f3030346232363338");
extern const unsigned char ref_data_004aa7f8_004aa7f8[] __asm__("ccm_5054525f4441545f3030346161376638");
extern const unsigned char ref_a_move_lrglglea_gp_004b2658[] __asm__("ccm_735f4d4f56452e4c5f2324722d24672c246c5f24675f4c45415f24672850432c246c5f3030346232363538");
extern const unsigned char ref_a_move_lrg1_glea_gp_004b2680[] __asm__("ccm_735f4d4f56452e4c5f2324722d24672c24315f24675f4c45415f24672850432c24315f3030346232363830");
extern const unsigned char ref_a_move_lrg1_glea_gp_0_004b26b8[] __asm__("ccm_735f4d4f56452e4c5f2324722d24672c24315f24675f4c45415f24672850432c24315f3030346232366238");
extern const unsigned char ref_data_004ab350_004ab350[] __asm__("ccm_5054525f4441545f3030346162333530");
extern const unsigned char ref_a_move_brz1_l1_move_004b29a0[] __asm__("ccm_735f4d4f56452e425f2824723a7a3a31292b2c28246c3a31292b5f4d4f56452e425f285f3030346232396130");
extern const unsigned char ref_a_move_brz1_l1_move_0_004b29e8[] __asm__("ccm_735f4d4f56452e425f2824723a7a3a31292b2c28246c3a31292b5f4d4f56452e425f285f3030346232396538");
extern const unsigned char ref_a_move_brz1_l1_move_1_004b2a48[] __asm__("ccm_735f4d4f56452e425f2824723a7a3a31292b2c28246c3a31292b5f4d4f56452e425f285f3030346232613438");
extern const unsigned char ref_a_move_ll11_gmove_b_004b2ac0[] __asm__("ccm_735f4d4f56452e4c5f23244c2d312c24315f24675f4d4f56452e425f2824723a7a3a5f3030346232616330");
extern const unsigned char ref_a_move_ll1_gmove_br_004b2b10[] __asm__("ccm_735f4d4f56452e4c5f23244c2c24315f24675f4d4f56452e425f2824723a7a3a31295f3030346232623130");
extern const unsigned char ref_a_move_lrz1_l1_move_004b2b68[] __asm__("ccm_735f4d4f56452e4c5f2824723a7a3a31292b2c28246c3a31292b5f4d4f56452e575f285f3030346232623638");
extern const unsigned char ref_a_move_lrz1_l1_move_0_004b2bb0[] __asm__("ccm_735f4d4f56452e4c5f2824723a7a3a31292b2c28246c3a31292b5f4d4f56452e4c5f285f3030346232626230");
extern const unsigned char ref_a_move_lrz1_l1_move_1_004b2bf8[] __asm__("ccm_735f4d4f56452e4c5f2824723a7a3a31292b2c28246c3a31292b5f4d4f56452e4c5f285f3030346232626638");
extern const unsigned char ref_a_move_lrz1_l1_move_2_004b2c58[] __asm__("ccm_735f4d4f56452e4c5f2824723a7a3a31292b2c28246c3a31292b5f4d4f56452e4c5f285f3030346232633538");
extern const unsigned char ref_a_move_ll2411_gmov_004b2cb8[] __asm__("ccm_735f4d4f56452e4c5f232828244c2d32292f34292d312c24315f24675f4d4f56452e5f3030346232636238");
extern const unsigned char ref_a_move_ll241_gmove_004b2d28[] __asm__("ccm_735f4d4f56452e4c5f2328244c2d32292f342c24315f24675f4d4f56452e4c5f28245f3030346232643238");
extern const unsigned char ref_a_move_ll411_gmove_004b2da0[] __asm__("ccm_735f4d4f56452e4c5f2328244c2f34292d312c24315f24675f4d4f56452e4c5f28245f3030346232646130");
extern const unsigned char ref_a_move_ll41_gmove_l_004b2df8[] __asm__("ccm_735f4d4f56452e4c5f23244c2f342c24315f24675f4d4f56452e4c5f2824723a7a3a5f3030346232646638");
extern const unsigned char ref_data_004b34c8_004b34c8[] __asm__("ccm_4441545f3030346233346338");
extern const unsigned char ref_data_004b34e0_004b34e0[] __asm__("ccm_4441545f3030346233346530");
extern const unsigned char ref_data_004b34f8_004b34f8[] __asm__("ccm_4441545f3030346233346638");
extern const unsigned char ref_data_004b3510_004b3510[] __asm__("ccm_4441545f3030346233353130");
extern const unsigned char ref_data_004b3528_004b3528[] __asm__("ccm_4441545f3030346233353238");
extern const unsigned char ref_data_004b3540_004b3540[] __asm__("ccm_4441545f3030346233353430");
extern const unsigned char ref_data_004b3558_004b3558[] __asm__("ccm_4441545f3030346233353538");
extern const unsigned char ref_data_004b3570_004b3570[] __asm__("ccm_4441545f3030346233353730");
extern const unsigned char ref_data_004b3588_004b3588[] __asm__("ccm_4441545f3030346233353838");
extern const unsigned char ref_data_004b35a0_004b35a0[] __asm__("ccm_4441545f3030346233356130");
extern const unsigned char ref_data_004b35b8_004b35b8[] __asm__("ccm_4441545f3030346233356238");
extern const unsigned char ref_data_004b35d0_004b35d0[] __asm__("ccm_4441545f3030346233356430");
extern const unsigned char ref_data_004b35e8_004b35e8[] __asm__("ccm_4441545f3030346233356538");
extern const unsigned char ref_data_004b3600_004b3600[] __asm__("ccm_4441545f3030346233363030");
extern const unsigned char ref_data_004b3618_004b3618[] __asm__("ccm_4441545f3030346233363138");
extern const unsigned char ref_data_004b3630_004b3630[] __asm__("ccm_4441545f3030346233363330");
extern const unsigned char ref_data_004b3648_004b3648[] __asm__("ccm_4441545f3030346233363438");
extern const unsigned char ref_data_004b3660_004b3660[] __asm__("ccm_4441545f3030346233363630");
extern const unsigned char ref_data_004b3678_004b3678[] __asm__("ccm_4441545f3030346233363738");
extern const unsigned char ref_data_004b3690_004b3690[] __asm__("ccm_4441545f3030346233363930");
extern const unsigned char ref_data_004b36a8_004b36a8[] __asm__("ccm_4441545f3030346233366138");
extern const unsigned char ref_data_004b36c0_004b36c0[] __asm__("ccm_4441545f3030346233366330");
extern const unsigned char ref_data_004b36d8_004b36d8[] __asm__("ccm_4441545f3030346233366438");
extern const unsigned char ref_data_004b36f0_004b36f0[] __asm__("ccm_4441545f3030346233366630");
extern const unsigned char ref_data_004b3708_004b3708[] __asm__("ccm_4441545f3030346233373038");
extern const unsigned char ref_data_004b3720_004b3720[] __asm__("ccm_4441545f3030346233373230");
extern const unsigned char ref_data_004b3738_004b3738[] __asm__("ccm_4441545f3030346233373338");
extern const unsigned char ref_data_004b3750_004b3750[] __asm__("ccm_4441545f3030346233373530");
extern const unsigned char ref_data_004b3768_004b3768[] __asm__("ccm_4441545f3030346233373638");
extern const unsigned char ref_data_004b3780_004b3780[] __asm__("ccm_4441545f3030346233373830");
extern const unsigned char ref_data_004b3798_004b3798[] __asm__("ccm_4441545f3030346233373938");
extern const unsigned char ref_data_004b37b0_004b37b0[] __asm__("ccm_4441545f3030346233376230");
extern const unsigned char ref_data_004b37c8_004b37c8[] __asm__("ccm_4441545f3030346233376338");
extern const unsigned char ref_data_004b37e0_004b37e0[] __asm__("ccm_4441545f3030346233376530");
extern const unsigned char ref_data_004b37f8_004b37f8[] __asm__("ccm_4441545f3030346233376638");
extern const unsigned char ref_data_004b3810_004b3810[] __asm__("ccm_4441545f3030346233383130");
extern const unsigned char ref_data_004b3828_004b3828[] __asm__("ccm_4441545f3030346233383238");
extern const unsigned char ref_data_004b3840_004b3840[] __asm__("ccm_4441545f3030346233383430");
extern const unsigned char ref_data_004b3858_004b3858[] __asm__("ccm_4441545f3030346233383538");
extern const unsigned char ref_data_004b3870_004b3870[] __asm__("ccm_4441545f3030346233383730");
extern const unsigned char ref_data_004b3888_004b3888[] __asm__("ccm_4441545f3030346233383838");
extern const unsigned char ref_data_004b38a0_004b38a0[] __asm__("ccm_4441545f3030346233386130");
extern const unsigned char ref_data_004b38b8_004b38b8[] __asm__("ccm_4441545f3030346233386238");
extern const unsigned char ref_data_004b38d0_004b38d0[] __asm__("ccm_4441545f3030346233386430");
extern const unsigned char ref_data_004ab3b0_004ab3b0[] __asm__("ccm_5054525f4441545f3030346162336230");
extern const unsigned char ref_a_bfclr_lol_004b3490[] __asm__("ccm_735f4246434c525f246c2428244f3a244c24295f3030346233343930");
extern const unsigned char ref_a_bfins_rlol_004b3478[] __asm__("ccm_735f4246494e535f24722c246c2428244f3a244c24295f3030346233343738");
extern const unsigned char ref_a_fmovecr_x0x0f_l_004b25b8[] __asm__("ccm_735f464d4f564543522e585f23307830662c246c5f3030346232356238");
extern const unsigned char ref_data_004a9e00_004a9e00[] __asm__("ccm_5054525f4441545f3030346139653030");
extern const unsigned char ref_a_fmovecr_x0x32_l_004b25d0[] __asm__("ccm_735f464d4f564543522e585f23307833322c246c5f3030346232356430");
extern const unsigned char ref_a_fmove_srl_004b2598[] __asm__("ccm_735f464d4f56452e535f24722c246c5f3030346232353938");
extern const unsigned char ref_data_004ab018_004ab018[] __asm__("ccm_5054525f4441545f3030346162303138");
extern const unsigned char ref_a_fmove_srl_0_004b25a8[] __asm__("ccm_735f464d4f56452e535f2324722c246c5f3030346232356138");
extern const unsigned char ref_a_fmove_drl_004b25e8[] __asm__("ccm_735f464d4f56452e445f24722c246c5f3030346232356538");
extern const unsigned char ref_data_004ab028_004ab028[] __asm__("ccm_5054525f4441545f3030346162303238");
extern const unsigned char ref_a_fmove_xrl_004b25f8[] __asm__("ccm_735f464d4f56452e585f24722c246c5f3030346232356638");
extern const unsigned char ref_a_move_ld0_a7_move_l_004b2900[] __asm__("ccm_735f4d4f56452e4c5f44302c2d284137295f4d4f56452e4c5f23246c3a312c44305f465f3030346232393030");
extern const unsigned char ref_a_move_ld0_a7_move_l_0_004b2950[] __asm__("ccm_735f4d4f56452e4c5f44302c2d284137295f4d4f56452e4c5f23246c3a312c44305f465f3030346232393530");
extern const unsigned char ref_data_004ab4b0_004ab4b0[] __asm__("ccm_5054525f4441545f3030346162346230");
extern const unsigned char ref_data_004b3b38_004b3b38[] __asm__("ccm_4441545f3030346233623338");
extern const unsigned char ref_data_004ab4c0_004ab4c0[] __asm__("ccm_5054525f4441545f3030346162346330");
extern const unsigned char ref_data_004b3b50_004b3b50[] __asm__("ccm_5054525f4441545f3030346233623530");
extern const unsigned char ref_a_xnadds_yj3_004b2e50[] __asm__("ccm_735f2478244e5f5f616464732479244a335f3030346232653530");
extern const unsigned char ref_a_xnaddd_yj3_004b2e68[] __asm__("ccm_735f2478244e5f5f616464642479244a335f3030346232653638");
extern const unsigned char ref_data_004b3b58_004b3b58[] __asm__("ccm_4441545f3030346233623538");
extern const unsigned char ref_data_004b3b70_004b3b70[] __asm__("ccm_4441545f3030346233623730");
extern const unsigned char ref_data_004b3b98_004b3b98[] __asm__("ccm_4441545f3030346233623938");
extern const unsigned char ref_data_004b3bb0_004b3bb0[] __asm__("ccm_5054525f4441545f3030346233626230");
extern const unsigned char ref_a_xnsubs_yj3_004b2e80[] __asm__("ccm_735f2478244e5f5f737562732479244a335f3030346232653830");
extern const unsigned char ref_a_xnsubd_yj3_004b2e98[] __asm__("ccm_735f2478244e5f5f737562642479244a335f3030346232653938");
extern const unsigned char ref_data_004b3bb8_004b3bb8[] __asm__("ccm_4441545f3030346233626238");
extern const unsigned char ref_data_004b3bd0_004b3bd0[] __asm__("ccm_4441545f3030346233626430");
extern const unsigned char ref_data_004b3bf8_004b3bf8[] __asm__("ccm_4441545f3030346233626638");
extern const unsigned char ref_data_004b3c10_004b3c10[] __asm__("ccm_5054525f4441545f3030346233633130");
extern const unsigned char ref_a_xnmuls_yj3_004b2eb0[] __asm__("ccm_735f2478244e5f5f6d756c732479244a335f3030346232656230");
extern const unsigned char ref_a_xnmuld_yj3_004b2ec8[] __asm__("ccm_735f2478244e5f5f6d756c642479244a335f3030346232656338");
extern const unsigned char ref_data_004b3c18_004b3c18[] __asm__("ccm_4441545f3030346233633138");
extern const unsigned char ref_data_004b3c30_004b3c30[] __asm__("ccm_4441545f3030346233633330");
extern const unsigned char ref_data_004ab0c8_004ab0c8[] __asm__("ccm_5054525f4441545f3030346162306338");
extern const unsigned char ref_a_lr_3_004b470c[] __asm__("ccm_735f7b246c7d7b24727d5f3030346234373063");
extern const unsigned char ref_data_004ab0c0_004ab0c0[] __asm__("ccm_5054525f4441545f3030346162306330");
extern const unsigned char ref_a_lr_4_004b4718[] __asm__("ccm_735f7b246c7d7b24727d5f3030346234373138");
extern const unsigned char ref_data_004b3c58_004b3c58[] __asm__("ccm_4441545f3030346233633538");
extern const unsigned char ref_data_004b3c70_004b3c70[] __asm__("ccm_4441545f3030346233633730");
extern const unsigned char ref_data_004b3c88_004b3c88[] __asm__("ccm_5054525f4441545f3030346233633838");
extern const unsigned char ref_a_clr_wlmove_br1_lc_004b33a8[] __asm__("ccm_735f434c522e575f246c5f4d4f56452e425f24723a312c246c5f434c522e575f24315f3030346233336138");
extern const unsigned char ref_data_004b3c90_004b3c90[] __asm__("ccm_5054525f4441545f3030346233633930");
extern const unsigned char ref_a_move_br1_lext_wlm_004b33f0[] __asm__("ccm_735f4d4f56452e425f24723a312c246c5f4558542e575f246c5f4d4f56452e425f245f3030346233336630");
extern const unsigned char ref_data_004b3c98_004b3c98[] __asm__("ccm_4441545f3030346233633938");
extern const unsigned char ref_data_004b3cb0_004b3cb0[] __asm__("ccm_4441545f3030346233636230");
extern const unsigned char ref_a_lr_5_004b4724[] __asm__("ccm_735f7b246c7d7b24727d5f3030346234373234");
extern const unsigned char ref_a_lr_6_004b4730[] __asm__("ccm_735f7b246c7d7b24727d5f3030346234373330");
extern const unsigned char ref_data_004b3cd8_004b3cd8[] __asm__("ccm_4441545f3030346233636438");
extern const unsigned char ref_data_004b3cf0_004b3cf0[] __asm__("ccm_4441545f3030346233636630");
extern const unsigned char ref_data_004b3d08_004b3d08[] __asm__("ccm_5054525f4441545f3030346233643038");
extern const unsigned char ref_a_move_wr1_lmulu_wr_004b3438[] __asm__("ccm_735f4d4f56452e575f24723a312c246c5f4d554c552e575f24723a322c246c5f3030346233343338");
extern const unsigned char ref_data_004b3d10_004b3d10[] __asm__("ccm_5054525f4441545f3030346233643130");
extern const unsigned char ref_a_move_wr1_lmuls_wr_004b3458[] __asm__("ccm_735f4d4f56452e575f24723a312c246c5f4d554c532e575f24723a322c246c5f3030346233343538");
extern const unsigned char ref_data_004b3d18_004b3d18[] __asm__("ccm_4441545f3030346233643138");
extern const unsigned char ref_data_004b3d30_004b3d30[] __asm__("ccm_4441545f3030346233643330");
extern const unsigned char ref_data_004b3d58_004b3d58[] __asm__("ccm_4441545f3030346233643538");
extern const unsigned char ref_data_004b3d70_004b3d70[] __asm__("ccm_5054525f4441545f3030346233643730");
extern const unsigned char ref_a_xndivs_yj3_004b2ee0[] __asm__("ccm_735f2478244e5f5f646976732479244a335f3030346232656530");
extern const unsigned char ref_a_xndivd_yj3_004b2ef8[] __asm__("ccm_735f2478244e5f5f646976642479244a335f3030346232656638");
extern const unsigned char ref_data_004b3d78_004b3d78[] __asm__("ccm_4441545f3030346233643738");
extern const unsigned char ref_data_004b3d90_004b3d90[] __asm__("ccm_4441545f3030346233643930");
extern const unsigned char ref_data_004b3dd8_004b3dd8[] __asm__("ccm_4441545f3030346233646438");
extern const unsigned char ref_data_004b3df0_004b3df0[] __asm__("ccm_5054525f4441545f3030346233646630");
extern const unsigned char ref_a_xnnegs_yj2_004b2f10[] __asm__("ccm_735f2478244e5f5f6e6567732479244a325f3030346232663130");
extern const unsigned char ref_a_xnnegd_yj2_004b2f28[] __asm__("ccm_735f2478244e5f5f6e6567642479244a325f3030346232663238");
extern const unsigned char ref_data_004ab068_004ab068[] __asm__("ccm_5054525f4441545f3030346162303638");
extern const unsigned char ref_data_004ab070_004ab070[] __asm__("ccm_5054525f4441545f3030346162303730");
extern const unsigned char ref_data_004b3e28_004b3e28[] __asm__("ccm_4441545f3030346233653238");
extern const unsigned char ref_data_004b3e40_004b3e40[] __asm__("ccm_4441545f3030346233653430");
extern const unsigned char ref_data_004b3e58_004b3e58[] __asm__("ccm_4441545f3030346233653538");
extern const unsigned char ref_data_004b3e70_004b3e70[] __asm__("ccm_5054525f4441545f3030346233653730");
extern const unsigned char ref_a_clr_wlmove_brl_004b31a0[] __asm__("ccm_735f434c522e575f246c5f4d4f56452e425f24722c246c5f3030346233316130");
extern const unsigned char ref_data_004b3e78_004b3e78[] __asm__("ccm_5054525f4441545f3030346233653738");
extern const unsigned char ref_a_moveq_l0_lmove_br_004b31b8[] __asm__("ccm_735f4d4f5645512e4c5f23302c246c5f4d4f56452e425f24722c246c5f3030346233316238");
extern const unsigned char ref_data_004b3e80_004b3e80[] __asm__("ccm_5054525f4441545f3030346233653830");
extern const unsigned char ref_a_moveq_l0_lmove_wr_004b31d8[] __asm__("ccm_735f4d4f5645512e4c5f23302c246c5f4d4f56452e575f24722c246c5f3030346233316438");
extern const unsigned char ref_data_004b3ed0_004b3ed0[] __asm__("ccm_4441545f3030346233656430");
extern const unsigned char ref_data_004b3ee8_004b3ee8[] __asm__("ccm_4441545f3030346233656538");
extern const unsigned char ref_data_004b3f00_004b3f00[] __asm__("ccm_5054525f4441545f3030346233663030");
extern const unsigned char ref_a_xnstod_yj2_004b2f40[] __asm__("ccm_735f2478244e5f5f73746f642479244a325f3030346232663430");
extern const unsigned char ref_data_004b3f08_004b3f08[] __asm__("ccm_5054525f4441545f3030346233663038");
extern const unsigned char ref_a_xndtos_yj2_004b2f58[] __asm__("ccm_735f2478244e5f5f64746f732479244a325f3030346232663538");
extern const unsigned char ref_data_004b3f40_004b3f40[] __asm__("ccm_4441545f3030346233663430");
extern const unsigned char ref_data_004b3f58_004b3f58[] __asm__("ccm_4441545f3030346233663538");
extern const unsigned char ref_data_004b3f70_004b3f70[] __asm__("ccm_4441545f3030346233663730");
extern const unsigned char ref_data_004b3f88_004b3f88[] __asm__("ccm_4441545f3030346233663838");
extern const unsigned char ref_data_004a94c8_004a94c8[] __asm__("ccm_5054525f4441545f3030346139346338");
extern const unsigned char ref_data_004b3fa0_004b3fa0[] __asm__("ccm_5054525f4441545f3030346233666130");
extern const unsigned char ref_a_xnstosl_yj1_004b2f70[] __asm__("ccm_735f2478244e5f5f73746f736c2479244a315f3030346232663730");
extern const unsigned char ref_data_004a94d0_004a94d0[] __asm__("ccm_5054525f4441545f3030346139346430");
extern const unsigned char ref_data_004b3fa8_004b3fa8[] __asm__("ccm_5054525f4441545f3030346233666138");
extern const unsigned char ref_a_xnstoul_yj1_004b2f88[] __asm__("ccm_735f2478244e5f5f73746f756c2479244a315f3030346232663838");
extern const unsigned char ref_data_004b3fb0_004b3fb0[] __asm__("ccm_5054525f4441545f3030346233666230");
extern const unsigned char ref_a_xndtosl_yj1_004b2fa0[] __asm__("ccm_735f2478244e5f5f64746f736c2479244a315f3030346232666130");
extern const unsigned char ref_data_004b3fb8_004b3fb8[] __asm__("ccm_5054525f4441545f3030346233666238");
extern const unsigned char ref_a_xndtoul_yj1_004b2fb8[] __asm__("ccm_735f2478244e5f5f64746f756c2479244a315f3030346232666238");
extern const unsigned char ref_data_004a94e0_004a94e0[] __asm__("ccm_5054525f4441545f3030346139346530");
extern const unsigned char ref_data_004a94e8_004a94e8[] __asm__("ccm_5054525f4441545f3030346139346538");
extern const unsigned char ref_data_004a94f0_004a94f0[] __asm__("ccm_5054525f4441545f3030346139346630");
extern const unsigned char ref_data_004a94f8_004a94f8[] __asm__("ccm_5054525f4441545f3030346139346638");
extern const unsigned char ref_data_004b4020_004b4020[] __asm__("ccm_4441545f3030346234303230");
extern const unsigned char ref_data_004b4038_004b4038[] __asm__("ccm_4441545f3030346234303338");
extern const unsigned char ref_data_004b4050_004b4050[] __asm__("ccm_4441545f3030346234303530");
extern const unsigned char ref_data_004b4068_004b4068[] __asm__("ccm_4441545f3030346234303638");
extern const unsigned char ref_data_004b4080_004b4080[] __asm__("ccm_4441545f3030346234303830");
extern const unsigned char ref_data_004b4098_004b4098[] __asm__("ccm_4441545f3030346234303938");
extern const unsigned char ref_data_004b40b0_004b40b0[] __asm__("ccm_4441545f3030346234306230");
extern const unsigned char ref_data_004b40c8_004b40c8[] __asm__("ccm_4441545f3030346234306338");
extern const unsigned char ref_data_004b40e0_004b40e0[] __asm__("ccm_4441545f3030346234306530");
extern const unsigned char ref_data_004b40f8_004b40f8[] __asm__("ccm_4441545f3030346234306638");
extern const unsigned char ref_data_004b4110_004b4110[] __asm__("ccm_4441545f3030346234313130");
extern const unsigned char ref_data_004b4128_004b4128[] __asm__("ccm_4441545f3030346234313238");
extern const unsigned char ref_data_004b4140_004b4140[] __asm__("ccm_5054525f4441545f3030346234313430");
extern const unsigned char ref_a_ext_wd0_ext_ld0_xz_004b2fd0[] __asm__("ccm_735f4558542e575f44305f4558542e4c5f44305f24783a7a244e5f5f736c746f73245f3030346232666430");
extern const unsigned char ref_data_004b4148_004b4148[] __asm__("ccm_5054525f4441545f3030346234313438");
extern const unsigned char ref_a_and_l0xff_d0_xznu_004b3018[] __asm__("ccm_735f414e442e4c5f23307866662c44305f24783a7a244e5f5f756c746f732479244a5f3030346233303138");
extern const unsigned char ref_data_004b4150_004b4150[] __asm__("ccm_5054525f4441545f3030346234313530");
extern const unsigned char ref_a_ext_ld0_xznsltos_004b3040[] __asm__("ccm_735f4558542e4c5f44305f24783a7a244e5f5f736c746f732479244a315f3030346233303430");
extern const unsigned char ref_data_004b4158_004b4158[] __asm__("ccm_5054525f4441545f3030346234313538");
extern const unsigned char ref_a_and_l0xffff_d0_xz_004b3060[] __asm__("ccm_735f414e442e4c5f233078666666662c44305f24783a7a244e5f5f756c746f7324795f3030346233303630");
extern const unsigned char ref_data_004b4160_004b4160[] __asm__("ccm_5054525f4441545f3030346234313630");
extern const unsigned char ref_a_xznsltos_yj1_004b3088[] __asm__("ccm_735f24783a7a244e5f5f736c746f732479244a315f3030346233303838");
extern const unsigned char ref_data_004b4168_004b4168[] __asm__("ccm_5054525f4441545f3030346234313638");
extern const unsigned char ref_a_xznultos_yj1_004b30a0[] __asm__("ccm_735f24783a7a244e5f5f756c746f732479244a315f3030346233306130");
extern const unsigned char ref_data_004b4170_004b4170[] __asm__("ccm_5054525f4441545f3030346234313730");
extern const unsigned char ref_a_ext_wd0_ext_ld0_xz_0_004b30b8[] __asm__("ccm_735f4558542e575f44305f4558542e4c5f44305f24783a7a244e5f5f736c746f64245f3030346233306238");
extern const unsigned char ref_data_004b4178_004b4178[] __asm__("ccm_5054525f4441545f3030346234313738");
extern const unsigned char ref_a_and_l0xff_d0_xznu_0_004b3100[] __asm__("ccm_735f414e442e4c5f23307866662c44305f24783a7a244e5f5f756c746f642479244a5f3030346233313030");
extern const unsigned char ref_data_004b4180_004b4180[] __asm__("ccm_5054525f4441545f3030346234313830");
extern const unsigned char ref_a_ext_ld0_xznsltod_004b3128[] __asm__("ccm_735f4558542e4c5f44305f24783a7a244e5f5f736c746f642479244a315f3030346233313238");
extern const unsigned char ref_data_004b4188_004b4188[] __asm__("ccm_5054525f4441545f3030346234313838");
extern const unsigned char ref_a_and_l0xffff_d0_xz_0_004b3148[] __asm__("ccm_735f414e442e4c5f233078666666662c44305f24783a7a244e5f5f756c746f6424795f3030346233313438");
extern const unsigned char ref_data_004b4190_004b4190[] __asm__("ccm_5054525f4441545f3030346234313930");
extern const unsigned char ref_a_xznsltod_yj1_004b3170[] __asm__("ccm_735f24783a7a244e5f5f736c746f642479244a315f3030346233313730");
extern const unsigned char ref_data_004b4198_004b4198[] __asm__("ccm_5054525f4441545f3030346234313938");
extern const unsigned char ref_a_xznultod_yj1_004b3188[] __asm__("ccm_735f24783a7a244e5f5f756c746f642479244a315f3030346233313838");
extern const unsigned char ref_data_004b3e88_004b3e88[] __asm__("ccm_4441545f3030346233653838");
extern const unsigned char ref_data_004b3ea0_004b3ea0[] __asm__("ccm_4441545f3030346233656130");
extern const unsigned char ref_data_004b3eb8_004b3eb8[] __asm__("ccm_4441545f3030346233656238");
extern const unsigned char ref_data_004b3f10_004b3f10[] __asm__("ccm_4441545f3030346233663130");
extern const unsigned char ref_data_004b3f28_004b3f28[] __asm__("ccm_4441545f3030346233663238");
extern const unsigned char ref_data_004b3fc0_004b3fc0[] __asm__("ccm_4441545f3030346233666330");
extern const unsigned char ref_data_004b3fd8_004b3fd8[] __asm__("ccm_4441545f3030346233666438");
extern const unsigned char ref_data_004b3ff0_004b3ff0[] __asm__("ccm_4441545f3030346233666630");
extern const unsigned char ref_data_004b4008_004b4008[] __asm__("ccm_4441545f3030346234303038");
extern const unsigned char ref_data_004b41a0_004b41a0[] __asm__("ccm_4441545f3030346234316130");
extern const unsigned char ref_data_004b41b8_004b41b8[] __asm__("ccm_4441545f3030346234316238");
extern const unsigned char ref_data_004b41d0_004b41d0[] __asm__("ccm_4441545f3030346234316430");
extern const unsigned char ref_data_004b41e8_004b41e8[] __asm__("ccm_4441545f3030346234316538");
extern const unsigned char ref_data_004b4200_004b4200[] __asm__("ccm_4441545f3030346234323030");
extern const unsigned char ref_data_004b4218_004b4218[] __asm__("ccm_4441545f3030346234323138");
extern const unsigned char ref_data_004b4230_004b4230[] __asm__("ccm_4441545f3030346234323330");
extern const unsigned char ref_data_004b4248_004b4248[] __asm__("ccm_4441545f3030346234323438");
extern const unsigned char ref_data_004b4260_004b4260[] __asm__("ccm_4441545f3030346234323630");
extern const unsigned char ref_data_004b4278_004b4278[] __asm__("ccm_4441545f3030346234323738");
extern const unsigned char ref_data_004b4290_004b4290[] __asm__("ccm_4441545f3030346234323930");
extern const unsigned char ref_data_004b42a8_004b42a8[] __asm__("ccm_4441545f3030346234326138");
extern const unsigned char ref_a_extb_ld0_xznslto_004b2ff8[] __asm__("ccm_735f455854422e4c5f44305f24783a7a244e5f5f736c746f732479244a315f3030346232666638");
extern const unsigned char ref_a_extb_ld0_xznslto_0_004b30e0[] __asm__("ccm_735f455854422e4c5f44305f24783a7a244e5f5f736c746f642479244a315f3030346233306530");
extern const unsigned char ref_data_004ab3a0_004ab3a0[] __asm__("ccm_5054525f4441545f3030346162336130");
extern const unsigned char ref_a_lol_004b473c[] __asm__("ccm_4441545f3030346234373363");
extern const unsigned char ref_data_004ab3a8_004ab3a8[] __asm__("ccm_5054525f4441545f3030346162336138");
extern const unsigned char ref_a_lol_0_004b4748[] __asm__("ccm_4441545f3030346234373438");
extern const unsigned char ref_data_004b4350_004b4350[] __asm__("ccm_4441545f3030346234333530");
extern const unsigned char ref_data_004b4368_004b4368[] __asm__("ccm_4441545f3030346234333638");
extern const unsigned char ref_data_004b4380_004b4380[] __asm__("ccm_5054525f4441545f3030346234333830");
extern const unsigned char ref_a_bfexts_rl_004b34a8[] __asm__("ccm_735f4246455854535f24722c246c5f3030346233346138");
extern const unsigned char ref_data_004b4388_004b4388[] __asm__("ccm_5054525f4441545f3030346234333838");
extern const unsigned char ref_a_bfextu_rl_004b34b8[] __asm__("ccm_735f4246455854555f24722c246c5f3030346233346238");
extern const unsigned char ref_data_004b43c0_004b43c0[] __asm__("ccm_4441545f3030346234336330");
extern const unsigned char ref_data_004b43d8_004b43d8[] __asm__("ccm_4441545f3030346234336438");
extern const unsigned char ref_data_004b43f0_004b43f0[] __asm__("ccm_5054525f4441545f3030346234336630");
extern const unsigned char ref_a_fmove_srl_1_004b31f8[] __asm__("ccm_735f464d4f56452e535f24722c246c5f3030346233316638");
extern const unsigned char ref_data_004b43f8_004b43f8[] __asm__("ccm_5054525f4441545f3030346234336638");
extern const unsigned char ref_a_fmove_drl_0_004b3208[] __asm__("ccm_735f464d4f56452e445f24722c246c5f3030346233323038");
extern const unsigned char ref_data_004b4430_004b4430[] __asm__("ccm_4441545f3030346234343330");
extern const unsigned char ref_data_004ab1d8_004ab1d8[] __asm__("ccm_5054525f4441545f3030346162316438");
extern const unsigned char ref_data_004b4448_004b4448[] __asm__("ccm_5054525f4441545f3030346234343438");
extern const unsigned char ref_a_fintrz_xr1_fmove_004b3218[] __asm__("ccm_735f46494e54525a2e585f24722c24315f464d4f56452e425f24312c246c5f3030346233323138");
extern const unsigned char ref_data_004ab230_004ab230[] __asm__("ccm_5054525f4441545f3030346162323330");
extern const unsigned char ref_a_fintrz_xr1_fmove_0_004b3238[] __asm__("ccm_735f46494e54525a2e585f24722c24315f464d4f56452e575f24312c246c5f3030346233323338");
extern const unsigned char ref_data_004ab288_004ab288[] __asm__("ccm_5054525f4441545f3030346162323838");
extern const unsigned char ref_a_fintrz_xr1_fmove_1_004b3258[] __asm__("ccm_735f46494e54525a2e585f24722c24315f464d4f56452e4c5f24312c246c5f3030346233323538");
extern const unsigned char ref_data_004b4498_004b4498[] __asm__("ccm_4441545f3030346234343938");
extern const unsigned char ref_data_004b44b0_004b44b0[] __asm__("ccm_5054525f4441545f3030346234346230");
extern const unsigned char ref_a_fintrz_xr1_fsub_s_004b3278[] __asm__("ccm_735f46494e54525a2e585f24722c24315f465355422e535f233a34662c24315f464d5f3030346233323738");
extern const unsigned char ref_data_004a9280_004a9280[] __asm__("ccm_5054525f4441545f3030346139323830");
extern const unsigned char ref_data_004b44e8_004b44e8[] __asm__("ccm_4441545f3030346234346538");
extern const unsigned char ref_data_004b4508_004b4508[] __asm__("ccm_4441545f3030346234353038");
extern const unsigned char ref_data_004b4500_004b4500[] __asm__("ccm_5054525f4441545f3030346234353030");
extern const unsigned char ref_a_xfintrz_y_004b32b8[] __asm__("ccm_735f24785f5f66696e74727a24795f3030346233326238");
extern const unsigned char ref_data_004b4520_004b4520[] __asm__("ccm_5054525f4441545f3030346234353230");
extern const unsigned char ref_a_xfuintrz_y_004b32c8[] __asm__("ccm_735f24785f5f6675696e74727a24795f3030346233326338");
extern const unsigned char ref_data_004b4558_004b4558[] __asm__("ccm_4441545f3030346234353538");
extern const unsigned char ref_data_004b4570_004b4570[] __asm__("ccm_4441545f3030346234353730");
extern const unsigned char ref_data_004b4588_004b4588[] __asm__("ccm_4441545f3030346234353838");
extern const unsigned char ref_data_004b45a0_004b45a0[] __asm__("ccm_4441545f3030346234356130");
extern const unsigned char ref_data_004b45b8_004b45b8[] __asm__("ccm_4441545f3030346234356238");
extern const unsigned char ref_data_004b45d0_004b45d0[] __asm__("ccm_4441545f3030346234356430");
extern const unsigned char ref_data_004b45e8_004b45e8[] __asm__("ccm_5054525f4441545f3030346234356538");
extern const unsigned char ref_a_fmove_brl_004b32d8[] __asm__("ccm_735f464d4f56452e425f24722c246c5f3030346233326438");
extern const unsigned char ref_data_004b45f0_004b45f0[] __asm__("ccm_5054525f4441545f3030346234356630");
extern const unsigned char ref_a_fmove_wrl_004b32e8[] __asm__("ccm_735f464d4f56452e575f24722c246c5f3030346233326538");
extern const unsigned char ref_data_004b45f8_004b45f8[] __asm__("ccm_5054525f4441545f3030346234356638");
extern const unsigned char ref_a_fmove_lrl_004b32f8[] __asm__("ccm_735f464d4f56452e4c5f24722c246c5f3030346233326638");
extern const unsigned char ref_data_004b4600_004b4600[] __asm__("ccm_5054525f4441545f3030346234363030");
extern const unsigned char ref_a_moveq_l01_move_br_004b3308[] __asm__("ccm_735f4d4f5645512e4c5f23302c24315f4d4f56452e425f24722c24315f464d4f56455f3030346233333038");
extern const unsigned char ref_data_004b4608_004b4608[] __asm__("ccm_5054525f4441545f3030346234363038");
extern const unsigned char ref_a_moveq_l01_move_wr_004b3338[] __asm__("ccm_735f4d4f5645512e4c5f23302c24315f4d4f56452e575f24722c24315f464d4f56455f3030346233333338");
extern const unsigned char ref_data_004b4610_004b4610[] __asm__("ccm_5054525f4441545f3030346234363130");
extern const unsigned char ref_a_move_lr1_bchg_l31_004b3368[] __asm__("ccm_735f4d4f56452e4c5f24722c24315f424348472e4c5f2333312c24315f464d4f56455f3030346233333638");
extern const unsigned char ref_data_004b4400_004b4400[] __asm__("ccm_4441545f3030346234343030");
extern const unsigned char ref_data_004b4418_004b4418[] __asm__("ccm_4441545f3030346234343138");
extern const unsigned char ref_data_004b4450_004b4450[] __asm__("ccm_4441545f3030346234343530");
extern const unsigned char ref_data_004b4468_004b4468[] __asm__("ccm_4441545f3030346234343638");
extern const unsigned char ref_data_004b4480_004b4480[] __asm__("ccm_4441545f3030346234343830");
extern const unsigned char ref_data_004b44b8_004b44b8[] __asm__("ccm_4441545f3030346234346238");
extern const unsigned char ref_data_004b44d0_004b44d0[] __asm__("ccm_4441545f3030346234346430");
extern const unsigned char ref_data_004b4618_004b4618[] __asm__("ccm_4441545f3030346234363138");
extern const unsigned char ref_data_004b4630_004b4630[] __asm__("ccm_4441545f3030346234363330");
extern const unsigned char ref_data_004b4648_004b4648[] __asm__("ccm_4441545f3030346234363438");
extern const unsigned char ref_data_004b4660_004b4660[] __asm__("ccm_4441545f3030346234363630");
extern const unsigned char ref_data_004b4678_004b4678[] __asm__("ccm_4441545f3030346234363738");
extern const unsigned char ref_data_004b4690_004b4690[] __asm__("ccm_4441545f3030346234363930");
extern const unsigned char ref_data_004b4528_004b4528[] __asm__("ccm_4441545f3030346234353238");
extern const unsigned char ref_data_004b4540_004b4540[] __asm__("ccm_4441545f3030346234353430");
extern const unsigned char ref_data_004b56b0_004b56b0[] __asm__("ccm_4441545f3030346235366230");
extern const unsigned char ref_a14_oct1998_004b56b4[] __asm__("ccm_735f31342d4f63742d313939385f3030346235366234");
extern const unsigned char ref_a_this_tool_is_the_p_004b56c0[] __asm__("ccm_735f546869735f746f6f6c5f69735f7468655f70726f70657274795f6f665f536f665f3030346235366330");
extern const unsigned char ref_a_not_be_viewed_use_004b570c[] __asm__("ccm_735f6e6f745f62655f7669657765642c5f757365645f6f725f726570726f647563655f3030346235373063");
extern const unsigned char ref_a_all_rights_reser_004b5758[] __asm__("ccm_735f416c6c5f7269676874735f72657365727665642e5f436f707972696768745f6e5f3030346235373538");
extern const unsigned char ref_a_waiver_of_rights_004b57a4[] __asm__("ccm_735f7761697665725f6f665f7269676874735f756e6465725f636f6e74726163745f6f5f3030346235376134");
extern const unsigned char ref_data_004b57e4_004b57e4[] __asm__("ccm_4441545f3030346235376534");
extern const unsigned char ref_a_copyright19821_004b57e8[] __asm__("ccm_735f436f707972696768745f313938322d313939385f536f6674776172655f4465765f3030346235376538");
extern const unsigned char ref_data_004b5820_004b5820[] __asm__("ccm_4441545f3030346235383230");
extern const unsigned char ref_data_004b58f4_004b58f4[] __asm__("ccm_4441545f3030346235386634");
extern const unsigned char ref_data_004b58f8_004b58f8[] __asm__("ccm_4441545f3030346235386638");
extern const unsigned char ref_data_004a2b60_004a2b60[] __asm__("ccm_4441545f3030346132623630");
extern const unsigned char ref_quit_pager_success_00495040[] __asm__("ccm_46554e5f3030343935303430");
extern const unsigned char ref_quit_pager_failure_00495055[] __asm__("ccm_46554e5f3030343935303535");
extern const unsigned char ref_data_004b603c_004b603c[] __asm__("ccm_4441545f3030346236303363");
extern const unsigned char ref_data_004b6040_004b6040[] __asm__("ccm_4441545f3030346236303430");
extern const unsigned char ref_a_true_004b6044[] __asm__("ccm_4441545f3030346236303434");
extern const unsigned char ref_a_y_004b604c[] __asm__("ccm_4441545f3030346236303463");
extern const unsigned char ref_a_off_004b6050[] __asm__("ccm_4441545f3030346236303530");
extern const unsigned char ref_a_no_0_004b6054[] __asm__("ccm_4441545f3030346236303534");
extern const unsigned char ref_a_false_004b6058[] __asm__("ccm_735f66616c73655f3030346236303538");
extern const unsigned char ref_a_n_004b6060[] __asm__("ccm_4441545f3030346236303630");
extern const unsigned char ref_data_004beef0_004beef0[] __asm__("ccm_4441545f3030346265656630");
extern const unsigned char ref_data_004b631a_004b631a[] __asm__("ccm_4441545f3030346236333161");
extern const unsigned char ref_data_004977d0_004977d0[] __asm__("ccm_5f5f65786974");
extern const unsigned char ref_a_null_004a0610[] __asm__("ccm_4441545f3030346130363130");
extern const unsigned char ref_a_null_0_004a0600[] __asm__("ccm_4441545f3030346130363030");
extern const unsigned char ref_a_r6002_floating_p_004a08c8[] __asm__("ccm_735f52363030325f2d5f666c6f6174696e675f706f696e745f6e6f745f6c6f6164655f3030346130386338");
extern const unsigned char ref_a_r6008_not_enough_004a089c[] __asm__("ccm_735f52363030385f2d5f6e6f745f656e6f7567685f73706163655f666f725f6172675f3030346130383963");
extern const unsigned char ref_a_r6009_not_enough_004a0870[] __asm__("ccm_735f52363030395f2d5f6e6f745f656e6f7567685f73706163655f666f725f656e765f3030346130383730");
extern const unsigned char ref_a_abnormal_progra_004a084c[] __asm__("ccm_735f61626e6f726d616c5f70726f6772616d5f7465726d696e6174696f6e5f3030346130383463");
extern const unsigned char ref_a_r6016_not_enough_004a0820[] __asm__("ccm_735f52363031365f2d5f6e6f745f656e6f7567685f73706163655f666f725f7468725f3030346130383230");
extern const unsigned char ref_a_r6017_unexpecte_004a07f0[] __asm__("ccm_735f52363031375f2d5f756e65787065637465645f6d756c74697468726561645f6c5f3030346130376630");
extern const unsigned char ref_a_r6018_unexpecte_004a07cc[] __asm__("ccm_735f52363031385f2d5f756e65787065637465645f686561705f6572726f725f3030346130376363");
extern const unsigned char ref_a_r6019_unable_to_o_004a07a0[] __asm__("ccm_735f52363031395f2d5f756e61626c655f746f5f6f70656e5f636f6e736f6c655f645f3030346130376130");
extern const unsigned char ref_a_r6024_not_enough_004a0768[] __asm__("ccm_735f52363032345f2d5f6e6f745f656e6f7567685f73706163655f666f725f5f6f6e5f3030346130373638");
extern const unsigned char ref_a_r6025_pure_virtu_004a0740[] __asm__("ccm_735f52363032355f2d5f707572655f7669727475616c5f66756e6374696f6e5f63615f3030346130373430");
extern const unsigned char ref_a_r6026_not_enough_004a0708[] __asm__("ccm_735f52363032365f2d5f6e6f745f656e6f7567685f73706163655f666f725f7374645f3030346130373038");
extern const unsigned char ref_a_r6027_not_enough_004a06d0[] __asm__("ccm_735f52363032375f2d5f6e6f745f656e6f7567685f73706163655f666f725f6c6f775f3030346130366430");
extern const unsigned char ref_a_domain_error_0_004a06c0[] __asm__("ccm_735f444f4d41494e5f6572726f725f3030346130366330");
extern const unsigned char ref_a_sing_error_004a06b0[] __asm__("ccm_735f53494e475f6572726f725f3030346130366230");
extern const unsigned char ref_a_tloss_error_004a06a0[] __asm__("ccm_735f544c4f53535f6572726f725f3030346130366130");
extern const unsigned char ref_data_004a069c_004a069c[] __asm__("ccm_4441545f3030346130363963");
extern const unsigned char ref_a_runtime_error_004a068c[] __asm__("ccm_735f72756e74696d655f6572726f725f3030346130363863");
extern const unsigned char ref_crt_fptrap_0049e2d0[] __asm__("ccm_46554e5f3030343965326430");
extern const unsigned char ref_data_004b6ef8_004b6ef8[] __asm__("ccm_4441545f3030346236656638");
extern const unsigned char ref_data_004b6f38_004b6f38[] __asm__("ccm_4441545f3030346236663338");

static uint32_t state_004a1000 CCM1Q_DATA_START(004a1000) = 0;
static uint32_t state_004a1004 CCM1Q_DATA_AT(004a1004) = 0;
static uint32_t first CCM1Q_DATA_AT(004a1008) = 0;
static const void * link_addresses_004a100c[2] CCM1Q_DATA_AT(004a100c) = { ref_data_00497110_00497110, ref_crt_init_clock_00497ef0 };
static uint32_t end CCM1Q_DATA_AT(004a1014) = 0;
static uint32_t state_004a1018 CCM1Q_DATA_AT(004a1018) = 0;
static const void * link_addresses_004a101c[2] CCM1Q_DATA_AT(004a101c) = { ref_data_004971e0_004971e0, ref_data_0049c210_0049c210 };
static uint32_t state_004a1024 CCM1Q_DATA_AT(004a1024) = 0;
static uint32_t state_004a1028 CCM1Q_DATA_AT(004a1028) = 0;
static uint32_t state_004a102c CCM1Q_DATA_AT(004a102c) = 0;
static char text_s_is_not_accessible[24] CCM1Q_DATA_AT(004a1030) = "'%s' is not accessible";
static char text_s_s_is_not_accessible[32] CCM1Q_DATA_AT(004a1048) = "'%s::%s' is not accessible";
static char text_illegal_access_declaration[32] CCM1Q_DATA_AT(004a1068) = "illegal access declaration";
static char text_base_class_s_is_not_accessibl[36] CCM1Q_DATA_AT(004a1088) = "base class '%s' is not accessible";
static char text_s_not_a_member_of_base_class[40] CCM1Q_DATA_AT(004a10ac) = "'%s' not a member of base class '%s'";
static char text_s_overloaded_with_varying_acc[36] CCM1Q_DATA_AT(004a10d4) = "'%s' overloaded with varying access";
static char text_dfrnd[8] CCM1Q_DATA_AT(004a10f8) = "dfrnd";
static char state_004a1100[4] CCM1Q_DATA_AT(004a1100) = {0};
static char str_scope_prefix[4] CCM1Q_DATA_AT(004a1104) = "::";
static uint32_t sequence CCM1Q_DATA_AT(004a1108) = 0;
static char text_starting_opt_freq[44] CCM1Q_DATA_AT(004a110c) = "==========   starting opt_freq  ==========\n";
static char text_opt_freq_no_obj_ndx[24] CCM1Q_DATA_AT(004a1138) = "opt_freq, no obj ndx";
static char text_opt_freq_bad_locvar[24] CCM1Q_DATA_AT(004a1150) = "opt_freq - bad locvar";
static char text_bad_objn_address[20] CCM1Q_DATA_AT(004a1168) = "bad objn_address";
static char text_ending_opt_freq[44] CCM1Q_DATA_AT(004a117c) = "==========   ending opt_freq  ==========\n";
static char text_lifetime_list_con[60] CCM1Q_DATA_AT(004a11a8) = "\n\n============   Lifetime list - consider ===============\n";
static char text_lifetime_list_all[60] CCM1Q_DATA_AT(004a11e4) = "\n\n============   Lifetime list - allocated ===============\n";
static char text_lifetime_list_end[36] CCM1Q_DATA_AT(004a1220) = "====== Lifetime list - end =======\n";
static char text_child[12] CCM1Q_DATA_AT(004a1244) = ": child = ";
static char text_obj_ndx_ld[16] CCM1Q_DATA_AT(004a1250) = ", obj_ndx = %ld";
static char text_life_ndx_ld[20] CCM1Q_DATA_AT(004a1260) = ", life_ndx = %ld";
static char text_reg_poss_0x_lx[20] CCM1Q_DATA_AT(004a1274) = ", reg_poss = 0x%lx";
static char text_lr_simple[12] CCM1Q_DATA_AT(004a1288) = "LR_SIMPLE";
static char text_lr_complex[12] CCM1Q_DATA_AT(004a1294) = "LR_COMPLEX";
static char text_lr_adrauto[12] CCM1Q_DATA_AT(004a12a0) = "LR_ADRAUTO";
static char text_lr_call[8] CCM1Q_DATA_AT(004a12ac) = "LR_CALL";
static char text_lr_param1[12] CCM1Q_DATA_AT(004a12b4) = "LR_PARAM1";
static char text_lr_param2[12] CCM1Q_DATA_AT(004a12c0) = "LR_PARAM2";
static char text_lr_param4[12] CCM1Q_DATA_AT(004a12cc) = "LR_PARAM4";
static char text_lr_paramf4[12] CCM1Q_DATA_AT(004a12d8) = "LR_PARAMF4";
static char text_lr_paramf8[12] CCM1Q_DATA_AT(004a12e4) = "LR_PARAMF8";
static char text_lr_paramp2[12] CCM1Q_DATA_AT(004a12f0) = "LR_PARAMP2";
static char text_lr_paramp4[12] CCM1Q_DATA_AT(004a12fc) = "LR_PARAMP4";
static char text_lr_auto1[12] CCM1Q_DATA_AT(004a1308) = "LR_AUTO1";
static char text_lr_auto2[12] CCM1Q_DATA_AT(004a1314) = "LR_AUTO2";
static char text_lr_auto4[12] CCM1Q_DATA_AT(004a1320) = "LR_AUTO4";
static char text_lr_autof4[12] CCM1Q_DATA_AT(004a132c) = "LR_AUTOF4";
static char text_lr_autof8[12] CCM1Q_DATA_AT(004a1338) = "LR_AUTOF8";
static char text_lr_autop2[12] CCM1Q_DATA_AT(004a1344) = "LR_AUTOP2";
static char text_lr_autop4[12] CCM1Q_DATA_AT(004a1350) = "LR_AUTOP4";
static char text_data_0x_02_2x[12] CCM1Q_DATA_AT(004a135c) = "0x%02.2x";
static char text_uses_ld_ld_savings_ld_l[96] CCM1Q_DATA_AT(004a1368) = "\n\tuses = %ld,%ld, savings = %ld,%ld, rank=%ld, score = %ld, type = %s, length = %ld, flags = ";
static uint8_t storage_004a13c8[4] CCM1Q_DATA_AT(004a13c8) = {0};
static char a0[4] CCM1Q_DATA_AT(004a13cc) = "0";
static char text_lf_alloc[12] CCM1Q_DATA_AT(004a13d0) = "LF_ALLOC";
static char text_lf_moved[12] CCM1Q_DATA_AT(004a13dc) = "LF_MOVED";
static char text_lf_ordered[12] CCM1Q_DATA_AT(004a13e8) = "LF_ORDERED";
static char text_lf_incombo[12] CCM1Q_DATA_AT(004a13f4) = "LF_INCOMBO";
static char text_lf_combo[12] CCM1Q_DATA_AT(004a1400) = "LF_COMBO";
static char text_lf_incommon[12] CCM1Q_DATA_AT(004a140c) = "LF_INCOMMON";
static char text_lf_common[12] CCM1Q_DATA_AT(004a1418) = "LF_COMMON";
static char string_004a1424[4] CCM1Q_DATA_AT(004a1424) = "\n";
static char text_class_sc_reg_reg_s[28] CCM1Q_DATA_AT(004a1428) = "\tclass = SC_REG, reg = %s";
static char text_class_sc_auto_offset_ld[32] CCM1Q_DATA_AT(004a1444) = "\tclass = SC_AUTO, offset = %ld";
static char text_ss[8] CCM1Q_DATA_AT(004a1464) = "%s%s";
static char string_004a146c[4] CCM1Q_DATA_AT(004a146c) = "|";
static char text_allocating[16] CCM1Q_DATA_AT(004a1470) = "Allocating: ";
static char text_reg_s[12] CCM1Q_DATA_AT(004a1480) = ", reg=%s\n";
static char text_offset_ld[16] CCM1Q_DATA_AT(004a148c) = ", offset=%ld\n";
static char text_alloc_reg_scope_not_auto[28] CCM1Q_DATA_AT(004a149c) = "alloc_reg_scope - not auto";
static char text_allocfreq_null_sn[20] CCM1Q_DATA_AT(004a14b8) = "allocfreq - null sn";
static char text_allocfreq_savings_0[24] CCM1Q_DATA_AT(004a14cc) = "allocfreq - savings < 0";
static char text_alloc_param[12] CCM1Q_DATA_AT(004a14e4) = "alloc_param";
static char text_alloc_locvar[16] CCM1Q_DATA_AT(004a14f0) = "alloc_locvar";
static char text_make_lifetimes[16] CCM1Q_DATA_AT(004a1500) = "make_lifetimes";
static char text_make_lifetimes_inv[24] CCM1Q_DATA_AT(004a1510) = "make_lifetimes - inv";
static char text_unknown_action_3[20] CCM1Q_DATA_AT(004a1528) = "unknown action - 3";
static char text_repl_freq_bad_auto_exp[28] CCM1Q_DATA_AT(004a153c) = "repl_freq - bad auto exp";
static char text_action_index_ld_lineno_ld_na[36] CCM1Q_DATA_AT(004a1558) = "action index=%ld, lineno=%ld, name=";
static char text_repl_auto_subvariant_not_alloc[44] CCM1Q_DATA_AT(004a157c) = "repl_auto - subvariant not allocated, %s%s";
static char text_action_index_ld_name[24] CCM1Q_DATA_AT(004a15a8) = "action index=%ld, name=";
static char text_repl_auto_variant_not_allocate[40] CCM1Q_DATA_AT(004a15c0) = "repl_auto - variant not allocated, %s%s";
static char text_repl_auto_bad_class[24] CCM1Q_DATA_AT(004a15e8) = "repl_auto - bad class";
static char text_repl_freq_bad_ent[20] CCM1Q_DATA_AT(004a1600) = "repl_freq - bad ent";
static char text_repl_auto_bad_optimization[32] CCM1Q_DATA_AT(004a1614) = "repl_auto - bad optimization";
static char text_repl_freq_bad_offset[24] CCM1Q_DATA_AT(004a1634) = "repl_freq - bad offset";
static char text_bad_objref_list[16] CCM1Q_DATA_AT(004a164c) = "bad objref list";
static char text_repl_local[12] CCM1Q_DATA_AT(004a165c) = "repl_local";
static char text_repl_param[12] CCM1Q_DATA_AT(004a1668) = "repl_param";
static char text_repl_param_2[16] CCM1Q_DATA_AT(004a1674) = "repl_param - 2";
static char text_gensym_0_label_index[24] CCM1Q_DATA_AT(004a1684) = "gensym - 0 label index";
static char text_gnext[12] CCM1Q_DATA_AT(004a169c) = "gnext";
static char text_missing_string[16] CCM1Q_DATA_AT(004a16a8) = "missing string";
static char string_004a16b8[4] CCM1Q_DATA_AT(004a16b8) = "-";
static char string_004a16bc[4] CCM1Q_DATA_AT(004a16bc) = "_";
static char text_genasm_bad_symbol[20] CCM1Q_DATA_AT(004a16c0) = "genasm - bad symbol";
static char text_genasm_bad_type[20] CCM1Q_DATA_AT(004a16d4) = "genasm - bad type";
static char string_004a16e8[4] CCM1Q_DATA_AT(004a16e8) = "=\n";
static char string_004a16ec[4] CCM1Q_DATA_AT(004a16ec) = "=\n";
static char text_get_ian_asn[12] CCM1Q_DATA_AT(004a16f0) = "get_ian_asn";
static char text_get_ian_asn_004a16fc[12] CCM1Q_DATA_AT(004a16fc) = "get_ian_asn";
static char text_set_ian_asn[12] CCM1Q_DATA_AT(004a1708) = "set_ian_asn";
static char text_avail_asn_no_ran[20] CCM1Q_DATA_AT(004a1714) = "avail_asn - no ran";
static char text_avail_asn[16] CCM1Q_DATA_AT(004a1728) = "avail_asn";
static uint8_t record_bytes_004a1738[40] CCM1Q_DATA_AT(004a1738) = {
    0x14, 0x27, 0x25, 0x73, 0x27, 0x20, 0x6d, 0x61, 0x79, 0x20, 0x62, 0x65,
    0x20, 0x75, 0x73, 0x65, 0x64, 0x20, 0x62, 0x65, 0x66, 0x6f, 0x72, 0x65,
    0x20, 0x69, 0x6e, 0x69, 0x74, 0x69, 0x61, 0x6c, 0x69, 0x7a, 0x65, 0x64,
    0x00, 0x00, 0x00, 0x00,
};
static char text_assigning_to_a_variable_declared[40] CCM1Q_DATA_AT(004a1760) = "assigning to a variable declared const";
static char text_cpysnen[8] CCM1Q_DATA_AT(004a1788) = "cpysnen";
static char text_bb_beg[8] CCM1Q_DATA_AT(004a1790) = "bb_beg";
static char text_inserting_expression_in_bb_iexp[52] CCM1Q_DATA_AT(004a1798) = "Inserting expression in bb_iexp_an before action ";
static char string_004a17cc[4] CCM1Q_DATA_AT(004a17cc) = "\n";
static char text_presented_to_bb_aen_blk[28] CCM1Q_DATA_AT(004a17d0) = "Presented to bb_aen_blk\n";
static char text_bb_aen_blk[12] CCM1Q_DATA_AT(004a17ec) = "bb_aen_blk";
static char text_bb_aen_blk2[12] CCM1Q_DATA_AT(004a17f8) = "bb_aen_blk2";
static char text_bb_aen_blk_bad_side[24] CCM1Q_DATA_AT(004a1804) = "bb_aen_blk - bad side";
static char text_bb_aen_blk_2[16] CCM1Q_DATA_AT(004a181c) = "bb_aen_blk-2";
static char text_bb_aen_blk_2_bad_side[24] CCM1Q_DATA_AT(004a182c) = "bb_aen_blk-2 - bad side";
static char text_adding_expression_in_bb_iexp_to_a[40] CCM1Q_DATA_AT(004a1844) = "Adding expression in bb_iexp to action ";
static char string_004a186c[4] CCM1Q_DATA_AT(004a186c) = "\n";
static char text_bb_acexp[12] CCM1Q_DATA_AT(004a1870) = "bb_acexp";
static char text_bb_aopen[12] CCM1Q_DATA_AT(004a187c) = "bb_aopen";
static char text_ins_action2_unknown_action[32] CCM1Q_DATA_AT(004a1888) = "ins_action2 - unknown action";
static char text_ins_action2_end_of_list[28] CCM1Q_DATA_AT(004a18a8) = "ins_action2 - end-of-list";
static char text_ins_action2_unknown_action_004a18c4[32] CCM1Q_DATA_AT(004a18c4) = "ins_action2 - unknown action";
static char text_bb_ebcc_unexpected_side[28] CCM1Q_DATA_AT(004a18e4) = "bb_ebcc: unexpected side";
static char text_bb_ebcc[8] CCM1Q_DATA_AT(004a1900) = "bb_ebcc";
static char text_bb_eret_unexpected_side[28] CCM1Q_DATA_AT(004a1908) = "bb_eret: unexpected side";
static char text_bb_esw_unexpected_side[24] CCM1Q_DATA_AT(004a1924) = "bb_esw: unexpected side";
static char text_bbc_hascode_unknown_action[32] CCM1Q_DATA_AT(004a193c) = "bbc_hascode - unknown action";
static char text_bb_aire[8] CCM1Q_DATA_AT(004a195c) = "bb_aire";
static char text_unknown_action_2[20] CCM1Q_DATA_AT(004a1964) = "unknown action - 2";
static char text_restore_action_context[24] CCM1Q_DATA_AT(004a1978) = "restore_action_context";
static char text_initgen[8] CCM1Q_DATA_AT(004a1990) = "initgen";
static char text_invalid_static_initializer[28] CCM1Q_DATA_AT(004a1998) = "invalid static initializer";
static char text_bb_chgreg_type[20] CCM1Q_DATA_AT(004a19b4) = "bb_chgreg - type";
static char text_bb_chgreg[12] CCM1Q_DATA_AT(004a19c8) = "bb_chgreg";
static char text_bbl_split_bn[16] CCM1Q_DATA_AT(004a19d4) = "bbl_split: bn=";
static char text_an[8] CCM1Q_DATA_AT(004a19e4) = ", an=";
static char string_004a19ec[4] CCM1Q_DATA_AT(004a19ec) = "\n";
static char text_bbl_ebcc_bn[16] CCM1Q_DATA_AT(004a19f0) = "bbl_ebcc: bn=";
static char text_en[8] CCM1Q_DATA_AT(004a1a00) = ", en=";
static char string_004a1a08[4] CCM1Q_DATA_AT(004a1a08) = "\n";
static char text_bbl_ebcc[12] CCM1Q_DATA_AT(004a1a0c) = "bbl_ebcc";
static char text_bbl_beg_bn[16] CCM1Q_DATA_AT(004a1a18) = "bbl_beg: bn=";
static char string_004a1a28[4] CCM1Q_DATA_AT(004a1a28) = "\n";
static char text_bbl_aexp_bn[16] CCM1Q_DATA_AT(004a1a2c) = "bbl_aexp: bn=";
static char text_en_004a1a3c[8] CCM1Q_DATA_AT(004a1a3c) = ", en=";
static char string_004a1a44[4] CCM1Q_DATA_AT(004a1a44) = "\n";
static char text_bbl_aexp[16] CCM1Q_DATA_AT(004a1a48) = "bbl_aexp";
static uint8_t truncation_warning CCM1Q_DATA_AT(004a1a58) = 5;
static uint8_t record_bytes_004a1a59[47] CCM1Q_DATA_AT(004a1a59) = {
    0x25, 0x73, 0x74, 0x72, 0x75, 0x6e, 0x63, 0x61, 0x74, 0x69, 0x6f, 0x6e,
    0x20, 0x70, 0x6f, 0x73, 0x73, 0x69, 0x62, 0x6c, 0x65, 0x00, 0x00, 0x03,
    0x25, 0x73, 0x63, 0x61, 0x73, 0x74, 0x69, 0x6e, 0x67, 0x20, 0x74, 0x6f,
    0x20, 0x25, 0x73, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static uint8_t implicit_cast_warning CCM1Q_DATA_AT(004a1a88) = 4;
static uint8_t record_bytes_004a1a89[23] CCM1Q_DATA_AT(004a1a89) = {
    0x25, 0x73, 0x63, 0x61, 0x73, 0x74, 0x69, 0x6e, 0x67, 0x20, 0x74, 0x6f,
    0x20, 0x25, 0x73, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static char text_stoo_many_arguments[24] CCM1Q_DATA_AT(004a1aa0) = "%stoo many arguments";
static char text_has_effects_d[16] CCM1Q_DATA_AT(004a1ab8) = "has_effects %d";
static char text_i_only_effects_d[20] CCM1Q_DATA_AT(004a1ac8) = "i_only_effects %d";
static uint8_t str_no_function_name[4] CCM1Q_DATA_AT(004a1adc) = {0};
static char str_function_name_context[12] CCM1Q_DATA_AT(004a1ae0) = "'%.32s': ";
static char text_argument_d[16] CCM1Q_DATA_AT(004a1aec) = "argument %d: ";
static char text_sno_conversion_to_enumeration_t[36] CCM1Q_DATA_AT(004a1afc) = "%sno conversion to enumeration type";
static char text_sdifferent_pointer_types[28] CCM1Q_DATA_AT(004a1b20) = "%sdifferent pointer types";
static char text_sincompatible_type[20] CCM1Q_DATA_AT(004a1b3c) = "%sincompatible type";
static char text_scasting_to_s[16] CCM1Q_DATA_AT(004a1b50) = "%scasting to %s";
static char text_sno_conversion_to_s_defined[32] CCM1Q_DATA_AT(004a1b60) = "%sno conversion to '%s' defined";
static char text_sinvalid_s[16] CCM1Q_DATA_AT(004a1b80) = "%sinvalid %s";
static char text_sincompatible_type_004a1b90[20] CCM1Q_DATA_AT(004a1b90) = "%sincompatible type";
static char text_data_const[8] CCM1Q_DATA_AT(004a1ba4) = "const ";
static char text_data_volatile[12] CCM1Q_DATA_AT(004a1bac) = "volatile ";
static char text_pointer[8] CCM1Q_DATA_AT(004a1bb8) = "pointer";
static char string_004a1bc0[4] CCM1Q_DATA_AT(004a1bc0) = "\077";
static char text_data_const_004a1bc4[8] CCM1Q_DATA_AT(004a1bc4) = "const ";
static char text_data_volatile_004a1bcc[12] CCM1Q_DATA_AT(004a1bcc) = "volatile ";
static char text_data_unsigned[12] CCM1Q_DATA_AT(004a1bd8) = "unsigned ";
static char text_argument_cannot_be_void[28] CCM1Q_DATA_AT(004a1be4) = "argument cannot be void";
static uint8_t str_without_prototype CCM1Q_DATA_AT(004a1c00) = 6;
static uint8_t record_bytes_004a1c01[31] CCM1Q_DATA_AT(004a1c01) = {
    0x27, 0x25, 0x73, 0x27, 0x3a, 0x20, 0x25, 0x73, 0x20, 0x77, 0x69, 0x74,
    0x68, 0x6f, 0x75, 0x74, 0x20, 0x70, 0x72, 0x6f, 0x74, 0x6f, 0x74, 0x79,
    0x70, 0x65, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static char text_invalid_type_for_s[24] CCM1Q_DATA_AT(004a1c20) = "invalid type for '%s'";
static char text_cannot_divide_by_zero[24] CCM1Q_DATA_AT(004a1c38) = "cannot divide by zero";
static char text_invalid_types_for_compare[32] CCM1Q_DATA_AT(004a1c50) = "invalid types for compare";
static char text_comparing_pointer_to_integer[32] CCM1Q_DATA_AT(004a1c70) = "comparing pointer to integer";
static char text_stoo_few_arguments[24] CCM1Q_DATA_AT(004a1c90) = "%stoo few arguments";
static int32_t integer_kind_list CCM1Q_DATA_AT(004a1ca8) = 2;
static uint8_t record_bytes_004a1cac[16] CCM1Q_DATA_AT(004a1cac) = {
    0x03, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static uint32_t multiply_method_a CCM1Q_DATA_AT(004a1cbc) = 0;
static uint32_t multiply_method_b CCM1Q_DATA_AT(004a1cc0) = 0;
static uint8_t str_op_or[20] CCM1Q_DATA_AT(004a1cc4) = {
    0x7c, 0x00, 0x00, 0x00, 0x5e, 0x00, 0x00, 0x00, 0x26, 0x00, 0x00, 0x00,
    0x3c, 0x3c, 0x00, 0x00, 0x3e, 0x3e, 0x00, 0x00,
};
static char text_shift_amount_should_be_between_0[40] CCM1Q_DATA_AT(004a1cd8) = "shift amount should be between 0 and %d";
static char str_op_add[4] CCM1Q_DATA_AT(004a1d00) = "+";
static char str_op_mul[4] CCM1Q_DATA_AT(004a1d04) = "*";
static char text_data_unsigned_004a1d08[12] CCM1Q_DATA_AT(004a1d08) = "unsigned";
static char text_comparing_different_pointer_type[36] CCM1Q_DATA_AT(004a1d14) = "comparing different pointer types";
static char text_bother[8] CCM1Q_DATA_AT(004a1d38) = "bother";
static char str_op_div[4] CCM1Q_DATA_AT(004a1d40) = "/";
static char str_op_mod[4] CCM1Q_DATA_AT(004a1d44) = "%";
static char text_cannot_subtract_pointers_to_diff[44] CCM1Q_DATA_AT(004a1d48) = "cannot subtract pointers to different types";
static char str_op_sub[4] CCM1Q_DATA_AT(004a1d74) = "-";
static char text_incompatible_type_right_side_i[40] CCM1Q_DATA_AT(004a1d78) = "incompatible type - right side is void";
static char text_invalid_left_side_for_assignment[36] CCM1Q_DATA_AT(004a1da0) = "invalid left side for assignment";
static char text_no_conversion_to_enumeration_typ[36] CCM1Q_DATA_AT(004a1dc4) = "no conversion to enumeration type";
static char str_op_assign_add[4] CCM1Q_DATA_AT(004a1de8) = "+";
static char str_op_assign_sub[4] CCM1Q_DATA_AT(004a1dec) = "-";
static char str_op_assign_mod[4] CCM1Q_DATA_AT(004a1df0) = "%";
static char str_op_assign_mul[4] CCM1Q_DATA_AT(004a1df4) = "*";
static char str_op_assign_div[4] CCM1Q_DATA_AT(004a1df8) = "/";
static char str_op_assign_lshift[4] CCM1Q_DATA_AT(004a1dfc) = "<<";
static char str_op_assign_rshift[4] CCM1Q_DATA_AT(004a1e00) = ">>";
static char str_op_assign_or[4] CCM1Q_DATA_AT(004a1e04) = "|";
static char str_op_assign_xor[4] CCM1Q_DATA_AT(004a1e08) = "^";
static char str_op_assign_and[4] CCM1Q_DATA_AT(004a1e0c) = "&";
static char text_bassign[8] CCM1Q_DATA_AT(004a1e10) = "bassign";
static uint8_t str_empty_name_004a1e18[4] CCM1Q_DATA_AT(004a1e18) = {0};
static char text_bcall_no_barg[16] CCM1Q_DATA_AT(004a1e1c) = "bcall - no barg";
static char str_call[8] CCM1Q_DATA_AT(004a1e2c) = "call";
static uint8_t str_empty_name_004a1e34[4] CCM1Q_DATA_AT(004a1e34) = {0};
static char text_different_structure_types_at[36] CCM1Q_DATA_AT(004a1e38) = "different structure types at ':'";
static char text_pointers_have_different_types_at[40] CCM1Q_DATA_AT(004a1e5c) = "pointers have different types at ':'";
static char text_member_pointers_have_different_t[44] CCM1Q_DATA_AT(004a1e84) = "member pointers have different types at ':'";
static char text_invalid_type_combination_at[32] CCM1Q_DATA_AT(004a1eb0) = "invalid type combination at ':'";
static int32_t value_004a1ed0 CCM1Q_DATA_AT(004a1ed0) = 1;
static uint8_t record_bytes_004a1ed4[124] CCM1Q_DATA_AT(004a1ed4) = {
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
static char text_bv_group[12] CCM1Q_DATA_AT(004a1f50) = "bv_group";
static char text_bv_test[8] CCM1Q_DATA_AT(004a1f5c) = "bv_test";
static char text_bv_test_set[12] CCM1Q_DATA_AT(004a1f64) = "bv_test_set";
static char text_bv_set[8] CCM1Q_DATA_AT(004a1f70) = "bv_set";
static char text_bv_and_svect[16] CCM1Q_DATA_AT(004a1f78) = "bv_and - svect";
static char text_bv_and_count[16] CCM1Q_DATA_AT(004a1f88) = "bv_and - count";
static char text_bv_and_dvect[16] CCM1Q_DATA_AT(004a1f98) = "bv_and - dvect";
static char text_bv_and_svect_004a1fa8[16] CCM1Q_DATA_AT(004a1fa8) = "bv_and - svect";
static char text_bv_and_count_004a1fb8[16] CCM1Q_DATA_AT(004a1fb8) = "bv_and - count";
static char text_bv_and_dvect_004a1fc8[16] CCM1Q_DATA_AT(004a1fc8) = "bv_and - dvect";
static char text_bv_sub_svect[16] CCM1Q_DATA_AT(004a1fd8) = "bv_sub - svect";
static char text_bv_sub_count[16] CCM1Q_DATA_AT(004a1fe8) = "bv_sub - count";
static char text_bv_sub_dvect[16] CCM1Q_DATA_AT(004a1ff8) = "bv_sub - dvect";
static char text_bv_sub_svect_004a2008[16] CCM1Q_DATA_AT(004a2008) = "bv_sub - svect";
static char text_bv_sub_count_004a2018[16] CCM1Q_DATA_AT(004a2018) = "bv_sub - count";
static char text_bv_is_sub_null_dvect[24] CCM1Q_DATA_AT(004a2028) = "bv_is_sub_null - dvect";
static char text_bv_or_svect[16] CCM1Q_DATA_AT(004a2040) = "bv_or - svect";
static char text_bv_or_count[16] CCM1Q_DATA_AT(004a2050) = "bv_or - count";
static char text_bv_or_dvect[16] CCM1Q_DATA_AT(004a2060) = "bv_or - dvect";
static char text_bv_is_and_null_svect[24] CCM1Q_DATA_AT(004a2070) = "bv_is_and_null - svect";
static char text_bv_is_and_null_count[24] CCM1Q_DATA_AT(004a2088) = "bv_is_and_null - count";
static char text_bv_is_and_null_dvect[24] CCM1Q_DATA_AT(004a20a0) = "bv_is_and_null - dvect";
static char text_bv_cpy_svect[16] CCM1Q_DATA_AT(004a20b8) = "bv_cpy - svect";
static char text_bv_cpy_count[16] CCM1Q_DATA_AT(004a20c8) = "bv_cpy - count";
static char text_bv_cpy_dvect[16] CCM1Q_DATA_AT(004a20d8) = "bv_cpy - dvect";
static char text_bv_cmp_svect[16] CCM1Q_DATA_AT(004a20e8) = "bv_cmp - svect";
static char text_bv_cmp_count[16] CCM1Q_DATA_AT(004a20f8) = "bv_cmp - count";
static char text_bv_cmp_dvect[16] CCM1Q_DATA_AT(004a2108) = "bv_cmp - dvect";
static char unreachable_statement_warning[24] CCM1Q_DATA_AT(004a2118) = "\007statement not reached";
static uint8_t implicit_int_return_warning CCM1Q_DATA_AT(004a2130) = 0x0f;
static uint8_t record_bytes_004a2131[31] CCM1Q_DATA_AT(004a2131) = {
    0x27, 0x25, 0x73, 0x27, 0x3a, 0x20, 0x72, 0x65, 0x74, 0x75, 0x72, 0x6e,
    0x69, 0x6e, 0x67, 0x20, 0x75, 0x6e, 0x64, 0x65, 0x66, 0x69, 0x6e, 0x65,
    0x64, 0x20, 0x69, 0x6e, 0x74, 0x00, 0x00,
};
static char text_jump_past_initializer[24] CCM1Q_DATA_AT(004a2150) = "jump past initializer";
static char unreachable_case_warning[40] CCM1Q_DATA_AT(004a2168) = "\010unreachable case value: %ld (0x%lX)";
static uint8_t no_effect_warning CCM1Q_DATA_AT(004a2190) = 0x0e;
static uint8_t record_bytes_004a2191[15] CCM1Q_DATA_AT(004a2191) = {
    0x6e, 0x6f, 0x20, 0x65, 0x66, 0x66, 0x65, 0x63, 0x74, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
};
static char text_statement_expected_use_for_n[48] CCM1Q_DATA_AT(004a21a0) = "statement expected.  (use ; for null statement)";
static char text_statement_label_s_already_use[48] CCM1Q_DATA_AT(004a21d0) = "statement label '%s' already used in function";
static char text_missing_while_for_do_stateme[40] CCM1Q_DATA_AT(004a2200) = "missing 'while' for 'do' statement";
static char text_goto_needs_label_identifier[32] CCM1Q_DATA_AT(004a2228) = "goto needs label identifier";
static char text_switch_expression_must_have_inte[48] CCM1Q_DATA_AT(004a2248) = "switch expression must have integral type";
static char text_case_or_default_found_outside_al[48] CCM1Q_DATA_AT(004a2278) = "case or default found outside all switches";
static char text_more_than_dcases[32] CCM1Q_DATA_AT(004a22a8) = "more than %d cases in a switch";
static char text_case_value_must_be_a_constant_in[56] CCM1Q_DATA_AT(004a22c8) = "case value must be a constant integral expression";
static char text_case_value_or_default_already_us[48] CCM1Q_DATA_AT(004a2300) = "case value or default already used in switch";
static char text_break_found_outside_all_switches[48] CCM1Q_DATA_AT(004a2330) = "break found outside all switches and loops";
static char text_continue_found_outside_all_loops[40] CCM1Q_DATA_AT(004a2360) = "continue found outside all loops";
static char text_no_closing_brace_before_end_of_s[40] CCM1Q_DATA_AT(004a2388) = "no closing brace before end of source";
static char text_void_function_cannot_return_a_va[40] CCM1Q_DATA_AT(004a23b0) = "void function cannot return a value";
static char text_statement_after_s_cannot_be_d[44] CCM1Q_DATA_AT(004a23d8) = "statement after '%s' cannot be declaration";
static char text_blknest[8] CCM1Q_DATA_AT(004a2404) = "blknest";
static char keyword_if_text[4] CCM1Q_DATA_AT(004a240c) = "if";
static char keyword_else_text[8] CCM1Q_DATA_AT(004a2410) = "else";
static char text_data_while[8] CCM1Q_DATA_AT(004a2418) = "while";
static char keyword_do_text[4] CCM1Q_DATA_AT(004a2420) = "do";
static char keyword_for_text[4] CCM1Q_DATA_AT(004a2424) = "for";
static char text_blknest_2[12] CCM1Q_DATA_AT(004a2428) = "blknest 2";
static char text_data_switch[8] CCM1Q_DATA_AT(004a2434) = "switch";
static char text_missing_return_expression[28] CCM1Q_DATA_AT(004a243c) = "missing return expression";
static char text_return_without_expression[28] CCM1Q_DATA_AT(004a2458) = "return without expression";
static char text_constructor_cannot_return_a_valu[36] CCM1Q_DATA_AT(004a2474) = "constructor cannot return a value";
static char text_trying_to_return_const_as_a_non[48] CCM1Q_DATA_AT(004a2498) = "trying to return const as a non-const reference";
static char text_call_to_function_s_is_ambiguo[40] CCM1Q_DATA_AT(004a24c8) = "call to function '%s' is ambiguous";
static char text_non_const_function_s_called_f[48] CCM1Q_DATA_AT(004a24f0) = "non-const function '%s' called for const object";
static char text_non_volatile_function_s_calle[56] CCM1Q_DATA_AT(004a2520) = "non-volatile function '%s' called for volatile object";
static char text_pure_virtual_function_s_calle[52] CCM1Q_DATA_AT(004a2558) = "pure virtual function '%s' called in constructor";
static char text_insea[8] CCM1Q_DATA_AT(004a258c) = "insea";
static char text_this[8] CCM1Q_DATA_AT(004a2594) = "this";
static char text_number_of_arguments_to_function_e[44] CCM1Q_DATA_AT(004a259c) = "number of arguments to function exceeds %d";
static char text_number_of_candidate_functions_ex[44] CCM1Q_DATA_AT(004a25c8) = "number of candidate functions exceeds %d";
static char text_cxxcall_local[16] CCM1Q_DATA_AT(004a25f4) = "cxxcall - local";
static char text_this_0[8] CCM1Q_DATA_AT(004a2604) = "this";
static char text_no_object_for_member_function[36] CCM1Q_DATA_AT(004a260c) = "no object for member function '%s'";
static char text_vfcall[8] CCM1Q_DATA_AT(004a2630) = "vfcall";
static char text_cxxcall_scope[16] CCM1Q_DATA_AT(004a2638) = "cxxcall - scope";
static char text_no_match_for_function_s[32] CCM1Q_DATA_AT(004a2648) = "no match for function '%s'";
static char text_file_name_conflict_s[24] CCM1Q_DATA_AT(004a2668) = "file name conflict '%s'";
static char text_l_or_pragma_invalid_region[32] CCM1Q_DATA_AT(004a2680) = "-L or #pragma: invalid region";
static int32_t state_004a26a0 CCM1Q_DATA_AT(004a26a0) = 0;
static uint8_t state_004a26a4 CCM1Q_DATA_AT(004a26a4) = 0;
static uint8_t alignment_004a26a5[3] CCM1Q_DATA_AT(004a26a5) = {0};
static uint32_t options_stream CCM1Q_DATA_AT(004a26a8) = 0;
static uint8_t keep_output_flag CCM1Q_DATA_AT(004a26ac) = 0;
static uint8_t alignment_004a26ad[3] CCM1Q_DATA_AT(004a26ad) = {0};
static uint8_t listing_open CCM1Q_DATA_AT(004a26b0) = 0;
static uint8_t alignment_004a26b1[3] CCM1Q_DATA_AT(004a26b1) = {0};
static uint8_t output_file_given CCM1Q_DATA_AT(004a26b4) = 0;
static uint8_t alignment_004a26b5[3] CCM1Q_DATA_AT(004a26b5) = {0};
static uint32_t ccm1q_active_stream CCM1Q_DATA_AT(004a26b8) = 0;
static uint32_t final_output CCM1Q_DATA_AT(004a26bc) = 0;
static uint32_t asm_output CCM1Q_DATA_AT(004a26c0) = 0;
static uint8_t ccm1q_output_pending CCM1Q_DATA_AT(004a26c4) = 0;
static uint8_t alignment_004a26c5[3] CCM1Q_DATA_AT(004a26c5) = {0};
static uint32_t output_file_name CCM1Q_DATA_AT(004a26c8) = 0;
static uint32_t listing_file_name CCM1Q_DATA_AT(004a26cc) = 0;
static uint32_t state_004a26d0 CCM1Q_DATA_AT(004a26d0) = 0;
static uint32_t reserved_register_mask CCM1Q_DATA_AT(004a26d4) = 0;
static int32_t reserved_register_specs CCM1Q_DATA_AT(004a26d8) = -1;
static uint32_t reserved_register_names CCM1Q_DATA_AT(004a26dc) = 0;
static uint32_t state_004a26e0 CCM1Q_DATA_AT(004a26e0) = 0;
static uint8_t storage_004a26e4[124] CCM1Q_DATA_AT(004a26e4) = {0};
static uint32_t header_line_count CCM1Q_DATA_AT(004a2760) = 0;
static uint16_t symbol_length_limit CCM1Q_DATA_AT(004a2764) = 0x00fe;
static uint8_t alignment_004a2766[2] CCM1Q_DATA_AT(004a2766) = {0};
static uint8_t symbol_length_set CCM1Q_DATA_AT(004a2768) = 0;
static uint8_t alignment_004a2769[7] CCM1Q_DATA_AT(004a2769) = {0};

/* Standard regions accepted by the section option parser. */
static const char * region_names[8] CCM1Q_DATA_AT(004a2770) = {
    ref_text_code_004a27a4,
    ref_text_string_004a27ac,
    ref_text_data_0_004a27b4,
    ref_text_ram_004a27bc,
    ref_text_data_const_004a27c0,
    ref_text_init_1_004a27c8,
    ref_text_exit_0_004a27d0,
    ref_text_tags_004a27d8,
};
static uint8_t storage_004a2790[4] CCM1Q_DATA_AT(004a2790) = {0};
static uint8_t third_frame_used CCM1Q_DATA_AT(004a2794) = 0;
static uint8_t alignment_004a2795[3] CCM1Q_DATA_AT(004a2795) = {0};
static uint8_t second_frame_used CCM1Q_DATA_AT(004a2798) = 0;
static uint8_t alignment_004a2799[3] CCM1Q_DATA_AT(004a2799) = {0};
static uint32_t state_004a279c CCM1Q_DATA_AT(004a279c) = 0;
static uint32_t option_cursor CCM1Q_DATA_AT(004a27a0) = 0;
static char text_code[8] CCM1Q_DATA_AT(004a27a4) = "code";
static char text_string[8] CCM1Q_DATA_AT(004a27ac) = "string";
static char text_data_0[8] CCM1Q_DATA_AT(004a27b4) = "data";
static char text_ram[4] CCM1Q_DATA_AT(004a27bc) = "ram";
static char text_data_const_004a27c0[8] CCM1Q_DATA_AT(004a27c0) = "const";
static char text_init_1[8] CCM1Q_DATA_AT(004a27c8) = "init";
static char text_exit_0[8] CCM1Q_DATA_AT(004a27d0) = "exit";
static char text_tags[8] CCM1Q_DATA_AT(004a27d8) = "tags";
static char assembly_suffix_text[4] CCM1Q_DATA_AT(004a27e0) = ".s";
static char standard_stream_name[4] CCM1Q_DATA_AT(004a27e4) = "-";
static char text_s_16[4] CCM1Q_DATA_AT(004a27e8) = ".s";
static char string_004a27ec[4] CCM1Q_DATA_AT(004a27ec) = "-";
static char ccm1q_source_suffix[4] CCM1Q_DATA_AT(004a27f0) = "src";
static char text_src_0[4] CCM1Q_DATA_AT(004a27f4) = "src";
static char text_usage_s_optfile_source_c[32] CCM1Q_DATA_AT(004a27f8) = "usage: %s optfile source.c ...";
static char text_no_input_file_specified[24] CCM1Q_DATA_AT(004a2818) = "no input file specified";
static char text_cannot_use_o_with_multiple_sour[44] CCM1Q_DATA_AT(004a2830) = "cannot use -o with multiple source files";
static char text_more_than_d_r_register_specifi[36] CCM1Q_DATA_AT(004a285c) = "more than %d -r register specifiers";
static char text_invalid_register_s_in_r_sp[40] CCM1Q_DATA_AT(004a2880) = "invalid register '%.*s' in -r specifier";
static char text_register_s_already_busy[32] CCM1Q_DATA_AT(004a28a8) = "register '%.*s' already busy";
static char text_data_const_004a28c8[12] CCM1Q_DATA_AT(004a28c8) = "_data_const";
static char text_const_data[12] CCM1Q_DATA_AT(004a28d4) = "_const_data";
static char text_data[8] CCM1Q_DATA_AT(004a28e0) = "_data";
static char text_data_const_004a28e8[8] CCM1Q_DATA_AT(004a28e8) = "_const";
static char text_too_many_a_options[20] CCM1Q_DATA_AT(004a28f0) = "too many -a options";
static char text_source_filename_too_long[28] CCM1Q_DATA_AT(004a2904) = "source filename too long";
static char text_out_of_memory_compile_again_wit[52] CCM1Q_DATA_AT(004a2920) = "Out of memory.  Compile again without the -Q option";
static uint8_t compile_abort_reported CCM1Q_DATA_AT(004a2954) = 0;
static uint8_t alignment_004a2955[3] CCM1Q_DATA_AT(004a2955) = {0};
static char text_compile_aborted[16] CCM1Q_DATA_AT(004a2958) = "compile aborted";
static char text_invalid_pragma_srcpath[24] CCM1Q_DATA_AT(004a2968) = "invalid #pragma srcpath";
static char text_invalid_pragma_srcfile[24] CCM1Q_DATA_AT(004a2980) = "invalid #pragma srcfile";
static char text_invalid_pragma_srcdiff[24] CCM1Q_DATA_AT(004a2998) = "invalid #pragma srcdiff";
static char text_unable_to_read_s[20] CCM1Q_DATA_AT(004a29b0) = "unable to read '%s'";
static uint32_t state_004a29c4 CCM1Q_DATA_AT(004a29c4) = 0;
static uint32_t value_004a29c8 CCM1Q_DATA_AT(004a29c8) = 1;
static uint32_t value_004a29cc CCM1Q_DATA_AT(004a29cc) = 1;
static uint32_t value_004a29d0 CCM1Q_DATA_AT(004a29d0) = 1;
static char text_src_push[12] CCM1Q_DATA_AT(004a29d4) = "src_push";
static uint32_t listing_stream CCM1Q_DATA_AT(004a29e0) = 0;
static char text_out_align[12] CCM1Q_DATA_AT(004a29e4) = "out_align";
static char text_out_spaces[12] CCM1Q_DATA_AT(004a29f0) = "out_spaces";
static char text_out_char[12] CCM1Q_DATA_AT(004a29fc) = "out_char";
static char text_out_token[16] CCM1Q_DATA_AT(004a2a08) = "out_token";
static char text_missing_parenthesis[24] CCM1Q_DATA_AT(004a2a18) = "missing parenthesis";
static char text_extra_tokens_on_pragma_line[32] CCM1Q_DATA_AT(004a2a30) = "extra tokens on #pragma line";
static char text_invalid_pragma_argument[32] CCM1Q_DATA_AT(004a2a50) = "invalid #pragma argument";
static char text_invalid_pragma_delimeter[28] CCM1Q_DATA_AT(004a2a70) = "invalid #pragma delimeter";
static char text_pragma_interrupt_not_allowed_i[60] CCM1Q_DATA_AT(004a2a8c) = "\"pragma interrupt\" not allowed inside a class definition";
static char text_pragma_region_not_allowed_insi[48] CCM1Q_DATA_AT(004a2ac8) = "\"pragma region\" not allowed inside a function";
static char empty_pragma_text[4] CCM1Q_DATA_AT(004a2af8) = {0};
static char text_numeric_token_overflows_buffer[36] CCM1Q_DATA_AT(004a2afc) = "numeric token overflows buffer";
static uint32_t state_004a2b20 CCM1Q_DATA_AT(004a2b20) = 0;
static uint32_t symbol_pool CCM1Q_DATA_AT(004a2b24) = 0;
static uint32_t node_pool CCM1Q_DATA_AT(004a2b28) = 0;
static uint32_t type_part_pool CCM1Q_DATA_AT(004a2b2c) = 0;
static uint32_t block_part_pool CCM1Q_DATA_AT(004a2b30) = 0;
static uint32_t saved_token_pool CCM1Q_DATA_AT(004a2b34) = 0;
static uint32_t action_part_pool CCM1Q_DATA_AT(004a2b38) = 0;
static uint32_t predecessor_pool CCM1Q_DATA_AT(004a2b3c) = 0;
static uint32_t pool CCM1Q_DATA_AT(004a2b40) = 0;
static uint32_t loop_pool CCM1Q_DATA_AT(004a2b44) = 0;
static uint32_t member_pool CCM1Q_DATA_AT(004a2b48) = 0;
static uint32_t state_004a2b4c CCM1Q_DATA_AT(004a2b4c) = 0;
static uint32_t ccm_owner_pool CCM1Q_DATA_AT(004a2b50) = 0;
static uint32_t object_reference_pool CCM1Q_DATA_AT(004a2b54) = 0;
static uint32_t tail_merge_pool CCM1Q_DATA_AT(004a2b58) = 0;
static uint32_t assignment_pool CCM1Q_DATA_AT(004a2b5c) = 0;

/* Initial allocator pool configuration. */
static SdsVirtualPoolOptions default_pool_options[17] CCM1Q_DATA_AT(004a2b60) = {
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
static uint8_t storage_004a2bc6[2] CCM1Q_DATA_AT(004a2bc6) = {0};

/* Fixed allocation used when minimum memory is requested. */
static SdsVirtualPoolOptions fixed_pool_options[17] CCM1Q_DATA_AT(004a2bc8) = {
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
static uint8_t storage_004a2c2e[2] CCM1Q_DATA_AT(004a2c2e) = {0};
static char text_too_many_definitions[24] CCM1Q_DATA_AT(004a2c30) = "too many definitions";
static char text_virtual_space_real_size_in_bytes[40] CCM1Q_DATA_AT(004a2c48) = "Virtual Space    Real size in bytes\n";
static char text_storage[40] CCM1Q_DATA_AT(004a2c70) = "=============    ==================\n";
static char text_v_tokens_ld[24] CCM1Q_DATA_AT(004a2c98) = "v_tokens         %ld\n";
static char text_v_syms_ld[24] CCM1Q_DATA_AT(004a2cb0) = "v_syms           %ld\n";
static char text_v_enode_ld[24] CCM1Q_DATA_AT(004a2cc8) = "v_enode          %ld\n";
static char text_v_typev_ld[24] CCM1Q_DATA_AT(004a2ce0) = "v_typev          %ld\n";
static char text_v_block_ld[24] CCM1Q_DATA_AT(004a2cf8) = "v_block          %ld\n";
static char text_v_func_ld[24] CCM1Q_DATA_AT(004a2d10) = "v_func           %ld\n";
static char text_v_action_ld[24] CCM1Q_DATA_AT(004a2d28) = "v_action         %ld\n";
static char text_v_preds_ld[24] CCM1Q_DATA_AT(004a2d40) = "v_preds          %ld\n";
static char text_v_index_ld[24] CCM1Q_DATA_AT(004a2d58) = "v_index          %ld\n";
static char text_v_assigns_ld[24] CCM1Q_DATA_AT(004a2d70) = "v_assigns        %ld\n";
static char text_v_bvchunk_ld[24] CCM1Q_DATA_AT(004a2d88) = "v_bvchunk        %ld\n";
static char text_v_loop_ld[24] CCM1Q_DATA_AT(004a2da0) = "v_loop           %ld\n";
static char text_v_members_ld[24] CCM1Q_DATA_AT(004a2db8) = "v_members        %ld\n";
static char text_v_objects_ld[24] CCM1Q_DATA_AT(004a2dd0) = "v_objects        %ld\n";
static char text_v_objrefs_ld[24] CCM1Q_DATA_AT(004a2de8) = "v_objrefs        %ld\n";
static char text_v_tmrg_ld[24] CCM1Q_DATA_AT(004a2e00) = "v_tmrg           %ld\n";
static uint8_t names_to_save CCM1Q_DATA_AT(004a2e18) = 1;
static uint8_t alignment_004a2e19[3] CCM1Q_DATA_AT(004a2e19) = {0};
static uint32_t scanned_token CCM1Q_DATA_AT(004a2e1c) = 0;
static uint32_t include_stack CCM1Q_DATA_AT(004a2e20) = 0;
static uint32_t listing_stack CCM1Q_DATA_AT(004a2e24) = 0;
static uint32_t presumed_name_depth CCM1Q_DATA_AT(004a2e28) = 0;
static uint8_t alignment_004a2e2c[4] CCM1Q_DATA_AT(004a2e2c) = {0};
static uint8_t presumed_file_name CCM1Q_DATA_AT(004a2e30) = 0;
static uint8_t storage_004a2e31[1031] CCM1Q_DATA_AT(004a2e31) = {0};
static char source_file_name CCM1Q_DATA_AT(004a3238) = 0;
static uint8_t storage_004a3239[1031] CCM1Q_DATA_AT(004a3239) = {0};
static char srcpath_directory CCM1Q_DATA_AT(004a3640) = 0;
static uint8_t storage_004a3641[1027] CCM1Q_DATA_AT(004a3641) = {0};
static uint32_t listing_line_offset CCM1Q_DATA_AT(004a3a44) = 0;
static uint32_t listing_last_line CCM1Q_DATA_AT(004a3a48) = 0;
static uint32_t source_listing_stream CCM1Q_DATA_AT(004a3a4c) = 0;
static uint8_t source_listing_open CCM1Q_DATA_AT(004a3a50) = 0;
static uint8_t alignment_004a3a51[3] CCM1Q_DATA_AT(004a3a51) = {0};
static uint8_t copy_source_spacing CCM1Q_DATA_AT(004a3a54) = 0;
static uint8_t alignment_004a3a55[3] CCM1Q_DATA_AT(004a3a55) = {0};
static uint8_t copy_source_comments CCM1Q_DATA_AT(004a3a58) = 0;
static uint8_t alignment_004a3a59[3] CCM1Q_DATA_AT(004a3a59) = {0};
static uint8_t scanning_header_name CCM1Q_DATA_AT(004a3a5c) = 0;
static uint8_t alignment_004a3a5d[3] CCM1Q_DATA_AT(004a3a5d) = {0};
static const void * link_address_004a3a60 CCM1Q_DATA_AT(004a3a60) = ref_a_srcpath_004a3d14;
static const void * link_address_004a3a64 CCM1Q_DATA_AT(004a3a64) = ref_pragma_srcpath_00418ed0;
static const void * link_addresses_004a3a68[22] CCM1Q_DATA_AT(004a3a68) = {
    ref_a_srcfile_004a3d1c, ref_pragma_srcfile_00418f7d, ref_a_srcdiff_004a3d24,
    ref_pragma_srcdiff_0041938f, ref_a_interrupt_004a3d2c, ref_parse_pragma_interrupt_00419d10,
    ref_a_maxalign_004a3d38, ref_pragma_maxalign_00419e4e, ref_a_noreturn_004a3d44,
    ref_parse_pragma_noreturn_00419ffe, ref_a_region_0_004a3d50, ref_pragma_region_name_0041a0dc,
    ref_a_function_1_004a3d58, ref_parse_pragma_function_0041a1f1, ref_a_stack_cleanup_004a3d64,
    ref_parse_pragma_stack_cleanup_0041a437, ref_a_switch_0_004a3d74, ref_parse_pragma_switch_0041a2d9,
    ref_a_asm_symbols_004a3d7c, ref_parse_pragma_asm_symbols_0041a4ef, ref_a_minalign_004a3d88,
    ref_pragma_minalign_00419f26,
};
static uint8_t storage_004a3ac0[8] CCM1Q_DATA_AT(004a3ac0) = {0};
static const void * keyword_table CCM1Q_DATA_AT(004a3ac8) = ref_a_auto_004a3d94;
static uint8_t record_bytes_004a3acc[8] CCM1Q_DATA_AT(004a3acc) = { 0x42, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3ad4 CCM1Q_DATA_AT(004a3ad4) = ref_a_break_004a3d9c;
static uint8_t record_bytes_004a3ad8[8] CCM1Q_DATA_AT(004a3ad8) = { 0x43, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3ae0 CCM1Q_DATA_AT(004a3ae0) = ref_a_case_004a3da4;
static uint8_t record_bytes_004a3ae4[8] CCM1Q_DATA_AT(004a3ae4) = { 0x44, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3aec CCM1Q_DATA_AT(004a3aec) = ref_a_char_004a3dac;
static uint8_t record_bytes_004a3af0[8] CCM1Q_DATA_AT(004a3af0) = { 0x45, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3af8 CCM1Q_DATA_AT(004a3af8) = ref_a_const_4_004a3db4;
static uint8_t record_bytes_004a3afc[8] CCM1Q_DATA_AT(004a3afc) = { 0x46, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3b04 CCM1Q_DATA_AT(004a3b04) = ref_a_continue_004a3dbc;
static uint8_t record_bytes_004a3b08[8] CCM1Q_DATA_AT(004a3b08) = { 0x47, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3b10 CCM1Q_DATA_AT(004a3b10) = ref_a_default_0_004a3dc8;
static uint8_t record_bytes_004a3b14[8] CCM1Q_DATA_AT(004a3b14) = { 0x48, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3b1c CCM1Q_DATA_AT(004a3b1c) = ref_a_do_0_004a3dd0;
static uint8_t record_bytes_004a3b20[8] CCM1Q_DATA_AT(004a3b20) = { 0x49, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3b28 CCM1Q_DATA_AT(004a3b28) = ref_a_double_004a3dd4;
static uint8_t record_bytes_004a3b2c[8] CCM1Q_DATA_AT(004a3b2c) = { 0x4a, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3b34 CCM1Q_DATA_AT(004a3b34) = ref_a_else_0_004a3ddc;
static uint8_t record_bytes_004a3b38[8] CCM1Q_DATA_AT(004a3b38) = { 0x4b, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3b40 CCM1Q_DATA_AT(004a3b40) = ref_a_enum_004a3de4;
static uint8_t record_bytes_004a3b44[8] CCM1Q_DATA_AT(004a3b44) = { 0x4c, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3b4c CCM1Q_DATA_AT(004a3b4c) = ref_a_extern_0_004a3dec;
static uint8_t record_bytes_004a3b50[8] CCM1Q_DATA_AT(004a3b50) = { 0x4d, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3b58 CCM1Q_DATA_AT(004a3b58) = ref_a_float_004a3df4;
static uint8_t record_bytes_004a3b5c[8] CCM1Q_DATA_AT(004a3b5c) = { 0x4e, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3b64 CCM1Q_DATA_AT(004a3b64) = ref_a_for_0_004a3dfc;
static uint8_t record_bytes_004a3b68[8] CCM1Q_DATA_AT(004a3b68) = { 0x4f, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3b70 CCM1Q_DATA_AT(004a3b70) = ref_a_goto_004a3e00;
static uint8_t record_bytes_004a3b74[8] CCM1Q_DATA_AT(004a3b74) = { 0x50, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3b7c CCM1Q_DATA_AT(004a3b7c) = ref_a_if_0_004a3e08;
static uint8_t record_bytes_004a3b80[8] CCM1Q_DATA_AT(004a3b80) = { 0x51, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3b88 CCM1Q_DATA_AT(004a3b88) = ref_a_int_004a3e0c;
static uint8_t record_bytes_004a3b8c[8] CCM1Q_DATA_AT(004a3b8c) = { 0x52, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3b94 CCM1Q_DATA_AT(004a3b94) = ref_a_long_004a3e10;
static uint8_t record_bytes_004a3b98[8] CCM1Q_DATA_AT(004a3b98) = { 0x53, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3ba0 CCM1Q_DATA_AT(004a3ba0) = ref_a_register_004a3e18;
static uint8_t record_bytes_004a3ba4[8] CCM1Q_DATA_AT(004a3ba4) = { 0x54, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3bac CCM1Q_DATA_AT(004a3bac) = ref_a_return_0_004a3e24;
static uint8_t record_bytes_004a3bb0[8] CCM1Q_DATA_AT(004a3bb0) = { 0x55, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3bb8 CCM1Q_DATA_AT(004a3bb8) = ref_a_short_004a3e2c;
static uint8_t record_bytes_004a3bbc[8] CCM1Q_DATA_AT(004a3bbc) = { 0x56, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3bc4 CCM1Q_DATA_AT(004a3bc4) = ref_a_signed_1_004a3e34;
static uint8_t record_bytes_004a3bc8[8] CCM1Q_DATA_AT(004a3bc8) = { 0x57, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3bd0 CCM1Q_DATA_AT(004a3bd0) = ref_a_sizeof_004a3e3c;
static uint8_t record_bytes_004a3bd4[8] CCM1Q_DATA_AT(004a3bd4) = { 0x58, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3bdc CCM1Q_DATA_AT(004a3bdc) = ref_a_static_0_004a3e44;
static uint8_t record_bytes_004a3be0[8] CCM1Q_DATA_AT(004a3be0) = { 0x59, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3be8 CCM1Q_DATA_AT(004a3be8) = ref_a_struct_1_004a3e4c;
static uint8_t record_bytes_004a3bec[8] CCM1Q_DATA_AT(004a3bec) = { 0x5a, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3bf4 CCM1Q_DATA_AT(004a3bf4) = ref_a_switch_1_004a3e54;
static uint8_t record_bytes_004a3bf8[8] CCM1Q_DATA_AT(004a3bf8) = { 0x5b, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3c00 CCM1Q_DATA_AT(004a3c00) = ref_a_typedef_004a3e5c;
static uint8_t record_bytes_004a3c04[8] CCM1Q_DATA_AT(004a3c04) = { 0x5c, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3c0c CCM1Q_DATA_AT(004a3c0c) = ref_a_union_1_004a3e64;
static uint8_t record_bytes_004a3c10[8] CCM1Q_DATA_AT(004a3c10) = { 0x5d, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3c18 CCM1Q_DATA_AT(004a3c18) = ref_a_unsigned_3_004a3e6c;
static uint8_t record_bytes_004a3c1c[8] CCM1Q_DATA_AT(004a3c1c) = { 0x5e, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3c24 CCM1Q_DATA_AT(004a3c24) = ref_a_void_004a3e78;
static uint8_t record_bytes_004a3c28[8] CCM1Q_DATA_AT(004a3c28) = { 0x5f, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3c30 CCM1Q_DATA_AT(004a3c30) = ref_a_volatile_2_004a3e80;
static uint8_t record_bytes_004a3c34[8] CCM1Q_DATA_AT(004a3c34) = { 0x60, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3c3c CCM1Q_DATA_AT(004a3c3c) = ref_a_while_0_004a3e8c;
static uint8_t record_bytes_004a3c40[8] CCM1Q_DATA_AT(004a3c40) = { 0x61, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3c48 CCM1Q_DATA_AT(004a3c48) = ref_a_asm_004a3e94;
static uint8_t record_bytes_004a3c4c[8] CCM1Q_DATA_AT(004a3c4c) = { 0x62, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3c54 CCM1Q_DATA_AT(004a3c54) = ref_a_catch_004a3e98;
static uint8_t record_bytes_004a3c58[8] CCM1Q_DATA_AT(004a3c58) = { 0x70, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3c60 CCM1Q_DATA_AT(004a3c60) = ref_a_class_004a3ea0;
static uint8_t record_bytes_004a3c64[8] CCM1Q_DATA_AT(004a3c64) = { 0x71, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3c6c CCM1Q_DATA_AT(004a3c6c) = ref_a_delete_0_004a3ea8;
static uint8_t record_bytes_004a3c70[8] CCM1Q_DATA_AT(004a3c70) = { 0x72, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3c78 CCM1Q_DATA_AT(004a3c78) = ref_a_friend_0_004a3eb0;
static uint8_t record_bytes_004a3c7c[8] CCM1Q_DATA_AT(004a3c7c) = { 0x73, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3c84 CCM1Q_DATA_AT(004a3c84) = ref_a_inline_004a3eb8;
static uint8_t record_bytes_004a3c88[8] CCM1Q_DATA_AT(004a3c88) = { 0x74, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3c90 CCM1Q_DATA_AT(004a3c90) = ref_a_new_0_004a3ec0;
static uint8_t record_bytes_004a3c94[8] CCM1Q_DATA_AT(004a3c94) = { 0x75, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3c9c CCM1Q_DATA_AT(004a3c9c) = ref_a_operator_4_004a3ec4;
static uint8_t record_bytes_004a3ca0[8] CCM1Q_DATA_AT(004a3ca0) = { 0x76, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3ca8 CCM1Q_DATA_AT(004a3ca8) = ref_a_private_004a3ed0;
static uint8_t record_bytes_004a3cac[8] CCM1Q_DATA_AT(004a3cac) = { 0x77, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3cb4 CCM1Q_DATA_AT(004a3cb4) = ref_a_protected_004a3ed8;
static uint8_t record_bytes_004a3cb8[8] CCM1Q_DATA_AT(004a3cb8) = { 0x78, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3cc0 CCM1Q_DATA_AT(004a3cc0) = ref_a_public_004a3ee4;
static uint8_t record_bytes_004a3cc4[8] CCM1Q_DATA_AT(004a3cc4) = { 0x79, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3ccc CCM1Q_DATA_AT(004a3ccc) = ref_a_template_004a3eec;
static uint8_t record_bytes_004a3cd0[8] CCM1Q_DATA_AT(004a3cd0) = { 0x7a, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3cd8 CCM1Q_DATA_AT(004a3cd8) = ref_a_this_15_004a3ef8;
static uint8_t record_bytes_004a3cdc[8] CCM1Q_DATA_AT(004a3cdc) = { 0x7b, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3ce4 CCM1Q_DATA_AT(004a3ce4) = ref_a_throw_004a3f00;
static uint8_t record_bytes_004a3ce8[8] CCM1Q_DATA_AT(004a3ce8) = { 0x7c, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3cf0 CCM1Q_DATA_AT(004a3cf0) = ref_a_try_004a3f08;
static uint8_t record_bytes_004a3cf4[8] CCM1Q_DATA_AT(004a3cf4) = { 0x7d, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const void * link_address_004a3cfc CCM1Q_DATA_AT(004a3cfc) = ref_a_virtual_0_004a3f0c;
static uint8_t record_bytes_004a3d00[20] CCM1Q_DATA_AT(004a3d00) = {
    0x7e, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static char text_srcpath[8] CCM1Q_DATA_AT(004a3d14) = "srcpath";
static char text_srcfile[8] CCM1Q_DATA_AT(004a3d1c) = "srcfile";
static char text_srcdiff[8] CCM1Q_DATA_AT(004a3d24) = "srcdiff";
static char text_interrupt[12] CCM1Q_DATA_AT(004a3d2c) = "interrupt";
static char text_maxalign[12] CCM1Q_DATA_AT(004a3d38) = "maxalign";
static char text_noreturn[12] CCM1Q_DATA_AT(004a3d44) = "noreturn";
static char text_region[8] CCM1Q_DATA_AT(004a3d50) = "region";
static char text_function[12] CCM1Q_DATA_AT(004a3d58) = "function";
static char text_stack_cleanup[16] CCM1Q_DATA_AT(004a3d64) = "stack_cleanup";
static char text_data_switch_004a3d74[8] CCM1Q_DATA_AT(004a3d74) = "switch";
static char text_asm_symbols[12] CCM1Q_DATA_AT(004a3d7c) = "asm_symbols";
static char text_minalign[12] CCM1Q_DATA_AT(004a3d88) = "minalign";
static char text_data_auto[8] CCM1Q_DATA_AT(004a3d94) = "auto";
static char text_data_break[8] CCM1Q_DATA_AT(004a3d9c) = "break";
static char text_data_case[8] CCM1Q_DATA_AT(004a3da4) = "case";
static char text_data_char[8] CCM1Q_DATA_AT(004a3dac) = "char";
static char text_data_const_004a3db4[8] CCM1Q_DATA_AT(004a3db4) = "const";
static char text_data_continue[12] CCM1Q_DATA_AT(004a3dbc) = "continue";
static char text_data_default[8] CCM1Q_DATA_AT(004a3dc8) = "default";
static char text_do_0[4] CCM1Q_DATA_AT(004a3dd0) = "do";
static char text_data_double[8] CCM1Q_DATA_AT(004a3dd4) = "double";
static char text_else_0[8] CCM1Q_DATA_AT(004a3ddc) = "else";
static char text_data_enum[8] CCM1Q_DATA_AT(004a3de4) = "enum";
static char text_data_extern[8] CCM1Q_DATA_AT(004a3dec) = "extern";
static char text_data_float[8] CCM1Q_DATA_AT(004a3df4) = "float";
static char text_for_0[4] CCM1Q_DATA_AT(004a3dfc) = "for";
static char text_data_goto[8] CCM1Q_DATA_AT(004a3e00) = "goto";
static char text_if_0[4] CCM1Q_DATA_AT(004a3e08) = "if";
static char text_data_int[4] CCM1Q_DATA_AT(004a3e0c) = "int";
static char text_data_long[8] CCM1Q_DATA_AT(004a3e10) = "long";
static char text_data_register[12] CCM1Q_DATA_AT(004a3e18) = "register";
static char text_data_return[8] CCM1Q_DATA_AT(004a3e24) = "return";
static char text_data_short[8] CCM1Q_DATA_AT(004a3e2c) = "short";
static char text_data_signed[8] CCM1Q_DATA_AT(004a3e34) = "signed";
static char text_data_sizeof[8] CCM1Q_DATA_AT(004a3e3c) = "sizeof";
static char text_data_static[8] CCM1Q_DATA_AT(004a3e44) = "static";
static char text_data_struct[8] CCM1Q_DATA_AT(004a3e4c) = "struct";
static char text_data_switch_004a3e54[8] CCM1Q_DATA_AT(004a3e54) = "switch";
static char text_data_typedef[8] CCM1Q_DATA_AT(004a3e5c) = "typedef";
static char text_data_union[8] CCM1Q_DATA_AT(004a3e64) = "union";
static char text_data_unsigned_004a3e6c[12] CCM1Q_DATA_AT(004a3e6c) = "unsigned";
static char text_data_void[8] CCM1Q_DATA_AT(004a3e78) = "void";
static char text_data_volatile_004a3e80[12] CCM1Q_DATA_AT(004a3e80) = "volatile";
static char text_data_while_004a3e8c[8] CCM1Q_DATA_AT(004a3e8c) = "while";
static char text_asm[4] CCM1Q_DATA_AT(004a3e94) = "asm";
static char text_catch[8] CCM1Q_DATA_AT(004a3e98) = "catch";
static char text_class[8] CCM1Q_DATA_AT(004a3ea0) = "class";
static char text_delete[8] CCM1Q_DATA_AT(004a3ea8) = "delete";
static char text_friend[8] CCM1Q_DATA_AT(004a3eb0) = "friend";
static char text_data_inline[8] CCM1Q_DATA_AT(004a3eb8) = "inline";
static char text_new_0[4] CCM1Q_DATA_AT(004a3ec0) = "new";
static char text_operator[12] CCM1Q_DATA_AT(004a3ec4) = "operator";
static char text_private[8] CCM1Q_DATA_AT(004a3ed0) = "private";
static char text_protected[12] CCM1Q_DATA_AT(004a3ed8) = "protected";
static char text_public[8] CCM1Q_DATA_AT(004a3ee4) = "public";
static char text_template[12] CCM1Q_DATA_AT(004a3eec) = "template";
static char text_this_15[8] CCM1Q_DATA_AT(004a3ef8) = "this";
static char text_throw[8] CCM1Q_DATA_AT(004a3f00) = "throw";
static char text_try[4] CCM1Q_DATA_AT(004a3f08) = "try";
static char text_virtual[8] CCM1Q_DATA_AT(004a3f0c) = "virtual";
static char text_pragma[8] CCM1Q_DATA_AT(004a3f14) = "pragma";
static char text_line[8] CCM1Q_DATA_AT(004a3f1c) = "line";
static char text_ignored_pragma[16] CCM1Q_DATA_AT(004a3f24) = "\nignored pragma";
static char text_filename_too_long[20] CCM1Q_DATA_AT(004a3f34) = "filename too long";
static char text_invalid_line_directive[24] CCM1Q_DATA_AT(004a3f48) = "Invalid #line directive";
static char text_ungettok[12] CCM1Q_DATA_AT(004a3f60) = "ungettok";
static char text_took_lu_milliseconds[28] CCM1Q_DATA_AT(004a3f6c) = " - took %lu milliseconds\n";
static char text_vptr[8] CCM1Q_DATA_AT(004a3f88) = ":vptr";
static char text_ivbp[8] CCM1Q_DATA_AT(004a3f90) = ":ivbp";
static char text_vbst[8] CCM1Q_DATA_AT(004a3f98) = ":vbst";
static char text_vbas[8] CCM1Q_DATA_AT(004a3fa0) = ":vbas";
static char text_vboa[8] CCM1Q_DATA_AT(004a3fa8) = ":vboa";
static char text_vtbl[8] CCM1Q_DATA_AT(004a3fb0) = ":vtbl";
static char text_ctor[8] CCM1Q_DATA_AT(004a3fb8) = ":ctor";
static char text_dtor[8] CCM1Q_DATA_AT(004a3fc0) = ":dtor";
static char text_s_specified_as_base_class_mor[48] CCM1Q_DATA_AT(004a3fc8) = "'%s' specified as base class more than once";
static char text_s_inaccessible_base_of_previ[48] CCM1Q_DATA_AT(004a3ff8) = "'%s' inaccessible; base of previous base";
static char text_name_missing_from_base_class_lis[40] CCM1Q_DATA_AT(004a4028) = "name missing from base class list";
static char text_function_member_s_already_def[40] CCM1Q_DATA_AT(004a4050) = "function member '%s' already defined";
static char text_operator_004a4078[16] CCM1Q_DATA_AT(004a4078) = "operator=";
static char text_constructor_has_argument_of_its_o[48] CCM1Q_DATA_AT(004a4088) = "constructor has argument of its own class type";
static char text_s_redefined_after_use_in_clas[48] CCM1Q_DATA_AT(004a40b8) = "'%s' redefined after use in class declaration";
static char text_multiple_access_specifier_for_ba[44] CCM1Q_DATA_AT(004a40e8) = "multiple access specifier for base class";
static char text_base_class_name_expected[28] CCM1Q_DATA_AT(004a4114) = "base class name expected";
static char text_invalid_base_class_name[24] CCM1Q_DATA_AT(004a4130) = "invalid base class name";
static char text_union_cannot_be_base_class[28] CCM1Q_DATA_AT(004a4148) = "union cannot be base class";
static char state_004a4164[4] CCM1Q_DATA_AT(004a4164) = {0};
static char text_constructor_destructor_cannot_be[48] CCM1Q_DATA_AT(004a4168) = "constructor/destructor cannot be const/volatile";
static char text_constructor_cannot_be_virtual[32] CCM1Q_DATA_AT(004a4198) = "constructor cannot be virtual";
static char text_destructor_cannot_be_declared_wi[48] CCM1Q_DATA_AT(004a41b8) = "destructor cannot be declared with arguments";
static char text_tag_name_mismatch_for_destructor[36] CCM1Q_DATA_AT(004a41e8) = "tag name mismatch for destructor";
static char text_function_hides_type_name_s[32] CCM1Q_DATA_AT(004a420c) = "function hides type name '%s'";
static char text_constructor_destructor_cannot_be_004a422c[40] CCM1Q_DATA_AT(004a422c) = "constructor/destructor cannot be static";
static char text_operator_new_delete_cannot_be_vi[40] CCM1Q_DATA_AT(004a4254) = "operator new/delete cannot be virtual";
static char str_global_friend_prefix[4] CCM1Q_DATA_AT(004a427c) = "::";
static char text_friend_member_function_s_not_d[40] CCM1Q_DATA_AT(004a4280) = "friend member function '%s' not defined";
static char str_special_member_delimiter[4] CCM1Q_DATA_AT(004a42a8) = "\077";
static char str_destructor_delimiter[4] CCM1Q_DATA_AT(004a42ac) = "~";
static char str_pure_specifier_zero[4] CCM1Q_DATA_AT(004a42b0) = "0";
static char text_invalid_pure_virtual_specifier[32] CCM1Q_DATA_AT(004a42b4) = "invalid pure virtual specifier";
static char text_pure_specifier_used_for_nonvirtu[44] CCM1Q_DATA_AT(004a42d4) = "pure specifier used for nonvirtual function";
static char text_friend_function_s_redefined[32] CCM1Q_DATA_AT(004a4300) = "friend function '%s' redefined";
static char text_member_function_for_local_class_m[56] CCM1Q_DATA_AT(004a4320) = "member function for local class must be defined inline";
static char text_specified_tmptr_single_but_tmp[60] CCM1Q_DATA_AT(004a4358) = "specified -Tmptr=single but -Tmptr=virtual needed for '%s'";
static char text_specified_tmptr_single_but_tmp_004a4394[60] CCM1Q_DATA_AT(004a4394) = "specified -Tmptr=single but -Tmptr=multiple needed for '%s'";
static char text_specified_tmptr_multiple_but_t[64] CCM1Q_DATA_AT(004a43d0) = "specified -Tmptr=multiple but -Tmptr=virtual needed for '%s'";
static char text_maxbases[12] CCM1Q_DATA_AT(004a4410) = "maxbases";
static char text_bcloff[8] CCM1Q_DATA_AT(004a441c) = "bcloff";
static char text_bcloff_004a4424[8] CCM1Q_DATA_AT(004a4424) = "bcloff";
static char text_bcl_off_virtual_base_offset_pro[44] CCM1Q_DATA_AT(004a442c) = "bcl_off: virtual base offset problems: %ld";
static char text_vbp_set[8] CCM1Q_DATA_AT(004a4458) = "vbp_set";
static uint8_t byte_table_004a4460 CCM1Q_DATA_AT(004a4460) = 0x1f;
static uint8_t record_bytes_004a4461[39] CCM1Q_DATA_AT(004a4461) = {
    0x66, 0x75, 0x6e, 0x63, 0x74, 0x69, 0x6f, 0x6e, 0x20, 0x75, 0x73, 0x65,
    0x64, 0x20, 0x6f, 0x76, 0x65, 0x72, 0x20, 0x33, 0x32, 0x37, 0x36, 0x37,
    0x20, 0x73, 0x74, 0x61, 0x63, 0x6b, 0x20, 0x62, 0x79, 0x74, 0x65, 0x73,
    0x00, 0x00, 0x00,
};
static char text_r_1[4] CCM1Q_DATA_AT(004a4488) = "_r_";
static char text_stk_2[12] CCM1Q_DATA_AT(004a448c) = "\t.STK\t+2\n";
static char text_fmovem_x[12] CCM1Q_DATA_AT(004a4498) = "\tFMOVEM.X ";
static char text_a7[8] CCM1Q_DATA_AT(004a44a4) = ",-(A7)\n";
static char text_movem_l[12] CCM1Q_DATA_AT(004a44ac) = "\tMOVEM.L\t";
static char text_a7_004a44b8[8] CCM1Q_DATA_AT(004a44b8) = ",-(A7)\n";
static char text_fmovem_x_004a44c0[12] CCM1Q_DATA_AT(004a44c0) = "\tFMOVEM.X ";
static char text_a7_004a44cc[8] CCM1Q_DATA_AT(004a44cc) = ",-(A7)\n";
static char text_s_s_s[8] CCM1Q_DATA_AT(004a44d4) = "%s%s%s\n";
static char text_s_s_s4[12] CCM1Q_DATA_AT(004a44dc) = "%s%s%s4\n";
static char text_move_w_d0_s_s[20] CCM1Q_DATA_AT(004a44e8) = "\tMOVE.W\tD0,%s%s\n";
static char text_link[8] CCM1Q_DATA_AT(004a44fc) = "\tLINK";
static char string_004a4504[4] CCM1Q_DATA_AT(004a4504) = ".L";
static char text_a6[8] CCM1Q_DATA_AT(004a4508) = "\tA6,#";
static char text_move_l_a6_a7_move_l_a7_a6[32] CCM1Q_DATA_AT(004a4510) = "\tMOVE.L\tA6,-(A7)\n\tMOVE.L\tA7,A6\n";
static char text_data_998[12] CCM1Q_DATA_AT(004a4530) = "_998\t=\t%%\n";
static char text_subq_l_s_a7[16] CCM1Q_DATA_AT(004a453c) = "\tSUBQ.L\t#%s,A7\n";
static char text_lea_s_a7_a7[20] CCM1Q_DATA_AT(004a454c) = "\tLEA\t-%s(A7),A7\n";
static char text_sub_l_s_a7[16] CCM1Q_DATA_AT(004a4560) = "\tSUB.L\t#%s,A7\n";
static char text_data_999[12] CCM1Q_DATA_AT(004a4570) = "_999\t=\t%%\n";
static char text_stk_999[16] CCM1Q_DATA_AT(004a457c) = "\n!\t.STK\t_999\n=\n";
static char text_move_w_d0_s_s_2[20] CCM1Q_DATA_AT(004a458c) = "\tMOVE.W\tD0,%s%s+2\n";
static char text_fmovem_x_a7[20] CCM1Q_DATA_AT(004a45a0) = "\tFMOVEM.X (A7)+,";
static char text_movem_l_a7[16] CCM1Q_DATA_AT(004a45b4) = "\tMOVEM.L\t(A7)+,";
static char text_fmovem_x_a7_004a45c4[20] CCM1Q_DATA_AT(004a45c4) = "\tFMOVEM.X (A7)+,";
static char text_unlk_a6[12] CCM1Q_DATA_AT(004a45d8) = "\tUNLK\tA6\n";
static char text_addq_l_s_a7[16] CCM1Q_DATA_AT(004a45e4) = "\tADDQ.L\t#%s,A7\n";
static char text_lea_s_a7_a7_004a45f4[16] CCM1Q_DATA_AT(004a45f4) = "\tLEA\t%s(A7),A7\n";
static char text_add_l_s_a7[16] CCM1Q_DATA_AT(004a4604) = "\tADD.L\t#%s,A7\n";
static char text_rte[8] CCM1Q_DATA_AT(004a4614) = "\tRTE\n";
static char text_rtd_s[12] CCM1Q_DATA_AT(004a461c) = "\tRTD\t#%s\n";
static char text_endfrm[8] CCM1Q_DATA_AT(004a4628) = "endfrm";
static char text_endfrm_bad_ret[20] CCM1Q_DATA_AT(004a4630) = "endfrm - bad ret";
static char text_move_l_a7_a0[20] CCM1Q_DATA_AT(004a4644) = "\tMOVE.L\t%(A7),A0\n";
static char text_move_l_a7_a0_004a4658[20] CCM1Q_DATA_AT(004a4658) = "\tMOVE.L\t(A7)+,A0\n";
static char text_addq_l_s_a7_004a466c[16] CCM1Q_DATA_AT(004a466c) = "\tADDQ.L\t#%s,A7\n";
static char text_lea_s_a7_a7_004a467c[16] CCM1Q_DATA_AT(004a467c) = "\tLEA\t%s(A7),A7\n";
static char text_add_l_s_a7_004a468c[16] CCM1Q_DATA_AT(004a468c) = "\tADD.L\t#%s,A7\n";
static char text_stk_0[12] CCM1Q_DATA_AT(004a469c) = "\t.STK\t0\n";
static char text_jmp_a0[12] CCM1Q_DATA_AT(004a46a8) = "\tJMP\t(A0)\n";
static char text_rts[8] CCM1Q_DATA_AT(004a46b4) = "\tRTS\n";
static char branch_always_name[4] CCM1Q_DATA_AT(004a46bc) = "RA";
static char fp_branch_prefix[4] CCM1Q_DATA_AT(004a46c0) = "\tFB";
static char branch_prefix[4] CCM1Q_DATA_AT(004a46c4) = "\tB";
static char text_offmode[8] CCM1Q_DATA_AT(004a46c8) = "offmode";
static char text_t_gror_1[12] CCM1Q_DATA_AT(004a46d0) = "t_gror - 1";
static char text_ror_b_d_s[16] CCM1Q_DATA_AT(004a46dc) = "\tROR.B\t#%d,%s\n";
static char text_ro_c_w_d_s[16] CCM1Q_DATA_AT(004a46ec) = "\tRO%c.W\t#%d,%s\n";
static char text_swap_s[12] CCM1Q_DATA_AT(004a46fc) = "\tSWAP\t%s\n";
static char text_ro_c_l_d_s[16] CCM1Q_DATA_AT(004a4708) = "\tRO%c.L\t#%d,%s\n";
static char text_t_gror_2[12] CCM1Q_DATA_AT(004a4718) = "t_gror - 2";
static char text_ext_w_s[12] CCM1Q_DATA_AT(004a4724) = "\tEXT.W\t%s\n";
static char text_and_w_0x_ff_s[20] CCM1Q_DATA_AT(004a4730) = "\tAND.W\t#0xFF,%s\n";
static char text_ext_l_s[12] CCM1Q_DATA_AT(004a4744) = "\tEXT.L\t%s\n";
static char text_and_w_0x_ffff_s[20] CCM1Q_DATA_AT(004a4750) = "\tAND.W\t#0xFFFF,%s\n";
static char text_t_gdirect[12] CCM1Q_DATA_AT(004a4764) = "t_gdirect";
static char text_switch_range_too_large_for_force[40] CCM1Q_DATA_AT(004a4770) = "Switch range too large for force_direct";
static char text_add_c_s_s[16] CCM1Q_DATA_AT(004a4798) = "\tADD.%c\t%s,%s\n";
static char text_add_c_s_s_004a47a8[16] CCM1Q_DATA_AT(004a47a8) = "\tADD.%c\t%s,%s\n";
static char text_move_c_s_pc_s_c_s[28] CCM1Q_DATA_AT(004a47b8) = "\tMOVE.%c\t_%s(PC,%s.%c),%s\n";
static char text_move_c_s_pc_s_c_d_s[32] CCM1Q_DATA_AT(004a47d4) = "\tMOVE.%c\t_%s(PC,%s.%c*%d),%s\n";
static char text_jmp_s_pc_s_c[20] CCM1Q_DATA_AT(004a47f4) = "\tJMP\t_%s(PC,%s.%c)\n";
static char text_dc_l[8] CCM1Q_DATA_AT(004a4808) = "DC.L";
static char text_dc_w[8] CCM1Q_DATA_AT(004a4810) = "DC.W";
static char dc_byte_text[8] CCM1Q_DATA_AT(004a4818) = "DC.B";
static char dc_word_text[8] CCM1Q_DATA_AT(004a4820) = "DC.W";
static char dc_long_text[8] CCM1Q_DATA_AT(004a4828) = "DC.L";
static char text_t_gsdirect[12] CCM1Q_DATA_AT(004a4830) = "t_gsdirect";
static char text_move_l_s[16] CCM1Q_DATA_AT(004a483c) = "\tMOVE.L\t#_%s-";
static char text_s_d_s[12] CCM1Q_DATA_AT(004a484c) = "_%s-%d,%s\n";
static char text_move_l_0x_l_x_s[20] CCM1Q_DATA_AT(004a4858) = "\tMOVE.L\t#0x%lX,%s\n";
static char text_s_addq_l_d_s[20] CCM1Q_DATA_AT(004a486c) = "_%s\tADDQ.L\t#%d,%s\n";
static char text_s_cmp_c_s_pc_s_l_s[28] CCM1Q_DATA_AT(004a4880) = "_%s\tCMP.%c\t_%s(PC,%s.L),%s\n";
static char text_dbls_s_s[16] CCM1Q_DATA_AT(004a489c) = "\tDBLS\t%s,_%s\n";
static char text_bne_s[12] CCM1Q_DATA_AT(004a48ac) = "\tBNE\t_%s\n";
static char text_tmpselect_0x_l_x[16] CCM1Q_DATA_AT(004a48b8) = "tmpselect 0x%lX";
static char text_tmpreg[8] CCM1Q_DATA_AT(004a48c8) = "tmpreg";
static char text_noside[8] CCM1Q_DATA_AT(004a48d0) = "noside";
static char text_codexp[8] CCM1Q_DATA_AT(004a48d8) = "codexp";
static uint8_t shift_cost_rows[648] CCM1Q_DATA_AT(004a48e0) = {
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
static uint8_t coefficients[8] CCM1Q_DATA_AT(004a4b68) = { 0x06, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00 };
static uint32_t value_004a4b70[35] CCM1Q_DATA_AT(004a4b70) = {
    2, 9, 2, 9, 2, 0x0000000b, 2, 0x0000001a,
    2, 0x0000001a, 4, 0x00000015, 4, 0x00000019, 0, 0,
    2, 9, 2, 9, 2, 0x0000000b, 2, 0x0000001a,
    2, 0x0000001a, 4, 0x00000015, 4, 0x00000019, 0, 0,
    4, 8, 4,
};
static uint32_t branch_size_mode CCM1Q_DATA_AT(004a4bfc) = 4;
static uint8_t record_bytes_004a4c00[16] CCM1Q_DATA_AT(004a4c00) = {
    0x04, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
    0x04, 0x00, 0x00, 0x00,
};
static uint32_t value_004a4c10 CCM1Q_DATA_AT(004a4c10) = 1;
static uint32_t value_004a4c14 CCM1Q_DATA_AT(004a4c14) = 1;
static char text_crunch_en[12] CCM1Q_DATA_AT(004a4c18) = "crunch( en=";
static char text_wantpl_0x_l_x_flags_0x_x_jump[68] CCM1Q_DATA_AT(004a4c24) = ", wantpl=0x%lX, flags=0x%X, jumpp=0x%lX, pop=0x%X, ppls=0x%lX )\n";
static char text_crunch_notcrunched[24] CCM1Q_DATA_AT(004a4c68) = "crunch - notcrunched";
static char text_bad_non_register_return[24] CCM1Q_DATA_AT(004a4c80) = "bad non-register return";
static char text_bad_non_register_return_value[32] CCM1Q_DATA_AT(004a4c98) = "bad non-register return value";
static char text_crunch_no_barg[20] CCM1Q_DATA_AT(004a4cb8) = "crunch - no barg";
static char text_stk_s[12] CCM1Q_DATA_AT(004a4ccc) = "\t.STK\t-%s\n";
static char text_eqmark_found_in_tree[24] CCM1Q_DATA_AT(004a4cd8) = "EQMARK found in tree";
static char str_empty_selected_jump[4] CCM1Q_DATA_AT(004a4cf0) = {0};
static char str_empty_inverted_jump[4] CCM1Q_DATA_AT(004a4cf4) = {0};
static char str_empty_second_operand_jump[4] CCM1Q_DATA_AT(004a4cf8) = {0};
static char str_empty_always_jump[4] CCM1Q_DATA_AT(004a4cfc) = {0};
static char str_empty_inverted_jump_2[4] CCM1Q_DATA_AT(004a4d00) = {0};
static char str_empty_join_jump[4] CCM1Q_DATA_AT(004a4d04) = {0};
static char text_crunch_d[12] CCM1Q_DATA_AT(004a4d08) = "crunch: %d";
static char text_crunch[8] CCM1Q_DATA_AT(004a4d14) = "crunch";
static char text_ctor_initializer_valid_only_for_c[44] CCM1Q_DATA_AT(004a4d1c) = "ctor-initializer valid only for constructor";
static char text_identifier_expected[20] CCM1Q_DATA_AT(004a4d48) = "identifier expected";
static char text_undefined_member_base_s[28] CCM1Q_DATA_AT(004a4d5c) = "undefined member/base '%s'";
static char text_member_base_initializer_s_is_a[44] CCM1Q_DATA_AT(004a4d78) = "member/base initializer '%s' is ambiguous";
static char text_invalid_member_s_for_initiali[36] CCM1Q_DATA_AT(004a4da4) = "invalid member '%s' for initializer";
static char text_invalid_base_class_s_for_init[40] CCM1Q_DATA_AT(004a4dc8) = "invalid base class '%s' for initializer";
static char text_too_many_arguments_for_member_in[44] CCM1Q_DATA_AT(004a4df0) = "too many arguments for member initializer";
static char text_temporary_needed_to_initialize_m[44] CCM1Q_DATA_AT(004a4e1c) = "temporary needed to initialize member '%s'";
static char text_ctinit[8] CCM1Q_DATA_AT(004a4e48) = "ctinit";
static char text_virtual_base_initializer_for_abs[52] CCM1Q_DATA_AT(004a4e50) = "virtual base initializer for abstract class '%s'";
static char text_ctinit_004a4e84[8] CCM1Q_DATA_AT(004a4e84) = "ctinit";
static char text_ctorbgn[8] CCM1Q_DATA_AT(004a4e8c) = "ctorbgn";
static char text_cannot_use_initializer_with_a[40] CCM1Q_DATA_AT(004a4e94) = "cannot use () initializer with array";
static char text_constructor_conversion_ambiguity[44] CCM1Q_DATA_AT(004a4ebc) = "constructor/conversion ambiguity for '%s'";
static char text_no_constructor_defined_for_class[40] CCM1Q_DATA_AT(004a4ee8) = "no constructor defined for class '%s'";
static char text_no_copy_constructors_for_s_ac[56] CCM1Q_DATA_AT(004a4f10) = "no copy constructors for '%s' accept const arguments";
static char text_requires_constructor[24] CCM1Q_DATA_AT(004a4f48) = " requires constructor";
static char text_must_be_initialized[24] CCM1Q_DATA_AT(004a4f60) = " must be initialized";
static char text_virtual_base_s_s[20] CCM1Q_DATA_AT(004a4f78) = "virtual base '%s'%s";
static char text_base_class_s_s[20] CCM1Q_DATA_AT(004a4f8c) = "base class '%s'%s";
static char text_member_class_object_s_s[28] CCM1Q_DATA_AT(004a4fa0) = "member class object '%s'%s";
static char text_constructor_for_member_s_inac[44] CCM1Q_DATA_AT(004a4fbc) = "constructor for member '%s' inaccessible";
static char text_const_member_s_s[20] CCM1Q_DATA_AT(004a4fe8) = "const member '%s'%s";
static char text_reference_member_s_s[24] CCM1Q_DATA_AT(004a4ffc) = "reference member '%s'%s";
static char text_ctdsub[8] CCM1Q_DATA_AT(004a5014) = "ctdsub";
static char text_no_default_constructor_defined_f[48] CCM1Q_DATA_AT(004a501c) = "no default constructor defined for class '%s'";
static char text_assignment_operator[20] CCM1Q_DATA_AT(004a504c) = "assignment operator";
static char text_copy_constructor[20] CCM1Q_DATA_AT(004a5060) = "copy constructor";
static char text_can_t_generate_s_for_const_s[44] CCM1Q_DATA_AT(004a5074) = "can't generate %s for const '%s' objects";
static char text_assignment_operator_004a50a0[20] CCM1Q_DATA_AT(004a50a0) = "assignment operator";
static char text_copy_constructor_004a50b4[20] CCM1Q_DATA_AT(004a50b4) = "copy constructor";
static char text_can_t_generate_s_for_member_s[36] CCM1Q_DATA_AT(004a50c8) = "can't generate %s for member '%s'";
static char text_cpysub[8] CCM1Q_DATA_AT(004a50ec) = "cpysub";
static char text_cpysub_004a50f4[8] CCM1Q_DATA_AT(004a50f4) = "cpysub";
static char text_assignment_operator_004a50fc[20] CCM1Q_DATA_AT(004a50fc) = "assignment operator";
static char text_copy_constructor_004a5110[20] CCM1Q_DATA_AT(004a5110) = "copy constructor";
static char text_s_for_class_s_is_not_accessi[36] CCM1Q_DATA_AT(004a5124) = "%s for class '%s' is not accessible";
static char text_too_many_symbols[20] CCM1Q_DATA_AT(004a5148) = "too many symbols";
static char text_too_many_expression_nodes[28] CCM1Q_DATA_AT(004a515c) = "too many expression nodes";
static char text_too_many_type_parts[20] CCM1Q_DATA_AT(004a5178) = "too many type parts";
static char text_too_many_block_parts[24] CCM1Q_DATA_AT(004a518c) = "too many block parts";
static char text_too_many_function_pragmas[28] CCM1Q_DATA_AT(004a51a4) = "too many function pragmas";
static char text_too_many_action_parts[24] CCM1Q_DATA_AT(004a51c0) = "too many action parts";
static char text_too_many_preds[16] CCM1Q_DATA_AT(004a51d8) = "too many preds";
static char text_too_many_bvchunk[20] CCM1Q_DATA_AT(004a51e8) = "too many bvchunk";
static char text_too_many_loops[16] CCM1Q_DATA_AT(004a51fc) = "too many loops";
static char text_too_many_members[20] CCM1Q_DATA_AT(004a520c) = "too many members";
static char text_too_many_objects[20] CCM1Q_DATA_AT(004a5220) = "too many objects";
static char text_too_many_objrefs[20] CCM1Q_DATA_AT(004a5234) = "too many objrefs";
static char text_too_many_indexes[20] CCM1Q_DATA_AT(004a5248) = "too many indexes";
static char text_too_many_assigns[20] CCM1Q_DATA_AT(004a525c) = "too many assigns";
static char text_too_many_tail_merges[24] CCM1Q_DATA_AT(004a5270) = "too many tail merges";
static char text_not_followed_by_identifier[32] CCM1Q_DATA_AT(004a5288) = ":: not followed by identifier";
static char text_type_s_already_defined[32] CCM1Q_DATA_AT(004a52a8) = "type '%s' already defined";
static char text_cannot_instantiate_abstract_clas[40] CCM1Q_DATA_AT(004a52c8) = "cannot instantiate abstract class";
static char text_parameter_list_not_sufficiently_d[48] CCM1Q_DATA_AT(004a52f0) = "parameter list not sufficiently different";
static char text_function_differs_only_in_return_t[40] CCM1Q_DATA_AT(004a5320) = "function differs only in return type";
static char text_conversion_function_cannot_have_a[48] CCM1Q_DATA_AT(004a5348) = "conversion function cannot have arguments";
static char text_conversion_function_cannot_have_r[48] CCM1Q_DATA_AT(004a5378) = "conversion function cannot have return type";
static char text_maximum_number_of_class_qualifie[48] CCM1Q_DATA_AT(004a53a8) = "maximum number of class qualifiers exceeded";
static char text_illegal_use_of_auto_or_parameter[40] CCM1Q_DATA_AT(004a53d8) = "illegal use of auto or parameter '%s'";
static char byte_table_004a5400 CCM1Q_DATA_AT(004a5400) = 2;
static uint8_t alignment_004a5401[7] CCM1Q_DATA_AT(004a5401) = {0};
static const void * link_addresses_004a5408[2] CCM1Q_DATA_AT(004a5408) = { ref_data_004a5410_004a5410, ref_data_004a5414_004a5414 };
static uint8_t record_bytes_004a5410[8] CCM1Q_DATA_AT(004a5410) = { 0x43, 0x2b, 0x2b, 0x00, 0x43, 0x00, 0x00, 0x00 };
static char text_invalid_type_name_s_before[36] CCM1Q_DATA_AT(004a5418) = "invalid type name '%s' before ::";
static char text_constructor_destructor_must_be_f[40] CCM1Q_DATA_AT(004a543c) = "constructor/destructor must be function";
static char text_constructor_destructor_cannot_ha[48] CCM1Q_DATA_AT(004a5464) = "constructor/destructor cannot have return type";
static char text_illegal_use_of_complement_operat[36] CCM1Q_DATA_AT(004a5494) = "illegal use of complement operator";
static char text_undefined_member_s[24] CCM1Q_DATA_AT(004a54b8) = "undefined member '%s'";
static char text_this_1[8] CCM1Q_DATA_AT(004a54d0) = "this";
static char text_s_not_static_or_function_memb[36] CCM1Q_DATA_AT(004a54d8) = "'%s' not static or function member";
static char text_invalid_storage_class_for_member[44] CCM1Q_DATA_AT(004a54fc) = "invalid storage class for member definition";
static char text_static_members_can_be_defined_on[52] CCM1Q_DATA_AT(004a5528) = "static members can be defined only in global scope";
static char text_tag_not_found_for_typd[24] CCM1Q_DATA_AT(004a555c) = "tag not found for typd";
static char string_004a5574[4] CCM1Q_DATA_AT(004a5574) = "%";
static char text_operator_function_cannot_have_de[48] CCM1Q_DATA_AT(004a5578) = "operator function cannot have default arguments";
static char text_function_s_already_declared_w[48] CCM1Q_DATA_AT(004a55a8) = "function '%s' already declared with C linkage";
static char str_hidden_this_merge[8] CCM1Q_DATA_AT(004a55d8) = "this";
static char text_redefinition_of_default_argument[36] CCM1Q_DATA_AT(004a55e0) = "redefinition of default argument";
static char text_default_argument_not_at_end_of_l[36] CCM1Q_DATA_AT(004a5604) = "default argument not at end of list";
static char str_hidden_this_cleanup[8] CCM1Q_DATA_AT(004a5628) = "this";
static char text_member_reference_s_s_is_amb[40] CCM1Q_DATA_AT(004a5630) = "member reference '%s::%s' is ambiguous";
static char text_base_class_reference_s_s_is[44] CCM1Q_DATA_AT(004a5658) = "base class reference '%s::%s' is ambiguous";
static char text_missing[12] CCM1Q_DATA_AT(004a5684) = "missing '<'";
static char text_template_declarations_not_proces[40] CCM1Q_DATA_AT(004a5690) = "template declarations not processed yet";
static uint32_t cxx_simple_cast_token_count CCM1Q_DATA_AT(004a56b8) = 9;
static uint8_t alignment_004a56bc[4] CCM1Q_DATA_AT(004a56bc) = {0};
static char cxx_simple_cast_tokens CCM1Q_DATA_AT(004a56c0) = 0x45;
static char text_jnrsvw[15] CCM1Q_DATA_AT(004a56c1) = "JNRSVW^_";
static char cxx_simple_cast_type_kinds CCM1Q_DATA_AT(004a56d0) = 0x12;
static uint8_t record_bytes_004a56d1[15] CCM1Q_DATA_AT(004a56d1) = {
    0x07, 0x06, 0x14, 0x15, 0x13, 0x04, 0x24, 0x01, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
};
static char text_sincompatible_type_for_referenc[40] CCM1Q_DATA_AT(004a56e0) = "%sincompatible type for reference";
static char text_invalid_pointer_comparison[32] CCM1Q_DATA_AT(004a5708) = "invalid pointer comparison";
static char text_sincompatible_pointer_types[32] CCM1Q_DATA_AT(004a5728) = "%sincompatible pointer types";
static char text_invalid_member_pointer_compariso[40] CCM1Q_DATA_AT(004a5748) = "invalid member pointer comparison";
static char text_illegal_member_pointer_conversio[36] CCM1Q_DATA_AT(004a5770) = "illegal member pointer conversion";
static char text_cpythis[8] CCM1Q_DATA_AT(004a5794) = "cpythis";
static char text_init[8] CCM1Q_DATA_AT(004a579c) = "init:";
static char state_004a57a4[4] CCM1Q_DATA_AT(004a57a4) = {0};
static char state_004a57a8[4] CCM1Q_DATA_AT(004a57a8) = {0};
static char text_sconstructor_conversion_ambigui[44] CCM1Q_DATA_AT(004a57ac) = "%sconstructor/conversion ambiguity for '%s'";
static char state_004a57d8[4] CCM1Q_DATA_AT(004a57d8) = {0};
static char text_too_many_arguments_for_simple_ty[48] CCM1Q_DATA_AT(004a57dc) = "too many arguments for simple type conversion";
static char text_sincompatible_function_pointers[36] CCM1Q_DATA_AT(004a580c) = "%sincompatible function pointers";
static char text_cannot_resolve_cast_of_overloade[48] CCM1Q_DATA_AT(004a5830) = "cannot resolve cast of overloaded function '%s'";
static char text_cannot_convert_virtual_base_to_d[48] CCM1Q_DATA_AT(004a5860) = "cannot convert virtual base to derived class";
static char text_cxxcast_base[16] CCM1Q_DATA_AT(004a5890) = "cxxcast: base";
static char text_scannot_use_static_member_funct[44] CCM1Q_DATA_AT(004a58a0) = "%scannot use static member function address";
static char text_scannot_take_address_of_destruc[36] CCM1Q_DATA_AT(004a58cc) = "%scannot take address of destructor";
static char text_scannot_use_nonstatic_member_fu[48] CCM1Q_DATA_AT(004a58f0) = "%scannot use nonstatic member function address";
static char text_cxxfptr[8] CCM1Q_DATA_AT(004a5920) = "cxxfptr";
static char text_inappropriate_use_of_address_of_t[52] CCM1Q_DATA_AT(004a5928) = "inappropriate use of address of temporary object";
static char str_main_symbol[8] CCM1Q_DATA_AT(004a595c) = "main";
static char text_cannot_call_or_take_address_of[40] CCM1Q_DATA_AT(004a5964) = "cannot call or take address of 'main'";
static char text_cxaddr[8] CCM1Q_DATA_AT(004a598c) = "cxaddr";
static char text_returning_reference_to_temporary[36] CCM1Q_DATA_AT(004a5994) = "returning reference to temporary";
static char text_returning_reference_to_auto[28] CCM1Q_DATA_AT(004a59b8) = "returning reference to auto";
static char text_qualified_name_exceeds_255_chara[40] CCM1Q_DATA_AT(004a59d4) = "qualified name exceeds 255 characters";
static char str_qualified_friend_separator[4] CCM1Q_DATA_AT(004a59fc) = "::";
static char text_bldmcql_s[12] CCM1Q_DATA_AT(004a5a00) = "bldmcql: %s";
static char text_qualified_name_exceeds_255_chara_004a5a0c[40] CCM1Q_DATA_AT(004a5a0c) = "qualified name exceeds 255 characters";
static char str_class_scope_separator[4] CCM1Q_DATA_AT(004a5a34) = "::";
static char text_getibclacc[12] CCM1Q_DATA_AT(004a5a38) = "getibclacc";
static char str_hidden_this_parameter[8] CCM1Q_DATA_AT(004a5a44) = "this";
static char str_hidden_this_index[8] CCM1Q_DATA_AT(004a5a4c) = "this";
static char text_vlookup[8] CCM1Q_DATA_AT(004a5a54) = "vlookup";
static char text_this_6[8] CCM1Q_DATA_AT(004a5a5c) = "this";
static char text_this_7[12] CCM1Q_DATA_AT(004a5a64) = "this";
static char cxx_cast_start_tokens CCM1Q_DATA_AT(004a5a70) = 0x45;
static char text_jnrsvw_95_f_q_z_l[23] CCM1Q_DATA_AT(004a5a71) = "JNRSVW^_95F`qZ]L";
static char cxx_builtin_type_tokens CCM1Q_DATA_AT(004a5a88) = 0x45;
static char text_jnrsvw_004a5a89[15] CCM1Q_DATA_AT(004a5a89) = "JNRSVW^_";
static char cxx_noninitializer_prefix_tokens CCM1Q_DATA_AT(004a5a98) = 0x42;
static char text_q_flmst_tyz[15] CCM1Q_DATA_AT(004a5a99) = "qFLMstTYZ\\]~`";
static char text_rmvid[8] CCM1Q_DATA_AT(004a5aa8) = "rmvid";
static char text_vlget[8] CCM1Q_DATA_AT(004a5ab0) = "vlget";
static char text_vlput[8] CCM1Q_DATA_AT(004a5ab8) = "vlput";
static char text_vlspl[8] CCM1Q_DATA_AT(004a5ac0) = "vlspl";
static char text_ungetstok[12] CCM1Q_DATA_AT(004a5ac8) = "ungetstok";
static char text_addstok[12] CCM1Q_DATA_AT(004a5ad4) = "addstok";
static uint8_t unused_value_warning CCM1Q_DATA_AT(004a5ae0) = 0x14;
static uint8_t record_bytes_004a5ae1[43] CCM1Q_DATA_AT(004a5ae1) = {
    0x27, 0x25, 0x73, 0x27, 0x20, 0x69, 0x73, 0x20, 0x61, 0x73, 0x73, 0x69,
    0x67, 0x6e, 0x65, 0x64, 0x20, 0x61, 0x20, 0x76, 0x61, 0x6c, 0x75, 0x65,
    0x20, 0x74, 0x68, 0x61, 0x74, 0x20, 0x69, 0x73, 0x20, 0x6e, 0x6f, 0x74,
    0x20, 0x75, 0x73, 0x65, 0x64, 0x00, 0x00,
};
static char text_deadcode_removal[20] CCM1Q_DATA_AT(004a5b0c) = "deadcode removal: ";
static char newline_text[8] CCM1Q_DATA_AT(004a5b20) = "\n";
static char text_identifier_s_redefined[32] CCM1Q_DATA_AT(004a5b28) = "identifier '%s' redefined";
static char text_inconsistent_linkage_for_s[32] CCM1Q_DATA_AT(004a5b48) = "inconsistent linkage for '%s'";
static char text_inline_applies_only_to_functio[40] CCM1Q_DATA_AT(004a5b68) = "'inline' applies only to functions";
static char text_operator_applies_only_to_funct[40] CCM1Q_DATA_AT(004a5b90) = "'operator' applies only to functions";
static char text_member_s_redefined[24] CCM1Q_DATA_AT(004a5bb8) = "member '%s' redefined";
static char text_type_mismatch_on_s[24] CCM1Q_DATA_AT(004a5bd0) = "type mismatch on '%s'";
static char text_file_scope_identifiers_cannot_be[40] CCM1Q_DATA_AT(004a5be8) = "file scope identifiers cannot be auto";
static char text_register_storage_class_invalid[32] CCM1Q_DATA_AT(004a5c10) = "register storage class invalid";
static char text_global_register_not_defined_on_c[48] CCM1Q_DATA_AT(004a5c30) = "global register not defined on command line";
static char text_global_register_of_invalid_type[32] CCM1Q_DATA_AT(004a5c60) = "global register of invalid type";
static char text_cannot_declare_functions_in_data[48] CCM1Q_DATA_AT(004a5c80) = "cannot declare functions in data definition";
static char text_cannot_declare_one_function_insi[48] CCM1Q_DATA_AT(004a5cb0) = "cannot declare one function inside another";
static char text_using_previous_type_for_s[32] CCM1Q_DATA_AT(004a5ce0) = "using previous type for '%s'";
static char text_s_valid_only_inside_class[32] CCM1Q_DATA_AT(004a5d00) = "'%s' valid only inside class";
static char text_missing_initializer_for_const[40] CCM1Q_DATA_AT(004a5d20) = "missing initializer for const '%s'";
static char text_reference_must_be_initialized[32] CCM1Q_DATA_AT(004a5d48) = "reference must be initialized";
static char text_name_missing_for_declaration[32] CCM1Q_DATA_AT(004a5d68) = "name missing for declaration";
static char text_invalid_enum_value[20] CCM1Q_DATA_AT(004a5d88) = "invalid enum value";
static uint8_t state_004a5d9c CCM1Q_DATA_AT(004a5d9c) = 0;
static uint8_t alignment_004a5d9d[3] CCM1Q_DATA_AT(004a5d9d) = {0};
static char text_fcnargmrg_no_barg1[24] CCM1Q_DATA_AT(004a5da0) = "fcnargmrg - no barg1";
static char text_fcnargmrg_no_barg2[24] CCM1Q_DATA_AT(004a5db8) = "fcnargmrg - no barg2";
static char text_fcnargmrg_xxx_cbp[20] CCM1Q_DATA_AT(004a5dd0) = "fcnargmrg - xxxCBp";
static char text_fcnargmrg_bad_category[28] CCM1Q_DATA_AT(004a5de4) = "fcnargmrg - bad category";
static char text_fcnargtyp_no_barg1[24] CCM1Q_DATA_AT(004a5e00) = "fcnargtyp - no barg1";
static char text_fcnargtyp_no_barg2[24] CCM1Q_DATA_AT(004a5e18) = "fcnargtyp - no barg2";
static char text_fcnargtyp_xxx_cbp[20] CCM1Q_DATA_AT(004a5e30) = "fcnargtyp - xxxCBp";
static char text_fcnargtyp_bad_category[28] CCM1Q_DATA_AT(004a5e44) = "fcnargtyp - bad category";
static char text_virtual_004a5e60[8] CCM1Q_DATA_AT(004a5e60) = "virtual";
static char text_friend_004a5e68[8] CCM1Q_DATA_AT(004a5e68) = "friend";
static char text_templates_must_be_declared_globa[36] CCM1Q_DATA_AT(004a5e70) = "templates must be declared globally";
static char text_skipping_garbage[20] CCM1Q_DATA_AT(004a5e94) = "skipping garbage";
static char text_missing_explicit_argument_list[32] CCM1Q_DATA_AT(004a5ea8) = "missing explicit argument list";
static char text_extern_function_cannot_be_inl[40] CCM1Q_DATA_AT(004a5ec8) = "'extern' function cannot be 'inline'";
static char text_function_declared_both_extern_an[44] CCM1Q_DATA_AT(004a5ef0) = "function declared both extern and static";
static char text_local_static_function_declaratio[36] CCM1Q_DATA_AT(004a5f1c) = "local static function declaration";
static char text_initializer_invalid_for_extern[32] CCM1Q_DATA_AT(004a5f40) = "initializer invalid for extern";
static char text_invalid_type_declaration[28] CCM1Q_DATA_AT(004a5f60) = "invalid type declaration";
static char text_static_extern_must_apply_to_obje[36] CCM1Q_DATA_AT(004a5f7c) = "static/extern must apply to object";
static char text_cannot_use_initializer_with_a_004a5fa0[44] CCM1Q_DATA_AT(004a5fa0) = "cannot use () initializer with aggregate";
static char anonymous_name_a[4] CCM1Q_DATA_AT(004a5fcc) = {0};
static char anonymous_name_b[4] CCM1Q_DATA_AT(004a5fd0) = {0};
static char anonymous_name_c[4] CCM1Q_DATA_AT(004a5fd4) = {0};
static char text_invalid_enum_list[20] CCM1Q_DATA_AT(004a5fd8) = "invalid enum list";
static char text_enum_values_overflowed[24] CCM1Q_DATA_AT(004a5fec) = "enum values overflowed";
static char text_missing_enum_member_after_comma[36] CCM1Q_DATA_AT(004a6004) = "missing enum member after comma";
static char text_type_declaration_nested_too_deep[36] CCM1Q_DATA_AT(004a6028) = "type declaration nested too deep";
static char text_this_8[8] CCM1Q_DATA_AT(004a604c) = "this";
static char text_array_of_references_not_allowed[32] CCM1Q_DATA_AT(004a6054) = "array of references not allowed";
static char text_pointer_to_reference_not_allowed[36] CCM1Q_DATA_AT(004a6074) = "pointer to reference not allowed";
static char text_reference_to_reference_not_allow[36] CCM1Q_DATA_AT(004a6098) = "reference to reference not allowed";
static char text_functions_cannot_return_arrays[32] CCM1Q_DATA_AT(004a60bc) = "functions cannot return arrays";
static char text_functions_cannot_return_function[36] CCM1Q_DATA_AT(004a60dc) = "functions cannot return functions";
static char text_total_array_size_is_too_large[32] CCM1Q_DATA_AT(004a6100) = "total array size is too large";
static char text_arrays_of_functions_not_allowed[32] CCM1Q_DATA_AT(004a6120) = "arrays of functions not allowed";
static char text_this_9[8] CCM1Q_DATA_AT(004a6140) = "this";
static char state_004a6148[4] CCM1Q_DATA_AT(004a6148) = {0};
static char text_in_declarator_not_followed_by_i[44] CCM1Q_DATA_AT(004a614c) = "~ in declarator not followed by identifier";
static char text_identifier_s_not_followed_by[52] CCM1Q_DATA_AT(004a6178) = "identifier '%s' not followed by :: in declaration";
static char text_in_declarator_not_followed_by_i_004a61ac[44] CCM1Q_DATA_AT(004a61ac) = "~ in declarator not followed by identifier";
static char text_specified_tmptr_single_but_tmp_004a61d8[60] CCM1Q_DATA_AT(004a61d8) = "specified -Tmptr=single but -Tmptr=multiple needed for '%s'";
static char text_specified_tmptr_single_but_tmp_004a6214[60] CCM1Q_DATA_AT(004a6214) = "specified -Tmptr=single but -Tmptr=virtual needed for '%s'";
static char text_specified_tmptr_multiple_but_t_004a6250[64] CCM1Q_DATA_AT(004a6250) = "specified -Tmptr=multiple but -Tmptr=virtual needed for '%s'";
static char text_abstract_declarator_contains_s[36] CCM1Q_DATA_AT(004a6290) = "abstract declarator contains '%s'";
static char text_operator_not_valid_in_this_decla[40] CCM1Q_DATA_AT(004a62b4) = "operator not valid in this declarator";
static char text_dimension_must_be_integral[28] CCM1Q_DATA_AT(004a62dc) = "dimension must be integral";
static char text_dimension_must_be_integral_const[36] CCM1Q_DATA_AT(004a62f8) = "dimension must be integral constant";
static char text_dimension_must_be_positive_use_l[40] CCM1Q_DATA_AT(004a631c) = "dimension must be positive (use long)";
static char text_dimension_too_large[20] CCM1Q_DATA_AT(004a6344) = "dimension too large";
static char text_old_style_function_definition_is[44] CCM1Q_DATA_AT(004a6358) = "old-style function definition is obsolete";
static char text_old_style_function_definition_il[52] CCM1Q_DATA_AT(004a6384) = "old-style function definition illegal for members";
static char text_missing_identifier_in_declarator[36] CCM1Q_DATA_AT(004a63b8) = "missing identifier in declarator";
static char text_find_dfst[12] CCM1Q_DATA_AT(004a63dc) = "find_dfst";
static char text_invalid_global_register_request[32] CCM1Q_DATA_AT(004a63e8) = "invalid global register request";
static char text_system[12] CCM1Q_DATA_AT(004a6408) = "<system>";
static char text_starget_s_flags_s[24] CCM1Q_DATA_AT(004a6414) = "%starget=%s,flags=%s";
static char text_symlength_d[16] CCM1Q_DATA_AT(004a642c) = ",symlength=%d\n";
static char text_schar_d_short_d_int_d_long[56] CCM1Q_DATA_AT(004a643c) = "%schar=%d,short=%d,int=%d,long=%d,float=%d,double=%d\n";
static char text_sldouble_d_ptrd_d_ptrf_d_siz[52] CCM1Q_DATA_AT(004a6474) = "%sldouble=%d,ptrd=%d,ptrf=%d,sizeof=%d,cver=0x%x\n";
static char text_duplicate_expressions[24] CCM1Q_DATA_AT(004a64a8) = "Duplicate Expressions";
static char text_list_0[8] CCM1Q_DATA_AT(004a64c0) = "list=0\n";
static char text_build_dom_branch[24] CCM1Q_DATA_AT(004a64c8) = "build_dom_branch";
static char text_invalid_use_of_complement_operat[40] CCM1Q_DATA_AT(004a64e0) = "invalid use of complement operator";
static char text_destructor_name_mismatch[32] CCM1Q_DATA_AT(004a6508) = "destructor name mismatch";
static char text_member_expected_after[32] CCM1Q_DATA_AT(004a6528) = "member expected after ->";
static char text_erroneous_type_destructor_specif[36] CCM1Q_DATA_AT(004a6548) = "erroneous type destructor specifier";
static char text_cxxdstr[8] CCM1Q_DATA_AT(004a656c) = "cxxdstr";
static char text_uncltmp[8] CCM1Q_DATA_AT(004a6574) = "uncltmp";
static char text_dtsubo[8] CCM1Q_DATA_AT(004a657c) = "dtsubo";
static char text_dtdobj[8] CCM1Q_DATA_AT(004a6584) = "dtdobj";
static char text_hashen[8] CCM1Q_DATA_AT(004a658c) = "hashen";
static char text_is_opc[8] CCM1Q_DATA_AT(004a6594) = "is_opc";
static char text_eval_en_unknown_unary_op[28] CCM1Q_DATA_AT(004a659c) = "eval_en: unknown unary op";
static char text_eval_en_unknown_binary_op[32] CCM1Q_DATA_AT(004a65b8) = "eval_en: unknown binary op";
static char text_undeclared_symbol_s[24] CCM1Q_DATA_AT(004a65d8) = "undeclared symbol '%s'";
static char text_storage_class_invalid_in_type_na[40] CCM1Q_DATA_AT(004a65f0) = "storage class invalid in type name";
static char text_type_definition_not_allowed_in_t[48] CCM1Q_DATA_AT(004a6618) = "type definition not allowed in this context";
static char text_structure_should_precede_member[40] CCM1Q_DATA_AT(004a6648) = "structure should precede .member";
static char text_structure_pointer_should_precede[48] CCM1Q_DATA_AT(004a6670) = "structure pointer should precede ->member";
static char text_need_member_after_or[32] CCM1Q_DATA_AT(004a66a0) = "need member after . or ->";
static char text_s_has_no_member_s[24] CCM1Q_DATA_AT(004a66c0) = "%s has no member '%s'";
static char text_expected_function_to_left_of_par[48] CCM1Q_DATA_AT(004a66d8) = "expected function to left of parenthesis";
static char text_s_constant_invalid_or_overflow[40] CCM1Q_DATA_AT(004a6708) = "%s: constant invalid or overflowed";
static char text_invalid_use_of_de[32] CCM1Q_DATA_AT(004a6730) = "invalid use of 'defined'";
static char operator_table CCM1Q_DATA_AT(004a6750) = 0;
static char state_004a6751 CCM1Q_DATA_AT(004a6751) = 0;
static uint8_t record_bytes_004a6752[106] CCM1Q_DATA_AT(004a6752) = {
    0x0b, 0x58, 0x0b, 0x59, 0x0d, 0x48, 0x0d, 0x49, 0x09, 0x53, 0x07, 0x55,
    0x0e, 0x4a, 0x0e, 0x4b, 0x0e, 0x50, 0x08, 0x54, 0x02, 0x33, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0b, 0x5a, 0x0b, 0x5b,
    0x02, 0x34, 0x02, 0x35, 0x02, 0x45, 0x02, 0x47, 0x02, 0x36, 0x02, 0x37,
    0x02, 0x38, 0x02, 0x46, 0x0a, 0x56, 0x0a, 0x57, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x0c, 0x52, 0x0c, 0x51, 0x00, 0x00, 0x00, 0x00,
    0x06, 0x00, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x01, 0x31, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x02, 0x44, 0x02, 0x43, 0x0f, 0x00, 0x0f, 0x00, 0x00, 0x00,
};
static char text_this_illegal_outside_nonstatic[52] CCM1Q_DATA_AT(004a67bc) = "'this' illegal outside nonstatic member function";
static char text_primary_s[16] CCM1Q_DATA_AT(004a67f0) = "primary '%s'";
static char text_type_name_invalid_in_expression[32] CCM1Q_DATA_AT(004a6800) = "type name invalid in expression";
static char text_primary_d[12] CCM1Q_DATA_AT(004a6820) = "primary %d";
static char text_invalid_character_value[24] CCM1Q_DATA_AT(004a682c) = "invalid character value";
static char text_invalid_expression[20] CCM1Q_DATA_AT(004a6844) = "invalid expression";
static char text_cannot_take_the_address_of_a_cas[36] CCM1Q_DATA_AT(004a6858) = "cannot take the address of a cast";
static char text_sizeof_has_value_zero[24] CCM1Q_DATA_AT(004a687c) = "sizeof has value zero";
static char string_004a6894[4] CCM1Q_DATA_AT(004a6894) = "\077";
static char state_004a6898[8] CCM1Q_DATA_AT(004a6898) = {0};
static uint8_t unreachable_code_warning CCM1Q_DATA_AT(004a68a0) = 0x13;
static uint8_t record_bytes_004a68a1[31] CCM1Q_DATA_AT(004a68a1) = {
    0x75, 0x6e, 0x72, 0x65, 0x61, 0x63, 0x68, 0x61, 0x62, 0x6c, 0x65, 0x20,
    0x63, 0x6f, 0x64, 0x65, 0x20, 0x72, 0x65, 0x6d, 0x6f, 0x76, 0x65, 0x64,
    0x25, 0x73, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static char text_from_lines_lu_to_lu[24] CCM1Q_DATA_AT(004a68c0) = " from lines %lu to %lu";
static char text_starting_opt_fold[64] CCM1Q_DATA_AT(004a68d8) = "==============  starting opt_fold 0x%x, %d ================\n";
static char text_exact_line_unknown[24] CCM1Q_DATA_AT(004a6918) = ", exact line unknown";
static char text_fold_case_0_be_none[24] CCM1Q_DATA_AT(004a6930) = "fold: case 0 - be_none";
static char text_changes_d[16] CCM1Q_DATA_AT(004a6948) = "changes = %d\n";
static char text_ending_opt_fold[56] CCM1Q_DATA_AT(004a6958) = "===============  ending opt_fold  =================\n";
static char text_bad_block_exit[16] CCM1Q_DATA_AT(004a6990) = "bad block exit";
static char text_fold_constants_bad_aop[24] CCM1Q_DATA_AT(004a69a0) = "fold_constants, bad AOP";
static char text_folding_constant_0[24] CCM1Q_DATA_AT(004a69b8) = "Folding constant (0): ";
static char text_into[8] CCM1Q_DATA_AT(004a69d0) = " into ";
static char string_004a69d8[4] CCM1Q_DATA_AT(004a69d8) = "\n";
static char text_folding_constant[20] CCM1Q_DATA_AT(004a69dc) = "Folding constant: ";
static char text_into_004a69f0[8] CCM1Q_DATA_AT(004a69f0) = " into ";
static char string_004a69f8[4] CCM1Q_DATA_AT(004a69f8) = "\n";
static char text_rejecting_fold_exp_due_to_no_lv_i[52] CCM1Q_DATA_AT(004a69fc) = "Rejecting fold_exp due to no LV information. ian = ";
static char str_fold_use_newline[4] CCM1Q_DATA_AT(004a6a30) = "\n";
static char text_rejecting_fold_exp_due_to_variab[52] CCM1Q_DATA_AT(004a6a34) = "Rejecting fold_exp due to variable not being alive\n";
static char text_mismatch_at_var_index_d_v1_d_v[44] CCM1Q_DATA_AT(004a6a68) = "\tmismatch at var_index %d:  v1=%d  v2=%d\n";
static char text_fold_exp[12] CCM1Q_DATA_AT(004a6a94) = "fold_exp";
static char text_fold_exp_action[20] CCM1Q_DATA_AT(004a6aa0) = "Fold exp: action:";
static char string_004a6ab4[4] CCM1Q_DATA_AT(004a6ab4) = ", ";
static char text_into_004a6ab8[8] CCM1Q_DATA_AT(004a6ab8) = " into ";
static char string_004a6ac0[4] CCM1Q_DATA_AT(004a6ac0) = "\n";
static char text_fold_last[12] CCM1Q_DATA_AT(004a6ac4) = "fold_last";
static char text_fold_last_action[20] CCM1Q_DATA_AT(004a6ad0) = "Fold last: action:";
static char string_004a6ae4[4] CCM1Q_DATA_AT(004a6ae4) = ", ";
static char text_into_004a6ae8[8] CCM1Q_DATA_AT(004a6ae8) = " into ";
static char string_004a6af0[4] CCM1Q_DATA_AT(004a6af0) = "\n";
static char text_fold_complex_constant_en[28] CCM1Q_DATA_AT(004a6af4) = "fold complex: constant_en:";
static char string_004a6b10[4] CCM1Q_DATA_AT(004a6b10) = "\n";
static char text_fold_complex_en[20] CCM1Q_DATA_AT(004a6b14) = "fold complex: en:";
static char text_into_folden[16] CCM1Q_DATA_AT(004a6b28) = " into folden:";
static char string_004a6b38[4] CCM1Q_DATA_AT(004a6b38) = "\n";
static char text_is_fold_inter[16] CCM1Q_DATA_AT(004a6b3c) = "is_fold_inter\n";
static char text_fold_intermediate_en[24] CCM1Q_DATA_AT(004a6b4c) = "fold intermediate: en:";
static char text_into_folden_004a6b64[16] CCM1Q_DATA_AT(004a6b64) = " into folden:";
static char string_004a6b74[4] CCM1Q_DATA_AT(004a6b74) = "\n";
static uint8_t missing_return_warning CCM1Q_DATA_AT(004a6b78) = 0x10;
static uint8_t record_bytes_004a6b79[39] CCM1Q_DATA_AT(004a6b79) = {
    0x27, 0x25, 0x73, 0x27, 0x3a, 0x20, 0x6e, 0x6f, 0x20, 0x66, 0x69, 0x6e,
    0x61, 0x6c, 0x20, 0x72, 0x65, 0x74, 0x75, 0x72, 0x6e, 0x20, 0x73, 0x74,
    0x61, 0x74, 0x65, 0x6d, 0x65, 0x6e, 0x74, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
};
static char text_unused_symbol_s_in_function[40] CCM1Q_DATA_AT(004a6ba0) = "\tunused symbol '%s' in function '%s'";
static char text_unreachable_symbol_s_in_funct[48] CCM1Q_DATA_AT(004a6bc8) = "\tunreachable symbol '%s' in function '%s'";
static char text_goto_label_s_was_not_defined[32] CCM1Q_DATA_AT(004a6bf8) = "goto label '%s' was not defined";
static char text_dofunc_no_barg[20] CCM1Q_DATA_AT(004a6c18) = "dofunc - no barg";
static char text_interrupt_function_s_has_argu[40] CCM1Q_DATA_AT(004a6c2c) = "interrupt function '%s' has arguments";
static char text_interrupt_function_s_has_non[52] CCM1Q_DATA_AT(004a6c54) = "interrupt function '%s' has non-void return type";
static char text_equ[8] CCM1Q_DATA_AT(004a6c88) = "\tEQU\t";
static char text_dofunc_no_barg2[20] CCM1Q_DATA_AT(004a6c90) = "dofunc - no barg2";
static char prototype_exempt_name[8] CCM1Q_DATA_AT(004a6ca4) = "main";
static char text_definition[12] CCM1Q_DATA_AT(004a6cac) = "definition";
static char prototype_exempt_name_2[8] CCM1Q_DATA_AT(004a6cb8) = "main";
static char text_definition_004a6cc0[12] CCM1Q_DATA_AT(004a6cc0) = "definition";
static char text_function_definition_not_same_as_d[44] CCM1Q_DATA_AT(004a6ccc) = "function definition not same as declaration";
static char text_s_argument_names_required_in_fu[52] CCM1Q_DATA_AT(004a6cf8) = "%s argument names required in function definition";
static char text_dofunc_lsdtlist[20] CCM1Q_DATA_AT(004a6d2c) = "dofunc - lsdtlist";
static char text_parsing_function_s[24] CCM1Q_DATA_AT(004a6d40) = "Parsing Function %s()";
static char text_no_return_value_at_closing_brace[36] CCM1Q_DATA_AT(004a6d58) = "no return value at closing brace";
static char text_s_branch_folding[24] CCM1Q_DATA_AT(004a6d7c) = "\t%s() branch folding";
static char text_function_s[52] CCM1Q_DATA_AT(004a6d94) = "\n\n\n==============  Function %s() ================\n";
static char text_s_finding_objects[24] CCM1Q_DATA_AT(004a6dc8) = "\t%s() finding objects";
static char text_s_local_subexpressions[28] CCM1Q_DATA_AT(004a6de0) = "\t%s() local subexpressions";
static char text_s_lifetime_analysis[28] CCM1Q_DATA_AT(004a6dfc) = "\t%s() lifetime analysis\n";
static char text_s_scrubbing_expressions[28] CCM1Q_DATA_AT(004a6e18) = "\t%s() scrubbing expressions";
static char text_s_trying_frame_pointer_elimin[52] CCM1Q_DATA_AT(004a6e34) = "\t%s() trying frame pointer elimination (%d-bit)\n";
static char text_s_frame_pointer_elimination_n[48] CCM1Q_DATA_AT(004a6e68) = "\t%s() frame pointer elimination not possible\n";
static char text_s_early_code_forced_a_frame_p[44] CCM1Q_DATA_AT(004a6e98) = "\t%s() early code forced a frame pointer\n";
static char text_s_allocating_resources[28] CCM1Q_DATA_AT(004a6ec4) = "\t%s() allocating resources";
static char text_s_scrubbing_expressions_ii[32] CCM1Q_DATA_AT(004a6ee0) = "\t%s() scrubbing expressions II";
static char text_s_scrubbing_expressions_iii[32] CCM1Q_DATA_AT(004a6f00) = "\t%s() scrubbing expressions III";
static char text_s_generating_code[24] CCM1Q_DATA_AT(004a6f20) = "\t%s() generating code";
static char text_dofunc_dirty_stack[20] CCM1Q_DATA_AT(004a6f38) = "dofunc: dirty stack";
static char text_s_extending_lives[24] CCM1Q_DATA_AT(004a6f4c) = "\t%s() Extending lives";
static char text_s_removing_lives[24] CCM1Q_DATA_AT(004a6f64) = "\t%s() Removing lives";
static char text_s_shifting_registers[28] CCM1Q_DATA_AT(004a6f7c) = "\t%s() Shifting registers";
static char text_s_code_peepholer[24] CCM1Q_DATA_AT(004a6f98) = "\t%s() Code peepholer";
static char text_using_fp_and_notreg_inconsistent[40] CCM1Q_DATA_AT(004a6fb0) = "using_fp and notreg inconsistent - 1";
static char text_gen_cnvt_local[20] CCM1Q_DATA_AT(004a6fd8) = "gen - cnvt/local";
static char text_unknown_action_4[20] CCM1Q_DATA_AT(004a6fec) = "unknown action - 4";
static char text_gen_svstk_head[16] CCM1Q_DATA_AT(004a7000) = "gen: svstk_head";
static char text_using_fp_and_notreg_inconsistent_004a7010[40] CCM1Q_DATA_AT(004a7010) = "using_fp and notreg inconsistent - 2";
static char text_gen_unknown_action[20] CCM1Q_DATA_AT(004a7038) = "gen: unknown action";
static char text_gen_bad_exp2[16] CCM1Q_DATA_AT(004a704c) = "gen: bad exp2";
static char text_c_s_temp_d[28] CCM1Q_DATA_AT(004a705c) = "%c\t\t\t; %s <- (temp %d) = ";
static char text_loading[12] CCM1Q_DATA_AT(004a7078) = " (Loading)\n";
static char text_dead_s[20] CCM1Q_DATA_AT(004a7084) = "\t\t\t\t; dead <- %s\n";
static char text_unused_s[20] CCM1Q_DATA_AT(004a7098) = "\t\t\t\t; unused <- %s\n";
static char text_c_s_s[20] CCM1Q_DATA_AT(004a70ac) = "%c\t\t\t; %s <- %s\n";
static char text_s_s_s_s[24] CCM1Q_DATA_AT(004a70c0) = "\t\t\t\t; %s-%s%s <- %s\n";
static char text_s_s_s_s_004a70d8[20] CCM1Q_DATA_AT(004a70d8) = "\t\t\t\t; %s%s%s <- %s\n";
static char text_gen_bad_baat[16] CCM1Q_DATA_AT(004a70ec) = "gen - bad BAAT";
static char text_s_s_s_s_004a70fc[20] CCM1Q_DATA_AT(004a70fc) = "\t\t\t\t; %s%s%s <- %s\n";
static char text_c_s_s_004a7110[20] CCM1Q_DATA_AT(004a7110) = "%c\t\t\t; %s <- %s\n";
static char text_s_s_s_s_004a7124[20] CCM1Q_DATA_AT(004a7124) = "\t\t\t\t; %s%s%s <- %s\n";
static char byte_table_004a7138 CCM1Q_DATA_AT(004a7138) = 0x30;
static char a12345678[11] CCM1Q_DATA_AT(004a7139) = "12345678";
static char byte_table_004a7144 CCM1Q_DATA_AT(004a7144) = 0x30;
static char a12345678_0[11] CCM1Q_DATA_AT(004a7145) = "12345678";
static char text_gen_svstk_head_empty[24] CCM1Q_DATA_AT(004a7150) = "gen: svstk_head empty";
static char text_gen_bad_action[20] CCM1Q_DATA_AT(004a7168) = "gen - bad action";
static char text_using_fp_and_notreg_inconsistent_004a717c[40] CCM1Q_DATA_AT(004a717c) = "using_fp and notreg inconsistent - 3";
static char jump_comment_none[4] CCM1Q_DATA_AT(004a71a4) = {0};
static char folded_exit_comment_none[4] CCM1Q_DATA_AT(004a71a8) = {0};
static char branch_comment_none[4] CCM1Q_DATA_AT(004a71ac) = {0};
static char text_genblk_bad_br_type[24] CCM1Q_DATA_AT(004a71b0) = "genblk - bad br_type";
static char text_gen_bad_fold_closesym[24] CCM1Q_DATA_AT(004a71c8) = "gen - bad fold_closesym";
static char text_data_return_004a71e0[12] CCM1Q_DATA_AT(004a71e0) = "\t; return";
static char text_genblk_unused_fold_sn[24] CCM1Q_DATA_AT(004a71ec) = "genblk: unused fold_sn";
static char text_gen_stack_not_cleaned[24] CCM1Q_DATA_AT(004a7204) = "gen: stack not cleaned";
static char text_too_many_blocks[16] CCM1Q_DATA_AT(004a721c) = "too many blocks";
static char text_bad_blk_index[16] CCM1Q_DATA_AT(004a722c) = "bad blk index";
static char text_get_handle[12] CCM1Q_DATA_AT(004a723c) = "get_handle";
static char text_too_many_actions[20] CCM1Q_DATA_AT(004a7248) = "too many actions";
static char text_get_act_handle[16] CCM1Q_DATA_AT(004a725c) = "get_act_handle";
static char text_get_obj_handle[16] CCM1Q_DATA_AT(004a726c) = "get_obj_handle";
static char text_too_many_variables[20] CCM1Q_DATA_AT(004a727c) = "too many variables";
static char text_get_var_handle[16] CCM1Q_DATA_AT(004a7290) = "get_var_handle";
static char text_too_many_definitions_004a72a0[24] CCM1Q_DATA_AT(004a72a0) = "too many definitions";
static char text_get_def_handle[16] CCM1Q_DATA_AT(004a72b8) = "get_def_handle";
static char text_too_many_lifetimes[20] CCM1Q_DATA_AT(004a72c8) = "too many lifetimes";
static char text_get_life_handle[16] CCM1Q_DATA_AT(004a72dc) = "get_life_handle";
static char text_sym_to_objn[12] CCM1Q_DATA_AT(004a72ec) = "sym_to_objn";
static char text_invalid_static_initializer_004a72f8[32] CCM1Q_DATA_AT(004a72f8) = "invalid static initializer";
static char text_unknown_lower_dimension_of_array[40] CCM1Q_DATA_AT(004a7318) = "unknown lower dimension of array";
static char text_initstr_bckwrd[16] CCM1Q_DATA_AT(004a7340) = "initstr bckwrd";
static char text_invalid_type_for_initialization[32] CCM1Q_DATA_AT(004a7350) = "invalid type for initialization";
static char string_004a7370[4] CCM1Q_DATA_AT(004a7370) = "_";
static char string_004a7374[4] CCM1Q_DATA_AT(004a7374) = "+";
static char text_cannot_compute_initializer_at_co[44] CCM1Q_DATA_AT(004a7378) = "Cannot compute initializer at compile time";
static char text_initary[8] CCM1Q_DATA_AT(004a73a4) = "initary";
static char text_string_too_large_for_array[28] CCM1Q_DATA_AT(004a73ac) = "string too large for array";
static char text_array_initializer_truncated[28] CCM1Q_DATA_AT(004a73c8) = "array initializer truncated";
static char text_missing_around_array_initiali[36] CCM1Q_DATA_AT(004a73e4) = "missing {} around array initializer";
static char text_too_many_initializers[24] CCM1Q_DATA_AT(004a7408) = "too many initializers";
static char text_initstr[8] CCM1Q_DATA_AT(004a7420) = "initstr";
static char text_field_initializer_must_be_consta[36] CCM1Q_DATA_AT(004a7428) = "field initializer must be constant";
static char text_unknown_dimension_of_array_in_s[36] CCM1Q_DATA_AT(004a744c) = "unknown dimension of array in %s";
static char text_initstr_field[16] CCM1Q_DATA_AT(004a7470) = "initstr field";
static char str_member_layout_context[4] CCM1Q_DATA_AT(004a7480) = {0};
static char string_004a7484[4] CCM1Q_DATA_AT(004a7484) = "\077";
static char text_dofunc_no_barg_004a7488[20] CCM1Q_DATA_AT(004a7488) = "dofunc - no barg";
static uint8_t byte_table_004a749c CCM1Q_DATA_AT(004a749c) = 0x1a;
static uint8_t record_bytes_004a749d[31] CCM1Q_DATA_AT(004a749d) = {
    0x69, 0x6e, 0x63, 0x6f, 0x6e, 0x73, 0x69, 0x73, 0x74, 0x65, 0x6e, 0x74,
    0x20, 0x6c, 0x69, 0x6e, 0x6b, 0x61, 0x67, 0x65, 0x20, 0x66, 0x6f, 0x72,
    0x20, 0x27, 0x25, 0x73, 0x27, 0x00, 0x00,
};
static char text_dofunc_no_barg2_004a74bc[20] CCM1Q_DATA_AT(004a74bc) = "dofunc - no barg2";
static char text_main_2[8] CCM1Q_DATA_AT(004a74d0) = "main";
static char text_definition_004a74d8[12] CCM1Q_DATA_AT(004a74d8) = "definition";
static char text_main_3[8] CCM1Q_DATA_AT(004a74e4) = "main";
static char text_definition_004a74ec[12] CCM1Q_DATA_AT(004a74ec) = "definition";
static char text_function_definition_not_same_as_d_004a74f8[44] CCM1Q_DATA_AT(004a74f8) = "function definition not same as declaration";
static char text_function_called_before_defined_a[44] CCM1Q_DATA_AT(004a7524) = "function called before defined as inline";
static char text_illegal_reference_to_auto_variab[40] CCM1Q_DATA_AT(004a7550) = "illegal reference to auto variable '%s'";
static char text_no_return_value_at_closing_brace_004a7578[36] CCM1Q_DATA_AT(004a7578) = "no return value at closing brace";
static char text_cxxinlf[8] CCM1Q_DATA_AT(004a759c) = "cxxinlf";
static char text_cxxinlf_004a75a4[8] CCM1Q_DATA_AT(004a75a4) = "cxxinlf";
static uint8_t str_inline_used_before_definition CCM1Q_DATA_AT(004a75ac) = 0x1c;
static uint8_t record_bytes_004a75ad[47] CCM1Q_DATA_AT(004a75ad) = {
    0x69, 0x6e, 0x6c, 0x69, 0x6e, 0x65, 0x20, 0x66, 0x75, 0x6e, 0x63, 0x74,
    0x69, 0x6f, 0x6e, 0x20, 0x27, 0x25, 0x73, 0x27, 0x20, 0x75, 0x73, 0x65,
    0x64, 0x20, 0x62, 0x65, 0x66, 0x6f, 0x72, 0x65, 0x20, 0x64, 0x65, 0x66,
    0x69, 0x6e, 0x69, 0x74, 0x69, 0x6f, 0x6e, 0x00, 0x00, 0x00, 0x00,
};
static char text_cxxinlargs[12] CCM1Q_DATA_AT(004a75dc) = "cxxinlargs";
static char text_coding[8] CCM1Q_DATA_AT(004a75e8) = "coding";
static char text_load_wantpl_0x_l_x_en[24] CCM1Q_DATA_AT(004a75f0) = "load( wantpl=0x%lX, en=";
static char text_flags_0x_x[16] CCM1Q_DATA_AT(004a7608) = ", flags=0x%X )\n";
static char text_load_0x_x[12] CCM1Q_DATA_AT(004a7618) = "load 0x%X";
static char text_inst_aplist_0x_l_x_en[24] CCM1Q_DATA_AT(004a7624) = "inst( aplist=0x%lX, en=";
static char text_wantpl_0x_l_x_flags_0x_x[32] CCM1Q_DATA_AT(004a763c) = ", wantpl=0x%lX, flags=0x%X )\n";
static char text_inst_0[8] CCM1Q_DATA_AT(004a765c) = "inst 0";
static char text_inst_using_plate_0x_l_x_rbusy_0x[40] CCM1Q_DATA_AT(004a7664) = "inst: using plate 0x%lX rbusy=0x%lX\n";
static char text_inst_data[12] CCM1Q_DATA_AT(004a768c) = "inst data";
static char text_return_from_inst_en_0x[24] CCM1Q_DATA_AT(004a7698) = "return from inst (en=0x";
static char str_paren_colon_newline[4] CCM1Q_DATA_AT(004a76b0) = "):\n";
static char text_inst_no_match_and_not_crunched[52] CCM1Q_DATA_AT(004a76b4) = "inst: no match and not crunched, crunching late\n";
static char text_inst_notcrunched[20] CCM1Q_DATA_AT(004a76e8) = "inst - notcrunched";
static char text_inst_no_match_or_almost_match_f[40] CCM1Q_DATA_AT(004a76fc) = "inst: no match or almost match found\n";
static char text_inst_last_gasp_try_moving_to_me[40] CCM1Q_DATA_AT(004a7724) = "inst: last gasp try moving to memory\n";
static char str_empty_predecessors[4] CCM1Q_DATA_AT(004a774c) = {0};
static char text_finding_block_predecessors[32] CCM1Q_DATA_AT(004a7750) = "\t\tFinding Block Predecessors";
static char str_empty_depth_first[4] CCM1Q_DATA_AT(004a7770) = {0};
static char text_finding_depth_first_ordering[32] CCM1Q_DATA_AT(004a7774) = "\t\tFinding Depth-first Ordering";
static char str_empty_live_variables[4] CCM1Q_DATA_AT(004a7794) = {0};
static char text_live_variable_analysis_and_dead_c[48] CCM1Q_DATA_AT(004a7798) = "\t\tLive Variable Analysis and Dead Code Removal";
static char lv_iteration_mark[4] CCM1Q_DATA_AT(004a77c8) = ":";
static char no_deadcode_mark[4] CCM1Q_DATA_AT(004a77cc) = ".";
static char deadcode_mark[4] CCM1Q_DATA_AT(004a77d0) = ",";
static char percent_s_format[4] CCM1Q_DATA_AT(004a77d4) = "%s";
static char str_empty_reaching_definitions[4] CCM1Q_DATA_AT(004a77d8) = {0};
static char text_reaching_definitions_analysis[32] CCM1Q_DATA_AT(004a77dc) = "\t\tReaching Definitions Analysis";
static char str_empty_dominators[4] CCM1Q_DATA_AT(004a77fc) = {0};
static char text_finding_dominators[24] CCM1Q_DATA_AT(004a7800) = "\t\tFinding Dominators";
static char str_empty_loops[4] CCM1Q_DATA_AT(004a7818) = {0};
static char text_finding_loops[16] CCM1Q_DATA_AT(004a781c) = "\t\tFinding Loops";
static char str_empty_loop_invariants[4] CCM1Q_DATA_AT(004a782c) = {0};
static char text_finding_loop_invariants[28] CCM1Q_DATA_AT(004a7830) = "\t\tFinding Loop Invariants";
static char str_empty_indexed_actions[4] CCM1Q_DATA_AT(004a784c) = {0};
static char text_assigning_indexed_action_indexes[36] CCM1Q_DATA_AT(004a7850) = "\t\tAssigning indexed action indexes";
static char str_empty_variant_lifetimes[4] CCM1Q_DATA_AT(004a7874) = {0};
static char text_finding_variant_lifetimes[28] CCM1Q_DATA_AT(004a7878) = "\t\tFinding Variant Lifetimes";
static char str_empty_invariant_lifetimes[4] CCM1Q_DATA_AT(004a7894) = {0};
static char text_finding_invariant_lifetimes[32] CCM1Q_DATA_AT(004a7898) = "\t\tFinding Invariant Lifetimes";
static char text_find_inv_lives_yyy[24] CCM1Q_DATA_AT(004a78b8) = "find_inv_lives - YYY";
static char text_find_inv_lives_yyy_004a78d0[24] CCM1Q_DATA_AT(004a78d0) = "find_inv_lives - YYY";
static char text_add_acts[16] CCM1Q_DATA_AT(004a78e8) = "add_acts";
static uint8_t byte_table_004a78f8 CCM1Q_DATA_AT(004a78f8) = 0x14;
static uint8_t record_bytes_004a78f9[39] CCM1Q_DATA_AT(004a78f9) = {
    0x27, 0x25, 0x73, 0x27, 0x20, 0x6d, 0x61, 0x79, 0x20, 0x62, 0x65, 0x20,
    0x75, 0x73, 0x65, 0x64, 0x20, 0x62, 0x65, 0x66, 0x6f, 0x72, 0x65, 0x20,
    0x69, 0x6e, 0x69, 0x74, 0x69, 0x61, 0x6c, 0x69, 0x7a, 0x65, 0x64, 0x00,
    0x00, 0x00, 0x00,
};
static char text_find_vars_addflag[20] CCM1Q_DATA_AT(004a7920) = "find_vars - addflag";
static char text_set_objref_life[16] CCM1Q_DATA_AT(004a7934) = "set_objref_life";
static char text_uninitialized_intermediate_s[32] CCM1Q_DATA_AT(004a7944) = "uninitialized intermediate %s";
static char text_add_sclife_end[20] CCM1Q_DATA_AT(004a7964) = "add_sclife - end";
static char text_add_sclife[12] CCM1Q_DATA_AT(004a7978) = "add_sclife";
static char text_add_sclife_al_ll[20] CCM1Q_DATA_AT(004a7984) = "add_sclife - AL_LL";
static char text_ldl_1_lbl[16] CCM1Q_DATA_AT(004a7998) = "ldl-1 ==> lbl";
static char text_ldl_2_llb[16] CCM1Q_DATA_AT(004a79a8) = "ldl-2 ==> llb";
static char text_ldl_3_lll[16] CCM1Q_DATA_AT(004a79b8) = "ldl-3 ==> lll";
static char text_ldb_1_lbd[16] CCM1Q_DATA_AT(004a79c8) = "ldb-1 ==> lbd";
static char text_ldb_2_lld[16] CCM1Q_DATA_AT(004a79d8) = "ldb-2 ==> lld";
static char text_lde_1_lbd[16] CCM1Q_DATA_AT(004a79e8) = "lde-1 ==> lbd";
static char text_lde_2_lld[16] CCM1Q_DATA_AT(004a79f8) = "lde-2 ==> lld";
static char text_bbl_1_blb[16] CCM1Q_DATA_AT(004a7a08) = "bbl-1 ==> blb";
static char text_bbl_2_bll[16] CCM1Q_DATA_AT(004a7a18) = "bbl-2 ==> bll";
static char text_bbb_1_bld[16] CCM1Q_DATA_AT(004a7a28) = "bbb-1 ==> bld";
static char text_bbe_1_bld[16] CCM1Q_DATA_AT(004a7a38) = "bbe-1 ==> bld";
static char text_bdl_1_blb[16] CCM1Q_DATA_AT(004a7a48) = "bdl-1 ==> blb";
static char text_bdl_2_bll[16] CCM1Q_DATA_AT(004a7a58) = "bdl-2 ==> bll";
static char text_bdb_1_bld[16] CCM1Q_DATA_AT(004a7a68) = "bdb-1 ==> bld";
static char text_bde_1_bld[16] CCM1Q_DATA_AT(004a7a78) = "bde-1 ==> bld";
static char text_dbl_1_dlb[16] CCM1Q_DATA_AT(004a7a88) = "dbl-1 ==> dlb";
static char text_dbl_2_dll[16] CCM1Q_DATA_AT(004a7a98) = "dbl-2 ==> dll";
static char text_dbb_1_dld[16] CCM1Q_DATA_AT(004a7aa8) = "dbb-1 ==> dld";
static char text_dbe_1_dld[16] CCM1Q_DATA_AT(004a7ab8) = "dbe-1 ==> dld";
static char text_extend_lives[16] CCM1Q_DATA_AT(004a7ac8) = "extend_lives";
static char text_ld_variants_d_passes_d_cha[40] CCM1Q_DATA_AT(004a7ad8) = " (%ld variants, %d passes, %d changes)";
static char text_get_life_info_2[16] CCM1Q_DATA_AT(004a7b00) = "get_life_info-2";
static char text_get_life_info[16] CCM1Q_DATA_AT(004a7b10) = "get_life_info";
static char text_remove_life[12] CCM1Q_DATA_AT(004a7b20) = "remove_life";
static uint8_t storage_004a7b2c[4] CCM1Q_DATA_AT(004a7b2c) = {0};
static char text_data_20s_4d_s[16] CCM1Q_DATA_AT(004a7b30) = "%20s: %4d: %s\n";
static char text_remove_lives[16] CCM1Q_DATA_AT(004a7b40) = "remove_lives";
static char text_is_mem_exit[12] CCM1Q_DATA_AT(004a7b50) = "is_mem_exit";
static char text_is_mem_exit_2[16] CCM1Q_DATA_AT(004a7b5c) = "is_mem_exit-2";
static uint8_t asm_symbol_open CCM1Q_DATA_AT(004a7b6c) = 0x7b;
static uint8_t alignment_004a7b6d[3] CCM1Q_DATA_AT(004a7b6d) = {0};
static uint8_t asm_symbol_escape CCM1Q_DATA_AT(004a7b70) = 0x5c;
static uint8_t alignment_004a7b71[3] CCM1Q_DATA_AT(004a7b71) = {0};
static uint8_t asm_symbol_close CCM1Q_DATA_AT(004a7b74) = 0x7d;
static uint8_t alignment_004a7b75[3] CCM1Q_DATA_AT(004a7b75) = {0};
static uint8_t name_list_kept CCM1Q_DATA_AT(004a7b78) = 0;
static uint8_t alignment_004a7b79[3] CCM1Q_DATA_AT(004a7b79) = {0};
static uint32_t temporaries_count CCM1Q_DATA_AT(004a7b7c) = 0;
static char text_called[8] CCM1Q_DATA_AT(004a7b80) = "called";
static char text_calling[8] CCM1Q_DATA_AT(004a7b88) = "calling";
static char default_asm_symbol_delimiters[4] CCM1Q_DATA_AT(004a7b90) = "{}\\";
static char text_doreg[8] CCM1Q_DATA_AT(004a7b94) = "doreg";
static char state_004a7b9c[4] CCM1Q_DATA_AT(004a7b9c) = {0};
static char state_004a7ba0[4] CCM1Q_DATA_AT(004a7ba0) = {0};
static char byte_table_004a7ba4 CCM1Q_DATA_AT(004a7ba4) = 0x30;
static char a12345678_1[11] CCM1Q_DATA_AT(004a7ba5) = "12345678";
static char byte_table_004a7bb0 CCM1Q_DATA_AT(004a7bb0) = 0x30;
static char a12345678_2[11] CCM1Q_DATA_AT(004a7bb1) = "12345678";
static char byte_table_004a7bbc CCM1Q_DATA_AT(004a7bbc) = 0x30;
static char a12345678_3[11] CCM1Q_DATA_AT(004a7bbd) = "12345678";
static char byte_table_004a7bc8 CCM1Q_DATA_AT(004a7bc8) = 0x30;
static char a12345678_4[11] CCM1Q_DATA_AT(004a7bc9) = "12345678";
static char a0_3[4] CCM1Q_DATA_AT(004a7bd4) = "0\n";
static char a0_4[4] CCM1Q_DATA_AT(004a7bd8) = "]0\n";
static char text_missing_c[16] CCM1Q_DATA_AT(004a7bdc) = "missing '%c'";
static char text_frame_off[12] CCM1Q_DATA_AT(004a7bec) = "frame_off";
static char text_t_d[8] CCM1Q_DATA_AT(004a7bf8) = "_t_%d";
static char text_mkinter[8] CCM1Q_DATA_AT(004a7c00) = "mkinter";
static char text_loop_invariants[20] CCM1Q_DATA_AT(004a7c08) = "Loop Invariants:\n";
static char text_ran_out_of_loop_re[48] CCM1Q_DATA_AT(004a7c1c) = "\033ran out of loop resources for function '%s'";
static char text_scan_defs[12] CCM1Q_DATA_AT(004a7c4c) = "scan_defs";
static char text_scan_defs_2[12] CCM1Q_DATA_AT(004a7c58) = "scan_defs-2";
static char text_is_only_def[12] CCM1Q_DATA_AT(004a7c64) = "is_only_def";
static char text_is_only_def_2[16] CCM1Q_DATA_AT(004a7c70) = "is_only_def-2";
static char text_live_at_exit[16] CCM1Q_DATA_AT(004a7c80) = "live_at_exit";
static char text_lv_repair_block_seq_ld[28] CCM1Q_DATA_AT(004a7c90) = "LV_repair_block: seq: %ld\n";
static char text_lv_repair_block[16] CCM1Q_DATA_AT(004a7cac) = "lv_repair_block";
static char text_lv_repair_action_action[28] CCM1Q_DATA_AT(004a7cbc) = "LV_repair_action: action: ";
static char string_004a7cd8[4] CCM1Q_DATA_AT(004a7cd8) = "\n";
static char text_lv_repair_action[20] CCM1Q_DATA_AT(004a7cdc) = "lv_repair_action";
static char text_lv_solve_loop_pre_header_ld[32] CCM1Q_DATA_AT(004a7cf0) = "lv_solve_loop: pre-header: %ld\n";
static char text_pass_d_lv_an[60] CCM1Q_DATA_AT(004a7d10) = "\n\n****************\nPass %d - LV analysis\n****************\n";
static char text_group_ld_of_ld[20] CCM1Q_DATA_AT(004a7d4c) = "\nGroup %ld of %ld:\n";
static char text_in_out_def_use[60] CCM1Q_DATA_AT(004a7d60) = "\t                  IN          OUT         DEF         USE\n";
static char text_storage_004a7d9c[64] CCM1Q_DATA_AT(004a7d9c) = "\t               ========    ========    ========    ========\n";
static char text_block_4u_0x_08_x_0x_08_x_0x_08_x_0[48] CCM1Q_DATA_AT(004a7ddc) = "\tBlock %4u:  0x%08X  0x%08X  0x%08X  0x%08X\n";
static char text_action_li[72] CCM1Q_DATA_AT(004a7e0c) = "\n\n**********************\nAction Live Variable\n***********************\n";
static char text_group_ld_of_ld_004a7e54[20] CCM1Q_DATA_AT(004a7e54) = "\nGroup %ld of %ld:\n";
static char text_in_out_def_use_004a7e68[64] CCM1Q_DATA_AT(004a7e68) = "\t                   IN          OUT         DEF         USE\n";
static char text_storage_004a7ea8[64] CCM1Q_DATA_AT(004a7ea8) = "\t                ========    ========    ========    ========\n";
static char text_block_4u_0x_08_x_0x_08_x_0x_08_x_0_004a7ee8[56] CCM1Q_DATA_AT(004a7ee8) = "    Block %4u:       0x%08X  0x%08X  0x%08X  0x%08X\n";
static char text_action_4u_0x_08_x_0x_08_x_0x_08_x[48] CCM1Q_DATA_AT(004a7f20) = "\tAction %4u:  0x%08X  0x%08X  0x%08X  0x%08X\n";
static char text_remove_sides[16] CCM1Q_DATA_AT(004a7f50) = "remove_sides\n";
static char text_remove_sides_ecalli_agg[28] CCM1Q_DATA_AT(004a7f60) = "remove_sides: ECALLI agg";
static char text_remove_sides_ecalli_other[28] CCM1Q_DATA_AT(004a7f7c) = "remove_sides: ECALLI other";
static char text_remove_sides_unexpected_side[32] CCM1Q_DATA_AT(004a7f98) = "remove_sides unexpected side";
static char text_remove_sides_unknown_op[28] CCM1Q_DATA_AT(004a7fb8) = "remove_sides - unknown op";
static char text_split_calls_1[16] CCM1Q_DATA_AT(004a7fd4) = "split_calls 1";
static char text_split_calls_1_bad_action[28] CCM1Q_DATA_AT(004a7fe4) = "split_calls(1) - bad action";
static char text_split_calls_1_004a8000[16] CCM1Q_DATA_AT(004a8000) = "split_calls 1";
static char text_split_calls_1_bad_action_004a8010[28] CCM1Q_DATA_AT(004a8010) = "split_calls(1) - bad action";
static char text_split_calls[12] CCM1Q_DATA_AT(004a802c) = "split_calls";
static char text_split_calls_bad_action[28] CCM1Q_DATA_AT(004a8038) = "split_calls - bad action";
static char text_opt_recur_no_barg[20] CCM1Q_DATA_AT(004a8054) = "opt_recur - no barg";
static char text_uncastenum[16] CCM1Q_DATA_AT(004a8068) = "uncastenum";
static uint8_t cxx_member_function_pointer_address_type[8] CCM1Q_DATA_AT(004a8078) = { 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static uint32_t cxx_member_function_pointer_adjusted_type CCM1Q_DATA_AT(004a8080) = 0x0000000a;
static uint32_t state_004a8084 CCM1Q_DATA_AT(004a8084) = 0;
static uint8_t cxx_member_function_pointer_virtual_base_type[8] CCM1Q_DATA_AT(004a8088) = { 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static uint8_t cxx_member_data_pointer_offset_type[8] CCM1Q_DATA_AT(004a8090) = { 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static uint8_t cxx_member_data_pointer_virtual_base_type[8] CCM1Q_DATA_AT(004a8098) = { 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static char text_s_not_a_base_class_of_s[32] CCM1Q_DATA_AT(004a80a0) = "'%s' not a base class of '%s'";
static char text_no_object_for_member_s[32] CCM1Q_DATA_AT(004a80c0) = "no object for member '%s'";
static char text_sincompatible_type_for_member_p[40] CCM1Q_DATA_AT(004a80e0) = "%sincompatible type for member pointer";
static char text_member_pointer_must_follow_op[40] CCM1Q_DATA_AT(004a8108) = "member pointer must follow .* operator";
static char text_member_pointer_must_follow_o[40] CCM1Q_DATA_AT(004a8130) = "member pointer must follow ->* operator";
static char text_class_object_must_precede_ope[40] CCM1Q_DATA_AT(004a8158) = "class object must precede .* operator";
static char text_class_pointer_must_precede_o[40] CCM1Q_DATA_AT(004a8180) = "class pointer must precede ->* operator";
static char text_multiple_inheritance[24] CCM1Q_DATA_AT(004a81a8) = "multiple inheritance";
static char text_single_inheritance[24] CCM1Q_DATA_AT(004a81c0) = "single inheritance";
static char text_virtual_bases[16] CCM1Q_DATA_AT(004a81d8) = "virtual bases";
static uint8_t cxx_incomplete_member_hint_pending CCM1Q_DATA_AT(004a81e8) = 1;
static uint8_t alignment_004a81e9[3] CCM1Q_DATA_AT(004a81e9) = {0};
static char text_invalid_member_name_expression[32] CCM1Q_DATA_AT(004a81ec) = "invalid member name expression";
static char text_cxxfbcl[8] CCM1Q_DATA_AT(004a820c) = "cxxfbcl";
static char text_cxxmbcl[8] CCM1Q_DATA_AT(004a8214) = "cxxmbcl";
static char text_cannot_convert_member_pointer_of[56] CCM1Q_DATA_AT(004a821c) = "cannot convert member pointer of type '%s' to type '%s'";
static char text_sincompatible_function_pointers_004a8254[36] CCM1Q_DATA_AT(004a8254) = "%sincompatible function pointers";
static const void * cxx_member_pointer_field_names CCM1Q_DATA_AT(004a8278) = ref_a_faddr_004a8284;
static const void * link_addresses_004a827c[2] CCM1Q_DATA_AT(004a827c) = { ref_a_memoff_004a828c, ref_a_vbpoff_004a8294 };
static char text_faddr[8] CCM1Q_DATA_AT(004a8284) = "faddr";
static char text_memoff[8] CCM1Q_DATA_AT(004a828c) = "memoff";
static char text_vbpoff[8] CCM1Q_DATA_AT(004a8294) = "vbpoff";
static char text_specified_tmptr_single_but_tmp_004a829c[60] CCM1Q_DATA_AT(004a829c) = "specified -Tmptr=single but -Tmptr=virtual needed for '%s'";
static char text_specified_tmptr_single_but_tmp_004a82d8[60] CCM1Q_DATA_AT(004a82d8) = "specified -Tmptr=single but -Tmptr=multiple needed for '%s'";
static char text_specified_tmptr_multiple_but_t_004a8314[64] CCM1Q_DATA_AT(004a8314) = "specified -Tmptr=multiple but -Tmptr=virtual needed for '%s'";
static char text_pointer_to_member_of_incomplete_c[68] CCM1Q_DATA_AT(004a8354) = "Pointer to member of incomplete class '%s' when using -Tmptr=best";
static char text_try_using_tmptr_single_or_tmpt[68] CCM1Q_DATA_AT(004a8398) = "    Try using -Tmptr=single or -Tmptr=multiple or -Tmptr=virtual";
static char text_mptrthis[12] CCM1Q_DATA_AT(004a83dc) = "mptrthis";
static char text_mptrcast[12] CCM1Q_DATA_AT(004a83e8) = "mptrcast";
static char text_mptrinit[12] CCM1Q_DATA_AT(004a83f4) = "mptrinit";
static char text_cast_mptr[12] CCM1Q_DATA_AT(004a8400) = "_cast_mptr";
static char state_004a840c[4] CCM1Q_DATA_AT(004a840c) = {0};
static char state_004a8410[4] CCM1Q_DATA_AT(004a8410) = {0};
static char state_004a8414[4] CCM1Q_DATA_AT(004a8414) = {0};
static char text_member_pointer_conversion_not_im[48] CCM1Q_DATA_AT(004a8418) = "member pointer conversion not implemented yet";
static char text_mptrcon_1[12] CCM1Q_DATA_AT(004a8448) = "mptrcon - 1";
static char text_mptrcon[8] CCM1Q_DATA_AT(004a8454) = "mptrcon";
static char member_pointer_address_prefix[4] CCM1Q_DATA_AT(004a845c) = "_";
static char cxx_member_pointer_record_name[4] CCM1Q_DATA_AT(004a8460) = {0};
static char cxx_member_pointer_end_name[4] CCM1Q_DATA_AT(004a8464) = {0};
static uint32_t backend_context_register_mask CCM1Q_DATA_AT(004a8468) = 0;
static char text_modes_d[12] CCM1Q_DATA_AT(004a846c) = "modes %d";
static char text_move_invariant_bad_def_chunk[32] CCM1Q_DATA_AT(004a8478) = "move_invariant bad def_chunk";
static char text_move_invariant_bad_def[24] CCM1Q_DATA_AT(004a8498) = "move_invariant bad def";
static char text_move_invar_temp[16] CCM1Q_DATA_AT(004a84b0) = "move_invar_temp";
static char text_move_invar_temp_bad_def_chunk[32] CCM1Q_DATA_AT(004a84c0) = "move_invar_temp bad def_chunk";
static char text_move_invar_temp_bad_vndx[28] CCM1Q_DATA_AT(004a84e0) = "move_invar_temp bad vndx";
static char text_move_invar_temp_no_def[28] CCM1Q_DATA_AT(004a84fc) = "move_invar_temp - no def";
static uint8_t record_bytes_004a8518[8] CCM1Q_DATA_AT(004a8518) = { 0x01, 0x01, 0xfc, 0xff, 0x00, 0x00, 0x00, 0x00 };
static char text_operator_new[16] CCM1Q_DATA_AT(004a8520) = "operator new";
static char text_operator_delete[16] CCM1Q_DATA_AT(004a8530) = "operator delete";
static char cxx_operator_new_parameter_name[4] CCM1Q_DATA_AT(004a8540) = {0};
static char text_const_volatile_illegal_in_new_ty[36] CCM1Q_DATA_AT(004a8544) = "const/volatile illegal in new-type";
static char text_const_volatile_illegal_in_new_ty_004a8568[36] CCM1Q_DATA_AT(004a8568) = "const/volatile illegal in new-type";
static char text_new_initializer_invalid_for_arra[36] CCM1Q_DATA_AT(004a858c) = "new-initializer invalid for array";
static char text_invalid_object_for_allocation[32] CCM1Q_DATA_AT(004a85b0) = "invalid object for allocation";
static char text_placement_syntax_invalid_for_cla[44] CCM1Q_DATA_AT(004a85d0) = "placement syntax invalid for class array";
static char text_operand_for_delete_must_be_poi[40] CCM1Q_DATA_AT(004a85fc) = "operand for 'delete' must be pointer";
static char text_array_must_be_deleted_using_s[40] CCM1Q_DATA_AT(004a8624) = "array must be deleted using [] syntax";
static char text_pointer_to_const_cannot_be_delet[36] CCM1Q_DATA_AT(004a864c) = "pointer to const cannot be deleted";
static char text_cxxdelx[8] CCM1Q_DATA_AT(004a8670) = "cxxdelx";
static char text_newcall[8] CCM1Q_DATA_AT(004a8678) = "newcall";
static char state_004a8680[4] CCM1Q_DATA_AT(004a8680) = {0};
static char state_004a8684[4] CCM1Q_DATA_AT(004a8684) = {0};
static char state_004a8688[4] CCM1Q_DATA_AT(004a8688) = {0};
static char state_004a868c[4] CCM1Q_DATA_AT(004a868c) = {0};
static char state_004a8690[4] CCM1Q_DATA_AT(004a8690) = {0};
static char state_004a8694[4] CCM1Q_DATA_AT(004a8694) = {0};
static char text_vector_delete[16] CCM1Q_DATA_AT(004a8698) = "_vector_delete";
static char text_vector_new[12] CCM1Q_DATA_AT(004a86a8) = "_vector_new";
static char state_004a86b4[4] CCM1Q_DATA_AT(004a86b4) = {0};
static char state_004a86b8[4] CCM1Q_DATA_AT(004a86b8) = {0};
static char state_004a86bc[4] CCM1Q_DATA_AT(004a86bc) = {0};
static char state_004a86c0[4] CCM1Q_DATA_AT(004a86c0) = {0};
static char state_004a86c4[4] CCM1Q_DATA_AT(004a86c4) = {0};
static char text_vector_apply[16] CCM1Q_DATA_AT(004a86c8) = "_vector_apply";
static char cxx_descriptor_size_context[4] CCM1Q_DATA_AT(004a86d8) = {0};
static char state_004a86dc[4] CCM1Q_DATA_AT(004a86dc) = {0};
static char state_004a86e0[4] CCM1Q_DATA_AT(004a86e0) = {0};
static char state_004a86e4[4] CCM1Q_DATA_AT(004a86e4) = {0};
static char state_004a86e8[4] CCM1Q_DATA_AT(004a86e8) = {0};
static char text_free_objdef[12] CCM1Q_DATA_AT(004a86ec) = "free_objdef";
static char text_rfind_objects_bad_post_pre[32] CCM1Q_DATA_AT(004a86f8) = "rfind_objects - bad post-pre";
static char text_add_object_2[16] CCM1Q_DATA_AT(004a8718) = "add_object_2";
static char text_add_object_3[16] CCM1Q_DATA_AT(004a8728) = "add_object_3";
static char text_bad_asmt_type[16] CCM1Q_DATA_AT(004a8738) = "bad ASMT type";
static char text_find_obj_an[12] CCM1Q_DATA_AT(004a8748) = "find_obj_an";
static char text_find_obj_an_bad_action[28] CCM1Q_DATA_AT(004a8754) = "find_obj_an - bad action";
static char text_indexed_action_details_ian[32] CCM1Q_DATA_AT(004a8770) = "Indexed Action Details: ian=";
static char text_an_004a8790[8] CCM1Q_DATA_AT(004a8790) = ", an=";
static char string_004a8798[4] CCM1Q_DATA_AT(004a8798) = "\n";
static char text_typecode_ld_def_ld_idef_ld[44] CCM1Q_DATA_AT(004a879c) = "\tTypecode=%ld, def=%ld, idef=%ld, use=%ld\n";
static char text_objn_index_ld[16] CCM1Q_DATA_AT(004a87c8) = "\tObjn index=%ld";
static char text_def_ld_use_ld_use_def_ld[60] CCM1Q_DATA_AT(004a87d8) = ", def=%ld, use=%ld, use_def=%ld, def_use=%ld, invar_use=%ld";
static char text_def_index[16] CCM1Q_DATA_AT(004a8814) = ", def_index=";
static char state_004a8824[4] CCM1Q_DATA_AT(004a8824) = {0};
static char string_004a8828[4] CCM1Q_DATA_AT(004a8828) = ",";
static char text_s_ld[8] CCM1Q_DATA_AT(004a882c) = "%s%ld";
static char string_004a8834[4] CCM1Q_DATA_AT(004a8834) = "\n";
static char text_ambiguous_conversions_from_class[40] CCM1Q_DATA_AT(004a8838) = "ambiguous conversions from class '%s'";
static char text_operator_conversion_ambiguity_fo[48] CCM1Q_DATA_AT(004a8860) = "operator/conversion ambiguity for class '%s'";
static char text_invalid_operator_function_type[32] CCM1Q_DATA_AT(004a8890) = "invalid operator function type";
static char text_wrong_number_of_arguments_for_op[40] CCM1Q_DATA_AT(004a88b0) = "wrong number of arguments for operator";
static char text_conversion_operator_cannot_retur[44] CCM1Q_DATA_AT(004a88d8) = "conversion operator cannot return function";
static char text_member_operator_function_cannot_b[44] CCM1Q_DATA_AT(004a8904) = "member operator function cannot be 'static'";
static char text_class_argument_required_for_glob[44] CCM1Q_DATA_AT(004a8930) = "class argument required for global operator";
static char text_conversion_operator_must_be_memb[44] CCM1Q_DATA_AT(004a895c) = "conversion operator must be member function";
static char text_return_type_for_operator_new_mus[48] CCM1Q_DATA_AT(004a8988) = "return type for operator new must be 'void *'";
static char text_first_argument_to_operator_new_m[48] CCM1Q_DATA_AT(004a89b8) = "first argument to operator new must be integral";
static char text_return_type_for_operator_delete_m[48] CCM1Q_DATA_AT(004a89e8) = "return type for operator delete must be 'void'";
static char text_first_argument_to_operator_delet[52] CCM1Q_DATA_AT(004a8a18) = "first argument to operator delete must be 'void *'";
static char text_operator_delete_cannot_be_overlo[40] CCM1Q_DATA_AT(004a8a4c) = "operator delete cannot be overloaded";
static char text_operator_delete_takes_exactly_o[48] CCM1Q_DATA_AT(004a8a74) = "::operator delete takes exactly one argument";
static char text_second_argument_to_operator_dele[52] CCM1Q_DATA_AT(004a8aa4) = "second argument to operator delete must be integral";
static char text_operator_delete_can_have_at_most[48] CCM1Q_DATA_AT(004a8ad8) = "operator delete can have at most two arguments";
static char text_second_argument_for_operat[52] CCM1Q_DATA_AT(004a8b08) = "second argument for ++/-- operator must be 'int'";
static char text_s_must_be_member_function[32] CCM1Q_DATA_AT(004a8b3c) = "'%s' must be member function";
static char text_invalid_return_type_for_operato[40] CCM1Q_DATA_AT(004a8b5c) = "invalid return type for 'operator->'";
static char text_operator_004a8b84[12] CCM1Q_DATA_AT(004a8b84) = "operator\077";
static char text_s_must_be_member_function_004a8b90[32] CCM1Q_DATA_AT(004a8b90) = "'%s' must be member function";
static char text_docnvop[8] CCM1Q_DATA_AT(004a8bb0) = "docnvop";
static char str_cxx_operator_new[8] CCM1Q_DATA_AT(004a8bb8) = " new";
static char str_cxx_operator_delete[8] CCM1Q_DATA_AT(004a8bc0) = " delete";
static char str_cxx_operator_plus[4] CCM1Q_DATA_AT(004a8bc8) = "+";
static char str_cxx_operator_minus[4] CCM1Q_DATA_AT(004a8bcc) = "-";
static char str_cxx_operator_multiply[4] CCM1Q_DATA_AT(004a8bd0) = "*";
static char str_cxx_operator_divide[4] CCM1Q_DATA_AT(004a8bd4) = "/";
static char str_cxx_operator_remainder[4] CCM1Q_DATA_AT(004a8bd8) = "%";
static char str_cxx_operator_xor[4] CCM1Q_DATA_AT(004a8bdc) = "^";
static char str_cxx_operator_and[4] CCM1Q_DATA_AT(004a8be0) = "&";
static char str_cxx_operator_or[4] CCM1Q_DATA_AT(004a8be4) = "|";
static char str_cxx_operator_complement[4] CCM1Q_DATA_AT(004a8be8) = "~";
static char str_cxx_operator_logical_not[4] CCM1Q_DATA_AT(004a8bec) = "!";
static char str_cxx_operator_assign[4] CCM1Q_DATA_AT(004a8bf0) = "=";
static char str_cxx_operator_less_than[4] CCM1Q_DATA_AT(004a8bf4) = "<";
static char str_cxx_operator_greater_than[4] CCM1Q_DATA_AT(004a8bf8) = ">";
static char str_cxx_operator_add_assign[4] CCM1Q_DATA_AT(004a8bfc) = "+=";
static char str_cxx_operator_subtract_assign[4] CCM1Q_DATA_AT(004a8c00) = "-=";
static char str_cxx_operator_multiply_assign[4] CCM1Q_DATA_AT(004a8c04) = "*=";
static char str_cxx_operator_divide_assign[4] CCM1Q_DATA_AT(004a8c08) = "/=";
static char str_cxx_operator_remainder_assign[4] CCM1Q_DATA_AT(004a8c0c) = "%=";
static char str_cxx_operator_xor_assign[4] CCM1Q_DATA_AT(004a8c10) = "^=";
static char str_cxx_operator_and_assign[4] CCM1Q_DATA_AT(004a8c14) = "&=";
static char str_cxx_operator_or_assign[4] CCM1Q_DATA_AT(004a8c18) = "|=";
static char str_cxx_operator_left_shift[4] CCM1Q_DATA_AT(004a8c1c) = "<<";
static char str_cxx_operator_right_shift[4] CCM1Q_DATA_AT(004a8c20) = ">>";
static char str_cxx_operator_right_shift_assign[4] CCM1Q_DATA_AT(004a8c24) = ">>=";
static char str_cxx_operator_left_shift_assign[4] CCM1Q_DATA_AT(004a8c28) = "<<=";
static char str_cxx_operator_equal[4] CCM1Q_DATA_AT(004a8c2c) = "==";
static char str_cxx_operator_not_equal[4] CCM1Q_DATA_AT(004a8c30) = "!=";
static char str_cxx_operator_less_equal[4] CCM1Q_DATA_AT(004a8c34) = "<=";
static char str_cxx_operator_greater_equal[4] CCM1Q_DATA_AT(004a8c38) = ">=";
static char str_cxx_operator_logical_and[4] CCM1Q_DATA_AT(004a8c3c) = "&&";
static char str_cxx_operator_logical_or[4] CCM1Q_DATA_AT(004a8c40) = "||";
static char str_cxx_operator_increment[4] CCM1Q_DATA_AT(004a8c44) = "++";
static char str_cxx_operator_decrement[4] CCM1Q_DATA_AT(004a8c48) = "--";
static char str_cxx_operator_comma[4] CCM1Q_DATA_AT(004a8c4c) = ",";
static char str_cxx_operator_arrow[4] CCM1Q_DATA_AT(004a8c50) = "->";
static char str_cxx_operator_arrow_star[4] CCM1Q_DATA_AT(004a8c54) = "->*";
static char str_cxx_operator_call[4] CCM1Q_DATA_AT(004a8c58) = "()";
static char str_cxx_operator_subscript[4] CCM1Q_DATA_AT(004a8c5c) = "[]";
static char str_cxx_operator_conversion_prefix[12] CCM1Q_DATA_AT(004a8c60) = "operator ";
static char text_opname[8] CCM1Q_DATA_AT(004a8c6c) = "opname";
static char str_cxx_operator_prefix[12] CCM1Q_DATA_AT(004a8c74) = "operator";
static char str_cxx_conversion_pointer[4] CCM1Q_DATA_AT(004a8c80) = "*";
static char str_cxx_conversion_pointer_owner_empty[4] CCM1Q_DATA_AT(004a8c84) = {0};
static char str_cxx_conversion_reference[4] CCM1Q_DATA_AT(004a8c88) = "&";
static char str_cxx_conversion_reference_owner_empty[4] CCM1Q_DATA_AT(004a8c8c) = {0};
static char str_cxx_conversion_member_pointer[4] CCM1Q_DATA_AT(004a8c90) = "::*";
static char str_cxx_conversion_array_group_open[4] CCM1Q_DATA_AT(004a8c94) = "(";
static char str_cxx_conversion_array_group_close[4] CCM1Q_DATA_AT(004a8c98) = ")";
static char str_cxx_conversion_function_group_open[4] CCM1Q_DATA_AT(004a8c9c) = "(";
static char str_cxx_conversion_function_group_close[4] CCM1Q_DATA_AT(004a8ca0) = ")";
static char str_cxx_conversion_member_prefix_separator[4] CCM1Q_DATA_AT(004a8ca4) = ":";
static char str_cxx_conversion_pointer_const[4] CCM1Q_DATA_AT(004a8ca8) = "c";
static char str_cxx_conversion_pointer_volatile[4] CCM1Q_DATA_AT(004a8cac) = "v";
static char str_cxx_conversion_parameter_separator[4] CCM1Q_DATA_AT(004a8cb0) = ",";
static char str_cxx_conversion_parameter_list_close[4] CCM1Q_DATA_AT(004a8cb4) = ")";

/* Built-in type spellings used by the C++ name encoder. */
static const char * cxx_base_type_spellings[9] CCM1Q_DATA_AT(004a8cb8) = {
    ref_string_004a8cdc_004a8cdc,
    ref_text_void_0_004a8ce0,
    ref_text_char_0_004a8ce8,
    ref_text_data_short_004a8cf0,
    ref_text_int_0_004a8cf8,
    ref_text_long_0_004a8cfc,
    ref_text_data_float_004a8d04,
    ref_text_data_double_004a8d0c,
    ref_text_long_double_004a8d14,
};
static uint8_t storage_004a8cdc[4] CCM1Q_DATA_AT(004a8cdc) = {0};
static char text_void_0[8] CCM1Q_DATA_AT(004a8ce0) = "void";
static char text_char_0[8] CCM1Q_DATA_AT(004a8ce8) = "char";
static char text_data_short_004a8cf0[8] CCM1Q_DATA_AT(004a8cf0) = "short";
static char text_int_0[4] CCM1Q_DATA_AT(004a8cf8) = "int";
static char text_long_0[8] CCM1Q_DATA_AT(004a8cfc) = "long";
static char text_data_float_004a8d04[8] CCM1Q_DATA_AT(004a8d04) = "float";
static char text_data_double_004a8d0c[8] CCM1Q_DATA_AT(004a8d0c) = "double";
static char text_long_double[12] CCM1Q_DATA_AT(004a8d14) = "long:double";
static char text_data_const_004a8d20[8] CCM1Q_DATA_AT(004a8d20) = "const:";
static char text_data_volatile_004a8d28[12] CCM1Q_DATA_AT(004a8d28) = "volatile:";
static char text_data_signed_004a8d34[8] CCM1Q_DATA_AT(004a8d34) = "signed:";
static char text_data_unsigned_004a8d3c[12] CCM1Q_DATA_AT(004a8d3c) = "unsigned:";
static char text_conversion_operator_name_exceeds[48] CCM1Q_DATA_AT(004a8d48) = "conversion operator name exceeds 255 characters";
static uint8_t storage_004a8d78[4] CCM1Q_DATA_AT(004a8d78) = {0};
static char string_004a8d7c[3] CCM1Q_DATA_AT(004a8d7c) = "$l";
static uint8_t record_bytes_004a8d7f[9] CCM1Q_DATA_AT(004a8d7f) = { 0x00, 0x24, 0x72, 0x00, 0x00, 0x24, 0x30, 0x00, 0x00 };
static char a0_s[5] CCM1Q_DATA_AT(004a8d88) = "$0:s";
static uint8_t storage_004a8d8d[3] CCM1Q_DATA_AT(004a8d8d) = {0};
static char text_l_z[8] CCM1Q_DATA_AT(004a8d90) = "($l:z)+";
static char text_l_z_004a8d98[8] CCM1Q_DATA_AT(004a8d98) = "-($l:z)";
static uint8_t record_bytes_004a8da0[606] CCM1Q_DATA_AT(004a8da0) = {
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
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x0a,
};
static uint8_t count_scratch_register CCM1Q_DATA_AT(004a8ffe) = 1;
static uint8_t record_bytes_004a8fff[167] CCM1Q_DATA_AT(004a8fff) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x0a, 0x02,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x0a, 0x03,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x0a, 0x04,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x0a, 0x05,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x0a, 0x06,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x0a, 0x07,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x0a,
};
static uint8_t index_scratch_register CCM1Q_DATA_AT(004a90a6) = 8;
static uint8_t record_bytes_004a90a7[377] CCM1Q_DATA_AT(004a90a7) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x0a, 0x09,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x0a, 0x0a,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x0a, 0x0b,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x0a, 0x0c,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x0a, 0x0d,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x0a, 0x0e,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x0a, 0x0f,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x0a, 0x10,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x0a, 0x11,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x0a, 0x12,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x0a, 0x13,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x0a, 0x14,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x0a, 0x15,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x0a, 0x16,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x0a, 0x17,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9220 CCM1Q_DATA_AT(004a9220) = ref_register_rule_d0_override_004a8fe0;
static uint8_t alignment_004a9224[4] CCM1Q_DATA_AT(004a9224) = {0};
static const void * link_address_004a9228 CCM1Q_DATA_AT(004a9228) = ref_count_scratch_rule_004a8ff8;
static uint8_t alignment_004a922c[4] CCM1Q_DATA_AT(004a922c) = {0};
static const void * link_addresses_004a9230[8] CCM1Q_DATA_AT(004a9230) = {
    ref_register_rule_d0_override_004a8fe0, ref_count_scratch_rule_004a8ff8, ref_data_004a9010_004a9010,
    ref_data_004a9028_004a9028, ref_data_004a9040_004a9040, ref_data_004a9058_004a9058,
    ref_data_004a9070_004a9070, ref_data_004a9088_004a9088,
};
static uint8_t storage_004a9250[8] CCM1Q_DATA_AT(004a9250) = {0};
static const void * link_addresses_004a9258[8] CCM1Q_DATA_AT(004a9258) = {
    ref_index_scratch_rule_004a90a0, ref_data_004a90b8_004a90b8, ref_data_004a90d0_004a90d0,
    ref_data_004a90e8_004a90e8, ref_data_004a9100_004a9100, ref_data_004a9118_004a9118,
    ref_data_004a9130_004a9130, ref_data_004a9148_004a9148,
};
static uint8_t alignment_004a9278[8] CCM1Q_DATA_AT(004a9278) = {0};
static const void * link_address_004a9280 CCM1Q_DATA_AT(004a9280) = ref_data_004a9160_004a9160;
static uint8_t alignment_004a9284[4] CCM1Q_DATA_AT(004a9284) = {0};
static const void * link_addresses_004a9288[8] CCM1Q_DATA_AT(004a9288) = {
    ref_data_004a9160_004a9160, ref_data_004a9178_004a9178, ref_data_004a9190_004a9190,
    ref_data_004a91a8_004a91a8, ref_data_004a91c0_004a91c0, ref_data_004a91d8_004a91d8,
    ref_data_004a91f0_004a91f0, ref_data_004a9208_004a9208,
};
static uint8_t alignment_004a92a8[8] CCM1Q_DATA_AT(004a92a8) = {0};
static uint8_t record_bytes_004a92b0[8] CCM1Q_DATA_AT(004a92b0) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a92b8 CCM1Q_DATA_AT(004a92b8) = ref_data_004a9230_004a9230;
static uint8_t alignment_004a92bc[4] CCM1Q_DATA_AT(004a92bc) = {0};
static const void * link_address_004a92c0 CCM1Q_DATA_AT(004a92c0) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a92c4[4] CCM1Q_DATA_AT(004a92c4) = {0};
static uint8_t record_bytes_004a92c8[8] CCM1Q_DATA_AT(004a92c8) = { 0x04, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a92d0 CCM1Q_DATA_AT(004a92d0) = ref_data_004a9230_004a9230;
static uint8_t alignment_004a92d4[4] CCM1Q_DATA_AT(004a92d4) = {0};
static const void * link_address_004a92d8 CCM1Q_DATA_AT(004a92d8) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a92dc[4] CCM1Q_DATA_AT(004a92dc) = {0};
static uint8_t record_bytes_004a92e0[8] CCM1Q_DATA_AT(004a92e0) = { 0x08, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a92e8 CCM1Q_DATA_AT(004a92e8) = ref_data_004a9230_004a9230;
static uint8_t alignment_004a92ec[4] CCM1Q_DATA_AT(004a92ec) = {0};
static const void * link_address_004a92f0 CCM1Q_DATA_AT(004a92f0) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a92f4[4] CCM1Q_DATA_AT(004a92f4) = {0};
static const void * link_address_004a92f8 CCM1Q_DATA_AT(004a92f8) = ref_data_004a92b0_004a92b0;
static uint8_t alignment_004a92fc[4] CCM1Q_DATA_AT(004a92fc) = {0};
static const void * link_address_004a9300 CCM1Q_DATA_AT(004a9300) = ref_data_004a92c8_004a92c8;
static uint8_t alignment_004a9304[4] CCM1Q_DATA_AT(004a9304) = {0};
static const void * link_address_004a9308 CCM1Q_DATA_AT(004a9308) = ref_data_004a92e0_004a92e0;
static uint8_t alignment_004a930c[4] CCM1Q_DATA_AT(004a930c) = {0};
static uint8_t record_bytes_004a9310[8] CCM1Q_DATA_AT(004a9310) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a9318 CCM1Q_DATA_AT(004a9318) = ref_data_004a9230_004a9230;
static uint8_t alignment_004a931c[4] CCM1Q_DATA_AT(004a931c) = {0};
static const void * link_address_004a9320 CCM1Q_DATA_AT(004a9320) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a9324[4] CCM1Q_DATA_AT(004a9324) = {0};
static uint8_t record_bytes_004a9328[8] CCM1Q_DATA_AT(004a9328) = { 0x10, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a9330 CCM1Q_DATA_AT(004a9330) = ref_data_004a9230_004a9230;
static uint8_t alignment_004a9334[4] CCM1Q_DATA_AT(004a9334) = {0};
static const void * link_address_004a9338 CCM1Q_DATA_AT(004a9338) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a933c[4] CCM1Q_DATA_AT(004a933c) = {0};
static uint8_t record_bytes_004a9340[8] CCM1Q_DATA_AT(004a9340) = { 0x20, 0x04, 0x10, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a9348 CCM1Q_DATA_AT(004a9348) = ref_data_004a9230_004a9230;
static uint8_t alignment_004a934c[4] CCM1Q_DATA_AT(004a934c) = {0};
static const void * link_address_004a9350 CCM1Q_DATA_AT(004a9350) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a9354[4] CCM1Q_DATA_AT(004a9354) = {0};
static const void * link_address_004a9358 CCM1Q_DATA_AT(004a9358) = ref_data_004a9310_004a9310;
static uint8_t alignment_004a935c[4] CCM1Q_DATA_AT(004a935c) = {0};
static const void * link_address_004a9360 CCM1Q_DATA_AT(004a9360) = ref_data_004a9328_004a9328;
static uint8_t alignment_004a9364[4] CCM1Q_DATA_AT(004a9364) = {0};
static const void * link_address_004a9368 CCM1Q_DATA_AT(004a9368) = ref_data_004a9340_004a9340;
static uint8_t alignment_004a936c[4] CCM1Q_DATA_AT(004a936c) = {0};
static uint8_t record_bytes_004a9370[8] CCM1Q_DATA_AT(004a9370) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a9378 CCM1Q_DATA_AT(004a9378) = ref_data_004a9230_004a9230;
static uint8_t alignment_004a937c[4] CCM1Q_DATA_AT(004a937c) = {0};
static const void * link_address_004a9380 CCM1Q_DATA_AT(004a9380) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a9384[4] CCM1Q_DATA_AT(004a9384) = {0};
static uint8_t record_bytes_004a9388[8] CCM1Q_DATA_AT(004a9388) = { 0x40, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a9390 CCM1Q_DATA_AT(004a9390) = ref_data_004a9230_004a9230;
static uint8_t alignment_004a9394[4] CCM1Q_DATA_AT(004a9394) = {0};
static const void * link_address_004a9398 CCM1Q_DATA_AT(004a9398) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a939c[4] CCM1Q_DATA_AT(004a939c) = {0};
static uint8_t record_bytes_004a93a0[8] CCM1Q_DATA_AT(004a93a0) = { 0x80, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a93a8 CCM1Q_DATA_AT(004a93a8) = ref_data_004a9230_004a9230;
static uint8_t alignment_004a93ac[4] CCM1Q_DATA_AT(004a93ac) = {0};
static const void * link_address_004a93b0 CCM1Q_DATA_AT(004a93b0) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a93b4[4] CCM1Q_DATA_AT(004a93b4) = {0};
static const void * link_address_004a93b8 CCM1Q_DATA_AT(004a93b8) = ref_data_004a9370_004a9370;
static uint8_t alignment_004a93bc[4] CCM1Q_DATA_AT(004a93bc) = {0};
static const void * link_address_004a93c0 CCM1Q_DATA_AT(004a93c0) = ref_data_004a9388_004a9388;
static uint8_t alignment_004a93c4[4] CCM1Q_DATA_AT(004a93c4) = {0};
static const void * link_address_004a93c8 CCM1Q_DATA_AT(004a93c8) = ref_data_004a93a0_004a93a0;
static uint8_t alignment_004a93cc[4] CCM1Q_DATA_AT(004a93cc) = {0};
static uint8_t record_bytes_004a93d0[8] CCM1Q_DATA_AT(004a93d0) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a93d8 CCM1Q_DATA_AT(004a93d8) = ref_data_004a9220_004a9220;
static uint8_t alignment_004a93dc[4] CCM1Q_DATA_AT(004a93dc) = {0};
static const void * link_address_004a93e0 CCM1Q_DATA_AT(004a93e0) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a93e4[4] CCM1Q_DATA_AT(004a93e4) = {0};
static uint8_t record_bytes_004a93e8[8] CCM1Q_DATA_AT(004a93e8) = { 0x54, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a93f0 CCM1Q_DATA_AT(004a93f0) = ref_data_004a9220_004a9220;
static uint8_t alignment_004a93f4[4] CCM1Q_DATA_AT(004a93f4) = {0};
static const void * link_address_004a93f8 CCM1Q_DATA_AT(004a93f8) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a93fc[4] CCM1Q_DATA_AT(004a93fc) = {0};
static uint8_t record_bytes_004a9400[8] CCM1Q_DATA_AT(004a9400) = { 0xa8, 0x0c, 0x30, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a9408 CCM1Q_DATA_AT(004a9408) = ref_data_004a9220_004a9220;
static uint8_t alignment_004a940c[4] CCM1Q_DATA_AT(004a940c) = {0};
static const void * link_address_004a9410 CCM1Q_DATA_AT(004a9410) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a9414[4] CCM1Q_DATA_AT(004a9414) = {0};
static uint8_t record_bytes_004a9418[8] CCM1Q_DATA_AT(004a9418) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a9420 CCM1Q_DATA_AT(004a9420) = ref_data_004a9220_004a9220;
static uint8_t alignment_004a9424[4] CCM1Q_DATA_AT(004a9424) = {0};
static const void * link_address_004a9428 CCM1Q_DATA_AT(004a9428) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a942c[4] CCM1Q_DATA_AT(004a942c) = {0};
static uint8_t record_bytes_004a9430[8] CCM1Q_DATA_AT(004a9430) = { 0x04, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a9438 CCM1Q_DATA_AT(004a9438) = ref_data_004a9220_004a9220;
static uint8_t alignment_004a943c[4] CCM1Q_DATA_AT(004a943c) = {0};
static const void * link_address_004a9440 CCM1Q_DATA_AT(004a9440) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a9444[4] CCM1Q_DATA_AT(004a9444) = {0};
static uint8_t record_bytes_004a9448[8] CCM1Q_DATA_AT(004a9448) = { 0x08, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a9450 CCM1Q_DATA_AT(004a9450) = ref_data_004a9220_004a9220;
static uint8_t alignment_004a9454[4] CCM1Q_DATA_AT(004a9454) = {0};
static const void * link_address_004a9458 CCM1Q_DATA_AT(004a9458) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a945c[4] CCM1Q_DATA_AT(004a945c) = {0};
static uint8_t record_bytes_004a9460[8] CCM1Q_DATA_AT(004a9460) = { 0x10, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a9468 CCM1Q_DATA_AT(004a9468) = ref_data_004a9220_004a9220;
static uint8_t alignment_004a946c[4] CCM1Q_DATA_AT(004a946c) = {0};
static const void * link_address_004a9470 CCM1Q_DATA_AT(004a9470) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a9474[4] CCM1Q_DATA_AT(004a9474) = {0};
static uint8_t record_bytes_004a9478[8] CCM1Q_DATA_AT(004a9478) = { 0x20, 0x04, 0x10, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a9480 CCM1Q_DATA_AT(004a9480) = ref_data_004a9220_004a9220;
static uint8_t alignment_004a9484[4] CCM1Q_DATA_AT(004a9484) = {0};
static const void * link_address_004a9488 CCM1Q_DATA_AT(004a9488) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a948c[4] CCM1Q_DATA_AT(004a948c) = {0};
static uint8_t record_bytes_004a9490[8] CCM1Q_DATA_AT(004a9490) = { 0x40, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a9498 CCM1Q_DATA_AT(004a9498) = ref_data_004a9220_004a9220;
static uint8_t alignment_004a949c[4] CCM1Q_DATA_AT(004a949c) = {0};
static const void * link_address_004a94a0 CCM1Q_DATA_AT(004a94a0) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a94a4[4] CCM1Q_DATA_AT(004a94a4) = {0};
static uint8_t record_bytes_004a94a8[8] CCM1Q_DATA_AT(004a94a8) = { 0x80, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a94b0 CCM1Q_DATA_AT(004a94b0) = ref_data_004a9220_004a9220;
static uint8_t alignment_004a94b4[4] CCM1Q_DATA_AT(004a94b4) = {0};
static const void * link_address_004a94b8 CCM1Q_DATA_AT(004a94b8) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a94bc[4] CCM1Q_DATA_AT(004a94bc) = {0};
static const void * link_address_004a94c0 CCM1Q_DATA_AT(004a94c0) = ref_data_004a93d0_004a93d0;
static uint8_t alignment_004a94c4[4] CCM1Q_DATA_AT(004a94c4) = {0};
static const void * link_address_004a94c8 CCM1Q_DATA_AT(004a94c8) = ref_data_004a93e8_004a93e8;
static uint8_t storage_004a94cc[4] CCM1Q_DATA_AT(004a94cc) = {0};
static const void * link_address_004a94d0 CCM1Q_DATA_AT(004a94d0) = ref_data_004a9400_004a9400;
static uint8_t alignment_004a94d4[4] CCM1Q_DATA_AT(004a94d4) = {0};
static const void * link_address_004a94d8 CCM1Q_DATA_AT(004a94d8) = ref_data_004a9418_004a9418;
static uint8_t alignment_004a94dc[4] CCM1Q_DATA_AT(004a94dc) = {0};
static const void * link_address_004a94e0 CCM1Q_DATA_AT(004a94e0) = ref_data_004a9430_004a9430;
static uint8_t alignment_004a94e4[4] CCM1Q_DATA_AT(004a94e4) = {0};
static const void * link_address_004a94e8 CCM1Q_DATA_AT(004a94e8) = ref_data_004a9448_004a9448;
static uint8_t alignment_004a94ec[4] CCM1Q_DATA_AT(004a94ec) = {0};
static const void * link_address_004a94f0 CCM1Q_DATA_AT(004a94f0) = ref_data_004a9460_004a9460;
static uint8_t alignment_004a94f4[4] CCM1Q_DATA_AT(004a94f4) = {0};
static const void * link_address_004a94f8 CCM1Q_DATA_AT(004a94f8) = ref_data_004a9478_004a9478;
static uint8_t alignment_004a94fc[4] CCM1Q_DATA_AT(004a94fc) = {0};
static const void * link_address_004a9500 CCM1Q_DATA_AT(004a9500) = ref_data_004a9490_004a9490;
static uint8_t alignment_004a9504[4] CCM1Q_DATA_AT(004a9504) = {0};
static const void * link_address_004a9508 CCM1Q_DATA_AT(004a9508) = ref_data_004a94a8_004a94a8;
static uint8_t alignment_004a950c[4] CCM1Q_DATA_AT(004a950c) = {0};
static uint8_t record_bytes_004a9510[8] CCM1Q_DATA_AT(004a9510) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a9518 CCM1Q_DATA_AT(004a9518) = ref_data_004a9228_004a9228;
static uint8_t alignment_004a951c[4] CCM1Q_DATA_AT(004a951c) = {0};
static const void * link_address_004a9520 CCM1Q_DATA_AT(004a9520) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a9524[4] CCM1Q_DATA_AT(004a9524) = {0};
static uint8_t record_bytes_004a9528[8] CCM1Q_DATA_AT(004a9528) = { 0x40, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a9530 CCM1Q_DATA_AT(004a9530) = ref_data_004a9228_004a9228;
static uint8_t alignment_004a9534[4] CCM1Q_DATA_AT(004a9534) = {0};
static const void * link_address_004a9538 CCM1Q_DATA_AT(004a9538) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a953c[4] CCM1Q_DATA_AT(004a953c) = {0};
static uint8_t record_bytes_004a9540[8] CCM1Q_DATA_AT(004a9540) = { 0x80, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a9548 CCM1Q_DATA_AT(004a9548) = ref_data_004a9228_004a9228;
static uint8_t alignment_004a954c[4] CCM1Q_DATA_AT(004a954c) = {0};
static const void * link_address_004a9550 CCM1Q_DATA_AT(004a9550) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a9554[4] CCM1Q_DATA_AT(004a9554) = {0};
static const void * link_address_004a9558 CCM1Q_DATA_AT(004a9558) = ref_data_004a9510_004a9510;
static uint8_t alignment_004a955c[4] CCM1Q_DATA_AT(004a955c) = {0};
static const void * link_address_004a9560 CCM1Q_DATA_AT(004a9560) = ref_data_004a9528_004a9528;
static uint8_t alignment_004a9564[4] CCM1Q_DATA_AT(004a9564) = {0};
static const void * link_address_004a9568 CCM1Q_DATA_AT(004a9568) = ref_data_004a9540_004a9540;
static uint8_t alignment_004a956c[4] CCM1Q_DATA_AT(004a956c) = {0};
static uint8_t record_bytes_004a9570[8] CCM1Q_DATA_AT(004a9570) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a9578 CCM1Q_DATA_AT(004a9578) = ref_data_004a9258_004a9258;
static uint8_t alignment_004a957c[4] CCM1Q_DATA_AT(004a957c) = {0};
static const void * link_address_004a9580 CCM1Q_DATA_AT(004a9580) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a9584[4] CCM1Q_DATA_AT(004a9584) = {0};
static uint8_t record_bytes_004a9588[8] CCM1Q_DATA_AT(004a9588) = { 0x10, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a9590 CCM1Q_DATA_AT(004a9590) = ref_data_004a9258_004a9258;
static uint8_t alignment_004a9594[4] CCM1Q_DATA_AT(004a9594) = {0};
static const void * link_address_004a9598 CCM1Q_DATA_AT(004a9598) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a959c[4] CCM1Q_DATA_AT(004a959c) = {0};
static const void * link_address_004a95a0 CCM1Q_DATA_AT(004a95a0) = ref_data_004a9570_004a9570;
static uint8_t alignment_004a95a4[4] CCM1Q_DATA_AT(004a95a4) = {0};
static uint8_t record_bytes_004a95a8[8] CCM1Q_DATA_AT(004a95a8) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a95b0 CCM1Q_DATA_AT(004a95b0) = ref_data_004a9258_004a9258;
static uint8_t alignment_004a95b4[4] CCM1Q_DATA_AT(004a95b4) = {0};
static const void * link_address_004a95b8 CCM1Q_DATA_AT(004a95b8) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a95bc[4] CCM1Q_DATA_AT(004a95bc) = {0};
static const void * link_address_004a95c0 CCM1Q_DATA_AT(004a95c0) = ref_data_004a95a8_004a95a8;
static uint8_t alignment_004a95c4[4] CCM1Q_DATA_AT(004a95c4) = {0};
static const void * link_addresses_004a95c8[2] CCM1Q_DATA_AT(004a95c8) = { ref_index_scratch_rule_004a90a0, ref_data_004a90b8_004a90b8 };
static uint8_t storage_004a95d0[8] CCM1Q_DATA_AT(004a95d0) = {0};
static const void * link_address_004a95d8 CCM1Q_DATA_AT(004a95d8) = ref_data_004a9130_004a9130;
static uint8_t alignment_004a95dc[4] CCM1Q_DATA_AT(004a95dc) = {0};
static const void * link_address_004a95e0 CCM1Q_DATA_AT(004a95e0) = ref_data_004a92b0_004a92b0;
static uint8_t alignment_004a95e4[4] CCM1Q_DATA_AT(004a95e4) = {0};
static const void * link_addresses_004a95e8[2] CCM1Q_DATA_AT(004a95e8) = { ref_data_004a9328_004a9328, ref_data_004a9588_004a9588 };
static uint8_t storage_004a95f0[8] CCM1Q_DATA_AT(004a95f0) = {0};
static const void * link_addresses_004a95f8[2] CCM1Q_DATA_AT(004a95f8) = { ref_data_004a9310_004a9310, ref_data_004a9570_004a9570 };
static uint8_t storage_004a9600[8] CCM1Q_DATA_AT(004a9600) = {0};
static const void * link_addresses_004a9608[2] CCM1Q_DATA_AT(004a9608) = { ref_data_004a9370_004a9370, ref_data_004a95a8_004a95a8 };
static uint8_t record_bytes_004a9610[16] CCM1Q_DATA_AT(004a9610) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00,
    0x00, 0x28, 0x00, 0x00,
};
static const void * link_address_004a9620 CCM1Q_DATA_AT(004a9620) = ref_data_004a9288_004a9288;
static uint8_t alignment_004a9624[4] CCM1Q_DATA_AT(004a9624) = {0};
static const void * link_address_004a9628 CCM1Q_DATA_AT(004a9628) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004a962c[12] CCM1Q_DATA_AT(004a962c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a9638 CCM1Q_DATA_AT(004a9638) = ref_data_004a9288_004a9288;
static uint8_t alignment_004a963c[4] CCM1Q_DATA_AT(004a963c) = {0};
static const void * link_address_004a9640 CCM1Q_DATA_AT(004a9640) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a9644[4] CCM1Q_DATA_AT(004a9644) = {0};
static const void * link_address_004a9648 CCM1Q_DATA_AT(004a9648) = ref_data_004a9618_004a9618;
static uint8_t alignment_004a964c[4] CCM1Q_DATA_AT(004a964c) = {0};
static const void * link_address_004a9650 CCM1Q_DATA_AT(004a9650) = ref_data_004a9630_004a9630;
static uint8_t alignment_004a9654[4] CCM1Q_DATA_AT(004a9654) = {0};
static const void * result_rule_override CCM1Q_DATA_AT(004a9658) = ref_data_004a90b8_004a90b8;
static uint8_t alignment_004a965c[4] CCM1Q_DATA_AT(004a965c) = {0};
static uint8_t record_bytes_004a9660[8] CCM1Q_DATA_AT(004a9660) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004a9668 CCM1Q_DATA_AT(004a9668) = ref_data_004a95e8_004a95e8;
static uint8_t alignment_004a966c[4] CCM1Q_DATA_AT(004a966c) = {0};
static const void * link_address_004a9670 CCM1Q_DATA_AT(004a9670) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a9674[4] CCM1Q_DATA_AT(004a9674) = {0};
static uint8_t record_bytes_004a9678[8] CCM1Q_DATA_AT(004a9678) = { 0x10, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004a9680 CCM1Q_DATA_AT(004a9680) = ref_data_004a95e8_004a95e8;
static uint8_t alignment_004a9684[4] CCM1Q_DATA_AT(004a9684) = {0};
static const void * link_address_004a9688 CCM1Q_DATA_AT(004a9688) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a968c[4] CCM1Q_DATA_AT(004a968c) = {0};
static const void * link_addresses_004a9690[2] CCM1Q_DATA_AT(004a9690) = { ref_data_004a9660_004a9660, ref_data_004a9678_004a9678 };
static uint8_t alignment_004a9698[8] CCM1Q_DATA_AT(004a9698) = {0};
static uint8_t record_bytes_004a96a0[16] CCM1Q_DATA_AT(004a96a0) = {
    0xc0, 0x08, 0x20, 0x00, 0x00, 0x0e, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a96b0 CCM1Q_DATA_AT(004a96b0) = ref_data_004a8d78_004a8d78;
static uint8_t alignment_004a96b4[4] CCM1Q_DATA_AT(004a96b4) = {0};
static uint8_t record_bytes_004a96b8[16] CCM1Q_DATA_AT(004a96b8) = {
    0xc0, 0x08, 0x20, 0x00, 0x00, 0x0e, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a96c8 CCM1Q_DATA_AT(004a96c8) = ref_data_004a8d78_004a8d78;
static uint8_t record_bytes_004a96cc[20] CCM1Q_DATA_AT(004a96cc) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0e, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a96e0 CCM1Q_DATA_AT(004a96e0) = ref_data_004a8d78_004a8d78;
static uint8_t record_bytes_004a96e4[20] CCM1Q_DATA_AT(004a96e4) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0e, 0x01, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a96f8 CCM1Q_DATA_AT(004a96f8) = ref_data_004a8d78_004a8d78;
static uint8_t record_bytes_004a96fc[20] CCM1Q_DATA_AT(004a96fc) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x0e, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9710 CCM1Q_DATA_AT(004a9710) = ref_data_004a8d78_004a8d78;
static uint8_t record_bytes_004a9714[20] CCM1Q_DATA_AT(004a9714) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x0e, 0x01, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9728 CCM1Q_DATA_AT(004a9728) = ref_data_004a8d78_004a8d78;
static uint8_t alignment_004a972c[4] CCM1Q_DATA_AT(004a972c) = {0};
static uint8_t record_bytes_004a9730[16] CCM1Q_DATA_AT(004a9730) = {
    0xf0, 0x0c, 0x30, 0x00, 0x00, 0x0e, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9740 CCM1Q_DATA_AT(004a9740) = ref_data_004a8d78_004a8d78;
static uint8_t alignment_004a9744[4] CCM1Q_DATA_AT(004a9744) = {0};
static uint8_t record_bytes_004a9748[16] CCM1Q_DATA_AT(004a9748) = {
    0xf0, 0x0c, 0x30, 0x00, 0x00, 0x0e, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9758 CCM1Q_DATA_AT(004a9758) = ref_data_004a8d78_004a8d78;
static uint8_t alignment_004a975c[4] CCM1Q_DATA_AT(004a975c) = {0};
static uint8_t record_bytes_004a9760[16] CCM1Q_DATA_AT(004a9760) = {
    0xf0, 0x0c, 0x30, 0x00, 0x00, 0x0e, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9770 CCM1Q_DATA_AT(004a9770) = ref_data_004a8d78_004a8d78;
static uint8_t alignment_004a9774[4] CCM1Q_DATA_AT(004a9774) = {0};
static const void * link_address_004a9778 CCM1Q_DATA_AT(004a9778) = ref_data_004a96a0_004a96a0;
static uint8_t alignment_004a977c[4] CCM1Q_DATA_AT(004a977c) = {0};
static const void * link_address_004a9780 CCM1Q_DATA_AT(004a9780) = ref_data_004a96b8_004a96b8;
static uint8_t alignment_004a9784[4] CCM1Q_DATA_AT(004a9784) = {0};
static const void * link_address_004a9788 CCM1Q_DATA_AT(004a9788) = ref_data_004a96d0_004a96d0;
static uint8_t alignment_004a978c[4] CCM1Q_DATA_AT(004a978c) = {0};
static const void * link_address_004a9790 CCM1Q_DATA_AT(004a9790) = ref_data_004a96e8_004a96e8;
static uint8_t storage_004a9794[4] CCM1Q_DATA_AT(004a9794) = {0};
static const void * link_address_004a9798 CCM1Q_DATA_AT(004a9798) = ref_data_004a9700_004a9700;
static uint8_t alignment_004a979c[4] CCM1Q_DATA_AT(004a979c) = {0};
static const void * link_address_004a97a0 CCM1Q_DATA_AT(004a97a0) = ref_data_004a9718_004a9718;
static uint8_t alignment_004a97a4[4] CCM1Q_DATA_AT(004a97a4) = {0};
static const void * link_address_004a97a8 CCM1Q_DATA_AT(004a97a8) = ref_data_004a9730_004a9730;
static uint8_t alignment_004a97ac[4] CCM1Q_DATA_AT(004a97ac) = {0};
static const void * link_address_004a97b0 CCM1Q_DATA_AT(004a97b0) = ref_data_004a9748_004a9748;
static uint8_t alignment_004a97b4[4] CCM1Q_DATA_AT(004a97b4) = {0};
static const void * link_address_004a97b8 CCM1Q_DATA_AT(004a97b8) = ref_data_004a9760_004a9760;
static uint8_t alignment_004a97bc[4] CCM1Q_DATA_AT(004a97bc) = {0};
static uint8_t record_bytes_004a97c0[16] CCM1Q_DATA_AT(004a97c0) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a97d0 CCM1Q_DATA_AT(004a97d0) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a97d4[4] CCM1Q_DATA_AT(004a97d4) = {0};
static uint8_t record_bytes_004a97d8[16] CCM1Q_DATA_AT(004a97d8) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a97e8 CCM1Q_DATA_AT(004a97e8) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a97ec[4] CCM1Q_DATA_AT(004a97ec) = {0};
static uint8_t record_bytes_004a97f0[16] CCM1Q_DATA_AT(004a97f0) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9800 CCM1Q_DATA_AT(004a9800) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a9804[4] CCM1Q_DATA_AT(004a9804) = {0};
static uint8_t record_bytes_004a9808[16] CCM1Q_DATA_AT(004a9808) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9818 CCM1Q_DATA_AT(004a9818) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a981c[4] CCM1Q_DATA_AT(004a981c) = {0};
static uint8_t record_bytes_004a9820[16] CCM1Q_DATA_AT(004a9820) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9830 CCM1Q_DATA_AT(004a9830) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a9834[4] CCM1Q_DATA_AT(004a9834) = {0};
static uint8_t record_bytes_004a9838[16] CCM1Q_DATA_AT(004a9838) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9848 CCM1Q_DATA_AT(004a9848) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a984c[4] CCM1Q_DATA_AT(004a984c) = {0};
static uint8_t record_bytes_004a9850[16] CCM1Q_DATA_AT(004a9850) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9860 CCM1Q_DATA_AT(004a9860) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a9864[4] CCM1Q_DATA_AT(004a9864) = {0};
static uint8_t record_bytes_004a9868[16] CCM1Q_DATA_AT(004a9868) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9878 CCM1Q_DATA_AT(004a9878) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a987c[4] CCM1Q_DATA_AT(004a987c) = {0};
static uint8_t record_bytes_004a9880[16] CCM1Q_DATA_AT(004a9880) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x09, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9890 CCM1Q_DATA_AT(004a9890) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a9894[4] CCM1Q_DATA_AT(004a9894) = {0};
static uint8_t record_bytes_004a9898[16] CCM1Q_DATA_AT(004a9898) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a98a8 CCM1Q_DATA_AT(004a98a8) = ref_a0_s_004a8d88;
static uint8_t alignment_004a98ac[4] CCM1Q_DATA_AT(004a98ac) = {0};
static uint8_t record_bytes_004a98b0[16] CCM1Q_DATA_AT(004a98b0) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x0b, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a98c0 CCM1Q_DATA_AT(004a98c0) = ref_a0_s_004a8d88;
static uint8_t alignment_004a98c4[4] CCM1Q_DATA_AT(004a98c4) = {0};
static uint8_t record_bytes_004a98c8[16] CCM1Q_DATA_AT(004a98c8) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a98d8 CCM1Q_DATA_AT(004a98d8) = ref_a0_s_004a8d88;
static uint8_t alignment_004a98dc[4] CCM1Q_DATA_AT(004a98dc) = {0};
static uint8_t record_bytes_004a98e0[16] CCM1Q_DATA_AT(004a98e0) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x0d, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a98f0 CCM1Q_DATA_AT(004a98f0) = ref_a0_s_004a8d88;
static uint8_t alignment_004a98f4[4] CCM1Q_DATA_AT(004a98f4) = {0};
static uint8_t record_bytes_004a98f8[16] CCM1Q_DATA_AT(004a98f8) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x0e, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9908 CCM1Q_DATA_AT(004a9908) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a990c[4] CCM1Q_DATA_AT(004a990c) = {0};
static uint8_t record_bytes_004a9910[16] CCM1Q_DATA_AT(004a9910) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x0f, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9920 CCM1Q_DATA_AT(004a9920) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a9924[4] CCM1Q_DATA_AT(004a9924) = {0};
static uint8_t record_bytes_004a9928[16] CCM1Q_DATA_AT(004a9928) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9938 CCM1Q_DATA_AT(004a9938) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a993c[4] CCM1Q_DATA_AT(004a993c) = {0};
static uint8_t record_bytes_004a9940[16] CCM1Q_DATA_AT(004a9940) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x11, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9950 CCM1Q_DATA_AT(004a9950) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a9954[4] CCM1Q_DATA_AT(004a9954) = {0};
static uint8_t record_bytes_004a9958[16] CCM1Q_DATA_AT(004a9958) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x12, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9968 CCM1Q_DATA_AT(004a9968) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a996c[4] CCM1Q_DATA_AT(004a996c) = {0};
static uint8_t record_bytes_004a9970[16] CCM1Q_DATA_AT(004a9970) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x13, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9980 CCM1Q_DATA_AT(004a9980) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a9984[4] CCM1Q_DATA_AT(004a9984) = {0};
static uint8_t record_bytes_004a9988[16] CCM1Q_DATA_AT(004a9988) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9998 CCM1Q_DATA_AT(004a9998) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a999c[4] CCM1Q_DATA_AT(004a999c) = {0};
static uint8_t record_bytes_004a99a0[16] CCM1Q_DATA_AT(004a99a0) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x15, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a99b0 CCM1Q_DATA_AT(004a99b0) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a99b4[4] CCM1Q_DATA_AT(004a99b4) = {0};
static uint8_t record_bytes_004a99b8[16] CCM1Q_DATA_AT(004a99b8) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x16, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a99c8 CCM1Q_DATA_AT(004a99c8) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a99cc[4] CCM1Q_DATA_AT(004a99cc) = {0};
static uint8_t record_bytes_004a99d0[16] CCM1Q_DATA_AT(004a99d0) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x31, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a99e0 CCM1Q_DATA_AT(004a99e0) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a99e4[4] CCM1Q_DATA_AT(004a99e4) = {0};
static uint8_t record_bytes_004a99e8[16] CCM1Q_DATA_AT(004a99e8) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x32, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a99f8 CCM1Q_DATA_AT(004a99f8) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a99fc[4] CCM1Q_DATA_AT(004a99fc) = {0};
static uint8_t record_bytes_004a9a00[16] CCM1Q_DATA_AT(004a9a00) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x33, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9a10 CCM1Q_DATA_AT(004a9a10) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a9a14[4] CCM1Q_DATA_AT(004a9a14) = {0};
static uint8_t record_bytes_004a9a18[16] CCM1Q_DATA_AT(004a9a18) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x17, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9a28 CCM1Q_DATA_AT(004a9a28) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a9a2c[4] CCM1Q_DATA_AT(004a9a2c) = {0};
static uint8_t record_bytes_004a9a30[16] CCM1Q_DATA_AT(004a9a30) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x18, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9a40 CCM1Q_DATA_AT(004a9a40) = ref_a0_s_004a8d88;
static uint8_t alignment_004a9a44[4] CCM1Q_DATA_AT(004a9a44) = {0};
static uint8_t record_bytes_004a9a48[16] CCM1Q_DATA_AT(004a9a48) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x19, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9a58 CCM1Q_DATA_AT(004a9a58) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a9a5c[4] CCM1Q_DATA_AT(004a9a5c) = {0};
static uint8_t record_bytes_004a9a60[16] CCM1Q_DATA_AT(004a9a60) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x1a, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9a70 CCM1Q_DATA_AT(004a9a70) = ref_data_004a8d84_004a8d84;
static uint8_t record_bytes_004a9a74[20] CCM1Q_DATA_AT(004a9a74) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x08, 0x1b, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9a88 CCM1Q_DATA_AT(004a9a88) = ref_data_004a8d84_004a8d84;
static uint8_t record_bytes_004a9a8c[20] CCM1Q_DATA_AT(004a9a8c) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x08, 0x1e, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9aa0 CCM1Q_DATA_AT(004a9aa0) = ref_data_004a8d84_004a8d84;
static uint8_t record_bytes_004a9aa4[20] CCM1Q_DATA_AT(004a9aa4) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x08, 0x1c, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9ab8 CCM1Q_DATA_AT(004a9ab8) = ref_data_004a8d84_004a8d84;
static uint8_t record_bytes_004a9abc[20] CCM1Q_DATA_AT(004a9abc) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x08, 0x1c, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9ad0 CCM1Q_DATA_AT(004a9ad0) = ref_a00_004ab56c;
static uint8_t record_bytes_004a9ad4[20] CCM1Q_DATA_AT(004a9ad4) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x08, 0x1d, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9ae8 CCM1Q_DATA_AT(004a9ae8) = ref_a0001_004ab574;
static uint8_t alignment_004a9aec[4] CCM1Q_DATA_AT(004a9aec) = {0};
static uint8_t record_bytes_004a9af0[16] CCM1Q_DATA_AT(004a9af0) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x1f, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9b00 CCM1Q_DATA_AT(004a9b00) = ref_data_004ab584_004ab584;
static uint8_t alignment_004a9b04[4] CCM1Q_DATA_AT(004a9b04) = {0};
static uint8_t record_bytes_004a9b08[16] CCM1Q_DATA_AT(004a9b08) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9b18 CCM1Q_DATA_AT(004a9b18) = ref_data_004ab588_004ab588;
static uint8_t alignment_004a9b1c[4] CCM1Q_DATA_AT(004a9b1c) = {0};
static uint8_t record_bytes_004a9b20[16] CCM1Q_DATA_AT(004a9b20) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x21, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9b30 CCM1Q_DATA_AT(004a9b30) = ref_data_004ab58c_004ab58c;
static uint8_t alignment_004a9b34[4] CCM1Q_DATA_AT(004a9b34) = {0};
static uint8_t record_bytes_004a9b38[16] CCM1Q_DATA_AT(004a9b38) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x22, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9b48 CCM1Q_DATA_AT(004a9b48) = ref_data_004ab590_004ab590;
static uint8_t alignment_004a9b4c[4] CCM1Q_DATA_AT(004a9b4c) = {0};
static uint8_t record_bytes_004a9b50[16] CCM1Q_DATA_AT(004a9b50) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x23, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9b60 CCM1Q_DATA_AT(004a9b60) = ref_data_004ab594_004ab594;
static uint8_t alignment_004a9b64[4] CCM1Q_DATA_AT(004a9b64) = {0};
static uint8_t record_bytes_004a9b68[16] CCM1Q_DATA_AT(004a9b68) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x24, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9b78 CCM1Q_DATA_AT(004a9b78) = ref_data_004ab598_004ab598;
static uint8_t alignment_004a9b7c[4] CCM1Q_DATA_AT(004a9b7c) = {0};
static uint8_t record_bytes_004a9b80[16] CCM1Q_DATA_AT(004a9b80) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x25, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9b90 CCM1Q_DATA_AT(004a9b90) = ref_data_004ab59c_004ab59c;
static uint8_t alignment_004a9b94[4] CCM1Q_DATA_AT(004a9b94) = {0};
static uint8_t record_bytes_004a9b98[16] CCM1Q_DATA_AT(004a9b98) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x26, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9ba8 CCM1Q_DATA_AT(004a9ba8) = ref_data_004ab5a0_004ab5a0;
static uint8_t alignment_004a9bac[4] CCM1Q_DATA_AT(004a9bac) = {0};
static uint8_t record_bytes_004a9bb0[16] CCM1Q_DATA_AT(004a9bb0) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x27, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9bc0 CCM1Q_DATA_AT(004a9bc0) = ref_data_004ab5a4_004ab5a4;
static uint8_t alignment_004a9bc4[4] CCM1Q_DATA_AT(004a9bc4) = {0};
static uint8_t record_bytes_004a9bc8[16] CCM1Q_DATA_AT(004a9bc8) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x28, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9bd8 CCM1Q_DATA_AT(004a9bd8) = ref_data_004ab5a8_004ab5a8;
static uint8_t alignment_004a9bdc[4] CCM1Q_DATA_AT(004a9bdc) = {0};
static uint8_t record_bytes_004a9be0[16] CCM1Q_DATA_AT(004a9be0) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x29, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9bf0 CCM1Q_DATA_AT(004a9bf0) = ref_data_004ab5ac_004ab5ac;
static uint8_t alignment_004a9bf4[4] CCM1Q_DATA_AT(004a9bf4) = {0};
static uint8_t record_bytes_004a9bf8[16] CCM1Q_DATA_AT(004a9bf8) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x2a, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9c08 CCM1Q_DATA_AT(004a9c08) = ref_data_004ab5b0_004ab5b0;
static uint8_t alignment_004a9c0c[4] CCM1Q_DATA_AT(004a9c0c) = {0};
static uint8_t record_bytes_004a9c10[16] CCM1Q_DATA_AT(004a9c10) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x2b, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9c20 CCM1Q_DATA_AT(004a9c20) = ref_data_004ab5b4_004ab5b4;
static uint8_t alignment_004a9c24[4] CCM1Q_DATA_AT(004a9c24) = {0};
static uint8_t record_bytes_004a9c28[16] CCM1Q_DATA_AT(004a9c28) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x2c, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9c38 CCM1Q_DATA_AT(004a9c38) = ref_data_004ab5b8_004ab5b8;
static uint8_t alignment_004a9c3c[4] CCM1Q_DATA_AT(004a9c3c) = {0};
static uint8_t record_bytes_004a9c40[16] CCM1Q_DATA_AT(004a9c40) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x2d, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9c50 CCM1Q_DATA_AT(004a9c50) = ref_data_004ab5bc_004ab5bc;
static uint8_t alignment_004a9c54[4] CCM1Q_DATA_AT(004a9c54) = {0};
static uint8_t record_bytes_004a9c58[16] CCM1Q_DATA_AT(004a9c58) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x2e, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9c68 CCM1Q_DATA_AT(004a9c68) = ref_data_004ab5c0_004ab5c0;
static uint8_t alignment_004a9c6c[4] CCM1Q_DATA_AT(004a9c6c) = {0};
static uint8_t record_bytes_004a9c70[16] CCM1Q_DATA_AT(004a9c70) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x2f, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9c80 CCM1Q_DATA_AT(004a9c80) = ref_data_004ab5c4_004ab5c4;
static uint8_t alignment_004a9c84[4] CCM1Q_DATA_AT(004a9c84) = {0};
static uint8_t record_bytes_004a9c88[16] CCM1Q_DATA_AT(004a9c88) = {
    0xfc, 0x0c, 0x30, 0x00, 0x00, 0x08, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9c98 CCM1Q_DATA_AT(004a9c98) = ref_data_004ab5c8_004ab5c8;
static uint8_t alignment_004a9c9c[4] CCM1Q_DATA_AT(004a9c9c) = {0};
static uint8_t record_bytes_004a9ca0[16] CCM1Q_DATA_AT(004a9ca0) = {
    0x10, 0x00, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9cb0 CCM1Q_DATA_AT(004a9cb0) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a9cb4[4] CCM1Q_DATA_AT(004a9cb4) = {0};
static const void * link_address_004a9cb8 CCM1Q_DATA_AT(004a9cb8) = ref_data_004a9ca0_004a9ca0;
static uint8_t alignment_004a9cbc[4] CCM1Q_DATA_AT(004a9cbc) = {0};
static uint8_t record_bytes_004a9cc0[8] CCM1Q_DATA_AT(004a9cc0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004a9cc8 CCM1Q_DATA_AT(004a9cc8) = ref_data_004a9cb8_004a9cb8;
static uint8_t alignment_004a9ccc[4] CCM1Q_DATA_AT(004a9ccc) = {0};
static const void * link_address_004a9cd0 CCM1Q_DATA_AT(004a9cd0) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004a9cd4[4] CCM1Q_DATA_AT(004a9cd4) = {0};
static uint8_t record_bytes_004a9cd8[16] CCM1Q_DATA_AT(004a9cd8) = {
    0xc0, 0x08, 0x20, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004a9ce8 CCM1Q_DATA_AT(004a9ce8) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004a9cec[4] CCM1Q_DATA_AT(004a9cec) = {0};
static const void * link_address_004a9cf0 CCM1Q_DATA_AT(004a9cf0) = ref_data_004a97c0_004a97c0;
static uint8_t alignment_004a9cf4[4] CCM1Q_DATA_AT(004a9cf4) = {0};
static const void * link_address_004a9cf8 CCM1Q_DATA_AT(004a9cf8) = ref_data_004a97d8_004a97d8;
static uint8_t alignment_004a9cfc[4] CCM1Q_DATA_AT(004a9cfc) = {0};
static const void * link_address_004a9d00 CCM1Q_DATA_AT(004a9d00) = ref_data_004a97f0_004a97f0;
static uint8_t alignment_004a9d04[4] CCM1Q_DATA_AT(004a9d04) = {0};
static const void * link_address_004a9d08 CCM1Q_DATA_AT(004a9d08) = ref_data_004a9808_004a9808;
static uint8_t alignment_004a9d0c[4] CCM1Q_DATA_AT(004a9d0c) = {0};
static const void * link_address_004a9d10 CCM1Q_DATA_AT(004a9d10) = ref_data_004a9820_004a9820;
static uint8_t alignment_004a9d14[4] CCM1Q_DATA_AT(004a9d14) = {0};
static const void * link_address_004a9d18 CCM1Q_DATA_AT(004a9d18) = ref_data_004a9838_004a9838;
static uint8_t alignment_004a9d1c[4] CCM1Q_DATA_AT(004a9d1c) = {0};
static const void * link_address_004a9d20 CCM1Q_DATA_AT(004a9d20) = ref_data_004a9850_004a9850;
static uint8_t alignment_004a9d24[4] CCM1Q_DATA_AT(004a9d24) = {0};
static const void * link_address_004a9d28 CCM1Q_DATA_AT(004a9d28) = ref_data_004a9868_004a9868;
static uint8_t alignment_004a9d2c[4] CCM1Q_DATA_AT(004a9d2c) = {0};
static const void * link_address_004a9d30 CCM1Q_DATA_AT(004a9d30) = ref_data_004a9880_004a9880;
static uint8_t alignment_004a9d34[4] CCM1Q_DATA_AT(004a9d34) = {0};
static const void * link_address_004a9d38 CCM1Q_DATA_AT(004a9d38) = ref_data_004a9898_004a9898;
static uint8_t alignment_004a9d3c[4] CCM1Q_DATA_AT(004a9d3c) = {0};
static const void * link_address_004a9d40 CCM1Q_DATA_AT(004a9d40) = ref_data_004a98b0_004a98b0;
static uint8_t alignment_004a9d44[4] CCM1Q_DATA_AT(004a9d44) = {0};
static const void * link_address_004a9d48 CCM1Q_DATA_AT(004a9d48) = ref_data_004a98c8_004a98c8;
static uint8_t alignment_004a9d4c[4] CCM1Q_DATA_AT(004a9d4c) = {0};
static const void * link_address_004a9d50 CCM1Q_DATA_AT(004a9d50) = ref_data_004a98e0_004a98e0;
static uint8_t alignment_004a9d54[4] CCM1Q_DATA_AT(004a9d54) = {0};
static const void * link_address_004a9d58 CCM1Q_DATA_AT(004a9d58) = ref_data_004a98f8_004a98f8;
static uint8_t alignment_004a9d5c[4] CCM1Q_DATA_AT(004a9d5c) = {0};
static const void * link_address_004a9d60 CCM1Q_DATA_AT(004a9d60) = ref_data_004a9910_004a9910;
static uint8_t alignment_004a9d64[4] CCM1Q_DATA_AT(004a9d64) = {0};
static const void * link_address_004a9d68 CCM1Q_DATA_AT(004a9d68) = ref_data_004a9928_004a9928;
static uint8_t alignment_004a9d6c[4] CCM1Q_DATA_AT(004a9d6c) = {0};
static const void * link_addresses_004a9d70[3] CCM1Q_DATA_AT(004a9d70) = { ref_data_004a9940_004a9940, ref_data_004a9ca0_004a9ca0, ref_data_004a9cc0_004a9cc0 };
static uint8_t alignment_004a9d7c[4] CCM1Q_DATA_AT(004a9d7c) = {0};
static const void * link_addresses_004a9d80[2] CCM1Q_DATA_AT(004a9d80) = { ref_data_004a9958_004a9958, ref_data_004a9cd8_004a9cd8 };
static uint8_t alignment_004a9d88[8] CCM1Q_DATA_AT(004a9d88) = {0};
static const void * link_address_004a9d90 CCM1Q_DATA_AT(004a9d90) = ref_data_004a9970_004a9970;
static uint8_t alignment_004a9d94[4] CCM1Q_DATA_AT(004a9d94) = {0};
static const void * link_address_004a9d98 CCM1Q_DATA_AT(004a9d98) = ref_data_004a9988_004a9988;
static uint8_t alignment_004a9d9c[4] CCM1Q_DATA_AT(004a9d9c) = {0};
static const void * link_addresses_004a9da0[3] CCM1Q_DATA_AT(004a9da0) = { ref_data_004a99a0_004a99a0, ref_data_004a9ca0_004a9ca0, ref_data_004a9cc0_004a9cc0 };
static uint8_t alignment_004a9dac[4] CCM1Q_DATA_AT(004a9dac) = {0};
static const void * link_addresses_004a9db0[3] CCM1Q_DATA_AT(004a9db0) = { ref_data_004a99b8_004a99b8, ref_data_004a9ca0_004a9ca0, ref_data_004a9cc0_004a9cc0 };
static uint8_t alignment_004a9dbc[4] CCM1Q_DATA_AT(004a9dbc) = {0};
static const void * link_address_004a9dc0 CCM1Q_DATA_AT(004a9dc0) = ref_data_004a99d0_004a99d0;
static uint8_t alignment_004a9dc4[4] CCM1Q_DATA_AT(004a9dc4) = {0};
static const void * link_address_004a9dc8 CCM1Q_DATA_AT(004a9dc8) = ref_data_004a99e8_004a99e8;
static uint8_t storage_004a9dcc[4] CCM1Q_DATA_AT(004a9dcc) = {0};
static const void * link_address_004a9dd0 CCM1Q_DATA_AT(004a9dd0) = ref_data_004a9a00_004a9a00;
static uint8_t alignment_004a9dd4[4] CCM1Q_DATA_AT(004a9dd4) = {0};
static const void * link_address_004a9dd8 CCM1Q_DATA_AT(004a9dd8) = ref_data_004a9a18_004a9a18;
static uint8_t alignment_004a9ddc[4] CCM1Q_DATA_AT(004a9ddc) = {0};
static const void * link_address_004a9de0 CCM1Q_DATA_AT(004a9de0) = ref_data_004a9a30_004a9a30;
static uint8_t alignment_004a9de4[4] CCM1Q_DATA_AT(004a9de4) = {0};
static const void * link_address_004a9de8 CCM1Q_DATA_AT(004a9de8) = ref_data_004a9a48_004a9a48;
static uint8_t alignment_004a9dec[4] CCM1Q_DATA_AT(004a9dec) = {0};
static const void * link_address_004a9df0 CCM1Q_DATA_AT(004a9df0) = ref_data_004a9a60_004a9a60;
static uint8_t alignment_004a9df4[4] CCM1Q_DATA_AT(004a9df4) = {0};
static const void * link_address_004a9df8 CCM1Q_DATA_AT(004a9df8) = ref_data_004a9a78_004a9a78;
static uint8_t alignment_004a9dfc[4] CCM1Q_DATA_AT(004a9dfc) = {0};
static const void * link_address_004a9e00 CCM1Q_DATA_AT(004a9e00) = ref_data_004a9a90_004a9a90;
static uint8_t alignment_004a9e04[4] CCM1Q_DATA_AT(004a9e04) = {0};
static const void * link_address_004a9e08 CCM1Q_DATA_AT(004a9e08) = ref_data_004a9aa8_004a9aa8;
static uint8_t alignment_004a9e0c[4] CCM1Q_DATA_AT(004a9e0c) = {0};
static const void * link_address_004a9e10 CCM1Q_DATA_AT(004a9e10) = ref_data_004a9ac0_004a9ac0;
static uint8_t alignment_004a9e14[4] CCM1Q_DATA_AT(004a9e14) = {0};
static const void * link_address_004a9e18 CCM1Q_DATA_AT(004a9e18) = ref_data_004a9ad8_004a9ad8;
static uint8_t alignment_004a9e1c[4] CCM1Q_DATA_AT(004a9e1c) = {0};
static const void * link_address_004a9e20 CCM1Q_DATA_AT(004a9e20) = ref_data_004a9af0_004a9af0;
static uint8_t alignment_004a9e24[4] CCM1Q_DATA_AT(004a9e24) = {0};
static const void * link_address_004a9e28 CCM1Q_DATA_AT(004a9e28) = ref_data_004a9b08_004a9b08;
static uint8_t alignment_004a9e2c[4] CCM1Q_DATA_AT(004a9e2c) = {0};
static const void * link_address_004a9e30 CCM1Q_DATA_AT(004a9e30) = ref_data_004a9b20_004a9b20;
static uint8_t alignment_004a9e34[4] CCM1Q_DATA_AT(004a9e34) = {0};
static const void * link_address_004a9e38 CCM1Q_DATA_AT(004a9e38) = ref_data_004a9b38_004a9b38;
static uint8_t alignment_004a9e3c[4] CCM1Q_DATA_AT(004a9e3c) = {0};
static const void * link_address_004a9e40 CCM1Q_DATA_AT(004a9e40) = ref_data_004a9b50_004a9b50;
static uint8_t alignment_004a9e44[4] CCM1Q_DATA_AT(004a9e44) = {0};
static const void * link_address_004a9e48 CCM1Q_DATA_AT(004a9e48) = ref_data_004a9b68_004a9b68;
static uint8_t alignment_004a9e4c[4] CCM1Q_DATA_AT(004a9e4c) = {0};
static const void * link_address_004a9e50 CCM1Q_DATA_AT(004a9e50) = ref_data_004a9b80_004a9b80;
static uint8_t alignment_004a9e54[4] CCM1Q_DATA_AT(004a9e54) = {0};
static const void * link_address_004a9e58 CCM1Q_DATA_AT(004a9e58) = ref_data_004a9b98_004a9b98;
static uint8_t alignment_004a9e5c[4] CCM1Q_DATA_AT(004a9e5c) = {0};
static const void * link_address_004a9e60 CCM1Q_DATA_AT(004a9e60) = ref_data_004a9bb0_004a9bb0;
static uint8_t alignment_004a9e64[4] CCM1Q_DATA_AT(004a9e64) = {0};
static const void * link_address_004a9e68 CCM1Q_DATA_AT(004a9e68) = ref_data_004a9bc8_004a9bc8;
static uint8_t alignment_004a9e6c[4] CCM1Q_DATA_AT(004a9e6c) = {0};
static const void * link_address_004a9e70 CCM1Q_DATA_AT(004a9e70) = ref_data_004a9be0_004a9be0;
static uint8_t alignment_004a9e74[4] CCM1Q_DATA_AT(004a9e74) = {0};
static const void * link_address_004a9e78 CCM1Q_DATA_AT(004a9e78) = ref_data_004a9bf8_004a9bf8;
static uint8_t alignment_004a9e7c[4] CCM1Q_DATA_AT(004a9e7c) = {0};
static const void * link_address_004a9e80 CCM1Q_DATA_AT(004a9e80) = ref_data_004a9c10_004a9c10;
static uint8_t alignment_004a9e84[4] CCM1Q_DATA_AT(004a9e84) = {0};
static const void * link_address_004a9e88 CCM1Q_DATA_AT(004a9e88) = ref_data_004a9c28_004a9c28;
static uint8_t alignment_004a9e8c[4] CCM1Q_DATA_AT(004a9e8c) = {0};
static const void * link_address_004a9e90 CCM1Q_DATA_AT(004a9e90) = ref_data_004a9c40_004a9c40;
static uint8_t alignment_004a9e94[4] CCM1Q_DATA_AT(004a9e94) = {0};
static const void * link_address_004a9e98 CCM1Q_DATA_AT(004a9e98) = ref_data_004a9c58_004a9c58;
static uint8_t alignment_004a9e9c[4] CCM1Q_DATA_AT(004a9e9c) = {0};
static const void * link_address_004a9ea0 CCM1Q_DATA_AT(004a9ea0) = ref_data_004a9c70_004a9c70;
static uint8_t alignment_004a9ea4[4] CCM1Q_DATA_AT(004a9ea4) = {0};
static const void * link_address_004a9ea8 CCM1Q_DATA_AT(004a9ea8) = ref_data_004a9c88_004a9c88;
static uint8_t alignment_004a9eac[4] CCM1Q_DATA_AT(004a9eac) = {0};
static uint8_t record_bytes_004a9eb0[8] CCM1Q_DATA_AT(004a9eb0) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x5c, 0x00, 0x00 };
static const void * link_addresses_004a9eb8[3] CCM1Q_DATA_AT(004a9eb8) = { ref_data_004a9258_004a9258, ref_data_004a9d80_004a9d80, ref_a_lz_004a8d90 };
static uint8_t alignment_004a9ec4[4] CCM1Q_DATA_AT(004a9ec4) = {0};
static const void * link_address_004a9ec8 CCM1Q_DATA_AT(004a9ec8) = ref_data_004a9eb0_004a9eb0;
static uint8_t alignment_004a9ecc[4] CCM1Q_DATA_AT(004a9ecc) = {0};
static uint8_t record_bytes_004a9ed0[8] CCM1Q_DATA_AT(004a9ed0) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x34, 0x00, 0x00 };
static const void * link_addresses_004a9ed8[3] CCM1Q_DATA_AT(004a9ed8) = { ref_data_004a9258_004a9258, ref_data_004a9d00_004a9d00, ref_data_004a8d7c_004a8d7c };
static uint8_t alignment_004a9ee4[4] CCM1Q_DATA_AT(004a9ee4) = {0};
static uint8_t record_bytes_004a9ee8[8] CCM1Q_DATA_AT(004a9ee8) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x34, 0x00, 0x00 };
static const void * link_addresses_004a9ef0[3] CCM1Q_DATA_AT(004a9ef0) = { ref_data_004a9258_004a9258, ref_data_004a9d08_004a9d08, ref_data_004a8d7c_004a8d7c };
static uint8_t alignment_004a9efc[4] CCM1Q_DATA_AT(004a9efc) = {0};
static uint8_t record_bytes_004a9f00[8] CCM1Q_DATA_AT(004a9f00) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x34, 0x00, 0x00 };
static const void * link_addresses_004a9f08[3] CCM1Q_DATA_AT(004a9f08) = { ref_data_004a9258_004a9258, ref_data_004a9d18_004a9d18, ref_data_004a8d7c_004a8d7c };
static uint8_t alignment_004a9f14[4] CCM1Q_DATA_AT(004a9f14) = {0};
static uint8_t record_bytes_004a9f18[8] CCM1Q_DATA_AT(004a9f18) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x34, 0x00, 0x00 };
static const void * link_addresses_004a9f20[3] CCM1Q_DATA_AT(004a9f20) = { ref_data_004a9258_004a9258, ref_data_004a9d20_004a9d20, ref_data_004a8d7c_004a8d7c };
static uint8_t alignment_004a9f2c[4] CCM1Q_DATA_AT(004a9f2c) = {0};
static const void * link_address_004a9f30 CCM1Q_DATA_AT(004a9f30) = ref_data_004a9ed0_004a9ed0;
static uint8_t alignment_004a9f34[4] CCM1Q_DATA_AT(004a9f34) = {0};
static const void * link_address_004a9f38 CCM1Q_DATA_AT(004a9f38) = ref_data_004a9ee8_004a9ee8;
static uint8_t storage_004a9f3c[4] CCM1Q_DATA_AT(004a9f3c) = {0};
static const void * link_address_004a9f40 CCM1Q_DATA_AT(004a9f40) = ref_data_004a9f00_004a9f00;
static uint8_t alignment_004a9f44[4] CCM1Q_DATA_AT(004a9f44) = {0};
static const void * link_address_004a9f48 CCM1Q_DATA_AT(004a9f48) = ref_data_004a9f18_004a9f18;
static uint8_t alignment_004a9f4c[4] CCM1Q_DATA_AT(004a9f4c) = {0};
static uint8_t record_bytes_004a9f50[8] CCM1Q_DATA_AT(004a9f50) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004a9f58[3] CCM1Q_DATA_AT(004a9f58) = { ref_data_004a9f30_004a9f30, ref_data_004a9d38_004a9d38, ref_a_lz_004a8d90 };
static uint8_t alignment_004a9f64[4] CCM1Q_DATA_AT(004a9f64) = {0};
static uint8_t record_bytes_004a9f68[8] CCM1Q_DATA_AT(004a9f68) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004a9f70[3] CCM1Q_DATA_AT(004a9f70) = { ref_data_004a9f38_004a9f38, ref_data_004a9d40_004a9d40, ref_a_lz_004a8d90 };
static uint8_t alignment_004a9f7c[4] CCM1Q_DATA_AT(004a9f7c) = {0};
static uint8_t record_bytes_004a9f80[8] CCM1Q_DATA_AT(004a9f80) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004a9f88[3] CCM1Q_DATA_AT(004a9f88) = { ref_data_004a9f40_004a9f40, ref_data_004a9d48_004a9d48, ref_a_lz_004a8d90 };
static uint8_t alignment_004a9f94[4] CCM1Q_DATA_AT(004a9f94) = {0};
static uint8_t record_bytes_004a9f98[8] CCM1Q_DATA_AT(004a9f98) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004a9fa0[3] CCM1Q_DATA_AT(004a9fa0) = { ref_data_004a9f48_004a9f48, ref_data_004a9d50_004a9d50, ref_a_lz_004a8d90 };
static uint8_t alignment_004a9fac[4] CCM1Q_DATA_AT(004a9fac) = {0};
static const void * link_addresses_004a9fb0[2] CCM1Q_DATA_AT(004a9fb0) = { ref_data_004a9f50_004a9f50, ref_data_004a9eb0_004a9eb0 };
static uint8_t alignment_004a9fb8[8] CCM1Q_DATA_AT(004a9fb8) = {0};
static const void * link_addresses_004a9fc0[2] CCM1Q_DATA_AT(004a9fc0) = { ref_data_004a9f68_004a9f68, ref_data_004a9eb0_004a9eb0 };
static uint8_t alignment_004a9fc8[8] CCM1Q_DATA_AT(004a9fc8) = {0};
static const void * link_addresses_004a9fd0[2] CCM1Q_DATA_AT(004a9fd0) = { ref_data_004a9f80_004a9f80, ref_data_004a9eb0_004a9eb0 };
static uint8_t alignment_004a9fd8[8] CCM1Q_DATA_AT(004a9fd8) = {0};
static const void * link_addresses_004a9fe0[2] CCM1Q_DATA_AT(004a9fe0) = { ref_data_004a9f98_004a9f98, ref_data_004a9eb0_004a9eb0 };
static uint8_t alignment_004a9fe8[8] CCM1Q_DATA_AT(004a9fe8) = {0};
static uint8_t record_bytes_004a9ff0[8] CCM1Q_DATA_AT(004a9ff0) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x5d, 0x00, 0x00 };
static const void * link_addresses_004a9ff8[3] CCM1Q_DATA_AT(004a9ff8) = { ref_data_004a9258_004a9258, ref_data_004a9d80_004a9d80, ref_a_lz_0_004a8d98 };
static uint8_t alignment_004aa004[4] CCM1Q_DATA_AT(004aa004) = {0};
static const void * link_address_004aa008 CCM1Q_DATA_AT(004aa008) = ref_data_004a9ff0_004a9ff0;
static uint8_t alignment_004aa00c[4] CCM1Q_DATA_AT(004aa00c) = {0};
static uint8_t record_bytes_004aa010[8] CCM1Q_DATA_AT(004aa010) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x34, 0x00, 0x00 };
static const void * link_addresses_004aa018[3] CCM1Q_DATA_AT(004aa018) = { ref_data_004a9258_004a9258, ref_data_004a9d38_004a9d38, ref_a_lz_0_004a8d98 };
static uint8_t alignment_004aa024[4] CCM1Q_DATA_AT(004aa024) = {0};
static uint8_t record_bytes_004aa028[8] CCM1Q_DATA_AT(004aa028) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x34, 0x00, 0x00 };
static const void * link_addresses_004aa030[3] CCM1Q_DATA_AT(004aa030) = { ref_data_004a9258_004a9258, ref_data_004a9d40_004a9d40, ref_a_lz_0_004a8d98 };
static uint8_t alignment_004aa03c[4] CCM1Q_DATA_AT(004aa03c) = {0};
static uint8_t record_bytes_004aa040[8] CCM1Q_DATA_AT(004aa040) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x34, 0x00, 0x00 };
static const void * link_addresses_004aa048[3] CCM1Q_DATA_AT(004aa048) = { ref_data_004a9258_004a9258, ref_data_004a9d48_004a9d48, ref_a_lz_0_004a8d98 };
static uint8_t alignment_004aa054[4] CCM1Q_DATA_AT(004aa054) = {0};
static uint8_t record_bytes_004aa058[8] CCM1Q_DATA_AT(004aa058) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x34, 0x00, 0x00 };
static const void * link_addresses_004aa060[3] CCM1Q_DATA_AT(004aa060) = { ref_data_004a9258_004a9258, ref_data_004a9d50_004a9d50, ref_a_lz_0_004a8d98 };
static uint8_t alignment_004aa06c[4] CCM1Q_DATA_AT(004aa06c) = {0};
static const void * link_addresses_004aa070[2] CCM1Q_DATA_AT(004aa070) = { ref_data_004aa010_004aa010, ref_data_004a9ff0_004a9ff0 };
static uint8_t alignment_004aa078[8] CCM1Q_DATA_AT(004aa078) = {0};
static const void * link_addresses_004aa080[2] CCM1Q_DATA_AT(004aa080) = { ref_data_004aa028_004aa028, ref_data_004a9ff0_004a9ff0 };
static uint8_t alignment_004aa088[8] CCM1Q_DATA_AT(004aa088) = {0};
static const void * link_addresses_004aa090[2] CCM1Q_DATA_AT(004aa090) = { ref_data_004aa040_004aa040, ref_data_004a9ff0_004a9ff0 };
static uint8_t alignment_004aa098[8] CCM1Q_DATA_AT(004aa098) = {0};
static const void * link_addresses_004aa0a0[2] CCM1Q_DATA_AT(004aa0a0) = { ref_data_004aa058_004aa058, ref_data_004a9ff0_004a9ff0 };
static uint8_t alignment_004aa0a8[8] CCM1Q_DATA_AT(004aa0a8) = {0};
static const void * link_addresses_004aa0b0[2] CCM1Q_DATA_AT(004aa0b0) = { ref_data_004a9eb0_004a9eb0, ref_data_004a9ff0_004a9ff0 };
static uint8_t alignment_004aa0b8[8] CCM1Q_DATA_AT(004aa0b8) = {0};
static uint8_t record_bytes_004aa0c0[8] CCM1Q_DATA_AT(004aa0c0) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004aa0c8[3] CCM1Q_DATA_AT(004aa0c8) = { ref_data_004a9258_004a9258, ref_data_004a9d70_004a9d70, ref_a_rl_004ab5cc };
static uint8_t alignment_004aa0d4[4] CCM1Q_DATA_AT(004aa0d4) = {0};
static const void * link_address_004aa0d8 CCM1Q_DATA_AT(004aa0d8) = ref_data_004aa0c0_004aa0c0;
static uint32_t state_004aa0dc CCM1Q_DATA_AT(004aa0dc) = 0;
static uint8_t record_bytes_004aa0e0[16] CCM1Q_DATA_AT(004aa0e0) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x0c, 0x30, 0x00,
    0x00, 0x48, 0x00, 0x00,
};
static const void * link_addresses_004aa0f0[3] CCM1Q_DATA_AT(004aa0f0) = { ref_data_004a9258_004a9258, ref_data_004a9da0_004a9da0, ref_a_rl_0_004ab5d8 };
static uint8_t alignment_004aa0fc[4] CCM1Q_DATA_AT(004aa0fc) = {0};
static const void * link_address_004aa100 CCM1Q_DATA_AT(004aa100) = ref_data_004aa0e8_004aa0e8;
static uint8_t alignment_004aa104[4] CCM1Q_DATA_AT(004aa104) = {0};
static uint8_t record_bytes_004aa108[8] CCM1Q_DATA_AT(004aa108) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004aa110[3] CCM1Q_DATA_AT(004aa110) = { ref_data_004a9258_004a9258, ref_data_004a9db0_004a9db0, ref_a_rl_1_004ab5e4 };
static uint8_t alignment_004aa11c[4] CCM1Q_DATA_AT(004aa11c) = {0};
static const void * link_address_004aa120 CCM1Q_DATA_AT(004aa120) = ref_data_004aa108_004aa108;
static uint8_t alignment_004aa124[4] CCM1Q_DATA_AT(004aa124) = {0};
static uint8_t record_bytes_004aa128[8] CCM1Q_DATA_AT(004aa128) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004aa130[3] CCM1Q_DATA_AT(004aa130) = { ref_data_004a95d8_004a95d8, ref_data_004a9d80_004a9d80, ref_a_rl_2_004ab5f0 };
static uint8_t alignment_004aa13c[4] CCM1Q_DATA_AT(004aa13c) = {0};
static const void * link_address_004aa140 CCM1Q_DATA_AT(004aa140) = ref_data_004aa128_004aa128;
static uint8_t alignment_004aa144[4] CCM1Q_DATA_AT(004aa144) = {0};
static uint8_t record_bytes_004aa148[8] CCM1Q_DATA_AT(004aa148) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004aa150[3] CCM1Q_DATA_AT(004aa150) = { ref_data_004a9258_004a9258, ref_data_004a9d80_004a9d80, ref_a_rl_3_004ab5fc };
static uint8_t alignment_004aa15c[4] CCM1Q_DATA_AT(004aa15c) = {0};
static uint8_t record_bytes_004aa160[8] CCM1Q_DATA_AT(004aa160) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aa168 CCM1Q_DATA_AT(004aa168) = ref_data_004a9690_004a9690;
static uint8_t alignment_004aa16c[4] CCM1Q_DATA_AT(004aa16c) = {0};
static const void * link_address_004aa170 CCM1Q_DATA_AT(004aa170) = ref_a_lw_004ab608;
static uint8_t alignment_004aa174[4] CCM1Q_DATA_AT(004aa174) = {0};
static uint8_t record_bytes_004aa178[8] CCM1Q_DATA_AT(004aa178) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aa180 CCM1Q_DATA_AT(004aa180) = ref_data_004a9608_004a9608;
static uint8_t alignment_004aa184[4] CCM1Q_DATA_AT(004aa184) = {0};
static const void * link_address_004aa188 CCM1Q_DATA_AT(004aa188) = ref_a_ll_004ab610;
static uint8_t alignment_004aa18c[4] CCM1Q_DATA_AT(004aa18c) = {0};
static const void * link_address_004aa190 CCM1Q_DATA_AT(004aa190) = ref_data_004aa160_004aa160;
static const void * link_address_004aa194 CCM1Q_DATA_AT(004aa194) = ref_data_004aa178_004aa178;
static uint32_t state_004aa198 CCM1Q_DATA_AT(004aa198) = 0;
static uint32_t state_004aa19c CCM1Q_DATA_AT(004aa19c) = 0;
static uint32_t state_004aa1a0 CCM1Q_DATA_AT(004aa1a0) = 0;
static uint32_t state_004aa1a4 CCM1Q_DATA_AT(004aa1a4) = 0;
static uint32_t state_004aa1a8 CCM1Q_DATA_AT(004aa1a8) = 0;
static uint32_t state_004aa1ac CCM1Q_DATA_AT(004aa1ac) = 0;
static uint8_t record_bytes_004aa1b0[16] CCM1Q_DATA_AT(004aa1b0) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc, 0x0c, 0x30, 0x00,
    0x00, 0x52, 0x00, 0x00,
};
static const void * link_addresses_004aa1c0[3] CCM1Q_DATA_AT(004aa1c0) = { ref_data_004a9690_004a9690, ref_data_004a9d00_004a9d00, ref_a_lw2_004ab618 };
static uint8_t alignment_004aa1cc[4] CCM1Q_DATA_AT(004aa1cc) = {0};
static uint8_t record_bytes_004aa1d0[8] CCM1Q_DATA_AT(004aa1d0) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x52, 0x00, 0x00 };
static const void * link_addresses_004aa1d8[3] CCM1Q_DATA_AT(004aa1d8) = { ref_data_004a9690_004a9690, ref_data_004a9d08_004a9d08, ref_a_lw4_004ab620 };
static uint8_t alignment_004aa1e4[4] CCM1Q_DATA_AT(004aa1e4) = {0};
static uint8_t record_bytes_004aa1e8[8] CCM1Q_DATA_AT(004aa1e8) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x52, 0x00, 0x00 };
static const void * link_addresses_004aa1f0[3] CCM1Q_DATA_AT(004aa1f0) = { ref_data_004a9690_004a9690, ref_data_004a9d10_004a9d10, ref_a_lw8_004ab628 };
static uint8_t alignment_004aa1fc[4] CCM1Q_DATA_AT(004aa1fc) = {0};
static uint8_t record_bytes_004aa200[8] CCM1Q_DATA_AT(004aa200) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x52, 0x00, 0x00 };
static const void * link_addresses_004aa208[3] CCM1Q_DATA_AT(004aa208) = { ref_data_004a9608_004a9608, ref_data_004a9d00_004a9d00, ref_a_ll2_004ab630 };
static uint8_t alignment_004aa214[4] CCM1Q_DATA_AT(004aa214) = {0};
static uint8_t record_bytes_004aa218[8] CCM1Q_DATA_AT(004aa218) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x52, 0x00, 0x00 };
static const void * link_addresses_004aa220[3] CCM1Q_DATA_AT(004aa220) = { ref_data_004a9608_004a9608, ref_data_004a9d08_004a9d08, ref_a_ll4_004ab638 };
static uint8_t alignment_004aa22c[4] CCM1Q_DATA_AT(004aa22c) = {0};
static uint8_t record_bytes_004aa230[8] CCM1Q_DATA_AT(004aa230) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x52, 0x00, 0x00 };
static const void * link_addresses_004aa238[3] CCM1Q_DATA_AT(004aa238) = { ref_data_004a9608_004a9608, ref_data_004a9d10_004a9d10, ref_a_ll8_004ab640 };
static uint8_t alignment_004aa244[4] CCM1Q_DATA_AT(004aa244) = {0};
static uint8_t record_bytes_004aa248[8] CCM1Q_DATA_AT(004aa248) = { 0x10, 0x00, 0x00, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004aa250[3] CCM1Q_DATA_AT(004aa250) = { ref_data_004a9690_004a9690, ref_data_004a9dc0_004a9dc0, ref_a2_rl_004ab648 };
static uint8_t alignment_004aa25c[4] CCM1Q_DATA_AT(004aa25c) = {0};
static uint8_t record_bytes_004aa260[8] CCM1Q_DATA_AT(004aa260) = { 0x10, 0x00, 0x00, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004aa268[3] CCM1Q_DATA_AT(004aa268) = { ref_data_004a9690_004a9690, ref_data_004a9dc8_004a9dc8, ref_a4_rl_004ab658 };
static uint8_t alignment_004aa274[4] CCM1Q_DATA_AT(004aa274) = {0};
static uint8_t record_bytes_004aa278[8] CCM1Q_DATA_AT(004aa278) = { 0x10, 0x00, 0x00, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004aa280[3] CCM1Q_DATA_AT(004aa280) = { ref_data_004a9690_004a9690, ref_data_004a9dd0_004a9dd0, ref_a8_rl_004ab668 };
static uint8_t alignment_004aa28c[4] CCM1Q_DATA_AT(004aa28c) = {0};
static const void * link_address_004aa290 CCM1Q_DATA_AT(004aa290) = ref_data_004aa248_004aa248;
static uint8_t alignment_004aa294[4] CCM1Q_DATA_AT(004aa294) = {0};
static const void * link_address_004aa298 CCM1Q_DATA_AT(004aa298) = ref_data_004aa260_004aa260;
static uint8_t alignment_004aa29c[4] CCM1Q_DATA_AT(004aa29c) = {0};
static const void * link_address_004aa2a0 CCM1Q_DATA_AT(004aa2a0) = ref_data_004aa278_004aa278;
static uint8_t alignment_004aa2a4[4] CCM1Q_DATA_AT(004aa2a4) = {0};
static uint8_t record_bytes_004aa2a8[8] CCM1Q_DATA_AT(004aa2a8) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004aa2b0 CCM1Q_DATA_AT(004aa2b0) = ref_data_004aa290_004aa290;
static uint8_t alignment_004aa2b4[4] CCM1Q_DATA_AT(004aa2b4) = {0};
static const void * link_address_004aa2b8 CCM1Q_DATA_AT(004aa2b8) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aa2bc[4] CCM1Q_DATA_AT(004aa2bc) = {0};
static uint8_t record_bytes_004aa2c0[8] CCM1Q_DATA_AT(004aa2c0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004aa2c8 CCM1Q_DATA_AT(004aa2c8) = ref_data_004aa298_004aa298;
static uint8_t alignment_004aa2cc[4] CCM1Q_DATA_AT(004aa2cc) = {0};
static const void * link_address_004aa2d0 CCM1Q_DATA_AT(004aa2d0) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aa2d4[4] CCM1Q_DATA_AT(004aa2d4) = {0};
static uint8_t record_bytes_004aa2d8[8] CCM1Q_DATA_AT(004aa2d8) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004aa2e0 CCM1Q_DATA_AT(004aa2e0) = ref_data_004aa2a0_004aa2a0;
static uint8_t alignment_004aa2e4[4] CCM1Q_DATA_AT(004aa2e4) = {0};
static const void * link_address_004aa2e8 CCM1Q_DATA_AT(004aa2e8) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aa2ec[4] CCM1Q_DATA_AT(004aa2ec) = {0};
static uint8_t record_bytes_004aa2f0[8] CCM1Q_DATA_AT(004aa2f0) = { 0x10, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aa2f8 CCM1Q_DATA_AT(004aa2f8) = ref_data_004aa290_004aa290;
static uint8_t alignment_004aa2fc[4] CCM1Q_DATA_AT(004aa2fc) = {0};
static const void * link_address_004aa300 CCM1Q_DATA_AT(004aa300) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aa304[4] CCM1Q_DATA_AT(004aa304) = {0};
static uint8_t record_bytes_004aa308[8] CCM1Q_DATA_AT(004aa308) = { 0x10, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aa310 CCM1Q_DATA_AT(004aa310) = ref_data_004aa298_004aa298;
static uint8_t alignment_004aa314[4] CCM1Q_DATA_AT(004aa314) = {0};
static const void * link_address_004aa318 CCM1Q_DATA_AT(004aa318) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aa31c[4] CCM1Q_DATA_AT(004aa31c) = {0};
static uint8_t record_bytes_004aa320[8] CCM1Q_DATA_AT(004aa320) = { 0x10, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aa328 CCM1Q_DATA_AT(004aa328) = ref_data_004aa2a0_004aa2a0;
static uint8_t alignment_004aa32c[4] CCM1Q_DATA_AT(004aa32c) = {0};
static const void * link_address_004aa330 CCM1Q_DATA_AT(004aa330) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aa334[4] CCM1Q_DATA_AT(004aa334) = {0};
static const void * link_addresses_004aa338[2] CCM1Q_DATA_AT(004aa338) = { ref_data_004aa2a8_004aa2a8, ref_data_004aa2f0_004aa2f0 };
static uint8_t storage_004aa340[8] CCM1Q_DATA_AT(004aa340) = {0};
static const void * link_addresses_004aa348[2] CCM1Q_DATA_AT(004aa348) = { ref_data_004aa2c0_004aa2c0, ref_data_004aa308_004aa308 };
static uint8_t storage_004aa350[8] CCM1Q_DATA_AT(004aa350) = {0};
static const void * link_addresses_004aa358[2] CCM1Q_DATA_AT(004aa358) = { ref_data_004aa2d8_004aa2d8, ref_data_004aa320_004aa320 };
static uint8_t record_bytes_004aa360[16] CCM1Q_DATA_AT(004aa360) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc, 0x0c, 0x30, 0x00,
    0x00, 0x52, 0x00, 0x00,
};
static const void * link_addresses_004aa370[3] CCM1Q_DATA_AT(004aa370) = { ref_data_004aa338_004aa338, ref_data_004a9d00_004a9d00, ref_a_l1_l2_w2_004ab678 };
static uint8_t alignment_004aa37c[4] CCM1Q_DATA_AT(004aa37c) = {0};
static uint8_t record_bytes_004aa380[8] CCM1Q_DATA_AT(004aa380) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x52, 0x00, 0x00 };
static const void * link_addresses_004aa388[3] CCM1Q_DATA_AT(004aa388) = { ref_data_004aa348_004aa348, ref_data_004a9d08_004a9d08, ref_a_l1_l2_w4_004ab68c };
static uint8_t alignment_004aa394[4] CCM1Q_DATA_AT(004aa394) = {0};
static uint8_t record_bytes_004aa398[8] CCM1Q_DATA_AT(004aa398) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x52, 0x00, 0x00 };
static const void * link_addresses_004aa3a0[3] CCM1Q_DATA_AT(004aa3a0) = { ref_data_004aa358_004aa358, ref_data_004a9d10_004a9d10, ref_a_l1_l2_w8_004ab6a0 };
static uint8_t alignment_004aa3ac[4] CCM1Q_DATA_AT(004aa3ac) = {0};
static uint8_t record_bytes_004aa3b0[8] CCM1Q_DATA_AT(004aa3b0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004aa3b8[3] CCM1Q_DATA_AT(004aa3b8) = { ref_data_004a9608_004a9608, ref_data_004a9dc0_004a9dc0, ref_a2_rl_0_004ab6b4 };
static uint8_t alignment_004aa3c4[4] CCM1Q_DATA_AT(004aa3c4) = {0};
static uint8_t record_bytes_004aa3c8[8] CCM1Q_DATA_AT(004aa3c8) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004aa3d0[3] CCM1Q_DATA_AT(004aa3d0) = { ref_data_004a9608_004a9608, ref_data_004a9dc8_004a9dc8, ref_a4_rl_0_004ab6c4 };
static uint8_t alignment_004aa3dc[4] CCM1Q_DATA_AT(004aa3dc) = {0};
static uint8_t record_bytes_004aa3e0[8] CCM1Q_DATA_AT(004aa3e0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004aa3e8[3] CCM1Q_DATA_AT(004aa3e8) = { ref_data_004a9608_004a9608, ref_data_004a9dd0_004a9dd0, ref_a8_rl_0_004ab6d4 };
static uint8_t alignment_004aa3f4[4] CCM1Q_DATA_AT(004aa3f4) = {0};
static const void * link_address_004aa3f8 CCM1Q_DATA_AT(004aa3f8) = ref_data_004aa3b0_004aa3b0;
static uint8_t alignment_004aa3fc[4] CCM1Q_DATA_AT(004aa3fc) = {0};
static const void * link_address_004aa400 CCM1Q_DATA_AT(004aa400) = ref_data_004aa3c8_004aa3c8;
static uint8_t alignment_004aa404[4] CCM1Q_DATA_AT(004aa404) = {0};
static const void * link_address_004aa408 CCM1Q_DATA_AT(004aa408) = ref_data_004aa3e0_004aa3e0;
static uint8_t alignment_004aa40c[4] CCM1Q_DATA_AT(004aa40c) = {0};
static uint8_t record_bytes_004aa410[8] CCM1Q_DATA_AT(004aa410) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x52, 0x00, 0x00 };
static const void * link_addresses_004aa418[3] CCM1Q_DATA_AT(004aa418) = { ref_data_004aa3f8_004aa3f8, ref_data_004a9d00_004a9d00, ref_a_l1_l2_l2_004ab6e4 };
static uint8_t alignment_004aa424[4] CCM1Q_DATA_AT(004aa424) = {0};
static uint8_t record_bytes_004aa428[8] CCM1Q_DATA_AT(004aa428) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x52, 0x00, 0x00 };
static const void * link_addresses_004aa430[3] CCM1Q_DATA_AT(004aa430) = { ref_data_004aa400_004aa400, ref_data_004a9d08_004a9d08, ref_a_l1_l2_l4_004ab6f8 };
static uint8_t alignment_004aa43c[4] CCM1Q_DATA_AT(004aa43c) = {0};
static uint8_t record_bytes_004aa440[8] CCM1Q_DATA_AT(004aa440) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x52, 0x00, 0x00 };
static const void * link_addresses_004aa448[3] CCM1Q_DATA_AT(004aa448) = { ref_data_004aa408_004aa408, ref_data_004a9d10_004a9d10, ref_a_l1_l2_l8_004ab70c };
static uint8_t alignment_004aa454[4] CCM1Q_DATA_AT(004aa454) = {0};
static const void * link_addresses_004aa458[6] CCM1Q_DATA_AT(004aa458) = {
    ref_data_004aa368_004aa368, ref_data_004aa380_004aa380, ref_data_004aa398_004aa398,
    ref_data_004aa410_004aa410, ref_data_004aa428_004aa428, ref_data_004aa440_004aa440,
};
static uint8_t record_bytes_004aa470[16] CCM1Q_DATA_AT(004aa470) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x0c, 0x30, 0x00,
    0x00, 0x48, 0x00, 0x00,
};
static const void * link_addresses_004aa480[3] CCM1Q_DATA_AT(004aa480) = { ref_data_004aa190_004aa190, ref_data_004a9d60_004a9d60, ref_a_rl_4_004ab720 };
static uint8_t alignment_004aa48c[4] CCM1Q_DATA_AT(004aa48c) = {0};
static uint8_t record_bytes_004aa490[8] CCM1Q_DATA_AT(004aa490) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aa498 CCM1Q_DATA_AT(004aa498) = ref_data_004aa190_004aa190;
static uint8_t alignment_004aa49c[4] CCM1Q_DATA_AT(004aa49c) = {0};
static const void * link_address_004aa4a0 CCM1Q_DATA_AT(004aa4a0) = ref_a0_l_004ab72c;
static uint8_t alignment_004aa4a4[4] CCM1Q_DATA_AT(004aa4a4) = {0};
static uint8_t record_bytes_004aa4a8[8] CCM1Q_DATA_AT(004aa4a8) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aa4b0 CCM1Q_DATA_AT(004aa4b0) = ref_data_004aa458_004aa458;
static uint8_t alignment_004aa4b4[4] CCM1Q_DATA_AT(004aa4b4) = {0};
static const void * link_address_004aa4b8 CCM1Q_DATA_AT(004aa4b8) = ref_a_l1_l2_004ab738;
static uint8_t alignment_004aa4bc[4] CCM1Q_DATA_AT(004aa4bc) = {0};
static const void * link_address_004aa4c0 CCM1Q_DATA_AT(004aa4c0) = ref_data_004aa478_004aa478;
static const void * link_address_004aa4c4 CCM1Q_DATA_AT(004aa4c4) = ref_data_004aa490_004aa490;
static uint32_t state_004aa4c8 CCM1Q_DATA_AT(004aa4c8) = 0;
static uint8_t alignment_004aa4cc[4] CCM1Q_DATA_AT(004aa4cc) = {0};
static uint8_t record_bytes_004aa4d0[8] CCM1Q_DATA_AT(004aa4d0) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004aa4d8[3] CCM1Q_DATA_AT(004aa4d8) = { ref_data_004aa190_004aa190, ref_data_004a9d90_004a9d90, ref_a_rl_5_004ab748 };
static uint8_t alignment_004aa4e4[4] CCM1Q_DATA_AT(004aa4e4) = {0};
static const void * link_addresses_004aa4e8[2] CCM1Q_DATA_AT(004aa4e8) = { ref_data_004aa4d0_004aa4d0, ref_data_004aa490_004aa490 };
static uint8_t record_bytes_004aa4f0[16] CCM1Q_DATA_AT(004aa4f0) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x0c, 0x30, 0x00,
    0x00, 0x48, 0x00, 0x00,
};
static const void * link_addresses_004aa500[3] CCM1Q_DATA_AT(004aa500) = { ref_data_004aa190_004aa190, ref_data_004a9d98_004a9d98, ref_a_rl_6_004ab754 };
static uint8_t alignment_004aa50c[4] CCM1Q_DATA_AT(004aa50c) = {0};
static const void * link_addresses_004aa510[2] CCM1Q_DATA_AT(004aa510) = { ref_data_004aa4f8_004aa4f8, ref_data_004aa490_004aa490 };
static uint8_t alignment_004aa518[8] CCM1Q_DATA_AT(004aa518) = {0};
static uint8_t record_bytes_004aa520[8] CCM1Q_DATA_AT(004aa520) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004aa528[3] CCM1Q_DATA_AT(004aa528) = { ref_data_004a9258_004a9258, ref_data_004a9d60_004a9d60, ref_a_rl_7_004ab760 };
static uint8_t alignment_004aa534[4] CCM1Q_DATA_AT(004aa534) = {0};
static uint8_t record_bytes_004aa538[8] CCM1Q_DATA_AT(004aa538) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aa540 CCM1Q_DATA_AT(004aa540) = ref_data_004a9258_004a9258;
static uint8_t alignment_004aa544[4] CCM1Q_DATA_AT(004aa544) = {0};
static const void * link_address_004aa548 CCM1Q_DATA_AT(004aa548) = ref_a0_l_0_004ab76c;
static uint8_t alignment_004aa54c[4] CCM1Q_DATA_AT(004aa54c) = {0};
static const void * link_addresses_004aa550[2] CCM1Q_DATA_AT(004aa550) = { ref_data_004aa520_004aa520, ref_data_004aa538_004aa538 };
static uint8_t alignment_004aa558[8] CCM1Q_DATA_AT(004aa558) = {0};
static uint8_t record_bytes_004aa560[8] CCM1Q_DATA_AT(004aa560) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004aa568[3] CCM1Q_DATA_AT(004aa568) = { ref_data_004a9258_004a9258, ref_data_004a9d90_004a9d90, ref_a_rl_8_004ab778 };
static uint8_t alignment_004aa574[4] CCM1Q_DATA_AT(004aa574) = {0};
static const void * link_addresses_004aa578[2] CCM1Q_DATA_AT(004aa578) = { ref_data_004aa560_004aa560, ref_data_004aa538_004aa538 };
static uint8_t record_bytes_004aa580[16] CCM1Q_DATA_AT(004aa580) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x0c, 0x30, 0x00,
    0x00, 0x48, 0x00, 0x00,
};
static const void * link_addresses_004aa590[3] CCM1Q_DATA_AT(004aa590) = { ref_data_004a9258_004a9258, ref_data_004a9d98_004a9d98, ref_a_rl_9_004ab784 };
static uint8_t alignment_004aa59c[4] CCM1Q_DATA_AT(004aa59c) = {0};
static const void * link_addresses_004aa5a0[2] CCM1Q_DATA_AT(004aa5a0) = { ref_data_004aa588_004aa588, ref_data_004aa538_004aa538 };
static uint8_t alignment_004aa5a8[8] CCM1Q_DATA_AT(004aa5a8) = {0};
static uint8_t record_bytes_004aa5b0[8] CCM1Q_DATA_AT(004aa5b0) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004aa5b8[3] CCM1Q_DATA_AT(004aa5b8) = { ref_data_004a9258_004a9258, ref_data_004aa190_004aa190, ref_a_lr_004ab790 };
static uint8_t alignment_004aa5c4[4] CCM1Q_DATA_AT(004aa5c4) = {0};
static const void * link_address_004aa5c8 CCM1Q_DATA_AT(004aa5c8) = ref_data_004aa5b0_004aa5b0;
static uint8_t alignment_004aa5cc[4] CCM1Q_DATA_AT(004aa5cc) = {0};
static uint8_t record_bytes_004aa5d0[8] CCM1Q_DATA_AT(004aa5d0) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004aa5d8[3] CCM1Q_DATA_AT(004aa5d8) = { ref_data_004aa550_004aa550, ref_data_004aa190_004aa190, ref_a_l1_l2_r_004ab798 };
static uint8_t alignment_004aa5e4[4] CCM1Q_DATA_AT(004aa5e4) = {0};
static uint8_t record_bytes_004aa5e8[8] CCM1Q_DATA_AT(004aa5e8) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004aa5f0[3] CCM1Q_DATA_AT(004aa5f0) = { ref_data_004a9258_004a9258, ref_data_004aa4c0_004aa4c0, ref_a_r1_lr2_004ab7a8 };
static uint8_t alignment_004aa5fc[4] CCM1Q_DATA_AT(004aa5fc) = {0};
static uint8_t record_bytes_004aa600[8] CCM1Q_DATA_AT(004aa600) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004aa608[3] CCM1Q_DATA_AT(004aa608) = { ref_data_004a9d60_004a9d60, ref_data_004aa5c8_004aa5c8, ref_a_lr_0_004ab7b8 };
static uint8_t alignment_004aa614[4] CCM1Q_DATA_AT(004aa614) = {0};
static uint8_t record_bytes_004aa618[8] CCM1Q_DATA_AT(004aa618) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aa620 CCM1Q_DATA_AT(004aa620) = ref_data_004aa5c8_004aa5c8;
static uint8_t alignment_004aa624[4] CCM1Q_DATA_AT(004aa624) = {0};
static const void * link_address_004aa628 CCM1Q_DATA_AT(004aa628) = ref_a0_l_1_004ab7c4;
static uint8_t alignment_004aa62c[4] CCM1Q_DATA_AT(004aa62c) = {0};
static const void * link_addresses_004aa630[3] CCM1Q_DATA_AT(004aa630) = { ref_data_004aa5d0_004aa5d0, ref_data_004aa5e8_004aa5e8, ref_data_004aa600_004aa600 };
static uint8_t alignment_004aa63c[4] CCM1Q_DATA_AT(004aa63c) = {0};
static const void * link_address_004aa640 CCM1Q_DATA_AT(004aa640) = ref_data_004aa618_004aa618;
static uint8_t alignment_004aa644[4] CCM1Q_DATA_AT(004aa644) = {0};
static uint8_t record_bytes_004aa648[8] CCM1Q_DATA_AT(004aa648) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004aa650[3] CCM1Q_DATA_AT(004aa650) = { ref_data_004aa578_004aa578, ref_data_004aa190_004aa190, ref_a_l1_l2_r_0_004ab7cc };
static uint8_t alignment_004aa65c[4] CCM1Q_DATA_AT(004aa65c) = {0};
static uint8_t record_bytes_004aa660[8] CCM1Q_DATA_AT(004aa660) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004aa668[3] CCM1Q_DATA_AT(004aa668) = { ref_data_004a9258_004a9258, ref_data_004aa4e8_004aa4e8, ref_a_r1_lr2_0_004ab7dc };
static uint8_t alignment_004aa674[4] CCM1Q_DATA_AT(004aa674) = {0};
static uint8_t record_bytes_004aa678[8] CCM1Q_DATA_AT(004aa678) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004aa680[3] CCM1Q_DATA_AT(004aa680) = { ref_data_004a9d90_004a9d90, ref_data_004aa5c8_004aa5c8, ref_a_lr_1_004ab7ec };
static uint8_t alignment_004aa68c[4] CCM1Q_DATA_AT(004aa68c) = {0};
static const void * link_addresses_004aa690[3] CCM1Q_DATA_AT(004aa690) = { ref_data_004aa648_004aa648, ref_data_004aa660_004aa660, ref_data_004aa678_004aa678 };
static uint8_t alignment_004aa69c[4] CCM1Q_DATA_AT(004aa69c) = {0};
static const void * link_address_004aa6a0 CCM1Q_DATA_AT(004aa6a0) = ref_data_004aa618_004aa618;
static uint8_t alignment_004aa6a4[4] CCM1Q_DATA_AT(004aa6a4) = {0};
static uint8_t record_bytes_004aa6a8[8] CCM1Q_DATA_AT(004aa6a8) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004aa6b0[3] CCM1Q_DATA_AT(004aa6b0) = { ref_data_004aa5a0_004aa5a0, ref_data_004aa190_004aa190, ref_a_l1_l2_r_1_004ab7f8 };
static uint8_t alignment_004aa6bc[4] CCM1Q_DATA_AT(004aa6bc) = {0};
static uint8_t record_bytes_004aa6c0[8] CCM1Q_DATA_AT(004aa6c0) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004aa6c8[3] CCM1Q_DATA_AT(004aa6c8) = { ref_data_004a9258_004a9258, ref_data_004aa510_004aa510, ref_a_r1_lr2_1_004ab808 };
static uint8_t alignment_004aa6d4[4] CCM1Q_DATA_AT(004aa6d4) = {0};
static uint8_t record_bytes_004aa6d8[8] CCM1Q_DATA_AT(004aa6d8) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004aa6e0[3] CCM1Q_DATA_AT(004aa6e0) = { ref_data_004a9d98_004a9d98, ref_data_004aa5c8_004aa5c8, ref_a_lr_2_004ab818 };
static uint8_t alignment_004aa6ec[4] CCM1Q_DATA_AT(004aa6ec) = {0};
static const void * link_addresses_004aa6f0[3] CCM1Q_DATA_AT(004aa6f0) = { ref_data_004aa6a8_004aa6a8, ref_data_004aa6c0_004aa6c0, ref_data_004aa6d8_004aa6d8 };
static uint8_t alignment_004aa6fc[4] CCM1Q_DATA_AT(004aa6fc) = {0};
static const void * link_address_004aa700 CCM1Q_DATA_AT(004aa700) = ref_data_004aa618_004aa618;
static uint8_t alignment_004aa704[4] CCM1Q_DATA_AT(004aa704) = {0};
static uint8_t record_bytes_004aa708[16] CCM1Q_DATA_AT(004aa708) = {
    0x30, 0x04, 0x10, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004aa718 CCM1Q_DATA_AT(004aa718) = ref_a0_w_004ab824;
static uint8_t alignment_004aa71c[4] CCM1Q_DATA_AT(004aa71c) = {0};
static uint8_t record_bytes_004aa720[16] CCM1Q_DATA_AT(004aa720) = {
    0x30, 0x04, 0x10, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004aa730 CCM1Q_DATA_AT(004aa730) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004aa734[4] CCM1Q_DATA_AT(004aa734) = {0};
static uint8_t record_bytes_004aa738[16] CCM1Q_DATA_AT(004aa738) = {
    0x30, 0x04, 0x10, 0x00, 0x00, 0x08, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004aa748 CCM1Q_DATA_AT(004aa748) = ref_a0_w_0_004ab82c;
static uint8_t alignment_004aa74c[4] CCM1Q_DATA_AT(004aa74c) = {0};
static uint8_t record_bytes_004aa750[16] CCM1Q_DATA_AT(004aa750) = {
    0x30, 0x04, 0x10, 0x00, 0x00, 0x08, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004aa760 CCM1Q_DATA_AT(004aa760) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004aa764[4] CCM1Q_DATA_AT(004aa764) = {0};
static uint8_t record_bytes_004aa768[16] CCM1Q_DATA_AT(004aa768) = {
    0xc0, 0x08, 0x20, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004aa778 CCM1Q_DATA_AT(004aa778) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004aa77c[4] CCM1Q_DATA_AT(004aa77c) = {0};
static uint8_t record_bytes_004aa780[16] CCM1Q_DATA_AT(004aa780) = {
    0xc0, 0x08, 0x20, 0x00, 0x00, 0x08, 0x12, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004aa790 CCM1Q_DATA_AT(004aa790) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004aa794[4] CCM1Q_DATA_AT(004aa794) = {0};
static const void * link_addresses_004aa798[2] CCM1Q_DATA_AT(004aa798) = { ref_data_004aa708_004aa708, ref_data_004aa738_004aa738 };
static uint8_t storage_004aa7a0[8] CCM1Q_DATA_AT(004aa7a0) = {0};
static const void * link_addresses_004aa7a8[2] CCM1Q_DATA_AT(004aa7a8) = { ref_data_004aa720_004aa720, ref_data_004aa750_004aa750 };
static uint8_t storage_004aa7b0[8] CCM1Q_DATA_AT(004aa7b0) = {0};
static const void * link_addresses_004aa7b8[2] CCM1Q_DATA_AT(004aa7b8) = { ref_data_004aa768_004aa768, ref_data_004aa780_004aa780 };
static uint8_t storage_004aa7c0[8] CCM1Q_DATA_AT(004aa7c0) = {0};
static const void * link_addresses_004aa7c8[4] CCM1Q_DATA_AT(004aa7c8) = {
    ref_data_004aa708_004aa708, ref_data_004aa768_004aa768, ref_data_004aa738_004aa738,
    ref_data_004aa780_004aa780,
};
static uint8_t alignment_004aa7d8[8] CCM1Q_DATA_AT(004aa7d8) = {0};
static uint8_t record_bytes_004aa7e0[16] CCM1Q_DATA_AT(004aa7e0) = {
    0xf0, 0x0c, 0x30, 0x00, 0x00, 0x0d, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004aa7f0 CCM1Q_DATA_AT(004aa7f0) = ref_data_004a8d84_004a8d84;
static uint8_t alignment_004aa7f4[4] CCM1Q_DATA_AT(004aa7f4) = {0};
static const void * link_address_004aa7f8 CCM1Q_DATA_AT(004aa7f8) = ref_data_004aa7e0_004aa7e0;
static uint8_t alignment_004aa7fc[4] CCM1Q_DATA_AT(004aa7fc) = {0};
static const void * link_addresses_004aa800[3] CCM1Q_DATA_AT(004aa800) = { ref_data_004aa720_004aa720, ref_data_004aa768_004aa768, ref_data_004aa7e0_004aa7e0 };
static uint8_t alignment_004aa80c[4] CCM1Q_DATA_AT(004aa80c) = {0};
static uint8_t record_bytes_004aa810[16] CCM1Q_DATA_AT(004aa810) = {
    0xf0, 0x0c, 0x30, 0x00, 0x00, 0x0d, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004aa820 CCM1Q_DATA_AT(004aa820) = ref_a0_zpc_004ab834;
static uint8_t alignment_004aa824[4] CCM1Q_DATA_AT(004aa824) = {0};
static const void * link_address_004aa828 CCM1Q_DATA_AT(004aa828) = ref_data_004aa810_004aa810;
static uint8_t alignment_004aa82c[4] CCM1Q_DATA_AT(004aa82c) = {0};
static uint8_t record_bytes_004aa830[8] CCM1Q_DATA_AT(004aa830) = { 0xfe, 0xff, 0x3f, 0x00, 0x11, 0x13, 0x00, 0x00 };
static const void * link_address_004aa838 CCM1Q_DATA_AT(004aa838) = ref_data_004a9258_004a9258;
static uint8_t alignment_004aa83c[4] CCM1Q_DATA_AT(004aa83c) = {0};
static const void * link_address_004aa840 CCM1Q_DATA_AT(004aa840) = ref_data_004ab840_004ab840;
static uint8_t alignment_004aa844[4] CCM1Q_DATA_AT(004aa844) = {0};
static uint8_t record_bytes_004aa848[8] CCM1Q_DATA_AT(004aa848) = { 0xfe, 0xff, 0x3f, 0x00, 0x11, 0x13, 0x00, 0x00 };
static const void * link_address_004aa850 CCM1Q_DATA_AT(004aa850) = ref_data_004aa0d8_004aa0d8;
static uint8_t alignment_004aa854[4] CCM1Q_DATA_AT(004aa854) = {0};
static const void * link_address_004aa858 CCM1Q_DATA_AT(004aa858) = ref_a_l0_004ab848;
static uint8_t alignment_004aa85c[4] CCM1Q_DATA_AT(004aa85c) = {0};
static uint8_t record_bytes_004aa860[8] CCM1Q_DATA_AT(004aa860) = { 0xfe, 0xff, 0x3f, 0x00, 0x11, 0x13, 0x00, 0x00 };
static const void * link_address_004aa868 CCM1Q_DATA_AT(004aa868) = ref_data_004aa100_004aa100;
static uint8_t alignment_004aa86c[4] CCM1Q_DATA_AT(004aa86c) = {0};
static const void * link_address_004aa870 CCM1Q_DATA_AT(004aa870) = ref_a_l0_0_004ab850;
static uint8_t alignment_004aa874[4] CCM1Q_DATA_AT(004aa874) = {0};
static uint8_t record_bytes_004aa878[8] CCM1Q_DATA_AT(004aa878) = { 0xfe, 0xff, 0x3f, 0x00, 0x11, 0x13, 0x00, 0x00 };
static const void * link_address_004aa880 CCM1Q_DATA_AT(004aa880) = ref_data_004aa120_004aa120;
static uint8_t alignment_004aa884[4] CCM1Q_DATA_AT(004aa884) = {0};
static const void * link_address_004aa888 CCM1Q_DATA_AT(004aa888) = ref_a_l0_1_004ab858;
static uint8_t alignment_004aa88c[4] CCM1Q_DATA_AT(004aa88c) = {0};
static uint8_t record_bytes_004aa890[8] CCM1Q_DATA_AT(004aa890) = { 0xfe, 0xff, 0x3f, 0x00, 0x11, 0x13, 0x05, 0x00 };
static const void * link_address_004aa898 CCM1Q_DATA_AT(004aa898) = ref_data_004aa630_004aa630;
static uint8_t alignment_004aa89c[4] CCM1Q_DATA_AT(004aa89c) = {0};
static const void * link_address_004aa8a0 CCM1Q_DATA_AT(004aa8a0) = ref_a_l0_2_004ab860;
static uint8_t alignment_004aa8a4[4] CCM1Q_DATA_AT(004aa8a4) = {0};
static uint8_t record_bytes_004aa8a8[8] CCM1Q_DATA_AT(004aa8a8) = { 0xfe, 0xff, 0x3f, 0x00, 0x11, 0x13, 0x00, 0x00 };
static const void * link_address_004aa8b0 CCM1Q_DATA_AT(004aa8b0) = ref_data_004aa640_004aa640;
static uint8_t alignment_004aa8b4[4] CCM1Q_DATA_AT(004aa8b4) = {0};
static const void * link_address_004aa8b8 CCM1Q_DATA_AT(004aa8b8) = ref_a_l0_3_004ab868;
static uint8_t alignment_004aa8bc[4] CCM1Q_DATA_AT(004aa8bc) = {0};
static uint8_t record_bytes_004aa8c0[8] CCM1Q_DATA_AT(004aa8c0) = { 0xfe, 0xff, 0x3f, 0x00, 0x11, 0x13, 0x05, 0x00 };
static const void * link_address_004aa8c8 CCM1Q_DATA_AT(004aa8c8) = ref_data_004aa690_004aa690;
static uint8_t alignment_004aa8cc[4] CCM1Q_DATA_AT(004aa8cc) = {0};
static const void * link_address_004aa8d0 CCM1Q_DATA_AT(004aa8d0) = ref_a_l0_4_004ab870;
static uint8_t alignment_004aa8d4[4] CCM1Q_DATA_AT(004aa8d4) = {0};
static uint8_t record_bytes_004aa8d8[8] CCM1Q_DATA_AT(004aa8d8) = { 0xfe, 0xff, 0x3f, 0x00, 0x11, 0x13, 0x05, 0x00 };
static const void * link_address_004aa8e0 CCM1Q_DATA_AT(004aa8e0) = ref_data_004aa6f0_004aa6f0;
static uint8_t alignment_004aa8e4[4] CCM1Q_DATA_AT(004aa8e4) = {0};
static const void * link_address_004aa8e8 CCM1Q_DATA_AT(004aa8e8) = ref_a_l0_5_004ab878;
static uint8_t alignment_004aa8ec[4] CCM1Q_DATA_AT(004aa8ec) = {0};
static uint8_t record_bytes_004aa8f0[8] CCM1Q_DATA_AT(004aa8f0) = { 0xfe, 0xff, 0x3f, 0x00, 0x11, 0x13, 0x00, 0x00 };
static const void * link_address_004aa8f8 CCM1Q_DATA_AT(004aa8f8) = ref_data_004aa6a0_004aa6a0;
static uint8_t alignment_004aa8fc[4] CCM1Q_DATA_AT(004aa8fc) = {0};
static const void * link_address_004aa900 CCM1Q_DATA_AT(004aa900) = ref_a_l0_6_004ab880;
static uint8_t alignment_004aa904[4] CCM1Q_DATA_AT(004aa904) = {0};
static uint8_t record_bytes_004aa908[8] CCM1Q_DATA_AT(004aa908) = { 0xfe, 0xff, 0x3f, 0x00, 0x11, 0x13, 0x00, 0x00 };
static const void * link_address_004aa910 CCM1Q_DATA_AT(004aa910) = ref_data_004aa700_004aa700;
static uint8_t alignment_004aa914[4] CCM1Q_DATA_AT(004aa914) = {0};
static const void * link_address_004aa918 CCM1Q_DATA_AT(004aa918) = ref_a_l0_7_004ab888;
static uint8_t alignment_004aa91c[4] CCM1Q_DATA_AT(004aa91c) = {0};
static uint8_t record_bytes_004aa920[8] CCM1Q_DATA_AT(004aa920) = { 0xfe, 0xff, 0x3f, 0x00, 0x11, 0x13, 0x00, 0x00 };
static const void * link_address_004aa928 CCM1Q_DATA_AT(004aa928) = ref_data_004aa7c8_004aa7c8;
static uint8_t alignment_004aa92c[4] CCM1Q_DATA_AT(004aa92c) = {0};
static const void * link_address_004aa930 CCM1Q_DATA_AT(004aa930) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aa934[4] CCM1Q_DATA_AT(004aa934) = {0};
static uint8_t record_bytes_004aa938[8] CCM1Q_DATA_AT(004aa938) = { 0xfe, 0xff, 0x3f, 0x00, 0x11, 0x13, 0x00, 0x00 };
static const void * link_address_004aa940 CCM1Q_DATA_AT(004aa940) = ref_data_004aa140_004aa140;
static uint8_t alignment_004aa944[4] CCM1Q_DATA_AT(004aa944) = {0};
static const void * link_address_004aa948 CCM1Q_DATA_AT(004aa948) = ref_a_l0_8_004ab890;
static uint8_t alignment_004aa94c[4] CCM1Q_DATA_AT(004aa94c) = {0};
static uint8_t record_bytes_004aa950[8] CCM1Q_DATA_AT(004aa950) = { 0xfe, 0xff, 0x3f, 0x00, 0x11, 0x13, 0x00, 0x00 };
static const void * link_address_004aa958 CCM1Q_DATA_AT(004aa958) = ref_data_004aa828_004aa828;
static uint8_t alignment_004aa95c[4] CCM1Q_DATA_AT(004aa95c) = {0};
static const void * link_address_004aa960 CCM1Q_DATA_AT(004aa960) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aa964[4] CCM1Q_DATA_AT(004aa964) = {0};
static uint8_t record_bytes_004aa968[8] CCM1Q_DATA_AT(004aa968) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00 };
static const void * link_address_004aa970 CCM1Q_DATA_AT(004aa970) = ref_data_004a9fb0_004a9fb0;
static uint8_t alignment_004aa974[4] CCM1Q_DATA_AT(004aa974) = {0};
static const void * link_address_004aa978 CCM1Q_DATA_AT(004aa978) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aa97c[4] CCM1Q_DATA_AT(004aa97c) = {0};
static uint8_t record_bytes_004aa980[8] CCM1Q_DATA_AT(004aa980) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x13, 0x00, 0x00 };
static const void * link_address_004aa988 CCM1Q_DATA_AT(004aa988) = ref_data_004a9fc0_004a9fc0;
static uint8_t alignment_004aa98c[4] CCM1Q_DATA_AT(004aa98c) = {0};
static const void * link_address_004aa990 CCM1Q_DATA_AT(004aa990) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aa994[4] CCM1Q_DATA_AT(004aa994) = {0};
static uint8_t record_bytes_004aa998[8] CCM1Q_DATA_AT(004aa998) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x13, 0x00, 0x00 };
static const void * link_address_004aa9a0 CCM1Q_DATA_AT(004aa9a0) = ref_data_004a9fd0_004a9fd0;
static uint8_t alignment_004aa9a4[4] CCM1Q_DATA_AT(004aa9a4) = {0};
static const void * link_address_004aa9a8 CCM1Q_DATA_AT(004aa9a8) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004aa9ac[12] CCM1Q_DATA_AT(004aa9ac) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00 };
static const void * link_address_004aa9b8 CCM1Q_DATA_AT(004aa9b8) = ref_data_004a9fd0_004a9fd0;
static uint8_t alignment_004aa9bc[4] CCM1Q_DATA_AT(004aa9bc) = {0};
static const void * link_address_004aa9c0 CCM1Q_DATA_AT(004aa9c0) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004aa9c4[12] CCM1Q_DATA_AT(004aa9c4) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00 };
static const void * link_address_004aa9d0 CCM1Q_DATA_AT(004aa9d0) = ref_data_004a9fe0_004a9fe0;
static uint8_t alignment_004aa9d4[4] CCM1Q_DATA_AT(004aa9d4) = {0};
static const void * link_address_004aa9d8 CCM1Q_DATA_AT(004aa9d8) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aa9dc[4] CCM1Q_DATA_AT(004aa9dc) = {0};
static uint8_t record_bytes_004aa9e0[8] CCM1Q_DATA_AT(004aa9e0) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00 };
static const void * link_address_004aa9e8 CCM1Q_DATA_AT(004aa9e8) = ref_data_004aa070_004aa070;
static uint8_t alignment_004aa9ec[4] CCM1Q_DATA_AT(004aa9ec) = {0};
static const void * link_address_004aa9f0 CCM1Q_DATA_AT(004aa9f0) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aa9f4[4] CCM1Q_DATA_AT(004aa9f4) = {0};
static uint8_t record_bytes_004aa9f8[8] CCM1Q_DATA_AT(004aa9f8) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x13, 0x00, 0x00 };
static const void * link_address_004aaa00 CCM1Q_DATA_AT(004aaa00) = ref_data_004aa080_004aa080;
static uint8_t alignment_004aaa04[4] CCM1Q_DATA_AT(004aaa04) = {0};
static const void * link_address_004aaa08 CCM1Q_DATA_AT(004aaa08) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aaa0c[4] CCM1Q_DATA_AT(004aaa0c) = {0};
static uint8_t record_bytes_004aaa10[8] CCM1Q_DATA_AT(004aaa10) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x13, 0x00, 0x00 };
static const void * link_address_004aaa18 CCM1Q_DATA_AT(004aaa18) = ref_data_004aa090_004aa090;
static uint8_t alignment_004aaa1c[4] CCM1Q_DATA_AT(004aaa1c) = {0};
static const void * link_address_004aaa20 CCM1Q_DATA_AT(004aaa20) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004aaa24[12] CCM1Q_DATA_AT(004aaa24) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00 };
static const void * link_address_004aaa30 CCM1Q_DATA_AT(004aaa30) = ref_data_004aa090_004aa090;
static uint8_t alignment_004aaa34[4] CCM1Q_DATA_AT(004aaa34) = {0};
static const void * link_address_004aaa38 CCM1Q_DATA_AT(004aaa38) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004aaa3c[12] CCM1Q_DATA_AT(004aaa3c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00 };
static const void * link_address_004aaa48 CCM1Q_DATA_AT(004aaa48) = ref_data_004aa0a0_004aa0a0;
static uint8_t alignment_004aaa4c[4] CCM1Q_DATA_AT(004aaa4c) = {0};
static const void * link_address_004aaa50 CCM1Q_DATA_AT(004aaa50) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004aaa54[12] CCM1Q_DATA_AT(004aaa54) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00 };
static const void * link_address_004aaa60 CCM1Q_DATA_AT(004aaa60) = ref_data_004a94c0_004a94c0;
static uint8_t alignment_004aaa64[4] CCM1Q_DATA_AT(004aaa64) = {0};
static const void * link_address_004aaa68 CCM1Q_DATA_AT(004aaa68) = ref_data_004ab898_004ab898;
static uint8_t record_bytes_004aaa6c[12] CCM1Q_DATA_AT(004aaa6c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00 };
static const void * link_address_004aaa78 CCM1Q_DATA_AT(004aaa78) = ref_data_004a94c0_004a94c0;
static uint8_t alignment_004aaa7c[4] CCM1Q_DATA_AT(004aaa7c) = {0};
static const void * link_address_004aaa80 CCM1Q_DATA_AT(004aaa80) = ref_data_004ab8a0_004ab8a0;
static uint8_t record_bytes_004aaa84[12] CCM1Q_DATA_AT(004aaa84) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x11, 0x13, 0x00, 0x00 };
static const void * link_address_004aaa90 CCM1Q_DATA_AT(004aaa90) = ref_data_004a95c8_004a95c8;
static uint8_t alignment_004aaa94[4] CCM1Q_DATA_AT(004aaa94) = {0};
static const void * link_address_004aaa98 CCM1Q_DATA_AT(004aaa98) = ref_data_004ab8a8_004ab8a8;
static uint8_t record_bytes_004aaa9c[12] CCM1Q_DATA_AT(004aaa9c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00 };
static const void * link_address_004aaaa8 CCM1Q_DATA_AT(004aaaa8) = ref_data_004aa800_004aa800;
static uint8_t alignment_004aaaac[4] CCM1Q_DATA_AT(004aaaac) = {0};
static const void * link_address_004aaab0 CCM1Q_DATA_AT(004aaab0) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aaab4[4] CCM1Q_DATA_AT(004aaab4) = {0};
static uint8_t record_bytes_004aaab8[16] CCM1Q_DATA_AT(004aaab8) = {
    0x0c, 0x00, 0x00, 0x00, 0x00, 0x08, 0x0e, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004aaac8 CCM1Q_DATA_AT(004aaac8) = ref_a0_5_004ab8b0;
static uint8_t alignment_004aaacc[4] CCM1Q_DATA_AT(004aaacc) = {0};
static uint8_t record_bytes_004aaad0[16] CCM1Q_DATA_AT(004aaad0) = {
    0x30, 0x04, 0x10, 0x00, 0x00, 0x08, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004aaae0 CCM1Q_DATA_AT(004aaae0) = ref_a0_6_004ab8b4;
static uint8_t alignment_004aaae4[4] CCM1Q_DATA_AT(004aaae4) = {0};
static uint8_t record_bytes_004aaae8[8] CCM1Q_DATA_AT(004aaae8) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aaaf0 CCM1Q_DATA_AT(004aaaf0) = ref_data_004aa7a8_004aa7a8;
static uint8_t alignment_004aaaf4[4] CCM1Q_DATA_AT(004aaaf4) = {0};
static const void * link_address_004aaaf8 CCM1Q_DATA_AT(004aaaf8) = ref_data_004ab8b8_004ab8b8;
static uint8_t alignment_004aaafc[4] CCM1Q_DATA_AT(004aaafc) = {0};
static uint8_t record_bytes_004aab00[16] CCM1Q_DATA_AT(004aab00) = {
    0xc0, 0x08, 0x20, 0x00, 0x00, 0x08, 0x12, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004aab10 CCM1Q_DATA_AT(004aab10) = ref_a0_7_004ab8bc;
static uint8_t alignment_004aab14[4] CCM1Q_DATA_AT(004aab14) = {0};
static uint8_t record_bytes_004aab18[8] CCM1Q_DATA_AT(004aab18) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aab20 CCM1Q_DATA_AT(004aab20) = ref_data_004aa7b8_004aa7b8;
static uint8_t alignment_004aab24[4] CCM1Q_DATA_AT(004aab24) = {0};
static const void * link_address_004aab28 CCM1Q_DATA_AT(004aab28) = ref_data_004ab8c0_004ab8c0;
static uint8_t record_bytes_004aab2c[20] CCM1Q_DATA_AT(004aab2c) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x08, 0x1c, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004aab40 CCM1Q_DATA_AT(004aab40) = ref_a0_8_004ab8c4;
static uint8_t record_bytes_004aab44[20] CCM1Q_DATA_AT(004aab44) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x08, 0x1d, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const void * link_address_004aab58 CCM1Q_DATA_AT(004aab58) = ref_a0_9_004ab8c8;
static uint8_t alignment_004aab5c[4] CCM1Q_DATA_AT(004aab5c) = {0};
static uint8_t record_bytes_004aab60[8] CCM1Q_DATA_AT(004aab60) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aab68 CCM1Q_DATA_AT(004aab68) = ref_data_004aa0d8_004aa0d8;
static uint8_t alignment_004aab6c[4] CCM1Q_DATA_AT(004aab6c) = {0};
static const void * link_address_004aab70 CCM1Q_DATA_AT(004aab70) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aab74[4] CCM1Q_DATA_AT(004aab74) = {0};
static uint8_t record_bytes_004aab78[8] CCM1Q_DATA_AT(004aab78) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aab80 CCM1Q_DATA_AT(004aab80) = ref_data_004aa630_004aa630;
static uint8_t alignment_004aab84[4] CCM1Q_DATA_AT(004aab84) = {0};
static const void * link_address_004aab88 CCM1Q_DATA_AT(004aab88) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aab8c[4] CCM1Q_DATA_AT(004aab8c) = {0};
static uint8_t record_bytes_004aab90[8] CCM1Q_DATA_AT(004aab90) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aab98 CCM1Q_DATA_AT(004aab98) = ref_data_004aa7c8_004aa7c8;
static uint8_t alignment_004aab9c[4] CCM1Q_DATA_AT(004aab9c) = {0};
static const void * link_address_004aaba0 CCM1Q_DATA_AT(004aaba0) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aaba4[4] CCM1Q_DATA_AT(004aaba4) = {0};
static uint8_t record_bytes_004aaba8[8] CCM1Q_DATA_AT(004aaba8) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aabb0 CCM1Q_DATA_AT(004aabb0) = ref_data_004aa828_004aa828;
static uint8_t alignment_004aabb4[4] CCM1Q_DATA_AT(004aabb4) = {0};
static const void * link_address_004aabb8 CCM1Q_DATA_AT(004aabb8) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aabbc[4] CCM1Q_DATA_AT(004aabbc) = {0};
static uint8_t record_bytes_004aabc0[8] CCM1Q_DATA_AT(004aabc0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aabc8 CCM1Q_DATA_AT(004aabc8) = ref_data_004aa0d8_004aa0d8;
static uint8_t alignment_004aabcc[4] CCM1Q_DATA_AT(004aabcc) = {0};
static const void * link_address_004aabd0 CCM1Q_DATA_AT(004aabd0) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aabd4[4] CCM1Q_DATA_AT(004aabd4) = {0};
static uint8_t record_bytes_004aabd8[8] CCM1Q_DATA_AT(004aabd8) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aabe0 CCM1Q_DATA_AT(004aabe0) = ref_data_004aa630_004aa630;
static uint8_t alignment_004aabe4[4] CCM1Q_DATA_AT(004aabe4) = {0};
static const void * link_address_004aabe8 CCM1Q_DATA_AT(004aabe8) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aabec[4] CCM1Q_DATA_AT(004aabec) = {0};
static uint8_t record_bytes_004aabf0[8] CCM1Q_DATA_AT(004aabf0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aabf8 CCM1Q_DATA_AT(004aabf8) = ref_data_004aa7c8_004aa7c8;
static uint8_t alignment_004aabfc[4] CCM1Q_DATA_AT(004aabfc) = {0};
static const void * link_address_004aac00 CCM1Q_DATA_AT(004aac00) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aac04[4] CCM1Q_DATA_AT(004aac04) = {0};
static uint8_t record_bytes_004aac08[8] CCM1Q_DATA_AT(004aac08) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aac10 CCM1Q_DATA_AT(004aac10) = ref_data_004aa828_004aa828;
static uint8_t alignment_004aac14[4] CCM1Q_DATA_AT(004aac14) = {0};
static const void * link_address_004aac18 CCM1Q_DATA_AT(004aac18) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aac1c[4] CCM1Q_DATA_AT(004aac1c) = {0};
static const void * link_address_004aac20 CCM1Q_DATA_AT(004aac20) = ref_data_004aaab8_004aaab8;
static uint8_t alignment_004aac24[4] CCM1Q_DATA_AT(004aac24) = {0};
static const void * link_addresses_004aac28[2] CCM1Q_DATA_AT(004aac28) = { ref_data_004aaad0_004aaad0, ref_data_004aaae8_004aaae8 };
static uint8_t storage_004aac30[8] CCM1Q_DATA_AT(004aac30) = {0};
static const void * link_addresses_004aac38[2] CCM1Q_DATA_AT(004aac38) = { ref_data_004aab00_004aab00, ref_data_004aab18_004aab18 };
static uint8_t storage_004aac40[8] CCM1Q_DATA_AT(004aac40) = {0};
static const void * link_address_004aac48 CCM1Q_DATA_AT(004aac48) = ref_data_004aa968_004aa968;
static uint8_t alignment_004aac4c[4] CCM1Q_DATA_AT(004aac4c) = {0};
static const void * link_address_004aac50 CCM1Q_DATA_AT(004aac50) = ref_data_004aa980_004aa980;
static uint8_t alignment_004aac54[4] CCM1Q_DATA_AT(004aac54) = {0};
static const void * link_address_004aac58 CCM1Q_DATA_AT(004aac58) = ref_data_004aa998_004aa998;
static uint8_t alignment_004aac5c[4] CCM1Q_DATA_AT(004aac5c) = {0};
static const void * link_address_004aac60 CCM1Q_DATA_AT(004aac60) = ref_data_004aaa58_004aaa58;
static uint8_t alignment_004aac64[4] CCM1Q_DATA_AT(004aac64) = {0};
static const void * link_address_004aac68 CCM1Q_DATA_AT(004aac68) = ref_data_004aaa70_004aaa70;
static uint8_t alignment_004aac6c[4] CCM1Q_DATA_AT(004aac6c) = {0};
static const void * link_address_004aac70 CCM1Q_DATA_AT(004aac70) = ref_data_004aaa88_004aaa88;
static uint8_t alignment_004aac74[4] CCM1Q_DATA_AT(004aac74) = {0};
static const void * link_address_004aac78 CCM1Q_DATA_AT(004aac78) = ref_data_004aaaa0_004aaaa0;
static uint8_t alignment_004aac7c[4] CCM1Q_DATA_AT(004aac7c) = {0};
static const void * link_addresses_004aac80[5] CCM1Q_DATA_AT(004aac80) = {
    ref_data_004aa920_004aa920, ref_data_004aa890_004aa890, ref_data_004aa848_004aa848,
    ref_data_004aa8a8_004aa8a8, ref_data_004aa830_004aa830,
};
static uint8_t alignment_004aac94[4] CCM1Q_DATA_AT(004aac94) = {0};
static const void * link_addresses_004aac98[5] CCM1Q_DATA_AT(004aac98) = {
    ref_data_004aa920_004aa920, ref_data_004aa8c0_004aa8c0, ref_data_004aa860_004aa860,
    ref_data_004aa8f0_004aa8f0, ref_data_004aa830_004aa830,
};
static uint8_t alignment_004aacac[4] CCM1Q_DATA_AT(004aacac) = {0};
static const void * link_addresses_004aacb0[5] CCM1Q_DATA_AT(004aacb0) = {
    ref_data_004aa920_004aa920, ref_data_004aa8d8_004aa8d8, ref_data_004aa878_004aa878,
    ref_data_004aa908_004aa908, ref_data_004aa830_004aa830,
};
static uint8_t alignment_004aacc4[4] CCM1Q_DATA_AT(004aacc4) = {0};
static const void * link_addresses_004aacc8[5] CCM1Q_DATA_AT(004aacc8) = {
    ref_data_004aa920_004aa920, ref_data_004aa890_004aa890, ref_data_004aa848_004aa848,
    ref_data_004aa8a8_004aa8a8, ref_data_004aa830_004aa830,
};
static const void * indirect_operand_rules_5 CCM1Q_DATA_AT(004aacdc) = ref_data_004aa950_004aa950;
static uint8_t storage_004aace0[8] CCM1Q_DATA_AT(004aace0) = {0};
static const void * link_addresses_004aace8[5] CCM1Q_DATA_AT(004aace8) = {
    ref_data_004aa920_004aa920, ref_data_004aa8c0_004aa8c0, ref_data_004aa860_004aa860,
    ref_data_004aa8f0_004aa8f0, ref_data_004aa830_004aa830,
};
static const void * indirect_operand_rules_b_5 CCM1Q_DATA_AT(004aacfc) = ref_data_004aa950_004aa950;
static uint8_t storage_004aad00[8] CCM1Q_DATA_AT(004aad00) = {0};
static const void * link_addresses_004aad08[6] CCM1Q_DATA_AT(004aad08) = {
    ref_data_004aa920_004aa920, ref_data_004aa8d8_004aa8d8, ref_data_004aa878_004aa878,
    ref_data_004aa908_004aa908, ref_data_004aa830_004aa830, ref_data_004aa950_004aa950,
};
static uint8_t storage_004aad20[8] CCM1Q_DATA_AT(004aad20) = {0};
static const void * link_address_004aad28 CCM1Q_DATA_AT(004aad28) = ref_data_004aa938_004aa938;
static uint8_t alignment_004aad2c[4] CCM1Q_DATA_AT(004aad2c) = {0};
static uint8_t record_bytes_004aad30[8] CCM1Q_DATA_AT(004aad30) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aad38 CCM1Q_DATA_AT(004aad38) = ref_data_004aac80_004aac80;
static uint8_t alignment_004aad3c[4] CCM1Q_DATA_AT(004aad3c) = {0};
static const void * link_address_004aad40 CCM1Q_DATA_AT(004aad40) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aad44[4] CCM1Q_DATA_AT(004aad44) = {0};
static uint8_t record_bytes_004aad48[8] CCM1Q_DATA_AT(004aad48) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aad50 CCM1Q_DATA_AT(004aad50) = ref_data_004aac80_004aac80;
static uint8_t alignment_004aad54[4] CCM1Q_DATA_AT(004aad54) = {0};
static const void * link_address_004aad58 CCM1Q_DATA_AT(004aad58) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aad5c[4] CCM1Q_DATA_AT(004aad5c) = {0};
static uint8_t record_bytes_004aad60[8] CCM1Q_DATA_AT(004aad60) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aad68 CCM1Q_DATA_AT(004aad68) = ref_data_004aac98_004aac98;
static uint8_t alignment_004aad6c[4] CCM1Q_DATA_AT(004aad6c) = {0};
static const void * link_address_004aad70 CCM1Q_DATA_AT(004aad70) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aad74[4] CCM1Q_DATA_AT(004aad74) = {0};
static uint8_t record_bytes_004aad78[8] CCM1Q_DATA_AT(004aad78) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aad80 CCM1Q_DATA_AT(004aad80) = ref_data_004aac80_004aac80;
static uint8_t alignment_004aad84[4] CCM1Q_DATA_AT(004aad84) = {0};
static const void * link_address_004aad88 CCM1Q_DATA_AT(004aad88) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aad8c[4] CCM1Q_DATA_AT(004aad8c) = {0};
static uint8_t record_bytes_004aad90[8] CCM1Q_DATA_AT(004aad90) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aad98 CCM1Q_DATA_AT(004aad98) = ref_data_004aac98_004aac98;
static uint8_t alignment_004aad9c[4] CCM1Q_DATA_AT(004aad9c) = {0};
static const void * link_address_004aada0 CCM1Q_DATA_AT(004aada0) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004aada4[12] CCM1Q_DATA_AT(004aada4) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aadb0 CCM1Q_DATA_AT(004aadb0) = ref_data_004aac80_004aac80;
static uint8_t alignment_004aadb4[4] CCM1Q_DATA_AT(004aadb4) = {0};
static const void * link_address_004aadb8 CCM1Q_DATA_AT(004aadb8) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004aadbc[12] CCM1Q_DATA_AT(004aadbc) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aadc8 CCM1Q_DATA_AT(004aadc8) = ref_data_004aac98_004aac98;
static uint8_t alignment_004aadcc[4] CCM1Q_DATA_AT(004aadcc) = {0};
static const void * link_address_004aadd0 CCM1Q_DATA_AT(004aadd0) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004aadd4[12] CCM1Q_DATA_AT(004aadd4) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aade0 CCM1Q_DATA_AT(004aade0) = ref_data_004aac80_004aac80;
static uint8_t alignment_004aade4[4] CCM1Q_DATA_AT(004aade4) = {0};
static const void * link_address_004aade8 CCM1Q_DATA_AT(004aade8) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004aadec[12] CCM1Q_DATA_AT(004aadec) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x11, 0x28, 0x00, 0x00 };
static const void * link_address_004aadf8 CCM1Q_DATA_AT(004aadf8) = ref_data_004aac80_004aac80;
static uint8_t alignment_004aadfc[4] CCM1Q_DATA_AT(004aadfc) = {0};
static const void * link_address_004aae00 CCM1Q_DATA_AT(004aae00) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004aae04[12] CCM1Q_DATA_AT(004aae04) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x11, 0x28, 0x00, 0x00 };
static const void * link_address_004aae10 CCM1Q_DATA_AT(004aae10) = ref_data_004aac98_004aac98;
static uint8_t alignment_004aae14[4] CCM1Q_DATA_AT(004aae14) = {0};
static const void * link_address_004aae18 CCM1Q_DATA_AT(004aae18) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004aae1c[12] CCM1Q_DATA_AT(004aae1c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x11, 0x28, 0x00, 0x00 };
static const void * link_address_004aae28 CCM1Q_DATA_AT(004aae28) = ref_data_004aacb0_004aacb0;
static uint8_t alignment_004aae2c[4] CCM1Q_DATA_AT(004aae2c) = {0};
static const void * link_address_004aae30 CCM1Q_DATA_AT(004aae30) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004aae34[12] CCM1Q_DATA_AT(004aae34) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0xe0, 0x07, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aae40 CCM1Q_DATA_AT(004aae40) = ref_data_004aac80_004aac80;
static uint8_t alignment_004aae44[4] CCM1Q_DATA_AT(004aae44) = {0};
static const void * link_address_004aae48 CCM1Q_DATA_AT(004aae48) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aae4c[4] CCM1Q_DATA_AT(004aae4c) = {0};
static uint8_t record_bytes_004aae50[8] CCM1Q_DATA_AT(004aae50) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aae58 CCM1Q_DATA_AT(004aae58) = ref_data_004aacc8_004aacc8;
static uint8_t alignment_004aae5c[4] CCM1Q_DATA_AT(004aae5c) = {0};
static const void * link_address_004aae60 CCM1Q_DATA_AT(004aae60) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aae64[4] CCM1Q_DATA_AT(004aae64) = {0};
static uint8_t record_bytes_004aae68[8] CCM1Q_DATA_AT(004aae68) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aae70 CCM1Q_DATA_AT(004aae70) = ref_data_004aacc8_004aacc8;
static uint8_t alignment_004aae74[4] CCM1Q_DATA_AT(004aae74) = {0};
static const void * link_address_004aae78 CCM1Q_DATA_AT(004aae78) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aae7c[4] CCM1Q_DATA_AT(004aae7c) = {0};
static uint8_t record_bytes_004aae80[8] CCM1Q_DATA_AT(004aae80) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aae88 CCM1Q_DATA_AT(004aae88) = ref_data_004aace8_004aace8;
static uint8_t alignment_004aae8c[4] CCM1Q_DATA_AT(004aae8c) = {0};
static const void * link_address_004aae90 CCM1Q_DATA_AT(004aae90) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aae94[4] CCM1Q_DATA_AT(004aae94) = {0};
static uint8_t record_bytes_004aae98[8] CCM1Q_DATA_AT(004aae98) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aaea0 CCM1Q_DATA_AT(004aaea0) = ref_data_004aacc8_004aacc8;
static uint8_t alignment_004aaea4[4] CCM1Q_DATA_AT(004aaea4) = {0};
static const void * link_address_004aaea8 CCM1Q_DATA_AT(004aaea8) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aaeac[4] CCM1Q_DATA_AT(004aaeac) = {0};
static uint8_t record_bytes_004aaeb0[8] CCM1Q_DATA_AT(004aaeb0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aaeb8 CCM1Q_DATA_AT(004aaeb8) = ref_data_004aace8_004aace8;
static uint8_t alignment_004aaebc[4] CCM1Q_DATA_AT(004aaebc) = {0};
static const void * link_address_004aaec0 CCM1Q_DATA_AT(004aaec0) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004aaec4[12] CCM1Q_DATA_AT(004aaec4) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aaed0 CCM1Q_DATA_AT(004aaed0) = ref_data_004aacc8_004aacc8;
static uint8_t alignment_004aaed4[4] CCM1Q_DATA_AT(004aaed4) = {0};
static const void * link_address_004aaed8 CCM1Q_DATA_AT(004aaed8) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004aaedc[12] CCM1Q_DATA_AT(004aaedc) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aaee8 CCM1Q_DATA_AT(004aaee8) = ref_data_004aace8_004aace8;
static uint8_t alignment_004aaeec[4] CCM1Q_DATA_AT(004aaeec) = {0};
static const void * link_address_004aaef0 CCM1Q_DATA_AT(004aaef0) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004aaef4[12] CCM1Q_DATA_AT(004aaef4) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aaf00 CCM1Q_DATA_AT(004aaf00) = ref_data_004aacc8_004aacc8;
static uint8_t alignment_004aaf04[4] CCM1Q_DATA_AT(004aaf04) = {0};
static const void * link_address_004aaf08 CCM1Q_DATA_AT(004aaf08) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004aaf0c[12] CCM1Q_DATA_AT(004aaf0c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x11, 0x28, 0x00, 0x00 };
static const void * link_address_004aaf18 CCM1Q_DATA_AT(004aaf18) = ref_data_004aacc8_004aacc8;
static uint8_t alignment_004aaf1c[4] CCM1Q_DATA_AT(004aaf1c) = {0};
static const void * link_address_004aaf20 CCM1Q_DATA_AT(004aaf20) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004aaf24[12] CCM1Q_DATA_AT(004aaf24) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x11, 0x28, 0x00, 0x00 };
static const void * link_address_004aaf30 CCM1Q_DATA_AT(004aaf30) = ref_data_004aace8_004aace8;
static uint8_t alignment_004aaf34[4] CCM1Q_DATA_AT(004aaf34) = {0};
static const void * link_address_004aaf38 CCM1Q_DATA_AT(004aaf38) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004aaf3c[12] CCM1Q_DATA_AT(004aaf3c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x11, 0x28, 0x00, 0x00 };
static const void * link_address_004aaf48 CCM1Q_DATA_AT(004aaf48) = ref_data_004aad08_004aad08;
static uint8_t alignment_004aaf4c[4] CCM1Q_DATA_AT(004aaf4c) = {0};
static const void * link_address_004aaf50 CCM1Q_DATA_AT(004aaf50) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004aaf54[12] CCM1Q_DATA_AT(004aaf54) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0xe0, 0x07, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004aaf60 CCM1Q_DATA_AT(004aaf60) = ref_data_004aacc8_004aacc8;
static uint8_t alignment_004aaf64[4] CCM1Q_DATA_AT(004aaf64) = {0};
static const void * link_address_004aaf68 CCM1Q_DATA_AT(004aaf68) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004aaf6c[4] CCM1Q_DATA_AT(004aaf6c) = {0};
static const void * link_addresses_004aaf70[5] CCM1Q_DATA_AT(004aaf70) = {
    ref_data_004aaab8_004aaab8, ref_data_004aa9e0_004aa9e0, ref_data_004aa968_004aa968,
    ref_data_004aae50_004aae50, ref_data_004a92b0_004a92b0,
};
static uint8_t alignment_004aaf84[4] CCM1Q_DATA_AT(004aaf84) = {0};
static const void * link_addresses_004aaf88[7] CCM1Q_DATA_AT(004aaf88) = {
    ref_data_004aaad0_004aaad0, ref_data_004aaae8_004aaae8, ref_data_004aa9f8_004aa9f8,
    ref_data_004aa980_004aa980, ref_data_004aae68_004aae68, ref_data_004a9310_004a9310,
    ref_data_004a9570_004a9570,
};
static uint8_t storage_004aafa4[4] CCM1Q_DATA_AT(004aafa4) = {0};
static const void * link_addresses_004aafa8[7] CCM1Q_DATA_AT(004aafa8) = {
    ref_data_004aab00_004aab00, ref_data_004aab18_004aab18, ref_data_004aaa10_004aaa10,
    ref_data_004aa998_004aa998, ref_data_004aae98_004aae98, ref_data_004a9370_004a9370,
    ref_data_004a95a8_004a95a8,
};
static uint8_t alignment_004aafc4[4] CCM1Q_DATA_AT(004aafc4) = {0};
static const void * link_addresses_004aafc8[3] CCM1Q_DATA_AT(004aafc8) = { ref_data_004aaa28_004aaa28, ref_data_004aa9b0_004aa9b0, ref_data_004aaec8_004aaec8 };
static uint8_t alignment_004aafd4[4] CCM1Q_DATA_AT(004aafd4) = {0};
static const void * link_address_004aafd8 CCM1Q_DATA_AT(004aafd8) = ref_data_004aaec8_004aaec8;
static uint8_t alignment_004aafdc[4] CCM1Q_DATA_AT(004aafdc) = {0};
static const void * link_address_004aafe0 CCM1Q_DATA_AT(004aafe0) = ref_data_004aaee0_004aaee0;
static uint8_t alignment_004aafe4[4] CCM1Q_DATA_AT(004aafe4) = {0};
static const void * link_addresses_004aafe8[4] CCM1Q_DATA_AT(004aafe8) = {
    ref_data_004aab30_004aab30, ref_data_004aaa28_004aaa28, ref_data_004aa9b0_004aa9b0,
    ref_data_004aaec8_004aaec8,
};
static uint8_t alignment_004aaff8[8] CCM1Q_DATA_AT(004aaff8) = {0};
static const void * link_addresses_004ab000[4] CCM1Q_DATA_AT(004ab000) = {
    ref_data_004aab48_004aab48, ref_data_004aaa40_004aaa40, ref_data_004aa9c8_004aa9c8,
    ref_data_004aaee0_004aaee0,
};
static uint8_t storage_004ab010[8] CCM1Q_DATA_AT(004ab010) = {0};
static const void * link_addresses_004ab018[3] CCM1Q_DATA_AT(004ab018) = { ref_data_004aaa28_004aaa28, ref_data_004aa9b0_004aa9b0, ref_data_004aada8_004aada8 };
static uint8_t alignment_004ab024[4] CCM1Q_DATA_AT(004ab024) = {0};
static const void * link_addresses_004ab028[3] CCM1Q_DATA_AT(004ab028) = { ref_data_004aaa40_004aaa40, ref_data_004aa9c8_004aa9c8, ref_data_004aadc0_004aadc0 };
static uint8_t alignment_004ab034[4] CCM1Q_DATA_AT(004ab034) = {0};
static uint8_t record_bytes_004ab038[8] CCM1Q_DATA_AT(004ab038) = { 0x08, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004ab040 CCM1Q_DATA_AT(004ab040) = ref_data_004aaf70_004aaf70;
static uint8_t alignment_004ab044[4] CCM1Q_DATA_AT(004ab044) = {0};
static const void * link_address_004ab048 CCM1Q_DATA_AT(004ab048) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004ab04c[4] CCM1Q_DATA_AT(004ab04c) = {0};
static uint8_t record_bytes_004ab050[8] CCM1Q_DATA_AT(004ab050) = { 0x20, 0x04, 0x10, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004ab058 CCM1Q_DATA_AT(004ab058) = ref_data_004aaf88_004aaf88;
static uint8_t alignment_004ab05c[4] CCM1Q_DATA_AT(004ab05c) = {0};
static const void * link_address_004ab060 CCM1Q_DATA_AT(004ab060) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004ab064[4] CCM1Q_DATA_AT(004ab064) = {0};
static const void * link_address_004ab068 CCM1Q_DATA_AT(004ab068) = ref_data_004ab038_004ab038;
static uint8_t alignment_004ab06c[4] CCM1Q_DATA_AT(004ab06c) = {0};
static const void * link_address_004ab070 CCM1Q_DATA_AT(004ab070) = ref_data_004ab050_004ab050;
static uint8_t alignment_004ab074[4] CCM1Q_DATA_AT(004ab074) = {0};
static const void * link_addresses_004ab078[5] CCM1Q_DATA_AT(004ab078) = {
    ref_data_004aaab8_004aaab8, ref_data_004aa9e0_004aa9e0, ref_data_004aa968_004aa968,
    ref_data_004aae50_004aae50, ref_data_004a92b0_004a92b0,
};
static uint8_t alignment_004ab08c[4] CCM1Q_DATA_AT(004ab08c) = {0};
static uint8_t record_bytes_004ab090[8] CCM1Q_DATA_AT(004ab090) = { 0x04, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004ab098 CCM1Q_DATA_AT(004ab098) = ref_data_004ab078_004ab078;
static uint8_t alignment_004ab09c[4] CCM1Q_DATA_AT(004ab09c) = {0};
static const void * link_address_004ab0a0 CCM1Q_DATA_AT(004ab0a0) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004ab0a4[4] CCM1Q_DATA_AT(004ab0a4) = {0};
static uint8_t record_bytes_004ab0a8[8] CCM1Q_DATA_AT(004ab0a8) = { 0x08, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004ab0b0 CCM1Q_DATA_AT(004ab0b0) = ref_data_004ab078_004ab078;
static uint8_t alignment_004ab0b4[4] CCM1Q_DATA_AT(004ab0b4) = {0};
static const void * link_address_004ab0b8 CCM1Q_DATA_AT(004ab0b8) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004ab0bc[4] CCM1Q_DATA_AT(004ab0bc) = {0};
static const void * link_address_004ab0c0 CCM1Q_DATA_AT(004ab0c0) = ref_data_004ab090_004ab090;
static uint8_t alignment_004ab0c4[4] CCM1Q_DATA_AT(004ab0c4) = {0};
static const void * link_address_004ab0c8 CCM1Q_DATA_AT(004ab0c8) = ref_data_004ab0a8_004ab0a8;
static uint8_t alignment_004ab0cc[4] CCM1Q_DATA_AT(004ab0cc) = {0};
static const void * link_addresses_004ab0d0[6] CCM1Q_DATA_AT(004ab0d0) = {
    ref_data_004aaad0_004aaad0, ref_data_004aaae8_004aaae8, ref_data_004aa9f8_004aa9f8,
    ref_data_004aa980_004aa980, ref_data_004aae68_004aae68, ref_data_004a9310_004a9310,
};
static uint8_t alignment_004ab0e8[8] CCM1Q_DATA_AT(004ab0e8) = {0};
static uint8_t record_bytes_004ab0f0[8] CCM1Q_DATA_AT(004ab0f0) = { 0x10, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004ab0f8 CCM1Q_DATA_AT(004ab0f8) = ref_data_004ab0d0_004ab0d0;
static uint8_t alignment_004ab0fc[4] CCM1Q_DATA_AT(004ab0fc) = {0};
static const void * link_address_004ab100 CCM1Q_DATA_AT(004ab100) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004ab104[4] CCM1Q_DATA_AT(004ab104) = {0};
static uint8_t record_bytes_004ab108[8] CCM1Q_DATA_AT(004ab108) = { 0x20, 0x04, 0x10, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004ab110 CCM1Q_DATA_AT(004ab110) = ref_data_004ab0d0_004ab0d0;
static uint8_t alignment_004ab114[4] CCM1Q_DATA_AT(004ab114) = {0};
static const void * link_address_004ab118 CCM1Q_DATA_AT(004ab118) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004ab11c[4] CCM1Q_DATA_AT(004ab11c) = {0};
static const void * link_address_004ab120 CCM1Q_DATA_AT(004ab120) = ref_data_004ab0f0_004ab0f0;
static uint8_t alignment_004ab124[4] CCM1Q_DATA_AT(004ab124) = {0};
static const void * link_address_004ab128 CCM1Q_DATA_AT(004ab128) = ref_data_004ab108_004ab108;
static uint8_t storage_004ab12c[4] CCM1Q_DATA_AT(004ab12c) = {0};
static const void * link_addresses_004ab130[6] CCM1Q_DATA_AT(004ab130) = {
    ref_data_004aab00_004aab00, ref_data_004aab18_004aab18, ref_data_004aaa10_004aaa10,
    ref_data_004aa998_004aa998, ref_data_004aae98_004aae98, ref_data_004a9370_004a9370,
};
static uint8_t alignment_004ab148[8] CCM1Q_DATA_AT(004ab148) = {0};
static uint8_t record_bytes_004ab150[8] CCM1Q_DATA_AT(004ab150) = { 0x40, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004ab158 CCM1Q_DATA_AT(004ab158) = ref_data_004ab130_004ab130;
static uint8_t alignment_004ab15c[4] CCM1Q_DATA_AT(004ab15c) = {0};
static const void * link_address_004ab160 CCM1Q_DATA_AT(004ab160) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004ab164[4] CCM1Q_DATA_AT(004ab164) = {0};
static uint8_t record_bytes_004ab168[8] CCM1Q_DATA_AT(004ab168) = { 0x80, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004ab170 CCM1Q_DATA_AT(004ab170) = ref_data_004ab130_004ab130;
static uint8_t alignment_004ab174[4] CCM1Q_DATA_AT(004ab174) = {0};
static const void * link_address_004ab178 CCM1Q_DATA_AT(004ab178) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004ab17c[4] CCM1Q_DATA_AT(004ab17c) = {0};
static const void * link_address_004ab180 CCM1Q_DATA_AT(004ab180) = ref_data_004ab150_004ab150;
static uint8_t alignment_004ab184[4] CCM1Q_DATA_AT(004ab184) = {0};
static const void * link_address_004ab188 CCM1Q_DATA_AT(004ab188) = ref_data_004ab168_004ab168;
static uint8_t alignment_004ab18c[4] CCM1Q_DATA_AT(004ab18c) = {0};
static const void * link_addresses_004ab190[4] CCM1Q_DATA_AT(004ab190) = {
    ref_data_004aa9e0_004aa9e0, ref_data_004aa968_004aa968, ref_data_004aad30_004aad30,
    ref_data_004a92b0_004a92b0,
};
static uint8_t record_bytes_004ab1a0[16] CCM1Q_DATA_AT(004ab1a0) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00,
    0x00, 0x28, 0x00, 0x00,
};
static const void * link_address_004ab1b0 CCM1Q_DATA_AT(004ab1b0) = ref_data_004ab190_004ab190;
static uint8_t alignment_004ab1b4[4] CCM1Q_DATA_AT(004ab1b4) = {0};
static const void * link_address_004ab1b8 CCM1Q_DATA_AT(004ab1b8) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004ab1bc[4] CCM1Q_DATA_AT(004ab1bc) = {0};
static uint8_t record_bytes_004ab1c0[8] CCM1Q_DATA_AT(004ab1c0) = { 0x08, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004ab1c8 CCM1Q_DATA_AT(004ab1c8) = ref_data_004ab190_004ab190;
static uint8_t alignment_004ab1cc[4] CCM1Q_DATA_AT(004ab1cc) = {0};
static const void * link_address_004ab1d0 CCM1Q_DATA_AT(004ab1d0) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004ab1d4[4] CCM1Q_DATA_AT(004ab1d4) = {0};
static const void * link_address_004ab1d8 CCM1Q_DATA_AT(004ab1d8) = ref_data_004ab1a8_004ab1a8;
static uint8_t alignment_004ab1dc[4] CCM1Q_DATA_AT(004ab1dc) = {0};
static const void * link_address_004ab1e0 CCM1Q_DATA_AT(004ab1e0) = ref_data_004ab1c0_004ab1c0;
static uint8_t alignment_004ab1e4[4] CCM1Q_DATA_AT(004ab1e4) = {0};
static const void * link_addresses_004ab1e8[4] CCM1Q_DATA_AT(004ab1e8) = {
    ref_data_004aa9f8_004aa9f8, ref_data_004aa980_004aa980, ref_data_004aad48_004aad48,
    ref_data_004a9310_004a9310,
};
static uint8_t alignment_004ab1f8[8] CCM1Q_DATA_AT(004ab1f8) = {0};
static uint8_t record_bytes_004ab200[8] CCM1Q_DATA_AT(004ab200) = { 0x10, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004ab208 CCM1Q_DATA_AT(004ab208) = ref_data_004ab1e8_004ab1e8;
static uint8_t alignment_004ab20c[4] CCM1Q_DATA_AT(004ab20c) = {0};
static const void * link_address_004ab210 CCM1Q_DATA_AT(004ab210) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004ab214[4] CCM1Q_DATA_AT(004ab214) = {0};
static uint8_t record_bytes_004ab218[8] CCM1Q_DATA_AT(004ab218) = { 0x20, 0x04, 0x10, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004ab220 CCM1Q_DATA_AT(004ab220) = ref_data_004ab1e8_004ab1e8;
static uint8_t alignment_004ab224[4] CCM1Q_DATA_AT(004ab224) = {0};
static const void * link_address_004ab228 CCM1Q_DATA_AT(004ab228) = ref_data_004a8d7c_004a8d7c;
static uint8_t storage_004ab22c[4] CCM1Q_DATA_AT(004ab22c) = {0};
static const void * link_address_004ab230 CCM1Q_DATA_AT(004ab230) = ref_data_004ab200_004ab200;
static uint8_t alignment_004ab234[4] CCM1Q_DATA_AT(004ab234) = {0};
static const void * link_address_004ab238 CCM1Q_DATA_AT(004ab238) = ref_data_004ab218_004ab218;
static uint8_t alignment_004ab23c[4] CCM1Q_DATA_AT(004ab23c) = {0};
static const void * link_addresses_004ab240[4] CCM1Q_DATA_AT(004ab240) = {
    ref_data_004aaa10_004aaa10, ref_data_004aa998_004aa998, ref_data_004aad78_004aad78,
    ref_data_004a9370_004a9370,
};
static uint8_t record_bytes_004ab250[16] CCM1Q_DATA_AT(004ab250) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00,
    0x00, 0x28, 0x00, 0x00,
};
static const void * link_address_004ab260 CCM1Q_DATA_AT(004ab260) = ref_data_004ab240_004ab240;
static uint8_t alignment_004ab264[4] CCM1Q_DATA_AT(004ab264) = {0};
static const void * link_address_004ab268 CCM1Q_DATA_AT(004ab268) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004ab26c[4] CCM1Q_DATA_AT(004ab26c) = {0};
static uint8_t record_bytes_004ab270[8] CCM1Q_DATA_AT(004ab270) = { 0x80, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004ab278 CCM1Q_DATA_AT(004ab278) = ref_data_004ab240_004ab240;
static uint8_t alignment_004ab27c[4] CCM1Q_DATA_AT(004ab27c) = {0};
static const void * link_address_004ab280 CCM1Q_DATA_AT(004ab280) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004ab284[4] CCM1Q_DATA_AT(004ab284) = {0};
static const void * link_address_004ab288 CCM1Q_DATA_AT(004ab288) = ref_data_004ab258_004ab258;
static uint8_t alignment_004ab28c[4] CCM1Q_DATA_AT(004ab28c) = {0};
static const void * link_address_004ab290 CCM1Q_DATA_AT(004ab290) = ref_data_004ab270_004ab270;
static uint8_t alignment_004ab294[4] CCM1Q_DATA_AT(004ab294) = {0};
static const void * link_addresses_004ab298[3] CCM1Q_DATA_AT(004ab298) = { ref_data_004aaa28_004aaa28, ref_data_004aa9b0_004aa9b0, ref_data_004aada8_004aada8 };
static uint8_t alignment_004ab2a4[4] CCM1Q_DATA_AT(004ab2a4) = {0};
static const void * link_address_004ab2a8 CCM1Q_DATA_AT(004ab2a8) = ref_data_004aadc0_004aadc0;
static uint8_t alignment_004ab2ac[4] CCM1Q_DATA_AT(004ab2ac) = {0};
static const void * link_addresses_004ab2b0[3] CCM1Q_DATA_AT(004ab2b0) = { ref_data_004aa9e0_004aa9e0, ref_data_004aa968_004aa968, ref_data_004aad30_004aad30 };
static uint8_t alignment_004ab2bc[4] CCM1Q_DATA_AT(004ab2bc) = {0};
static const void * link_addresses_004ab2c0[3] CCM1Q_DATA_AT(004ab2c0) = { ref_data_004aa9f8_004aa9f8, ref_data_004aa980_004aa980, ref_data_004aad48_004aad48 };
static uint8_t alignment_004ab2cc[4] CCM1Q_DATA_AT(004ab2cc) = {0};
static const void * link_address_004ab2d0 CCM1Q_DATA_AT(004ab2d0) = ref_data_004aad60_004aad60;
static uint8_t alignment_004ab2d4[4] CCM1Q_DATA_AT(004ab2d4) = {0};
static uint8_t record_bytes_004ab2d8[8] CCM1Q_DATA_AT(004ab2d8) = { 0x10, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004ab2e0 CCM1Q_DATA_AT(004ab2e0) = ref_data_004ab2c0_004ab2c0;
static uint8_t alignment_004ab2e4[4] CCM1Q_DATA_AT(004ab2e4) = {0};
static const void * link_address_004ab2e8 CCM1Q_DATA_AT(004ab2e8) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004ab2ec[4] CCM1Q_DATA_AT(004ab2ec) = {0};
static uint8_t record_bytes_004ab2f0[8] CCM1Q_DATA_AT(004ab2f0) = { 0x20, 0x04, 0x10, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004ab2f8 CCM1Q_DATA_AT(004ab2f8) = ref_data_004ab2c0_004ab2c0;
static uint8_t alignment_004ab2fc[4] CCM1Q_DATA_AT(004ab2fc) = {0};
static const void * link_address_004ab300 CCM1Q_DATA_AT(004ab300) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004ab304[4] CCM1Q_DATA_AT(004ab304) = {0};
static const void * link_address_004ab308 CCM1Q_DATA_AT(004ab308) = ref_data_004ab2d8_004ab2d8;
static uint8_t alignment_004ab30c[4] CCM1Q_DATA_AT(004ab30c) = {0};
static const void * link_address_004ab310 CCM1Q_DATA_AT(004ab310) = ref_data_004ab2f0_004ab2f0;
static uint8_t alignment_004ab314[4] CCM1Q_DATA_AT(004ab314) = {0};
static const void * link_addresses_004ab318[3] CCM1Q_DATA_AT(004ab318) = { ref_data_004aaa10_004aaa10, ref_data_004aa998_004aa998, ref_data_004aad78_004aad78 };
static uint8_t alignment_004ab324[4] CCM1Q_DATA_AT(004ab324) = {0};
static const void * link_address_004ab328 CCM1Q_DATA_AT(004ab328) = ref_data_004aad90_004aad90;
static uint8_t alignment_004ab32c[4] CCM1Q_DATA_AT(004ab32c) = {0};
static const void * link_address_004ab330 CCM1Q_DATA_AT(004ab330) = ref_data_004aaef8_004aaef8;
static uint8_t alignment_004ab334[4] CCM1Q_DATA_AT(004ab334) = {0};
static const void * link_address_004ab338 CCM1Q_DATA_AT(004ab338) = ref_data_004aaf10_004aaf10;
static uint8_t alignment_004ab33c[4] CCM1Q_DATA_AT(004ab33c) = {0};
static const void * link_address_004ab340 CCM1Q_DATA_AT(004ab340) = ref_data_004aaf28_004aaf28;
static uint8_t alignment_004ab344[4] CCM1Q_DATA_AT(004ab344) = {0};
static const void * link_address_004ab348 CCM1Q_DATA_AT(004ab348) = ref_data_004aaf40_004aaf40;
static uint8_t alignment_004ab34c[4] CCM1Q_DATA_AT(004ab34c) = {0};
static const void * link_address_004ab350 CCM1Q_DATA_AT(004ab350) = ref_data_004aadf0_004aadf0;
static uint8_t alignment_004ab354[4] CCM1Q_DATA_AT(004ab354) = {0};
static const void * link_address_004ab358 CCM1Q_DATA_AT(004ab358) = ref_data_004aae08_004aae08;
static uint8_t alignment_004ab35c[4] CCM1Q_DATA_AT(004ab35c) = {0};
static const void * link_address_004ab360 CCM1Q_DATA_AT(004ab360) = ref_data_004aae20_004aae20;
static uint8_t alignment_004ab364[4] CCM1Q_DATA_AT(004ab364) = {0};
static const void * link_address_004ab368 CCM1Q_DATA_AT(004ab368) = ref_data_004aaf58_004aaf58;
static uint8_t record_bytes_004ab36c[12] CCM1Q_DATA_AT(004ab36c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0xe0, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004ab378 CCM1Q_DATA_AT(004ab378) = ref_data_004ab368_004ab368;
static uint8_t alignment_004ab37c[4] CCM1Q_DATA_AT(004ab37c) = {0};
static const void * link_address_004ab380 CCM1Q_DATA_AT(004ab380) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004ab384[12] CCM1Q_DATA_AT(004ab384) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004ab390 CCM1Q_DATA_AT(004ab390) = ref_data_004ab368_004ab368;
static uint8_t alignment_004ab394[4] CCM1Q_DATA_AT(004ab394) = {0};
static const void * link_address_004ab398 CCM1Q_DATA_AT(004ab398) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004ab39c[4] CCM1Q_DATA_AT(004ab39c) = {0};
static const void * link_address_004ab3a0 CCM1Q_DATA_AT(004ab3a0) = ref_data_004ab370_004ab370;
static uint8_t alignment_004ab3a4[4] CCM1Q_DATA_AT(004ab3a4) = {0};
static const void * link_address_004ab3a8 CCM1Q_DATA_AT(004ab3a8) = ref_data_004ab388_004ab388;
static uint8_t alignment_004ab3ac[4] CCM1Q_DATA_AT(004ab3ac) = {0};
static const void * link_address_004ab3b0 CCM1Q_DATA_AT(004ab3b0) = ref_data_004aae38_004aae38;
static uint8_t alignment_004ab3b4[4] CCM1Q_DATA_AT(004ab3b4) = {0};
static const void * link_addresses_004ab3b8[3] CCM1Q_DATA_AT(004ab3b8) = { ref_data_004aab90_004aab90, ref_data_004aab78_004aab78, ref_data_004aab60_004aab60 };
static const void * transparent_value_rules_3 CCM1Q_DATA_AT(004ab3c4) = ref_data_004aaba8_004aaba8;
static uint8_t alignment_004ab3c8[8] CCM1Q_DATA_AT(004ab3c8) = {0};
static const void * link_addresses_004ab3d0[3] CCM1Q_DATA_AT(004ab3d0) = { ref_data_004aabf0_004aabf0, ref_data_004aabd8_004aabd8, ref_data_004aabc0_004aabc0 };
static const void * transparent_long_value_rules_3 CCM1Q_DATA_AT(004ab3dc) = ref_data_004aac08_004aac08;
static uint8_t record_bytes_004ab3e0[16] CCM1Q_DATA_AT(004ab3e0) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00,
    0x00, 0x13, 0x00, 0x00,
};
static const void * link_address_004ab3f0 CCM1Q_DATA_AT(004ab3f0) = ref_data_004a97a8_004a97a8;
static uint8_t alignment_004ab3f4[4] CCM1Q_DATA_AT(004ab3f4) = {0};
static const void * link_address_004ab3f8 CCM1Q_DATA_AT(004ab3f8) = ref_data_004ab8cc_004ab8cc;
static uint8_t record_bytes_004ab3fc[12] CCM1Q_DATA_AT(004ab3fc) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00 };
static const void * link_address_004ab408 CCM1Q_DATA_AT(004ab408) = ref_data_004a97b0_004a97b0;
static uint8_t alignment_004ab40c[4] CCM1Q_DATA_AT(004ab40c) = {0};
static const void * link_address_004ab410 CCM1Q_DATA_AT(004ab410) = ref_data_004ab8d0_004ab8d0;
static uint8_t record_bytes_004ab414[12] CCM1Q_DATA_AT(004ab414) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00 };
static const void * link_address_004ab420 CCM1Q_DATA_AT(004ab420) = ref_data_004a97a8_004a97a8;
static uint8_t alignment_004ab424[4] CCM1Q_DATA_AT(004ab424) = {0};
static const void * link_address_004ab428 CCM1Q_DATA_AT(004ab428) = ref_data_004ab8d4_004ab8d4;
static uint8_t record_bytes_004ab42c[12] CCM1Q_DATA_AT(004ab42c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00 };
static const void * link_address_004ab438 CCM1Q_DATA_AT(004ab438) = ref_data_004a97b0_004a97b0;
static uint8_t alignment_004ab43c[4] CCM1Q_DATA_AT(004ab43c) = {0};
static const void * link_address_004ab440 CCM1Q_DATA_AT(004ab440) = ref_data_004ab8d8_004ab8d8;
static uint8_t record_bytes_004ab444[12] CCM1Q_DATA_AT(004ab444) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00 };
static const void * link_address_004ab450 CCM1Q_DATA_AT(004ab450) = ref_data_004a97a8_004a97a8;
static uint8_t alignment_004ab454[4] CCM1Q_DATA_AT(004ab454) = {0};
static const void * link_address_004ab458 CCM1Q_DATA_AT(004ab458) = ref_data_004ab8dc_004ab8dc;
static uint8_t record_bytes_004ab45c[12] CCM1Q_DATA_AT(004ab45c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00 };
static const void * link_address_004ab468 CCM1Q_DATA_AT(004ab468) = ref_data_004a97b0_004a97b0;
static uint8_t alignment_004ab46c[4] CCM1Q_DATA_AT(004ab46c) = {0};
static const void * link_address_004ab470 CCM1Q_DATA_AT(004ab470) = ref_data_004ab8e0_004ab8e0;
static uint8_t record_bytes_004ab474[12] CCM1Q_DATA_AT(004ab474) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00 };
static const void * link_address_004ab480 CCM1Q_DATA_AT(004ab480) = ref_data_004a97b8_004a97b8;
static uint8_t alignment_004ab484[4] CCM1Q_DATA_AT(004ab484) = {0};
static const void * link_address_004ab488 CCM1Q_DATA_AT(004ab488) = ref_data_004ab8e4_004ab8e4;
static uint8_t alignment_004ab48c[4] CCM1Q_DATA_AT(004ab48c) = {0};
static const void * link_address_004ab490 CCM1Q_DATA_AT(004ab490) = ref_data_004ab3e8_004ab3e8;
static uint8_t storage_004ab494[4] CCM1Q_DATA_AT(004ab494) = {0};
static const void * link_address_004ab498 CCM1Q_DATA_AT(004ab498) = ref_data_004ab400_004ab400;
static uint8_t alignment_004ab49c[4] CCM1Q_DATA_AT(004ab49c) = {0};
static const void * link_address_004ab4a0 CCM1Q_DATA_AT(004ab4a0) = ref_data_004ab418_004ab418;
static uint8_t alignment_004ab4a4[4] CCM1Q_DATA_AT(004ab4a4) = {0};
static const void * link_address_004ab4a8 CCM1Q_DATA_AT(004ab4a8) = ref_data_004ab430_004ab430;
static uint8_t alignment_004ab4ac[4] CCM1Q_DATA_AT(004ab4ac) = {0};
static const void * link_address_004ab4b0 CCM1Q_DATA_AT(004ab4b0) = ref_data_004ab448_004ab448;
static uint8_t alignment_004ab4b4[4] CCM1Q_DATA_AT(004ab4b4) = {0};
static const void * link_address_004ab4b8 CCM1Q_DATA_AT(004ab4b8) = ref_data_004ab460_004ab460;
static uint8_t alignment_004ab4bc[4] CCM1Q_DATA_AT(004ab4bc) = {0};
static const void * link_address_004ab4c0 CCM1Q_DATA_AT(004ab4c0) = ref_data_004ab478_004ab478;
static uint8_t alignment_004ab4c4[4] CCM1Q_DATA_AT(004ab4c4) = {0};
static const void * link_address_004ab4c8 CCM1Q_DATA_AT(004ab4c8) = ref_data_004a9230_004a9230;
static uint8_t alignment_004ab4cc[4] CCM1Q_DATA_AT(004ab4cc) = {0};
static const void * link_address_004ab4d0 CCM1Q_DATA_AT(004ab4d0) = ref_data_004a9258_004a9258;
static uint8_t alignment_004ab4d4[4] CCM1Q_DATA_AT(004ab4d4) = {0};
static const void * link_addresses_004ab4d8[2] CCM1Q_DATA_AT(004ab4d8) = { ref_data_004a9230_004a9230, ref_data_004a9258_004a9258 };
static uint8_t storage_004ab4e0[8] CCM1Q_DATA_AT(004ab4e0) = {0};
static const void * link_address_004ab4e8 CCM1Q_DATA_AT(004ab4e8) = ref_data_004a9288_004a9288;
static uint8_t alignment_004ab4ec[4] CCM1Q_DATA_AT(004ab4ec) = {0};
static const void * link_addresses_004ab4f0[3] CCM1Q_DATA_AT(004ab4f0) = { ref_count_scratch_rule_004a8ff8, ref_index_scratch_rule_004a90a0, ref_data_004a90b8_004a90b8 };
static uint8_t alignment_004ab4fc[4] CCM1Q_DATA_AT(004ab4fc) = {0};
static const void * link_addresses_004ab500[3] CCM1Q_DATA_AT(004ab500) = { ref_data_004ab4f0_004ab4f0, ref_data_004ab4f0_004ab4f0, ref_data_004ab4f0_004ab4f0 };
static uint8_t alignment_004ab50c[4] CCM1Q_DATA_AT(004ab50c) = {0};
static const void * link_address_004ab510 CCM1Q_DATA_AT(004ab510) = ref_index_scratch_rule_004a90a0;
static uint8_t alignment_004ab514[4] CCM1Q_DATA_AT(004ab514) = {0};
static const void * link_address_004ab518 CCM1Q_DATA_AT(004ab518) = ref_data_004ab510_004ab510;
static uint8_t alignment_004ab51c[4] CCM1Q_DATA_AT(004ab51c) = {0};
static const void * link_addresses_004ab520[2] CCM1Q_DATA_AT(004ab520) = { ref_index_scratch_rule_004a90a0, ref_data_004a90b8_004a90b8 };
static uint8_t alignment_004ab528[8] CCM1Q_DATA_AT(004ab528) = {0};
static const void * link_addresses_004ab530[2] CCM1Q_DATA_AT(004ab530) = { ref_data_004ab520_004ab520, ref_data_004ab520_004ab520 };
static uint8_t alignment_004ab538[8] CCM1Q_DATA_AT(004ab538) = {0};
static const void * link_addresses_004ab540[4] CCM1Q_DATA_AT(004ab540) = {
    ref_register_rule_d0_override_004a8fe0, ref_count_scratch_rule_004a8ff8, ref_index_scratch_rule_004a90a0,
    ref_data_004a90b8_004a90b8,
};
static uint8_t storage_004ab550[8] CCM1Q_DATA_AT(004ab550) = {0};
static const void * link_addresses_004ab558[4] CCM1Q_DATA_AT(004ab558) = {
    ref_data_004ab540_004ab540, ref_data_004ab540_004ab540, ref_data_004ab540_004ab540,
    ref_data_004ab540_004ab540,
};
static uint8_t storage_004ab568[4] CCM1Q_DATA_AT(004ab568) = {0};
static char a00[8] CCM1Q_DATA_AT(004ab56c) = "{$0:0}";
static char a0001[16] CCM1Q_DATA_AT(004ab574) = "{$0:0}{$0:1}";
static char string_004ab584[4] CCM1Q_DATA_AT(004ab584) = "$%";
static char string_004ab588[4] CCM1Q_DATA_AT(004ab588) = "$%";
static char string_004ab58c[4] CCM1Q_DATA_AT(004ab58c) = "$%";
static char string_004ab590[4] CCM1Q_DATA_AT(004ab590) = "$%";
static char string_004ab594[4] CCM1Q_DATA_AT(004ab594) = "$%";
static char string_004ab598[4] CCM1Q_DATA_AT(004ab598) = "$%";
static char string_004ab59c[4] CCM1Q_DATA_AT(004ab59c) = "$%";
static char string_004ab5a0[4] CCM1Q_DATA_AT(004ab5a0) = "$%";
static char string_004ab5a4[4] CCM1Q_DATA_AT(004ab5a4) = "$%";
static char string_004ab5a8[4] CCM1Q_DATA_AT(004ab5a8) = "$~";
static char string_004ab5ac[4] CCM1Q_DATA_AT(004ab5ac) = "$~";
static char string_004ab5b0[4] CCM1Q_DATA_AT(004ab5b0) = "$~";
static char string_004ab5b4[4] CCM1Q_DATA_AT(004ab5b4) = "$~";
static char string_004ab5b8[4] CCM1Q_DATA_AT(004ab5b8) = "$~";
static char string_004ab5bc[4] CCM1Q_DATA_AT(004ab5bc) = "$~";
static char string_004ab5c0[4] CCM1Q_DATA_AT(004ab5c0) = "$~";
static char string_004ab5c4[4] CCM1Q_DATA_AT(004ab5c4) = "$~";
static char string_004ab5c8[4] CCM1Q_DATA_AT(004ab5c8) = "$~";
static char text_r_l[12] CCM1Q_DATA_AT(004ab5cc) = "{$r}($l)";
static char text_r_l_004ab5d8[12] CCM1Q_DATA_AT(004ab5d8) = "{$r}($l)";
static char text_r_l_004ab5e4[12] CCM1Q_DATA_AT(004ab5e4) = "{$r}($l)";
static char text_r_l_004ab5f0[12] CCM1Q_DATA_AT(004ab5f0) = "{$r}{$l}";
static char text_r_l_004ab5fc[12] CCM1Q_DATA_AT(004ab5fc) = "({$r},$l)";
static char text_lw[8] CCM1Q_DATA_AT(004ab608) = "$l.W";
static char text_ll[8] CCM1Q_DATA_AT(004ab610) = "$l.L";
static char text_l_w_2[8] CCM1Q_DATA_AT(004ab618) = "$l.W*2";
static char text_l_w_4[8] CCM1Q_DATA_AT(004ab620) = "$l.W*4";
static char text_l_w_8[8] CCM1Q_DATA_AT(004ab628) = "$l.W*8";
static char text_l_l_2[8] CCM1Q_DATA_AT(004ab630) = "$l.L*2";
static char text_l_l_4[8] CCM1Q_DATA_AT(004ab638) = "$l.L*4";
static char text_l_l_8[8] CCM1Q_DATA_AT(004ab640) = "$l.L*8";
static char text_data_2_r_l[16] CCM1Q_DATA_AT(004ab648) = "{2*$r}(,{$l})";
static char text_data_4_r_l[16] CCM1Q_DATA_AT(004ab658) = "{4*$r}(,{$l})";
static char text_data_8_r_l[16] CCM1Q_DATA_AT(004ab668) = "{8*$r}(,{$l})";
static char text_l_1_l_2_w_2[20] CCM1Q_DATA_AT(004ab678) = "{$l:1}(,{$l:2.W*2})";
static char text_l_1_l_2_w_4[20] CCM1Q_DATA_AT(004ab68c) = "{$l:1}(,{$l:2.W*4})";
static char text_l_1_l_2_w_8[20] CCM1Q_DATA_AT(004ab6a0) = "{$l:1}(,{$l:2.W*8})";
static char text_data_2_r_l_004ab6b4[16] CCM1Q_DATA_AT(004ab6b4) = "{2*$r}(,{$l})";
static char text_data_4_r_l_004ab6c4[16] CCM1Q_DATA_AT(004ab6c4) = "{4*$r}(,{$l})";
static char text_data_8_r_l_004ab6d4[16] CCM1Q_DATA_AT(004ab6d4) = "{8*$r}(,{$l})";
static char text_l_1_l_2_l_2[20] CCM1Q_DATA_AT(004ab6e4) = "{$l:1}(,{$l:2.L*2})";
static char text_l_1_l_2_l_4[20] CCM1Q_DATA_AT(004ab6f8) = "{$l:1}(,{$l:2.L*4})";
static char text_l_1_l_2_l_8[20] CCM1Q_DATA_AT(004ab70c) = "{$l:1}(,{$l:2.L*8})";
static char text_r_l_004ab720[12] CCM1Q_DATA_AT(004ab720) = "{$r}(,{$l})";
static char a0_l[12] CCM1Q_DATA_AT(004ab72c) = "{0}(,{$l})";
static char text_l1_l2[16] CCM1Q_DATA_AT(004ab738) = "{$l:1}(,{$l:2})";
static char text_r_l_004ab748[12] CCM1Q_DATA_AT(004ab748) = "{$r}(,{$l})";
static char text_r_l_004ab754[12] CCM1Q_DATA_AT(004ab754) = "{$r}(,{$l})";
static char text_r_l_004ab760[12] CCM1Q_DATA_AT(004ab760) = "{$r}({$l},)";
static char a0_l_0[12] CCM1Q_DATA_AT(004ab76c) = "{0}({$l},)";
static char text_r_l_004ab778[12] CCM1Q_DATA_AT(004ab778) = "{$r}({$l},)";
static char text_r_l_004ab784[12] CCM1Q_DATA_AT(004ab784) = "{$r}({$l},)";
static char text_l_r[8] CCM1Q_DATA_AT(004ab790) = "$l,$r";
static char text_l_1_l_2_r[16] CCM1Q_DATA_AT(004ab798) = "{$l:1}($l:2,$r)";
static char text_r_1_l_r_2[16] CCM1Q_DATA_AT(004ab7a8) = "{$r:1}($l,$r:2)";
static char text_l_r_004ab7b8[12] CCM1Q_DATA_AT(004ab7b8) = "{$l}($r)";
static char a0_l_1[8] CCM1Q_DATA_AT(004ab7c4) = "{0}($l)";
static char text_l_1_l_2_r_004ab7cc[16] CCM1Q_DATA_AT(004ab7cc) = "{$l:1}($l:2,$r)";
static char text_r_1_l_r_2_004ab7dc[16] CCM1Q_DATA_AT(004ab7dc) = "{$r:1}($l,$r:2)";
static char text_l_r_004ab7ec[12] CCM1Q_DATA_AT(004ab7ec) = "{$l}($r)";
static char text_l_1_l_2_r_004ab7f8[16] CCM1Q_DATA_AT(004ab7f8) = "{$l:1}($l:2,$r)";
static char text_r_1_l_r_2_004ab808[16] CCM1Q_DATA_AT(004ab808) = "{$r:1}($l,$r:2)";
static char text_l_r_004ab818[12] CCM1Q_DATA_AT(004ab818) = "{$l}($r)";
static char a0_w[8] CCM1Q_DATA_AT(004ab824) = "($0).W";
static char a0_w_0[8] CCM1Q_DATA_AT(004ab82c) = "($0).W";
static char a0_zpc[12] CCM1Q_DATA_AT(004ab834) = "(($0)$z,PC)";
static char string_004ab840[8] CCM1Q_DATA_AT(004ab840) = "($l)";
static char text_l0[8] CCM1Q_DATA_AT(004ab848) = "$l:0";
static char text_l0_0[8] CCM1Q_DATA_AT(004ab850) = "$l:0";
static char text_l0_1[8] CCM1Q_DATA_AT(004ab858) = "$l:0";
static char text_l0_2[8] CCM1Q_DATA_AT(004ab860) = "$l:0";
static char text_l0_3[8] CCM1Q_DATA_AT(004ab868) = "$l:0";
static char text_l0_4[8] CCM1Q_DATA_AT(004ab870) = "$l:0";
static char text_l0_5[8] CCM1Q_DATA_AT(004ab878) = "$l:0";
static char text_l0_6[8] CCM1Q_DATA_AT(004ab880) = "$l:0";
static char text_l0_7[8] CCM1Q_DATA_AT(004ab888) = "$l:0";
static char text_l0_8[8] CCM1Q_DATA_AT(004ab890) = "$l:0";
static char string_004ab898[8] CCM1Q_DATA_AT(004ab898) = "($l)";
static char string_004ab8a0[8] CCM1Q_DATA_AT(004ab8a0) = "($l)";
static char string_004ab8a8[8] CCM1Q_DATA_AT(004ab8a8) = "({$l})";
static char a0_5[4] CCM1Q_DATA_AT(004ab8b0) = "#$0";
static char a0_6[4] CCM1Q_DATA_AT(004ab8b4) = "#$0";
static char string_004ab8b8[4] CCM1Q_DATA_AT(004ab8b8) = "#$l";
static char a0_7[4] CCM1Q_DATA_AT(004ab8bc) = "#$0";
static char string_004ab8c0[4] CCM1Q_DATA_AT(004ab8c0) = "#$l";
static char a0_8[4] CCM1Q_DATA_AT(004ab8c4) = "#$0";
static char a0_9[4] CCM1Q_DATA_AT(004ab8c8) = "#$0";
static char string_004ab8cc[4] CCM1Q_DATA_AT(004ab8cc) = "$L";
static char string_004ab8d0[4] CCM1Q_DATA_AT(004ab8d0) = "$L";
static char string_004ab8d4[4] CCM1Q_DATA_AT(004ab8d4) = "$L";
static char string_004ab8d8[4] CCM1Q_DATA_AT(004ab8d8) = "$L";
static char string_004ab8dc[4] CCM1Q_DATA_AT(004ab8dc) = "$L";
static char string_004ab8e0[4] CCM1Q_DATA_AT(004ab8e0) = "$L";
static char string_004ab8e4[4] CCM1Q_DATA_AT(004ab8e4) = "$L";
static char string_004ab8e8[4] CCM1Q_DATA_AT(004ab8e8) = ".++";
static char string_004ab8ec[4] CCM1Q_DATA_AT(004ab8ec) = ".+-";
static char string_004ab8f0[4] CCM1Q_DATA_AT(004ab8f0) = ".-";
static char string_004ab8f4[4] CCM1Q_DATA_AT(004ab8f4) = ".-";
static char str_compiler_comment_start[4] CCM1Q_DATA_AT(004ab8f8) = ".++";
static char text_peep_comment_start[20] CCM1Q_DATA_AT(004ab8fc) = "peep: comment start";
static char str_compiler_comment_end[4] CCM1Q_DATA_AT(004ab910) = ".+-";
static char text_peep_comment_end[20] CCM1Q_DATA_AT(004ab914) = "peep: comment end";
static char str_compiler_comment_line[4] CCM1Q_DATA_AT(004ab928) = ".-";
static char text_peep_compiler_comments[24] CCM1Q_DATA_AT(004ab92c) = "peep: compiler comments";
static char text_peeper[8] CCM1Q_DATA_AT(004ab944) = "peeper";
static char str_empty[4] CCM1Q_DATA_AT(004ab94c) = {0};

/* Processor names and option spellings, in target matching order. */
static SdsTargetEntry target_names[46] CCM1Q_DATA_AT(004ab950) = {
    { .name = ref_text_data_68000_004ac18c, .magic = 0x0510, .base_processor_magic = 0x0540, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_text_cpu00_004ac194, .magic = 0x0540, .base_processor_magic = 0x0000, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_text_data_68010_004ac19c, .magic = 0x0511, .base_processor_magic = 0x0000, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68020_004ac1a4, .magic = 0x0512, .base_processor_magic = 0x0000, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68030_004ac1ac, .magic = 0x0513, .base_processor_magic = 0x0000, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68040_004ac1b4, .magic = 0x0520, .base_processor_magic = 0x0000, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68060_004ac1bc, .magic = 0x0521, .base_processor_magic = 0x0000, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_text_mcf5102_004ac1c4, .magic = 0x0591, .base_processor_magic = 0x0000, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_text_cpu32_004ac1cc, .magic = 0x0522, .base_processor_magic = 0x0000, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_text_cpu32p_004ac1d4, .magic = 0x0523, .base_processor_magic = 0x0000, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68ec030_004ac1dc, .magic = 0x0531, .base_processor_magic = 0x0000, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68ec040_004ac1e4, .magic = 0x0532, .base_processor_magic = 0x0000, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68lc040_004ac1ec, .magic = 0x0533, .base_processor_magic = 0x0000, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68ec060_004ac1f4, .magic = 0x0573, .base_processor_magic = 0x0000, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68lc060_004ac1fc, .magic = 0x0580, .base_processor_magic = 0x0000, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68hc000_004ac204, .magic = 0x0541, .base_processor_magic = 0x0540, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68ec000_004ac20c, .magic = 0x0542, .base_processor_magic = 0x0540, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68008_004ac214, .magic = 0x0543, .base_processor_magic = 0x0540, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68302_004ac21c, .magic = 0x0550, .base_processor_magic = 0x0540, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68306_004ac224, .magic = 0x0551, .base_processor_magic = 0x0540, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68307_004ac22c, .magic = 0x0581, .base_processor_magic = 0x0540, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68322_004ac234, .magic = 0x0583, .base_processor_magic = 0x0540, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68328_004ac23c, .magic = 0x0590, .base_processor_magic = 0x0540, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68356_004ac244, .magic = 0x0582, .base_processor_magic = 0x0540, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_text_scc68070_004ac24c, .magic = 0x0552, .base_processor_magic = 0x0540, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_text_tmp68301_004ac258, .magic = 0x0510, .base_processor_magic = 0x0540, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_text_tmp68303_004ac264, .magic = 0x0510, .base_processor_magic = 0x0540, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_text_tmp68305_004ac270, .magic = 0x0510, .base_processor_magic = 0x0540, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68012_004ac27c, .magic = 0x0511, .base_processor_magic = 0x0000, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68330_004ac284, .magic = 0x0553, .base_processor_magic = 0x0522, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68331_004ac28c, .magic = 0x0560, .base_processor_magic = 0x0522, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68332_004ac294, .magic = 0x0530, .base_processor_magic = 0x0522, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68333_004ac29c, .magic = 0x0561, .base_processor_magic = 0x0522, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68f333_004ac2a4, .magic = 0x0561, .base_processor_magic = 0x0522, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68334_004ac2ac, .magic = 0x0562, .base_processor_magic = 0x0522, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68340_004ac2b4, .magic = 0x0563, .base_processor_magic = 0x0522, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68341_004ac2bc, .magic = 0x0570, .base_processor_magic = 0x0522, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68349_004ac2c4, .magic = 0x0571, .base_processor_magic = 0x0523, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68360_004ac2cc, .magic = 0x0572, .base_processor_magic = 0x0523, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_text_quicc_004ac2d4, .magic = 0x0572, .base_processor_magic = 0x0523, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_text_cpu32x_004ac2dc, .magic = 0x0592, .base_processor_magic = 0x0523, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68ec020_004ac2e4, .magic = 0x0512, .base_processor_magic = 0x0000, .is_option = 0, .family = 1, .family_filter = 1 },
    { .name = ref_a68851_004ac2ec, .magic = 0x0008, .base_processor_magic = 0x0000, .is_option = 1, .family = 1, .family_filter = 1 },
    { .name = ref_a68881_004ac2f4, .magic = 0x0004, .base_processor_magic = 0x0000, .is_option = 1, .family = 1, .family_filter = 1 },
    { .name = ref_a68882_004ac2fc, .magic = 0x4000, .base_processor_magic = 0x0000, .is_option = 1, .family = 1, .family_filter = 1 },
    {0},
};
static uint16_t target_family_masks CCM1Q_DATA_AT(004abb78) = 0;
static uint8_t record_bytes_004abb7a[6] CCM1Q_DATA_AT(004abb7a) = { 0x0c, 0x40, 0x04, 0x00, 0x00, 0x00 };
static const void * link_addresses_004abb80[38] CCM1Q_DATA_AT(004abb80) = {
    ref_a68000_0_004ac304, ref_a68008_0_004ac30c, ref_a68010_0_004ac314,
    ref_a68012_0_004ac31c, ref_a68020_0_004ac324, ref_a68030_0_004ac32c,
    ref_a68040_0_004ac334, ref_a68060_0_004ac33c, ref_a_mcf5102_0_004ac344,
    ref_a68302_0_004ac34c, ref_a68306_0_004ac354, ref_a68307_0_004ac35c,
    ref_a68322_0_004ac364, ref_a68328_0_004ac36c, ref_a68356_0_004ac374,
    ref_a_cpu32_0_004ac37c, ref_a68330_0_004ac384, ref_a68331_0_004ac38c,
    ref_a68332_0_004ac394, ref_a68f333_0_004ac39c, ref_a68334_0_004ac3a4,
    ref_a68340_0_004ac3ac, ref_a68341_0_004ac3b4, ref_a_cpu32p_0_004ac3bc,
    ref_a68349_0_004ac3c4, ref_a68360_0_004ac3cc, ref_a68hc000_0_004ac3d4,
    ref_a68ec000_0_004ac3dc, ref_a68ec020_0_004ac3e4, ref_a68ec030_0_004ac3ec,
    ref_a68ec040_0_004ac3f4, ref_a68lc040_0_004ac3fc, ref_a68ec060_0_004ac404,
    ref_a68lc060_0_004ac40c, ref_a_scc68070_0_004ac414, ref_a_tmp68301_0_004ac420,
    ref_a_tmp68303_0_004ac42c, ref_a_tmp68305_0_004ac438,
};
static uint8_t alignment_004abc18[8] CCM1Q_DATA_AT(004abc18) = {0};
static const void * link_addresses_004abc20[5] CCM1Q_DATA_AT(004abc20) = {
    ref_a68851_0_004ac444, ref_a68881_0_004ac44c, ref_a68882_0_004ac454,
    ref_a6885168881_004ac45c, ref_a6885168882_004ac468,
};
static uint8_t alignment_004abc34[4] CCM1Q_DATA_AT(004abc34) = {0};
static const void * link_addresses_004abc38[12] CCM1Q_DATA_AT(004abc38) = {
    ref_a_cpu32_1_004ac474, ref_a68330_1_004ac47c, ref_a68331_1_004ac484,
    ref_a68332_1_004ac48c, ref_a68f333_1_004ac494, ref_a68334_1_004ac49c,
    ref_a68340_1_004ac4a4, ref_a68341_1_004ac4ac, ref_a_cpu32p_1_004ac4b4,
    ref_a68349_1_004ac4bc, ref_a68360_1_004ac4c4, ref_a_cpu32x_0_004ac4cc,
};
static uint8_t alignment_004abc68[8] CCM1Q_DATA_AT(004abc68) = {0};
static const void * link_addresses_004abc70[7] CCM1Q_DATA_AT(004abc70) = {
    ref_a_mcf5200_004ac4d4, ref_a_mcf5202_004ac4dc, ref_a_mcf5203_004ac4e4,
    ref_a_mcf5204_004ac4ec, ref_a_mcf5206_004ac4f4, ref_a_mcf5206e_004ac4fc,
    ref_a_mcf5307_004ac508,
};
static uint8_t storage_004abc8c[12] CCM1Q_DATA_AT(004abc8c) = {0};
static int32_t register_part_layout CCM1Q_DATA_AT(004abc98) = 0;
static uint8_t alignment_004abc9c[4] CCM1Q_DATA_AT(004abc9c) = {0};
static uint8_t record_bytes_004abca0[24] CCM1Q_DATA_AT(004abca0) = {
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x23, 0x01, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static uint32_t byte_order_word CCM1Q_DATA_AT(004abcb8) = 0x01234567;
static uint8_t alignment_004abcbc[4] CCM1Q_DATA_AT(004abcbc) = {0};
static uint8_t record_bytes_004abcc0[160] CCM1Q_DATA_AT(004abcc0) = {
    0x10, 0x05, 0x40, 0x05, 0x41, 0x05, 0x42, 0x05, 0x43, 0x05, 0x50, 0x05,
    0x51, 0x05, 0x81, 0x05, 0x83, 0x05, 0x90, 0x05, 0x82, 0x05, 0x00, 0x00,
    0x52, 0x05, 0x00, 0x00, 0x11, 0x05, 0x00, 0x00, 0x12, 0x05, 0x00, 0x00,
    0x13, 0x05, 0x00, 0x00, 0x20, 0x05, 0x00, 0x00, 0x21, 0x05, 0x00, 0x00,
    0x22, 0x05, 0x60, 0x05, 0x30, 0x05, 0x61, 0x05, 0x62, 0x05, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x53, 0x05, 0x63, 0x05, 0x70, 0x05, 0x00, 0x00,
    0x23, 0x05, 0x00, 0x00, 0x71, 0x05, 0x00, 0x00, 0x72, 0x05, 0x00, 0x00,
    0x31, 0x05, 0x00, 0x00, 0x32, 0x05, 0x91, 0x05, 0x00, 0x00, 0x00, 0x00,
    0x33, 0x05, 0x00, 0x00, 0x73, 0x05, 0x00, 0x00, 0x80, 0x05, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x0a, 0x01, 0x0a, 0x00, 0x00, 0x00, 0x00,
    0x02, 0x0a, 0x03, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x11, 0x0a, 0x10, 0x0a,
    0x00, 0x00, 0x00, 0x00, 0x12, 0x0a, 0x00, 0x00, 0x20, 0x0a, 0x00, 0x00,
    0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x40,
    0x00, 0x00, 0x00, 0x00,
};

/* Default CPU profiles selected by the processor magic word. */
static SdsTargetProfileEntry target_processor_profiles[23] CCM1Q_DATA_AT(004abd60) = {
    { .selectors = ref_selector_004abcc0_004abcc0, .profile = { .option_flags_04 = 0x2000, .option_flags_06 = 0x0001, .option_flags_08 = 0x00000001, .cpu_flags = 0x00000001 } },
    { .selectors = ref_selector_004abcd8_004abcd8, .profile = { .option_flags_04 = 0x2001, .option_flags_06 = 0x0001, .option_flags_08 = 0x00000001, .cpu_flags = 0x00000001 } },
    { .selectors = ref_selector_004abcdc_004abcdc, .profile = { .option_flags_04 = 0x2001, .option_flags_06 = 0x0001, .option_flags_08 = 0x0000000d, .cpu_flags = 0x0003a021 } },
    { .selectors = ref_selector_004abce0_004abce0, .profile = { .option_flags_04 = 0x201f, .option_flags_06 = 0x0007, .option_flags_08 = 0x0000007d, .cpu_flags = 0xf003fbb9 } },
    { .selectors = ref_selector_004abce4_004abce4, .profile = { .option_flags_04 = 0x201f, .option_flags_06 = 0x0007, .option_flags_08 = 0x00008f7d, .cpu_flags = 0xf00bfbb1 } },
    { .selectors = ref_selector_004abce8_004abce8, .profile = { .option_flags_04 = 0x221f, .option_flags_06 = 0x0007, .option_flags_08 = 0x0007003f, .cpu_flags = 0xf017f7b7 } },
    { .selectors = ref_selector_004abcec_004abcec, .profile = { .option_flags_04 = 0x23df, .option_flags_06 = 0x0007, .option_flags_08 = 0x0039002f, .cpu_flags = 0xfb07f7b7 } },
    { .selectors = ref_selector_004abcf0_004abcf0, .profile = { .option_flags_04 = 0x3013, .option_flags_06 = 0x0003, .option_flags_08 = 0x0000000d, .cpu_flags = 0xf103f261 } },
    { .selectors = ref_selector_004abd00_004abd00, .profile = { .option_flags_04 = 0x3413, .option_flags_06 = 0x0003, .option_flags_08 = 0x0000000d, .cpu_flags = 0xf103f261 } },
    { .selectors = ref_selector_004abd08_004abd08, .profile = { .option_flags_04 = 0x301f, .option_flags_06 = 0x0003, .option_flags_08 = 0x0000000d, .cpu_flags = 0xf103f261 } },
    { .selectors = ref_selector_004abd0c_004abd0c, .profile = { .option_flags_04 = 0x341f, .option_flags_06 = 0x0003, .option_flags_08 = 0x0000000d, .cpu_flags = 0xf103f261 } },
    { .selectors = ref_selector_004abd10_004abd10, .profile = { .option_flags_04 = 0x3c1f, .option_flags_06 = 0x0003, .option_flags_08 = 0x0000000d, .cpu_flags = 0xf103f261 } },
    { .selectors = ref_selector_004abd14_004abd14, .profile = { .option_flags_04 = 0x201f, .option_flags_06 = 0x0007, .option_flags_08 = 0x0000817d, .cpu_flags = 0xf043fbb1 } },
    { .selectors = ref_selector_004abd18_004abd18, .profile = { .option_flags_04 = 0x221f, .option_flags_06 = 0x0007, .option_flags_08 = 0x0001003d, .cpu_flags = 0xf087f7b1 } },
    { .selectors = ref_selector_004abd20_004abd20, .profile = { .option_flags_04 = 0x221f, .option_flags_06 = 0x0007, .option_flags_08 = 0x0007003d, .cpu_flags = 0xf017f7b1 } },
    { .selectors = ref_selector_004abd24_004abd24, .profile = { .option_flags_04 = 0x225f, .option_flags_06 = 0x0007, .option_flags_08 = 0x0031002d, .cpu_flags = 0xf507f7b1 } },
    { .selectors = ref_selector_004abd28_004abd28, .profile = { .option_flags_04 = 0x225f, .option_flags_06 = 0x0007, .option_flags_08 = 0x0039002d, .cpu_flags = 0xf307f7b1 } },
    { .selectors = ref_selector_004abd30_004abd30, .profile = { .option_flags_04 = 0x8008, .option_flags_06 = 0x0007, .option_flags_08 = 0x10000004, .cpu_flags = 0x7081d491 } },
    { .selectors = ref_selector_004abd38_004abd38, .profile = { .option_flags_04 = 0x8008, .option_flags_06 = 0x0007, .option_flags_08 = 0x38000024, .cpu_flags = 0x7081d491 } },
    { .selectors = ref_selector_004abd40_004abd40, .profile = { .option_flags_04 = 0x8008, .option_flags_06 = 0x0007, .option_flags_08 = 0xf8000024, .cpu_flags = 0x7081d491 } },
    { .selectors = ref_selector_004abd48_004abd48, .profile = { .option_flags_04 = 0x8008, .option_flags_06 = 0x0007, .option_flags_08 = 0xfc000024, .cpu_flags = 0x7081d491 } },
    { .selectors = ref_selector_004abd4c_004abd4c, .profile = { .option_flags_04 = 0x8008, .option_flags_06 = 0x0007, .option_flags_08 = 0xfe000024, .cpu_flags = 0x7081d491 } },
    {0},
};
static uint8_t storage_004abf2c[4] CCM1Q_DATA_AT(004abf2c) = {0};

/* Optional processor features merged into the selected profile. */
static SdsTargetProfileEntry target_option_profiles[3] CCM1Q_DATA_AT(004abf30) = {
    { .selectors = ref_selector_004abd50_004abd50, .profile = { .option_flags_04 = 0x0000, .option_flags_06 = 0x0000, .option_flags_08 = 0x00007f00, .cpu_flags = 0x00200000 } },
    { .selectors = ref_selector_004abd58_004abd58, .profile = { .option_flags_04 = 0x0020, .option_flags_06 = 0x0000, .option_flags_08 = 0x00000002, .cpu_flags = 0x08000002 } },
    {0},
};
static uint8_t storage_004abf6c[4] CCM1Q_DATA_AT(004abf6c) = {0};
static char text_cc68000[8] CCM1Q_DATA_AT(004abf70) = "cc68000";

/* Register spelling table in backend register-index order. */
static const char * register_names[25] CCM1Q_DATA_AT(004abf78) = {
    ref_text_d0_004ac510,
    ref_text_d1_004ac514,
    ref_text_d2_004ac518,
    ref_text_d3_004ac51c,
    ref_text_d4_004ac520,
    ref_text_d5_004ac524,
    ref_text_d6_004ac528,
    ref_text_d7_004ac52c,
    ref_text_a0_004ac530,
    ref_text_a1_004ac534,
    ref_text_a2_004ac538,
    ref_text_a3_004ac53c,
    ref_text_a4_004ac540,
    ref_text_a5_004ac544,
    ref_text_a6_4_004ac548,
    ref_text_a7_6_004ac54c,
    ref_text_fp0_004ac550,
    ref_text_fp1_004ac554,
    ref_text_fp2_004ac558,
    ref_text_fp3_004ac55c,
    ref_text_fp4_004ac560,
    ref_text_fp5_004ac564,
    ref_text_fp6_004ac568,
    ref_text_fp7_004ac56c,
    0,
};
static uint8_t storage_004abfdc[4] CCM1Q_DATA_AT(004abfdc) = {0};

/* Branch condition spellings used by the assembly emitter. */
static const char * branch_condition_names[23] CCM1Q_DATA_AT(004abfe0) = {
    ref_string_004ac570_004ac570,
    ref_text_eq_004ac574,
    ref_text_ne_004ac578,
    ref_text_lt_004ac57c,
    ref_text_ge_004ac580,
    ref_text_gt_004ac584,
    ref_text_le_004ac588,
    ref_text_lo_004ac58c,
    ref_text_hs_004ac590,
    ref_text_hi_004ac594,
    ref_text_ls_004ac598,
    ref_text_t_0_004ac59c,
    ref_string_004ac5a0_004ac5a0,
    ref_text_eq_0_004ac5a4,
    ref_text_ne_0_004ac5a8,
    ref_text_gt_0_004ac5ac,
    ref_text_ngt_004ac5b0,
    ref_text_ge_0_004ac5b4,
    ref_text_nge_004ac5b8,
    ref_text_lt_0_004ac5bc,
    ref_text_nlt_004ac5c0,
    ref_text_le_0_004ac5c4,
    ref_text_nle_004ac5c8,
};
static uint8_t alignment_004ac03c[4] CCM1Q_DATA_AT(004ac03c) = {0};
static const void * link_address_004ac040 CCM1Q_DATA_AT(004ac040) = ref_a20_004ac5cc;
static uint8_t float_rules_flag CCM1Q_DATA_AT(004ac044) = 0;
static uint8_t alignment_004ac045[3] CCM1Q_DATA_AT(004ac045) = {0};
static uint8_t record_bytes_004ac048[96] CCM1Q_DATA_AT(004ac048) = {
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
static const char * register_placeholders[24] CCM1Q_DATA_AT(004ac0a8) = {
    ref_string_004ac048_004ac048,
    ref_string_004ac04c_004ac04c,
    ref_string_004ac050_004ac050,
    ref_string_004ac054_004ac054,
    ref_string_004ac058_004ac058,
    ref_string_004ac05c_004ac05c,
    ref_string_004ac060_004ac060,
    ref_string_004ac064_004ac064,
    ref_string_004ac068_004ac068,
    ref_string_004ac06c_004ac06c,
    ref_string_004ac070_004ac070,
    ref_string_004ac074_004ac074,
    ref_string_004ac078_004ac078,
    ref_string_004ac07c_004ac07c,
    ref_string_004ac080_004ac080,
    ref_string_004ac084_004ac084,
    ref_string_004ac088_004ac088,
    ref_string_004ac08c_004ac08c,
    ref_string_004ac090_004ac090,
    ref_string_004ac094_004ac094,
    ref_string_004ac098_004ac098,
    ref_string_004ac09c_004ac09c,
    ref_string_004ac0a0_004ac0a0,
    ref_string_004ac0a4_004ac0a4,
};
static uint8_t shift_registers_allowed CCM1Q_DATA_AT(004ac108) = 1;
static uint8_t alignment_004ac109[3] CCM1Q_DATA_AT(004ac109) = {0};
static uint8_t register_count CCM1Q_DATA_AT(004ac10c) = 0x18;
static uint8_t alignment_004ac10d[3] CCM1Q_DATA_AT(004ac10d) = {0};
static uint8_t reuse_address_nodes CCM1Q_DATA_AT(004ac110) = 1;
static uint8_t alignment_004ac111[3] CCM1Q_DATA_AT(004ac111) = {0};
static uint8_t shift_assignments_normalized CCM1Q_DATA_AT(004ac114) = 1;
static uint8_t alignment_004ac115[3] CCM1Q_DATA_AT(004ac115) = {0};
static uint8_t split_constant_compound_assignments CCM1Q_DATA_AT(004ac118) = 1;
static uint8_t alignment_004ac119[7] CCM1Q_DATA_AT(004ac119) = {0};
static char alignment_table CCM1Q_DATA_AT(004ac120) = 1;
static uint8_t record_bytes_004ac121[3] CCM1Q_DATA_AT(004ac121) = { 0x01, 0x02, 0x00 };
static uint8_t alignment_4ac124 CCM1Q_DATA_AT(004ac124) = 2;
static uint8_t alignment_004ac125[3] CCM1Q_DATA_AT(004ac125) = {0};
static uint8_t alignment_4ac128 CCM1Q_DATA_AT(004ac128) = 2;
static uint8_t alignment_004ac129[7] CCM1Q_DATA_AT(004ac129) = {0};
static uint8_t record_bytes_004ac130[88] CCM1Q_DATA_AT(004ac130) = {
    0xff, 0xff, 0x02, 0x00, 0x04, 0x00, 0x00, 0x00, 0x01, 0x00, 0xfe, 0xff,
    0x04, 0x00, 0x00, 0x00, 0x02, 0x00, 0xfc, 0xff, 0x00, 0x00, 0x00, 0x00,
    0x02, 0x00, 0xfc, 0xff, 0x00, 0x00, 0x00, 0x00, 0xfc, 0xff, 0x08, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0xf8, 0xff, 0x00, 0x00, 0x00, 0x00,
    0x04, 0x00, 0xf8, 0xff, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0xfc, 0xff,
    0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0xfc, 0xff, 0x00, 0x00, 0x00, 0x00,
    0xfe, 0xff, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0xff, 0x04, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static uint8_t size_type_signed CCM1Q_DATA_AT(004ac188) = 1;
static uint8_t alignment_004ac189[3] CCM1Q_DATA_AT(004ac189) = {0};
static char text_data_68000[8] CCM1Q_DATA_AT(004ac18c) = "68000";
static char text_cpu00[8] CCM1Q_DATA_AT(004ac194) = "CPU00";
static char text_data_68010[8] CCM1Q_DATA_AT(004ac19c) = "68010";
static char a68020[8] CCM1Q_DATA_AT(004ac1a4) = "68020";
static char a68030[8] CCM1Q_DATA_AT(004ac1ac) = "68030";
static char a68040[8] CCM1Q_DATA_AT(004ac1b4) = "68040";
static char a68060[8] CCM1Q_DATA_AT(004ac1bc) = "68060";
static char text_mcf5102[8] CCM1Q_DATA_AT(004ac1c4) = "MCF5102";
static char text_cpu32[8] CCM1Q_DATA_AT(004ac1cc) = "CPU32";
static char text_cpu32p[8] CCM1Q_DATA_AT(004ac1d4) = "CPU32P";
static char a68ec030[8] CCM1Q_DATA_AT(004ac1dc) = "68EC030";
static char a68ec040[8] CCM1Q_DATA_AT(004ac1e4) = "68EC040";
static char a68lc040[8] CCM1Q_DATA_AT(004ac1ec) = "68LC040";
static char a68ec060[8] CCM1Q_DATA_AT(004ac1f4) = "68EC060";
static char a68lc060[8] CCM1Q_DATA_AT(004ac1fc) = "68LC060";
static char a68hc000[8] CCM1Q_DATA_AT(004ac204) = "68HC000";
static char a68ec000[8] CCM1Q_DATA_AT(004ac20c) = "68EC000";
static char a68008[8] CCM1Q_DATA_AT(004ac214) = "68008";
static char a68302[8] CCM1Q_DATA_AT(004ac21c) = "68302";
static char a68306[8] CCM1Q_DATA_AT(004ac224) = "68306";
static char a68307[8] CCM1Q_DATA_AT(004ac22c) = "68307";
static char a68322[8] CCM1Q_DATA_AT(004ac234) = "68322";
static char a68328[8] CCM1Q_DATA_AT(004ac23c) = "68328";
static char a68356[8] CCM1Q_DATA_AT(004ac244) = "68356";
static char text_scc68070[12] CCM1Q_DATA_AT(004ac24c) = "SCC68070";
static char text_tmp68301[12] CCM1Q_DATA_AT(004ac258) = "TMP68301";
static char text_tmp68303[12] CCM1Q_DATA_AT(004ac264) = "TMP68303";
static char text_tmp68305[12] CCM1Q_DATA_AT(004ac270) = "TMP68305";
static char a68012[8] CCM1Q_DATA_AT(004ac27c) = "68012";
static char a68330[8] CCM1Q_DATA_AT(004ac284) = "68330";
static char a68331[8] CCM1Q_DATA_AT(004ac28c) = "68331";
static char a68332[8] CCM1Q_DATA_AT(004ac294) = "68332";
static char a68333[8] CCM1Q_DATA_AT(004ac29c) = "68333";
static char a68f333[8] CCM1Q_DATA_AT(004ac2a4) = "68F333";
static char a68334[8] CCM1Q_DATA_AT(004ac2ac) = "68334";
static char a68340[8] CCM1Q_DATA_AT(004ac2b4) = "68340";
static char a68341[8] CCM1Q_DATA_AT(004ac2bc) = "68341";
static char a68349[8] CCM1Q_DATA_AT(004ac2c4) = "68349";
static char a68360[8] CCM1Q_DATA_AT(004ac2cc) = "68360";
static char text_quicc[8] CCM1Q_DATA_AT(004ac2d4) = "QUICC";
static char text_cpu32x[8] CCM1Q_DATA_AT(004ac2dc) = "CPU32X";
static char a68ec020[8] CCM1Q_DATA_AT(004ac2e4) = "68EC020";
static char a68851[8] CCM1Q_DATA_AT(004ac2ec) = "68851";
static char a68881[8] CCM1Q_DATA_AT(004ac2f4) = "68881";
static char a68882[8] CCM1Q_DATA_AT(004ac2fc) = "68882";
static char text_data_68000_004ac304[8] CCM1Q_DATA_AT(004ac304) = "68000";
static char text_data_68008[8] CCM1Q_DATA_AT(004ac30c) = "68008";
static char text_data_68010_004ac314[8] CCM1Q_DATA_AT(004ac314) = "68010";
static char text_data_68012[8] CCM1Q_DATA_AT(004ac31c) = "68012";
static char text_data_68020[8] CCM1Q_DATA_AT(004ac324) = "68020";
static char text_data_68030[8] CCM1Q_DATA_AT(004ac32c) = "68030";
static char text_data_68040[8] CCM1Q_DATA_AT(004ac334) = "68040";
static char text_data_68060[8] CCM1Q_DATA_AT(004ac33c) = "68060";
static char text_mcf5102_004ac344[8] CCM1Q_DATA_AT(004ac344) = "MCF5102";
static char text_data_68302[8] CCM1Q_DATA_AT(004ac34c) = "68302";
static char text_data_68306[8] CCM1Q_DATA_AT(004ac354) = "68306";
static char text_data_68307[8] CCM1Q_DATA_AT(004ac35c) = "68307";
static char text_data_68322[8] CCM1Q_DATA_AT(004ac364) = "68322";
static char text_data_68328[8] CCM1Q_DATA_AT(004ac36c) = "68328";
static char text_data_68356[8] CCM1Q_DATA_AT(004ac374) = "68356";
static char text_cpu32_004ac37c[8] CCM1Q_DATA_AT(004ac37c) = "CPU32";
static char text_data_68330[8] CCM1Q_DATA_AT(004ac384) = "68330";
static char text_data_68331[8] CCM1Q_DATA_AT(004ac38c) = "68331";
static char text_data_68332[8] CCM1Q_DATA_AT(004ac394) = "68332";
static char text_data_68_f333[8] CCM1Q_DATA_AT(004ac39c) = "68F333";
static char text_data_68334[8] CCM1Q_DATA_AT(004ac3a4) = "68334";
static char text_data_68340[8] CCM1Q_DATA_AT(004ac3ac) = "68340";
static char text_data_68341[8] CCM1Q_DATA_AT(004ac3b4) = "68341";
static char text_cpu32_p[8] CCM1Q_DATA_AT(004ac3bc) = "CPU32P";
static char text_data_68349[8] CCM1Q_DATA_AT(004ac3c4) = "68349";
static char text_data_68360[8] CCM1Q_DATA_AT(004ac3cc) = "68360";
static char text_data_68_hc000[8] CCM1Q_DATA_AT(004ac3d4) = "68HC000";
static char text_data_68_ec000[8] CCM1Q_DATA_AT(004ac3dc) = "68EC000";
static char text_data_68_ec020[8] CCM1Q_DATA_AT(004ac3e4) = "68EC020";
static char text_data_68_ec030[8] CCM1Q_DATA_AT(004ac3ec) = "68EC030";
static char text_data_68_ec040[8] CCM1Q_DATA_AT(004ac3f4) = "68EC040";
static char text_data_68_lc040[8] CCM1Q_DATA_AT(004ac3fc) = "68LC040";
static char text_data_68_ec060[8] CCM1Q_DATA_AT(004ac404) = "68EC060";
static char text_data_68_lc060[8] CCM1Q_DATA_AT(004ac40c) = "68LC060";
static char text_scc68070_004ac414[12] CCM1Q_DATA_AT(004ac414) = "SCC68070";
static char text_tmp68301_004ac420[12] CCM1Q_DATA_AT(004ac420) = "TMP68301";
static char text_tmp68303_004ac42c[12] CCM1Q_DATA_AT(004ac42c) = "TMP68303";
static char text_tmp68305_004ac438[12] CCM1Q_DATA_AT(004ac438) = "TMP68305";
static char text_data_68851[8] CCM1Q_DATA_AT(004ac444) = "68851";
static char text_data_68881[8] CCM1Q_DATA_AT(004ac44c) = "68881";
static char text_data_68882[8] CCM1Q_DATA_AT(004ac454) = "68882";
static char text_data_68851_68881[12] CCM1Q_DATA_AT(004ac45c) = "68851/68881";
static char text_data_68851_68882[12] CCM1Q_DATA_AT(004ac468) = "68851/68882";
static char text_cpu32_004ac474[8] CCM1Q_DATA_AT(004ac474) = "CPU32";
static char text_data_68330_004ac47c[8] CCM1Q_DATA_AT(004ac47c) = "68330";
static char text_data_68331_004ac484[8] CCM1Q_DATA_AT(004ac484) = "68331";
static char text_data_68332_004ac48c[8] CCM1Q_DATA_AT(004ac48c) = "68332";
static char text_data_68_f333_004ac494[8] CCM1Q_DATA_AT(004ac494) = "68F333";
static char text_data_68334_004ac49c[8] CCM1Q_DATA_AT(004ac49c) = "68334";
static char text_data_68340_004ac4a4[8] CCM1Q_DATA_AT(004ac4a4) = "68340";
static char text_data_68341_004ac4ac[8] CCM1Q_DATA_AT(004ac4ac) = "68341";
static char text_cpu32_p_004ac4b4[8] CCM1Q_DATA_AT(004ac4b4) = "CPU32P";
static char text_data_68349_004ac4bc[8] CCM1Q_DATA_AT(004ac4bc) = "68349";
static char text_data_68360_004ac4c4[8] CCM1Q_DATA_AT(004ac4c4) = "68360";
static char text_cpu32_x[8] CCM1Q_DATA_AT(004ac4cc) = "CPU32X";
static char text_mcf5200[8] CCM1Q_DATA_AT(004ac4d4) = "MCF5200";
static char text_mcf5202[8] CCM1Q_DATA_AT(004ac4dc) = "MCF5202";
static char text_mcf5203[8] CCM1Q_DATA_AT(004ac4e4) = "MCF5203";
static char text_mcf5204[8] CCM1Q_DATA_AT(004ac4ec) = "MCF5204";
static char text_mcf5206[8] CCM1Q_DATA_AT(004ac4f4) = "MCF5206";
static char text_mcf5206_e[12] CCM1Q_DATA_AT(004ac4fc) = "MCF5206E";
static char text_mcf5307[8] CCM1Q_DATA_AT(004ac508) = "MCF5307";
static char text_d0[4] CCM1Q_DATA_AT(004ac510) = "D0";
static char text_d1[4] CCM1Q_DATA_AT(004ac514) = "D1";
static char text_d2[4] CCM1Q_DATA_AT(004ac518) = "D2";
static char text_d3[4] CCM1Q_DATA_AT(004ac51c) = "D3";
static char text_d4[4] CCM1Q_DATA_AT(004ac520) = "D4";
static char text_d5[4] CCM1Q_DATA_AT(004ac524) = "D5";
static char text_d6[4] CCM1Q_DATA_AT(004ac528) = "D6";
static char text_d7[4] CCM1Q_DATA_AT(004ac52c) = "D7";
static char text_a0[4] CCM1Q_DATA_AT(004ac530) = "A0";
static char text_a1[4] CCM1Q_DATA_AT(004ac534) = "A1";
static char text_a2[4] CCM1Q_DATA_AT(004ac538) = "A2";
static char text_a3[4] CCM1Q_DATA_AT(004ac53c) = "A3";
static char text_a4[4] CCM1Q_DATA_AT(004ac540) = "A4";
static char text_a5[4] CCM1Q_DATA_AT(004ac544) = "A5";
static char text_a6_4[4] CCM1Q_DATA_AT(004ac548) = "A6";
static char text_a7_6[4] CCM1Q_DATA_AT(004ac54c) = "A7";
static char text_fp0[4] CCM1Q_DATA_AT(004ac550) = "FP0";
static char text_fp1[4] CCM1Q_DATA_AT(004ac554) = "FP1";
static char text_fp2[4] CCM1Q_DATA_AT(004ac558) = "FP2";
static char text_fp3[4] CCM1Q_DATA_AT(004ac55c) = "FP3";
static char text_fp4[4] CCM1Q_DATA_AT(004ac560) = "FP4";
static char text_fp5[4] CCM1Q_DATA_AT(004ac564) = "FP5";
static char text_fp6[4] CCM1Q_DATA_AT(004ac568) = "FP6";
static char text_fp7[4] CCM1Q_DATA_AT(004ac56c) = "FP7";
static uint8_t storage_004ac570[4] CCM1Q_DATA_AT(004ac570) = {0};
static char text_eq[4] CCM1Q_DATA_AT(004ac574) = "EQ";
static char text_ne[4] CCM1Q_DATA_AT(004ac578) = "NE";
static char text_lt[4] CCM1Q_DATA_AT(004ac57c) = "LT";
static char text_ge[4] CCM1Q_DATA_AT(004ac580) = "GE";
static char text_gt[4] CCM1Q_DATA_AT(004ac584) = "GT";
static char text_le[4] CCM1Q_DATA_AT(004ac588) = "LE";
static char text_lo[4] CCM1Q_DATA_AT(004ac58c) = "LO";
static char text_hs[4] CCM1Q_DATA_AT(004ac590) = "HS";
static char text_hi[4] CCM1Q_DATA_AT(004ac594) = "HI";
static char text_ls[4] CCM1Q_DATA_AT(004ac598) = "LS";
static char text_t_0[4] CCM1Q_DATA_AT(004ac59c) = "T";
static char string_004ac5a0[4] CCM1Q_DATA_AT(004ac5a0) = "F";
static char text_eq_0[4] CCM1Q_DATA_AT(004ac5a4) = "EQ";
static char text_ne_0[4] CCM1Q_DATA_AT(004ac5a8) = "NE";
static char text_gt_0[4] CCM1Q_DATA_AT(004ac5ac) = "GT";
static char text_ngt[4] CCM1Q_DATA_AT(004ac5b0) = "NGT";
static char text_ge_0[4] CCM1Q_DATA_AT(004ac5b4) = "GE";
static char text_nge[4] CCM1Q_DATA_AT(004ac5b8) = "NGE";
static char text_lt_0[4] CCM1Q_DATA_AT(004ac5bc) = "LT";
static char text_nlt[4] CCM1Q_DATA_AT(004ac5c0) = "NLT";
static char text_le_0[4] CCM1Q_DATA_AT(004ac5c4) = "LE";
static char text_nle[4] CCM1Q_DATA_AT(004ac5c8) = "NLE";
static char a20[4] CCM1Q_DATA_AT(004ac5cc) = "20";
static char text_trgt_init[12] CCM1Q_DATA_AT(004ac5d0) = "trgt_init";
static char text_trgt_init_004ac5dc[12] CCM1Q_DATA_AT(004ac5dc) = "trgt_init";
static char text_align[12] CCM1Q_DATA_AT(004ac5e8) = "\t.ALIGN\t";
static char text_ds_b[8] CCM1Q_DATA_AT(004ac5f4) = "\tDS.B\t";
static char text_dc_b[8] CCM1Q_DATA_AT(004ac5fc) = "\tDC.B\t";
static char text_dc_w_004ac604[8] CCM1Q_DATA_AT(004ac604) = "\tDC.W\t";
static char text_dc_l_004ac60c[8] CCM1Q_DATA_AT(004ac60c) = "\tDC.L\t";
static char text_xdef[8] CCM1Q_DATA_AT(004ac614) = "\tXDEF\t";
static char text_option[12] CCM1Q_DATA_AT(004ac61c) = "\t.OPTION\t";
static char text_section[12] CCM1Q_DATA_AT(004ac628) = "\tSECTION\t";
static char text_noaligndc[16] CCM1Q_DATA_AT(004ac634) = "\t.NOALIGNDC\n";
static char text_small[12] CCM1Q_DATA_AT(004ac644) = "\t.SMALL\n";
static char text_optbrl[12] CCM1Q_DATA_AT(004ac650) = "\t.OPTBRL\n";
static char text_s_code_for_a_function_must_fit_i[48] CCM1Q_DATA_AT(004ac65c) = "%s code for a function must fit in 32K bytes";
static uint8_t a6_form_text_0[4] CCM1Q_DATA_AT(004ac68c) = {0};
static char a6_form_text_1[8] CCM1Q_DATA_AT(004ac690) = "(A6)";
static uint8_t a6_form_text_4[4] CCM1Q_DATA_AT(004ac698) = {0};
static char a6_form_text_5[8] CCM1Q_DATA_AT(004ac69c) = "(A6)";
static char a6_form_text_2[4] CCM1Q_DATA_AT(004ac6a4) = " ";
static char a6_form_text_3[8] CCM1Q_DATA_AT(004ac6a8) = "(A6)";
static uint8_t a6_form_text_6[4] CCM1Q_DATA_AT(004ac6b0) = {0};
static char a6_form_text_7[8] CCM1Q_DATA_AT(004ac6b4) = "(A6)";
static char text_data_998_004ac6bc[8] CCM1Q_DATA_AT(004ac6bc) = "%-_998";
static char a7_form_text_0[4] CCM1Q_DATA_AT(004ac6c4) = "%";
static char a7_form_text_1[8] CCM1Q_DATA_AT(004ac6c8) = "(A7)";
static char text_data_998_004ac6d0[8] CCM1Q_DATA_AT(004ac6d0) = "%-_998";
static char a7_form_text_4[4] CCM1Q_DATA_AT(004ac6d8) = "%";
static char a7_form_text_5[8] CCM1Q_DATA_AT(004ac6dc) = "(A7)";
static char a7_form_text_2[4] CCM1Q_DATA_AT(004ac6e4) = "%+";
static char a7_form_text_3[8] CCM1Q_DATA_AT(004ac6e8) = "(A7)";
static char a7_form_text_6[4] CCM1Q_DATA_AT(004ac6f0) = "%+";
static char a7_form_text_7[8] CCM1Q_DATA_AT(004ac6f4) = "(A7)";
static char call_fragment_x_text[8] CCM1Q_DATA_AT(004ac6fc) = "BSR\t";
static uint8_t call_fragment_y_text[4] CCM1Q_DATA_AT(004ac704) = {0};
static char text_optbsl[12] CCM1Q_DATA_AT(004ac708) = "\t.OPTBSL\n";
static char text_jbsr[8] CCM1Q_DATA_AT(004ac714) = "JBSR\t";
static char text_move_l[12] CCM1Q_DATA_AT(004ac71c) = "MOVE.L\t#";
static char text_g_a0_g_jsr_g_pc_a0_l[28] CCM1Q_DATA_AT(004ac728) = "-$g,A0\n$g\tJSR\t$g(PC,A0.L)";
static char size_suffix_w_text[4] CCM1Q_DATA_AT(004ac744) = ".W";
static char size_suffix_l_text[4] CCM1Q_DATA_AT(004ac748) = ".L";
static char text_tregname[12] CCM1Q_DATA_AT(004ac74c) = "tregname";
static char text_invalid_void_parameter[24] CCM1Q_DATA_AT(004ac758) = "invalid void parameter";
static char text_invalid_class_for_parameter[32] CCM1Q_DATA_AT(004ac770) = "invalid class for parameter";
static char text_identifier_s_cannot_have_q[48] CCM1Q_DATA_AT(004ac790) = "identifier '%s' cannot have :: qualifier";
static char text_missing_type_on_prototype_parame[36] CCM1Q_DATA_AT(004ac7c0) = "missing type on prototype parameter";
static char str_this[8] CCM1Q_DATA_AT(004ac7e4) = "this";
static char text_missing_parameter_after_comma[32] CCM1Q_DATA_AT(004ac7ec) = "missing parameter after comma";
static char text_parameter_omitted_s[24] CCM1Q_DATA_AT(004ac80c) = "parameter omitted '%s'";
static char text_ignoring_expression_post_pre_a[40] CCM1Q_DATA_AT(004ac824) = "Ignoring expression(post/pre): action:";
static char string_004ac84c[4] CCM1Q_DATA_AT(004ac84c) = "\n";
static char text_ignoring_expression_regular_ac[40] CCM1Q_DATA_AT(004ac850) = "Ignoring expression(regular): action:";
static char string_004ac878[4] CCM1Q_DATA_AT(004ac878) = "\n";
static char text_check_post_pre_begin[24] CCM1Q_DATA_AT(004ac87c) = "check_post_pre: begin\n";
static char text_no_match_en[16] CCM1Q_DATA_AT(004ac894) = "\tno match, en:";
static char string_004ac8a4[4] CCM1Q_DATA_AT(004ac8a4) = "\n";
static char text_match_en[12] CCM1Q_DATA_AT(004ac8a8) = "\tmatch, en:";
static char string_004ac8b4[4] CCM1Q_DATA_AT(004ac8b4) = "\n";
static char text_check_post_pre_done[24] CCM1Q_DATA_AT(004ac8b8) = "check_post_pre: done\n";
static char text_postflag_collapse_action_index[40] CCM1Q_DATA_AT(004ac8d0) = "Postflag collapse: action index: %ld\n";
static char text_preflag_not_last_action_index[40] CCM1Q_DATA_AT(004ac8f8) = "Preflag, not last: action index: %ld\n";
static char text_preflag_ba_last_action_index[40] CCM1Q_DATA_AT(004ac920) = "Preflag, BA_LAST: action index: %ld\n";
static char text_adjust_ppnodes_begin[24] CCM1Q_DATA_AT(004ac948) = "adjust_ppnodes - begin\n";
static char text_adjusting_old[16] CCM1Q_DATA_AT(004ac960) = "\tadjusting old:";
static char text_to_new[12] CCM1Q_DATA_AT(004ac970) = " to new:";
static char string_004ac97c[4] CCM1Q_DATA_AT(004ac97c) = "\n";
static char text_adjust_ppnodes_done[24] CCM1Q_DATA_AT(004ac980) = "adjust_ppnodes - done\n";
static char text_sub_pred[12] CCM1Q_DATA_AT(004ac998) = "sub_pred";
static char text_sub_pred_not_found[24] CCM1Q_DATA_AT(004ac9a4) = "sub_pred - not found";
static char text_rpl_pred[12] CCM1Q_DATA_AT(004ac9bc) = "rpl_pred";
static char text_rpl_pred_not_found[24] CCM1Q_DATA_AT(004ac9c8) = "rpl_pred - not found";
static char text_not_adding_preheader_to_very_fir[44] CCM1Q_DATA_AT(004ac9e0) = "Not adding preheader to very first block";
static char text_add_preheader_1[16] CCM1Q_DATA_AT(004aca0c) = "add_preheader-1";
static char text_add_preheader_2[16] CCM1Q_DATA_AT(004aca1c) = "add_preheader-2";
static char text_add_preheader[16] CCM1Q_DATA_AT(004aca2c) = "add_preheader";
static char text_rpl_succ[12] CCM1Q_DATA_AT(004aca3c) = "rpl_succ";
static char text_rpl_succ2[12] CCM1Q_DATA_AT(004aca48) = "rpl_succ2";
static char text_rpl_succ3[12] CCM1Q_DATA_AT(004aca54) = "rpl_succ3";
static char text_rpl_succ4[16] CCM1Q_DATA_AT(004aca60) = "rpl_succ4";
static char a8[2] CCM1Q_DATA_AT(004aca70) = "8";
static uint8_t record_bytes_004aca72[110] CCM1Q_DATA_AT(004aca72) = {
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
static uint32_t newline_seen CCM1Q_DATA_AT(004acae0) = 1;
static uint32_t token_pushed_back CCM1Q_DATA_AT(004acae4) = 0;
static uint32_t previous_token_line CCM1Q_DATA_AT(004acae8) = 0;
static uint32_t current_token_line CCM1Q_DATA_AT(004acaec) = 0;
static char text_ptokpush[12] CCM1Q_DATA_AT(004acaf0) = "ptokpush";
static char text_empty_character_literal[24] CCM1Q_DATA_AT(004acafc) = "empty character literal";
static char text_empty_character_literal_004acb14[24] CCM1Q_DATA_AT(004acb14) = "empty character literal";
static char text_rd_repair_block_seq_ld[28] CCM1Q_DATA_AT(004acb2c) = "RD_repair_block: seq: %ld\n";
static char text_rd_repair_block[16] CCM1Q_DATA_AT(004acb48) = "rd_repair_block";
static char text_pass_d_rd_an[60] CCM1Q_DATA_AT(004acb58) = "\n\n****************\nPass %d - RD analysis\n****************\n";
static char text_group_ld_of_ld_004acb94[20] CCM1Q_DATA_AT(004acb94) = "\nGroup %ld of %ld:\n";
static char text_in_out_gen_kill[64] CCM1Q_DATA_AT(004acba8) = "\t                  IN          OUT         GEN         KILL\n";
static char text_storage_004acbe8[64] CCM1Q_DATA_AT(004acbe8) = "\t               ========    ========    ========    ========\n";
static char text_block_4u_0x_08_x_0x_08_x_0x_08_x_0_004acc28[48] CCM1Q_DATA_AT(004acc28) = "\tBlock %4u:  0x%08X  0x%08X  0x%08X  0x%08X\n";
static char text_action_re[80] CCM1Q_DATA_AT(004acc58) = "\n\n**********************\nAction Reaching Definitions\n***********************\n";
static char text_group_ld_of_ld_004acca8[20] CCM1Q_DATA_AT(004acca8) = "\nGroup %ld of %ld:\n";
static char text_in_out_gen_kill_004accbc[64] CCM1Q_DATA_AT(004accbc) = "\t                   IN          OUT         GEN         KILL\n";
static char text_storage_004accfc[64] CCM1Q_DATA_AT(004accfc) = "\t                ========    ========    ========    ========\n";
static char text_block_4u_0x_08_x_0x_08_x_0x_08_x_0_004acd3c[56] CCM1Q_DATA_AT(004acd3c) = "    Block %4u:       0x%08X  0x%08X  0x%08X  0x%08X\n";
static char text_action_4u_0x_08_x_0x_08_x_0x_08_x_004acd74[52] CCM1Q_DATA_AT(004acd74) = "\tAction %4u:  0x%08X  0x%08X  0x%08X  0x%08X\n";
static char text_repsub_0_d[16] CCM1Q_DATA_AT(004acda8) = "repsub $0 %d";
static char text_misuse_of_internal_symbol_s[32] CCM1Q_DATA_AT(004acdb8) = "misuse of internal symbol '%s'";
static char text_replace[8] CCM1Q_DATA_AT(004acdd8) = "replace";
static char text_repsub_null_0x_l_x[20] CCM1Q_DATA_AT(004acde0) = "repsub null 0x%lX";
static char text_repsub_econ[12] CCM1Q_DATA_AT(004acdf4) = "repsub econ";
static char text_repsub_econ_004ace00[12] CCM1Q_DATA_AT(004ace00) = "repsub econ";
static char text_data_998_004ace0c[8] CCM1Q_DATA_AT(004ace0c) = "-_998";
static char text_repsub_flt[12] CCM1Q_DATA_AT(004ace14) = "repsub flt";
static char text_repsub_tmp_s[16] CCM1Q_DATA_AT(004ace20) = "repsub tmp: %s";
static char text_repsub_tick_s[16] CCM1Q_DATA_AT(004ace30) = "repsub tick: %s";
static char text_repsub_s[16] CCM1Q_DATA_AT(004ace40) = "repsub %: %s";
static char text_replace_jn[12] CCM1Q_DATA_AT(004ace50) = "replace $Jn";
static char text_stk_s_004ace5c[12] CCM1Q_DATA_AT(004ace5c) = "\n\t.STK\t-%s";
static char text_replace_no_iname[20] CCM1Q_DATA_AT(004ace68) = "replace - no iname";
static char text_replace_no_barg[20] CCM1Q_DATA_AT(004ace7c) = "replace - no barg";
static char text_replace_bad_k[20] CCM1Q_DATA_AT(004ace90) = "replace - bad $K";
static char text_replace_dup_iname[20] CCM1Q_DATA_AT(004acea4) = "replace - dup iname";
static char text_repsub_s_004aceb8[16] CCM1Q_DATA_AT(004aceb8) = "repsub $: %s";
static char text_repsub_overflow_s[20] CCM1Q_DATA_AT(004acec8) = "repsub overflow: %s";
static char text_zapreg_zap_bad_partition[28] CCM1Q_DATA_AT(004acedc) = "zapreg, zap, bad partition";
static char text_zapreg_bad_zap_s[20] CCM1Q_DATA_AT(004acef8) = "zapreg, bad zap:%s";
static char text_per_adjust_1[16] CCM1Q_DATA_AT(004acf0c) = "per_adjust 1";
static char text_per_adjust_2[16] CCM1Q_DATA_AT(004acf1c) = "per_adjust 2";
static char text_per_adjust_2_004acf2c[16] CCM1Q_DATA_AT(004acf2c) = "per_adjust 2";
static char text_rputs_s[12] CCM1Q_DATA_AT(004acf3c) = "rputs: %s\n";
static char text_find_scopes_6[16] CCM1Q_DATA_AT(004acf48) = "find_scopes - 6";
static char text_find_scopes_unknown_action[32] CCM1Q_DATA_AT(004acf58) = "find_scopes - unknown action";
static const void * link_address_004acf78 CCM1Q_DATA_AT(004acf78) = ref_index_scratch_rule_004a90a0;
static const void * link_address_004acf7c CCM1Q_DATA_AT(004acf7c) = ref_data_004a90b8_004a90b8;
static const void * link_addresses_004acf80[5] CCM1Q_DATA_AT(004acf80) = {
    ref_data_004a90d0_004a90d0, ref_data_004a90e8_004a90e8, ref_data_004a9100_004a9100,
    ref_data_004a9118_004a9118, ref_data_004a9130_004a9130,
};
static uint8_t alignment_004acf94[4] CCM1Q_DATA_AT(004acf94) = {0};
static uint8_t record_bytes_004acf98[88] CCM1Q_DATA_AT(004acf98) = {
    0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00,
    0x04, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00, 0x31, 0x00, 0x00, 0x00,
    0x12, 0x00, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x16, 0x00, 0x00, 0x00,
    0x18, 0x00, 0x00, 0x00, 0x1a, 0x00, 0x00, 0x00, 0x1c, 0x00, 0x00, 0x00,
    0x34, 0x00, 0x00, 0x00, 0x35, 0x00, 0x00, 0x00, 0x32, 0x20, 0x00, 0x00,
    0x33, 0x00, 0x00, 0x00, 0x01, 0x02, 0x03, 0x04, 0x30, 0x31, 0x12, 0x14,
    0x16, 0x18, 0x1a, 0x1c, 0x20, 0x34, 0x35, 0x32, 0x33, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static const void * type_selector_sets[18] CCM1Q_DATA_AT(004acff0) = {
    ref_data_004ad038_004ad038, ref_data_004acf98_004acf98, ref_data_004acf9c_004acf9c,
    ref_data_004acfa0_004acfa0, ref_data_004acfa4_004acfa4, ref_data_004acfa8_004acfa8,
    ref_data_004acfac_004acfac, ref_data_004acfb0_004acfb0, ref_data_004acfb4_004acfb4,
    ref_data_004acfb8_004acfb8, ref_data_004acfbc_004acfbc, ref_data_004acfc0_004acfc0,
    ref_data_004acfc4_004acfc4, ref_data_004acfc8_004acfc8, ref_data_004acfcc_004acfcc,
    ref_data_004acfd0_004acfd0, ref_data_004acfd4_004acfd4, ref_data_004acfd8_004acfd8,
};
static uint8_t storage_004ad038[4] CCM1Q_DATA_AT(004ad038) = {0};
static char text_cmpcc_d[12] CCM1Q_DATA_AT(004ad03c) = "cmpcc %d";
static char text_chkcon_d[12] CCM1Q_DATA_AT(004ad048) = "chkcon %d";
static char text_chkfcon_d[12] CCM1Q_DATA_AT(004ad054) = "chkfcon %d";
static char text_tmpneeds_d[12] CCM1Q_DATA_AT(004ad060) = "tmpneeds %d";
static char text_ld[4] CCM1Q_DATA_AT(004ad06c) = "%ld";
static char text_flt_08_08l_x_08_08l_x[24] CCM1Q_DATA_AT(004ad070) = "flt:%08.08lX%08.08lX";
static char string_004ad088[4] CCM1Q_DATA_AT(004ad088) = "( ";
static char text_s_0[8] CCM1Q_DATA_AT(004ad08c) = " %s ";
static char string_004ad094[4] CCM1Q_DATA_AT(004ad094) = " )";
static char string_004ad098[4] CCM1Q_DATA_AT(004ad098) = "( ";
static char text_storage_004ad09c[8] CCM1Q_DATA_AT(004ad09c) = " ) \077 (";
static char text_storage_004ad0a4[8] CCM1Q_DATA_AT(004ad0a4) = " ) : (";
static char string_004ad0ac[4] CCM1Q_DATA_AT(004ad0ac) = " )";
static char text_s_1[4] CCM1Q_DATA_AT(004ad0b0) = "%s(";
static char text_enone[8] CCM1Q_DATA_AT(004ad0b4) = "ENONE";
static char text_estk[8] CCM1Q_DATA_AT(004ad0bc) = "ESTK";
static char text_econd[8] CCM1Q_DATA_AT(004ad0c4) = "ECOND:";
static char text_ereg_unchosen[16] CCM1Q_DATA_AT(004ad0cc) = "EREG:unchosen";
static char text_s_2[8] CCM1Q_DATA_AT(004ad0dc) = "& %s";
static char text_pc[8] CCM1Q_DATA_AT(004ad0e4) = "(pc)";
static char text_ld_0[4] CCM1Q_DATA_AT(004ad0ec) = "%ld";
static char text_data_0x_02_2x_004ad0f0[12] CCM1Q_DATA_AT(004ad0f0) = "0x%02.2x";
static char string_004ad0fc[4] CCM1Q_DATA_AT(004ad0fc) = "=";
static char string_004ad100[4] CCM1Q_DATA_AT(004ad100) = "+=";
static char string_004ad104[4] CCM1Q_DATA_AT(004ad104) = "-=";
static char string_004ad108[4] CCM1Q_DATA_AT(004ad108) = "*=";
static char string_004ad10c[4] CCM1Q_DATA_AT(004ad10c) = "/=";
static char string_004ad110[4] CCM1Q_DATA_AT(004ad110) = "%=";
static char string_004ad114[4] CCM1Q_DATA_AT(004ad114) = ">>=";
static char string_004ad118[4] CCM1Q_DATA_AT(004ad118) = "<<=";
static char string_004ad11c[4] CCM1Q_DATA_AT(004ad11c) = "&=";
static char string_004ad120[4] CCM1Q_DATA_AT(004ad120) = "^=";
static char string_004ad124[4] CCM1Q_DATA_AT(004ad124) = "|=";
static char string_004ad128[4] CCM1Q_DATA_AT(004ad128) = "|";
static char string_004ad12c[4] CCM1Q_DATA_AT(004ad12c) = "^";
static char string_004ad130[4] CCM1Q_DATA_AT(004ad130) = "&";
static char string_004ad134[4] CCM1Q_DATA_AT(004ad134) = "==";
static char string_004ad138[4] CCM1Q_DATA_AT(004ad138) = "!=";
static char string_004ad13c[4] CCM1Q_DATA_AT(004ad13c) = "<";
static char string_004ad140[4] CCM1Q_DATA_AT(004ad140) = ">";
static char string_004ad144[4] CCM1Q_DATA_AT(004ad144) = "<=";
static char string_004ad148[4] CCM1Q_DATA_AT(004ad148) = ">=";
static char string_004ad14c[4] CCM1Q_DATA_AT(004ad14c) = "<<";
static char string_004ad150[4] CCM1Q_DATA_AT(004ad150) = ">>";
static char string_004ad154[4] CCM1Q_DATA_AT(004ad154) = "+";
static char string_004ad158[4] CCM1Q_DATA_AT(004ad158) = "-";
static char string_004ad15c[4] CCM1Q_DATA_AT(004ad15c) = "*";
static char string_004ad160[4] CCM1Q_DATA_AT(004ad160) = "/";
static char string_004ad164[4] CCM1Q_DATA_AT(004ad164) = "%";
static char string_004ad168[4] CCM1Q_DATA_AT(004ad168) = "*";
static char string_004ad16c[4] CCM1Q_DATA_AT(004ad16c) = "&";
static char string_004ad170[4] CCM1Q_DATA_AT(004ad170) = "-";
static char string_004ad174[4] CCM1Q_DATA_AT(004ad174) = "-=";
static char string_004ad178[4] CCM1Q_DATA_AT(004ad178) = "!";
static char string_004ad17c[4] CCM1Q_DATA_AT(004ad17c) = "!!";
static char string_004ad180[4] CCM1Q_DATA_AT(004ad180) = "~";
static char string_004ad184[4] CCM1Q_DATA_AT(004ad184) = "~=";
static char text_ecast[8] CCM1Q_DATA_AT(004ad188) = "ECAST";
static char text_ecasteq[8] CCM1Q_DATA_AT(004ad190) = "ECASTEQ";
static char text_data_0x00[12] CCM1Q_DATA_AT(004ad198) = ";   0x00\n";
static char string_004ad1a4[8] CCM1Q_DATA_AT(004ad1a4) = ";   ";
static char text_side_expression[20] CCM1Q_DATA_AT(004ad1ac) = "side expression\n";
static char string_004ad1c0[4] CCM1Q_DATA_AT(004ad1c0) = " ";
static char text_side[8] CCM1Q_DATA_AT(004ad1c4) = "side";
static char text_data_15s_s_s[16] CCM1Q_DATA_AT(004ad1cc) = "  %-15s%*s%s";
static char string_004ad1dc[4] CCM1Q_DATA_AT(004ad1dc) = "\077";
static char string_004ad1e0[4] CCM1Q_DATA_AT(004ad1e0) = ":";
static char string_004ad1e4[8] CCM1Q_DATA_AT(004ad1e4) = ";   ";
static char string_004ad1ec[4] CCM1Q_DATA_AT(004ad1ec) = "(";
static char string_004ad1f0[4] CCM1Q_DATA_AT(004ad1f0) = ")";
static char text_c_0[4] CCM1Q_DATA_AT(004ad1f4) = "c";
static char text_v_0[4] CCM1Q_DATA_AT(004ad1f8) = "v";
static char string_004ad1fc[4] CCM1Q_DATA_AT(004ad1fc) = "\n";
static uint8_t storage_004ad200[8] CCM1Q_DATA_AT(004ad200) = {0};
static char string_004ad208[4] CCM1Q_DATA_AT(004ad208) = " ";
static char text_data_15s_s_s_s[16] CCM1Q_DATA_AT(004ad20c) = "  %-15s%*s%s%s";
static char text_storage_004ad21c[12] CCM1Q_DATA_AT(004ad21c) = "----------\n";
static uint8_t storage_004ad228[4] CCM1Q_DATA_AT(004ad228) = {0};
static char text_flags[12] CCM1Q_DATA_AT(004ad22c) = ":\tFlags: ";
static char text_data_0x_04_4x[12] CCM1Q_DATA_AT(004ad238) = "0x%04.4x";
static char string_004ad244[4] CCM1Q_DATA_AT(004ad244) = "\n\t\t";
static char text_data_0x_02_2x_004ad248[12] CCM1Q_DATA_AT(004ad248) = "0x%02.2x";
static char text_seq_ld[12] CCM1Q_DATA_AT(004ad254) = "Seq = %ld";
static char text_index_ld[12] CCM1Q_DATA_AT(004ad260) = "Index = %ld";
static char text_branchers_2d_br_type_s[44] CCM1Q_DATA_AT(004ad26c) = ", Branchers = %2d, br_type = %s, dest = ";
static char string_004ad298[4] CCM1Q_DATA_AT(004ad298) = "\n";
static char text_switch_branch_points[24] CCM1Q_DATA_AT(004ad29c) = "\tSwitch Branch Points: ";
static char text_default_dest[20] CCM1Q_DATA_AT(004ad2b4) = ", default dest: ";
static char string_004ad2c8[4] CCM1Q_DATA_AT(004ad2c8) = "\n";
static char text_value_0x_08lx_dest[28] CCM1Q_DATA_AT(004ad2cc) = "\t\tValue: 0x%08lx, Dest: ";
static char string_004ad2e8[4] CCM1Q_DATA_AT(004ad2e8) = "\n";
static char string_004ad2ec[4] CCM1Q_DATA_AT(004ad2ec) = "\t";
static char text_data_0x_02_2x_004ad2f0[12] CCM1Q_DATA_AT(004ad2f0) = "0x%02.2x";
static char text_action_type_s_flags[28] CCM1Q_DATA_AT(004ad2fc) = ": action type: %s, flags=";
static char state_004ad318[4] CCM1Q_DATA_AT(004ad318) = {0};
static char text_af_dbsym[12] CCM1Q_DATA_AT(004ad31c) = "AF_DBSYM";
static char text_af_fold[8] CCM1Q_DATA_AT(004ad328) = "AF_FOLD";
static char text_af_split[12] CCM1Q_DATA_AT(004ad330) = "AF_SPLIT";
static char text_en_004ad33c[8] CCM1Q_DATA_AT(004ad33c) = ", en: ";
static char prefix[4] CCM1Q_DATA_AT(004ad344) = ", ";
static char text_en_004ad348[8] CCM1Q_DATA_AT(004ad348) = ", en: ";
static char string_004ad350[4] CCM1Q_DATA_AT(004ad350) = "\n";
static char text_sym[12] CCM1Q_DATA_AT(004ad354) = ",  sym: ";
static char text_class_s[12] CCM1Q_DATA_AT(004ad360) = ", class: %s";
static char text_name_s[12] CCM1Q_DATA_AT(004ad36c) = "\n\t\tname: %s";
static char text_lineno_d[16] CCM1Q_DATA_AT(004ad378) = ",  lineno: %d";
static char text_region_s_align_d_label_lo[36] CCM1Q_DATA_AT(004ad388) = ", region:%s, align:%d, label:%lo\n";
static char text_text_s[12] CCM1Q_DATA_AT(004ad3ac) = "\ttext: \"%s\"";
static char text_region_s_size_d_value_ld[32] CCM1Q_DATA_AT(004ad3b8) = ", region:%s, size:%d, value:%ld";
static char text_region_s_size_d[24] CCM1Q_DATA_AT(004ad3d8) = ", region:%s, size:%d";
static char text_region_s_padsize_ld[28] CCM1Q_DATA_AT(004ad3f0) = ", region:%s, padsize:%ld";
static char text_region_s_size_d_tcode_d[32] CCM1Q_DATA_AT(004ad40c) = ", region:%s, size:%d, tcode=%d\n";
static char text_text_s_004ad42c[12] CCM1Q_DATA_AT(004ad42c) = "\ttext: \"%s\"";
static char text_region_s_align_d_name_s[32] CCM1Q_DATA_AT(004ad438) = ", region:%s, align:%d, name:%s";
static char text_data_extern_004ad458[8] CCM1Q_DATA_AT(004ad458) = "extern";
static char text_data_static_004ad460[8] CCM1Q_DATA_AT(004ad460) = "static";
static char text_region_s_align_d_size_ld[52] CCM1Q_DATA_AT(004ad468) = ", region:%s, align:%d, size:%ld, type=%s, name:%s\n";
static char string_004ad49c[4] CCM1Q_DATA_AT(004ad49c) = "\t";
static char text_unknown_action_1[20] CCM1Q_DATA_AT(004ad4a0) = "unknown action - 1";
static char string_004ad4b4[4] CCM1Q_DATA_AT(004ad4b4) = "\n";
static char a0x_x[8] CCM1Q_DATA_AT(004ad4b8) = "0x%x";
static char text_s_3[4] CCM1Q_DATA_AT(004ad4c0) = "%s\n";
static char text_soff_lx_regs_lx[24] CCM1Q_DATA_AT(004ad4c4) = "%soff=%lx, regs=%lx\n";
static char text_no_index[12] CCM1Q_DATA_AT(004ad4dc) = ", no index";
static char text_index_ld_004ad4e8[16] CCM1Q_DATA_AT(004ad4e8) = ", Index: %ld";
static char text_lineno_ld[16] CCM1Q_DATA_AT(004ad4f8) = ", lineno = %ld";
static uint32_t value_004ad508 CCM1Q_DATA_AT(004ad508) = 0x004b4e55;
static char text_poss[8] CCM1Q_DATA_AT(004ad50c) = "POSS";
static char text_yes[4] CCM1Q_DATA_AT(004ad514) = "YES";
static char text_no[4] CCM1Q_DATA_AT(004ad518) = "NO";
static char text_yesp[8] CCM1Q_DATA_AT(004ad51c) = "YESP";
static char text_move[8] CCM1Q_DATA_AT(004ad524) = "MOVE";
static char string_004ad52c[4] CCM1Q_DATA_AT(004ad52c) = "\077\077\077";
static char text_inv_s[12] CCM1Q_DATA_AT(004ad530) = ", inv:%s";
static char text_ss_0[8] CCM1Q_DATA_AT(004ad53c) = "%s%s";
static char string_004ad544[4] CCM1Q_DATA_AT(004ad544) = "|";
static char text_bb_clnens_unknown_action_1[32] CCM1Q_DATA_AT(004ad548) = "bb_clnens - unknown action 1";
static char text_bb_chkens_unknown_block_exit_1[36] CCM1Q_DATA_AT(004ad568) = "bb_chkens - unknown block exit 1";
static char text_bb_chkens_unknown_action[28] CCM1Q_DATA_AT(004ad58c) = "bb_chkens - unknown action";
static char text_bb_chkens_unknown_block_exit[32] CCM1Q_DATA_AT(004ad5a8) = "bb_chkens - unknown block exit";
static char text_storage_004ad5c8[12] CCM1Q_DATA_AT(004ad5c8) = "*******\n";
static char text_objects[12] CCM1Q_DATA_AT(004ad5d4) = "Objects\n";
static char text_storage_004ad5e0[12] CCM1Q_DATA_AT(004ad5e0) = "*******\n";
static char text_index_ld_004ad5ec[16] CCM1Q_DATA_AT(004ad5ec) = "   Index %ld:";
static char text_var_index_ld[16] CCM1Q_DATA_AT(004ad5fc) = " var_index %ld:";
static char text_flags_004ad60c[12] CCM1Q_DATA_AT(004ad60c) = " Flags: ";
static uint8_t storage_004ad618[4] CCM1Q_DATA_AT(004ad618) = {0};
static char text_variant[8] CCM1Q_DATA_AT(004ad61c) = "VARIANT";
static char text_mortal[8] CCM1Q_DATA_AT(004ad624) = "MORTAL";
static char text_arg[4] CCM1Q_DATA_AT(004ad62c) = "ARG";
static char text_suballoc[12] CCM1Q_DATA_AT(004ad630) = "SUBALLOC";
static char text_address[8] CCM1Q_DATA_AT(004ad63c) = "ADDRESS";
static char text_adrauto[8] CCM1Q_DATA_AT(004ad644) = "ADRAUTO";
static char a0_1[4] CCM1Q_DATA_AT(004ad64c) = "0";
static char text_lr_simple_004ad650[12] CCM1Q_DATA_AT(004ad650) = "LR_SIMPLE";
static char text_lr_complex_004ad65c[12] CCM1Q_DATA_AT(004ad65c) = "LR_COMPLEX";
static char text_lr_adrauto_004ad668[12] CCM1Q_DATA_AT(004ad668) = "LR_ADRAUTO";
static char text_lr_call_004ad674[8] CCM1Q_DATA_AT(004ad674) = "LR_CALL";
static char text_freq_name_s_child_ndx_ld[60] CCM1Q_DATA_AT(004ad67c) = ", freq_name: %s, child_ndx: %ld, savings: %ld,%ld, name=%s\n";
static char text_lr_param1_004ad6b8[12] CCM1Q_DATA_AT(004ad6b8) = "LR_PARAM1";
static char text_lr_param2_004ad6c4[12] CCM1Q_DATA_AT(004ad6c4) = "LR_PARAM2";
static char text_lr_param4_004ad6d0[12] CCM1Q_DATA_AT(004ad6d0) = "LR_PARAM4";
static char text_lr_paramf4_004ad6dc[12] CCM1Q_DATA_AT(004ad6dc) = "LR_PARAMF4";
static char text_lr_paramf8_004ad6e8[12] CCM1Q_DATA_AT(004ad6e8) = "LR_PARAMF8";
static char text_lr_paramp2_004ad6f4[12] CCM1Q_DATA_AT(004ad6f4) = "LR_PARAMP2";
static char text_lr_paramp4_004ad700[12] CCM1Q_DATA_AT(004ad700) = "LR_PARAMP4";
static char text_lr_auto1_004ad70c[12] CCM1Q_DATA_AT(004ad70c) = "LR_AUTO1";
static char text_lr_auto2_004ad718[12] CCM1Q_DATA_AT(004ad718) = "LR_AUTO2";
static char text_lr_auto4_004ad724[12] CCM1Q_DATA_AT(004ad724) = "LR_AUTO4";
static char text_lr_autof4_004ad730[12] CCM1Q_DATA_AT(004ad730) = "LR_AUTOF4";
static char text_lr_autof8_004ad73c[12] CCM1Q_DATA_AT(004ad73c) = "LR_AUTOF8";
static char text_lr_autop2_004ad748[12] CCM1Q_DATA_AT(004ad748) = "LR_AUTOP2";
static char text_lr_autop4_004ad754[12] CCM1Q_DATA_AT(004ad754) = "LR_AUTOP4";
static char text_type_s_savings_ld_ld_na[40] CCM1Q_DATA_AT(004ad760) = ", type: %s, savings: %ld,%ld, name=%s\n";
static char text_show_objects[16] CCM1Q_DATA_AT(004ad788) = "show_objects";
static char string_004ad798[4] CCM1Q_DATA_AT(004ad798) = "\n";
static char text_ss_1[8] CCM1Q_DATA_AT(004ad79c) = "%s%s";
static char string_004ad7a4[4] CCM1Q_DATA_AT(004ad7a4) = "|";
static char text_no_name_ndx_ld[20] CCM1Q_DATA_AT(004ad7a8) = "no_name, ndx=%ld";
static char string_004ad7bc[4] CCM1Q_DATA_AT(004ad7bc) = "+";
static uint8_t storage_004ad7c0[4] CCM1Q_DATA_AT(004ad7c0) = {0};
static char text_s_s_ld[12] CCM1Q_DATA_AT(004ad7c4) = "_%s%s%ld";
static char text_storage_004ad7d0[16] CCM1Q_DATA_AT(004ad7d0) = "***********\n";
static char text_definitions[16] CCM1Q_DATA_AT(004ad7e0) = "Definitions\n";
static char text_storage_004ad7f0[16] CCM1Q_DATA_AT(004ad7f0) = "***********\n";
static char text_free[8] CCM1Q_DATA_AT(004ad800) = "(Free) ";
static uint8_t storage_004ad808[4] CCM1Q_DATA_AT(004ad808) = {0};
static char text_index_ld_s_object_index_ld[44] CCM1Q_DATA_AT(004ad80c) = "\tIndex: %ld, %sObject index: %ld, name=%s\n";
static char string_004ad838[4] CCM1Q_DATA_AT(004ad838) = "\n";
static char text_storage_004ad83c[24] CCM1Q_DATA_AT(004ad83c) = "\n*******************\n";
static char text_variant_frequencies[24] CCM1Q_DATA_AT(004ad854) = "Variant Frequencies\n";
static char text_storage_004ad86c[24] CCM1Q_DATA_AT(004ad86c) = "*******************\n";
static char string_004ad884[4] CCM1Q_DATA_AT(004ad884) = "\n";
static char a8ld[8] CCM1Q_DATA_AT(004ad888) = "%8ld";
static char string_004ad890[4] CCM1Q_DATA_AT(004ad890) = "\n";
static char text_storage_004ad894[12] CCM1Q_DATA_AT(004ad894) = "    ====";
static char string_004ad8a0[4] CCM1Q_DATA_AT(004ad8a0) = "\n";
static char text_s_4[4] CCM1Q_DATA_AT(004ad8a4) = "%s,";
static char text_variant_defs_s[28] CCM1Q_DATA_AT(004ad8a8) = "   = variant_defs[ %s ]\n";
static char text_s_5[4] CCM1Q_DATA_AT(004ad8c4) = "%s,";
static char text_variant_uses_s[28] CCM1Q_DATA_AT(004ad8c8) = "   = variant_uses[ %s ]\n";
static char string_004ad8e4[4] CCM1Q_DATA_AT(004ad8e4) = "\n";
static char string_004ad8e8[4] CCM1Q_DATA_AT(004ad8e8) = " ";
static char a7s[4] CCM1Q_DATA_AT(004ad8ec) = "%7s";
static char a7ld[8] CCM1Q_DATA_AT(004ad8f0) = "%7ld";
static char text_object_in_scope[16] CCM1Q_DATA_AT(004ad8f8) = "object_in_scope";
static char text_storage_004ad908[24] CCM1Q_DATA_AT(004ad908) = "\n*********************\n";
static char text_invariant_frequencies[24] CCM1Q_DATA_AT(004ad920) = "Invariant Frequencies\n";
static char text_storage_004ad938[24] CCM1Q_DATA_AT(004ad938) = "*********************\n";
static char string_004ad950[4] CCM1Q_DATA_AT(004ad950) = "\n";
static char a8ld_0[8] CCM1Q_DATA_AT(004ad954) = "%8ld";
static char string_004ad95c[4] CCM1Q_DATA_AT(004ad95c) = "\n";
static char text_storage_004ad960[12] CCM1Q_DATA_AT(004ad960) = "    ====";
static char string_004ad96c[4] CCM1Q_DATA_AT(004ad96c) = "\n";
static char text_s_6[4] CCM1Q_DATA_AT(004ad970) = "%s,";
static char string_004ad974[4] CCM1Q_DATA_AT(004ad974) = "&";
static uint8_t storage_004ad978[4] CCM1Q_DATA_AT(004ad978) = {0};
static char text_invariant_uses_s_s[32] CCM1Q_DATA_AT(004ad97c) = "   = invariant_uses[ %s%s ]\n";
static char text_storage_004ad99c[20] CCM1Q_DATA_AT(004ad99c) = "\n*****************\n";
static char text_variant_lifetimes[20] CCM1Q_DATA_AT(004ad9b0) = "Variant Lifetimes\n";
static char text_storage_004ad9c4[20] CCM1Q_DATA_AT(004ad9c4) = "*****************\n";
static char string_004ad9d8[4] CCM1Q_DATA_AT(004ad9d8) = "\n";
static char a8ld_1[8] CCM1Q_DATA_AT(004ad9dc) = "%8ld";
static char string_004ad9e4[4] CCM1Q_DATA_AT(004ad9e4) = "\n";
static char text_storage_004ad9e8[12] CCM1Q_DATA_AT(004ad9e8) = "    ====";
static char string_004ad9f4[4] CCM1Q_DATA_AT(004ad9f4) = "\n";
static char text_s_7[4] CCM1Q_DATA_AT(004ad9f8) = "%s,";
static char text_variant_lives_s[28] CCM1Q_DATA_AT(004ad9fc) = "   = variant_lives[ %s ]\n";
static char string_004ada18[4] CCM1Q_DATA_AT(004ada18) = " ";
static char a7s_0[4] CCM1Q_DATA_AT(004ada1c) = "%7s";
static char a7ld_0[8] CCM1Q_DATA_AT(004ada20) = "%7ld";
static char text_storage_004ada28[24] CCM1Q_DATA_AT(004ada28) = "\n*******************\n";
static char text_invariant_lifetimes[24] CCM1Q_DATA_AT(004ada40) = "Invariant Lifetimes\n";
static char text_storage_004ada58[24] CCM1Q_DATA_AT(004ada58) = "*******************\n";
static char string_004ada70[4] CCM1Q_DATA_AT(004ada70) = "\n";
static char a8ld_2[8] CCM1Q_DATA_AT(004ada74) = "%8ld";
static char string_004ada7c[4] CCM1Q_DATA_AT(004ada7c) = "\n";
static char text_storage_004ada80[12] CCM1Q_DATA_AT(004ada80) = "    ====";
static char string_004ada8c[4] CCM1Q_DATA_AT(004ada8c) = "\n";
static char text_s_8[4] CCM1Q_DATA_AT(004ada90) = "%s,";
static char string_004ada94[4] CCM1Q_DATA_AT(004ada94) = "&";
static uint8_t storage_004ada98[4] CCM1Q_DATA_AT(004ada98) = {0};
static char text_invariant_lives_s_s[32] CCM1Q_DATA_AT(004ada9c) = "   = invariant_lives[ %s%s ]\n";
static char text_invariant_l[68] CCM1Q_DATA_AT(004adabc) = "\n\n********************\nInvariant Load Points\n********************\n";
static char string_004adb00[4] CCM1Q_DATA_AT(004adb00) = "&";
static uint8_t storage_004adb04[4] CCM1Q_DATA_AT(004adb04) = {0};
static char text_s_loadpoint_s_s[24] CCM1Q_DATA_AT(004adb08) = "%s = loadpoint[ %s%s ]\n";
static char text_storage_004adb20[12] CCM1Q_DATA_AT(004adb20) = "        ";
static char text_data_4u[8] CCM1Q_DATA_AT(004adb2c) = "    %4u";
static char text_storage_004adb34[64] CCM1Q_DATA_AT(004adb34) = "\n\n*********************************************************\n";
static char text_closest_dominators_loop_levels[60] CCM1Q_DATA_AT(004adb74) = "Closest Dominators, Loop Levels, and Depth-first Ordering\n";
static char text_storage_004adbb0[60] CCM1Q_DATA_AT(004adbb0) = "*********************************************************\n";
static char text_dominator_closest_loop_depth_fir[68] CCM1Q_DATA_AT(004adbec) = "             Dominator      Closest        Loop      Depth-first\n";
static char text_level_dominator_level_order[60] CCM1Q_DATA_AT(004adc30) = "             Level          Dominator      Level     Order\n";
static char text_storage_004adc6c[68] CCM1Q_DATA_AT(004adc6c) = "             =========      =========      =====     ===========\n";
static char text_block_4u[16] CCM1Q_DATA_AT(004adcb0) = "Block %4u = ";
static char a4u_0[4] CCM1Q_DATA_AT(004adcc0) = "%4u";
static char text_storage_004adcc4[12] CCM1Q_DATA_AT(004adcc4) = "           ";
static char string_004adcd0[8] CCM1Q_DATA_AT(004adcd0) = "    ";
static char a4u_1[4] CCM1Q_DATA_AT(004adcd8) = "%4u";
static char text_storage_004adcdc[12] CCM1Q_DATA_AT(004adcdc) = "           ";
static char a4u_2[4] CCM1Q_DATA_AT(004adce8) = "%4u";
static char text_storage_004adcec[12] CCM1Q_DATA_AT(004adcec) = "           ";
static char a4u_3[4] CCM1Q_DATA_AT(004adcf8) = "%4u";
static char string_004adcfc[4] CCM1Q_DATA_AT(004adcfc) = "\n";
static char string_004add00[4] CCM1Q_DATA_AT(004add00) = "\n";
static char text_level_header_members[24] CCM1Q_DATA_AT(004add04) = "Level\tHeader\tMembers\n";
static char text_storage_004add1c[24] CCM1Q_DATA_AT(004add1c) = "=====\t======\t=======\n";
static char a4u_4[4] CCM1Q_DATA_AT(004add34) = "%4u";
static char string_004add38[4] CCM1Q_DATA_AT(004add38) = "\n\t";
static char string_004add3c[4] CCM1Q_DATA_AT(004add3c) = "\n";
static char text_data_4u_c_c[12] CCM1Q_DATA_AT(004add40) = "\t%4u%c%c";
static char text_storage_004add4c[24] CCM1Q_DATA_AT(004add4c) = "\n******************\n";
static char text_block_predecessors[20] CCM1Q_DATA_AT(004add64) = "Block Predecessors\n";
static char text_storage_004add78[20] CCM1Q_DATA_AT(004add78) = "******************\n";
static char string_004add8c[4] CCM1Q_DATA_AT(004add8c) = "\n";
static char text_block_4u_004add90[16] CCM1Q_DATA_AT(004add90) = "Block %4u = ";
static char text_snone[8] CCM1Q_DATA_AT(004adda0) = "%snone";
static char text_storage_004adda8[16] CCM1Q_DATA_AT(004adda8) = "\n             ";
static uint8_t storage_004addb8[4] CCM1Q_DATA_AT(004addb8) = {0};
static char text_s_4u[8] CCM1Q_DATA_AT(004addbc) = "%s%4u";
static char string_004addc4[4] CCM1Q_DATA_AT(004addc4) = ",  ";
static char string_004addc8[4] CCM1Q_DATA_AT(004addc8) = "\n";
static uint32_t stack_pop_drop_limit CCM1Q_DATA_AT(004addcc) = 0x0000003f;
static char text_members_do_not_take_storage_clas[40] CCM1Q_DATA_AT(004addd0) = "members do not take storage classes";
static char text_invalid_storage_class_for_member_004addf8[40] CCM1Q_DATA_AT(004addf8) = "invalid storage class for member";
static char text_members_cannot_be_functions[32] CCM1Q_DATA_AT(004ade20) = "members cannot be functions";
static char text_only_integer_and_unsigned_fields[48] CCM1Q_DATA_AT(004ade40) = "only integer and unsigned fields are allowed";
static char text_field_width_must_be_less_than_d[40] CCM1Q_DATA_AT(004ade70) = "field width must be less than %d";
static char text_member_has_same_name_as_class[40] CCM1Q_DATA_AT(004ade98) = "member has same name as class '%s'";
static char text_qualifier_not_allowed_in_me[56] CCM1Q_DATA_AT(004adec0) = "'::' qualifier not allowed in member declaration";
static char text_decl_specifier_missing_for_non_f[48] CCM1Q_DATA_AT(004adef8) = "decl-specifier missing for non-function member";
static char text_data_union_004adf28[8] CCM1Q_DATA_AT(004adf28) = "union";
static char text_class_struct[16] CCM1Q_DATA_AT(004adf30) = "class/struct";
static char text_data_struct_004adf40[8] CCM1Q_DATA_AT(004adf40) = "struct";
static char text_base_class_illegal_for_union[32] CCM1Q_DATA_AT(004adf48) = "base class illegal for union";
static char text_maximum_class_nesting_level_exce[40] CCM1Q_DATA_AT(004adf68) = "maximum class nesting level exceeded";
static char text_access_declaration_must_be_follo[52] CCM1Q_DATA_AT(004adf90) = "access declaration must be followed by semicolon";
static char text_skipping_garbage_004adfc4[20] CCM1Q_DATA_AT(004adfc4) = "skipping garbage";
static char text_union_may_not_have_virtual_funct[40] CCM1Q_DATA_AT(004adfd8) = "union may not have virtual functions";
static char text_operator_new_004ae000[16] CCM1Q_DATA_AT(004ae000) = "operator new";
static char text_operator_delete_004ae010[16] CCM1Q_DATA_AT(004ae010) = "operator delete";
static char text_virtual_applies_only_to_function[36] CCM1Q_DATA_AT(004ae020) = "virtual applies only to functions";
static char text_friend_applies_only_to_functions[52] CCM1Q_DATA_AT(004ae044) = "friend applies only to functions and class names";
static char text_union_may_not_have_static_data_m[40] CCM1Q_DATA_AT(004ae078) = "union may not have static data members";
static char text_static_members_not_allowed_for_l[44] CCM1Q_DATA_AT(004ae0a0) = "static members not allowed for local class";
static char text_field_width_must_be_integral_con[40] CCM1Q_DATA_AT(004ae0cc) = "field width must be integral constant";
static char text_field_width_must_be_positive[32] CCM1Q_DATA_AT(004ae0f4) = "field width must be positive";
static char text_invalid_empty_s[20] CCM1Q_DATA_AT(004ae114) = "invalid empty %s";
static char text_data_union_004ae128[8] CCM1Q_DATA_AT(004ae128) = "union";
static char text_class_struct_004ae130[16] CCM1Q_DATA_AT(004ae130) = "class/struct";
static char text_data_struct_004ae140[8] CCM1Q_DATA_AT(004ae140) = "struct";
static char text_missing_colon_after_access_spec[32] CCM1Q_DATA_AT(004ae148) = "missing colon after access spec";
static int32_t subexpression_low_cost CCM1Q_DATA_AT(004ae168) = 2;
static int32_t subexpression_high_cost CCM1Q_DATA_AT(004ae16c) = 1;
static int32_t subexpression_cost_threshold CCM1Q_DATA_AT(004ae170) = 5;
static char text_scan_exp[12] CCM1Q_DATA_AT(004ae174) = "scan_exp";
static char text_add_orefs[12] CCM1Q_DATA_AT(004ae180) = "add_orefs";
static char text_replacing_common_subexpression[36] CCM1Q_DATA_AT(004ae18c) = "replacing common subexpression\n";
static char text_data_0x_l_x_0x_l_x[20] CCM1Q_DATA_AT(004ae1b0) = "\t; 0x%lX <==> 0x%lX";
static char text_s_s_s_004ae1c4[12] CCM1Q_DATA_AT(004ae1c4) = "\t%s\t_%s-_%s";
static char string_004ae1d0[4] CCM1Q_DATA_AT(004ae1d0) = "\n";
static char text_s_s_s_s_004ae1d4[20] CCM1Q_DATA_AT(004ae1d4) = "\t%s\t_%s-_%s%s\n";

/* Strategies in the order used to score and emit a switch statement. */
static SdsSwitchStrategy switch_strategies[5] CCM1Q_DATA_AT(004ae1e8) = {
    { .name = ref_text_linearu_004ae324,
      .cost = { .linearu = callback_jump_table_cost_0047afb0_cost_linearu },
      .emit = { .linearu = callback_switch_linear_0047b01b_emit_linearu },
      .flags = SWITCH_SUPPORTS_FREQUENCY_ORDER },
    { .name = ref_text_direct_004ae32c,
      .cost = { .direct = callback_range_table_cost_00477d50_cost_direct },
      .emit = { .direct = callback_switch_direct_00477e54_emit_direct },
      .flags = SWITCH_SUPPORTS_FREQUENCY_ORDER | SWITCH_DISABLED_BY_OPT_39 },
    { .name = ref_text_linears_004ae334,
      .cost = { .linears = callback_run_table_cost_00479800_cost_linears },
      .emit = { .with_result = callback_switch_linears_00479adb_emit_with_result },
      .flags = 0 },
    { .name = ref_text_binary_004ae33c,
      .cost = { .binary = callback_packed_table_cost_00476c20_cost_binary },
      .emit = { .with_result = callback_switch_binary_00476dd8_emit_with_result },
      .flags = 0 },
    { .name = ref_text_sdirect_004ae344,
      .cost = { .search_direct = callback_offset_table_cost_00478e60_cost_search_direct },
      .emit = { .search_direct = callback_switch_sdirect_00479009_emit_search_direct },
      .flags = SWITCH_DISABLED_BY_OPT_39 },
};
static char text_data_default_004ae2d8[16] CCM1Q_DATA_AT(004ae2d8) = "\t; default";
static char text_case_lu_0x_l_x[24] CCM1Q_DATA_AT(004ae2e8) = "\t; case %lu(0x%lX)";
static char text_cases_lu_0x_l_x_to_lu_0x_l_x[36] CCM1Q_DATA_AT(004ae300) = "\t; cases %lu(0x%lX) to %lu(0x%lX)";
static char text_linearu[8] CCM1Q_DATA_AT(004ae324) = "linearu";
static char text_direct[8] CCM1Q_DATA_AT(004ae32c) = "direct";
static char text_linears[8] CCM1Q_DATA_AT(004ae334) = "linears";
static char text_binary[8] CCM1Q_DATA_AT(004ae33c) = "binary";
static char text_sdirect[8] CCM1Q_DATA_AT(004ae344) = "sdirect";
static char str_all_scope[4] CCM1Q_DATA_AT(004ae34c) = "all";
static char str_next_scope[8] CCM1Q_DATA_AT(004ae350) = "next";
static char str_freq_setting[8] CCM1Q_DATA_AT(004ae358) = "freq";
static char text_nofreq[8] CCM1Q_DATA_AT(004ae360) = "nofreq";
static char text_force[8] CCM1Q_DATA_AT(004ae368) = "force_";
static char text_s_score_u_space_u_time_u_x[56] CCM1Q_DATA_AT(004ae370) = ";%s: score %u space %u time %u xarg[0] %u, xarg[1] %u\n";
static char text_smallest_s_best_s[28] CCM1Q_DATA_AT(004ae3a8) = ";smallest: %s\n;best: %s\n";
static char text_s_9[8] CCM1Q_DATA_AT(004ae3c4) = ";%s!";
static char text_forced_to_s[20] CCM1Q_DATA_AT(004ae3cc) = "; forced to %s!!";
static char text_cannot_force_switch_to_s[28] CCM1Q_DATA_AT(004ae3e0) = "cannot force switch to '%s'";
static char text_forced_back_to_s[24] CCM1Q_DATA_AT(004ae3fc) = "; forced back to %s!!!";
static char string_004ae414[4] CCM1Q_DATA_AT(004ae414) = "\n";
static char byte_table_004ae418 CCM1Q_DATA_AT(004ae418) = 0x30;
static char a12345678_5[11] CCM1Q_DATA_AT(004ae419) = "12345678";
static char byte_table_004ae424 CCM1Q_DATA_AT(004ae424) = 0x30;
static char a12345678_6[11] CCM1Q_DATA_AT(004ae425) = "12345678";
static char text_gen_tabentry[16] CCM1Q_DATA_AT(004ae430) = "gen_tabentry";
static char text_s_s_s_004ae440[12] CCM1Q_DATA_AT(004ae440) = "\t%s\t_%s-_%s";
static char tabentry_line_end[4] CCM1Q_DATA_AT(004ae44c) = "\n";
static char text_s_0x_l_x[12] CCM1Q_DATA_AT(004ae450) = "\t%s\t0x%lX";
static char value_entry_line_end[4] CCM1Q_DATA_AT(004ae45c) = "\n";
static char cases_comment_indent[4] CCM1Q_DATA_AT(004ae460) = "\t\t";
static char cases_comment_end[4] CCM1Q_DATA_AT(004ae464) = "\n";
static char case_comment_indent[4] CCM1Q_DATA_AT(004ae468) = "\t\t";
static char case_comment_end[4] CCM1Q_DATA_AT(004ae46c) = "\n";
static char text_chmake[8] CCM1Q_DATA_AT(004ae470) = "chmake";
static char text_blocks_nested_too_deep[24] CCM1Q_DATA_AT(004ae478) = "blocks nested too deep";
static char text_get_local_data[16] CCM1Q_DATA_AT(004ae490) = "get_local_data";
static char text_tosssym_no_barg2[20] CCM1Q_DATA_AT(004ae4a0) = "tosssym - no barg2";
static uint8_t byte_table_004ae4b4 CCM1Q_DATA_AT(004ae4b4) = 0x18;
static uint8_t record_bytes_004ae4b5[35] CCM1Q_DATA_AT(004ae4b5) = {
    0x27, 0x25, 0x73, 0x27, 0x20, 0x75, 0x6e, 0x6b, 0x6e, 0x6f, 0x77, 0x6e,
    0x20, 0x74, 0x6f, 0x74, 0x61, 0x6c, 0x20, 0x61, 0x72, 0x67, 0x75, 0x6d,
    0x65, 0x6e, 0x74, 0x20, 0x73, 0x69, 0x7a, 0x65, 0x00, 0x00, 0x00,
};
static char text_fref[8] CCM1Q_DATA_AT(004ae4d8) = "\t.FREF\t";
static char text_s_10[8] CCM1Q_DATA_AT(004ae4e0) = ",%s\n";
static char text_tosssym_no_barg[20] CCM1Q_DATA_AT(004ae4e8) = "tosssym - no barg";
static char text_tosssym_bad_barg[20] CCM1Q_DATA_AT(004ae4fc) = "tosssym - bad barg";
static char text_tosssym[8] CCM1Q_DATA_AT(004ae510) = "tosssym";
static char type_record_directive[8] CCM1Q_DATA_AT(004ae518) = "\t.T\t";
static char global_record_directive[8] CCM1Q_DATA_AT(004ae520) = "\t.G\t";
static char symbol_record_directive[8] CCM1Q_DATA_AT(004ae528) = "\t.S\t";
static char plus_one_text[4] CCM1Q_DATA_AT(004ae530) = "+1";
static char text_toobj_no_barg[16] CCM1Q_DATA_AT(004ae534) = "toobj - no barg";
static char text_argument_types_too_long_for_func[44] CCM1Q_DATA_AT(004ae544) = "argument types too long for function '%s()'";
static char text_linker_may_not_correctly_resolve[56] CCM1Q_DATA_AT(004ae570) = "linker may not correctly resolve '%s()' if overloaded";
static char text_toobj_memptr[16] CCM1Q_DATA_AT(004ae5a8) = "toobj - memptr";
static char text_could_not_encode_class_name_s[44] CCM1Q_DATA_AT(004ae5b8) = "could not encode class name '%s' for '%s'";
static char text_could_not_encode_member_pointer_f[44] CCM1Q_DATA_AT(004ae5e4) = "could not encode member pointer for '%s'";
static char text_could_not_encode_class_name_s_004ae610[44] CCM1Q_DATA_AT(004ae610) = "could not encode class name '%s' for '%s'";
static char text_toobj_no_opts[16] CCM1Q_DATA_AT(004ae63c) = "toobj - no opts";
static char text_d_28[8] CCM1Q_DATA_AT(004ae64c) = "%d<<28";
static char record_comma_text[4] CCM1Q_DATA_AT(004ae654) = ",";
static char text_stdin[8] CCM1Q_DATA_AT(004ae658) = "stdin";
static char quote_newline_text[4] CCM1Q_DATA_AT(004ae660) = "\"\n";
static char text_main_4[8] CCM1Q_DATA_AT(004ae664) = "main";
static char text_operator_004ae66c[12] CCM1Q_DATA_AT(004ae66c) = "operator";
static char text_opt_tail_finding_matches[28] CCM1Q_DATA_AT(004ae678) = "opt_tail: finding matches: ";
static char string_004ae694[4] CCM1Q_DATA_AT(004ae694) = "\n";
static char text_opt_tail_pre_merging[24] CCM1Q_DATA_AT(004ae698) = "opt_tail: pre-merging\n";
static char text_opt_tail_new_branch_point_ld[36] CCM1Q_DATA_AT(004ae6b0) = "opt_tail: new branch point(%ld): ";
static char text_storage_004ae6d4[8] CCM1Q_DATA_AT(004ae6d4) = " --> ";
static char string_004ae6dc[4] CCM1Q_DATA_AT(004ae6dc) = ", ";
static char string_004ae6e0[4] CCM1Q_DATA_AT(004ae6e0) = "\n";
static char text_opt_tail_using_new_branch_point[40] CCM1Q_DATA_AT(004ae6e4) = "opt_tail: using new branch point(%ld): ";
static char string_004ae70c[4] CCM1Q_DATA_AT(004ae70c) = ", ";
static char text_storage_004ae710[8] CCM1Q_DATA_AT(004ae710) = " --> ";
static char string_004ae718[4] CCM1Q_DATA_AT(004ae718) = "\n";
static char text_opt_tail_post_merging_changes[40] CCM1Q_DATA_AT(004ae71c) = "opt_tail: post-merging, changes = %d\n";
static char text_find_extent_bn1_exit[24] CCM1Q_DATA_AT(004ae744) = "find_extent - bn1_exit";
static char text_find_extent_bn2_exit[24] CCM1Q_DATA_AT(004ae75c) = "find_extent - bn2_exit";
static char text_an_exp_unknown_action[24] CCM1Q_DATA_AT(004ae774) = "an_exp - unknown action";
static char text_an_merge_unknown_action[28] CCM1Q_DATA_AT(004ae78c) = "an_merge - unknown action";
static const void * assembler_options_text CCM1Q_DATA_AT(004ae7a8) = ref_data_004ae830_004ae830;
static const void * align_directive_text CCM1Q_DATA_AT(004ae7ac) = ref_a_align_0_004ae834;
static const void * ds_b_directive CCM1Q_DATA_AT(004ae7b0) = ref_a_ds_004ae83c;
static const void * dc_b_directive CCM1Q_DATA_AT(004ae7b4) = ref_a_db_004ae844;
static const void * dc_w_directive CCM1Q_DATA_AT(004ae7b8) = ref_a_dw_004ae84c;
static const void * dc_l_directive CCM1Q_DATA_AT(004ae7bc) = ref_a_dl_004ae854;
static const void * export_directive CCM1Q_DATA_AT(004ae7c0) = ref_a_export_004ae85c;
static const void * option_directive CCM1Q_DATA_AT(004ae7c4) = ref_a_option_0_004ae868;
static const void * region_directive CCM1Q_DATA_AT(004ae7c8) = ref_a_region_004ae874;
static const void * trailer_line_text CCM1Q_DATA_AT(004ae7cc) = ref_a_nop_004ae880;
static uint32_t default_trailer_lines CCM1Q_DATA_AT(004ae7d0) = 3;
static uint8_t alignment_004ae7d4[4] CCM1Q_DATA_AT(004ae7d4) = {0};
static const void * a6_offset_forms CCM1Q_DATA_AT(004ae7d8) = ref_data_004ae888_004ae888;
static const void * a6_offset_form_1 CCM1Q_DATA_AT(004ae7dc) = ref_data_004ae88c_004ae88c;
static const void * a6_offset_form_2 CCM1Q_DATA_AT(004ae7e0) = ref_data_004ae890_004ae890;
static const void * a6_offset_form_3 CCM1Q_DATA_AT(004ae7e4) = ref_data_004ae894_004ae894;
static const void * a6_offset_form_4 CCM1Q_DATA_AT(004ae7e8) = ref_data_004ae898_004ae898;
static uint32_t a6_offset_form_5 CCM1Q_DATA_AT(004ae7ec) = 0;
static uint32_t a6_offset_form_6 CCM1Q_DATA_AT(004ae7f0) = 0;
static uint32_t a6_offset_form_7 CCM1Q_DATA_AT(004ae7f4) = 0;
static const void * a7_offset_forms CCM1Q_DATA_AT(004ae7f8) = ref_data_004ae89c_004ae89c;
static const void * a7_offset_form_1 CCM1Q_DATA_AT(004ae7fc) = ref_data_004ae8a0_004ae8a0;
static const void * a7_offset_form_2 CCM1Q_DATA_AT(004ae800) = ref_data_004ae8a4_004ae8a4;
static const void * a7_offset_form_3 CCM1Q_DATA_AT(004ae804) = ref_data_004ae8a8_004ae8a8;
static const void * a7_offset_form_4 CCM1Q_DATA_AT(004ae808) = ref_data_004ae8ac_004ae8ac;
static uint32_t a7_offset_form_5 CCM1Q_DATA_AT(004ae80c) = 0;
static uint32_t a7_offset_form_6 CCM1Q_DATA_AT(004ae810) = 0;
static uint32_t a7_offset_form_7 CCM1Q_DATA_AT(004ae814) = 0;
static uint32_t default_alignment_floor CCM1Q_DATA_AT(004ae818) = 1;
static uint8_t literal_fold_mode CCM1Q_DATA_AT(004ae81c) = 0;
static uint8_t alignment_004ae81d[3] CCM1Q_DATA_AT(004ae81d) = {0};
static uint32_t add_constant_first_threshold CCM1Q_DATA_AT(004ae820) = 1;
static uint8_t narrow_8_allowed CCM1Q_DATA_AT(004ae824) = 1;
static uint8_t alignment_004ae825[3] CCM1Q_DATA_AT(004ae825) = {0};
static uint8_t byte_table_004ae828 CCM1Q_DATA_AT(004ae828) = 1;
static uint8_t alignment_004ae829[3] CCM1Q_DATA_AT(004ae829) = {0};
static uint8_t keep_single_bit_constant_second CCM1Q_DATA_AT(004ae82c) = 1;
static uint8_t alignment_004ae82d[3] CCM1Q_DATA_AT(004ae82d) = {0};
static uint8_t storage_004ae830[4] CCM1Q_DATA_AT(004ae830) = {0};
static char text_align_004ae834[8] CCM1Q_DATA_AT(004ae834) = "\tALIGN\t";
static char text_ds[8] CCM1Q_DATA_AT(004ae83c) = "\tDS\t";
static char text_db[8] CCM1Q_DATA_AT(004ae844) = "\tDB\t";
static char text_dw[8] CCM1Q_DATA_AT(004ae84c) = "\tDW\t";
static char text_dl[8] CCM1Q_DATA_AT(004ae854) = "\tDL\t";
static char text_export[12] CCM1Q_DATA_AT(004ae85c) = "\tEXPORT\t";
static char text_option_004ae868[12] CCM1Q_DATA_AT(004ae868) = "\tOPTION\t";
static char text_region_004ae874[12] CCM1Q_DATA_AT(004ae874) = "\tREGION\t";
static char text_nop[8] CCM1Q_DATA_AT(004ae880) = "\tNOP";
static uint8_t storage_004ae888[16] CCM1Q_DATA_AT(004ae888) = {0};
static char string_004ae898[4] CCM1Q_DATA_AT(004ae898) = " ";
static uint8_t storage_004ae89c[16] CCM1Q_DATA_AT(004ae89c) = {0};
static char string_004ae8ac[4] CCM1Q_DATA_AT(004ae8ac) = " ";
static char text_static_function_s_not_defined[36] CCM1Q_DATA_AT(004ae8b0) = "static function '%s' not defined";
static char text_init_004ae8d4[8] CCM1Q_DATA_AT(004ae8d4) = ":init";
static char str_module_initializer_prefix[4] CCM1Q_DATA_AT(004ae8dc) = "_";
static char text_exit[8] CCM1Q_DATA_AT(004ae8e0) = ":exit";
static char str_module_destructor_prefix[4] CCM1Q_DATA_AT(004ae8e8) = "_";
static uint32_t cxx_virtual_cast_thunk_name_table CCM1Q_DATA_AT(004ae8ec) = 0;
static const void * link_addresses_004ae8f0[4] CCM1Q_DATA_AT(004ae8f0) = {
    ref_a_ctor_0_004ae900, ref_a_dtor_0_004ae908, ref_a_copy_004ae910,
    ref_a_asgn_004ae918,
};
static char text_ctor_004ae900[8] CCM1Q_DATA_AT(004ae900) = ":ctor";
static char text_dtor_004ae908[8] CCM1Q_DATA_AT(004ae908) = ":dtor";
static char text_copy[8] CCM1Q_DATA_AT(004ae910) = ":copy";
static char text_asgn[8] CCM1Q_DATA_AT(004ae918) = ":asgn";
static char text_mkvcthk[8] CCM1Q_DATA_AT(004ae920) = "mkvcthk";
static char text_mkvcthk_004ae928[8] CCM1Q_DATA_AT(004ae928) = "mkvcthk";
static char text_vfcall_004ae930[8] CCM1Q_DATA_AT(004ae930) = ":vfcall";
static char virtual_call_class_separator[4] CCM1Q_DATA_AT(004ae938) = ":";
static char virtual_call_method_separator[4] CCM1Q_DATA_AT(004ae93c) = "::";
static char text_dovcthk[8] CCM1Q_DATA_AT(004ae940) = "dovcthk";
static char str_thunk_this_parameter[8] CCM1Q_DATA_AT(004ae948) = "this";
static char str_thunk_that_parameter[8] CCM1Q_DATA_AT(004ae950) = "that";
static uint8_t cxx_deferred_definition_message CCM1Q_DATA_AT(004ae958) = 0x1c;
static uint8_t record_bytes_004ae959[47] CCM1Q_DATA_AT(004ae959) = {
    0x66, 0x75, 0x6e, 0x63, 0x74, 0x69, 0x6f, 0x6e, 0x20, 0x27, 0x25, 0x73,
    0x27, 0x20, 0x63, 0x6f, 0x75, 0x6c, 0x64, 0x20, 0x6e, 0x6f, 0x74, 0x20,
    0x62, 0x65, 0x20, 0x67, 0x65, 0x6e, 0x65, 0x72, 0x61, 0x74, 0x65, 0x64,
    0x20, 0x69, 0x6e, 0x2d, 0x6c, 0x69, 0x6e, 0x65, 0x00, 0x00, 0x00,
};
static char cxx_deferred_destructor_name[4] CCM1Q_DATA_AT(004ae988) = "~";
static char text_vfcall_004ae98c[8] CCM1Q_DATA_AT(004ae98c) = "_vfcall";
static char str_virtual_call_helper_parameter[4] CCM1Q_DATA_AT(004ae994) = {0};
static char text_dovfthk[8] CCM1Q_DATA_AT(004ae998) = "dovfthk";
static char text_this_adj[12] CCM1Q_DATA_AT(004ae9a0) = "_this_adj";
static char str_adjustment_helper_first_parameter[4] CCM1Q_DATA_AT(004ae9ac) = {0};
static char str_adjustment_helper_second_parameter[8] CCM1Q_DATA_AT(004ae9b0) = {0};
static char text_sclneg_bl[18] CCM1Q_DATA_AT(004ae9b8) = "\tS$c\t$l\n\tNEG.B\t$l";
static uint8_t storage_004ae9ca[6] CCM1Q_DATA_AT(004ae9ca) = {0};
static char text_sclneg_blext_wl[28] CCM1Q_DATA_AT(004ae9d0) = "\tS$c\t$l\n\tNEG.B\t$l\n\tEXT.W\t$l";
static uint8_t storage_004ae9ec[4] CCM1Q_DATA_AT(004ae9ec) = {0};
static char text_sclneg_blext_wle[38] CCM1Q_DATA_AT(004ae9f0) = "\tS$c\t$l\n\tNEG.B\t$l\n\tEXT.W\t$l\n\tEXT.L\t$l";
static uint8_t storage_004aea16[2] CCM1Q_DATA_AT(004aea16) = {0};
static char text_sclneg_blextb_ll[29] CCM1Q_DATA_AT(004aea18) = "\tS$c\t$l\n\tNEG.B\t$l\n\tEXTB.L\t$l";
static uint8_t storage_004aea35[3] CCM1Q_DATA_AT(004aea35) = {0};
static char text_fs_clneg_bl[19] CCM1Q_DATA_AT(004aea38) = "\tFS$c\t$l\n\tNEG.B\t$l";
static uint8_t storage_004aea4b[5] CCM1Q_DATA_AT(004aea4b) = {0};
static char text_fs_clneg_blext_wl[29] CCM1Q_DATA_AT(004aea50) = "\tFS$c\t$l\n\tNEG.B\t$l\n\tEXT.W\t$l";
static uint8_t storage_004aea6d[3] CCM1Q_DATA_AT(004aea6d) = {0};
static char text_fs_clneg_blext_wl_0[39] CCM1Q_DATA_AT(004aea70) = "\tFS$c\t$l\n\tNEG.B\t$l\n\tEXT.W\t$l\n\tEXT.L\t$l";
static uint8_t storage_004aea97[1] CCM1Q_DATA_AT(004aea97) = {0};
static char text_fs_clneg_blextb_l[30] CCM1Q_DATA_AT(004aea98) = "\tFS$c\t$l\n\tNEG.B\t$l\n\tEXTB.L\t$l";
static uint8_t storage_004aeab6[2] CCM1Q_DATA_AT(004aeab6) = {0};
static char text_fb_cgmoveq_l0_lbr[52] CCM1Q_DATA_AT(004aeab8) = "\tFB$c\t$g\n\tMOVEQ.L\t#0,$l\n\tBRA\t$G\n$g\tMOVEQ.L\t#1,$l\n$G";
static uint8_t storage_004aeaec[4] CCM1Q_DATA_AT(004aeaec) = {0};
static char text_tst_b_l[10] CCM1Q_DATA_AT(004aeaf0) = "\tTST.B\t$l";
static uint8_t storage_004aeafa[6] CCM1Q_DATA_AT(004aeafa) = {0};
static char text_tst_w_l[10] CCM1Q_DATA_AT(004aeb00) = "\tTST.W\t$l";
static uint8_t storage_004aeb0a[6] CCM1Q_DATA_AT(004aeb0a) = {0};
static char text_tst_l_l[10] CCM1Q_DATA_AT(004aeb10) = "\tTST.L\t$l";
static uint8_t storage_004aeb1a[6] CCM1Q_DATA_AT(004aeb1a) = {0};
static char text_move_wl1[14] CCM1Q_DATA_AT(004aeb20) = "\tMOVE.W\t$l,$1";
static uint8_t storage_004aeb2e[2] CCM1Q_DATA_AT(004aeb2e) = {0};
static char text_move_ll1[14] CCM1Q_DATA_AT(004aeb30) = "\tMOVE.L\t$l,$1";
static uint8_t storage_004aeb3e[2] CCM1Q_DATA_AT(004aeb3e) = {0};
static char text_xntsts_yj1_tst_bd[27] CCM1Q_DATA_AT(004aeb40) = "\t$x$N__tsts$y$J1\n\tTST.B\tD0";
static uint8_t storage_004aeb5b[5] CCM1Q_DATA_AT(004aeb5b) = {0};
static char text_xntstd_yj1_tst_bd[27] CCM1Q_DATA_AT(004aeb60) = "\t$x$N__tstd$y$J1\n\tTST.B\tD0";
static uint8_t storage_004aeb7b[5] CCM1Q_DATA_AT(004aeb7b) = {0};
static char text_bftst_lol[19] CCM1Q_DATA_AT(004aeb80) = "\tBFTST\t$l$($O:$L$)";
static uint8_t storage_004aeb93[5] CCM1Q_DATA_AT(004aeb93) = {0};
static char text_ftst_x_l[11] CCM1Q_DATA_AT(004aeb98) = "\tFTST.X\t$l";
static uint8_t storage_004aeba3[5] CCM1Q_DATA_AT(004aeba3) = {0};
static char text_ftst_s_l[11] CCM1Q_DATA_AT(004aeba8) = "\tFTST.S\t$l";
static uint8_t storage_004aebb3[5] CCM1Q_DATA_AT(004aebb3) = {0};
static char text_ftst_d_l[11] CCM1Q_DATA_AT(004aebb8) = "\tFTST.D\t$l";
static uint8_t storage_004aebc3[5] CCM1Q_DATA_AT(004aebc3) = {0};
static char text_btst_r_l[13] CCM1Q_DATA_AT(004aebc8) = "\tBTST\t#$r,$l";
static uint8_t storage_004aebd5[3] CCM1Q_DATA_AT(004aebd5) = {0};
static char text_btst_r_8_l[15] CCM1Q_DATA_AT(004aebd8) = "\tBTST\t#$r-8,$l";
static uint8_t storage_004aebe7[1] CCM1Q_DATA_AT(004aebe7) = {0};
static char text_btst_r_l_x1[16] CCM1Q_DATA_AT(004aebe8) = "\tBTST\t#$r,$l:x1";
static char text_btst_r_0x18_l[18] CCM1Q_DATA_AT(004aebf8) = "\tBTST\t#$r-0x18,$l";
static uint8_t storage_004aec0a[6] CCM1Q_DATA_AT(004aec0a) = {0};
static char text_btst_r_0x10_l_x1[21] CCM1Q_DATA_AT(004aec10) = "\tBTST\t#$r-0x10,$l:x1";
static uint8_t storage_004aec25[3] CCM1Q_DATA_AT(004aec25) = {0};
static char text_btst_r_8_l_x2[18] CCM1Q_DATA_AT(004aec28) = "\tBTST\t#$r-8,$l:x2";
static uint8_t storage_004aec3a[6] CCM1Q_DATA_AT(004aec3a) = {0};
static char text_btst_r_l_x3[16] CCM1Q_DATA_AT(004aec40) = "\tBTST\t#$r,$l:x3";
static char text_btst_l_r[13] CCM1Q_DATA_AT(004aec50) = "\tBTST\t#$l,$r";
static uint8_t storage_004aec5d[3] CCM1Q_DATA_AT(004aec5d) = {0};
static char text_btst_l_8_r[15] CCM1Q_DATA_AT(004aec60) = "\tBTST\t#$l-8,$r";
static uint8_t storage_004aec6f[1] CCM1Q_DATA_AT(004aec6f) = {0};
static char text_btst_l_r_x1[16] CCM1Q_DATA_AT(004aec70) = "\tBTST\t#$l,$r:x1";
static char text_btst_l_0x18_r[18] CCM1Q_DATA_AT(004aec80) = "\tBTST\t#$l-0x18,$r";
static uint8_t storage_004aec92[6] CCM1Q_DATA_AT(004aec92) = {0};
static char text_btst_l_0x10_r_x1[21] CCM1Q_DATA_AT(004aec98) = "\tBTST\t#$l-0x10,$r:x1";
static uint8_t storage_004aecad[3] CCM1Q_DATA_AT(004aecad) = {0};
static char text_btst_l_8_r_x2[18] CCM1Q_DATA_AT(004aecb0) = "\tBTST\t#$l-8,$r:x2";
static uint8_t storage_004aecc2[6] CCM1Q_DATA_AT(004aecc2) = {0};
static char text_btst_l_r_x3[16] CCM1Q_DATA_AT(004aecc8) = "\tBTST\t#$l,$r:x3";
static char text_subq_b_r_l[16] CCM1Q_DATA_AT(004aecd8) = "\tSUBQ.B\t#-$r,$l";
static char text_addq_b_r_l[15] CCM1Q_DATA_AT(004aece8) = "\tADDQ.B\t#$r,$l";
static uint8_t storage_004aecf7[1] CCM1Q_DATA_AT(004aecf7) = {0};
static char text_add_b_r_l[13] CCM1Q_DATA_AT(004aecf8) = "\tADD.B\t$r,$l";
static uint8_t storage_004aed05[3] CCM1Q_DATA_AT(004aed05) = {0};
static char text_subq_w_r_l[16] CCM1Q_DATA_AT(004aed08) = "\tSUBQ.W\t#-$r,$l";
static char text_add_w_r_l[13] CCM1Q_DATA_AT(004aed18) = "\tADD.W\t$r,$l";
static uint8_t storage_004aed25[3] CCM1Q_DATA_AT(004aed25) = {0};
static char text_addq_w_r_l[15] CCM1Q_DATA_AT(004aed28) = "\tADDQ.W\t#$r,$l";
static uint8_t storage_004aed37[1] CCM1Q_DATA_AT(004aed37) = {0};
static char text_lea_r_l_l[15] CCM1Q_DATA_AT(004aed38) = "\tLEA\t$r($l),$l";
static uint8_t storage_004aed47[1] CCM1Q_DATA_AT(004aed47) = {0};
static char text_subq_l_r_l[16] CCM1Q_DATA_AT(004aed48) = "\tSUBQ.L\t#-$r,$l";
static char text_add_l_r_l[13] CCM1Q_DATA_AT(004aed58) = "\tADD.L\t$r,$l";
static uint8_t storage_004aed65[3] CCM1Q_DATA_AT(004aed65) = {0};
static char text_addq_l_r_l[15] CCM1Q_DATA_AT(004aed68) = "\tADDQ.L\t#$r,$l";
static uint8_t storage_004aed77[1] CCM1Q_DATA_AT(004aed77) = {0};
static char text_i_moveq_l_r_1_z_add_l_1_l[33] CCM1Q_DATA_AT(004aed78) = "$I\tMOVEQ.L\t#$r,$1\n$Z\tADD.L\t$1,$l";
static uint8_t storage_004aed99[7] CCM1Q_DATA_AT(004aed99) = {0};
static char text_x_n_addes_y_j2[18] CCM1Q_DATA_AT(004aeda0) = "\t$x$N__addes$y$J2";
static uint8_t storage_004aedb2[6] CCM1Q_DATA_AT(004aedb2) = {0};
static char text_x_n_added_y_j2[18] CCM1Q_DATA_AT(004aedb8) = "\t$x$N__added$y$J2";
static uint8_t storage_004aedca[6] CCM1Q_DATA_AT(004aedca) = {0};
static char text_fadd_x_r_l[14] CCM1Q_DATA_AT(004aedd0) = "\tFADD.X\t$r,$l";
static uint8_t storage_004aedde[2] CCM1Q_DATA_AT(004aedde) = {0};
static char text_fadd_s_r_l[15] CCM1Q_DATA_AT(004aede0) = "\tFADD.S\t#$r,$l";
static uint8_t storage_004aedef[1] CCM1Q_DATA_AT(004aedef) = {0};
static char text_fadd_s_r_l_004aedf0[14] CCM1Q_DATA_AT(004aedf0) = "\tFADD.S\t$r,$l";
static uint8_t storage_004aedfe[2] CCM1Q_DATA_AT(004aedfe) = {0};
static char text_fadd_d_r_l[14] CCM1Q_DATA_AT(004aee00) = "\tFADD.D\t$r,$l";
static uint8_t storage_004aee0e[2] CCM1Q_DATA_AT(004aee0e) = {0};
static char text_addq_b_r_l_004aee10[16] CCM1Q_DATA_AT(004aee10) = "\tADDQ.B\t#-$r,$l";
static char text_subq_b_r_l_004aee20[15] CCM1Q_DATA_AT(004aee20) = "\tSUBQ.B\t#$r,$l";
static uint8_t storage_004aee2f[1] CCM1Q_DATA_AT(004aee2f) = {0};
static char text_sub_b_r_l[13] CCM1Q_DATA_AT(004aee30) = "\tSUB.B\t$r,$l";
static uint8_t storage_004aee3d[3] CCM1Q_DATA_AT(004aee3d) = {0};
static char text_addq_w_r_l_004aee40[16] CCM1Q_DATA_AT(004aee40) = "\tADDQ.W\t#-$r,$l";
static char text_sub_w_r_l[13] CCM1Q_DATA_AT(004aee50) = "\tSUB.W\t$r,$l";
static uint8_t storage_004aee5d[3] CCM1Q_DATA_AT(004aee5d) = {0};
static char text_subq_w_r_l_004aee60[15] CCM1Q_DATA_AT(004aee60) = "\tSUBQ.W\t#$r,$l";
static uint8_t storage_004aee6f[1] CCM1Q_DATA_AT(004aee6f) = {0};
static char text_sub_w_r_l_004aee70[14] CCM1Q_DATA_AT(004aee70) = "\tSUB.W\t#$r,$l";
static uint8_t storage_004aee7e[2] CCM1Q_DATA_AT(004aee7e) = {0};
static char text_addq_l_r_l_004aee80[16] CCM1Q_DATA_AT(004aee80) = "\tADDQ.L\t#-$r,$l";
static char text_sub_l_r_l[13] CCM1Q_DATA_AT(004aee90) = "\tSUB.L\t$r,$l";
static uint8_t storage_004aee9d[3] CCM1Q_DATA_AT(004aee9d) = {0};
static char text_subq_l_r_l_004aeea0[15] CCM1Q_DATA_AT(004aeea0) = "\tSUBQ.L\t#$r,$l";
static uint8_t storage_004aeeaf[1] CCM1Q_DATA_AT(004aeeaf) = {0};
static char text_i_moveq_l_r_1_z_sub_l_1_l[33] CCM1Q_DATA_AT(004aeeb0) = "$I\tMOVEQ.L\t#$r,$1\n$Z\tSUB.L\t$1,$l";
static uint8_t storage_004aeed1[7] CCM1Q_DATA_AT(004aeed1) = {0};
static char text_x_n_subes_y_j2[18] CCM1Q_DATA_AT(004aeed8) = "\t$x$N__subes$y$J2";
static uint8_t storage_004aeeea[6] CCM1Q_DATA_AT(004aeeea) = {0};
static char text_x_n_subed_y_j2[18] CCM1Q_DATA_AT(004aeef0) = "\t$x$N__subed$y$J2";
static uint8_t storage_004aef02[6] CCM1Q_DATA_AT(004aef02) = {0};
static char text_fsub_x_r_l[14] CCM1Q_DATA_AT(004aef08) = "\tFSUB.X\t$r,$l";
static uint8_t storage_004aef16[2] CCM1Q_DATA_AT(004aef16) = {0};
static char text_fsub_s_r_l[15] CCM1Q_DATA_AT(004aef18) = "\tFSUB.S\t#$r,$l";
static uint8_t storage_004aef27[1] CCM1Q_DATA_AT(004aef27) = {0};
static char text_fsub_s_r_l_004aef28[14] CCM1Q_DATA_AT(004aef28) = "\tFSUB.S\t$r,$l";
static uint8_t storage_004aef36[2] CCM1Q_DATA_AT(004aef36) = {0};
static char text_fsub_d_r_l[14] CCM1Q_DATA_AT(004aef38) = "\tFSUB.D\t$r,$l";
static uint8_t storage_004aef46[2] CCM1Q_DATA_AT(004aef46) = {0};
static char text_cmp_b_r_l[13] CCM1Q_DATA_AT(004aef48) = "\tCMP.B\t$r,$l";
static uint8_t storage_004aef55[3] CCM1Q_DATA_AT(004aef55) = {0};
static char text_cmp_w_r_l[13] CCM1Q_DATA_AT(004aef58) = "\tCMP.W\t$r,$l";
static uint8_t storage_004aef65[3] CCM1Q_DATA_AT(004aef65) = {0};
static char text_cmp_w_r_l_004aef68[14] CCM1Q_DATA_AT(004aef68) = "\tCMP.W\t#$r,$l";
static uint8_t storage_004aef76[2] CCM1Q_DATA_AT(004aef76) = {0};
static char text_cmp_l_r_l[13] CCM1Q_DATA_AT(004aef78) = "\tCMP.L\t$r,$l";
static uint8_t storage_004aef85[3] CCM1Q_DATA_AT(004aef85) = {0};
static char text_i_moveq_l_r_1_z_cmp_l_1_l[33] CCM1Q_DATA_AT(004aef88) = "$I\tMOVEQ.L\t#$r,$1\n$Z\tCMP.L\t$1,$l";
static uint8_t storage_004aefa9[7] CCM1Q_DATA_AT(004aefa9) = {0};
static char text_x_n_cmps_y_j2_tst_w_d0[27] CCM1Q_DATA_AT(004aefb0) = "\t$x$N__cmps$y$J2\n\tTST.W\tD0";
static uint8_t storage_004aefcb[5] CCM1Q_DATA_AT(004aefcb) = {0};
static char text_x_n_cmpd_y_j2_tst_w_d0[27] CCM1Q_DATA_AT(004aefd0) = "\t$x$N__cmpd$y$J2\n\tTST.W\tD0";
static uint8_t storage_004aefeb[5] CCM1Q_DATA_AT(004aefeb) = {0};
static char text_fcmp_x_r_l[14] CCM1Q_DATA_AT(004aeff0) = "\tFCMP.X\t$r,$l";
static uint8_t storage_004aeffe[2] CCM1Q_DATA_AT(004aeffe) = {0};
static char text_fcmp_s_r_l[15] CCM1Q_DATA_AT(004af000) = "\tFCMP.S\t#$r,$l";
static uint8_t storage_004af00f[1] CCM1Q_DATA_AT(004af00f) = {0};
static char text_fcmp_s_r_l_004af010[14] CCM1Q_DATA_AT(004af010) = "\tFCMP.S\t$r,$l";
static uint8_t storage_004af01e[2] CCM1Q_DATA_AT(004af01e) = {0};
static char text_fcmp_d_r_l[14] CCM1Q_DATA_AT(004af020) = "\tFCMP.D\t$r,$l";
static uint8_t storage_004af02e[2] CCM1Q_DATA_AT(004af02e) = {0};
static char text_mulu_w_r_l[14] CCM1Q_DATA_AT(004af030) = "\tMULU.W\t$r,$l";
static uint8_t record_bytes_004af03e[18] CCM1Q_DATA_AT(004af03e) = {
    0x00, 0x00, 0x09, 0x4d, 0x55, 0x4c, 0x53, 0x2e, 0x57, 0x09, 0x24, 0x72,
    0x2c, 0x24, 0x6c, 0x00, 0x00, 0x00,
};
static char text_mulu_l_r_l[14] CCM1Q_DATA_AT(004af050) = "\tMULU.L\t$r,$l";
static uint8_t storage_004af05e[2] CCM1Q_DATA_AT(004af05e) = {0};
static char text_x_lmul_y[12] CCM1Q_DATA_AT(004af060) = "\t$x__lmul$y";
static uint8_t storage_004af06c[4] CCM1Q_DATA_AT(004af06c) = {0};
static char text_exg_d0_d1_x_lmul_y_exg_d0_d1[34] CCM1Q_DATA_AT(004af070) = "\tEXG\tD0,D1\n\t$x__lmul$y\n\tEXG\tD0,D1";
static uint8_t storage_004af092[6] CCM1Q_DATA_AT(004af092) = {0};
static char text_x_n_mules_y_j2[18] CCM1Q_DATA_AT(004af098) = "\t$x$N__mules$y$J2";
static uint8_t storage_004af0aa[6] CCM1Q_DATA_AT(004af0aa) = {0};
static char text_x_n_muled_y_j2[18] CCM1Q_DATA_AT(004af0b0) = "\t$x$N__muled$y$J2";
static uint8_t storage_004af0c2[6] CCM1Q_DATA_AT(004af0c2) = {0};
static char text_fmul_x_r_l[14] CCM1Q_DATA_AT(004af0c8) = "\tFMUL.X\t$r,$l";
static uint8_t storage_004af0d6[2] CCM1Q_DATA_AT(004af0d6) = {0};
static char text_fmul_s_r_l[15] CCM1Q_DATA_AT(004af0d8) = "\tFMUL.S\t#$r,$l";
static uint8_t storage_004af0e7[1] CCM1Q_DATA_AT(004af0e7) = {0};
static char text_fmul_s_r_l_004af0e8[14] CCM1Q_DATA_AT(004af0e8) = "\tFMUL.S\t$r,$l";
static uint8_t storage_004af0f6[2] CCM1Q_DATA_AT(004af0f6) = {0};
static char text_fmul_d_r_l[14] CCM1Q_DATA_AT(004af0f8) = "\tFMUL.D\t$r,$l";
static uint8_t storage_004af106[2] CCM1Q_DATA_AT(004af106) = {0};
static char text_and_l_0xff_l_and_w_0xff_r_di[46] CCM1Q_DATA_AT(004af108) = "\tAND.L\t#0xff,$l\n\tAND.W\t#0xff,$r\n\tDIVU.W\t$r,$l";
static uint8_t storage_004af136[2] CCM1Q_DATA_AT(004af136) = {0};
static char text_and_l_0xffff_l_divu_w_r_l[32] CCM1Q_DATA_AT(004af138) = "\tAND.L\t#0xffff,$l\n\tDIVU.W\t$r,$l";
static char text_x_ldivu_y[13] CCM1Q_DATA_AT(004af158) = "\t$x__ldivu$y";
static uint8_t storage_004af165[3] CCM1Q_DATA_AT(004af165) = {0};
static char text_divu_l_r_l[14] CCM1Q_DATA_AT(004af168) = "\tDIVU.L\t$r,$l";
static uint8_t storage_004af176[2] CCM1Q_DATA_AT(004af176) = {0};
static char text_ext_w_l_ext_l_l_ext_w_r_divs[44] CCM1Q_DATA_AT(004af178) = "\tEXT.W\t$l\n\tEXT.L\t$l\n\tEXT.W\t$r\n\tDIVS.W\t$r,$l";
static uint8_t storage_004af1a4[4] CCM1Q_DATA_AT(004af1a4) = {0};
static char text_extb_l_l_ext_w_r_divs_w_r_l[35] CCM1Q_DATA_AT(004af1a8) = "\tEXTB.L\t$l\n\tEXT.W\t$r\n\tDIVS.W\t$r,$l";
static uint8_t storage_004af1cb[5] CCM1Q_DATA_AT(004af1cb) = {0};
static char text_ext_l_l_divs_w_r_l[24] CCM1Q_DATA_AT(004af1d0) = "\tEXT.L\t$l\n\tDIVS.W\t$r,$l";
static char text_x_ldivs_y[13] CCM1Q_DATA_AT(004af1e8) = "\t$x__ldivs$y";
static uint8_t storage_004af1f5[3] CCM1Q_DATA_AT(004af1f5) = {0};
static char text_divs_l_r_l[14] CCM1Q_DATA_AT(004af1f8) = "\tDIVS.L\t$r,$l";
static uint8_t storage_004af206[2] CCM1Q_DATA_AT(004af206) = {0};
static char text_x_n_dives_y_j2[18] CCM1Q_DATA_AT(004af208) = "\t$x$N__dives$y$J2";
static uint8_t storage_004af21a[6] CCM1Q_DATA_AT(004af21a) = {0};
static char text_x_n_dived_y_j2[18] CCM1Q_DATA_AT(004af220) = "\t$x$N__dived$y$J2";
static uint8_t storage_004af232[6] CCM1Q_DATA_AT(004af232) = {0};
static char text_fdiv_x_r_l[14] CCM1Q_DATA_AT(004af238) = "\tFDIV.X\t$r,$l";
static uint8_t storage_004af246[2] CCM1Q_DATA_AT(004af246) = {0};
static char text_fdiv_s_r_l[15] CCM1Q_DATA_AT(004af248) = "\tFDIV.S\t#$r,$l";
static uint8_t storage_004af257[1] CCM1Q_DATA_AT(004af257) = {0};
static char text_fdiv_s_r_l_004af258[14] CCM1Q_DATA_AT(004af258) = "\tFDIV.S\t$r,$l";
static uint8_t storage_004af266[2] CCM1Q_DATA_AT(004af266) = {0};
static char text_fdiv_d_r_l[14] CCM1Q_DATA_AT(004af268) = "\tFDIV.D\t$r,$l";
static uint8_t storage_004af276[2] CCM1Q_DATA_AT(004af276) = {0};
static char text_and_l_0xff_l_and_w_0xff_r_di_004af278[55] CCM1Q_DATA_AT(004af278) = "\tAND.L\t#0xff,$l\n\tAND.W\t#0xff,$r\n\tDIVU.W\t$r,$l\n\tSWAP\t$l";
static uint8_t storage_004af2af[1] CCM1Q_DATA_AT(004af2af) = {0};
static char text_and_l_0xffff_l_divu_w_r_l_sw[41] CCM1Q_DATA_AT(004af2b0) = "\tAND.L\t#0xffff,$l\n\tDIVU.W\t$r,$l\n\tSWAP\t$l";
static uint8_t storage_004af2d9[7] CCM1Q_DATA_AT(004af2d9) = {0};
static char text_x_lmodu_y[13] CCM1Q_DATA_AT(004af2e0) = "\t$x__lmodu$y";
static uint8_t storage_004af2ed[3] CCM1Q_DATA_AT(004af2ed) = {0};
static char text_divul_l_r_1_l_move_l_1_l[32] CCM1Q_DATA_AT(004af2f0) = "\tDIVUL.L\t$r,$1:$l\n\tMOVE.L\t$1,$l";
static char text_move_l_r_a7_divul_l_a7_r[68] CCM1Q_DATA_AT(004af310) = "\tMOVE.L\t$r,-(A7)\n\tDIVUL.L\t(A7),$r:$l\n\tMOVE.L\t$r,$l\n\tMOVE.L\t(A7)+,$r";
static uint8_t storage_004af354[4] CCM1Q_DATA_AT(004af354) = {0};
static char text_ext_w_l_ext_l_l_ext_w_r_divs_004af358[53] CCM1Q_DATA_AT(004af358) = "\tEXT.W\t$l\n\tEXT.L\t$l\n\tEXT.W\t$r\n\tDIVS.W\t$r,$l\n\tSWAP\t$l";
static uint8_t storage_004af38d[3] CCM1Q_DATA_AT(004af38d) = {0};
static char text_extb_l_l_ext_w_r_divs_w_r_l_s[44] CCM1Q_DATA_AT(004af390) = "\tEXTB.L\t$l\n\tEXT.W\t$r\n\tDIVS.W\t$r,$l\n\tSWAP\t$l";
static uint8_t storage_004af3bc[4] CCM1Q_DATA_AT(004af3bc) = {0};
static char text_ext_l_l_divs_w_r_l_swap_l[33] CCM1Q_DATA_AT(004af3c0) = "\tEXT.L\t$l\n\tDIVS.W\t$r,$l\n\tSWAP\t$l";
static uint8_t storage_004af3e1[7] CCM1Q_DATA_AT(004af3e1) = {0};
static char text_x_lmods_y[13] CCM1Q_DATA_AT(004af3e8) = "\t$x__lmods$y";
static uint8_t storage_004af3f5[3] CCM1Q_DATA_AT(004af3f5) = {0};
static char text_divsl_l_r_1_l_move_l_1_l[32] CCM1Q_DATA_AT(004af3f8) = "\tDIVSL.L\t$r,$1:$l\n\tMOVE.L\t$1,$l";
static char text_move_l_r_a7_divsl_l_a7_r[68] CCM1Q_DATA_AT(004af418) = "\tMOVE.L\t$r,-(A7)\n\tDIVSL.L\t(A7),$r:$l\n\tMOVE.L\t$r,$l\n\tMOVE.L\t(A7)+,$r";
static uint8_t storage_004af45c[4] CCM1Q_DATA_AT(004af45c) = {0};
static char text_lsl_b_r_l[13] CCM1Q_DATA_AT(004af460) = "\tLSL.B\t$r,$l";
static uint8_t storage_004af46d[3] CCM1Q_DATA_AT(004af46d) = {0};
static char text_add_b_l_l[13] CCM1Q_DATA_AT(004af470) = "\tADD.B\t$l,$l";
static uint8_t storage_004af47d[3] CCM1Q_DATA_AT(004af47d) = {0};
static char text_lsl_b_r_l_004af480[14] CCM1Q_DATA_AT(004af480) = "\tLSL.B\t#$r,$l";
static uint8_t storage_004af48e[2] CCM1Q_DATA_AT(004af48e) = {0};
static char text_lsl_w_r_l[13] CCM1Q_DATA_AT(004af490) = "\tLSL.W\t$r,$l";
static uint8_t storage_004af49d[3] CCM1Q_DATA_AT(004af49d) = {0};
static char text_add_w_l_l[13] CCM1Q_DATA_AT(004af4a0) = "\tADD.W\t$l,$l";
static uint8_t storage_004af4ad[3] CCM1Q_DATA_AT(004af4ad) = {0};
static char text_lsl_w_r_l_004af4b0[14] CCM1Q_DATA_AT(004af4b0) = "\tLSL.W\t#$r,$l";
static uint8_t storage_004af4be[2] CCM1Q_DATA_AT(004af4be) = {0};
static char text_lsl_w_l[10] CCM1Q_DATA_AT(004af4c0) = "\tLSL.W\t$l";
static uint8_t storage_004af4ca[6] CCM1Q_DATA_AT(004af4ca) = {0};
static char text_lsl_l_r_l[13] CCM1Q_DATA_AT(004af4d0) = "\tLSL.L\t$r,$l";
static uint8_t storage_004af4dd[3] CCM1Q_DATA_AT(004af4dd) = {0};
static char text_add_l_l_l[13] CCM1Q_DATA_AT(004af4e0) = "\tADD.L\t$l,$l";
static uint8_t storage_004af4ed[3] CCM1Q_DATA_AT(004af4ed) = {0};
static char text_lsl_l_r_l_004af4f0[14] CCM1Q_DATA_AT(004af4f0) = "\tLSL.L\t#$r,$l";
static uint8_t storage_004af4fe[2] CCM1Q_DATA_AT(004af4fe) = {0};
static char text_asr_b_r_l[13] CCM1Q_DATA_AT(004af500) = "\tASR.B\t$r,$l";
static uint8_t storage_004af50d[3] CCM1Q_DATA_AT(004af50d) = {0};
static char text_asr_b_r_l_004af510[14] CCM1Q_DATA_AT(004af510) = "\tASR.B\t#$r,$l";
static uint8_t storage_004af51e[2] CCM1Q_DATA_AT(004af51e) = {0};
static char text_lsr_b_r_l[13] CCM1Q_DATA_AT(004af520) = "\tLSR.B\t$r,$l";
static uint8_t storage_004af52d[3] CCM1Q_DATA_AT(004af52d) = {0};
static char text_lsr_b_r_l_004af530[14] CCM1Q_DATA_AT(004af530) = "\tLSR.B\t#$r,$l";
static uint8_t storage_004af53e[2] CCM1Q_DATA_AT(004af53e) = {0};
static char text_asr_w_r_l[13] CCM1Q_DATA_AT(004af540) = "\tASR.W\t$r,$l";
static uint8_t storage_004af54d[3] CCM1Q_DATA_AT(004af54d) = {0};
static char text_asr_w_r_l_004af550[14] CCM1Q_DATA_AT(004af550) = "\tASR.W\t#$r,$l";
static uint8_t storage_004af55e[2] CCM1Q_DATA_AT(004af55e) = {0};
static char text_asr_w_l[10] CCM1Q_DATA_AT(004af560) = "\tASR.W\t$l";
static uint8_t storage_004af56a[6] CCM1Q_DATA_AT(004af56a) = {0};
static char text_lsr_w_r_l[13] CCM1Q_DATA_AT(004af570) = "\tLSR.W\t$r,$l";
static uint8_t storage_004af57d[3] CCM1Q_DATA_AT(004af57d) = {0};
static char text_lsr_w_r_l_004af580[14] CCM1Q_DATA_AT(004af580) = "\tLSR.W\t#$r,$l";
static uint8_t storage_004af58e[2] CCM1Q_DATA_AT(004af58e) = {0};
static char text_lsr_w_l[10] CCM1Q_DATA_AT(004af590) = "\tLSR.W\t$l";
static uint8_t storage_004af59a[6] CCM1Q_DATA_AT(004af59a) = {0};
static char text_asr_l_r_l[13] CCM1Q_DATA_AT(004af5a0) = "\tASR.L\t$r,$l";
static uint8_t storage_004af5ad[3] CCM1Q_DATA_AT(004af5ad) = {0};
static char text_asr_l_r_l_004af5b0[14] CCM1Q_DATA_AT(004af5b0) = "\tASR.L\t#$r,$l";
static uint8_t storage_004af5be[2] CCM1Q_DATA_AT(004af5be) = {0};
static char text_lsr_l_r_l[13] CCM1Q_DATA_AT(004af5c0) = "\tLSR.L\t$r,$l";
static uint8_t storage_004af5cd[3] CCM1Q_DATA_AT(004af5cd) = {0};
static char text_lsr_l_r_l_004af5d0[14] CCM1Q_DATA_AT(004af5d0) = "\tLSR.L\t#$r,$l";
static uint8_t storage_004af5de[2] CCM1Q_DATA_AT(004af5de) = {0};
static char text_bclr_r_l[13] CCM1Q_DATA_AT(004af5e0) = "\tBCLR\t#$r,$l";
static uint8_t storage_004af5ed[3] CCM1Q_DATA_AT(004af5ed) = {0};
static char text_bclr_r_8_l[15] CCM1Q_DATA_AT(004af5f0) = "\tBCLR\t#$r-8,$l";
static uint8_t storage_004af5ff[1] CCM1Q_DATA_AT(004af5ff) = {0};
static char text_bclr_r_l_x1[16] CCM1Q_DATA_AT(004af600) = "\tBCLR\t#$r,$l:x1";
static char text_bclr_r_0x18_l[18] CCM1Q_DATA_AT(004af610) = "\tBCLR\t#$r-0x18,$l";
static uint8_t storage_004af622[6] CCM1Q_DATA_AT(004af622) = {0};
static char text_bclr_r_0x10_l_x1[21] CCM1Q_DATA_AT(004af628) = "\tBCLR\t#$r-0x10,$l:x1";
static uint8_t storage_004af63d[3] CCM1Q_DATA_AT(004af63d) = {0};
static char text_bclr_r_8_l_x2[18] CCM1Q_DATA_AT(004af640) = "\tBCLR\t#$r-8,$l:x2";
static uint8_t storage_004af652[6] CCM1Q_DATA_AT(004af652) = {0};
static char text_bclr_r_l_x3[16] CCM1Q_DATA_AT(004af658) = "\tBCLR\t#$r,$l:x3";
static char text_and_b_r_l[13] CCM1Q_DATA_AT(004af668) = "\tAND.B\t$r,$l";
static uint8_t storage_004af675[3] CCM1Q_DATA_AT(004af675) = {0};
static char text_and_w_r_l[13] CCM1Q_DATA_AT(004af678) = "\tAND.W\t$r,$l";
static uint8_t storage_004af685[3] CCM1Q_DATA_AT(004af685) = {0};
static char text_and_l_r_l[13] CCM1Q_DATA_AT(004af688) = "\tAND.L\t$r,$l";
static uint8_t storage_004af695[3] CCM1Q_DATA_AT(004af695) = {0};
static char text_i_moveq_l_r_1_z_and_l_1_l[33] CCM1Q_DATA_AT(004af698) = "$I\tMOVEQ.L\t#$r,$1\n$Z\tAND.L\t$1,$l";
static uint8_t storage_004af6b9[7] CCM1Q_DATA_AT(004af6b9) = {0};
static char text_bset_r_l[13] CCM1Q_DATA_AT(004af6c0) = "\tBSET\t#$r,$l";
static uint8_t storage_004af6cd[3] CCM1Q_DATA_AT(004af6cd) = {0};
static char text_bset_r_8_l[15] CCM1Q_DATA_AT(004af6d0) = "\tBSET\t#$r-8,$l";
static uint8_t storage_004af6df[1] CCM1Q_DATA_AT(004af6df) = {0};
static char text_bset_r_l_x1[16] CCM1Q_DATA_AT(004af6e0) = "\tBSET\t#$r,$l:x1";
static char text_bset_r_0x18_l[18] CCM1Q_DATA_AT(004af6f0) = "\tBSET\t#$r-0x18,$l";
static uint8_t storage_004af702[6] CCM1Q_DATA_AT(004af702) = {0};
static char text_bset_r_0x10_l_x1[21] CCM1Q_DATA_AT(004af708) = "\tBSET\t#$r-0x10,$l:x1";
static uint8_t storage_004af71d[3] CCM1Q_DATA_AT(004af71d) = {0};
static char text_bset_r_8_l_x2[18] CCM1Q_DATA_AT(004af720) = "\tBSET\t#$r-8,$l:x2";
static uint8_t storage_004af732[6] CCM1Q_DATA_AT(004af732) = {0};
static char text_bset_r_l_x3[16] CCM1Q_DATA_AT(004af738) = "\tBSET\t#$r,$l:x3";
static char text_or_b_r_l[12] CCM1Q_DATA_AT(004af748) = "\tOR.B\t$r,$l";
static uint8_t storage_004af754[4] CCM1Q_DATA_AT(004af754) = {0};
static char text_or_w_r_l[12] CCM1Q_DATA_AT(004af758) = "\tOR.W\t$r,$l";
static uint8_t storage_004af764[4] CCM1Q_DATA_AT(004af764) = {0};
static char text_or_l_r_l[12] CCM1Q_DATA_AT(004af768) = "\tOR.L\t$r,$l";
static uint8_t storage_004af774[4] CCM1Q_DATA_AT(004af774) = {0};
static char text_i_moveq_l_r_1_z_or_l_1_l[32] CCM1Q_DATA_AT(004af778) = "$I\tMOVEQ.L\t#$r,$1\n$Z\tOR.L\t$1,$l";
static char text_bchg_r_l[13] CCM1Q_DATA_AT(004af798) = "\tBCHG\t#$r,$l";
static uint8_t storage_004af7a5[3] CCM1Q_DATA_AT(004af7a5) = {0};
static char text_bchg_r_8_l[15] CCM1Q_DATA_AT(004af7a8) = "\tBCHG\t#$r-8,$l";
static uint8_t storage_004af7b7[1] CCM1Q_DATA_AT(004af7b7) = {0};
static char text_bchg_r_l_x1[16] CCM1Q_DATA_AT(004af7b8) = "\tBCHG\t#$r,$l:x1";
static char text_bchg_r_0x18_l[18] CCM1Q_DATA_AT(004af7c8) = "\tBCHG\t#$r-0x18,$l";
static uint8_t storage_004af7da[6] CCM1Q_DATA_AT(004af7da) = {0};
static char text_bchg_r_0x10_l_x1[21] CCM1Q_DATA_AT(004af7e0) = "\tBCHG\t#$r-0x10,$l:x1";
static uint8_t storage_004af7f5[3] CCM1Q_DATA_AT(004af7f5) = {0};
static char text_bchg_r_8_l_x2[18] CCM1Q_DATA_AT(004af7f8) = "\tBCHG\t#$r-8,$l:x2";
static uint8_t storage_004af80a[6] CCM1Q_DATA_AT(004af80a) = {0};
static char text_bchg_r_l_x3[16] CCM1Q_DATA_AT(004af810) = "\tBCHG\t#$r,$l:x3";
static char text_eor_b_r_l[13] CCM1Q_DATA_AT(004af820) = "\tEOR.B\t$r,$l";
static uint8_t storage_004af82d[3] CCM1Q_DATA_AT(004af82d) = {0};
static char text_eor_w_r_l[13] CCM1Q_DATA_AT(004af830) = "\tEOR.W\t$r,$l";
static uint8_t storage_004af83d[3] CCM1Q_DATA_AT(004af83d) = {0};
static char text_eor_l_r_l[13] CCM1Q_DATA_AT(004af840) = "\tEOR.L\t$r,$l";
static uint8_t storage_004af84d[3] CCM1Q_DATA_AT(004af84d) = {0};
static char text_i_moveq_l_r_1_z_eor_l_1_l[33] CCM1Q_DATA_AT(004af850) = "$I\tMOVEQ.L\t#$r,$1\n$Z\tEOR.L\t$1,$l";
static uint8_t storage_004af871[7] CCM1Q_DATA_AT(004af871) = {0};
static char text_neg_bl[10] CCM1Q_DATA_AT(004af878) = "\tNEG.B\t$l";
static uint8_t storage_004af882[6] CCM1Q_DATA_AT(004af882) = {0};
static char text_neg_wl[10] CCM1Q_DATA_AT(004af888) = "\tNEG.W\t$l";
static uint8_t storage_004af892[6] CCM1Q_DATA_AT(004af892) = {0};
static char text_neg_ll[10] CCM1Q_DATA_AT(004af898) = "\tNEG.L\t$l";
static uint8_t storage_004af8a2[6] CCM1Q_DATA_AT(004af8a2) = {0};
static char text_eori_l_0x80000000_l[23] CCM1Q_DATA_AT(004af8a8) = "\tEORI.L\t#0x80000000,$l";
static uint8_t storage_004af8bf[1] CCM1Q_DATA_AT(004af8bf) = {0};
static char text_eori_w0x8000_l[19] CCM1Q_DATA_AT(004af8c0) = "\tEORI.W\t#0x8000,$l";
static uint8_t storage_004af8d3[5] CCM1Q_DATA_AT(004af8d3) = {0};
static char text_fneg_x_l[11] CCM1Q_DATA_AT(004af8d8) = "\tFNEG.X\t$l";
static uint8_t storage_004af8e3[5] CCM1Q_DATA_AT(004af8e3) = {0};
static char text_not_bl[10] CCM1Q_DATA_AT(004af8e8) = "\tNOT.B\t$l";
static uint8_t storage_004af8f2[6] CCM1Q_DATA_AT(004af8f2) = {0};
static char text_not_wl[10] CCM1Q_DATA_AT(004af8f8) = "\tNOT.W\t$l";
static uint8_t storage_004af902[6] CCM1Q_DATA_AT(004af902) = {0};
static char text_not_ll[10] CCM1Q_DATA_AT(004af908) = "\tNOT.L\t$l";
static uint8_t storage_004af912[6] CCM1Q_DATA_AT(004af912) = {0};
static char text_ext_wl[10] CCM1Q_DATA_AT(004af918) = "\tEXT.W\t$l";
static uint8_t storage_004af922[6] CCM1Q_DATA_AT(004af922) = {0};
static char text_ext_wlext_ll[20] CCM1Q_DATA_AT(004af928) = "\tEXT.W\t$l\n\tEXT.L\t$l";
static uint8_t storage_004af93c[4] CCM1Q_DATA_AT(004af93c) = {0};
static char text_extb_ll[11] CCM1Q_DATA_AT(004af940) = "\tEXTB.L\t$l";
static uint8_t storage_004af94b[5] CCM1Q_DATA_AT(004af94b) = {0};
static char text_and_w0xff_l[16] CCM1Q_DATA_AT(004af950) = "\tAND.W\t#0xff,$l";
static char text_and_l0xff_l[16] CCM1Q_DATA_AT(004af960) = "\tAND.L\t#0xff,$l";
static char text_ext_ll[10] CCM1Q_DATA_AT(004af970) = "\tEXT.L\t$l";
static uint8_t storage_004af97a[6] CCM1Q_DATA_AT(004af97a) = {0};
static char text_and_l0xffff_l[18] CCM1Q_DATA_AT(004af980) = "\tAND.L\t#0xffff,$l";
static uint8_t storage_004af992[6] CCM1Q_DATA_AT(004af992) = {0};
static char text_btst_l_r_1_l_beq_s_g_or_b[87] CCM1Q_DATA_AT(004af998) = "\tBTST.L\t#$r-1,$l\n\tBEQ.S\t$g\n\tOR.B\t#~((1<<$r)-1),$l\n\tBRA.S\t$G\n$g\n\tAND.B\t#(1<<$r)-1,$l\n$G";
static uint8_t storage_004af9ef[1] CCM1Q_DATA_AT(004af9ef) = {0};
static char text_btst_l_r_1_l_beq_s_g_or_w[87] CCM1Q_DATA_AT(004af9f0) = "\tBTST.L\t#$r-1,$l\n\tBEQ.S\t$g\n\tOR.W\t#~((1<<$r)-1),$l\n\tBRA.S\t$G\n$g\n\tAND.W\t#(1<<$r)-1,$l\n$G";
static uint8_t storage_004afa47[1] CCM1Q_DATA_AT(004afa47) = {0};
static char text_btst_l_r_1_l_beq_s_g_or_l[87] CCM1Q_DATA_AT(004afa48) = "\tBTST.L\t#$r-1,$l\n\tBEQ.S\t$g\n\tOR.L\t#~((1<<$r)-1),$l\n\tBRA.S\t$G\n$g\n\tAND.L\t#(1<<$r)-1,$l\n$G";
static uint8_t storage_004afa9f[1] CCM1Q_DATA_AT(004afa9f) = {0};
static char text_and_b_1_r_1_l[21] CCM1Q_DATA_AT(004afaa0) = "\tAND.B\t#(1<<$r)-1,$l";
static uint8_t storage_004afab5[3] CCM1Q_DATA_AT(004afab5) = {0};
static char text_and_w_1_r_1_l[21] CCM1Q_DATA_AT(004afab8) = "\tAND.W\t#(1<<$r)-1,$l";
static uint8_t storage_004afacd[3] CCM1Q_DATA_AT(004afacd) = {0};
static char text_and_l_1_r_1_l[21] CCM1Q_DATA_AT(004afad0) = "\tAND.L\t#(1<<$r)-1,$l";
static uint8_t storage_004afae5[3] CCM1Q_DATA_AT(004afae5) = {0};
static char text_x_l_y[8] CCM1Q_DATA_AT(004afae8) = "\t$x$l$y";
static char text_jsr_l[8] CCM1Q_DATA_AT(004afaf0) = "\tJSR\t$l";
static char text_move_bla7[17] CCM1Q_DATA_AT(004afaf8) = "\tMOVE.B\t$l,-(A7)";
static uint8_t storage_004afb09[7] CCM1Q_DATA_AT(004afb09) = {0};
static char text_move_wla7[17] CCM1Q_DATA_AT(004afb10) = "\tMOVE.W\t$l,-(A7)";
static uint8_t storage_004afb21[7] CCM1Q_DATA_AT(004afb21) = {0};
static char text_move_lla7[17] CCM1Q_DATA_AT(004afb28) = "\tMOVE.L\t$l,-(A7)";
static uint8_t storage_004afb39[7] CCM1Q_DATA_AT(004afb39) = {0};
static char text_move_lla7_0[18] CCM1Q_DATA_AT(004afb40) = "\tMOVE.L\t#$l,-(A7)";
static uint8_t storage_004afb52[6] CCM1Q_DATA_AT(004afb52) = {0};
static char text_move_ll2_a7_move_l[40] CCM1Q_DATA_AT(004afb58) = "\tMOVE.L\t#$l:2,-(A7)\n\tMOVE.L\t#$l:1,-(A7)";
static char text_move_lla7_1[17] CCM1Q_DATA_AT(004afb80) = "\tMOVE.L\t$l,-(A7)";
static uint8_t storage_004afb91[7] CCM1Q_DATA_AT(004afb91) = {0};
static char text_move_lla7_eori_b0[36] CCM1Q_DATA_AT(004afb98) = "\tMOVE.L\t$l,-(A7)\n\tEORI.B\t#0x80,(A7)";
static uint8_t storage_004afbbc[4] CCM1Q_DATA_AT(004afbbc) = {0};
static char text_move_llx4_a7_move_0[44] CCM1Q_DATA_AT(004afbc0) = "\tMOVE.L\t$l:x4,-(A7)\n\tMOVE.L\t$l:x0%-4%,-(A7)";
static uint8_t storage_004afbec[4] CCM1Q_DATA_AT(004afbec) = {0};
static char text_move_llx4_a7_move[63] CCM1Q_DATA_AT(004afbf0) = "\tMOVE.L\t$l:x4,-(A7)\n\tMOVE.L\t$l:x0%-4%,-(A7)\n\tEORI.B\t#0x80,(A7)";
static uint8_t storage_004afc2f[1] CCM1Q_DATA_AT(004afc2f) = {0};
static char text_fmove_sla7[18] CCM1Q_DATA_AT(004afc30) = "\tFMOVE.S\t$l,-(A7)";
static uint8_t storage_004afc42[6] CCM1Q_DATA_AT(004afc42) = {0};
static char text_fmove_dla7[18] CCM1Q_DATA_AT(004afc48) = "\tFMOVE.D\t$l,-(A7)";
static uint8_t storage_004afc5a[6] CCM1Q_DATA_AT(004afc5a) = {0};
static char text_clr_la7[13] CCM1Q_DATA_AT(004afc60) = "\tCLR.L\t-(A7)";
static uint8_t storage_004afc6d[3] CCM1Q_DATA_AT(004afc6d) = {0};
static char text_pea_l[8] CCM1Q_DATA_AT(004afc70) = "\tPEA\t$l";
static char text_sub_lma7_move_blx[38] CCM1Q_DATA_AT(004afc78) = "\tSUB.L\t#$m,A7\n\tMOVE.B\t$l:x0%-$m%,(A7)";
static uint8_t storage_004afc9e[2] CCM1Q_DATA_AT(004afc9e) = {0};
static char text_sub_lma7_move_wlx[38] CCM1Q_DATA_AT(004afca0) = "\tSUB.L\t#$m,A7\n\tMOVE.W\t$l:x0%-$m%,(A7)";
static uint8_t storage_004afcc6[2] CCM1Q_DATA_AT(004afcc6) = {0};
static char text_sub_lma7_move_blx_0[63] CCM1Q_DATA_AT(004afcc8) = "\tSUB.L\t#$m,A7\n\tMOVE.B\t$l:x0%-$m%,(A7)\n\tMOVE.B\t$l:x1%-$m%,1(A7)";
static uint8_t storage_004afd07[1] CCM1Q_DATA_AT(004afd07) = {0};
static char text_sub_l4_a7_move_blx[84] CCM1Q_DATA_AT(004afd08) = "\tSUB.L\t#4,A7\n\tMOVE.B\t$l:x0%-4%,(A7)\n\tMOVE.B\t$l:x1%-4%,1(A7)\n\tMOVE.B\t$l:x2%-4%,2(A7)";
static uint8_t storage_004afd5c[4] CCM1Q_DATA_AT(004afd5c) = {0};
static char text_sub_l4_a7_move_blx_0[108] CCM1Q_DATA_AT(004afd60) = "\tSUB.L\t#4,A7\n\tMOVE.B\t$l:x0%-4%,(A7)\n\tMOVE.B\t$l:x1%-4%,1(A7)\n\tMOVE.B\t$l:x2%-4%,2(A7)\n\tMOVE.B\t$l:x3%-4%,3(A7)";
static uint8_t storage_004afdcc[4] CCM1Q_DATA_AT(004afdcc) = {0};
static char text_sub_llm1_m1_a7_mov[98] CCM1Q_DATA_AT(004afdd0) = "\tSUB.L\t#($L+$m-1)&~($m-1),A7\n\tMOVE.L\tA7,$2\n\tMOVE.L\t#$L-1,$1\n$g\n\tMOVE.B\t($l:z:1)+,($2)+\n\tDBF\t$1,$g";
static uint8_t storage_004afe32[6] CCM1Q_DATA_AT(004afe32) = {0};
static char text_sub_llm1_m1_a7_mov_0[106] CCM1Q_DATA_AT(004afe38) = "\tSUB.L\t#($L+$m-1)&~($m-1),A7\n\tMOVE.L\tA7,$2\n\tMOVE.L\t#$L,$1\n$g\n\tMOVE.B\t($l:z:1)+,($2)+\n\tSUB.L\t#1,$1\n\tBNE\t$g";
static uint8_t storage_004afea2[6] CCM1Q_DATA_AT(004afea2) = {0};
static char text_sub_lma7_move_wlx_0[64] CCM1Q_DATA_AT(004afea8) = "\tSUB.L\t#$m,A7\n\tMOVE.W\t$l:x4%-$m%,0(A7)\n\tMOVE.L\t$l:x0%-$m%,-(A7)";
static char text_sub_lma7_move_wlx_1[92] CCM1Q_DATA_AT(004afee8) = "\tSUB.L\t#$m,A7\n\tMOVE.W\t$l:x8%-$m%,0(A7)\n\tMOVE.L\t$l:x4%-$m%,-(A7)\n \tMOVE.L\t$l:x0%-$m-4%,-(A7)";
static uint8_t storage_004aff44[4] CCM1Q_DATA_AT(004aff44) = {0};
static char text_move_llx4_a7_move_1[44] CCM1Q_DATA_AT(004aff48) = "\tMOVE.L\t$l:x4,-(A7)\n\tMOVE.L\t$l:x0%-4%,-(A7)";
static uint8_t storage_004aff74[4] CCM1Q_DATA_AT(004aff74) = {0};
static char text_move_llx8_a7_move[68] CCM1Q_DATA_AT(004aff78) = "\tMOVE.L\t$l:x8,-(A7)\n\tMOVE.L\t$l:x4%-4%,-(A7)\n\tMOVE.L\t$l:x0%-8%,-(A7)";
static uint8_t storage_004affbc[4] CCM1Q_DATA_AT(004affbc) = {0};
static char text_sub_llm1_m1_a7_mov_1[128] CCM1Q_DATA_AT(004affc0) = "\tSUB.L\t#($L+$m-1)&~($m-1),A7\n\tMOVE.L\tA7,$2\n\tMOVE.L\t#(($L-2)/4)-1,$1\n$g\n\tMOVE.L\t($l:z:1)+,($2)+\n\tDBF\t$1,$g\n\tMOVE.W\t($l:1)+,($2)+";
static char text_sub_llm1_m1_a7_mov_2[134] CCM1Q_DATA_AT(004b0040) = "\tSUB.L\t#($L+$m-1)&~($m-1),A7\n\tMOVE.L\tA7,$2\n\tMOVE.L\t#($L-2)/4,$1\n$g\n\tMOVE.L\t($l:z:1)+,($2)+\n\tSUB.L\t#1,$1\n\tBNE\t$g\n\tMOVE.W\t($l:1)+,($2)+";
static uint8_t storage_004b00c6[2] CCM1Q_DATA_AT(004b00c6) = {0};
static char text_sub_lla7_move_la7[87] CCM1Q_DATA_AT(004b00c8) = "\tSUB.L\t#$L,A7\n\tMOVE.L\tA7,$2\n\tMOVE.L\t#($L/4)-1,$1\n$g\n\tMOVE.L\t($l:z:1)+,($2)+\n\tDBF\t$1,$g";
static uint8_t storage_004b011f[1] CCM1Q_DATA_AT(004b011f) = {0};
static char text_sub_lla7_move_la7_0[93] CCM1Q_DATA_AT(004b0120) = "\tSUB.L\t#$L,A7\n\tMOVE.L\tA7,$2\n\tMOVE.L\t#$L/4,$1\n$g\n\tMOVE.L\t($l:z:1)+,($2)+\n\tSUB.L\t#1,$1\n\tBNE\t$g";
static uint8_t record_bytes_004b017d[11] CCM1Q_DATA_AT(004b017d) = { 0x00, 0x00, 0x00, 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x22, 0x02, 0x00 };
static const void * link_address_004b0188 CCM1Q_DATA_AT(004b0188) = ref_data_004ab190_004ab190;
static uint8_t alignment_004b018c[4] CCM1Q_DATA_AT(004b018c) = {0};
static const void * link_address_004b0190 CCM1Q_DATA_AT(004b0190) = ref_a_tst_bl_004aeaf0;
static uint8_t alignment_004b0194[4] CCM1Q_DATA_AT(004b0194) = {0};
static uint8_t record_bytes_004b0198[8] CCM1Q_DATA_AT(004b0198) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x22, 0x02, 0x00 };
static const void * link_address_004b01a0 CCM1Q_DATA_AT(004b01a0) = ref_data_004ab1e8_004ab1e8;
static uint8_t storage_004b01a4[4] CCM1Q_DATA_AT(004b01a4) = {0};
static const void * link_address_004b01a8 CCM1Q_DATA_AT(004b01a8) = ref_a_tst_wl_004aeb00;
static uint8_t alignment_004b01ac[4] CCM1Q_DATA_AT(004b01ac) = {0};
static uint8_t record_bytes_004b01b0[8] CCM1Q_DATA_AT(004b01b0) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x22, 0x02, 0x00 };
static const void * link_address_004b01b8 CCM1Q_DATA_AT(004b01b8) = ref_data_004ab240_004ab240;
static uint8_t alignment_004b01bc[4] CCM1Q_DATA_AT(004b01bc) = {0};
static const void * link_address_004b01c0 CCM1Q_DATA_AT(004b01c0) = ref_a_tst_ll_004aeb10;
static uint8_t alignment_004b01c4[4] CCM1Q_DATA_AT(004b01c4) = {0};
static uint8_t record_bytes_004b01c8[8] CCM1Q_DATA_AT(004b01c8) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x22, 0x02, 0x01 };
static const void * link_address_004b01d0 CCM1Q_DATA_AT(004b01d0) = ref_data_004a95a0_004a95a0;
static uint8_t alignment_004b01d4[4] CCM1Q_DATA_AT(004b01d4) = {0};
static const void * link_address_004b01d8 CCM1Q_DATA_AT(004b01d8) = ref_a_move_wl1_004aeb20;
static uint8_t alignment_004b01dc[4] CCM1Q_DATA_AT(004b01dc) = {0};
static uint8_t record_bytes_004b01e0[8] CCM1Q_DATA_AT(004b01e0) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x22, 0x02, 0x01 };
static const void * link_address_004b01e8 CCM1Q_DATA_AT(004b01e8) = ref_data_004a95c0_004a95c0;
static uint8_t alignment_004b01ec[4] CCM1Q_DATA_AT(004b01ec) = {0};
static const void * link_address_004b01f0 CCM1Q_DATA_AT(004b01f0) = ref_a_move_ll1_004aeb30;
static uint8_t alignment_004b01f4[4] CCM1Q_DATA_AT(004b01f4) = {0};
static uint8_t record_bytes_004b01f8[8] CCM1Q_DATA_AT(004b01f8) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x22, 0x02, 0x05 };
static const void * link_address_004b0200 CCM1Q_DATA_AT(004b0200) = ref_data_004ab490_004ab490;
static uint8_t alignment_004b0204[4] CCM1Q_DATA_AT(004b0204) = {0};
static const void * link_address_004b0208 CCM1Q_DATA_AT(004b0208) = ref_a_xntsts_yj1_tst_bd_004aeb40;
static uint8_t alignment_004b020c[4] CCM1Q_DATA_AT(004b020c) = {0};
static uint8_t record_bytes_004b0210[8] CCM1Q_DATA_AT(004b0210) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x22, 0x02, 0x05 };
static const void * link_address_004b0218 CCM1Q_DATA_AT(004b0218) = ref_data_004ab4a0_004ab4a0;
static uint8_t alignment_004b021c[4] CCM1Q_DATA_AT(004b021c) = {0};
static const void * link_address_004b0220 CCM1Q_DATA_AT(004b0220) = ref_a_xntstd_yj1_tst_bd_004aeb60;
static uint8_t alignment_004b0224[4] CCM1Q_DATA_AT(004b0224) = {0};
static const void * test_rules[5] CCM1Q_DATA_AT(004b0228) = {
    ref_data_004b0180_004b0180, ref_data_004b0198_004b0198, ref_data_004b01b0_004b01b0,
    ref_data_004b01c8_004b01c8, ref_data_004b01e0_004b01e0,
};
static const void * link_address_004b023c CCM1Q_DATA_AT(004b023c) = ref_data_004b01b0_004b01b0;
static const void * test_rules_6 CCM1Q_DATA_AT(004b0240) = ref_data_004b01f8_004b01f8;
static const void * test_rules_7 CCM1Q_DATA_AT(004b0244) = ref_data_004b0210_004b0210;
static uint32_t test_rules_8 CCM1Q_DATA_AT(004b0248) = 0;
static uint8_t alignment_004b024c[4] CCM1Q_DATA_AT(004b024c) = {0};
static uint8_t record_bytes_004b0250[8] CCM1Q_DATA_AT(004b0250) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x22, 0x02, 0x00 };
static const void * link_address_004b0258 CCM1Q_DATA_AT(004b0258) = ref_data_004ab368_004ab368;
static uint8_t alignment_004b025c[4] CCM1Q_DATA_AT(004b025c) = {0};
static const void * link_address_004b0260 CCM1Q_DATA_AT(004b0260) = ref_a_bftst_lol_004aeb80;
static uint8_t alignment_004b0264[4] CCM1Q_DATA_AT(004b0264) = {0};
static uint8_t ftst_x_test_rule[8] CCM1Q_DATA_AT(004b0268) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x22, 0x0e, 0x00 };
static const void * link_address_004b0270 CCM1Q_DATA_AT(004b0270) = ref_data_004a9288_004a9288;
static uint8_t alignment_004b0274[4] CCM1Q_DATA_AT(004b0274) = {0};
static const void * link_address_004b0278 CCM1Q_DATA_AT(004b0278) = ref_a_ftst_xl_004aeb98;
static uint8_t alignment_004b027c[4] CCM1Q_DATA_AT(004b027c) = {0};
static uint8_t ftst_s_test_rule[8] CCM1Q_DATA_AT(004b0280) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x22, 0x0e, 0x00 };
static const void * link_address_004b0288 CCM1Q_DATA_AT(004b0288) = ref_data_004aafe8_004aafe8;
static uint8_t alignment_004b028c[4] CCM1Q_DATA_AT(004b028c) = {0};
static const void * link_address_004b0290 CCM1Q_DATA_AT(004b0290) = ref_a_ftst_sl_004aeba8;
static uint8_t alignment_004b0294[4] CCM1Q_DATA_AT(004b0294) = {0};
static uint8_t ftst_d_test_rule[8] CCM1Q_DATA_AT(004b0298) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x22, 0x0e, 0x00 };
static const void * link_address_004b02a0 CCM1Q_DATA_AT(004b02a0) = ref_data_004ab000_004ab000;
static uint8_t alignment_004b02a4[4] CCM1Q_DATA_AT(004b02a4) = {0};
static const void * link_address_004b02a8 CCM1Q_DATA_AT(004b02a8) = ref_a_ftst_dl_004aebb8;
static uint8_t alignment_004b02ac[4] CCM1Q_DATA_AT(004b02ac) = {0};
static uint8_t record_bytes_004b02b0[8] CCM1Q_DATA_AT(004b02b0) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x42, 0x02, 0x00 };
static const void * link_addresses_004b02b8[3] CCM1Q_DATA_AT(004b02b8) = { ref_data_004ab190_004ab190, ref_data_004a9e20_004a9e20, ref_a_btst_rl_004aebc8 };
static uint8_t alignment_004b02c4[4] CCM1Q_DATA_AT(004b02c4) = {0};
static uint8_t record_bytes_004b02c8[8] CCM1Q_DATA_AT(004b02c8) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x42, 0x02, 0x00 };
static const void * link_addresses_004b02d0[3] CCM1Q_DATA_AT(004b02d0) = { ref_data_004a9e20_004a9e20, ref_data_004ab190_004ab190, ref_a_btst_lr_004aec50 };
static uint8_t alignment_004b02dc[4] CCM1Q_DATA_AT(004b02dc) = {0};
static uint8_t record_bytes_004b02e0[8] CCM1Q_DATA_AT(004b02e0) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x42, 0x02, 0x00 };
static const void * link_addresses_004b02e8[3] CCM1Q_DATA_AT(004b02e8) = { ref_data_004a9358_004a9358, ref_data_004a9e28_004a9e28, ref_a_btst_rl_004aebc8 };
static uint8_t alignment_004b02f4[4] CCM1Q_DATA_AT(004b02f4) = {0};
static uint8_t record_bytes_004b02f8[8] CCM1Q_DATA_AT(004b02f8) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x42, 0x02, 0x00 };
static const void * link_addresses_004b0300[3] CCM1Q_DATA_AT(004b0300) = { ref_data_004a9e28_004a9e28, ref_data_004a9358_004a9358, ref_a_btst_lr_004aec50 };
static uint8_t alignment_004b030c[4] CCM1Q_DATA_AT(004b030c) = {0};
static uint8_t record_bytes_004b0310[8] CCM1Q_DATA_AT(004b0310) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x42, 0x02, 0x00 };
static const void * link_addresses_004b0318[3] CCM1Q_DATA_AT(004b0318) = { ref_data_004ab2d0_004ab2d0, ref_data_004a9e30_004a9e30, ref_a_btst_rlx1_004aebe8 };
static uint8_t alignment_004b0324[4] CCM1Q_DATA_AT(004b0324) = {0};
static uint8_t record_bytes_004b0328[8] CCM1Q_DATA_AT(004b0328) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x42, 0x02, 0x00 };
static const void * link_addresses_004b0330[3] CCM1Q_DATA_AT(004b0330) = { ref_data_004ab2d0_004ab2d0, ref_data_004a9e38_004a9e38, ref_a_btst_r8_l_004aebd8 };
static uint8_t alignment_004b033c[4] CCM1Q_DATA_AT(004b033c) = {0};
static uint8_t record_bytes_004b0340[8] CCM1Q_DATA_AT(004b0340) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x42, 0x02, 0x00 };
static const void * link_addresses_004b0348[3] CCM1Q_DATA_AT(004b0348) = { ref_data_004a9e30_004a9e30, ref_data_004ab2d0_004ab2d0, ref_a_btst_lrx1_004aec70 };
static uint8_t alignment_004b0354[4] CCM1Q_DATA_AT(004b0354) = {0};
static uint8_t record_bytes_004b0358[8] CCM1Q_DATA_AT(004b0358) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x42, 0x02, 0x00 };
static const void * link_addresses_004b0360[3] CCM1Q_DATA_AT(004b0360) = { ref_data_004a9e38_004a9e38, ref_data_004ab2d0_004ab2d0, ref_a_btst_l8_r_004aec60 };
static uint8_t alignment_004b036c[4] CCM1Q_DATA_AT(004b036c) = {0};
static uint8_t record_bytes_004b0370[8] CCM1Q_DATA_AT(004b0370) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x42, 0x02, 0x00 };
static const void * link_addresses_004b0378[3] CCM1Q_DATA_AT(004b0378) = { ref_data_004a93b8_004a93b8, ref_data_004a9e40_004a9e40, ref_a_btst_rl_004aebc8 };
static uint8_t alignment_004b0384[4] CCM1Q_DATA_AT(004b0384) = {0};
static uint8_t record_bytes_004b0388[8] CCM1Q_DATA_AT(004b0388) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x42, 0x02, 0x00 };
static const void * link_addresses_004b0390[3] CCM1Q_DATA_AT(004b0390) = { ref_data_004a9e40_004a9e40, ref_data_004a93b8_004a93b8, ref_a_btst_lr_004aec50 };
static uint8_t alignment_004b039c[4] CCM1Q_DATA_AT(004b039c) = {0};
static uint8_t record_bytes_004b03a0[8] CCM1Q_DATA_AT(004b03a0) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x42, 0x02, 0x00 };
static const void * link_addresses_004b03a8[3] CCM1Q_DATA_AT(004b03a8) = { ref_data_004ab328_004ab328, ref_data_004a9e48_004a9e48, ref_a_btst_rlx3_004aec40 };
static uint8_t alignment_004b03b4[4] CCM1Q_DATA_AT(004b03b4) = {0};
static uint8_t record_bytes_004b03b8[8] CCM1Q_DATA_AT(004b03b8) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x42, 0x02, 0x00 };
static const void * link_addresses_004b03c0[3] CCM1Q_DATA_AT(004b03c0) = { ref_data_004ab328_004ab328, ref_data_004a9e50_004a9e50, ref_a_btst_r8_lx2_004aec28 };
static uint8_t alignment_004b03cc[4] CCM1Q_DATA_AT(004b03cc) = {0};
static uint8_t record_bytes_004b03d0[8] CCM1Q_DATA_AT(004b03d0) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x42, 0x02, 0x00 };
static const void * link_addresses_004b03d8[3] CCM1Q_DATA_AT(004b03d8) = { ref_data_004ab328_004ab328, ref_data_004a9e58_004a9e58, ref_a_btst_r0x10_lx1_004aec10 };
static uint8_t alignment_004b03e4[4] CCM1Q_DATA_AT(004b03e4) = {0};
static uint8_t record_bytes_004b03e8[8] CCM1Q_DATA_AT(004b03e8) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x42, 0x02, 0x00 };
static const void * link_addresses_004b03f0[3] CCM1Q_DATA_AT(004b03f0) = { ref_data_004ab328_004ab328, ref_data_004a9e60_004a9e60, ref_a_btst_r0x18_l_004aebf8 };
static uint8_t alignment_004b03fc[4] CCM1Q_DATA_AT(004b03fc) = {0};
static uint8_t record_bytes_004b0400[8] CCM1Q_DATA_AT(004b0400) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x42, 0x02, 0x00 };
static const void * link_addresses_004b0408[3] CCM1Q_DATA_AT(004b0408) = { ref_data_004a9e48_004a9e48, ref_data_004ab328_004ab328, ref_a_btst_lrx3_004aecc8 };
static uint8_t alignment_004b0414[4] CCM1Q_DATA_AT(004b0414) = {0};
static uint8_t record_bytes_004b0418[8] CCM1Q_DATA_AT(004b0418) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x42, 0x02, 0x00 };
static const void * link_addresses_004b0420[3] CCM1Q_DATA_AT(004b0420) = { ref_data_004a9e50_004a9e50, ref_data_004ab328_004ab328, ref_a_btst_l8_rx2_004aecb0 };
static uint8_t alignment_004b042c[4] CCM1Q_DATA_AT(004b042c) = {0};
static uint8_t record_bytes_004b0430[8] CCM1Q_DATA_AT(004b0430) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x42, 0x02, 0x00 };
static const void * link_addresses_004b0438[3] CCM1Q_DATA_AT(004b0438) = { ref_data_004a9e58_004a9e58, ref_data_004ab328_004ab328, ref_a_btst_l0x10_rx1_004aec98 };
static uint8_t alignment_004b0444[4] CCM1Q_DATA_AT(004b0444) = {0};
static uint8_t record_bytes_004b0448[8] CCM1Q_DATA_AT(004b0448) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x42, 0x02, 0x00 };
static const void * link_addresses_004b0450[3] CCM1Q_DATA_AT(004b0450) = { ref_data_004a9e60_004a9e60, ref_data_004ab328_004ab328, ref_a_btst_l0x18_r_004aec80 };
static uint8_t alignment_004b045c[4] CCM1Q_DATA_AT(004b045c) = {0};
static const void * link_addresses_004b0460[6] CCM1Q_DATA_AT(004b0460) = {
    ref_data_004b02b0_004b02b0, ref_data_004b02c8_004b02c8, ref_data_004b02e0_004b02e0,
    ref_data_004b02f8_004b02f8, ref_data_004b0370_004b0370, ref_data_004b0388_004b0388,
};
static const void * link_addresses_004b0478[12] CCM1Q_DATA_AT(004b0478) = {
    ref_data_004b0310_004b0310, ref_data_004b0328_004b0328, ref_data_004b0340_004b0340,
    ref_data_004b0358_004b0358, ref_data_004b03a0_004b03a0, ref_data_004b03b8_004b03b8,
    ref_data_004b03d0_004b03d0, ref_data_004b03e8_004b03e8, ref_data_004b0400_004b0400,
    ref_data_004b0418_004b0418, ref_data_004b0430_004b0430, ref_data_004b0448_004b0448,
};
static uint8_t alignment_004b04a8[8] CCM1Q_DATA_AT(004b04a8) = {0};
static uint8_t record_bytes_004b04b0[8] CCM1Q_DATA_AT(004b04b0) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x34, 0x02, 0x00 };
static const void * link_addresses_004b04b8[3] CCM1Q_DATA_AT(004b04b8) = { ref_data_004ab190_004ab190, ref_data_004a9de0_004a9de0, ref_a_subq_brl_004aecd8 };
static uint8_t alignment_004b04c4[4] CCM1Q_DATA_AT(004b04c4) = {0};
static uint8_t record_bytes_004b04c8[8] CCM1Q_DATA_AT(004b04c8) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x34, 0x02, 0x00 };
static const void * link_addresses_004b04d0[3] CCM1Q_DATA_AT(004b04d0) = { ref_data_004ab190_004ab190, ref_data_004a9dd8_004a9dd8, ref_a_addq_brl_004aece8 };
static uint8_t alignment_004b04dc[4] CCM1Q_DATA_AT(004b04dc) = {0};
static uint8_t record_bytes_004b04e0[8] CCM1Q_DATA_AT(004b04e0) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x34, 0x02, 0x00 };
static const void * link_addresses_004b04e8[3] CCM1Q_DATA_AT(004b04e8) = { ref_data_004a92f8_004a92f8, ref_data_004aaf70_004aaf70, ref_a_add_brl_004aecf8 };
static uint8_t alignment_004b04f4[4] CCM1Q_DATA_AT(004b04f4) = {0};
static uint8_t record_bytes_004b04f8[8] CCM1Q_DATA_AT(004b04f8) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x34, 0x02, 0x00 };
static const void * link_addresses_004b0500[3] CCM1Q_DATA_AT(004b0500) = { ref_data_004ab2b0_004ab2b0, ref_data_004a92f8_004a92f8, ref_a_add_brl_004aecf8 };
static uint8_t alignment_004b050c[4] CCM1Q_DATA_AT(004b050c) = {0};
static uint8_t record_bytes_004b0510[8] CCM1Q_DATA_AT(004b0510) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x34, 0x02, 0x00 };
static const void * link_addresses_004b0518[3] CCM1Q_DATA_AT(004b0518) = { ref_data_004ab190_004ab190, ref_data_004aac20_004aac20, ref_a_add_brl_004aecf8 };
static uint8_t alignment_004b0524[4] CCM1Q_DATA_AT(004b0524) = {0};
static uint8_t record_bytes_004b0528[8] CCM1Q_DATA_AT(004b0528) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x34, 0x02, 0x00 };
static const void * link_addresses_004b0530[3] CCM1Q_DATA_AT(004b0530) = { ref_data_004a9358_004a9358, ref_data_004a9de0_004a9de0, ref_a_subq_wrl_004aed08 };
static uint8_t alignment_004b053c[4] CCM1Q_DATA_AT(004b053c) = {0};
static uint8_t record_bytes_004b0540[8] CCM1Q_DATA_AT(004b0540) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x34, 0x00, 0x00 };
static const void * link_addresses_004b0548[3] CCM1Q_DATA_AT(004b0548) = { ref_data_004a95a0_004a95a0, ref_data_004a9de0_004a9de0, ref_a_subq_wrl_004aed08 };
static uint8_t alignment_004b0554[4] CCM1Q_DATA_AT(004b0554) = {0};
static uint8_t record_bytes_004b0558[8] CCM1Q_DATA_AT(004b0558) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x34, 0x02, 0x00 };
static const void * link_addresses_004b0560[3] CCM1Q_DATA_AT(004b0560) = { ref_data_004ab1e8_004ab1e8, ref_data_004a9de0_004a9de0, ref_a_subq_wrl_004aed08 };
static uint8_t alignment_004b056c[4] CCM1Q_DATA_AT(004b056c) = {0};
static uint8_t record_bytes_004b0570[8] CCM1Q_DATA_AT(004b0570) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x34, 0x02, 0x00 };
static const void * link_addresses_004b0578[3] CCM1Q_DATA_AT(004b0578) = { ref_data_004a9358_004a9358, ref_data_004a9dd8_004a9dd8, ref_a_addq_wrl_004aed28 };
static uint8_t alignment_004b0584[4] CCM1Q_DATA_AT(004b0584) = {0};
static uint8_t record_bytes_004b0588[8] CCM1Q_DATA_AT(004b0588) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x34, 0x00, 0x00 };
static const void * link_addresses_004b0590[3] CCM1Q_DATA_AT(004b0590) = { ref_data_004a95a0_004a95a0, ref_data_004a9dd8_004a9dd8, ref_a_addq_wrl_004aed28 };
static uint8_t alignment_004b059c[4] CCM1Q_DATA_AT(004b059c) = {0};
static uint8_t record_bytes_004b05a0[8] CCM1Q_DATA_AT(004b05a0) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x34, 0x02, 0x00 };
static const void * link_addresses_004b05a8[3] CCM1Q_DATA_AT(004b05a8) = { ref_data_004ab1e8_004ab1e8, ref_data_004a9dd8_004a9dd8, ref_a_addq_wrl_004aed28 };
static uint8_t alignment_004b05b4[4] CCM1Q_DATA_AT(004b05b4) = {0};
static uint8_t record_bytes_004b05b8[8] CCM1Q_DATA_AT(004b05b8) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x34, 0x02, 0x00 };
static const void * link_addresses_004b05c0[3] CCM1Q_DATA_AT(004b05c0) = { ref_data_004a9358_004a9358, ref_data_004aaf88_004aaf88, ref_a_add_wrl_004aed18 };
static uint8_t alignment_004b05cc[4] CCM1Q_DATA_AT(004b05cc) = {0};
static uint8_t record_bytes_004b05d0[8] CCM1Q_DATA_AT(004b05d0) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x34, 0x00, 0x00 };
static const void * link_addresses_004b05d8[3] CCM1Q_DATA_AT(004b05d8) = { ref_data_004a95a0_004a95a0, ref_data_004aaf88_004aaf88, ref_a_add_wrl_004aed18 };
static uint8_t alignment_004b05e4[4] CCM1Q_DATA_AT(004b05e4) = {0};
static uint8_t record_bytes_004b05e8[8] CCM1Q_DATA_AT(004b05e8) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x34, 0x02, 0x00 };
static const void * link_addresses_004b05f0[3] CCM1Q_DATA_AT(004b05f0) = { ref_data_004ab2c0_004ab2c0, ref_data_004a9358_004a9358, ref_a_add_wrl_004aed18 };
static uint8_t alignment_004b05fc[4] CCM1Q_DATA_AT(004b05fc) = {0};
static uint8_t record_bytes_004b0600[8] CCM1Q_DATA_AT(004b0600) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x34, 0x02, 0x00 };
static const void * link_addresses_004b0608[3] CCM1Q_DATA_AT(004b0608) = { ref_data_004ab1e8_004ab1e8, ref_data_004aac28_004aac28, ref_a_add_wrl_004aed18 };
static uint8_t alignment_004b0614[4] CCM1Q_DATA_AT(004b0614) = {0};
static uint8_t record_bytes_004b0618[8] CCM1Q_DATA_AT(004b0618) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x34, 0x02, 0x00 };
static const void * link_addresses_004b0620[3] CCM1Q_DATA_AT(004b0620) = { ref_data_004a93b8_004a93b8, ref_data_004a9de0_004a9de0, ref_a_subq_lrl_004aed48 };
static uint8_t alignment_004b062c[4] CCM1Q_DATA_AT(004b062c) = {0};
static uint8_t record_bytes_004b0630[8] CCM1Q_DATA_AT(004b0630) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x34, 0x00, 0x00 };
static const void * link_addresses_004b0638[3] CCM1Q_DATA_AT(004b0638) = { ref_data_004a95c0_004a95c0, ref_data_004a9de0_004a9de0, ref_a_subq_lrl_004aed48 };
static uint8_t alignment_004b0644[4] CCM1Q_DATA_AT(004b0644) = {0};
static uint8_t record_bytes_004b0648[8] CCM1Q_DATA_AT(004b0648) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x34, 0x02, 0x00 };
static const void * link_addresses_004b0650[3] CCM1Q_DATA_AT(004b0650) = { ref_data_004ab240_004ab240, ref_data_004a9de0_004a9de0, ref_a_subq_lrl_004aed48 };
static uint8_t alignment_004b065c[4] CCM1Q_DATA_AT(004b065c) = {0};
static uint8_t record_bytes_004b0660[8] CCM1Q_DATA_AT(004b0660) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x34, 0x02, 0x00 };
static const void * link_addresses_004b0668[3] CCM1Q_DATA_AT(004b0668) = { ref_data_004a93b8_004a93b8, ref_data_004a9dd8_004a9dd8, ref_a_addq_lrl_004aed68 };
static uint8_t alignment_004b0674[4] CCM1Q_DATA_AT(004b0674) = {0};
static uint8_t record_bytes_004b0678[8] CCM1Q_DATA_AT(004b0678) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x34, 0x00, 0x00 };
static const void * link_addresses_004b0680[3] CCM1Q_DATA_AT(004b0680) = { ref_data_004a95c0_004a95c0, ref_data_004a9dd8_004a9dd8, ref_a_addq_lrl_004aed68 };
static uint8_t alignment_004b068c[4] CCM1Q_DATA_AT(004b068c) = {0};
static uint8_t record_bytes_004b0690[8] CCM1Q_DATA_AT(004b0690) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x34, 0x02, 0x00 };
static const void * link_addresses_004b0698[3] CCM1Q_DATA_AT(004b0698) = { ref_data_004ab240_004ab240, ref_data_004a9dd8_004a9dd8, ref_a_addq_lrl_004aed68 };
static uint8_t alignment_004b06a4[4] CCM1Q_DATA_AT(004b06a4) = {0};
static uint8_t record_bytes_004b06a8[8] CCM1Q_DATA_AT(004b06a8) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x34, 0x00, 0x00 };
static const void * link_addresses_004b06b0[3] CCM1Q_DATA_AT(004b06b0) = { ref_data_004a95c0_004a95c0, ref_data_004a9d70_004a9d70, ref_a_lea_rll_004aed38 };
static uint8_t alignment_004b06bc[4] CCM1Q_DATA_AT(004b06bc) = {0};
static uint8_t record_bytes_004b06c0[8] CCM1Q_DATA_AT(004b06c0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x34, 0x02, 0x00 };
static const void * link_addresses_004b06c8[3] CCM1Q_DATA_AT(004b06c8) = { ref_data_004a93b8_004a93b8, ref_data_004aafa8_004aafa8, ref_a_add_lrl_004aed58 };
static uint8_t alignment_004b06d4[4] CCM1Q_DATA_AT(004b06d4) = {0};
static uint8_t record_bytes_004b06d8[8] CCM1Q_DATA_AT(004b06d8) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x34, 0x00, 0x00 };
static const void * link_addresses_004b06e0[3] CCM1Q_DATA_AT(004b06e0) = { ref_data_004a95c0_004a95c0, ref_data_004aafa8_004aafa8, ref_a_add_lrl_004aed58 };
static uint8_t alignment_004b06ec[4] CCM1Q_DATA_AT(004b06ec) = {0};
static uint8_t record_bytes_004b06f0[8] CCM1Q_DATA_AT(004b06f0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x34, 0x02, 0x00 };
static const void * link_addresses_004b06f8[3] CCM1Q_DATA_AT(004b06f8) = { ref_data_004ab318_004ab318, ref_data_004a93b8_004a93b8, ref_a_add_lrl_004aed58 };
static uint8_t alignment_004b0704[4] CCM1Q_DATA_AT(004b0704) = {0};
static uint8_t record_bytes_004b0708[8] CCM1Q_DATA_AT(004b0708) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x34, 0x02, 0x09 };
static const void * link_addresses_004b0710[3] CCM1Q_DATA_AT(004b0710) = { ref_data_004ab318_004ab318, ref_data_004a9d60_004a9d60, ref_a_imoveq_lr1_zadd_l_004aed78 };
static uint8_t alignment_004b071c[4] CCM1Q_DATA_AT(004b071c) = {0};
static uint8_t record_bytes_004b0720[8] CCM1Q_DATA_AT(004b0720) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x34, 0x02, 0x00 };
static const void * link_addresses_004b0728[3] CCM1Q_DATA_AT(004b0728) = { ref_data_004ab240_004ab240, ref_data_004aac38_004aac38, ref_a_add_lrl_004aed58 };
static uint8_t alignment_004b0734[4] CCM1Q_DATA_AT(004b0734) = {0};
static uint8_t record_bytes_004b0738[8] CCM1Q_DATA_AT(004b0738) = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x34, 0x00, 0x05 };
static const void * link_addresses_004b0740[3] CCM1Q_DATA_AT(004b0740) = { ref_data_004ab4b8_004ab4b8, ref_data_004ab490_004ab490, ref_a_xnaddes_yj2_004aeda0 };
static uint8_t alignment_004b074c[4] CCM1Q_DATA_AT(004b074c) = {0};
static uint8_t record_bytes_004b0750[8] CCM1Q_DATA_AT(004b0750) = { 0x00, 0x02, 0x00, 0x00, 0x00, 0x34, 0x00, 0x05 };
static const void * link_addresses_004b0758[3] CCM1Q_DATA_AT(004b0758) = { ref_data_004ab4b8_004ab4b8, ref_data_004ab4a0_004ab4a0, ref_a_xnadded_yj2_004aedb8 };
static uint8_t alignment_004b0764[4] CCM1Q_DATA_AT(004b0764) = {0};
static const void * add_assign_rules[27] CCM1Q_DATA_AT(004b0768) = {
    ref_data_004b04b0_004b04b0, ref_data_004b04c8_004b04c8, ref_data_004b04e0_004b04e0,
    ref_data_004b04f8_004b04f8, ref_data_004b0510_004b0510, ref_data_004b0528_004b0528,
    ref_data_004b0540_004b0540, ref_data_004b0558_004b0558, ref_data_004b0570_004b0570,
    ref_data_004b0588_004b0588, ref_data_004b05a0_004b05a0, ref_data_004b05b8_004b05b8,
    ref_data_004b05d0_004b05d0, ref_data_004b05e8_004b05e8, ref_data_004b0600_004b0600,
    ref_data_004b0618_004b0618, ref_data_004b0630_004b0630, ref_data_004b0648_004b0648,
    ref_data_004b0660_004b0660, ref_data_004b0678_004b0678, ref_data_004b0690_004b0690,
    ref_data_004b06a8_004b06a8, ref_data_004b06c0_004b06c0, ref_data_004b06d8_004b06d8,
    ref_data_004b06f0_004b06f0, ref_data_004b0708_004b0708, ref_data_004b0720_004b0720,
};
static const void * add_assign_rules_27 CCM1Q_DATA_AT(004b07d4) = ref_data_004b0738_004b0738;
static const void * add_assign_rules_28 CCM1Q_DATA_AT(004b07d8) = ref_data_004b0750_004b0750;
static uint32_t add_assign_rules_29 CCM1Q_DATA_AT(004b07dc) = 0;
static uint32_t add_assign_rules_30 CCM1Q_DATA_AT(004b07e0) = 0;
static uint8_t alignment_004b07e4[4] CCM1Q_DATA_AT(004b07e4) = {0};
static uint8_t fadd_x_add_assign_rule[8] CCM1Q_DATA_AT(004b07e8) = { 0x00, 0x03, 0x00, 0x00, 0x00, 0x34, 0x0e, 0x00 };
static const void * link_addresses_004b07f0[3] CCM1Q_DATA_AT(004b07f0) = { ref_data_004a9288_004a9288, ref_data_004a9288_004a9288, ref_a_fadd_xrl_004aedd0 };
static uint8_t alignment_004b07fc[4] CCM1Q_DATA_AT(004b07fc) = {0};
static uint8_t fadd_s_immediate_add_assign_rule[8] CCM1Q_DATA_AT(004b0800) = { 0x00, 0x03, 0x00, 0x00, 0x00, 0x34, 0x0e, 0x00 };
static const void * link_addresses_004b0808[3] CCM1Q_DATA_AT(004b0808) = { ref_data_004a9288_004a9288, ref_data_004a9e08_004a9e08, ref_a_fadd_srl_004aede0 };
static uint8_t alignment_004b0814[4] CCM1Q_DATA_AT(004b0814) = {0};
static uint8_t fadd_s_add_assign_rule[8] CCM1Q_DATA_AT(004b0818) = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x34, 0x0e, 0x00 };
static const void * link_addresses_004b0820[3] CCM1Q_DATA_AT(004b0820) = { ref_data_004a9288_004a9288, ref_data_004aafe8_004aafe8, ref_a_fadd_srl_0_004aedf0 };
static uint8_t alignment_004b082c[4] CCM1Q_DATA_AT(004b082c) = {0};
static uint8_t fadd_d_add_assign_rule[8] CCM1Q_DATA_AT(004b0830) = { 0x00, 0x02, 0x00, 0x00, 0x00, 0x34, 0x0e, 0x00 };
static const void * link_addresses_004b0838[3] CCM1Q_DATA_AT(004b0838) = { ref_data_004a9288_004a9288, ref_data_004ab000_004ab000, ref_a_fadd_drl_004aee00 };
static uint8_t alignment_004b0844[4] CCM1Q_DATA_AT(004b0844) = {0};
static uint8_t record_bytes_004b0848[8] CCM1Q_DATA_AT(004b0848) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x35, 0x02, 0x00 };
static const void * link_addresses_004b0850[3] CCM1Q_DATA_AT(004b0850) = { ref_data_004ab190_004ab190, ref_data_004a9de0_004a9de0, ref_a_addq_brl_0_004aee10 };
static uint8_t alignment_004b085c[4] CCM1Q_DATA_AT(004b085c) = {0};
static uint8_t record_bytes_004b0860[8] CCM1Q_DATA_AT(004b0860) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x35, 0x02, 0x00 };
static const void * link_addresses_004b0868[3] CCM1Q_DATA_AT(004b0868) = { ref_data_004ab190_004ab190, ref_data_004a9dd8_004a9dd8, ref_a_subq_brl_0_004aee20 };
static uint8_t alignment_004b0874[4] CCM1Q_DATA_AT(004b0874) = {0};
static uint8_t record_bytes_004b0878[8] CCM1Q_DATA_AT(004b0878) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x35, 0x02, 0x00 };
static const void * link_addresses_004b0880[3] CCM1Q_DATA_AT(004b0880) = { ref_data_004a92f8_004a92f8, ref_data_004aaf70_004aaf70, ref_a_sub_brl_004aee30 };
static uint8_t alignment_004b088c[4] CCM1Q_DATA_AT(004b088c) = {0};
static uint8_t record_bytes_004b0890[8] CCM1Q_DATA_AT(004b0890) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x35, 0x02, 0x00 };
static const void * link_addresses_004b0898[3] CCM1Q_DATA_AT(004b0898) = { ref_data_004ab2b0_004ab2b0, ref_data_004a92f8_004a92f8, ref_a_sub_brl_004aee30 };
static uint8_t alignment_004b08a4[4] CCM1Q_DATA_AT(004b08a4) = {0};
static uint8_t record_bytes_004b08a8[8] CCM1Q_DATA_AT(004b08a8) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x35, 0x02, 0x00 };
static const void * link_addresses_004b08b0[3] CCM1Q_DATA_AT(004b08b0) = { ref_data_004ab190_004ab190, ref_data_004aac20_004aac20, ref_a_sub_brl_004aee30 };
static uint8_t alignment_004b08bc[4] CCM1Q_DATA_AT(004b08bc) = {0};
static uint8_t record_bytes_004b08c0[8] CCM1Q_DATA_AT(004b08c0) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x35, 0x02, 0x00 };
static const void * link_addresses_004b08c8[3] CCM1Q_DATA_AT(004b08c8) = { ref_data_004a9358_004a9358, ref_data_004a9de0_004a9de0, ref_a_addq_wrl_0_004aee40 };
static uint8_t alignment_004b08d4[4] CCM1Q_DATA_AT(004b08d4) = {0};
static uint8_t record_bytes_004b08d8[8] CCM1Q_DATA_AT(004b08d8) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x35, 0x00, 0x00 };
static const void * link_addresses_004b08e0[3] CCM1Q_DATA_AT(004b08e0) = { ref_data_004a95a0_004a95a0, ref_data_004a9de0_004a9de0, ref_a_addq_wrl_0_004aee40 };
static uint8_t alignment_004b08ec[4] CCM1Q_DATA_AT(004b08ec) = {0};
static uint8_t record_bytes_004b08f0[8] CCM1Q_DATA_AT(004b08f0) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x35, 0x02, 0x00 };
static const void * link_addresses_004b08f8[3] CCM1Q_DATA_AT(004b08f8) = { ref_data_004ab1e8_004ab1e8, ref_data_004a9de0_004a9de0, ref_a_addq_wrl_0_004aee40 };
static uint8_t alignment_004b0904[4] CCM1Q_DATA_AT(004b0904) = {0};
static uint8_t record_bytes_004b0908[8] CCM1Q_DATA_AT(004b0908) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x35, 0x02, 0x00 };
static const void * link_addresses_004b0910[3] CCM1Q_DATA_AT(004b0910) = { ref_data_004a9358_004a9358, ref_data_004a9dd8_004a9dd8, ref_a_subq_wrl_0_004aee60 };
static uint8_t alignment_004b091c[4] CCM1Q_DATA_AT(004b091c) = {0};
static uint8_t record_bytes_004b0920[8] CCM1Q_DATA_AT(004b0920) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x35, 0x00, 0x00 };
static const void * link_addresses_004b0928[3] CCM1Q_DATA_AT(004b0928) = { ref_data_004a95a0_004a95a0, ref_data_004a9dd8_004a9dd8, ref_a_subq_wrl_0_004aee60 };
static uint8_t alignment_004b0934[4] CCM1Q_DATA_AT(004b0934) = {0};
static uint8_t record_bytes_004b0938[8] CCM1Q_DATA_AT(004b0938) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x35, 0x02, 0x00 };
static const void * link_addresses_004b0940[3] CCM1Q_DATA_AT(004b0940) = { ref_data_004ab1e8_004ab1e8, ref_data_004a9dd8_004a9dd8, ref_a_subq_wrl_0_004aee60 };
static uint8_t alignment_004b094c[4] CCM1Q_DATA_AT(004b094c) = {0};
static uint8_t record_bytes_004b0950[8] CCM1Q_DATA_AT(004b0950) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x35, 0x02, 0x00 };
static const void * link_addresses_004b0958[3] CCM1Q_DATA_AT(004b0958) = { ref_data_004a9358_004a9358, ref_data_004aaf88_004aaf88, ref_a_sub_wrl_004aee50 };
static uint8_t alignment_004b0964[4] CCM1Q_DATA_AT(004b0964) = {0};
static uint8_t record_bytes_004b0968[8] CCM1Q_DATA_AT(004b0968) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x35, 0x00, 0x00 };
static const void * link_addresses_004b0970[3] CCM1Q_DATA_AT(004b0970) = { ref_data_004a95a0_004a95a0, ref_data_004aaf88_004aaf88, ref_a_sub_wrl_004aee50 };
static uint8_t alignment_004b097c[4] CCM1Q_DATA_AT(004b097c) = {0};
static uint8_t record_bytes_004b0980[8] CCM1Q_DATA_AT(004b0980) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x35, 0x02, 0x00 };
static const void * link_addresses_004b0988[3] CCM1Q_DATA_AT(004b0988) = { ref_data_004ab2c0_004ab2c0, ref_data_004a9358_004a9358, ref_a_sub_wrl_004aee50 };
static uint8_t alignment_004b0994[4] CCM1Q_DATA_AT(004b0994) = {0};
static uint8_t record_bytes_004b0998[8] CCM1Q_DATA_AT(004b0998) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x35, 0x02, 0x00 };
static const void * link_addresses_004b09a0[3] CCM1Q_DATA_AT(004b09a0) = { ref_data_004ab1e8_004ab1e8, ref_data_004aac28_004aac28, ref_a_sub_wrl_004aee50 };
static uint8_t alignment_004b09ac[4] CCM1Q_DATA_AT(004b09ac) = {0};
static uint8_t record_bytes_004b09b0[8] CCM1Q_DATA_AT(004b09b0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x35, 0x02, 0x00 };
static const void * link_addresses_004b09b8[3] CCM1Q_DATA_AT(004b09b8) = { ref_data_004a93b8_004a93b8, ref_data_004a9de0_004a9de0, ref_a_addq_lrl_0_004aee80 };
static uint8_t alignment_004b09c4[4] CCM1Q_DATA_AT(004b09c4) = {0};
static uint8_t record_bytes_004b09c8[8] CCM1Q_DATA_AT(004b09c8) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x35, 0x00, 0x00 };
static const void * link_addresses_004b09d0[3] CCM1Q_DATA_AT(004b09d0) = { ref_data_004a95c0_004a95c0, ref_data_004a9de0_004a9de0, ref_a_addq_lrl_0_004aee80 };
static uint8_t alignment_004b09dc[4] CCM1Q_DATA_AT(004b09dc) = {0};
static uint8_t record_bytes_004b09e0[8] CCM1Q_DATA_AT(004b09e0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x35, 0x02, 0x00 };
static const void * link_addresses_004b09e8[3] CCM1Q_DATA_AT(004b09e8) = { ref_data_004ab240_004ab240, ref_data_004a9de0_004a9de0, ref_a_addq_lrl_0_004aee80 };
static uint8_t alignment_004b09f4[4] CCM1Q_DATA_AT(004b09f4) = {0};
static uint8_t record_bytes_004b09f8[8] CCM1Q_DATA_AT(004b09f8) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x35, 0x02, 0x00 };
static const void * link_addresses_004b0a00[3] CCM1Q_DATA_AT(004b0a00) = { ref_data_004a93b8_004a93b8, ref_data_004a9dd8_004a9dd8, ref_a_subq_lrl_0_004aeea0 };
static uint8_t alignment_004b0a0c[4] CCM1Q_DATA_AT(004b0a0c) = {0};
static uint8_t record_bytes_004b0a10[8] CCM1Q_DATA_AT(004b0a10) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x35, 0x00, 0x00 };
static const void * link_addresses_004b0a18[3] CCM1Q_DATA_AT(004b0a18) = { ref_data_004a95c0_004a95c0, ref_data_004a9dd8_004a9dd8, ref_a_subq_lrl_0_004aeea0 };
static uint8_t alignment_004b0a24[4] CCM1Q_DATA_AT(004b0a24) = {0};
static uint8_t record_bytes_004b0a28[8] CCM1Q_DATA_AT(004b0a28) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x35, 0x02, 0x00 };
static const void * link_addresses_004b0a30[3] CCM1Q_DATA_AT(004b0a30) = { ref_data_004ab240_004ab240, ref_data_004a9dd8_004a9dd8, ref_a_subq_lrl_0_004aeea0 };
static uint8_t alignment_004b0a3c[4] CCM1Q_DATA_AT(004b0a3c) = {0};
static uint8_t record_bytes_004b0a40[8] CCM1Q_DATA_AT(004b0a40) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x35, 0x00, 0x00 };
static const void * link_addresses_004b0a48[3] CCM1Q_DATA_AT(004b0a48) = { ref_data_004a95c0_004a95c0, ref_data_004a9d70_004a9d70, ref_a_sub_wrl_0_004aee70 };
static uint8_t alignment_004b0a54[4] CCM1Q_DATA_AT(004b0a54) = {0};
static uint8_t record_bytes_004b0a58[8] CCM1Q_DATA_AT(004b0a58) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x35, 0x02, 0x00 };
static const void * link_addresses_004b0a60[3] CCM1Q_DATA_AT(004b0a60) = { ref_data_004a93b8_004a93b8, ref_data_004aafa8_004aafa8, ref_a_sub_lrl_004aee90 };
static uint8_t alignment_004b0a6c[4] CCM1Q_DATA_AT(004b0a6c) = {0};
static uint8_t record_bytes_004b0a70[8] CCM1Q_DATA_AT(004b0a70) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x35, 0x00, 0x00 };
static const void * link_addresses_004b0a78[3] CCM1Q_DATA_AT(004b0a78) = { ref_data_004a95c0_004a95c0, ref_data_004aafa8_004aafa8, ref_a_sub_lrl_004aee90 };
static uint8_t alignment_004b0a84[4] CCM1Q_DATA_AT(004b0a84) = {0};
static uint8_t record_bytes_004b0a88[8] CCM1Q_DATA_AT(004b0a88) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x35, 0x02, 0x00 };
static const void * link_addresses_004b0a90[3] CCM1Q_DATA_AT(004b0a90) = { ref_data_004ab318_004ab318, ref_data_004a93b8_004a93b8, ref_a_sub_lrl_004aee90 };
static uint8_t alignment_004b0a9c[4] CCM1Q_DATA_AT(004b0a9c) = {0};
static uint8_t record_bytes_004b0aa0[8] CCM1Q_DATA_AT(004b0aa0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x35, 0x02, 0x09 };
static const void * link_addresses_004b0aa8[3] CCM1Q_DATA_AT(004b0aa8) = { ref_data_004ab318_004ab318, ref_data_004a9d60_004a9d60, ref_a_imoveq_lr1_zsub_l_004aeeb0 };
static uint8_t alignment_004b0ab4[4] CCM1Q_DATA_AT(004b0ab4) = {0};
static uint8_t record_bytes_004b0ab8[8] CCM1Q_DATA_AT(004b0ab8) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x35, 0x02, 0x00 };
static const void * link_addresses_004b0ac0[3] CCM1Q_DATA_AT(004b0ac0) = { ref_data_004ab240_004ab240, ref_data_004aac38_004aac38, ref_a_sub_lrl_004aee90 };
static uint8_t alignment_004b0acc[4] CCM1Q_DATA_AT(004b0acc) = {0};
static uint8_t record_bytes_004b0ad0[8] CCM1Q_DATA_AT(004b0ad0) = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x35, 0x00, 0x05 };
static const void * link_addresses_004b0ad8[3] CCM1Q_DATA_AT(004b0ad8) = { ref_data_004ab4b8_004ab4b8, ref_data_004ab490_004ab490, ref_a_xnsubes_yj2_004aeed8 };
static uint8_t alignment_004b0ae4[4] CCM1Q_DATA_AT(004b0ae4) = {0};
static uint8_t record_bytes_004b0ae8[8] CCM1Q_DATA_AT(004b0ae8) = { 0x00, 0x02, 0x00, 0x00, 0x00, 0x35, 0x00, 0x05 };
static const void * link_addresses_004b0af0[3] CCM1Q_DATA_AT(004b0af0) = { ref_data_004ab4b8_004ab4b8, ref_data_004ab4a0_004ab4a0, ref_a_xnsubed_yj2_004aeef0 };
static uint8_t alignment_004b0afc[4] CCM1Q_DATA_AT(004b0afc) = {0};
static const void * sub_assign_rules[27] CCM1Q_DATA_AT(004b0b00) = {
    ref_data_004b0848_004b0848, ref_data_004b0860_004b0860, ref_data_004b0878_004b0878,
    ref_data_004b0890_004b0890, ref_data_004b08a8_004b08a8, ref_data_004b08c0_004b08c0,
    ref_data_004b08d8_004b08d8, ref_data_004b08f0_004b08f0, ref_data_004b0908_004b0908,
    ref_data_004b0920_004b0920, ref_data_004b0938_004b0938, ref_data_004b0950_004b0950,
    ref_data_004b0968_004b0968, ref_data_004b0980_004b0980, ref_data_004b0998_004b0998,
    ref_data_004b09b0_004b09b0, ref_data_004b09c8_004b09c8, ref_data_004b09e0_004b09e0,
    ref_data_004b09f8_004b09f8, ref_data_004b0a10_004b0a10, ref_data_004b0a28_004b0a28,
    ref_data_004b0a40_004b0a40, ref_data_004b0a58_004b0a58, ref_data_004b0a70_004b0a70,
    ref_data_004b0a88_004b0a88, ref_data_004b0aa0_004b0aa0, ref_data_004b0ab8_004b0ab8,
};
static const void * sub_assign_rules_27 CCM1Q_DATA_AT(004b0b6c) = ref_data_004b0ad0_004b0ad0;
static const void * sub_assign_rules_28 CCM1Q_DATA_AT(004b0b70) = ref_data_004b0ae8_004b0ae8;
static uint32_t sub_assign_rules_29 CCM1Q_DATA_AT(004b0b74) = 0;
static uint32_t sub_assign_rules_30 CCM1Q_DATA_AT(004b0b78) = 0;
static uint8_t alignment_004b0b7c[4] CCM1Q_DATA_AT(004b0b7c) = {0};
static uint8_t fsub_x_sub_assign_rule[8] CCM1Q_DATA_AT(004b0b80) = { 0x00, 0x03, 0x00, 0x00, 0x00, 0x35, 0x0e, 0x00 };
static const void * link_addresses_004b0b88[3] CCM1Q_DATA_AT(004b0b88) = { ref_data_004a9288_004a9288, ref_data_004a9288_004a9288, ref_a_fsub_xrl_004aef08 };
static uint8_t alignment_004b0b94[4] CCM1Q_DATA_AT(004b0b94) = {0};
static uint8_t fsub_s_immediate_sub_assign_rule[8] CCM1Q_DATA_AT(004b0b98) = { 0x00, 0x03, 0x00, 0x00, 0x00, 0x35, 0x0e, 0x00 };
static const void * link_addresses_004b0ba0[3] CCM1Q_DATA_AT(004b0ba0) = { ref_data_004a9288_004a9288, ref_data_004a9e08_004a9e08, ref_a_fsub_srl_004aef18 };
static uint8_t alignment_004b0bac[4] CCM1Q_DATA_AT(004b0bac) = {0};
static uint8_t fsub_s_sub_assign_rule[8] CCM1Q_DATA_AT(004b0bb0) = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x35, 0x0e, 0x00 };
static const void * link_addresses_004b0bb8[3] CCM1Q_DATA_AT(004b0bb8) = { ref_data_004a9288_004a9288, ref_data_004aafe8_004aafe8, ref_a_fsub_srl_0_004aef28 };
static uint8_t alignment_004b0bc4[4] CCM1Q_DATA_AT(004b0bc4) = {0};
static uint8_t fsub_d_sub_assign_rule[8] CCM1Q_DATA_AT(004b0bc8) = { 0x00, 0x02, 0x00, 0x00, 0x00, 0x35, 0x0e, 0x00 };
static const void * link_addresses_004b0bd0[3] CCM1Q_DATA_AT(004b0bd0) = { ref_data_004a9288_004a9288, ref_data_004ab000_004ab000, ref_a_fsub_drl_004aef38 };
static uint8_t alignment_004b0bdc[4] CCM1Q_DATA_AT(004b0bdc) = {0};
static uint8_t record_bytes_004b0be0[8] CCM1Q_DATA_AT(004b0be0) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_004b0be8[3] CCM1Q_DATA_AT(004b0be8) = { ref_data_004ab190_004ab190, ref_data_004a9cf0_004a9cf0, ref_a_tst_bl_004aeaf0 };
static uint8_t alignment_004b0bf4[4] CCM1Q_DATA_AT(004b0bf4) = {0};
static uint8_t record_bytes_004b0bf8[8] CCM1Q_DATA_AT(004b0bf8) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_004b0c00[3] CCM1Q_DATA_AT(004b0c00) = { ref_data_004ab190_004ab190, ref_data_004aac20_004aac20, ref_a_cmp_brl_004aef48 };
static uint8_t alignment_004b0c0c[4] CCM1Q_DATA_AT(004b0c0c) = {0};
static uint8_t record_bytes_004b0c10[8] CCM1Q_DATA_AT(004b0c10) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_004b0c18[3] CCM1Q_DATA_AT(004b0c18) = { ref_data_004a95e0_004a95e0, ref_data_004aaf70_004aaf70, ref_a_cmp_brl_004aef48 };
static uint8_t alignment_004b0c24[4] CCM1Q_DATA_AT(004b0c24) = {0};
static uint8_t record_bytes_004b0c28[8] CCM1Q_DATA_AT(004b0c28) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_004b0c30[3] CCM1Q_DATA_AT(004b0c30) = { ref_data_004aac48_004aac48, ref_data_004aac48_004aac48, ref_a_cmp_brl_004aef48 };
static uint8_t alignment_004b0c3c[4] CCM1Q_DATA_AT(004b0c3c) = {0};
static uint8_t record_bytes_004b0c40[8] CCM1Q_DATA_AT(004b0c40) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_004b0c48[3] CCM1Q_DATA_AT(004b0c48) = { ref_data_004ab1e8_004ab1e8, ref_data_004a9cf0_004a9cf0, ref_a_tst_wl_004aeb00 };
static uint8_t alignment_004b0c54[4] CCM1Q_DATA_AT(004b0c54) = {0};
static uint8_t record_bytes_004b0c58[8] CCM1Q_DATA_AT(004b0c58) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_004b0c60[3] CCM1Q_DATA_AT(004b0c60) = { ref_data_004ab1e8_004ab1e8, ref_data_004aac28_004aac28, ref_a_cmp_wrl_004aef58 };
static uint8_t alignment_004b0c6c[4] CCM1Q_DATA_AT(004b0c6c) = {0};
static uint8_t record_bytes_004b0c70[8] CCM1Q_DATA_AT(004b0c70) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_004b0c78[3] CCM1Q_DATA_AT(004b0c78) = { ref_data_004a95f8_004a95f8, ref_data_004aaf88_004aaf88, ref_a_cmp_wrl_004aef58 };
static uint8_t alignment_004b0c84[4] CCM1Q_DATA_AT(004b0c84) = {0};
static uint8_t record_bytes_004b0c88[8] CCM1Q_DATA_AT(004b0c88) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_004b0c90[3] CCM1Q_DATA_AT(004b0c90) = { ref_data_004aac50_004aac50, ref_data_004aac50_004aac50, ref_a_cmp_wrl_004aef58 };
static uint8_t alignment_004b0c9c[4] CCM1Q_DATA_AT(004b0c9c) = {0};
static uint8_t record_bytes_004b0ca0[8] CCM1Q_DATA_AT(004b0ca0) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_004b0ca8[3] CCM1Q_DATA_AT(004b0ca8) = { ref_data_004ab240_004ab240, ref_data_004a9cf0_004a9cf0, ref_a_tst_ll_004aeb10 };
static uint8_t alignment_004b0cb4[4] CCM1Q_DATA_AT(004b0cb4) = {0};
static uint8_t record_bytes_004b0cb8[8] CCM1Q_DATA_AT(004b0cb8) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x09 };
static const void * link_addresses_004b0cc0[3] CCM1Q_DATA_AT(004b0cc0) = { ref_data_004a9608_004a9608, ref_data_004a9d60_004a9d60, ref_a_imoveq_lr1_zcmp_l_004aef88 };
static uint8_t alignment_004b0ccc[4] CCM1Q_DATA_AT(004b0ccc) = {0};
static uint8_t record_bytes_004b0cd0[8] CCM1Q_DATA_AT(004b0cd0) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_004b0cd8[3] CCM1Q_DATA_AT(004b0cd8) = { ref_data_004a95c0_004a95c0, ref_data_004a9d70_004a9d70, ref_a_cmp_wrl_0_004aef68 };
static uint8_t alignment_004b0ce4[4] CCM1Q_DATA_AT(004b0ce4) = {0};
static uint8_t record_bytes_004b0ce8[8] CCM1Q_DATA_AT(004b0ce8) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_004b0cf0[3] CCM1Q_DATA_AT(004b0cf0) = { ref_data_004ab240_004ab240, ref_data_004aac38_004aac38, ref_a_cmp_lrl_004aef78 };
static uint8_t alignment_004b0cfc[4] CCM1Q_DATA_AT(004b0cfc) = {0};
static uint8_t record_bytes_004b0d00[8] CCM1Q_DATA_AT(004b0d00) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_004b0d08[3] CCM1Q_DATA_AT(004b0d08) = { ref_data_004a9608_004a9608, ref_data_004aafa8_004aafa8, ref_a_cmp_lrl_004aef78 };
static uint8_t alignment_004b0d14[4] CCM1Q_DATA_AT(004b0d14) = {0};
static uint8_t record_bytes_004b0d18[8] CCM1Q_DATA_AT(004b0d18) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_004b0d20[3] CCM1Q_DATA_AT(004b0d20) = { ref_data_004aac58_004aac58, ref_data_004aac58_004aac58, ref_a_cmp_lrl_004aef78 };
static uint8_t alignment_004b0d2c[4] CCM1Q_DATA_AT(004b0d2c) = {0};
static uint8_t record_bytes_004b0d30[8] CCM1Q_DATA_AT(004b0d30) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x05 };
static const void * link_addresses_004b0d38[3] CCM1Q_DATA_AT(004b0d38) = { ref_data_004ab498_004ab498, ref_data_004ab490_004ab490, ref_a_xncmps_yj2_tst_wd_004aefb0 };
static uint8_t alignment_004b0d44[4] CCM1Q_DATA_AT(004b0d44) = {0};
static uint8_t record_bytes_004b0d48[8] CCM1Q_DATA_AT(004b0d48) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x05 };
static const void * link_addresses_004b0d50[3] CCM1Q_DATA_AT(004b0d50) = { ref_data_004ab4a8_004ab4a8, ref_data_004ab4a0_004ab4a0, ref_a_xncmpd_yj2_tst_wd_004aefd0 };
static uint8_t alignment_004b0d5c[4] CCM1Q_DATA_AT(004b0d5c) = {0};
static const void * test_value_rules[14] CCM1Q_DATA_AT(004b0d60) = {
    ref_data_004b0be0_004b0be0, ref_data_004b0bf8_004b0bf8, ref_data_004b0c10_004b0c10,
    ref_data_004b0c28_004b0c28, ref_data_004b0c40_004b0c40, ref_data_004b0c58_004b0c58,
    ref_data_004b0c70_004b0c70, ref_data_004b0c88_004b0c88, ref_data_004b0ca0_004b0ca0,
    ref_data_004b0cb8_004b0cb8, ref_data_004b0cd0_004b0cd0, ref_data_004b0ce8_004b0ce8,
    ref_data_004b0d00_004b0d00, ref_data_004b0d18_004b0d18,
};
static const void * test_value_rules_14 CCM1Q_DATA_AT(004b0d98) = ref_data_004b0d30_004b0d30;
static const void * test_value_rules_15 CCM1Q_DATA_AT(004b0d9c) = ref_data_004b0d48_004b0d48;
static uint32_t test_value_rules_16 CCM1Q_DATA_AT(004b0da0) = 0;
static uint32_t test_value_rules_17 CCM1Q_DATA_AT(004b0da4) = 0;
static uint32_t test_value_rules_18 CCM1Q_DATA_AT(004b0da8) = 0;
static uint32_t test_value_rules_19 CCM1Q_DATA_AT(004b0dac) = 0;
static uint32_t test_value_rules_20 CCM1Q_DATA_AT(004b0db0) = 0;
static uint8_t alignment_004b0db4[4] CCM1Q_DATA_AT(004b0db4) = {0};
static uint8_t ftst_x_test_value_rule[8] CCM1Q_DATA_AT(004b0db8) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_004b0dc0[3] CCM1Q_DATA_AT(004b0dc0) = { ref_data_004a9288_004a9288, ref_data_004a9df8_004a9df8, ref_a_ftst_xl_004aeb98 };
static uint8_t alignment_004b0dcc[4] CCM1Q_DATA_AT(004b0dcc) = {0};
static uint8_t ftst_s_test_value_rule[8] CCM1Q_DATA_AT(004b0dd0) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_004b0dd8[3] CCM1Q_DATA_AT(004b0dd8) = { ref_data_004aafe8_004aafe8, ref_data_004a9df8_004a9df8, ref_a_ftst_sl_004aeba8 };
static uint8_t alignment_004b0de4[4] CCM1Q_DATA_AT(004b0de4) = {0};
static uint8_t ftst_d_test_value_rule[8] CCM1Q_DATA_AT(004b0de8) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_004b0df0[3] CCM1Q_DATA_AT(004b0df0) = { ref_data_004ab000_004ab000, ref_data_004a9df8_004a9df8, ref_a_ftst_dl_004aebb8 };
static uint8_t alignment_004b0dfc[4] CCM1Q_DATA_AT(004b0dfc) = {0};
static uint8_t fcmp_x_test_value_rule[8] CCM1Q_DATA_AT(004b0e00) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_004b0e08[3] CCM1Q_DATA_AT(004b0e08) = { ref_data_004a9288_004a9288, ref_data_004a9288_004a9288, ref_a_fcmp_xrl_004aeff0 };
static uint8_t alignment_004b0e14[4] CCM1Q_DATA_AT(004b0e14) = {0};
static uint8_t fcmp_s_immediate_test_value_rule[8] CCM1Q_DATA_AT(004b0e18) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_004b0e20[3] CCM1Q_DATA_AT(004b0e20) = { ref_data_004a9288_004a9288, ref_data_004a9e08_004a9e08, ref_a_fcmp_srl_004af000 };
static uint8_t alignment_004b0e2c[4] CCM1Q_DATA_AT(004b0e2c) = {0};
static uint8_t fcmp_s_test_value_rule[8] CCM1Q_DATA_AT(004b0e30) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_004b0e38[3] CCM1Q_DATA_AT(004b0e38) = { ref_data_004a9288_004a9288, ref_data_004aafe8_004aafe8, ref_a_fcmp_srl_0_004af010 };
static uint8_t alignment_004b0e44[4] CCM1Q_DATA_AT(004b0e44) = {0};
static uint8_t fcmp_d_test_value_rule[8] CCM1Q_DATA_AT(004b0e48) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x40, 0x00, 0x00 };
static const void * link_addresses_004b0e50[3] CCM1Q_DATA_AT(004b0e50) = { ref_data_004a9288_004a9288, ref_data_004ab000_004ab000, ref_a_fcmp_drl_004af020 };
static uint8_t record_bytes_004b0e5c[12] CCM1Q_DATA_AT(004b0e5c) = { 0x00, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x36, 0x00, 0x00 };
static const void * link_addresses_004b0e68[3] CCM1Q_DATA_AT(004b0e68) = { ref_data_004a92f8_004a92f8, ref_data_004a92f8_004a92f8, ref_a_mulu_wrl_004af030 };
static uint8_t alignment_004b0e74[4] CCM1Q_DATA_AT(004b0e74) = {0};
static uint8_t record_bytes_004b0e78[8] CCM1Q_DATA_AT(004b0e78) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x36, 0x00, 0x00 };
static const void * link_addresses_004b0e80[3] CCM1Q_DATA_AT(004b0e80) = { ref_data_004a9358_004a9358, ref_data_004ab0d0_004ab0d0, ref_a_mulu_wrl_004af030 };
static uint8_t alignment_004b0e8c[4] CCM1Q_DATA_AT(004b0e8c) = {0};
static uint8_t record_bytes_004b0e90[8] CCM1Q_DATA_AT(004b0e90) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x36, 0x00, 0x07 };
static const void * link_addresses_004b0e98[3] CCM1Q_DATA_AT(004b0e98) = { ref_data_004a94d8_004a94d8, ref_data_004a9558_004a9558, ref_a_xlmul_y_004af060 };
static uint8_t alignment_004b0ea4[4] CCM1Q_DATA_AT(004b0ea4) = {0};
static uint8_t record_bytes_004b0ea8[8] CCM1Q_DATA_AT(004b0ea8) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x36, 0x00, 0x07 };
static const void * link_addresses_004b0eb0[3] CCM1Q_DATA_AT(004b0eb0) = { ref_data_004a9558_004a9558, ref_data_004a94d8_004a94d8, ref_a_exg_d0_d1_xlmul_ye_004af070 };
static uint8_t alignment_004b0ebc[4] CCM1Q_DATA_AT(004b0ebc) = {0};
static uint8_t record_bytes_004b0ec0[8] CCM1Q_DATA_AT(004b0ec0) = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x36, 0x00, 0x05 };
static const void * link_addresses_004b0ec8[3] CCM1Q_DATA_AT(004b0ec8) = { ref_data_004ab4b8_004ab4b8, ref_data_004ab490_004ab490, ref_a_xnmules_yj2_004af098 };
static uint8_t alignment_004b0ed4[4] CCM1Q_DATA_AT(004b0ed4) = {0};
static uint8_t record_bytes_004b0ed8[8] CCM1Q_DATA_AT(004b0ed8) = { 0x00, 0x02, 0x00, 0x00, 0x00, 0x36, 0x00, 0x05 };
static const void * link_addresses_004b0ee0[3] CCM1Q_DATA_AT(004b0ee0) = { ref_data_004ab4b8_004ab4b8, ref_data_004ab4a0_004ab4a0, ref_a_xnmuled_yj2_004af0b0 };
static uint8_t alignment_004b0eec[4] CCM1Q_DATA_AT(004b0eec) = {0};
static const void * mul_assign_rules[2] CCM1Q_DATA_AT(004b0ef0) = { ref_data_004b0e60_004b0e60, ref_data_004b0e78_004b0e78 };
static const void * link_address_004b0ef8 CCM1Q_DATA_AT(004b0ef8) = ref_data_004b0e90_004b0e90;
static const void * link_address_004b0efc CCM1Q_DATA_AT(004b0efc) = ref_data_004b0ea8_004b0ea8;
static const void * mul_assign_rules_4 CCM1Q_DATA_AT(004b0f00) = ref_data_004b0ec0_004b0ec0;
static const void * mul_assign_rules_5 CCM1Q_DATA_AT(004b0f04) = ref_data_004b0ed8_004b0ed8;
static uint32_t mul_assign_rules_6 CCM1Q_DATA_AT(004b0f08) = 0;
static uint32_t mul_assign_rules_7 CCM1Q_DATA_AT(004b0f0c) = 0;
static uint8_t record_bytes_004b0f10[16] CCM1Q_DATA_AT(004b0f10) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0x08, 0x20, 0x00,
    0x00, 0x36, 0x00, 0x00,
};
static const void * link_addresses_004b0f20[3] CCM1Q_DATA_AT(004b0f20) = { ref_data_004a93b8_004a93b8, ref_data_004ab130_004ab130, ref_a_mulu_lrl_004af050 };
static uint8_t alignment_004b0f2c[4] CCM1Q_DATA_AT(004b0f2c) = {0};
static uint8_t fmul_x_mul_assign_rule[8] CCM1Q_DATA_AT(004b0f30) = { 0x00, 0x03, 0x00, 0x00, 0x00, 0x36, 0x0e, 0x00 };
static const void * link_addresses_004b0f38[3] CCM1Q_DATA_AT(004b0f38) = { ref_data_004a9288_004a9288, ref_data_004a9288_004a9288, ref_a_fmul_xrl_004af0c8 };
static uint8_t alignment_004b0f44[4] CCM1Q_DATA_AT(004b0f44) = {0};
static uint8_t fmul_s_immediate_mul_assign_rule[8] CCM1Q_DATA_AT(004b0f48) = { 0x00, 0x03, 0x00, 0x00, 0x00, 0x36, 0x0e, 0x00 };
static const void * link_addresses_004b0f50[3] CCM1Q_DATA_AT(004b0f50) = { ref_data_004a9288_004a9288, ref_data_004a9e08_004a9e08, ref_a_fmul_srl_004af0d8 };
static uint8_t alignment_004b0f5c[4] CCM1Q_DATA_AT(004b0f5c) = {0};
static uint8_t fmul_s_mul_assign_rule[8] CCM1Q_DATA_AT(004b0f60) = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x36, 0x0e, 0x00 };
static const void * link_addresses_004b0f68[3] CCM1Q_DATA_AT(004b0f68) = { ref_data_004a9288_004a9288, ref_data_004aafe8_004aafe8, ref_a_fmul_srl_0_004af0e8 };
static uint8_t alignment_004b0f74[4] CCM1Q_DATA_AT(004b0f74) = {0};
static uint8_t fmul_d_mul_assign_rule[8] CCM1Q_DATA_AT(004b0f78) = { 0x00, 0x02, 0x00, 0x00, 0x00, 0x36, 0x0e, 0x00 };
static const void * link_addresses_004b0f80[3] CCM1Q_DATA_AT(004b0f80) = { ref_data_004a9288_004a9288, ref_data_004ab000_004ab000, ref_a_fmul_drl_004af0f8 };
static uint8_t alignment_004b0f8c[4] CCM1Q_DATA_AT(004b0f8c) = {0};
static uint8_t record_bytes_004b0f90[8] CCM1Q_DATA_AT(004b0f90) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x37, 0x00, 0x00 };
static const void * link_addresses_004b0f98[3] CCM1Q_DATA_AT(004b0f98) = { ref_data_004a9308_004a9308, ref_data_004a9308_004a9308, ref_a_and_l0xff_land_w0_004af108 };
static uint8_t alignment_004b0fa4[4] CCM1Q_DATA_AT(004b0fa4) = {0};
static uint8_t record_bytes_004b0fa8[8] CCM1Q_DATA_AT(004b0fa8) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x37, 0x00, 0x00 };
static const void * link_addresses_004b0fb0[3] CCM1Q_DATA_AT(004b0fb0) = { ref_data_004a9368_004a9368, ref_data_004ab128_004ab128, ref_a_and_l0xffff_ldiv_004af138 };
static uint8_t alignment_004b0fbc[4] CCM1Q_DATA_AT(004b0fbc) = {0};
static uint8_t record_bytes_004b0fc0[8] CCM1Q_DATA_AT(004b0fc0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x37, 0x00, 0x07 };
static const void * link_addresses_004b0fc8[3] CCM1Q_DATA_AT(004b0fc8) = { ref_data_004a9508_004a9508, ref_data_004a9568_004a9568, ref_a_xldivu_y_004af158 };
static uint8_t alignment_004b0fd4[4] CCM1Q_DATA_AT(004b0fd4) = {0};
static uint8_t record_bytes_004b0fd8[8] CCM1Q_DATA_AT(004b0fd8) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x37, 0x00, 0x00 };
static const void * link_addresses_004b0fe0[3] CCM1Q_DATA_AT(004b0fe0) = { ref_data_004a9300_004a9300, ref_data_004a9300_004a9300, ref_a_ext_wlext_llext_w_004af178 };
static uint8_t alignment_004b0fec[4] CCM1Q_DATA_AT(004b0fec) = {0};
static uint8_t record_bytes_004b0ff0[8] CCM1Q_DATA_AT(004b0ff0) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x37, 0x00, 0x00 };
static const void * link_addresses_004b0ff8[3] CCM1Q_DATA_AT(004b0ff8) = { ref_data_004a9360_004a9360, ref_data_004ab120_004ab120, ref_a_ext_lldivs_wrl_004af1d0 };
static uint8_t alignment_004b1004[4] CCM1Q_DATA_AT(004b1004) = {0};
static uint8_t record_bytes_004b1008[8] CCM1Q_DATA_AT(004b1008) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x37, 0x00, 0x07 };
static const void * link_addresses_004b1010[3] CCM1Q_DATA_AT(004b1010) = { ref_data_004a9500_004a9500, ref_data_004a9560_004a9560, ref_a_xldivs_y_004af1e8 };
static uint8_t alignment_004b101c[4] CCM1Q_DATA_AT(004b101c) = {0};
static uint8_t record_bytes_004b1020[8] CCM1Q_DATA_AT(004b1020) = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x37, 0x00, 0x05 };
static const void * link_addresses_004b1028[3] CCM1Q_DATA_AT(004b1028) = { ref_data_004ab4b8_004ab4b8, ref_data_004ab490_004ab490, ref_a_xndives_yj2_004af208 };
static uint8_t alignment_004b1034[4] CCM1Q_DATA_AT(004b1034) = {0};
static uint8_t record_bytes_004b1038[8] CCM1Q_DATA_AT(004b1038) = { 0x00, 0x02, 0x00, 0x00, 0x00, 0x37, 0x00, 0x05 };
static const void * link_addresses_004b1040[3] CCM1Q_DATA_AT(004b1040) = { ref_data_004ab4b8_004ab4b8, ref_data_004ab4a0_004ab4a0, ref_a_xndived_yj2_004af220 };
static uint8_t alignment_004b104c[4] CCM1Q_DATA_AT(004b104c) = {0};
static const void * div_assign_rules[2] CCM1Q_DATA_AT(004b1050) = { ref_data_004b0f90_004b0f90, ref_data_004b0fa8_004b0fa8 };
static const void * link_address_004b1058 CCM1Q_DATA_AT(004b1058) = ref_data_004b0fc0_004b0fc0;
static const void * link_addresses_004b105c[2] CCM1Q_DATA_AT(004b105c) = { ref_data_004b0fd8_004b0fd8, ref_data_004b0ff0_004b0ff0 };
static const void * link_address_004b1064 CCM1Q_DATA_AT(004b1064) = ref_data_004b1008_004b1008;
static const void * div_assign_rules_6 CCM1Q_DATA_AT(004b1068) = ref_data_004b1020_004b1020;
static const void * div_assign_rules_7 CCM1Q_DATA_AT(004b106c) = ref_data_004b1038_004b1038;
static uint32_t div_assign_rules_8 CCM1Q_DATA_AT(004b1070) = 0;
static uint32_t div_assign_rules_9 CCM1Q_DATA_AT(004b1074) = 0;
static uint8_t alignment_004b1078[8] CCM1Q_DATA_AT(004b1078) = {0};
static uint8_t record_bytes_004b1080[8] CCM1Q_DATA_AT(004b1080) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x37, 0x00, 0x00 };
static const void * link_addresses_004b1088[3] CCM1Q_DATA_AT(004b1088) = { ref_data_004a9300_004a9300, ref_data_004a9300_004a9300, ref_a_extb_llext_wrdiv_004af1a8 };
static uint8_t alignment_004b1094[4] CCM1Q_DATA_AT(004b1094) = {0};
static uint8_t record_bytes_004b1098[8] CCM1Q_DATA_AT(004b1098) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x37, 0x00, 0x00 };
static const void * link_addresses_004b10a0[3] CCM1Q_DATA_AT(004b10a0) = { ref_data_004a93c8_004a93c8, ref_data_004ab188_004ab188, ref_a_divu_lrl_004af168 };
static uint8_t alignment_004b10ac[4] CCM1Q_DATA_AT(004b10ac) = {0};
static uint8_t record_bytes_004b10b0[8] CCM1Q_DATA_AT(004b10b0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x37, 0x00, 0x00 };
static const void * link_addresses_004b10b8[3] CCM1Q_DATA_AT(004b10b8) = { ref_data_004a93c0_004a93c0, ref_data_004ab180_004ab180, ref_a_divs_lrl_004af1f8 };
static uint8_t alignment_004b10c4[4] CCM1Q_DATA_AT(004b10c4) = {0};
static uint8_t fdiv_x_div_assign_rule[8] CCM1Q_DATA_AT(004b10c8) = { 0x00, 0x03, 0x00, 0x00, 0x00, 0x37, 0x0e, 0x00 };
static const void * link_addresses_004b10d0[3] CCM1Q_DATA_AT(004b10d0) = { ref_data_004a9288_004a9288, ref_data_004a9288_004a9288, ref_a_fdiv_xrl_004af238 };
static uint8_t alignment_004b10dc[4] CCM1Q_DATA_AT(004b10dc) = {0};
static uint8_t fdiv_s_immediate_div_assign_rule[8] CCM1Q_DATA_AT(004b10e0) = { 0x00, 0x03, 0x00, 0x00, 0x00, 0x37, 0x0e, 0x00 };
static const void * link_addresses_004b10e8[3] CCM1Q_DATA_AT(004b10e8) = { ref_data_004a9288_004a9288, ref_data_004a9e08_004a9e08, ref_a_fdiv_srl_004af248 };
static uint8_t alignment_004b10f4[4] CCM1Q_DATA_AT(004b10f4) = {0};
static uint8_t fdiv_s_div_assign_rule[8] CCM1Q_DATA_AT(004b10f8) = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x37, 0x0e, 0x00 };
static const void * link_addresses_004b1100[3] CCM1Q_DATA_AT(004b1100) = { ref_data_004a9288_004a9288, ref_data_004aafe8_004aafe8, ref_a_fdiv_srl_0_004af258 };
static uint8_t alignment_004b110c[4] CCM1Q_DATA_AT(004b110c) = {0};
static uint8_t fdiv_d_div_assign_rule[8] CCM1Q_DATA_AT(004b1110) = { 0x00, 0x02, 0x00, 0x00, 0x00, 0x37, 0x0e, 0x00 };
static const void * link_addresses_004b1118[3] CCM1Q_DATA_AT(004b1118) = { ref_data_004a9288_004a9288, ref_data_004ab000_004ab000, ref_a_fdiv_drl_004af268 };
static uint8_t alignment_004b1124[4] CCM1Q_DATA_AT(004b1124) = {0};
static uint8_t record_bytes_004b1128[8] CCM1Q_DATA_AT(004b1128) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x38, 0x00, 0x00 };
static const void * link_addresses_004b1130[3] CCM1Q_DATA_AT(004b1130) = { ref_data_004a9308_004a9308, ref_data_004a9308_004a9308, ref_a_and_l0xff_land_w0_0_004af278 };
static uint8_t alignment_004b113c[4] CCM1Q_DATA_AT(004b113c) = {0};
static uint8_t record_bytes_004b1140[8] CCM1Q_DATA_AT(004b1140) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x38, 0x00, 0x00 };
static const void * link_addresses_004b1148[3] CCM1Q_DATA_AT(004b1148) = { ref_data_004a9368_004a9368, ref_data_004ab128_004ab128, ref_a_and_l0xffff_ldiv_0_004af2b0 };
static uint8_t alignment_004b1154[4] CCM1Q_DATA_AT(004b1154) = {0};
static uint8_t record_bytes_004b1158[8] CCM1Q_DATA_AT(004b1158) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x38, 0x00, 0x07 };
static const void * link_addresses_004b1160[3] CCM1Q_DATA_AT(004b1160) = { ref_data_004a9508_004a9508, ref_data_004a9568_004a9568, ref_a_xlmodu_y_004af2e0 };
static uint8_t alignment_004b116c[4] CCM1Q_DATA_AT(004b116c) = {0};
static uint8_t record_bytes_004b1170[8] CCM1Q_DATA_AT(004b1170) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x38, 0x00, 0x00 };
static const void * link_addresses_004b1178[3] CCM1Q_DATA_AT(004b1178) = { ref_data_004a9300_004a9300, ref_data_004a9300_004a9300, ref_a_ext_wlext_llext_w_0_004af358 };
static uint8_t alignment_004b1184[4] CCM1Q_DATA_AT(004b1184) = {0};
static uint8_t record_bytes_004b1188[8] CCM1Q_DATA_AT(004b1188) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x38, 0x00, 0x00 };
static const void * link_addresses_004b1190[3] CCM1Q_DATA_AT(004b1190) = { ref_data_004a9360_004a9360, ref_data_004ab120_004ab120, ref_a_ext_lldivs_wrlsw_004af3c0 };
static uint8_t alignment_004b119c[4] CCM1Q_DATA_AT(004b119c) = {0};
static uint8_t record_bytes_004b11a0[8] CCM1Q_DATA_AT(004b11a0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x38, 0x00, 0x07 };
static const void * link_addresses_004b11a8[3] CCM1Q_DATA_AT(004b11a8) = { ref_data_004a9500_004a9500, ref_data_004a9560_004a9560, ref_a_xlmods_y_004af3e8 };
static uint8_t alignment_004b11b4[4] CCM1Q_DATA_AT(004b11b4) = {0};
static const void * link_addresses_004b11b8[2] CCM1Q_DATA_AT(004b11b8) = { ref_data_004b1128_004b1128, ref_data_004b1140_004b1140 };
static const void * link_address_004b11c0 CCM1Q_DATA_AT(004b11c0) = ref_data_004b1158_004b1158;
static const void * link_addresses_004b11c4[2] CCM1Q_DATA_AT(004b11c4) = { ref_data_004b1170_004b1170, ref_data_004b1188_004b1188 };
static const void * link_address_004b11cc CCM1Q_DATA_AT(004b11cc) = ref_data_004b11a0_004b11a0;
static uint32_t state_004b11d0 CCM1Q_DATA_AT(004b11d0) = 0;
static uint32_t state_004b11d4 CCM1Q_DATA_AT(004b11d4) = 0;
static uint8_t alignment_004b11d8[8] CCM1Q_DATA_AT(004b11d8) = {0};
static uint8_t record_bytes_004b11e0[8] CCM1Q_DATA_AT(004b11e0) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x38, 0x00, 0x00 };
static const void * link_addresses_004b11e8[3] CCM1Q_DATA_AT(004b11e8) = { ref_data_004a9300_004a9300, ref_data_004a9300_004a9300, ref_a_extb_llext_wrdiv_0_004af390 };
static uint8_t alignment_004b11f4[4] CCM1Q_DATA_AT(004b11f4) = {0};
static uint8_t record_bytes_004b11f8[8] CCM1Q_DATA_AT(004b11f8) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x38, 0x00, 0x01 };
static const void * link_addresses_004b1200[3] CCM1Q_DATA_AT(004b1200) = { ref_data_004a93c8_004a93c8, ref_data_004ab188_004ab188, ref_a_divul_lr1_lmove_l_004af2f0 };
static uint8_t alignment_004b120c[4] CCM1Q_DATA_AT(004b120c) = {0};
static uint8_t record_bytes_004b1210[8] CCM1Q_DATA_AT(004b1210) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x38, 0x00, 0x01 };
static const void * link_addresses_004b1218[3] CCM1Q_DATA_AT(004b1218) = { ref_data_004a93c0_004a93c0, ref_data_004ab180_004ab180, ref_a_divsl_lr1_lmove_l_004af3f8 };
static uint8_t alignment_004b1224[4] CCM1Q_DATA_AT(004b1224) = {0};
static uint8_t record_bytes_004b1228[8] CCM1Q_DATA_AT(004b1228) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x38, 0x00, 0x00 };
static const void * link_addresses_004b1230[3] CCM1Q_DATA_AT(004b1230) = { ref_data_004a93c8_004a93c8, ref_data_004a93c8_004a93c8, ref_a_move_lra7_divul_l_004af310 };
static uint8_t alignment_004b123c[4] CCM1Q_DATA_AT(004b123c) = {0};
static uint8_t record_bytes_004b1240[8] CCM1Q_DATA_AT(004b1240) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x38, 0x00, 0x00 };
static const void * link_addresses_004b1248[3] CCM1Q_DATA_AT(004b1248) = { ref_data_004a93c0_004a93c0, ref_data_004a93c0_004a93c0, ref_a_move_lra7_divsl_l_004af418 };
static uint8_t alignment_004b1254[4] CCM1Q_DATA_AT(004b1254) = {0};
static uint8_t record_bytes_004b1258[8] CCM1Q_DATA_AT(004b1258) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x44, 0x02, 0x00 };
static const void * link_addresses_004b1260[3] CCM1Q_DATA_AT(004b1260) = { ref_data_004a92f8_004a92f8, ref_data_004a9230_004a9230, ref_a_lsl_brl_004af460 };
static uint8_t alignment_004b126c[4] CCM1Q_DATA_AT(004b126c) = {0};
static uint8_t record_bytes_004b1270[8] CCM1Q_DATA_AT(004b1270) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x44, 0x02, 0x00 };
static const void * link_addresses_004b1278[3] CCM1Q_DATA_AT(004b1278) = { ref_data_004a92f8_004a92f8, ref_data_004a9d00_004a9d00, ref_a_add_bll_004af470 };
static uint8_t alignment_004b1284[4] CCM1Q_DATA_AT(004b1284) = {0};
static uint8_t record_bytes_004b1288[8] CCM1Q_DATA_AT(004b1288) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x44, 0x02, 0x00 };
static const void * link_addresses_004b1290[3] CCM1Q_DATA_AT(004b1290) = { ref_data_004a92f8_004a92f8, ref_data_004a9dd8_004a9dd8, ref_a_lsl_brl_0_004af480 };
static uint8_t alignment_004b129c[4] CCM1Q_DATA_AT(004b129c) = {0};
static uint8_t record_bytes_004b12a0[8] CCM1Q_DATA_AT(004b12a0) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x44, 0x02, 0x00 };
static const void * link_addresses_004b12a8[3] CCM1Q_DATA_AT(004b12a8) = { ref_data_004a9358_004a9358, ref_data_004a9230_004a9230, ref_a_lsl_wrl_004af490 };
static uint8_t alignment_004b12b4[4] CCM1Q_DATA_AT(004b12b4) = {0};
static uint8_t record_bytes_004b12b8[8] CCM1Q_DATA_AT(004b12b8) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x44, 0x02, 0x00 };
static const void * link_addresses_004b12c0[3] CCM1Q_DATA_AT(004b12c0) = { ref_data_004a9358_004a9358, ref_data_004a9d00_004a9d00, ref_a_add_wll_004af4a0 };
static uint8_t alignment_004b12cc[4] CCM1Q_DATA_AT(004b12cc) = {0};
static uint8_t record_bytes_004b12d0[8] CCM1Q_DATA_AT(004b12d0) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x44, 0x02, 0x00 };
static const void * link_addresses_004b12d8[3] CCM1Q_DATA_AT(004b12d8) = { ref_data_004a9358_004a9358, ref_data_004a9dd8_004a9dd8, ref_a_lsl_wrl_0_004af4b0 };
static uint8_t alignment_004b12e4[4] CCM1Q_DATA_AT(004b12e4) = {0};
static uint8_t record_bytes_004b12e8[8] CCM1Q_DATA_AT(004b12e8) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x44, 0x02, 0x00 };
static const void * link_addresses_004b12f0[3] CCM1Q_DATA_AT(004b12f0) = { ref_data_004ab2c0_004ab2c0, ref_data_004a9d00_004a9d00, ref_a_lsl_wl_004af4c0 };
static uint8_t alignment_004b12fc[4] CCM1Q_DATA_AT(004b12fc) = {0};
static uint8_t record_bytes_004b1300[8] CCM1Q_DATA_AT(004b1300) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x44, 0x02, 0x00 };
static const void * link_addresses_004b1308[3] CCM1Q_DATA_AT(004b1308) = { ref_data_004a93b8_004a93b8, ref_data_004a9230_004a9230, ref_a_lsl_lrl_004af4d0 };
static uint8_t alignment_004b1314[4] CCM1Q_DATA_AT(004b1314) = {0};
static uint8_t record_bytes_004b1318[8] CCM1Q_DATA_AT(004b1318) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x44, 0x02, 0x00 };
static const void * link_addresses_004b1320[3] CCM1Q_DATA_AT(004b1320) = { ref_data_004a93b8_004a93b8, ref_data_004a9d00_004a9d00, ref_a_add_lll_004af4e0 };
static uint8_t alignment_004b132c[4] CCM1Q_DATA_AT(004b132c) = {0};
static uint8_t record_bytes_004b1330[8] CCM1Q_DATA_AT(004b1330) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x44, 0x02, 0x00 };
static const void * link_addresses_004b1338[3] CCM1Q_DATA_AT(004b1338) = { ref_data_004a93b8_004a93b8, ref_data_004a9dd8_004a9dd8, ref_a_lsl_lrl_0_004af4f0 };
static uint8_t alignment_004b1344[4] CCM1Q_DATA_AT(004b1344) = {0};
static const void * link_addresses_004b1348[10] CCM1Q_DATA_AT(004b1348) = {
    ref_data_004b1258_004b1258, ref_data_004b1270_004b1270, ref_data_004b1288_004b1288,
    ref_data_004b12a0_004b12a0, ref_data_004b12b8_004b12b8, ref_data_004b12d0_004b12d0,
    ref_data_004b12e8_004b12e8, ref_data_004b1300_004b1300, ref_data_004b1318_004b1318,
    ref_data_004b1330_004b1330,
};
static uint8_t record_bytes_004b1370[16] CCM1Q_DATA_AT(004b1370) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00,
    0x00, 0x43, 0x02, 0x00,
};
static const void * link_addresses_004b1380[3] CCM1Q_DATA_AT(004b1380) = { ref_data_004a9300_004a9300, ref_data_004a9230_004a9230, ref_a_asr_brl_004af500 };
static uint8_t alignment_004b138c[4] CCM1Q_DATA_AT(004b138c) = {0};
static uint8_t record_bytes_004b1390[8] CCM1Q_DATA_AT(004b1390) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x43, 0x02, 0x00 };
static const void * link_addresses_004b1398[3] CCM1Q_DATA_AT(004b1398) = { ref_data_004a9300_004a9300, ref_data_004a9dd8_004a9dd8, ref_a_asr_brl_0_004af510 };
static uint8_t alignment_004b13a4[4] CCM1Q_DATA_AT(004b13a4) = {0};
static uint8_t record_bytes_004b13a8[8] CCM1Q_DATA_AT(004b13a8) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x43, 0x02, 0x00 };
static const void * link_addresses_004b13b0[3] CCM1Q_DATA_AT(004b13b0) = { ref_data_004a9308_004a9308, ref_data_004a9230_004a9230, ref_a_lsr_brl_004af520 };
static uint8_t alignment_004b13bc[4] CCM1Q_DATA_AT(004b13bc) = {0};
static uint8_t record_bytes_004b13c0[8] CCM1Q_DATA_AT(004b13c0) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x43, 0x02, 0x00 };
static const void * link_addresses_004b13c8[3] CCM1Q_DATA_AT(004b13c8) = { ref_data_004a9308_004a9308, ref_data_004a9dd8_004a9dd8, ref_a_lsr_brl_0_004af530 };
static uint8_t alignment_004b13d4[4] CCM1Q_DATA_AT(004b13d4) = {0};
static uint8_t record_bytes_004b13d8[8] CCM1Q_DATA_AT(004b13d8) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x43, 0x02, 0x00 };
static const void * link_addresses_004b13e0[3] CCM1Q_DATA_AT(004b13e0) = { ref_data_004a9360_004a9360, ref_data_004a9230_004a9230, ref_a_asr_wrl_004af540 };
static uint8_t alignment_004b13ec[4] CCM1Q_DATA_AT(004b13ec) = {0};
static uint8_t record_bytes_004b13f0[8] CCM1Q_DATA_AT(004b13f0) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x43, 0x02, 0x00 };
static const void * link_addresses_004b13f8[3] CCM1Q_DATA_AT(004b13f8) = { ref_data_004a9360_004a9360, ref_data_004a9dd8_004a9dd8, ref_a_asr_wrl_0_004af550 };
static uint8_t alignment_004b1404[4] CCM1Q_DATA_AT(004b1404) = {0};
static uint8_t record_bytes_004b1408[8] CCM1Q_DATA_AT(004b1408) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x43, 0x02, 0x00 };
static const void * link_addresses_004b1410[3] CCM1Q_DATA_AT(004b1410) = { ref_data_004ab308_004ab308, ref_data_004a9d00_004a9d00, ref_a_asr_wl_004af560 };
static uint8_t alignment_004b141c[4] CCM1Q_DATA_AT(004b141c) = {0};
static uint8_t record_bytes_004b1420[8] CCM1Q_DATA_AT(004b1420) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x43, 0x02, 0x00 };
static const void * link_addresses_004b1428[3] CCM1Q_DATA_AT(004b1428) = { ref_data_004a9368_004a9368, ref_data_004a9230_004a9230, ref_a_lsr_wrl_004af570 };
static uint8_t alignment_004b1434[4] CCM1Q_DATA_AT(004b1434) = {0};
static uint8_t record_bytes_004b1438[8] CCM1Q_DATA_AT(004b1438) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x43, 0x02, 0x00 };
static const void * link_addresses_004b1440[3] CCM1Q_DATA_AT(004b1440) = { ref_data_004a9368_004a9368, ref_data_004a9dd8_004a9dd8, ref_a_lsr_wrl_0_004af580 };
static uint8_t alignment_004b144c[4] CCM1Q_DATA_AT(004b144c) = {0};
static uint8_t record_bytes_004b1450[8] CCM1Q_DATA_AT(004b1450) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x43, 0x02, 0x00 };
static const void * link_addresses_004b1458[3] CCM1Q_DATA_AT(004b1458) = { ref_data_004ab310_004ab310, ref_data_004a9d00_004a9d00, ref_a_lsr_wl_004af590 };
static uint8_t alignment_004b1464[4] CCM1Q_DATA_AT(004b1464) = {0};
static uint8_t record_bytes_004b1468[8] CCM1Q_DATA_AT(004b1468) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x43, 0x02, 0x00 };
static const void * link_addresses_004b1470[3] CCM1Q_DATA_AT(004b1470) = { ref_data_004a93c0_004a93c0, ref_data_004a9230_004a9230, ref_a_asr_lrl_004af5a0 };
static uint8_t alignment_004b147c[4] CCM1Q_DATA_AT(004b147c) = {0};
static uint8_t record_bytes_004b1480[8] CCM1Q_DATA_AT(004b1480) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x43, 0x02, 0x00 };
static const void * link_addresses_004b1488[3] CCM1Q_DATA_AT(004b1488) = { ref_data_004a93c0_004a93c0, ref_data_004a9dd8_004a9dd8, ref_a_asr_lrl_0_004af5b0 };
static uint8_t alignment_004b1494[4] CCM1Q_DATA_AT(004b1494) = {0};
static uint8_t record_bytes_004b1498[8] CCM1Q_DATA_AT(004b1498) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x43, 0x02, 0x00 };
static const void * link_addresses_004b14a0[3] CCM1Q_DATA_AT(004b14a0) = { ref_data_004a93c8_004a93c8, ref_data_004a9230_004a9230, ref_a_lsr_lrl_004af5c0 };
static uint8_t alignment_004b14ac[4] CCM1Q_DATA_AT(004b14ac) = {0};
static uint8_t record_bytes_004b14b0[8] CCM1Q_DATA_AT(004b14b0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x43, 0x02, 0x00 };
static const void * link_addresses_004b14b8[3] CCM1Q_DATA_AT(004b14b8) = { ref_data_004a93c8_004a93c8, ref_data_004a9dd8_004a9dd8, ref_a_lsr_lrl_0_004af5d0 };
static uint8_t alignment_004b14c4[4] CCM1Q_DATA_AT(004b14c4) = {0};
static const void * link_addresses_004b14c8[14] CCM1Q_DATA_AT(004b14c8) = {
    ref_data_004b1378_004b1378, ref_data_004b1390_004b1390, ref_data_004b13a8_004b13a8,
    ref_data_004b13c0_004b13c0, ref_data_004b13d8_004b13d8, ref_data_004b13f0_004b13f0,
    ref_data_004b1408_004b1408, ref_data_004b1420_004b1420, ref_data_004b1438_004b1438,
    ref_data_004b1450_004b1450, ref_data_004b1468_004b1468, ref_data_004b1480_004b1480,
    ref_data_004b1498_004b1498, ref_data_004b14b0_004b14b0,
};
static uint8_t record_bytes_004b1500[16] CCM1Q_DATA_AT(004b1500) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00,
    0x00, 0x45, 0x00, 0x00,
};
static const void * link_addresses_004b1510[3] CCM1Q_DATA_AT(004b1510) = { ref_data_004ab190_004ab190, ref_data_004a9e68_004a9e68, ref_a_bclr_rl_004af5e0 };
static uint8_t alignment_004b151c[4] CCM1Q_DATA_AT(004b151c) = {0};
static uint8_t record_bytes_004b1520[8] CCM1Q_DATA_AT(004b1520) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x45, 0x02, 0x00 };
static const void * link_addresses_004b1528[3] CCM1Q_DATA_AT(004b1528) = { ref_data_004a92f8_004a92f8, ref_data_004ab078_004ab078, ref_a_and_brl_004af668 };
static uint8_t alignment_004b1534[4] CCM1Q_DATA_AT(004b1534) = {0};
static uint8_t record_bytes_004b1538[8] CCM1Q_DATA_AT(004b1538) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x45, 0x02, 0x00 };
static const void * link_addresses_004b1540[3] CCM1Q_DATA_AT(004b1540) = { ref_data_004ab2b0_004ab2b0, ref_data_004a92f8_004a92f8, ref_a_and_brl_004af668 };
static uint8_t alignment_004b154c[4] CCM1Q_DATA_AT(004b154c) = {0};
static uint8_t record_bytes_004b1550[8] CCM1Q_DATA_AT(004b1550) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x45, 0x02, 0x00 };
static const void * link_addresses_004b1558[3] CCM1Q_DATA_AT(004b1558) = { ref_data_004ab190_004ab190, ref_data_004aac20_004aac20, ref_a_and_brl_004af668 };
static uint8_t alignment_004b1564[4] CCM1Q_DATA_AT(004b1564) = {0};
static uint8_t record_bytes_004b1568[8] CCM1Q_DATA_AT(004b1568) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x45, 0x00, 0x00 };
static const void * link_addresses_004b1570[3] CCM1Q_DATA_AT(004b1570) = { ref_data_004a9358_004a9358, ref_data_004a9e70_004a9e70, ref_a_bclr_rl_004af5e0 };
static uint8_t alignment_004b157c[4] CCM1Q_DATA_AT(004b157c) = {0};
static uint8_t record_bytes_004b1580[8] CCM1Q_DATA_AT(004b1580) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x45, 0x00, 0x00 };
static const void * link_addresses_004b1588[3] CCM1Q_DATA_AT(004b1588) = { ref_data_004ab2d0_004ab2d0, ref_data_004a9e78_004a9e78, ref_a_bclr_rlx1_004af600 };
static uint8_t alignment_004b1594[4] CCM1Q_DATA_AT(004b1594) = {0};
static uint8_t record_bytes_004b1598[8] CCM1Q_DATA_AT(004b1598) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x45, 0x00, 0x00 };
static const void * link_addresses_004b15a0[3] CCM1Q_DATA_AT(004b15a0) = { ref_data_004ab2d0_004ab2d0, ref_data_004a9e80_004a9e80, ref_a_bclr_r8_l_004af5f0 };
static uint8_t alignment_004b15ac[4] CCM1Q_DATA_AT(004b15ac) = {0};
static uint8_t record_bytes_004b15b0[8] CCM1Q_DATA_AT(004b15b0) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x45, 0x02, 0x00 };
static const void * link_addresses_004b15b8[3] CCM1Q_DATA_AT(004b15b8) = { ref_data_004a9358_004a9358, ref_data_004ab0d0_004ab0d0, ref_a_and_wrl_004af678 };
static uint8_t alignment_004b15c4[4] CCM1Q_DATA_AT(004b15c4) = {0};
static uint8_t record_bytes_004b15c8[8] CCM1Q_DATA_AT(004b15c8) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x45, 0x02, 0x00 };
static const void * link_addresses_004b15d0[3] CCM1Q_DATA_AT(004b15d0) = { ref_data_004ab2c0_004ab2c0, ref_data_004a9358_004a9358, ref_a_and_wrl_004af678 };
static uint8_t alignment_004b15dc[4] CCM1Q_DATA_AT(004b15dc) = {0};
static uint8_t record_bytes_004b15e0[8] CCM1Q_DATA_AT(004b15e0) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x45, 0x02, 0x00 };
static const void * link_addresses_004b15e8[3] CCM1Q_DATA_AT(004b15e8) = { ref_data_004ab1e8_004ab1e8, ref_data_004aac28_004aac28, ref_a_and_wrl_004af678 };
static uint8_t alignment_004b15f4[4] CCM1Q_DATA_AT(004b15f4) = {0};
static uint8_t record_bytes_004b15f8[8] CCM1Q_DATA_AT(004b15f8) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x45, 0x00, 0x00 };
static const void * link_addresses_004b1600[3] CCM1Q_DATA_AT(004b1600) = { ref_data_004a93b8_004a93b8, ref_data_004a9e88_004a9e88, ref_a_bclr_rl_004af5e0 };
static uint8_t alignment_004b160c[4] CCM1Q_DATA_AT(004b160c) = {0};
static uint8_t record_bytes_004b1610[8] CCM1Q_DATA_AT(004b1610) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x45, 0x00, 0x00 };
static const void * link_addresses_004b1618[3] CCM1Q_DATA_AT(004b1618) = { ref_data_004ab328_004ab328, ref_data_004a9e90_004a9e90, ref_a_bclr_rlx3_004af658 };
static uint8_t alignment_004b1624[4] CCM1Q_DATA_AT(004b1624) = {0};
static uint8_t record_bytes_004b1628[8] CCM1Q_DATA_AT(004b1628) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x45, 0x00, 0x00 };
static const void * link_addresses_004b1630[3] CCM1Q_DATA_AT(004b1630) = { ref_data_004ab328_004ab328, ref_data_004a9e98_004a9e98, ref_a_bclr_r8_lx2_004af640 };
static uint8_t alignment_004b163c[4] CCM1Q_DATA_AT(004b163c) = {0};
static uint8_t record_bytes_004b1640[8] CCM1Q_DATA_AT(004b1640) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x45, 0x00, 0x00 };
static const void * link_addresses_004b1648[3] CCM1Q_DATA_AT(004b1648) = { ref_data_004ab328_004ab328, ref_data_004a9ea0_004a9ea0, ref_a_bclr_r0x10_lx1_004af628 };
static uint8_t alignment_004b1654[4] CCM1Q_DATA_AT(004b1654) = {0};
static uint8_t record_bytes_004b1658[8] CCM1Q_DATA_AT(004b1658) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x45, 0x00, 0x00 };
static const void * link_addresses_004b1660[3] CCM1Q_DATA_AT(004b1660) = { ref_data_004ab328_004ab328, ref_data_004a9ea8_004a9ea8, ref_a_bclr_r0x18_l_004af610 };
static uint8_t alignment_004b166c[4] CCM1Q_DATA_AT(004b166c) = {0};
static uint8_t record_bytes_004b1670[8] CCM1Q_DATA_AT(004b1670) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x45, 0x02, 0x00 };
static const void * link_addresses_004b1678[3] CCM1Q_DATA_AT(004b1678) = { ref_data_004a93b8_004a93b8, ref_data_004ab130_004ab130, ref_a_and_lrl_004af688 };
static uint8_t alignment_004b1684[4] CCM1Q_DATA_AT(004b1684) = {0};
static uint8_t record_bytes_004b1688[8] CCM1Q_DATA_AT(004b1688) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x45, 0x02, 0x00 };
static const void * link_addresses_004b1690[3] CCM1Q_DATA_AT(004b1690) = { ref_data_004ab318_004ab318, ref_data_004a93b8_004a93b8, ref_a_and_lrl_004af688 };
static uint8_t alignment_004b169c[4] CCM1Q_DATA_AT(004b169c) = {0};
static uint8_t record_bytes_004b16a0[8] CCM1Q_DATA_AT(004b16a0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x45, 0x02, 0x09 };
static const void * link_addresses_004b16a8[3] CCM1Q_DATA_AT(004b16a8) = { ref_data_004ab318_004ab318, ref_data_004a9d60_004a9d60, ref_a_imoveq_lr1_zand_l_004af698 };
static uint8_t alignment_004b16b4[4] CCM1Q_DATA_AT(004b16b4) = {0};
static uint8_t record_bytes_004b16b8[8] CCM1Q_DATA_AT(004b16b8) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x45, 0x02, 0x00 };
static const void * link_addresses_004b16c0[3] CCM1Q_DATA_AT(004b16c0) = { ref_data_004ab240_004ab240, ref_data_004aac38_004aac38, ref_a_and_lrl_004af688 };
static uint8_t alignment_004b16cc[4] CCM1Q_DATA_AT(004b16cc) = {0};
static const void * link_addresses_004b16d0[5] CCM1Q_DATA_AT(004b16d0) = {
    ref_data_004b1508_004b1508, ref_data_004b1520_004b1520, ref_data_004b1538_004b1538,
    ref_data_004b1550_004b1550, ref_data_004b1568_004b1568,
};
static const void * link_address_004b16e4 CCM1Q_DATA_AT(004b16e4) = ref_data_004b1580_004b1580;
static const void * link_addresses_004b16e8[5] CCM1Q_DATA_AT(004b16e8) = {
    ref_data_004b1598_004b1598, ref_data_004b15b0_004b15b0, ref_data_004b15c8_004b15c8,
    ref_data_004b15e0_004b15e0, ref_data_004b15f8_004b15f8,
};
static const void * link_address_004b16fc CCM1Q_DATA_AT(004b16fc) = ref_data_004b1610_004b1610;
static const void * link_address_004b1700 CCM1Q_DATA_AT(004b1700) = ref_data_004b1628_004b1628;
static const void * link_address_004b1704 CCM1Q_DATA_AT(004b1704) = ref_data_004b1640_004b1640;
static const void * link_addresses_004b1708[5] CCM1Q_DATA_AT(004b1708) = {
    ref_data_004b1658_004b1658, ref_data_004b1670_004b1670, ref_data_004b1688_004b1688,
    ref_data_004b16a0_004b16a0, ref_data_004b16b8_004b16b8,
};
static uint8_t alignment_004b171c[4] CCM1Q_DATA_AT(004b171c) = {0};
static uint8_t record_bytes_004b1720[8] CCM1Q_DATA_AT(004b1720) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x47, 0x00, 0x00 };
static const void * link_addresses_004b1728[3] CCM1Q_DATA_AT(004b1728) = { ref_data_004ab190_004ab190, ref_data_004a9e20_004a9e20, ref_a_bset_rl_004af6c0 };
static uint8_t alignment_004b1734[4] CCM1Q_DATA_AT(004b1734) = {0};
static uint8_t record_bytes_004b1738[8] CCM1Q_DATA_AT(004b1738) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x47, 0x02, 0x00 };
static const void * link_addresses_004b1740[3] CCM1Q_DATA_AT(004b1740) = { ref_data_004a92f8_004a92f8, ref_data_004ab078_004ab078, ref_a_or_brl_004af748 };
static uint8_t alignment_004b174c[4] CCM1Q_DATA_AT(004b174c) = {0};
static uint8_t record_bytes_004b1750[8] CCM1Q_DATA_AT(004b1750) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x47, 0x02, 0x00 };
static const void * link_addresses_004b1758[3] CCM1Q_DATA_AT(004b1758) = { ref_data_004ab2b0_004ab2b0, ref_data_004a92f8_004a92f8, ref_a_or_brl_004af748 };
static uint8_t alignment_004b1764[4] CCM1Q_DATA_AT(004b1764) = {0};
static uint8_t record_bytes_004b1768[8] CCM1Q_DATA_AT(004b1768) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x47, 0x02, 0x00 };
static const void * link_addresses_004b1770[3] CCM1Q_DATA_AT(004b1770) = { ref_data_004ab190_004ab190, ref_data_004aac20_004aac20, ref_a_or_brl_004af748 };
static uint8_t alignment_004b177c[4] CCM1Q_DATA_AT(004b177c) = {0};
static uint8_t record_bytes_004b1780[8] CCM1Q_DATA_AT(004b1780) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x47, 0x00, 0x00 };
static const void * link_addresses_004b1788[3] CCM1Q_DATA_AT(004b1788) = { ref_data_004a9358_004a9358, ref_data_004a9e28_004a9e28, ref_a_bset_rl_004af6c0 };
static uint8_t alignment_004b1794[4] CCM1Q_DATA_AT(004b1794) = {0};
static uint8_t record_bytes_004b1798[8] CCM1Q_DATA_AT(004b1798) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x47, 0x00, 0x00 };
static const void * link_addresses_004b17a0[3] CCM1Q_DATA_AT(004b17a0) = { ref_data_004ab2d0_004ab2d0, ref_data_004a9e30_004a9e30, ref_a_bset_rlx1_004af6e0 };
static uint8_t alignment_004b17ac[4] CCM1Q_DATA_AT(004b17ac) = {0};
static uint8_t record_bytes_004b17b0[8] CCM1Q_DATA_AT(004b17b0) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x47, 0x00, 0x00 };
static const void * link_addresses_004b17b8[3] CCM1Q_DATA_AT(004b17b8) = { ref_data_004ab2d0_004ab2d0, ref_data_004a9e38_004a9e38, ref_a_bset_r8_l_004af6d0 };
static uint8_t alignment_004b17c4[4] CCM1Q_DATA_AT(004b17c4) = {0};
static uint8_t record_bytes_004b17c8[8] CCM1Q_DATA_AT(004b17c8) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x47, 0x02, 0x00 };
static const void * link_addresses_004b17d0[3] CCM1Q_DATA_AT(004b17d0) = { ref_data_004a9358_004a9358, ref_data_004ab0d0_004ab0d0, ref_a_or_wrl_004af758 };
static uint8_t alignment_004b17dc[4] CCM1Q_DATA_AT(004b17dc) = {0};
static uint8_t record_bytes_004b17e0[8] CCM1Q_DATA_AT(004b17e0) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x47, 0x02, 0x00 };
static const void * link_addresses_004b17e8[3] CCM1Q_DATA_AT(004b17e8) = { ref_data_004ab2c0_004ab2c0, ref_data_004a9358_004a9358, ref_a_or_wrl_004af758 };
static uint8_t alignment_004b17f4[4] CCM1Q_DATA_AT(004b17f4) = {0};
static uint8_t record_bytes_004b17f8[8] CCM1Q_DATA_AT(004b17f8) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x47, 0x02, 0x00 };
static const void * link_addresses_004b1800[3] CCM1Q_DATA_AT(004b1800) = { ref_data_004ab1e8_004ab1e8, ref_data_004aac28_004aac28, ref_a_or_wrl_004af758 };
static uint8_t alignment_004b180c[4] CCM1Q_DATA_AT(004b180c) = {0};
static uint8_t record_bytes_004b1810[8] CCM1Q_DATA_AT(004b1810) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x47, 0x00, 0x00 };
static const void * link_addresses_004b1818[3] CCM1Q_DATA_AT(004b1818) = { ref_data_004a93b8_004a93b8, ref_data_004a9e40_004a9e40, ref_a_bset_rl_004af6c0 };
static uint8_t alignment_004b1824[4] CCM1Q_DATA_AT(004b1824) = {0};
static uint8_t record_bytes_004b1828[8] CCM1Q_DATA_AT(004b1828) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x47, 0x00, 0x00 };
static const void * link_addresses_004b1830[3] CCM1Q_DATA_AT(004b1830) = { ref_data_004ab328_004ab328, ref_data_004a9e48_004a9e48, ref_a_bset_rlx3_004af738 };
static uint8_t alignment_004b183c[4] CCM1Q_DATA_AT(004b183c) = {0};
static uint8_t record_bytes_004b1840[8] CCM1Q_DATA_AT(004b1840) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x47, 0x00, 0x00 };
static const void * link_addresses_004b1848[3] CCM1Q_DATA_AT(004b1848) = { ref_data_004ab328_004ab328, ref_data_004a9e50_004a9e50, ref_a_bset_r8_lx2_004af720 };
static uint8_t alignment_004b1854[4] CCM1Q_DATA_AT(004b1854) = {0};
static uint8_t record_bytes_004b1858[8] CCM1Q_DATA_AT(004b1858) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x47, 0x00, 0x00 };
static const void * link_addresses_004b1860[3] CCM1Q_DATA_AT(004b1860) = { ref_data_004ab328_004ab328, ref_data_004a9e58_004a9e58, ref_a_bset_r0x10_lx1_004af708 };
static uint8_t alignment_004b186c[4] CCM1Q_DATA_AT(004b186c) = {0};
static uint8_t record_bytes_004b1870[8] CCM1Q_DATA_AT(004b1870) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x47, 0x00, 0x00 };
static const void * link_addresses_004b1878[3] CCM1Q_DATA_AT(004b1878) = { ref_data_004ab328_004ab328, ref_data_004a9e60_004a9e60, ref_a_bset_r0x18_l_004af6f0 };
static uint8_t alignment_004b1884[4] CCM1Q_DATA_AT(004b1884) = {0};
static uint8_t record_bytes_004b1888[8] CCM1Q_DATA_AT(004b1888) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x47, 0x02, 0x00 };
static const void * link_addresses_004b1890[3] CCM1Q_DATA_AT(004b1890) = { ref_data_004a93b8_004a93b8, ref_data_004ab130_004ab130, ref_a_or_lrl_004af768 };
static uint8_t alignment_004b189c[4] CCM1Q_DATA_AT(004b189c) = {0};
static uint8_t record_bytes_004b18a0[8] CCM1Q_DATA_AT(004b18a0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x47, 0x02, 0x00 };
static const void * link_addresses_004b18a8[3] CCM1Q_DATA_AT(004b18a8) = { ref_data_004ab318_004ab318, ref_data_004a93b8_004a93b8, ref_a_or_lrl_004af768 };
static uint8_t alignment_004b18b4[4] CCM1Q_DATA_AT(004b18b4) = {0};
static uint8_t record_bytes_004b18b8[8] CCM1Q_DATA_AT(004b18b8) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x47, 0x02, 0x09 };
static const void * link_addresses_004b18c0[3] CCM1Q_DATA_AT(004b18c0) = { ref_data_004ab318_004ab318, ref_data_004a9d60_004a9d60, ref_a_imoveq_lr1_zor_l1_004af778 };
static uint8_t alignment_004b18cc[4] CCM1Q_DATA_AT(004b18cc) = {0};
static uint8_t record_bytes_004b18d0[8] CCM1Q_DATA_AT(004b18d0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x47, 0x02, 0x00 };
static const void * link_addresses_004b18d8[3] CCM1Q_DATA_AT(004b18d8) = { ref_data_004ab240_004ab240, ref_data_004aac38_004aac38, ref_a_or_lrl_004af768 };
static uint8_t alignment_004b18e4[4] CCM1Q_DATA_AT(004b18e4) = {0};
static const void * link_addresses_004b18e8[5] CCM1Q_DATA_AT(004b18e8) = {
    ref_data_004b1720_004b1720, ref_data_004b1738_004b1738, ref_data_004b1750_004b1750,
    ref_data_004b1768_004b1768, ref_data_004b1780_004b1780,
};
static const void * link_address_004b18fc CCM1Q_DATA_AT(004b18fc) = ref_data_004b1798_004b1798;
static const void * link_addresses_004b1900[5] CCM1Q_DATA_AT(004b1900) = {
    ref_data_004b17b0_004b17b0, ref_data_004b17c8_004b17c8, ref_data_004b17e0_004b17e0,
    ref_data_004b17f8_004b17f8, ref_data_004b1810_004b1810,
};
static const void * link_address_004b1914 CCM1Q_DATA_AT(004b1914) = ref_data_004b1828_004b1828;
static const void * link_address_004b1918 CCM1Q_DATA_AT(004b1918) = ref_data_004b1840_004b1840;
static const void * link_address_004b191c CCM1Q_DATA_AT(004b191c) = ref_data_004b1858_004b1858;
static const void * link_addresses_004b1920[5] CCM1Q_DATA_AT(004b1920) = {
    ref_data_004b1870_004b1870, ref_data_004b1888_004b1888, ref_data_004b18a0_004b18a0,
    ref_data_004b18b8_004b18b8, ref_data_004b18d0_004b18d0,
};
static uint8_t alignment_004b1934[4] CCM1Q_DATA_AT(004b1934) = {0};
static uint8_t record_bytes_004b1938[8] CCM1Q_DATA_AT(004b1938) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x46, 0x00, 0x00 };
static const void * link_addresses_004b1940[3] CCM1Q_DATA_AT(004b1940) = { ref_data_004ab190_004ab190, ref_data_004a9e20_004a9e20, ref_a_bchg_rl_004af798 };
static uint8_t alignment_004b194c[4] CCM1Q_DATA_AT(004b194c) = {0};
static uint8_t record_bytes_004b1950[8] CCM1Q_DATA_AT(004b1950) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x46, 0x02, 0x00 };
static const void * link_addresses_004b1958[3] CCM1Q_DATA_AT(004b1958) = { ref_data_004ab190_004ab190, ref_data_004a92f8_004a92f8, ref_a_eor_brl_004af820 };
static uint8_t alignment_004b1964[4] CCM1Q_DATA_AT(004b1964) = {0};
static uint8_t record_bytes_004b1968[8] CCM1Q_DATA_AT(004b1968) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x46, 0x02, 0x00 };
static const void * link_addresses_004b1970[3] CCM1Q_DATA_AT(004b1970) = { ref_data_004ab190_004ab190, ref_data_004aac20_004aac20, ref_a_eor_brl_004af820 };
static uint8_t alignment_004b197c[4] CCM1Q_DATA_AT(004b197c) = {0};
static uint8_t record_bytes_004b1980[8] CCM1Q_DATA_AT(004b1980) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x46, 0x00, 0x00 };
static const void * link_addresses_004b1988[3] CCM1Q_DATA_AT(004b1988) = { ref_data_004a9358_004a9358, ref_data_004a9e28_004a9e28, ref_a_bchg_rl_004af798 };
static uint8_t alignment_004b1994[4] CCM1Q_DATA_AT(004b1994) = {0};
static uint8_t record_bytes_004b1998[8] CCM1Q_DATA_AT(004b1998) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x46, 0x00, 0x00 };
static const void * link_addresses_004b19a0[3] CCM1Q_DATA_AT(004b19a0) = { ref_data_004ab2d0_004ab2d0, ref_data_004a9e30_004a9e30, ref_a_bchg_rlx1_004af7b8 };
static uint8_t alignment_004b19ac[4] CCM1Q_DATA_AT(004b19ac) = {0};
static uint8_t record_bytes_004b19b0[8] CCM1Q_DATA_AT(004b19b0) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x46, 0x00, 0x00 };
static const void * link_addresses_004b19b8[3] CCM1Q_DATA_AT(004b19b8) = { ref_data_004ab2d0_004ab2d0, ref_data_004a9e38_004a9e38, ref_a_bchg_r8_l_004af7a8 };
static uint8_t alignment_004b19c4[4] CCM1Q_DATA_AT(004b19c4) = {0};
static uint8_t record_bytes_004b19c8[8] CCM1Q_DATA_AT(004b19c8) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x46, 0x02, 0x00 };
static const void * link_addresses_004b19d0[3] CCM1Q_DATA_AT(004b19d0) = { ref_data_004ab1e8_004ab1e8, ref_data_004a9358_004a9358, ref_a_eor_wrl_004af830 };
static uint8_t alignment_004b19dc[4] CCM1Q_DATA_AT(004b19dc) = {0};
static uint8_t record_bytes_004b19e0[8] CCM1Q_DATA_AT(004b19e0) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x46, 0x02, 0x00 };
static const void * link_addresses_004b19e8[3] CCM1Q_DATA_AT(004b19e8) = { ref_data_004ab1e8_004ab1e8, ref_data_004aac28_004aac28, ref_a_eor_wrl_004af830 };
static uint8_t alignment_004b19f4[4] CCM1Q_DATA_AT(004b19f4) = {0};
static uint8_t record_bytes_004b19f8[8] CCM1Q_DATA_AT(004b19f8) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x46, 0x00, 0x00 };
static const void * link_addresses_004b1a00[3] CCM1Q_DATA_AT(004b1a00) = { ref_data_004a93b8_004a93b8, ref_data_004a9e40_004a9e40, ref_a_bchg_rl_004af798 };
static uint8_t alignment_004b1a0c[4] CCM1Q_DATA_AT(004b1a0c) = {0};
static uint8_t record_bytes_004b1a10[8] CCM1Q_DATA_AT(004b1a10) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x46, 0x00, 0x00 };
static const void * link_addresses_004b1a18[3] CCM1Q_DATA_AT(004b1a18) = { ref_data_004ab328_004ab328, ref_data_004a9e48_004a9e48, ref_a_bchg_rlx3_004af810 };
static uint8_t alignment_004b1a24[4] CCM1Q_DATA_AT(004b1a24) = {0};
static uint8_t record_bytes_004b1a28[8] CCM1Q_DATA_AT(004b1a28) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x46, 0x00, 0x00 };
static const void * link_addresses_004b1a30[3] CCM1Q_DATA_AT(004b1a30) = { ref_data_004ab328_004ab328, ref_data_004a9e50_004a9e50, ref_a_bchg_r8_lx2_004af7f8 };
static uint8_t alignment_004b1a3c[4] CCM1Q_DATA_AT(004b1a3c) = {0};
static uint8_t record_bytes_004b1a40[8] CCM1Q_DATA_AT(004b1a40) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x46, 0x00, 0x00 };
static const void * link_addresses_004b1a48[3] CCM1Q_DATA_AT(004b1a48) = { ref_data_004ab328_004ab328, ref_data_004a9e58_004a9e58, ref_a_bchg_r0x10_lx1_004af7e0 };
static uint8_t alignment_004b1a54[4] CCM1Q_DATA_AT(004b1a54) = {0};
static uint8_t record_bytes_004b1a58[8] CCM1Q_DATA_AT(004b1a58) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x46, 0x00, 0x00 };
static const void * link_addresses_004b1a60[3] CCM1Q_DATA_AT(004b1a60) = { ref_data_004ab328_004ab328, ref_data_004a9e60_004a9e60, ref_a_bchg_r0x18_l_004af7c8 };
static uint8_t alignment_004b1a6c[4] CCM1Q_DATA_AT(004b1a6c) = {0};
static uint8_t record_bytes_004b1a70[8] CCM1Q_DATA_AT(004b1a70) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x46, 0x02, 0x00 };
static const void * link_addresses_004b1a78[3] CCM1Q_DATA_AT(004b1a78) = { ref_data_004ab240_004ab240, ref_data_004a93b8_004a93b8, ref_a_eor_lrl_004af840 };
static uint8_t alignment_004b1a84[4] CCM1Q_DATA_AT(004b1a84) = {0};
static uint8_t record_bytes_004b1a88[8] CCM1Q_DATA_AT(004b1a88) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x46, 0x02, 0x09 };
static const void * link_addresses_004b1a90[3] CCM1Q_DATA_AT(004b1a90) = { ref_data_004ab240_004ab240, ref_data_004a9d60_004a9d60, ref_a_imoveq_lr1_zeor_l_004af850 };
static uint8_t alignment_004b1a9c[4] CCM1Q_DATA_AT(004b1a9c) = {0};
static uint8_t record_bytes_004b1aa0[8] CCM1Q_DATA_AT(004b1aa0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x46, 0x02, 0x00 };
static const void * link_addresses_004b1aa8[3] CCM1Q_DATA_AT(004b1aa8) = { ref_data_004ab240_004ab240, ref_data_004aac38_004aac38, ref_a_eor_lrl_004af840 };
static uint8_t alignment_004b1ab4[4] CCM1Q_DATA_AT(004b1ab4) = {0};
static const void * link_addresses_004b1ab8[4] CCM1Q_DATA_AT(004b1ab8) = {
    ref_data_004b1938_004b1938, ref_data_004b1950_004b1950, ref_data_004b1968_004b1968,
    ref_data_004b1980_004b1980,
};
static const void * link_address_004b1ac8 CCM1Q_DATA_AT(004b1ac8) = ref_data_004b1998_004b1998;
static const void * link_addresses_004b1acc[4] CCM1Q_DATA_AT(004b1acc) = {
    ref_data_004b19b0_004b19b0, ref_data_004b19c8_004b19c8, ref_data_004b19e0_004b19e0,
    ref_data_004b19f8_004b19f8,
};
static const void * link_address_004b1adc CCM1Q_DATA_AT(004b1adc) = ref_data_004b1a10_004b1a10;
static const void * link_address_004b1ae0 CCM1Q_DATA_AT(004b1ae0) = ref_data_004b1a28_004b1a28;
static const void * link_address_004b1ae4 CCM1Q_DATA_AT(004b1ae4) = ref_data_004b1a40_004b1a40;
static const void * link_addresses_004b1ae8[4] CCM1Q_DATA_AT(004b1ae8) = {
    ref_data_004b1a58_004b1a58, ref_data_004b1a70_004b1a70, ref_data_004b1a88_004b1a88,
    ref_data_004b1aa0_004b1aa0,
};
static uint8_t alignment_004b1af8[8] CCM1Q_DATA_AT(004b1af8) = {0};
static uint8_t record_bytes_004b1b00[8] CCM1Q_DATA_AT(004b1b00) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x1c, 0x02, 0x00 };
static const void * link_address_004b1b08 CCM1Q_DATA_AT(004b1b08) = ref_data_004ab190_004ab190;
static uint8_t alignment_004b1b0c[4] CCM1Q_DATA_AT(004b1b0c) = {0};
static const void * link_address_004b1b10 CCM1Q_DATA_AT(004b1b10) = ref_a_neg_bl_004af878;
static uint8_t alignment_004b1b14[4] CCM1Q_DATA_AT(004b1b14) = {0};
static uint8_t record_bytes_004b1b18[8] CCM1Q_DATA_AT(004b1b18) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x1c, 0x02, 0x00 };
static const void * link_address_004b1b20 CCM1Q_DATA_AT(004b1b20) = ref_data_004ab1e8_004ab1e8;
static uint8_t alignment_004b1b24[4] CCM1Q_DATA_AT(004b1b24) = {0};
static const void * link_address_004b1b28 CCM1Q_DATA_AT(004b1b28) = ref_a_neg_wl_004af888;
static uint8_t alignment_004b1b2c[4] CCM1Q_DATA_AT(004b1b2c) = {0};
static uint8_t record_bytes_004b1b30[8] CCM1Q_DATA_AT(004b1b30) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x1c, 0x02, 0x00 };
static const void * link_address_004b1b38 CCM1Q_DATA_AT(004b1b38) = ref_data_004ab240_004ab240;
static uint8_t alignment_004b1b3c[4] CCM1Q_DATA_AT(004b1b3c) = {0};
static const void * link_address_004b1b40 CCM1Q_DATA_AT(004b1b40) = ref_a_neg_ll_004af898;
static uint8_t alignment_004b1b44[4] CCM1Q_DATA_AT(004b1b44) = {0};
static uint8_t record_bytes_004b1b48[8] CCM1Q_DATA_AT(004b1b48) = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x1c, 0x00, 0x00 };
static const void * link_address_004b1b50 CCM1Q_DATA_AT(004b1b50) = ref_data_004aafd8_004aafd8;
static uint8_t alignment_004b1b54[4] CCM1Q_DATA_AT(004b1b54) = {0};
static const void * link_address_004b1b58 CCM1Q_DATA_AT(004b1b58) = ref_a_eori_w0x8000_l_004af8c0;
static uint8_t alignment_004b1b5c[4] CCM1Q_DATA_AT(004b1b5c) = {0};
static uint8_t record_bytes_004b1b60[8] CCM1Q_DATA_AT(004b1b60) = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x1c, 0x00, 0x00 };
static const void * link_address_004b1b68 CCM1Q_DATA_AT(004b1b68) = ref_data_004aafc8_004aafc8;
static uint8_t alignment_004b1b6c[4] CCM1Q_DATA_AT(004b1b6c) = {0};
static const void * link_address_004b1b70 CCM1Q_DATA_AT(004b1b70) = ref_a_eori_l0x8000000_004af8a8;
static uint8_t record_bytes_004b1b74[12] CCM1Q_DATA_AT(004b1b74) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x1c, 0x00, 0x00 };
static const void * link_address_004b1b80 CCM1Q_DATA_AT(004b1b80) = ref_data_004aafe0_004aafe0;
static uint8_t alignment_004b1b84[4] CCM1Q_DATA_AT(004b1b84) = {0};
static const void * link_address_004b1b88 CCM1Q_DATA_AT(004b1b88) = ref_a_eori_w0x8000_l_004af8c0;
static uint8_t alignment_004b1b8c[4] CCM1Q_DATA_AT(004b1b8c) = {0};
static const void * neg_in_place_rules[3] CCM1Q_DATA_AT(004b1b90) = { ref_data_004b1b00_004b1b00, ref_data_004b1b18_004b1b18, ref_data_004b1b30_004b1b30 };
static const void * neg_in_place_rules_3 CCM1Q_DATA_AT(004b1b9c) = ref_data_004b1b48_004b1b48;
static const void * neg_in_place_rules_4[2] CCM1Q_DATA_AT(004b1ba0) = { ref_data_004b1b60_004b1b60, ref_data_004b1b78_004b1b78 };
static uint8_t alignment_004b1ba8[8] CCM1Q_DATA_AT(004b1ba8) = {0};
static uint8_t fneg_x_neg_in_place_rule[8] CCM1Q_DATA_AT(004b1bb0) = { 0x00, 0x03, 0x00, 0x00, 0x00, 0x1c, 0x0e, 0x00 };
static const void * link_addresses_004b1bb8[3] CCM1Q_DATA_AT(004b1bb8) = { ref_data_004a9288_004a9288, ref_data_004a9288_004a9288, ref_a_fneg_xl_004af8d8 };
static uint8_t alignment_004b1bc4[4] CCM1Q_DATA_AT(004b1bc4) = {0};
static uint8_t record_bytes_004b1bc8[8] CCM1Q_DATA_AT(004b1bc8) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x1d, 0x02, 0x00 };
static const void * link_address_004b1bd0 CCM1Q_DATA_AT(004b1bd0) = ref_data_004ab190_004ab190;
static uint8_t alignment_004b1bd4[4] CCM1Q_DATA_AT(004b1bd4) = {0};
static const void * link_address_004b1bd8 CCM1Q_DATA_AT(004b1bd8) = ref_a_not_bl_004af8e8;
static uint8_t alignment_004b1bdc[4] CCM1Q_DATA_AT(004b1bdc) = {0};
static uint8_t record_bytes_004b1be0[8] CCM1Q_DATA_AT(004b1be0) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x1d, 0x02, 0x00 };
static const void * link_address_004b1be8 CCM1Q_DATA_AT(004b1be8) = ref_data_004ab1e8_004ab1e8;
static uint8_t alignment_004b1bec[4] CCM1Q_DATA_AT(004b1bec) = {0};
static const void * link_address_004b1bf0 CCM1Q_DATA_AT(004b1bf0) = ref_a_not_wl_004af8f8;
static uint8_t alignment_004b1bf4[4] CCM1Q_DATA_AT(004b1bf4) = {0};
static uint8_t record_bytes_004b1bf8[8] CCM1Q_DATA_AT(004b1bf8) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x1d, 0x02, 0x00 };
static const void * link_address_004b1c00 CCM1Q_DATA_AT(004b1c00) = ref_data_004ab240_004ab240;
static uint8_t alignment_004b1c04[4] CCM1Q_DATA_AT(004b1c04) = {0};
static const void * link_address_004b1c08 CCM1Q_DATA_AT(004b1c08) = ref_a_not_ll_004af908;
static uint8_t alignment_004b1c0c[4] CCM1Q_DATA_AT(004b1c0c) = {0};
static const void * link_addresses_004b1c10[3] CCM1Q_DATA_AT(004b1c10) = { ref_data_004b1bc8_004b1bc8, ref_data_004b1be0_004b1be0, ref_data_004b1bf8_004b1bf8 };
static uint8_t alignment_004b1c1c[4] CCM1Q_DATA_AT(004b1c1c) = {0};
static uint8_t record_bytes_004b1c20[8] CCM1Q_DATA_AT(004b1c20) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x1e, 0x00, 0x00 };
static const void * link_address_004b1c28 CCM1Q_DATA_AT(004b1c28) = ref_data_004aaf70_004aaf70;
static uint8_t alignment_004b1c2c[4] CCM1Q_DATA_AT(004b1c2c) = {0};
static const void * link_address_004b1c30 CCM1Q_DATA_AT(004b1c30) = ref_data_004a8d78_004a8d78;
static uint8_t alignment_004b1c34[4] CCM1Q_DATA_AT(004b1c34) = {0};
static uint8_t record_bytes_004b1c38[8] CCM1Q_DATA_AT(004b1c38) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x1e, 0x00, 0x00 };
static const void * link_address_004b1c40 CCM1Q_DATA_AT(004b1c40) = ref_data_004a9358_004a9358;
static uint8_t alignment_004b1c44[4] CCM1Q_DATA_AT(004b1c44) = {0};
static const void * link_address_004b1c48 CCM1Q_DATA_AT(004b1c48) = ref_data_004a8d78_004a8d78;
static uint8_t alignment_004b1c4c[4] CCM1Q_DATA_AT(004b1c4c) = {0};
static uint8_t record_bytes_004b1c50[8] CCM1Q_DATA_AT(004b1c50) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x1e, 0x00, 0x00 };
static const void * link_address_004b1c58 CCM1Q_DATA_AT(004b1c58) = ref_data_004a93b8_004a93b8;
static uint8_t alignment_004b1c5c[4] CCM1Q_DATA_AT(004b1c5c) = {0};
static const void * link_address_004b1c60 CCM1Q_DATA_AT(004b1c60) = ref_data_004a8d78_004a8d78;
static uint8_t alignment_004b1c64[4] CCM1Q_DATA_AT(004b1c64) = {0};
static uint8_t record_bytes_004b1c68[8] CCM1Q_DATA_AT(004b1c68) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x1e, 0x02, 0x00 };
static const void * link_address_004b1c70 CCM1Q_DATA_AT(004b1c70) = ref_data_004a9300_004a9300;
static uint8_t alignment_004b1c74[4] CCM1Q_DATA_AT(004b1c74) = {0};
static const void * link_address_004b1c78 CCM1Q_DATA_AT(004b1c78) = ref_a_ext_wl_004af918;
static uint8_t alignment_004b1c7c[4] CCM1Q_DATA_AT(004b1c7c) = {0};
static uint8_t record_bytes_004b1c80[8] CCM1Q_DATA_AT(004b1c80) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x1e, 0x02, 0x00 };
static const void * link_address_004b1c88 CCM1Q_DATA_AT(004b1c88) = ref_data_004a9308_004a9308;
static uint8_t alignment_004b1c8c[4] CCM1Q_DATA_AT(004b1c8c) = {0};
static const void * link_address_004b1c90 CCM1Q_DATA_AT(004b1c90) = ref_a_and_w0xff_l_004af950;
static uint8_t alignment_004b1c94[4] CCM1Q_DATA_AT(004b1c94) = {0};
static uint8_t record_bytes_004b1c98[8] CCM1Q_DATA_AT(004b1c98) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x1e, 0x00, 0x00 };
static const void * link_address_004b1ca0 CCM1Q_DATA_AT(004b1ca0) = ref_data_004aaf88_004aaf88;
static uint8_t alignment_004b1ca4[4] CCM1Q_DATA_AT(004b1ca4) = {0};
static const void * link_address_004b1ca8 CCM1Q_DATA_AT(004b1ca8) = ref_data_004a8d78_004a8d78;
static uint8_t alignment_004b1cac[4] CCM1Q_DATA_AT(004b1cac) = {0};
static uint8_t record_bytes_004b1cb0[8] CCM1Q_DATA_AT(004b1cb0) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x1e, 0x00, 0x00 };
static const void * link_address_004b1cb8 CCM1Q_DATA_AT(004b1cb8) = ref_data_004a9608_004a9608;
static uint8_t alignment_004b1cbc[4] CCM1Q_DATA_AT(004b1cbc) = {0};
static const void * link_address_004b1cc0 CCM1Q_DATA_AT(004b1cc0) = ref_data_004a8d78_004a8d78;
static uint8_t alignment_004b1cc4[4] CCM1Q_DATA_AT(004b1cc4) = {0};
static uint8_t record_bytes_004b1cc8[8] CCM1Q_DATA_AT(004b1cc8) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x1e, 0x02, 0x00 };
static const void * link_address_004b1cd0 CCM1Q_DATA_AT(004b1cd0) = ref_data_004a9300_004a9300;
static uint8_t alignment_004b1cd4[4] CCM1Q_DATA_AT(004b1cd4) = {0};
static const void * link_address_004b1cd8 CCM1Q_DATA_AT(004b1cd8) = ref_a_ext_wlext_ll_004af928;
static uint8_t alignment_004b1cdc[4] CCM1Q_DATA_AT(004b1cdc) = {0};
static uint8_t record_bytes_004b1ce0[8] CCM1Q_DATA_AT(004b1ce0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x1e, 0x02, 0x00 };
static const void * link_address_004b1ce8 CCM1Q_DATA_AT(004b1ce8) = ref_data_004a9308_004a9308;
static uint8_t alignment_004b1cec[4] CCM1Q_DATA_AT(004b1cec) = {0};
static const void * link_address_004b1cf0 CCM1Q_DATA_AT(004b1cf0) = ref_a_and_l0xff_l_004af960;
static uint8_t alignment_004b1cf4[4] CCM1Q_DATA_AT(004b1cf4) = {0};
static uint8_t record_bytes_004b1cf8[8] CCM1Q_DATA_AT(004b1cf8) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x1e, 0x02, 0x00 };
static const void * link_address_004b1d00 CCM1Q_DATA_AT(004b1d00) = ref_data_004a9360_004a9360;
static uint8_t alignment_004b1d04[4] CCM1Q_DATA_AT(004b1d04) = {0};
static const void * link_address_004b1d08 CCM1Q_DATA_AT(004b1d08) = ref_a_ext_ll_004af970;
static uint8_t alignment_004b1d0c[4] CCM1Q_DATA_AT(004b1d0c) = {0};
static uint8_t record_bytes_004b1d10[8] CCM1Q_DATA_AT(004b1d10) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x1e, 0x02, 0x00 };
static const void * link_address_004b1d18 CCM1Q_DATA_AT(004b1d18) = ref_data_004a9368_004a9368;
static uint8_t alignment_004b1d1c[4] CCM1Q_DATA_AT(004b1d1c) = {0};
static const void * link_address_004b1d20 CCM1Q_DATA_AT(004b1d20) = ref_a_and_l0xffff_l_004af980;
static uint8_t alignment_004b1d24[4] CCM1Q_DATA_AT(004b1d24) = {0};
static uint8_t record_bytes_004b1d28[8] CCM1Q_DATA_AT(004b1d28) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x1e, 0x00, 0x00 };
static const void * link_address_004b1d30 CCM1Q_DATA_AT(004b1d30) = ref_data_004aafa8_004aafa8;
static uint8_t alignment_004b1d34[4] CCM1Q_DATA_AT(004b1d34) = {0};
static const void * link_address_004b1d38 CCM1Q_DATA_AT(004b1d38) = ref_data_004a8d78_004a8d78;
static uint8_t record_bytes_004b1d3c[12] CCM1Q_DATA_AT(004b1d3c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x1e, 0x00, 0x00 };
static const void * link_address_004b1d48 CCM1Q_DATA_AT(004b1d48) = ref_data_004aafc8_004aafc8;
static uint8_t alignment_004b1d4c[4] CCM1Q_DATA_AT(004b1d4c) = {0};
static const void * link_address_004b1d50 CCM1Q_DATA_AT(004b1d50) = ref_data_004a8d78_004a8d78;
static uint8_t record_bytes_004b1d54[12] CCM1Q_DATA_AT(004b1d54) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x1e, 0x00, 0x00 };
static const void * link_address_004b1d60 CCM1Q_DATA_AT(004b1d60) = ref_data_004aafe0_004aafe0;
static uint8_t alignment_004b1d64[4] CCM1Q_DATA_AT(004b1d64) = {0};
static const void * link_address_004b1d68 CCM1Q_DATA_AT(004b1d68) = ref_data_004a8d78_004a8d78;
static uint8_t alignment_004b1d6c[4] CCM1Q_DATA_AT(004b1d6c) = {0};
static const void * extend_in_place_rules[7] CCM1Q_DATA_AT(004b1d70) = {
    ref_data_004b1c20_004b1c20, ref_data_004b1c38_004b1c38, ref_data_004b1c50_004b1c50,
    ref_data_004b1c68_004b1c68, ref_data_004b1c80_004b1c80, ref_data_004b1c98_004b1c98,
    ref_data_004b1cb0_004b1cb0,
};
static const void * link_addresses_004b1d8c[7] CCM1Q_DATA_AT(004b1d8c) = {
    ref_data_004b1cc8_004b1cc8, ref_data_004b1ce0_004b1ce0, ref_data_004b1cf8_004b1cf8,
    ref_data_004b1d10_004b1d10, ref_data_004b1d28_004b1d28, ref_data_004b1d40_004b1d40,
    ref_data_004b1d58_004b1d58,
};
static uint32_t extend_in_place_rules_14 CCM1Q_DATA_AT(004b1da8) = 0;
static uint32_t extend_in_place_rules_15 CCM1Q_DATA_AT(004b1dac) = 0;
static uint8_t record_bytes_004b1db0[16] CCM1Q_DATA_AT(004b1db0) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0x08, 0x20, 0x00,
    0x00, 0x1e, 0x02, 0x00,
};
static const void * link_address_004b1dc0 CCM1Q_DATA_AT(004b1dc0) = ref_data_004a9300_004a9300;
static uint8_t alignment_004b1dc4[4] CCM1Q_DATA_AT(004b1dc4) = {0};
static const void * link_address_004b1dc8 CCM1Q_DATA_AT(004b1dc8) = ref_a_extb_ll_004af940;
static uint8_t alignment_004b1dcc[4] CCM1Q_DATA_AT(004b1dcc) = {0};
static uint8_t fpu_extend_in_place_double_rule[8] CCM1Q_DATA_AT(004b1dd0) = { 0x00, 0x02, 0x00, 0x00, 0x00, 0x1e, 0x00, 0x00 };
static const void * link_address_004b1dd8 CCM1Q_DATA_AT(004b1dd8) = ref_data_004a9648_004a9648;
static uint8_t alignment_004b1ddc[4] CCM1Q_DATA_AT(004b1ddc) = {0};
static const void * link_address_004b1de0 CCM1Q_DATA_AT(004b1de0) = ref_data_004a8d78_004a8d78;
static uint8_t alignment_004b1de4[4] CCM1Q_DATA_AT(004b1de4) = {0};
static uint8_t fpu_extend_in_place_float_rule[8] CCM1Q_DATA_AT(004b1de8) = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x1e, 0x00, 0x00 };
static const void * link_address_004b1df0 CCM1Q_DATA_AT(004b1df0) = ref_data_004a9650_004a9650;
static uint8_t alignment_004b1df4[4] CCM1Q_DATA_AT(004b1df4) = {0};
static const void * link_address_004b1df8 CCM1Q_DATA_AT(004b1df8) = ref_data_004a8d78_004a8d78;
static uint8_t alignment_004b1dfc[4] CCM1Q_DATA_AT(004b1dfc) = {0};
static uint8_t record_bytes_004b1e00[8] CCM1Q_DATA_AT(004b1e00) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x3a, 0x00, 0x00 };
static const void * link_addresses_004b1e08[3] CCM1Q_DATA_AT(004b1e08) = { ref_data_004a9300_004a9300, ref_data_004a9d20_004a9d20, ref_data_004a8d78_004a8d78 };
static uint8_t alignment_004b1e14[4] CCM1Q_DATA_AT(004b1e14) = {0};
static uint8_t record_bytes_004b1e18[8] CCM1Q_DATA_AT(004b1e18) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x3a, 0x00, 0x00 };
static const void * link_addresses_004b1e20[3] CCM1Q_DATA_AT(004b1e20) = { ref_data_004a9308_004a9308, ref_data_004a9d20_004a9d20, ref_data_004a8d78_004a8d78 };
static uint8_t alignment_004b1e2c[4] CCM1Q_DATA_AT(004b1e2c) = {0};
static uint8_t record_bytes_004b1e30[8] CCM1Q_DATA_AT(004b1e30) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x3a, 0x02, 0x00 };
static const void * link_addresses_004b1e38[3] CCM1Q_DATA_AT(004b1e38) = { ref_data_004a9300_004a9300, ref_data_004a9dd8_004a9dd8, ref_a_btst_lr1_lbeq_sgo_004af998 };
static uint8_t alignment_004b1e44[4] CCM1Q_DATA_AT(004b1e44) = {0};
static uint8_t record_bytes_004b1e48[8] CCM1Q_DATA_AT(004b1e48) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x3a, 0x02, 0x00 };
static const void * link_addresses_004b1e50[3] CCM1Q_DATA_AT(004b1e50) = { ref_data_004a9308_004a9308, ref_data_004a9dd8_004a9dd8, ref_a_and_b1_r1_l_004afaa0 };
static uint8_t alignment_004b1e5c[4] CCM1Q_DATA_AT(004b1e5c) = {0};
static uint8_t record_bytes_004b1e60[8] CCM1Q_DATA_AT(004b1e60) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x3a, 0x00, 0x00 };
static const void * link_addresses_004b1e68[3] CCM1Q_DATA_AT(004b1e68) = { ref_data_004a9360_004a9360, ref_data_004a9d28_004a9d28, ref_data_004a8d78_004a8d78 };
static uint8_t alignment_004b1e74[4] CCM1Q_DATA_AT(004b1e74) = {0};
static uint8_t record_bytes_004b1e78[8] CCM1Q_DATA_AT(004b1e78) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x3a, 0x00, 0x00 };
static const void * link_addresses_004b1e80[3] CCM1Q_DATA_AT(004b1e80) = { ref_data_004a9368_004a9368, ref_data_004a9d28_004a9d28, ref_data_004a8d78_004a8d78 };
static uint8_t alignment_004b1e8c[4] CCM1Q_DATA_AT(004b1e8c) = {0};
static uint8_t record_bytes_004b1e90[8] CCM1Q_DATA_AT(004b1e90) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x3a, 0x02, 0x00 };
static const void * link_addresses_004b1e98[3] CCM1Q_DATA_AT(004b1e98) = { ref_data_004a9360_004a9360, ref_data_004a9de8_004a9de8, ref_a_btst_lr1_lbeq_sgo_0_004af9f0 };
static uint8_t alignment_004b1ea4[4] CCM1Q_DATA_AT(004b1ea4) = {0};
static uint8_t record_bytes_004b1ea8[8] CCM1Q_DATA_AT(004b1ea8) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x3a, 0x02, 0x00 };
static const void * link_addresses_004b1eb0[3] CCM1Q_DATA_AT(004b1eb0) = { ref_data_004a9368_004a9368, ref_data_004a9de8_004a9de8, ref_a_and_w1_r1_l_004afab8 };
static uint8_t alignment_004b1ebc[4] CCM1Q_DATA_AT(004b1ebc) = {0};
static uint8_t record_bytes_004b1ec0[8] CCM1Q_DATA_AT(004b1ec0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x3a, 0x00, 0x00 };
static const void * link_addresses_004b1ec8[3] CCM1Q_DATA_AT(004b1ec8) = { ref_data_004a93c0_004a93c0, ref_data_004a9d30_004a9d30, ref_data_004a8d78_004a8d78 };
static uint8_t alignment_004b1ed4[4] CCM1Q_DATA_AT(004b1ed4) = {0};
static uint8_t record_bytes_004b1ed8[8] CCM1Q_DATA_AT(004b1ed8) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x3a, 0x00, 0x00 };
static const void * link_addresses_004b1ee0[3] CCM1Q_DATA_AT(004b1ee0) = { ref_data_004a93c8_004a93c8, ref_data_004a9d30_004a9d30, ref_data_004a8d78_004a8d78 };
static uint8_t alignment_004b1eec[4] CCM1Q_DATA_AT(004b1eec) = {0};
static uint8_t record_bytes_004b1ef0[8] CCM1Q_DATA_AT(004b1ef0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x3a, 0x02, 0x00 };
static const void * link_addresses_004b1ef8[3] CCM1Q_DATA_AT(004b1ef8) = { ref_data_004a93c0_004a93c0, ref_data_004a9df0_004a9df0, ref_a_btst_lr1_lbeq_sgo_1_004afa48 };
static uint8_t alignment_004b1f04[4] CCM1Q_DATA_AT(004b1f04) = {0};
static uint8_t record_bytes_004b1f08[8] CCM1Q_DATA_AT(004b1f08) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x3a, 0x02, 0x00 };
static const void * link_addresses_004b1f10[3] CCM1Q_DATA_AT(004b1f10) = { ref_data_004a93c8_004a93c8, ref_data_004a9df0_004a9df0, ref_a_and_l1_r1_l_004afad0 };
static uint8_t alignment_004b1f1c[4] CCM1Q_DATA_AT(004b1f1c) = {0};
static const void * link_addresses_004b1f20[12] CCM1Q_DATA_AT(004b1f20) = {
    ref_data_004b1e00_004b1e00, ref_data_004b1e18_004b1e18, ref_data_004b1e30_004b1e30,
    ref_data_004b1e48_004b1e48, ref_data_004b1e60_004b1e60, ref_data_004b1e78_004b1e78,
    ref_data_004b1e90_004b1e90, ref_data_004b1ea8_004b1ea8, ref_data_004b1ec0_004b1ec0,
    ref_data_004b1ed8_004b1ed8, ref_data_004b1ef0_004b1ef0, ref_data_004b1f08_004b1f08,
};
static uint8_t record_bytes_004b1f50[16] CCM1Q_DATA_AT(004b1f50) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x0f, 0x38, 0x00,
    0x11, 0x1f, 0x00, 0x07,
};
static const void * link_address_004b1f60 CCM1Q_DATA_AT(004b1f60) = ref_data_004aac78_004aac78;
static uint8_t alignment_004b1f64[4] CCM1Q_DATA_AT(004b1f64) = {0};
static const void * link_address_004b1f68 CCM1Q_DATA_AT(004b1f68) = ref_a_xly_004afae8;
static uint8_t alignment_004b1f6c[4] CCM1Q_DATA_AT(004b1f6c) = {0};
static uint8_t record_bytes_004b1f70[8] CCM1Q_DATA_AT(004b1f70) = { 0xfe, 0x0f, 0x38, 0x00, 0x11, 0x1f, 0x00, 0x00 };
static const void * link_address_004b1f78 CCM1Q_DATA_AT(004b1f78) = ref_data_004ab330_004ab330;
static uint8_t alignment_004b1f7c[4] CCM1Q_DATA_AT(004b1f7c) = {0};
static const void * link_address_004b1f80 CCM1Q_DATA_AT(004b1f80) = ref_a_jsr_l_004afaf0;
static uint8_t alignment_004b1f84[4] CCM1Q_DATA_AT(004b1f84) = {0};
static const void * link_addresses_004b1f88[2] CCM1Q_DATA_AT(004b1f88) = { ref_data_004b1f58_004b1f58, ref_data_004b1f70_004b1f70 };
static uint8_t record_bytes_004b1f90[16] CCM1Q_DATA_AT(004b1f90) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x0f, 0x38, 0x00,
    0x11, 0x3b, 0x00, 0x07,
};
static const void * link_addresses_004b1fa0[3] CCM1Q_DATA_AT(004b1fa0) = { ref_data_004aac78_004aac78, ref_result_rule_override_004a9658, ref_a_xly_004afae8 };
static uint8_t alignment_004b1fac[4] CCM1Q_DATA_AT(004b1fac) = {0};
static uint8_t record_bytes_004b1fb0[8] CCM1Q_DATA_AT(004b1fb0) = { 0xfe, 0x0f, 0x38, 0x00, 0x11, 0x3b, 0x00, 0x00 };
static const void * link_addresses_004b1fb8[3] CCM1Q_DATA_AT(004b1fb8) = { ref_data_004ab330_004ab330, ref_result_rule_override_004a9658, ref_a_jsr_l_004afaf0 };
static uint8_t alignment_004b1fc4[4] CCM1Q_DATA_AT(004b1fc4) = {0};
static const void * link_addresses_004b1fc8[2] CCM1Q_DATA_AT(004b1fc8) = { ref_data_004b1f98_004b1f98, ref_data_004b1fb0_004b1fb0 };
static uint8_t record_bytes_004b1fd0[16] CCM1Q_DATA_AT(004b1fd0) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x0f, 0x38, 0x00,
    0x00, 0x21, 0x00, 0x00,
};
static const void * link_address_004b1fe0 CCM1Q_DATA_AT(004b1fe0) = ref_data_004aaf70_004aaf70;
static uint8_t alignment_004b1fe4[4] CCM1Q_DATA_AT(004b1fe4) = {0};
static const void * link_address_004b1fe8 CCM1Q_DATA_AT(004b1fe8) = ref_a_move_bla7_004afaf8;
static uint8_t alignment_004b1fec[4] CCM1Q_DATA_AT(004b1fec) = {0};
static uint8_t record_bytes_004b1ff0[8] CCM1Q_DATA_AT(004b1ff0) = { 0xfe, 0x0f, 0x38, 0x00, 0x00, 0x21, 0x00, 0x00 };
static const void * link_address_004b1ff8 CCM1Q_DATA_AT(004b1ff8) = ref_data_004aaf88_004aaf88;
static uint8_t alignment_004b1ffc[4] CCM1Q_DATA_AT(004b1ffc) = {0};
static const void * link_address_004b2000 CCM1Q_DATA_AT(004b2000) = ref_a_move_wla7_004afb10;
static uint8_t alignment_004b2004[4] CCM1Q_DATA_AT(004b2004) = {0};
static uint8_t record_bytes_004b2008[8] CCM1Q_DATA_AT(004b2008) = { 0xfe, 0x0f, 0x38, 0x00, 0x00, 0x21, 0x00, 0x00 };
static const void * link_address_004b2010 CCM1Q_DATA_AT(004b2010) = ref_data_004a9cf0_004a9cf0;
static uint8_t alignment_004b2014[4] CCM1Q_DATA_AT(004b2014) = {0};
static const void * link_address_004b2018 CCM1Q_DATA_AT(004b2018) = ref_a_clr_la7_004afc60;
static uint8_t alignment_004b201c[4] CCM1Q_DATA_AT(004b201c) = {0};
static uint8_t record_bytes_004b2020[8] CCM1Q_DATA_AT(004b2020) = { 0xfe, 0x0f, 0x38, 0x00, 0x00, 0x21, 0x00, 0x00 };
static const void * link_address_004b2028 CCM1Q_DATA_AT(004b2028) = ref_data_004ab3d0_004ab3d0;
static uint8_t alignment_004b202c[4] CCM1Q_DATA_AT(004b202c) = {0};
static const void * link_address_004b2030 CCM1Q_DATA_AT(004b2030) = ref_a_pea_l_004afc70;
static uint8_t alignment_004b2034[4] CCM1Q_DATA_AT(004b2034) = {0};
static uint8_t record_bytes_004b2038[8] CCM1Q_DATA_AT(004b2038) = { 0xfe, 0x0f, 0x38, 0x00, 0x00, 0x21, 0x00, 0x00 };
static const void * link_address_004b2040 CCM1Q_DATA_AT(004b2040) = ref_data_004aafa8_004aafa8;
static uint8_t alignment_004b2044[4] CCM1Q_DATA_AT(004b2044) = {0};
static const void * link_address_004b2048 CCM1Q_DATA_AT(004b2048) = ref_a_move_lla7_004afb28;
static uint8_t alignment_004b204c[4] CCM1Q_DATA_AT(004b204c) = {0};
static uint8_t record_bytes_004b2050[8] CCM1Q_DATA_AT(004b2050) = { 0xfe, 0x0f, 0x38, 0x00, 0x00, 0x21, 0x00, 0x00 };
static const void * link_address_004b2058 CCM1Q_DATA_AT(004b2058) = ref_data_004a9e10_004a9e10;
static uint8_t alignment_004b205c[4] CCM1Q_DATA_AT(004b205c) = {0};
static const void * link_address_004b2060 CCM1Q_DATA_AT(004b2060) = ref_a_move_lla7_0_004afb40;
static uint8_t record_bytes_004b2064[12] CCM1Q_DATA_AT(004b2064) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00 };
static const void * link_address_004b2070 CCM1Q_DATA_AT(004b2070) = ref_data_004aafc8_004aafc8;
static uint8_t alignment_004b2074[4] CCM1Q_DATA_AT(004b2074) = {0};
static const void * link_address_004b2078 CCM1Q_DATA_AT(004b2078) = ref_data_004b2474_004b2474;
static uint8_t alignment_004b207c[4] CCM1Q_DATA_AT(004b207c) = {0};
static const void * link_address_004b2080 CCM1Q_DATA_AT(004b2080) = ref_data_004b2068_004b2068;
static uint8_t alignment_004b2084[4] CCM1Q_DATA_AT(004b2084) = {0};
static uint8_t record_bytes_004b2088[8] CCM1Q_DATA_AT(004b2088) = { 0xfe, 0x0f, 0x38, 0x00, 0x00, 0x21, 0x00, 0x00 };
static const void * link_address_004b2090 CCM1Q_DATA_AT(004b2090) = ref_data_004b2080_004b2080;
static uint8_t alignment_004b2094[4] CCM1Q_DATA_AT(004b2094) = {0};
static const void * link_address_004b2098 CCM1Q_DATA_AT(004b2098) = ref_a_move_lla7_eori_b0_004afb98;
static uint8_t alignment_004b209c[4] CCM1Q_DATA_AT(004b209c) = {0};
static uint8_t record_bytes_004b20a0[8] CCM1Q_DATA_AT(004b20a0) = { 0xfe, 0x0f, 0x38, 0x00, 0x00, 0x21, 0x00, 0x00 };
static const void * link_address_004b20a8 CCM1Q_DATA_AT(004b20a8) = ref_data_004aafc8_004aafc8;
static uint8_t alignment_004b20ac[4] CCM1Q_DATA_AT(004b20ac) = {0};
static const void * link_address_004b20b0 CCM1Q_DATA_AT(004b20b0) = ref_a_move_lla7_1_004afb80;
static uint8_t alignment_004b20b4[4] CCM1Q_DATA_AT(004b20b4) = {0};
static uint8_t record_bytes_004b20b8[8] CCM1Q_DATA_AT(004b20b8) = { 0xfe, 0x0f, 0x38, 0x00, 0x00, 0x21, 0x00, 0x00 };
static const void * link_address_004b20c0 CCM1Q_DATA_AT(004b20c0) = ref_data_004a9e18_004a9e18;
static uint8_t alignment_004b20c4[4] CCM1Q_DATA_AT(004b20c4) = {0};
static const void * link_address_004b20c8 CCM1Q_DATA_AT(004b20c8) = ref_a_move_ll2_a7_move_l_004afb58;
static uint8_t record_bytes_004b20cc[12] CCM1Q_DATA_AT(004b20cc) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00 };
static const void * link_address_004b20d8 CCM1Q_DATA_AT(004b20d8) = ref_data_004aafe0_004aafe0;
static uint8_t alignment_004b20dc[4] CCM1Q_DATA_AT(004b20dc) = {0};
static const void * link_address_004b20e0 CCM1Q_DATA_AT(004b20e0) = ref_data_004b2478_004b2478;
static uint8_t alignment_004b20e4[4] CCM1Q_DATA_AT(004b20e4) = {0};
static const void * link_address_004b20e8 CCM1Q_DATA_AT(004b20e8) = ref_data_004b20d0_004b20d0;
static uint8_t alignment_004b20ec[4] CCM1Q_DATA_AT(004b20ec) = {0};
static uint8_t record_bytes_004b20f0[8] CCM1Q_DATA_AT(004b20f0) = { 0xfe, 0x0f, 0x38, 0x00, 0x00, 0x21, 0x00, 0x00 };
static const void * link_address_004b20f8 CCM1Q_DATA_AT(004b20f8) = ref_data_004b20e8_004b20e8;
static uint8_t alignment_004b20fc[4] CCM1Q_DATA_AT(004b20fc) = {0};
static const void * link_address_004b2100 CCM1Q_DATA_AT(004b2100) = ref_a_move_llx4_a7_move_004afbf0;
static uint8_t alignment_004b2104[4] CCM1Q_DATA_AT(004b2104) = {0};
static uint8_t record_bytes_004b2108[8] CCM1Q_DATA_AT(004b2108) = { 0xfe, 0x0f, 0x38, 0x00, 0x00, 0x21, 0x00, 0x00 };
static const void * link_address_004b2110 CCM1Q_DATA_AT(004b2110) = ref_data_004aafe0_004aafe0;
static uint8_t alignment_004b2114[4] CCM1Q_DATA_AT(004b2114) = {0};
static const void * link_address_004b2118 CCM1Q_DATA_AT(004b2118) = ref_a_move_llx4_a7_move_0_004afbc0;
static uint8_t record_bytes_004b211c[12] CCM1Q_DATA_AT(004b211c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x01, 0x21, 0x00, 0x00 };
static const void * link_address_004b2128 CCM1Q_DATA_AT(004b2128) = ref_data_004ab338_004ab338;
static uint8_t alignment_004b212c[4] CCM1Q_DATA_AT(004b212c) = {0};
static const void * link_address_004b2130 CCM1Q_DATA_AT(004b2130) = ref_a_sub_lma7_move_blx_004afc78;
static uint8_t record_bytes_004b2134[12] CCM1Q_DATA_AT(004b2134) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x02, 0x21, 0x00, 0x00 };
static const void * link_address_004b2140 CCM1Q_DATA_AT(004b2140) = ref_data_004ab340_004ab340;
static uint8_t alignment_004b2144[4] CCM1Q_DATA_AT(004b2144) = {0};
static const void * link_address_004b2148 CCM1Q_DATA_AT(004b2148) = ref_a_sub_lma7_move_blx_0_004afcc8;
static uint8_t record_bytes_004b214c[12] CCM1Q_DATA_AT(004b214c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x03, 0x21, 0x00, 0x00 };
static const void * link_address_004b2158 CCM1Q_DATA_AT(004b2158) = ref_data_004ab340_004ab340;
static uint8_t alignment_004b215c[4] CCM1Q_DATA_AT(004b215c) = {0};
static const void * link_address_004b2160 CCM1Q_DATA_AT(004b2160) = ref_a_sub_l4_a7_move_blx_004afd08;
static uint8_t record_bytes_004b2164[12] CCM1Q_DATA_AT(004b2164) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x04, 0x21, 0x00, 0x00 };
static const void * link_address_004b2170 CCM1Q_DATA_AT(004b2170) = ref_data_004ab340_004ab340;
static uint8_t alignment_004b2174[4] CCM1Q_DATA_AT(004b2174) = {0};
static const void * link_address_004b2178 CCM1Q_DATA_AT(004b2178) = ref_a_sub_l4_a7_move_blx_0_004afd60;
static uint8_t record_bytes_004b217c[12] CCM1Q_DATA_AT(004b217c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x05, 0x21, 0x00, 0x02 };
static const void * link_address_004b2188 CCM1Q_DATA_AT(004b2188) = ref_data_004aac70_004aac70;
static uint8_t alignment_004b218c[4] CCM1Q_DATA_AT(004b218c) = {0};
static const void * link_address_004b2190 CCM1Q_DATA_AT(004b2190) = ref_a_sub_llm1_m1_a7_mov_004afdd0;
static uint8_t record_bytes_004b2194[12] CCM1Q_DATA_AT(004b2194) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x06, 0x21, 0x00, 0x02 };
static const void * link_address_004b21a0 CCM1Q_DATA_AT(004b21a0) = ref_data_004aac70_004aac70;
static uint8_t alignment_004b21a4[4] CCM1Q_DATA_AT(004b21a4) = {0};
static const void * link_address_004b21a8 CCM1Q_DATA_AT(004b21a8) = ref_a_sub_llm1_m1_a7_mov_0_004afe38;
static uint8_t record_bytes_004b21ac[12] CCM1Q_DATA_AT(004b21ac) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x07, 0x21, 0x00, 0x00 };
static const void * link_address_004b21b8 CCM1Q_DATA_AT(004b21b8) = ref_data_004ab338_004ab338;
static uint8_t alignment_004b21bc[4] CCM1Q_DATA_AT(004b21bc) = {0};
static const void * link_address_004b21c0 CCM1Q_DATA_AT(004b21c0) = ref_a_sub_lma7_move_wlx_004afca0;
static uint8_t record_bytes_004b21c4[12] CCM1Q_DATA_AT(004b21c4) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x08, 0x21, 0x00, 0x00 };
static const void * link_address_004b21d0 CCM1Q_DATA_AT(004b21d0) = ref_data_004ab338_004ab338;
static uint8_t alignment_004b21d4[4] CCM1Q_DATA_AT(004b21d4) = {0};
static const void * link_address_004b21d8 CCM1Q_DATA_AT(004b21d8) = ref_a_move_lla7_004afb28;
static uint8_t record_bytes_004b21dc[12] CCM1Q_DATA_AT(004b21dc) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x09, 0x21, 0x00, 0x00 };
static const void * link_address_004b21e8 CCM1Q_DATA_AT(004b21e8) = ref_data_004ab340_004ab340;
static uint8_t alignment_004b21ec[4] CCM1Q_DATA_AT(004b21ec) = {0};
static const void * link_address_004b21f0 CCM1Q_DATA_AT(004b21f0) = ref_a_sub_lma7_move_wlx_0_004afea8;
static uint8_t record_bytes_004b21f4[12] CCM1Q_DATA_AT(004b21f4) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x0a, 0x21, 0x00, 0x00 };
static const void * link_address_004b2200 CCM1Q_DATA_AT(004b2200) = ref_data_004ab340_004ab340;
static uint8_t alignment_004b2204[4] CCM1Q_DATA_AT(004b2204) = {0};
static const void * link_address_004b2208 CCM1Q_DATA_AT(004b2208) = ref_a_move_llx4_a7_move_1_004aff48;
static uint8_t record_bytes_004b220c[12] CCM1Q_DATA_AT(004b220c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x0b, 0x21, 0x00, 0x00 };
static const void * link_address_004b2218 CCM1Q_DATA_AT(004b2218) = ref_data_004ab348_004ab348;
static uint8_t alignment_004b221c[4] CCM1Q_DATA_AT(004b221c) = {0};
static const void * link_address_004b2220 CCM1Q_DATA_AT(004b2220) = ref_a_sub_lma7_move_wlx_1_004afee8;
static uint8_t record_bytes_004b2224[12] CCM1Q_DATA_AT(004b2224) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x0c, 0x21, 0x00, 0x00 };
static const void * link_address_004b2230 CCM1Q_DATA_AT(004b2230) = ref_data_004ab348_004ab348;
static uint8_t alignment_004b2234[4] CCM1Q_DATA_AT(004b2234) = {0};
static const void * link_address_004b2238 CCM1Q_DATA_AT(004b2238) = ref_a_move_llx8_a7_move_004aff78;
static uint8_t record_bytes_004b223c[12] CCM1Q_DATA_AT(004b223c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x0d, 0x21, 0x00, 0x02 };
static const void * link_address_004b2248 CCM1Q_DATA_AT(004b2248) = ref_data_004aac70_004aac70;
static uint8_t alignment_004b224c[4] CCM1Q_DATA_AT(004b224c) = {0};
static const void * link_address_004b2250 CCM1Q_DATA_AT(004b2250) = ref_a_sub_llm1_m1_a7_mov_1_004affc0;
static uint8_t record_bytes_004b2254[12] CCM1Q_DATA_AT(004b2254) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x0e, 0x21, 0x00, 0x02 };
static const void * link_address_004b2260 CCM1Q_DATA_AT(004b2260) = ref_data_004aac70_004aac70;
static uint8_t alignment_004b2264[4] CCM1Q_DATA_AT(004b2264) = {0};
static const void * link_address_004b2268 CCM1Q_DATA_AT(004b2268) = ref_a_sub_llm1_m1_a7_mov_2_004b0040;
static uint8_t record_bytes_004b226c[12] CCM1Q_DATA_AT(004b226c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x0f, 0x21, 0x00, 0x02 };
static const void * link_address_004b2278 CCM1Q_DATA_AT(004b2278) = ref_data_004aac70_004aac70;
static uint8_t alignment_004b227c[4] CCM1Q_DATA_AT(004b227c) = {0};
static const void * link_address_004b2280 CCM1Q_DATA_AT(004b2280) = ref_a_sub_lla7_move_la7_004b00c8;
static uint8_t record_bytes_004b2284[12] CCM1Q_DATA_AT(004b2284) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x10, 0x21, 0x00, 0x02 };
static const void * link_address_004b2290 CCM1Q_DATA_AT(004b2290) = ref_data_004aac70_004aac70;
static uint8_t alignment_004b2294[4] CCM1Q_DATA_AT(004b2294) = {0};
static const void * link_address_004b2298 CCM1Q_DATA_AT(004b2298) = ref_a_sub_lla7_move_la7_0_004b0120;
static uint8_t alignment_004b229c[4] CCM1Q_DATA_AT(004b229c) = {0};
static const void * pea_push_rule_list CCM1Q_DATA_AT(004b22a0) = ref_data_004b2020_004b2020;
static uint8_t alignment_004b22a4[4] CCM1Q_DATA_AT(004b22a4) = {0};
static const void * push_rules[27] CCM1Q_DATA_AT(004b22a8) = {
    ref_data_004b1fd8_004b1fd8, ref_data_004b1ff0_004b1ff0, ref_data_004b2008_004b2008,
    ref_data_004b2020_004b2020, ref_data_004b2038_004b2038, ref_data_004b2050_004b2050,
    ref_data_004b2088_004b2088, ref_data_004b20a0_004b20a0, ref_data_004b20b8_004b20b8,
    ref_data_004b20f0_004b20f0, ref_data_004b2108_004b2108, ref_data_004b2120_004b2120,
    ref_data_004b2138_004b2138, ref_data_004b2150_004b2150, ref_data_004b2168_004b2168,
    ref_data_004b2180_004b2180, ref_data_004b2198_004b2198, ref_data_004b21b0_004b21b0,
    ref_data_004b21c8_004b21c8, ref_data_004b21e0_004b21e0, ref_data_004b21f8_004b21f8,
    ref_data_004b2210_004b2210, ref_data_004b2228_004b2228, ref_data_004b2240_004b2240,
    ref_data_004b2258_004b2258, ref_data_004b2270_004b2270, ref_data_004b2288_004b2288,
};
static uint32_t push_rules_27 CCM1Q_DATA_AT(004b2314) = 0;
static uint32_t push_rules_28 CCM1Q_DATA_AT(004b2318) = 0;
static uint8_t alignment_004b231c[4] CCM1Q_DATA_AT(004b231c) = {0};
static uint8_t fmove_s_push_rule[8] CCM1Q_DATA_AT(004b2320) = { 0xfe, 0x0f, 0x38, 0x00, 0x00, 0x21, 0x00, 0x00 };
static const void * link_address_004b2328 CCM1Q_DATA_AT(004b2328) = ref_data_004a9648_004a9648;
static uint8_t alignment_004b232c[4] CCM1Q_DATA_AT(004b232c) = {0};
static const void * link_address_004b2330 CCM1Q_DATA_AT(004b2330) = ref_a_fmove_sla7_004afc30;
static uint8_t alignment_004b2334[4] CCM1Q_DATA_AT(004b2334) = {0};
static uint8_t fmove_d_push_rule[8] CCM1Q_DATA_AT(004b2338) = { 0xfe, 0x0f, 0x38, 0x00, 0x00, 0x21, 0x00, 0x00 };
static const void * link_address_004b2340 CCM1Q_DATA_AT(004b2340) = ref_data_004a9650_004a9650;
static uint8_t alignment_004b2344[4] CCM1Q_DATA_AT(004b2344) = {0};
static const void * link_address_004b2348 CCM1Q_DATA_AT(004b2348) = ref_a_fmove_dla7_004afc48;
static uint8_t alignment_004b234c[4] CCM1Q_DATA_AT(004b234c) = {0};
static uint8_t record_bytes_004b2350[8] CCM1Q_DATA_AT(004b2350) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004b2358 CCM1Q_DATA_AT(004b2358) = ref_data_004a92f8_004a92f8;
static uint8_t alignment_004b235c[4] CCM1Q_DATA_AT(004b235c) = {0};
static const void * link_address_004b2360 CCM1Q_DATA_AT(004b2360) = ref_a_sclneg_bl_004ae9b8;
static uint8_t alignment_004b2364[4] CCM1Q_DATA_AT(004b2364) = {0};
static uint8_t record_bytes_004b2368[8] CCM1Q_DATA_AT(004b2368) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004b2370 CCM1Q_DATA_AT(004b2370) = ref_data_004a9358_004a9358;
static uint8_t alignment_004b2374[4] CCM1Q_DATA_AT(004b2374) = {0};
static const void * link_address_004b2378 CCM1Q_DATA_AT(004b2378) = ref_a_sclneg_blext_wl_004ae9d0;
static uint8_t alignment_004b237c[4] CCM1Q_DATA_AT(004b237c) = {0};
static uint8_t record_bytes_004b2380[8] CCM1Q_DATA_AT(004b2380) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004b2388 CCM1Q_DATA_AT(004b2388) = ref_data_004a93b8_004a93b8;
static uint8_t alignment_004b238c[4] CCM1Q_DATA_AT(004b238c) = {0};
static const void * link_address_004b2390 CCM1Q_DATA_AT(004b2390) = ref_a_sclneg_blext_wle_004ae9f0;
static uint8_t alignment_004b2394[4] CCM1Q_DATA_AT(004b2394) = {0};
static const void * link_addresses_004b2398[2] CCM1Q_DATA_AT(004b2398) = { ref_data_004b2350_004b2350, ref_data_004b2368_004b2368 };
static const void * link_address_004b23a0 CCM1Q_DATA_AT(004b23a0) = ref_data_004b2380_004b2380;
static uint8_t alignment_004b23a4[4] CCM1Q_DATA_AT(004b23a4) = {0};
static uint8_t record_bytes_004b23a8[8] CCM1Q_DATA_AT(004b23a8) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004b23b0 CCM1Q_DATA_AT(004b23b0) = ref_data_004a93b8_004a93b8;
static uint8_t alignment_004b23b4[4] CCM1Q_DATA_AT(004b23b4) = {0};
static const void * link_address_004b23b8 CCM1Q_DATA_AT(004b23b8) = ref_a_sclneg_blextb_ll_004aea18;
static uint8_t alignment_004b23bc[4] CCM1Q_DATA_AT(004b23bc) = {0};
static uint8_t record_bytes_004b23c0[8] CCM1Q_DATA_AT(004b23c0) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004b23c8 CCM1Q_DATA_AT(004b23c8) = ref_data_004a92f8_004a92f8;
static uint8_t alignment_004b23cc[4] CCM1Q_DATA_AT(004b23cc) = {0};
static const void * link_address_004b23d0 CCM1Q_DATA_AT(004b23d0) = ref_a_fs_clneg_bl_004aea38;
static uint8_t alignment_004b23d4[4] CCM1Q_DATA_AT(004b23d4) = {0};
static uint8_t record_bytes_004b23d8[8] CCM1Q_DATA_AT(004b23d8) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004b23e0 CCM1Q_DATA_AT(004b23e0) = ref_data_004a9358_004a9358;
static uint8_t alignment_004b23e4[4] CCM1Q_DATA_AT(004b23e4) = {0};
static const void * link_address_004b23e8 CCM1Q_DATA_AT(004b23e8) = ref_a_fs_clneg_blext_wl_004aea50;
static uint8_t alignment_004b23ec[4] CCM1Q_DATA_AT(004b23ec) = {0};
static uint8_t record_bytes_004b23f0[8] CCM1Q_DATA_AT(004b23f0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004b23f8 CCM1Q_DATA_AT(004b23f8) = ref_data_004a93b8_004a93b8;
static uint8_t alignment_004b23fc[4] CCM1Q_DATA_AT(004b23fc) = {0};
static const void * link_address_004b2400 CCM1Q_DATA_AT(004b2400) = ref_a_fs_clneg_blext_wl_0_004aea70;
static uint8_t alignment_004b2404[4] CCM1Q_DATA_AT(004b2404) = {0};
static uint8_t fbcc_byte_condition_value_rule[8] CCM1Q_DATA_AT(004b2408) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004b2410 CCM1Q_DATA_AT(004b2410) = ref_data_004a92f8_004a92f8;
static uint8_t alignment_004b2414[4] CCM1Q_DATA_AT(004b2414) = {0};
static const void * link_address_004b2418 CCM1Q_DATA_AT(004b2418) = ref_a_fb_cgmoveq_l0_lbr_004aeab8;
static uint8_t alignment_004b241c[4] CCM1Q_DATA_AT(004b241c) = {0};
static uint8_t fbcc_word_condition_value_rule[8] CCM1Q_DATA_AT(004b2420) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004b2428 CCM1Q_DATA_AT(004b2428) = ref_data_004a9358_004a9358;
static uint8_t alignment_004b242c[4] CCM1Q_DATA_AT(004b242c) = {0};
static const void * link_address_004b2430 CCM1Q_DATA_AT(004b2430) = ref_a_fb_cgmoveq_l0_lbr_004aeab8;
static uint8_t alignment_004b2434[4] CCM1Q_DATA_AT(004b2434) = {0};
static uint8_t fbcc_long_condition_value_rule[8] CCM1Q_DATA_AT(004b2438) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004b2440 CCM1Q_DATA_AT(004b2440) = ref_data_004a93b8_004a93b8;
static uint8_t alignment_004b2444[4] CCM1Q_DATA_AT(004b2444) = {0};
static const void * link_address_004b2448 CCM1Q_DATA_AT(004b2448) = ref_a_fb_cgmoveq_l0_lbr_004aeab8;
static uint8_t alignment_004b244c[4] CCM1Q_DATA_AT(004b244c) = {0};
static const void * fpu_condition_value_rules CCM1Q_DATA_AT(004b2450) = ref_data_004b23c0_004b23c0;
static const void * fpu_condition_value_rules_1 CCM1Q_DATA_AT(004b2454) = ref_data_004b23d8_004b23d8;
static const void * fpu_condition_value_rules_2 CCM1Q_DATA_AT(004b2458) = ref_data_004b23f0_004b23f0;
static uint8_t alignment_004b245c[4] CCM1Q_DATA_AT(004b245c) = {0};
static uint8_t record_bytes_004b2460[8] CCM1Q_DATA_AT(004b2460) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x28, 0x00, 0x00 };
static const void * link_address_004b2468 CCM1Q_DATA_AT(004b2468) = ref_data_004a93b8_004a93b8;
static uint8_t alignment_004b246c[4] CCM1Q_DATA_AT(004b246c) = {0};
static const void * link_address_004b2470 CCM1Q_DATA_AT(004b2470) = ref_a_fs_clneg_blextb_l_004aea98;
static uint8_t record_bytes_004b2474[12] CCM1Q_DATA_AT(004b2474) = { 0x24, 0x6c, 0x00, 0x00, 0x24, 0x6c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static char text_clr_b_l[10] CCM1Q_DATA_AT(004b2480) = "\tCLR.B\t$l";
static uint8_t storage_004b248a[6] CCM1Q_DATA_AT(004b248a) = {0};
static char text_clr_w_l[10] CCM1Q_DATA_AT(004b2490) = "\tCLR.W\t$l";
static uint8_t storage_004b249a[6] CCM1Q_DATA_AT(004b249a) = {0};
static char text_clr_l_l[10] CCM1Q_DATA_AT(004b24a0) = "\tCLR.L\t$l";
static uint8_t storage_004b24aa[6] CCM1Q_DATA_AT(004b24aa) = {0};
static char text_move_b_r_l[14] CCM1Q_DATA_AT(004b24b0) = "\tMOVE.B\t$r,$l";
static uint8_t storage_004b24be[2] CCM1Q_DATA_AT(004b24be) = {0};
static char text_move_w_r_l[14] CCM1Q_DATA_AT(004b24c0) = "\tMOVE.W\t$r,$l";
static uint8_t storage_004b24ce[2] CCM1Q_DATA_AT(004b24ce) = {0};
static char text_sub_l_l_l[13] CCM1Q_DATA_AT(004b24d0) = "\tSUB.L\t$l,$l";
static uint8_t storage_004b24dd[3] CCM1Q_DATA_AT(004b24dd) = {0};
static char text_move_l_r_l[14] CCM1Q_DATA_AT(004b24e0) = "\tMOVE.L\t$r,$l";
static uint8_t storage_004b24ee[2] CCM1Q_DATA_AT(004b24ee) = {0};
static char text_move_w_r_l_004b24f0[15] CCM1Q_DATA_AT(004b24f0) = "\tMOVE.W\t#$r,$l";
static uint8_t storage_004b24ff[1] CCM1Q_DATA_AT(004b24ff) = {0};
static char text_moveq_l_r_l[16] CCM1Q_DATA_AT(004b2500) = "\tMOVEQ.L\t#$r,$l";
static char text_i_moveq_l_r_1_z_move_l_1[34] CCM1Q_DATA_AT(004b2510) = "$I\tMOVEQ.L\t#$r,$1\n$Z\tMOVE.L\t$1,$l";
static uint8_t storage_004b2532[6] CCM1Q_DATA_AT(004b2532) = {0};
static char text_move_l_r_l_004b2538[15] CCM1Q_DATA_AT(004b2538) = "\tMOVE.L\t#$r,$l";
static uint8_t storage_004b2547[1] CCM1Q_DATA_AT(004b2547) = {0};
static char text_move_l_r_1_l_move_l_r_2_l[37] CCM1Q_DATA_AT(004b2548) = "\tMOVE.L\t#$r:1,$l\n\tMOVE.L\t#$r:2,$l:x4";
static uint8_t storage_004b256d[3] CCM1Q_DATA_AT(004b256d) = {0};
static char text_move_l_r_l_move_l_r_x4_l_x4[34] CCM1Q_DATA_AT(004b2570) = "\tMOVE.L\t$r,$l\n\tMOVE.L\t$r:x4,$l:x4";
static uint8_t storage_004b2592[6] CCM1Q_DATA_AT(004b2592) = {0};
static char text_fmove_s_r_l[15] CCM1Q_DATA_AT(004b2598) = "\tFMOVE.S\t$r,$l";
static uint8_t storage_004b25a7[1] CCM1Q_DATA_AT(004b25a7) = {0};
static char text_fmove_s_r_l_004b25a8[16] CCM1Q_DATA_AT(004b25a8) = "\tFMOVE.S\t#$r,$l";
static char text_fmovecr_x_0x0f_l[20] CCM1Q_DATA_AT(004b25b8) = "\tFMOVECR.X #0x0f,$l";
static uint8_t storage_004b25cc[4] CCM1Q_DATA_AT(004b25cc) = {0};
static char text_fmovecr_x_0x32_l[20] CCM1Q_DATA_AT(004b25d0) = "\tFMOVECR.X #0x32,$l";
static uint8_t storage_004b25e4[4] CCM1Q_DATA_AT(004b25e4) = {0};
static char text_fmove_d_r_l[15] CCM1Q_DATA_AT(004b25e8) = "\tFMOVE.D\t$r,$l";
static uint8_t storage_004b25f7[1] CCM1Q_DATA_AT(004b25f7) = {0};
static char text_fmove_x_r_l[15] CCM1Q_DATA_AT(004b25f8) = "\tFMOVE.X\t$r,$l";
static uint8_t storage_004b2607[1] CCM1Q_DATA_AT(004b2607) = {0};
static char text_lea_r_l[11] CCM1Q_DATA_AT(004b2608) = "\tLEA\t$r,$l";
static uint8_t storage_004b2613[5] CCM1Q_DATA_AT(004b2613) = {0};
static char text_lea_r_1_move_w_1_l[25] CCM1Q_DATA_AT(004b2618) = "\tLEA\t$r,$1\n\tMOVE.W\t$1,$l";
static uint8_t storage_004b2631[7] CCM1Q_DATA_AT(004b2631) = {0};
static char text_lea_r_1_move_l_1_l[25] CCM1Q_DATA_AT(004b2638) = "\tLEA\t$r,$1\n\tMOVE.L\t$1,$l";
static uint8_t storage_004b2651[7] CCM1Q_DATA_AT(004b2651) = {0};
static char text_move_l_r_g_l_g_lea_g_pc_l[40] CCM1Q_DATA_AT(004b2658) = "\tMOVE.L\t#$r-$g,$l\n$g\tLEA\t$g(PC,$l.L),$l";
static char text_move_l_r_g_1_g_lea_g_pc_1[54] CCM1Q_DATA_AT(004b2680) = "\tMOVE.L\t#$r-$g,$1\n$g\tLEA\t$g(PC,$1.L),$1\n\tMOVE.W\t$1,$l";
static uint8_t storage_004b26b6[2] CCM1Q_DATA_AT(004b26b6) = {0};
static char text_move_l_r_g_1_g_lea_g_pc_1_004b26b8[54] CCM1Q_DATA_AT(004b26b8) = "\tMOVE.L\t#$r-$g,$1\n$g\tLEA\t$g(PC,$1.L),$1\n\tMOVE.L\t$1,$l";
static uint8_t record_bytes_004b26ee[122] CCM1Q_DATA_AT(004b26ee) = {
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
static char text_move_l_l_2_a7_move_l_d0_a7[130] CCM1Q_DATA_AT(004b2768) = "\tMOVE.L\t$l:2,-(A7)\n\tMOVE.L\tD0,-(A7)\n\tMOVE.L\t#$l:1,D0\n\tLEA\t0($l:2,D0.L),$l:2\n\tMOVE.L\t(A7)+,D0\n\tMOVE.B\t$r,($l:2)\n\tMOVE.L\t(A7)+,$l:2";
static uint8_t storage_004b27ea[6] CCM1Q_DATA_AT(004b27ea) = {0};
static char text_move_l_l_2_a7_move_l_d0_a7_004b27f0[130] CCM1Q_DATA_AT(004b27f0) = "\tMOVE.L\t$l:2,-(A7)\n\tMOVE.L\tD0,-(A7)\n\tMOVE.L\t#$l:1,D0\n\tLEA\t0($l:2,D0.L),$l:2\n\tMOVE.L\t(A7)+,D0\n\tMOVE.W\t$r,($l:2)\n\tMOVE.L\t(A7)+,$l:2";
static uint8_t storage_004b2872[6] CCM1Q_DATA_AT(004b2872) = {0};
static char text_move_l_l_2_a7_move_l_d0_a7_004b2878[130] CCM1Q_DATA_AT(004b2878) = "\tMOVE.L\t$l:2,-(A7)\n\tMOVE.L\tD0,-(A7)\n\tMOVE.L\t#$l:1,D0\n\tLEA\t0($l:2,D0.L),$l:2\n\tMOVE.L\t(A7)+,D0\n\tMOVE.L\t$r,($l:2)\n\tMOVE.L\t(A7)+,$l:2";
static uint8_t storage_004b28fa[6] CCM1Q_DATA_AT(004b28fa) = {0};
static char text_move_l_d0_a7_move_l_l_1_d0_f[76] CCM1Q_DATA_AT(004b2900) = "\tMOVE.L\tD0,-(A7)\n\tMOVE.L\t#$l:1,D0\n\tFMOVE.S\t$r,0($l:2,D0.L)\n\tMOVE.L\t(A7)+,D0";
static uint8_t storage_004b294c[4] CCM1Q_DATA_AT(004b294c) = {0};
static char text_move_l_d0_a7_move_l_l_1_d0_f_004b2950[76] CCM1Q_DATA_AT(004b2950) = "\tMOVE.L\tD0,-(A7)\n\tMOVE.L\t#$l:1,D0\n\tFMOVE.D\t$r,0($l:2,D0.L)\n\tMOVE.L\t(A7)+,D0";
static uint8_t storage_004b299c[4] CCM1Q_DATA_AT(004b299c) = {0};
static char text_move_b_r_z_1_l_1_move_b[68] CCM1Q_DATA_AT(004b29a0) = "\tMOVE.B\t($r:z:1)+,($l:1)+\n\tMOVE.B\t($r:1),($l:1)$C\n\tSUBQ.L\t#1,$l:1$Z";
static uint8_t storage_004b29e4[4] CCM1Q_DATA_AT(004b29e4) = {0};
static char text_move_b_r_z_1_l_1_move_b_004b29e8[92] CCM1Q_DATA_AT(004b29e8) = "\tMOVE.B\t($r:z:1)+,($l:1)+\n\tMOVE.B\t($r:1)+,($l:1)+\n\tMOVE.B\t($r:1),($l:1)$C\n\tSUBQ.L\t#2,$l:1$Z";
static uint8_t storage_004b2a44[4] CCM1Q_DATA_AT(004b2a44) = {0};
static char text_move_b_r_z_1_l_1_move_b_004b2a48[116] CCM1Q_DATA_AT(004b2a48) = "\tMOVE.B\t($r:z:1)+,($l:1)+\n\tMOVE.B\t($r:1)+,($l:1)+\n\tMOVE.B\t($r:1)+,($l:1)+\n\tMOVE.B\t($r:1),($l:1)$C\n\tSUBQ.L\t#3,$l:1$Z";
static uint8_t storage_004b2abc[4] CCM1Q_DATA_AT(004b2abc) = {0};
static char text_move_l_l_1_1_g_move_b_r_z[77] CCM1Q_DATA_AT(004b2ac0) = "\tMOVE.L\t#$L-1,$1\n$g\n\tMOVE.B\t($r:z:1)+,($l:1)+\n\tDBF\t$1,$g$C\n\tSUB.L\t#$L,$l:1$Z";
static uint8_t storage_004b2b0d[3] CCM1Q_DATA_AT(004b2b0d) = {0};
static char text_move_l_l_1_g_move_b_r_z_1[86] CCM1Q_DATA_AT(004b2b10) = "\tMOVE.L\t#$L,$1\n$g\n\tMOVE.B\t($r:z:1)+,($l:1)+\n\tSUBQ.L\t#1,$1\n\tBNE\t$g$C\n\tSUB.L\t#$L,$l:1$Z";
static uint8_t storage_004b2b66[2] CCM1Q_DATA_AT(004b2b66) = {0};
static char text_move_l_r_z_1_l_1_move_w[68] CCM1Q_DATA_AT(004b2b68) = "\tMOVE.L\t($r:z:1)+,($l:1)+\n\tMOVE.W\t($r:1),($l:1)$C\n\tSUBQ.L\t#4,$l:1$Z";
static uint8_t storage_004b2bac[4] CCM1Q_DATA_AT(004b2bac) = {0};
static char text_move_l_r_z_1_l_1_move_l[68] CCM1Q_DATA_AT(004b2bb0) = "\tMOVE.L\t($r:z:1)+,($l:1)+\n\tMOVE.L\t($r:1),($l:1)$C\n\tSUBQ.L\t#4,$l:1$Z";
static uint8_t storage_004b2bf4[4] CCM1Q_DATA_AT(004b2bf4) = {0};
static char text_move_l_r_z_1_l_1_move_l_004b2bf8[92] CCM1Q_DATA_AT(004b2bf8) = "\tMOVE.L\t($r:z:1)+,($l:1)+\n\tMOVE.L\t($r:1)+,($l:1)+\n\tMOVE.W\t($r:1),($l:1)$C\n\tSUBQ.L\t#8,$l:1$Z";
static uint8_t storage_004b2c54[4] CCM1Q_DATA_AT(004b2c54) = {0};
static char text_move_l_r_z_1_l_1_move_l_004b2c58[92] CCM1Q_DATA_AT(004b2c58) = "\tMOVE.L\t($r:z:1)+,($l:1)+\n\tMOVE.L\t($r:1)+,($l:1)+\n\tMOVE.L\t($r:1),($l:1)$C\n\tSUBQ.L\t#8,$l:1$Z";
static uint8_t storage_004b2cb4[4] CCM1Q_DATA_AT(004b2cb4) = {0};
static char text_move_l_l_2_4_1_1_g_move[109] CCM1Q_DATA_AT(004b2cb8) = "\tMOVE.L\t#(($L-2)/4)-1,$1\n$g\n\tMOVE.L\t($r:z:1)+,($l:1)+\n\tDBF\t$1,$g\n\tMOVE.W\t($r:1),($l:1)$C\n\tSUB.L\t#$L-2,$l:1$Z";
static uint8_t storage_004b2d25[3] CCM1Q_DATA_AT(004b2d25) = {0};
static char text_move_l_l_2_4_1_g_move_l[116] CCM1Q_DATA_AT(004b2d28) = "\tMOVE.L\t#($L-2)/4,$1\n$g\n\tMOVE.L\t($r:z:1)+,($l:1)+\n\tSUBQ.L\t#1,$1\n\tBNE\t$g\n\tMOVE.W\t($r:1),($l:1)$C\n\tSUB.L\t#$L-2,$l:1$Z";
static uint8_t storage_004b2d9c[4] CCM1Q_DATA_AT(004b2d9c) = {0};
static char text_move_l_l_4_1_1_g_move_l[81] CCM1Q_DATA_AT(004b2da0) = "\tMOVE.L\t#($L/4)-1,$1\n$g\n\tMOVE.L\t($r:z:1)+,($l:1)+\n\tDBF\t$1,$g$C\n\tSUB.L\t#$L,$l:1$Z";
static uint8_t storage_004b2df1[7] CCM1Q_DATA_AT(004b2df1) = {0};
static char text_move_l_l_4_1_g_move_l_r_z[88] CCM1Q_DATA_AT(004b2df8) = "\tMOVE.L\t#$L/4,$1\n$g\n\tMOVE.L\t($r:z:1)+,($l:1)+\n\tSUBQ.L\t#1,$1\n\tBNE\t$g$C\n\tSUB.L\t#$L,$l:1$Z";
static char text_x_n_adds_y_j3[17] CCM1Q_DATA_AT(004b2e50) = "\t$x$N__adds$y$J3";
static uint8_t storage_004b2e61[7] CCM1Q_DATA_AT(004b2e61) = {0};
static char text_x_n_addd_y_j3[17] CCM1Q_DATA_AT(004b2e68) = "\t$x$N__addd$y$J3";
static uint8_t storage_004b2e79[7] CCM1Q_DATA_AT(004b2e79) = {0};
static char text_x_n_subs_y_j3[17] CCM1Q_DATA_AT(004b2e80) = "\t$x$N__subs$y$J3";
static uint8_t storage_004b2e91[7] CCM1Q_DATA_AT(004b2e91) = {0};
static char text_x_n_subd_y_j3[17] CCM1Q_DATA_AT(004b2e98) = "\t$x$N__subd$y$J3";
static uint8_t storage_004b2ea9[7] CCM1Q_DATA_AT(004b2ea9) = {0};
static char text_x_n_muls_y_j3[17] CCM1Q_DATA_AT(004b2eb0) = "\t$x$N__muls$y$J3";
static uint8_t storage_004b2ec1[7] CCM1Q_DATA_AT(004b2ec1) = {0};
static char text_x_n_muld_y_j3[17] CCM1Q_DATA_AT(004b2ec8) = "\t$x$N__muld$y$J3";
static uint8_t storage_004b2ed9[7] CCM1Q_DATA_AT(004b2ed9) = {0};
static char text_x_n_divs_y_j3[17] CCM1Q_DATA_AT(004b2ee0) = "\t$x$N__divs$y$J3";
static uint8_t storage_004b2ef1[7] CCM1Q_DATA_AT(004b2ef1) = {0};
static char text_x_n_divd_y_j3[17] CCM1Q_DATA_AT(004b2ef8) = "\t$x$N__divd$y$J3";
static uint8_t storage_004b2f09[7] CCM1Q_DATA_AT(004b2f09) = {0};
static char text_x_n_negs_y_j2[17] CCM1Q_DATA_AT(004b2f10) = "\t$x$N__negs$y$J2";
static uint8_t storage_004b2f21[7] CCM1Q_DATA_AT(004b2f21) = {0};
static char text_x_n_negd_y_j2[17] CCM1Q_DATA_AT(004b2f28) = "\t$x$N__negd$y$J2";
static uint8_t storage_004b2f39[7] CCM1Q_DATA_AT(004b2f39) = {0};
static char text_x_n_stod_y_j2[17] CCM1Q_DATA_AT(004b2f40) = "\t$x$N__stod$y$J2";
static uint8_t storage_004b2f51[7] CCM1Q_DATA_AT(004b2f51) = {0};
static char text_x_n_dtos_y_j2[17] CCM1Q_DATA_AT(004b2f58) = "\t$x$N__dtos$y$J2";
static uint8_t storage_004b2f69[7] CCM1Q_DATA_AT(004b2f69) = {0};
static char text_x_n_stosl_y_j1[18] CCM1Q_DATA_AT(004b2f70) = "\t$x$N__stosl$y$J1";
static uint8_t storage_004b2f82[6] CCM1Q_DATA_AT(004b2f82) = {0};
static char text_x_n_stoul_y_j1[18] CCM1Q_DATA_AT(004b2f88) = "\t$x$N__stoul$y$J1";
static uint8_t storage_004b2f9a[6] CCM1Q_DATA_AT(004b2f9a) = {0};
static char text_x_n_dtosl_y_j1[18] CCM1Q_DATA_AT(004b2fa0) = "\t$x$N__dtosl$y$J1";
static uint8_t storage_004b2fb2[6] CCM1Q_DATA_AT(004b2fb2) = {0};
static char text_x_n_dtoul_y_j1[18] CCM1Q_DATA_AT(004b2fb8) = "\t$x$N__dtoul$y$J1";
static uint8_t storage_004b2fca[6] CCM1Q_DATA_AT(004b2fca) = {0};
static char text_ext_w_d0_ext_l_d0_x_z_n_sltos[40] CCM1Q_DATA_AT(004b2fd0) = "\tEXT.W\tD0\n\tEXT.L\tD0\n\t$x:z$N__sltos$y$J1";
static char text_extb_l_d0_x_z_n_sltos_y_j1[31] CCM1Q_DATA_AT(004b2ff8) = "\tEXTB.L\tD0\n\t$x:z$N__sltos$y$J1";
static uint8_t storage_004b3017[1] CCM1Q_DATA_AT(004b3017) = {0};
static char text_and_l_0xff_d0_x_z_n_ultos_y_j[36] CCM1Q_DATA_AT(004b3018) = "\tAND.L\t#0xff,D0\n\t$x:z$N__ultos$y$J1";
static uint8_t storage_004b303c[4] CCM1Q_DATA_AT(004b303c) = {0};
static char text_ext_l_d0_x_z_n_sltos_y_j1[30] CCM1Q_DATA_AT(004b3040) = "\tEXT.L\tD0\n\t$x:z$N__sltos$y$J1";
static uint8_t storage_004b305e[2] CCM1Q_DATA_AT(004b305e) = {0};
static char text_and_l_0xffff_d0_x_z_n_ultos_y[38] CCM1Q_DATA_AT(004b3060) = "\tAND.L\t#0xffff,D0\n\t$x:z$N__ultos$y$J1";
static uint8_t storage_004b3086[2] CCM1Q_DATA_AT(004b3086) = {0};
static char text_x_z_n_sltos_y_j1[20] CCM1Q_DATA_AT(004b3088) = "\t$x:z$N__sltos$y$J1";
static uint8_t storage_004b309c[4] CCM1Q_DATA_AT(004b309c) = {0};
static char text_x_z_n_ultos_y_j1[20] CCM1Q_DATA_AT(004b30a0) = "\t$x:z$N__ultos$y$J1";
static uint8_t storage_004b30b4[4] CCM1Q_DATA_AT(004b30b4) = {0};
static char text_ext_w_d0_ext_l_d0_x_z_n_sltod[40] CCM1Q_DATA_AT(004b30b8) = "\tEXT.W\tD0\n\tEXT.L\tD0\n\t$x:z$N__sltod$y$J1";
static char text_extb_l_d0_x_z_n_sltod_y_j1[31] CCM1Q_DATA_AT(004b30e0) = "\tEXTB.L\tD0\n\t$x:z$N__sltod$y$J1";
static uint8_t storage_004b30ff[1] CCM1Q_DATA_AT(004b30ff) = {0};
static char text_and_l_0xff_d0_x_z_n_ultod_y_j[36] CCM1Q_DATA_AT(004b3100) = "\tAND.L\t#0xff,D0\n\t$x:z$N__ultod$y$J1";
static uint8_t storage_004b3124[4] CCM1Q_DATA_AT(004b3124) = {0};
static char text_ext_l_d0_x_z_n_sltod_y_j1[30] CCM1Q_DATA_AT(004b3128) = "\tEXT.L\tD0\n\t$x:z$N__sltod$y$J1";
static uint8_t storage_004b3146[2] CCM1Q_DATA_AT(004b3146) = {0};
static char text_and_l_0xffff_d0_x_z_n_ultod_y[38] CCM1Q_DATA_AT(004b3148) = "\tAND.L\t#0xffff,D0\n\t$x:z$N__ultod$y$J1";
static uint8_t storage_004b316e[2] CCM1Q_DATA_AT(004b316e) = {0};
static char text_x_z_n_sltod_y_j1[20] CCM1Q_DATA_AT(004b3170) = "\t$x:z$N__sltod$y$J1";
static uint8_t storage_004b3184[4] CCM1Q_DATA_AT(004b3184) = {0};
static char text_x_z_n_ultod_y_j1[20] CCM1Q_DATA_AT(004b3188) = "\t$x:z$N__ultod$y$J1";
static uint8_t storage_004b319c[4] CCM1Q_DATA_AT(004b319c) = {0};
static char text_clr_w_l_move_b_r_l[24] CCM1Q_DATA_AT(004b31a0) = "\tCLR.W\t$l\n\tMOVE.B\t$r,$l";
static char text_moveq_l_0_l_move_b_r_l[29] CCM1Q_DATA_AT(004b31b8) = "\tMOVEQ.L\t#0,$l\n\tMOVE.B\t$r,$l";
static uint8_t storage_004b31d5[3] CCM1Q_DATA_AT(004b31d5) = {0};
static char text_moveq_l_0_l_move_w_r_l[29] CCM1Q_DATA_AT(004b31d8) = "\tMOVEQ.L\t#0,$l\n\tMOVE.W\t$r,$l";
static uint8_t storage_004b31f5[3] CCM1Q_DATA_AT(004b31f5) = {0};
static char text_fmove_s_r_l_004b31f8[15] CCM1Q_DATA_AT(004b31f8) = "\tFMOVE.S\t$r,$l";
static uint8_t storage_004b3207[1] CCM1Q_DATA_AT(004b3207) = {0};
static char text_fmove_d_r_l_004b3208[15] CCM1Q_DATA_AT(004b3208) = "\tFMOVE.D\t$r,$l";
static uint8_t storage_004b3217[1] CCM1Q_DATA_AT(004b3217) = {0};
static char text_fintrz_x_r_1_fmove_b_1_l[31] CCM1Q_DATA_AT(004b3218) = "\tFINTRZ.X $r,$1\n\tFMOVE.B\t$1,$l";
static uint8_t storage_004b3237[1] CCM1Q_DATA_AT(004b3237) = {0};
static char text_fintrz_x_r_1_fmove_w_1_l[31] CCM1Q_DATA_AT(004b3238) = "\tFINTRZ.X $r,$1\n\tFMOVE.W\t$1,$l";
static uint8_t storage_004b3257[1] CCM1Q_DATA_AT(004b3257) = {0};
static char text_fintrz_x_r_1_fmove_l_1_l[31] CCM1Q_DATA_AT(004b3258) = "\tFINTRZ.X $r,$1\n\tFMOVE.L\t$1,$l";
static uint8_t storage_004b3277[1] CCM1Q_DATA_AT(004b3277) = {0};
static char text_fintrz_x_r_1_fsub_s_4f_1_fm[62] CCM1Q_DATA_AT(004b3278) = "\tFINTRZ.X $r,$1\n\tFSUB.S #:4f,$1\n\tFMOVE.L $1,$l\n\tBCHG.L #31,$l";
static uint8_t storage_004b32b6[2] CCM1Q_DATA_AT(004b32b6) = {0};
static char text_x_fintrz_y[14] CCM1Q_DATA_AT(004b32b8) = "\t$x__fintrz$y";
static uint8_t storage_004b32c6[2] CCM1Q_DATA_AT(004b32c6) = {0};
static char text_x_fuintrz_y[15] CCM1Q_DATA_AT(004b32c8) = "\t$x__fuintrz$y";
static uint8_t storage_004b32d7[1] CCM1Q_DATA_AT(004b32d7) = {0};
static char text_fmove_b_r_l[15] CCM1Q_DATA_AT(004b32d8) = "\tFMOVE.B\t$r,$l";
static uint8_t storage_004b32e7[1] CCM1Q_DATA_AT(004b32e7) = {0};
static char text_fmove_w_r_l[15] CCM1Q_DATA_AT(004b32e8) = "\tFMOVE.W\t$r,$l";
static uint8_t storage_004b32f7[1] CCM1Q_DATA_AT(004b32f7) = {0};
static char text_fmove_l_r_l[15] CCM1Q_DATA_AT(004b32f8) = "\tFMOVE.L\t$r,$l";
static uint8_t storage_004b3307[1] CCM1Q_DATA_AT(004b3307) = {0};
static char text_moveq_l_0_1_move_b_r_1_fmove[44] CCM1Q_DATA_AT(004b3308) = "\tMOVEQ.L\t#0,$1\n\tMOVE.B\t$r,$1\n\tFMOVE.L\t$1,$l";
static uint8_t storage_004b3334[4] CCM1Q_DATA_AT(004b3334) = {0};
static char text_moveq_l_0_1_move_w_r_1_fmove[44] CCM1Q_DATA_AT(004b3338) = "\tMOVEQ.L\t#0,$1\n\tMOVE.W\t$r,$1\n\tFMOVE.L\t$1,$l";
static uint8_t storage_004b3364[4] CCM1Q_DATA_AT(004b3364) = {0};
static char text_move_l_r_1_bchg_l_31_1_fmove[60] CCM1Q_DATA_AT(004b3368) = "\tMOVE.L $r,$1\n\tBCHG.L #31,$1\n\tFMOVE.L $1,$l\n\tFADD.S #:4f,$l";
static uint8_t storage_004b33a4[4] CCM1Q_DATA_AT(004b33a4) = {0};
static char text_clr_w_l_move_b_r_1_l_clr_w_1[66] CCM1Q_DATA_AT(004b33a8) = "\tCLR.W\t$l\n\tMOVE.B\t$r:1,$l\n\tCLR.W\t$1\n\tMOVE.B\t$r:2,$1\n\tMULU.W\t$1,$l";
static uint8_t storage_004b33ea[6] CCM1Q_DATA_AT(004b33ea) = {0};
static char text_move_b_r_1_l_ext_w_l_move_b[66] CCM1Q_DATA_AT(004b33f0) = "\tMOVE.B\t$r:1,$l\n\tEXT.W\t$l\n\tMOVE.B\t$r:2,$1\n\tEXT.W\t$1\n\tMULU.W\t$1,$l";
static uint8_t storage_004b3432[6] CCM1Q_DATA_AT(004b3432) = {0};
static char text_move_w_r_1_l_mulu_w_r_2_l[32] CCM1Q_DATA_AT(004b3438) = "\tMOVE.W\t$r:1,$l\n\tMULU.W\t$r:2,$l";
static char text_move_w_r_1_l_muls_w_r_2_l[32] CCM1Q_DATA_AT(004b3458) = "\tMOVE.W\t$r:1,$l\n\tMULS.W\t$r:2,$l";
static char text_bfins_r_l_o_l[22] CCM1Q_DATA_AT(004b3478) = "\tBFINS\t$r,$l$($O:$L$)";
static uint8_t storage_004b348e[2] CCM1Q_DATA_AT(004b348e) = {0};
static char text_bfclr_l_o_l[19] CCM1Q_DATA_AT(004b3490) = "\tBFCLR\t$l$($O:$L$)";
static uint8_t storage_004b34a3[5] CCM1Q_DATA_AT(004b34a3) = {0};
static char text_bfexts_r_l[14] CCM1Q_DATA_AT(004b34a8) = "\tBFEXTS\t$r,$l";
static uint8_t storage_004b34b6[2] CCM1Q_DATA_AT(004b34b6) = {0};
static char text_bfextu_r_l[14] CCM1Q_DATA_AT(004b34b8) = "\tBFEXTU\t$r,$l";
static uint8_t record_bytes_004b34c6[10] CCM1Q_DATA_AT(004b34c6) = { 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x33, 0x02, 0x00 };
static const void * link_addresses_004b34d0[3] CCM1Q_DATA_AT(004b34d0) = { ref_data_004ab190_004ab190, ref_data_004a9cf0_004a9cf0, ref_a_clr_bl_004b2480 };
static uint8_t alignment_004b34dc[4] CCM1Q_DATA_AT(004b34dc) = {0};
static uint8_t record_bytes_004b34e0[8] CCM1Q_DATA_AT(004b34e0) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x33, 0x02, 0x00 };
static const void * link_addresses_004b34e8[3] CCM1Q_DATA_AT(004b34e8) = { ref_data_004a92f8_004a92f8, ref_data_004a9d60_004a9d60, ref_a_moveq_lrl_004b2500 };
static uint8_t alignment_004b34f4[4] CCM1Q_DATA_AT(004b34f4) = {0};
static uint8_t record_bytes_004b34f8[8] CCM1Q_DATA_AT(004b34f8) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x33, 0x02, 0x00 };
static const void * link_addresses_004b3500[3] CCM1Q_DATA_AT(004b3500) = { ref_data_004ab190_004ab190, ref_data_004aaf70_004aaf70, ref_a_move_brl_004b24b0 };
static uint8_t alignment_004b350c[4] CCM1Q_DATA_AT(004b350c) = {0};
static uint8_t record_bytes_004b3510[8] CCM1Q_DATA_AT(004b3510) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x33, 0x00, 0xff };
static const void * link_addresses_004b3518[3] CCM1Q_DATA_AT(004b3518) = { ref_data_004aad28_004aad28, ref_data_004a92f8_004a92f8, ref_a_move_ll2_a7_move_l_0_004b2768 };
static uint8_t alignment_004b3524[4] CCM1Q_DATA_AT(004b3524) = {0};
static uint8_t record_bytes_004b3528[8] CCM1Q_DATA_AT(004b3528) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x33, 0x02, 0x00 };
static const void * link_addresses_004b3530[3] CCM1Q_DATA_AT(004b3530) = { ref_data_004ab1e8_004ab1e8, ref_data_004a9cf0_004a9cf0, ref_a_clr_wl_004b2490 };
static uint8_t alignment_004b353c[4] CCM1Q_DATA_AT(004b353c) = {0};
static uint8_t record_bytes_004b3540[8] CCM1Q_DATA_AT(004b3540) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x33, 0x02, 0x00 };
static const void * link_addresses_004b3548[3] CCM1Q_DATA_AT(004b3548) = { ref_data_004a9358_004a9358, ref_data_004a9d60_004a9d60, ref_a_moveq_lrl_004b2500 };
static uint8_t alignment_004b3554[4] CCM1Q_DATA_AT(004b3554) = {0};
static uint8_t record_bytes_004b3558[8] CCM1Q_DATA_AT(004b3558) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x33, 0x02, 0x00 };
static const void * link_addresses_004b3560[3] CCM1Q_DATA_AT(004b3560) = { ref_data_004ab1e8_004ab1e8, ref_data_004aaf88_004aaf88, ref_a_move_wrl_004b24c0 };
static uint8_t alignment_004b356c[4] CCM1Q_DATA_AT(004b356c) = {0};
static uint8_t record_bytes_004b3570[8] CCM1Q_DATA_AT(004b3570) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x33, 0x00, 0x00 };
static const void * link_addresses_004b3578[3] CCM1Q_DATA_AT(004b3578) = { ref_data_004a95a0_004a95a0, ref_data_004a9cf0_004a9cf0, ref_a_sub_lll_004b24d0 };
static uint8_t alignment_004b3584[4] CCM1Q_DATA_AT(004b3584) = {0};
static uint8_t record_bytes_004b3588[8] CCM1Q_DATA_AT(004b3588) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x33, 0x00, 0x00 };
static const void * link_addresses_004b3590[3] CCM1Q_DATA_AT(004b3590) = { ref_data_004a95a0_004a95a0, ref_data_004aaf88_004aaf88, ref_a_move_wrl_004b24c0 };
static uint8_t alignment_004b359c[4] CCM1Q_DATA_AT(004b359c) = {0};
static uint8_t record_bytes_004b35a0[8] CCM1Q_DATA_AT(004b35a0) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x33, 0x00, 0xff };
static const void * link_addresses_004b35a8[3] CCM1Q_DATA_AT(004b35a8) = { ref_data_004aad28_004aad28, ref_data_004a95f8_004a95f8, ref_a_move_ll2_a7_move_l_1_004b27f0 };
static uint8_t alignment_004b35b4[4] CCM1Q_DATA_AT(004b35b4) = {0};
static uint8_t record_bytes_004b35b8[8] CCM1Q_DATA_AT(004b35b8) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x33, 0x02, 0x00 };
static const void * link_addresses_004b35c0[3] CCM1Q_DATA_AT(004b35c0) = { ref_data_004a93b8_004a93b8, ref_data_004a9d60_004a9d60, ref_a_moveq_lrl_004b2500 };
static uint8_t alignment_004b35cc[4] CCM1Q_DATA_AT(004b35cc) = {0};
static uint8_t record_bytes_004b35d0[8] CCM1Q_DATA_AT(004b35d0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x33, 0x02, 0x00 };
static const void * link_addresses_004b35d8[3] CCM1Q_DATA_AT(004b35d8) = { ref_data_004ab240_004ab240, ref_data_004a9cf0_004a9cf0, ref_a_clr_ll_004b24a0 };
static uint8_t alignment_004b35e4[4] CCM1Q_DATA_AT(004b35e4) = {0};
static uint8_t record_bytes_004b35e8[8] CCM1Q_DATA_AT(004b35e8) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x33, 0x02, 0x09 };
static const void * link_addresses_004b35f0[3] CCM1Q_DATA_AT(004b35f0) = { ref_data_004ab240_004ab240, ref_data_004a9d60_004a9d60, ref_a_imoveq_lr1_zmove_004b2510 };
static uint8_t alignment_004b35fc[4] CCM1Q_DATA_AT(004b35fc) = {0};
static uint8_t record_bytes_004b3600[8] CCM1Q_DATA_AT(004b3600) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x33, 0x02, 0x00 };
static const void * link_addresses_004b3608[3] CCM1Q_DATA_AT(004b3608) = { ref_data_004ab240_004ab240, ref_data_004aafa8_004aafa8, ref_a_move_lrl_004b24e0 };
static uint8_t alignment_004b3614[4] CCM1Q_DATA_AT(004b3614) = {0};
static uint8_t record_bytes_004b3618[8] CCM1Q_DATA_AT(004b3618) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x33, 0x00, 0x00 };
static const void * link_addresses_004b3620[3] CCM1Q_DATA_AT(004b3620) = { ref_data_004a95c0_004a95c0, ref_data_004a9cf0_004a9cf0, ref_a_sub_lll_004b24d0 };
static uint8_t alignment_004b362c[4] CCM1Q_DATA_AT(004b362c) = {0};
static uint8_t record_bytes_004b3630[8] CCM1Q_DATA_AT(004b3630) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x33, 0x00, 0x00 };
static const void * link_addresses_004b3638[3] CCM1Q_DATA_AT(004b3638) = { ref_data_004a95c0_004a95c0, ref_data_004a9d70_004a9d70, ref_a_move_wrl_0_004b24f0 };
static uint8_t alignment_004b3644[4] CCM1Q_DATA_AT(004b3644) = {0};
static uint8_t record_bytes_004b3648[8] CCM1Q_DATA_AT(004b3648) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x33, 0x00, 0x00 };
static const void * link_addresses_004b3650[3] CCM1Q_DATA_AT(004b3650) = { ref_data_004a95c0_004a95c0, ref_data_004aafa8_004aafa8, ref_a_move_lrl_004b24e0 };
static uint8_t alignment_004b365c[4] CCM1Q_DATA_AT(004b365c) = {0};
static uint8_t record_bytes_004b3660[8] CCM1Q_DATA_AT(004b3660) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x33, 0x00, 0xff };
static const void * link_addresses_004b3668[3] CCM1Q_DATA_AT(004b3668) = { ref_data_004aad28_004aad28, ref_data_004a9608_004a9608, ref_a_move_ll2_a7_move_l_2_004b2878 };
static uint8_t record_bytes_004b3674[12] CCM1Q_DATA_AT(004b3674) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x33, 0x00, 0x00 };
static const void * link_addresses_004b3680[3] CCM1Q_DATA_AT(004b3680) = { ref_data_004ab298_004ab298, ref_data_004a9e10_004a9e10, ref_a_move_lrl_0_004b2538 };
static uint8_t record_bytes_004b368c[12] CCM1Q_DATA_AT(004b368c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x33, 0x00, 0x00 };
static const void * link_addresses_004b3698[3] CCM1Q_DATA_AT(004b3698) = { ref_data_004ab298_004ab298, ref_data_004aafc8_004aafc8, ref_a_move_lrl_004b24e0 };
static uint8_t record_bytes_004b36a4[12] CCM1Q_DATA_AT(004b36a4) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x33, 0x00, 0x00 };
static const void * link_addresses_004b36b0[3] CCM1Q_DATA_AT(004b36b0) = { ref_data_004ab2a8_004ab2a8, ref_data_004a9e18_004a9e18, ref_a_move_lr1_lmove_lr_004b2548 };
static uint8_t record_bytes_004b36bc[12] CCM1Q_DATA_AT(004b36bc) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x33, 0x00, 0x00 };
static const void * link_addresses_004b36c8[3] CCM1Q_DATA_AT(004b36c8) = { ref_data_004ab2a8_004ab2a8, ref_data_004aafe0_004aafe0, ref_a_move_lrlmove_lrx_004b2570 };
static uint8_t alignment_004b36d4[4] CCM1Q_DATA_AT(004b36d4) = {0};
static uint8_t record_bytes_004b36d8[8] CCM1Q_DATA_AT(004b36d8) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x33, 0x00, 0x00 };
static const void * link_addresses_004b36e0[3] CCM1Q_DATA_AT(004b36e0) = { ref_data_004a9258_004a9258, ref_data_004ab3b8_004ab3b8, ref_a_lea_rl_004b2608 };
static uint8_t alignment_004b36ec[4] CCM1Q_DATA_AT(004b36ec) = {0};
static uint8_t record_bytes_004b36f0[8] CCM1Q_DATA_AT(004b36f0) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x33, 0x00, 0x08 };
static const void * link_addresses_004b36f8[3] CCM1Q_DATA_AT(004b36f8) = { ref_data_004ab1e8_004ab1e8, ref_data_004ab3b8_004ab3b8, ref_a_lea_r1_move_w1_l_004b2618 };
static uint8_t alignment_004b3704[4] CCM1Q_DATA_AT(004b3704) = {0};
static uint8_t record_bytes_004b3708[8] CCM1Q_DATA_AT(004b3708) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x33, 0x00, 0x08 };
static const void * link_addresses_004b3710[3] CCM1Q_DATA_AT(004b3710) = { ref_data_004ab240_004ab240, ref_data_004ab3b8_004ab3b8, ref_a_lea_r1_move_l1_l_004b2638 };
static uint8_t alignment_004b371c[4] CCM1Q_DATA_AT(004b371c) = {0};
static uint8_t record_bytes_004b3720[8] CCM1Q_DATA_AT(004b3720) = { 0xf0, 0x0c, 0x30, 0x00, 0x00, 0x33, 0x00, 0x00 };
static const void * link_addresses_004b3728[3] CCM1Q_DATA_AT(004b3728) = { ref_data_004a9258_004a9258, ref_data_004aa7f8_004aa7f8, ref_a_move_lrglglea_gp_004b2658 };
static uint8_t alignment_004b3734[4] CCM1Q_DATA_AT(004b3734) = {0};
static uint8_t record_bytes_004b3738[8] CCM1Q_DATA_AT(004b3738) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x33, 0x00, 0x08 };
static const void * link_addresses_004b3740[3] CCM1Q_DATA_AT(004b3740) = { ref_data_004ab1e8_004ab1e8, ref_data_004aa7f8_004aa7f8, ref_a_move_lrg1_glea_gp_004b2680 };
static uint8_t alignment_004b374c[4] CCM1Q_DATA_AT(004b374c) = {0};
static uint8_t record_bytes_004b3750[8] CCM1Q_DATA_AT(004b3750) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x33, 0x00, 0x08 };
static const void * link_addresses_004b3758[3] CCM1Q_DATA_AT(004b3758) = { ref_data_004ab240_004ab240, ref_data_004aa7f8_004aa7f8, ref_a_move_lrg1_glea_gp_0_004b26b8 };
static uint8_t record_bytes_004b3764[12] CCM1Q_DATA_AT(004b3764) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x01, 0x33, 0x00, 0x00 };
static const void * link_addresses_004b3770[3] CCM1Q_DATA_AT(004b3770) = { ref_data_004ab350_004ab350, ref_data_004ab338_004ab338, ref_a_move_brl_004b24b0 };
static uint8_t record_bytes_004b377c[12] CCM1Q_DATA_AT(004b377c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x02, 0x33, 0x00, 0x00 };
static const void * link_addresses_004b3788[3] CCM1Q_DATA_AT(004b3788) = { ref_data_004aac70_004aac70, ref_data_004aac70_004aac70, ref_a_move_brz1_l1_move_004b29a0 };
static uint8_t record_bytes_004b3794[12] CCM1Q_DATA_AT(004b3794) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x03, 0x33, 0x00, 0x00 };
static const void * link_addresses_004b37a0[3] CCM1Q_DATA_AT(004b37a0) = { ref_data_004aac70_004aac70, ref_data_004aac70_004aac70, ref_a_move_brz1_l1_move_0_004b29e8 };
static uint8_t record_bytes_004b37ac[12] CCM1Q_DATA_AT(004b37ac) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x04, 0x33, 0x00, 0x00 };
static const void * link_addresses_004b37b8[3] CCM1Q_DATA_AT(004b37b8) = { ref_data_004aac70_004aac70, ref_data_004aac70_004aac70, ref_a_move_brz1_l1_move_1_004b2a48 };
static uint8_t record_bytes_004b37c4[12] CCM1Q_DATA_AT(004b37c4) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x05, 0x33, 0x00, 0x01 };
static const void * link_addresses_004b37d0[3] CCM1Q_DATA_AT(004b37d0) = { ref_data_004aac70_004aac70, ref_data_004aac70_004aac70, ref_a_move_ll11_gmove_b_004b2ac0 };
static uint8_t record_bytes_004b37dc[12] CCM1Q_DATA_AT(004b37dc) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x06, 0x33, 0x00, 0x01 };
static const void * link_addresses_004b37e8[3] CCM1Q_DATA_AT(004b37e8) = { ref_data_004aac70_004aac70, ref_data_004aac70_004aac70, ref_a_move_ll1_gmove_br_004b2b10 };
static uint8_t record_bytes_004b37f4[12] CCM1Q_DATA_AT(004b37f4) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x07, 0x33, 0x00, 0x00 };
static const void * link_addresses_004b3800[3] CCM1Q_DATA_AT(004b3800) = { ref_data_004ab350_004ab350, ref_data_004ab338_004ab338, ref_a_move_wrl_004b24c0 };
static uint8_t record_bytes_004b380c[12] CCM1Q_DATA_AT(004b380c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x08, 0x33, 0x00, 0x00 };
static const void * link_addresses_004b3818[3] CCM1Q_DATA_AT(004b3818) = { ref_data_004ab350_004ab350, ref_data_004ab338_004ab338, ref_a_move_lrl_004b24e0 };
static uint8_t record_bytes_004b3824[12] CCM1Q_DATA_AT(004b3824) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x09, 0x33, 0x00, 0x00 };
static const void * link_addresses_004b3830[3] CCM1Q_DATA_AT(004b3830) = { ref_data_004aac70_004aac70, ref_data_004aac70_004aac70, ref_a_move_lrz1_l1_move_004b2b68 };
static uint8_t record_bytes_004b383c[12] CCM1Q_DATA_AT(004b383c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x0a, 0x33, 0x00, 0x00 };
static const void * link_addresses_004b3848[3] CCM1Q_DATA_AT(004b3848) = { ref_data_004aac70_004aac70, ref_data_004aac70_004aac70, ref_a_move_lrz1_l1_move_0_004b2bb0 };
static uint8_t record_bytes_004b3854[12] CCM1Q_DATA_AT(004b3854) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x0b, 0x33, 0x00, 0x00 };
static const void * link_addresses_004b3860[3] CCM1Q_DATA_AT(004b3860) = { ref_data_004aac70_004aac70, ref_data_004aac70_004aac70, ref_a_move_lrz1_l1_move_1_004b2bf8 };
static uint8_t record_bytes_004b386c[12] CCM1Q_DATA_AT(004b386c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x0c, 0x33, 0x00, 0x00 };
static const void * link_addresses_004b3878[3] CCM1Q_DATA_AT(004b3878) = { ref_data_004aac70_004aac70, ref_data_004aac70_004aac70, ref_a_move_lrz1_l1_move_2_004b2c58 };
static uint8_t record_bytes_004b3884[12] CCM1Q_DATA_AT(004b3884) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x0d, 0x33, 0x00, 0x01 };
static const void * link_addresses_004b3890[3] CCM1Q_DATA_AT(004b3890) = { ref_data_004aac70_004aac70, ref_data_004aac70_004aac70, ref_a_move_ll2411_gmov_004b2cb8 };
static uint8_t record_bytes_004b389c[12] CCM1Q_DATA_AT(004b389c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x0e, 0x33, 0x00, 0x01 };
static const void * link_addresses_004b38a8[3] CCM1Q_DATA_AT(004b38a8) = { ref_data_004aac70_004aac70, ref_data_004aac70_004aac70, ref_a_move_ll241_gmove_004b2d28 };
static uint8_t record_bytes_004b38b4[12] CCM1Q_DATA_AT(004b38b4) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x0f, 0x33, 0x00, 0x01 };
static const void * link_addresses_004b38c0[3] CCM1Q_DATA_AT(004b38c0) = { ref_data_004aac70_004aac70, ref_data_004aac70_004aac70, ref_a_move_ll411_gmove_004b2da0 };
static uint8_t alignment_004b38cc[4] CCM1Q_DATA_AT(004b38cc) = {0};
static uint8_t record_bytes_004b38d0[8] CCM1Q_DATA_AT(004b38d0) = { 0x00, 0x00, 0x08, 0x00, 0x10, 0x33, 0x00, 0x01 };
static const void * link_addresses_004b38d8[3] CCM1Q_DATA_AT(004b38d8) = { ref_data_004aac70_004aac70, ref_data_004aac70_004aac70, ref_a_move_ll41_gmove_l_004b2df8 };
static uint8_t alignment_004b38e4[4] CCM1Q_DATA_AT(004b38e4) = {0};
static const void * assign_rules[4] CCM1Q_DATA_AT(004b38e8) = {
    ref_data_004b34c8_004b34c8, ref_data_004b34e0_004b34e0, ref_data_004b34f8_004b34f8,
    ref_data_004b3510_004b3510,
};
static const void * link_addresses_004b38f8[7] CCM1Q_DATA_AT(004b38f8) = {
    ref_data_004b3528_004b3528, ref_data_004b3540_004b3540, ref_data_004b3558_004b3558,
    ref_data_004b3570_004b3570, ref_data_004b3588_004b3588, ref_data_004b35a0_004b35a0,
    ref_data_004b35b8_004b35b8,
};
static const void * link_addresses_004b3914[33] CCM1Q_DATA_AT(004b3914) = {
    ref_data_004b35d0_004b35d0, ref_data_004b35e8_004b35e8, ref_data_004b3600_004b3600,
    ref_data_004b3618_004b3618, ref_data_004b3630_004b3630, ref_data_004b3648_004b3648,
    ref_data_004b3660_004b3660, ref_data_004b3678_004b3678, ref_data_004b3690_004b3690,
    ref_data_004b36a8_004b36a8, ref_data_004b36c0_004b36c0, ref_data_004b36d8_004b36d8,
    ref_data_004b36f0_004b36f0, ref_data_004b3708_004b3708, ref_data_004b3720_004b3720,
    ref_data_004b3738_004b3738, ref_data_004b3750_004b3750, ref_data_004b3768_004b3768,
    ref_data_004b3780_004b3780, ref_data_004b3798_004b3798, ref_data_004b37b0_004b37b0,
    ref_data_004b37c8_004b37c8, ref_data_004b37e0_004b37e0, ref_data_004b37f8_004b37f8,
    ref_data_004b3810_004b3810, ref_data_004b3828_004b3828, ref_data_004b3840_004b3840,
    ref_data_004b3858_004b3858, ref_data_004b3870_004b3870, ref_data_004b3888_004b3888,
    ref_data_004b38a0_004b38a0, ref_data_004b38b8_004b38b8, ref_data_004b38d0_004b38d0,
};
static const void * link_address_004b3998 CCM1Q_DATA_AT(004b3998) = ref_data_004b38d0_004b38d0;
static const void * link_address_004b399c CCM1Q_DATA_AT(004b399c) = ref_data_004b38d0_004b38d0;
static uint32_t assign_rules_46 CCM1Q_DATA_AT(004b39a0) = 0;
static uint32_t assign_rules_47 CCM1Q_DATA_AT(004b39a4) = 0;
static uint32_t assign_rules_48 CCM1Q_DATA_AT(004b39a8) = 0;
static uint32_t assign_rules_49 CCM1Q_DATA_AT(004b39ac) = 0;
static uint32_t assign_rules_50 CCM1Q_DATA_AT(004b39b0) = 0;
static uint32_t assign_rules_51 CCM1Q_DATA_AT(004b39b4) = 0;
static uint32_t assign_rules_52 CCM1Q_DATA_AT(004b39b8) = 0;
static uint32_t assign_rules_53 CCM1Q_DATA_AT(004b39bc) = 0;
static uint32_t assign_rules_54 CCM1Q_DATA_AT(004b39c0) = 0;
static uint32_t assign_rules_55 CCM1Q_DATA_AT(004b39c4) = 0;
static uint8_t alignment_004b39c8[8] CCM1Q_DATA_AT(004b39c8) = {0};
static uint8_t record_bytes_004b39d0[8] CCM1Q_DATA_AT(004b39d0) = { 0x00, 0xe0, 0x07, 0x00, 0x00, 0x33, 0x00, 0x00 };
static const void * link_addresses_004b39d8[3] CCM1Q_DATA_AT(004b39d8) = { ref_data_004ab3b0_004ab3b0, ref_data_004a9cf0_004a9cf0, ref_a_bfclr_lol_004b3490 };
static uint8_t alignment_004b39e4[4] CCM1Q_DATA_AT(004b39e4) = {0};
static uint8_t record_bytes_004b39e8[8] CCM1Q_DATA_AT(004b39e8) = { 0x00, 0xe0, 0x07, 0x00, 0x00, 0x33, 0x02, 0x00 };
static const void * link_addresses_004b39f0[3] CCM1Q_DATA_AT(004b39f0) = { ref_data_004ab3b0_004ab3b0, ref_data_004a9230_004a9230, ref_a_bfins_rlol_004b3478 };
static uint8_t alignment_004b39fc[4] CCM1Q_DATA_AT(004b39fc) = {0};
static uint8_t fmovecr_x_0f_assign_rule[8] CCM1Q_DATA_AT(004b3a00) = { 0x00, 0x03, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x00 };
static const void * link_addresses_004b3a08[3] CCM1Q_DATA_AT(004b3a08) = { ref_data_004a9288_004a9288, ref_data_004a9df8_004a9df8, ref_a_fmovecr_x0x0f_l_004b25b8 };
static uint8_t alignment_004b3a14[4] CCM1Q_DATA_AT(004b3a14) = {0};
static uint8_t fmovecr_x_32_assign_rule[8] CCM1Q_DATA_AT(004b3a18) = { 0x00, 0x03, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x00 };
static const void * link_addresses_004b3a20[3] CCM1Q_DATA_AT(004b3a20) = { ref_data_004a9288_004a9288, ref_data_004a9e00_004a9e00, ref_a_fmovecr_x0x32_l_004b25d0 };
static uint8_t alignment_004b3a2c[4] CCM1Q_DATA_AT(004b3a2c) = {0};
static uint8_t fmove_s_load_assign_rule[8] CCM1Q_DATA_AT(004b3a30) = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x00 };
static const void * link_addresses_004b3a38[3] CCM1Q_DATA_AT(004b3a38) = { ref_data_004a9648_004a9648, ref_data_004aafe8_004aafe8, ref_a_fmove_srl_004b2598 };
static uint8_t alignment_004b3a44[4] CCM1Q_DATA_AT(004b3a44) = {0};
static uint8_t fmove_s_store_assign_rule[8] CCM1Q_DATA_AT(004b3a48) = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x00 };
static const void * link_addresses_004b3a50[3] CCM1Q_DATA_AT(004b3a50) = { ref_data_004ab018_004ab018, ref_data_004a9648_004a9648, ref_a_fmove_srl_004b2598 };
static uint8_t alignment_004b3a5c[4] CCM1Q_DATA_AT(004b3a5c) = {0};
static uint8_t fmove_s_immediate_assign_rule[8] CCM1Q_DATA_AT(004b3a60) = { 0x00, 0x02, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x00 };
static const void * link_addresses_004b3a68[3] CCM1Q_DATA_AT(004b3a68) = { ref_data_004a9650_004a9650, ref_data_004a9e08_004a9e08, ref_a_fmove_srl_0_004b25a8 };
static uint8_t alignment_004b3a74[4] CCM1Q_DATA_AT(004b3a74) = {0};
static uint8_t fmove_d_load_assign_rule[8] CCM1Q_DATA_AT(004b3a78) = { 0x00, 0x02, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x00 };
static const void * link_addresses_004b3a80[3] CCM1Q_DATA_AT(004b3a80) = { ref_data_004a9650_004a9650, ref_data_004ab000_004ab000, ref_a_fmove_drl_004b25e8 };
static uint8_t alignment_004b3a8c[4] CCM1Q_DATA_AT(004b3a8c) = {0};
static uint8_t fmove_d_store_assign_rule[8] CCM1Q_DATA_AT(004b3a90) = { 0x00, 0x02, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x00 };
static const void * link_addresses_004b3a98[3] CCM1Q_DATA_AT(004b3a98) = { ref_data_004ab028_004ab028, ref_data_004a9650_004a9650, ref_a_fmove_drl_004b25e8 };
static uint8_t alignment_004b3aa4[4] CCM1Q_DATA_AT(004b3aa4) = {0};
static uint8_t fmove_x_assign_rule[8] CCM1Q_DATA_AT(004b3aa8) = { 0x00, 0x03, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x00 };
static const void * link_addresses_004b3ab0[3] CCM1Q_DATA_AT(004b3ab0) = { ref_data_004a9288_004a9288, ref_data_004a9288_004a9288, ref_a_fmove_xrl_004b25f8 };
static uint8_t alignment_004b3abc[4] CCM1Q_DATA_AT(004b3abc) = {0};
static uint8_t fmove_s_through_d0_assign_rule[8] CCM1Q_DATA_AT(004b3ac0) = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x33, 0x00, 0xff };
static const void * link_addresses_004b3ac8[3] CCM1Q_DATA_AT(004b3ac8) = { ref_data_004aad28_004aad28, ref_data_004a9648_004a9648, ref_a_move_ld0_a7_move_l_004b2900 };
static uint8_t alignment_004b3ad4[4] CCM1Q_DATA_AT(004b3ad4) = {0};
static uint8_t fmove_d_through_d0_assign_rule[8] CCM1Q_DATA_AT(004b3ad8) = { 0x00, 0x02, 0x00, 0x00, 0x00, 0x33, 0x00, 0xff };
static const void * link_addresses_004b3ae0[3] CCM1Q_DATA_AT(004b3ae0) = { ref_data_004aad28_004aad28, ref_data_004a9650_004a9650, ref_a_move_ld0_a7_move_l_0_004b2950 };
static uint8_t alignment_004b3aec[4] CCM1Q_DATA_AT(004b3aec) = {0};
static uint8_t record_bytes_004b3af0[8] CCM1Q_DATA_AT(004b3af0) = { 0x0c, 0x00, 0x00, 0x00, 0x00, 0x33, 0x02, 0x00 };
static const void * link_addresses_004b3af8[3] CCM1Q_DATA_AT(004b3af8) = { ref_data_004a92f8_004a92f8, ref_data_004a9cf0_004a9cf0, ref_a_clr_bl_004b2480 };
static uint8_t alignment_004b3b04[4] CCM1Q_DATA_AT(004b3b04) = {0};
static uint8_t record_bytes_004b3b08[8] CCM1Q_DATA_AT(004b3b08) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x33, 0x02, 0x00 };
static const void * link_addresses_004b3b10[3] CCM1Q_DATA_AT(004b3b10) = { ref_data_004a9358_004a9358, ref_data_004a9cf0_004a9cf0, ref_a_clr_wl_004b2490 };
static uint8_t alignment_004b3b1c[4] CCM1Q_DATA_AT(004b3b1c) = {0};
static uint8_t record_bytes_004b3b20[8] CCM1Q_DATA_AT(004b3b20) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x33, 0x02, 0x00 };
static const void * link_addresses_004b3b28[3] CCM1Q_DATA_AT(004b3b28) = { ref_data_004a93b8_004a93b8, ref_data_004a9cf0_004a9cf0, ref_a_moveq_lrl_004b2500 };
static uint8_t record_bytes_004b3b34[12] CCM1Q_DATA_AT(004b3b34) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x48, 0x00, 0x00 };
static const void * link_addresses_004b3b40[3] CCM1Q_DATA_AT(004b3b40) = { ref_data_004ab4b8_004ab4b8, ref_data_004ab4b0_004ab4b0, ref_data_004a8d78_004a8d78 };
static uint8_t alignment_004b3b4c[4] CCM1Q_DATA_AT(004b3b4c) = {0};
static const void * link_address_004b3b50 CCM1Q_DATA_AT(004b3b50) = ref_data_004b3b38_004b3b38;
static uint8_t alignment_004b3b54[4] CCM1Q_DATA_AT(004b3b54) = {0};
static uint8_t record_bytes_004b3b58[8] CCM1Q_DATA_AT(004b3b58) = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x33, 0x00, 0x05 };
static const void * link_addresses_004b3b60[3] CCM1Q_DATA_AT(004b3b60) = { ref_data_004ab4c0_004ab4c0, ref_data_004b3b50_004b3b50, ref_a_xnadds_yj3_004b2e50 };
static uint8_t record_bytes_004b3b6c[12] CCM1Q_DATA_AT(004b3b6c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x33, 0x00, 0x05 };
static const void * link_addresses_004b3b78[3] CCM1Q_DATA_AT(004b3b78) = { ref_data_004ab4c0_004ab4c0, ref_data_004b3b50_004b3b50, ref_a_xnaddd_yj3_004b2e68 };
static uint8_t alignment_004b3b84[4] CCM1Q_DATA_AT(004b3b84) = {0};
static const void * link_addresses_004b3b88[2] CCM1Q_DATA_AT(004b3b88) = { ref_data_004b3b58_004b3b58, ref_data_004b3b70_004b3b70 };
static uint8_t record_bytes_004b3b90[16] CCM1Q_DATA_AT(004b3b90) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00,
    0x00, 0x49, 0x00, 0x00,
};
static const void * link_addresses_004b3ba0[3] CCM1Q_DATA_AT(004b3ba0) = { ref_data_004ab4b8_004ab4b8, ref_data_004ab4b0_004ab4b0, ref_data_004a8d78_004a8d78 };
static uint8_t alignment_004b3bac[4] CCM1Q_DATA_AT(004b3bac) = {0};
static const void * link_address_004b3bb0 CCM1Q_DATA_AT(004b3bb0) = ref_data_004b3b98_004b3b98;
static uint8_t alignment_004b3bb4[4] CCM1Q_DATA_AT(004b3bb4) = {0};
static uint8_t record_bytes_004b3bb8[8] CCM1Q_DATA_AT(004b3bb8) = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x33, 0x00, 0x05 };
static const void * link_addresses_004b3bc0[3] CCM1Q_DATA_AT(004b3bc0) = { ref_data_004ab4c0_004ab4c0, ref_data_004b3bb0_004b3bb0, ref_a_xnsubs_yj3_004b2e80 };
static uint8_t record_bytes_004b3bcc[12] CCM1Q_DATA_AT(004b3bcc) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x33, 0x00, 0x05 };
static const void * link_addresses_004b3bd8[3] CCM1Q_DATA_AT(004b3bd8) = { ref_data_004ab4c0_004ab4c0, ref_data_004b3bb0_004b3bb0, ref_a_xnsubd_yj3_004b2e98 };
static uint8_t alignment_004b3be4[4] CCM1Q_DATA_AT(004b3be4) = {0};
static const void * link_addresses_004b3be8[2] CCM1Q_DATA_AT(004b3be8) = { ref_data_004b3bb8_004b3bb8, ref_data_004b3bd0_004b3bd0 };
static uint8_t record_bytes_004b3bf0[16] CCM1Q_DATA_AT(004b3bf0) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00,
    0x00, 0x4a, 0x00, 0x00,
};
static const void * link_addresses_004b3c00[3] CCM1Q_DATA_AT(004b3c00) = { ref_data_004ab4b8_004ab4b8, ref_data_004ab4b0_004ab4b0, ref_data_004a8d78_004a8d78 };
static uint8_t alignment_004b3c0c[4] CCM1Q_DATA_AT(004b3c0c) = {0};
static const void * link_address_004b3c10 CCM1Q_DATA_AT(004b3c10) = ref_data_004b3bf8_004b3bf8;
static uint8_t alignment_004b3c14[4] CCM1Q_DATA_AT(004b3c14) = {0};
static uint8_t record_bytes_004b3c18[8] CCM1Q_DATA_AT(004b3c18) = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x33, 0x00, 0x05 };
static const void * link_addresses_004b3c20[3] CCM1Q_DATA_AT(004b3c20) = { ref_data_004ab4c0_004ab4c0, ref_data_004b3c10_004b3c10, ref_a_xnmuls_yj3_004b2eb0 };
static uint8_t record_bytes_004b3c2c[12] CCM1Q_DATA_AT(004b3c2c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x33, 0x00, 0x05 };
static const void * link_addresses_004b3c38[3] CCM1Q_DATA_AT(004b3c38) = { ref_data_004ab4c0_004ab4c0, ref_data_004b3c10_004b3c10, ref_a_xnmuld_yj3_004b2ec8 };
static uint8_t alignment_004b3c44[4] CCM1Q_DATA_AT(004b3c44) = {0};
static const void * link_addresses_004b3c48[2] CCM1Q_DATA_AT(004b3c48) = { ref_data_004b3c18_004b3c18, ref_data_004b3c30_004b3c30 };
static uint8_t record_bytes_004b3c50[16] CCM1Q_DATA_AT(004b3c50) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x04, 0x10, 0x00,
    0x00, 0x4c, 0x00, 0x00,
};
static const void * link_addresses_004b3c60[3] CCM1Q_DATA_AT(004b3c60) = { ref_data_004ab0c8_004ab0c8, ref_data_004ab0c8_004ab0c8, ref_a_lr_3_004b470c };
static uint8_t alignment_004b3c6c[4] CCM1Q_DATA_AT(004b3c6c) = {0};
static uint8_t record_bytes_004b3c70[8] CCM1Q_DATA_AT(004b3c70) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x4c, 0x00, 0x00 };
static const void * link_addresses_004b3c78[3] CCM1Q_DATA_AT(004b3c78) = { ref_data_004ab0c0_004ab0c0, ref_data_004ab0c0_004ab0c0, ref_a_lr_4_004b4718 };
static uint8_t alignment_004b3c84[4] CCM1Q_DATA_AT(004b3c84) = {0};
static const void * link_address_004b3c88 CCM1Q_DATA_AT(004b3c88) = ref_data_004b3c58_004b3c58;
static uint8_t alignment_004b3c8c[4] CCM1Q_DATA_AT(004b3c8c) = {0};
static const void * link_address_004b3c90 CCM1Q_DATA_AT(004b3c90) = ref_data_004b3c70_004b3c70;
static uint8_t alignment_004b3c94[4] CCM1Q_DATA_AT(004b3c94) = {0};
static uint8_t record_bytes_004b3c98[8] CCM1Q_DATA_AT(004b3c98) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x33, 0x02, 0x01 };
static const void * link_addresses_004b3ca0[3] CCM1Q_DATA_AT(004b3ca0) = { ref_data_004a9358_004a9358, ref_data_004b3c88_004b3c88, ref_a_clr_wlmove_br1_lc_004b33a8 };
static uint8_t alignment_004b3cac[4] CCM1Q_DATA_AT(004b3cac) = {0};
static uint8_t record_bytes_004b3cb0[8] CCM1Q_DATA_AT(004b3cb0) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x33, 0x02, 0x01 };
static const void * link_addresses_004b3cb8[3] CCM1Q_DATA_AT(004b3cb8) = { ref_data_004a9358_004a9358, ref_data_004b3c90_004b3c90, ref_a_move_br1_lext_wlm_004b33f0 };
static uint8_t alignment_004b3cc4[4] CCM1Q_DATA_AT(004b3cc4) = {0};
static const void * mul_bytes_rules[2] CCM1Q_DATA_AT(004b3cc8) = { ref_data_004b3c98_004b3c98, ref_data_004b3cb0_004b3cb0 };
static uint8_t record_bytes_004b3cd0[16] CCM1Q_DATA_AT(004b3cd0) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0x08, 0x20, 0x00,
    0x00, 0x4d, 0x00, 0x00,
};
static const void * link_addresses_004b3ce0[3] CCM1Q_DATA_AT(004b3ce0) = { ref_data_004ab128_004ab128, ref_data_004ab128_004ab128, ref_a_lr_5_004b4724 };
static uint8_t alignment_004b3cec[4] CCM1Q_DATA_AT(004b3cec) = {0};
static uint8_t record_bytes_004b3cf0[8] CCM1Q_DATA_AT(004b3cf0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x4d, 0x00, 0x00 };
static const void * link_addresses_004b3cf8[3] CCM1Q_DATA_AT(004b3cf8) = { ref_data_004ab120_004ab120, ref_data_004ab120_004ab120, ref_a_lr_6_004b4730 };
static uint8_t alignment_004b3d04[4] CCM1Q_DATA_AT(004b3d04) = {0};
static const void * link_address_004b3d08 CCM1Q_DATA_AT(004b3d08) = ref_data_004b3cd8_004b3cd8;
static uint8_t alignment_004b3d0c[4] CCM1Q_DATA_AT(004b3d0c) = {0};
static const void * link_address_004b3d10 CCM1Q_DATA_AT(004b3d10) = ref_data_004b3cf0_004b3cf0;
static uint8_t alignment_004b3d14[4] CCM1Q_DATA_AT(004b3d14) = {0};
static uint8_t record_bytes_004b3d18[8] CCM1Q_DATA_AT(004b3d18) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x33, 0x02, 0x00 };
static const void * link_addresses_004b3d20[3] CCM1Q_DATA_AT(004b3d20) = { ref_data_004a93b8_004a93b8, ref_data_004b3d08_004b3d08, ref_a_move_wr1_lmulu_wr_004b3438 };
static uint8_t alignment_004b3d2c[4] CCM1Q_DATA_AT(004b3d2c) = {0};
static uint8_t record_bytes_004b3d30[8] CCM1Q_DATA_AT(004b3d30) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x33, 0x02, 0x00 };
static const void * link_addresses_004b3d38[3] CCM1Q_DATA_AT(004b3d38) = { ref_data_004a93b8_004a93b8, ref_data_004b3d10_004b3d10, ref_a_move_wr1_lmuls_wr_004b3458 };
static uint8_t alignment_004b3d44[4] CCM1Q_DATA_AT(004b3d44) = {0};
static const void * mul_words_rules[2] CCM1Q_DATA_AT(004b3d48) = { ref_data_004b3d18_004b3d18, ref_data_004b3d30_004b3d30 };
static uint8_t record_bytes_004b3d50[16] CCM1Q_DATA_AT(004b3d50) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00,
    0x00, 0x4b, 0x00, 0x00,
};
static const void * link_addresses_004b3d60[3] CCM1Q_DATA_AT(004b3d60) = { ref_data_004ab4b8_004ab4b8, ref_data_004ab4b0_004ab4b0, ref_data_004a8d78_004a8d78 };
static uint8_t alignment_004b3d6c[4] CCM1Q_DATA_AT(004b3d6c) = {0};
static const void * link_address_004b3d70 CCM1Q_DATA_AT(004b3d70) = ref_data_004b3d58_004b3d58;
static uint8_t alignment_004b3d74[4] CCM1Q_DATA_AT(004b3d74) = {0};
static uint8_t record_bytes_004b3d78[8] CCM1Q_DATA_AT(004b3d78) = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x33, 0x00, 0x05 };
static const void * link_addresses_004b3d80[3] CCM1Q_DATA_AT(004b3d80) = { ref_data_004ab4c0_004ab4c0, ref_data_004b3d70_004b3d70, ref_a_xndivs_yj3_004b2ee0 };
static uint8_t record_bytes_004b3d8c[12] CCM1Q_DATA_AT(004b3d8c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x33, 0x00, 0x05 };
static const void * link_addresses_004b3d98[3] CCM1Q_DATA_AT(004b3d98) = { ref_data_004ab4c0_004ab4c0, ref_data_004b3d70_004b3d70, ref_a_xndivd_yj3_004b2ef8 };
static uint8_t alignment_004b3da4[4] CCM1Q_DATA_AT(004b3da4) = {0};
static const void * link_addresses_004b3da8[2] CCM1Q_DATA_AT(004b3da8) = { ref_data_004b3d78_004b3d78, ref_data_004b3d90_004b3d90 };
static uint8_t record_bytes_004b3db0[48] CCM1Q_DATA_AT(004b3db0) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00,
};
static const void * link_address_004b3de0 CCM1Q_DATA_AT(004b3de0) = ref_data_004ab4b0_004ab4b0;
static uint8_t alignment_004b3de4[4] CCM1Q_DATA_AT(004b3de4) = {0};
static const void * link_address_004b3de8 CCM1Q_DATA_AT(004b3de8) = ref_data_004a8d78_004a8d78;
static uint8_t alignment_004b3dec[4] CCM1Q_DATA_AT(004b3dec) = {0};
static const void * link_address_004b3df0 CCM1Q_DATA_AT(004b3df0) = ref_data_004b3dd8_004b3dd8;
static uint8_t record_bytes_004b3df4[12] CCM1Q_DATA_AT(004b3df4) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x33, 0x00, 0x05 };
static const void * link_addresses_004b3e00[3] CCM1Q_DATA_AT(004b3e00) = { ref_data_004ab4b8_004ab4b8, ref_data_004b3df0_004b3df0, ref_a_xnnegs_yj2_004b2f10 };
static uint8_t record_bytes_004b3e0c[12] CCM1Q_DATA_AT(004b3e0c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x33, 0x00, 0x05 };
static const void * link_addresses_004b3e18[3] CCM1Q_DATA_AT(004b3e18) = { ref_data_004ab4b8_004ab4b8, ref_data_004b3df0_004b3df0, ref_a_xnnegd_yj2_004b2f28 };
static uint8_t record_bytes_004b3e24[12] CCM1Q_DATA_AT(004b3e24) = { 0x00, 0x00, 0x00, 0x00, 0x30, 0x04, 0x10, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b3e30 CCM1Q_DATA_AT(004b3e30) = ref_data_004ab068_004ab068;
static uint8_t alignment_004b3e34[4] CCM1Q_DATA_AT(004b3e34) = {0};
static const void * link_address_004b3e38 CCM1Q_DATA_AT(004b3e38) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004b3e3c[4] CCM1Q_DATA_AT(004b3e3c) = {0};
static uint8_t record_bytes_004b3e40[8] CCM1Q_DATA_AT(004b3e40) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b3e48 CCM1Q_DATA_AT(004b3e48) = ref_data_004ab068_004ab068;
static uint8_t alignment_004b3e4c[4] CCM1Q_DATA_AT(004b3e4c) = {0};
static const void * link_address_004b3e50 CCM1Q_DATA_AT(004b3e50) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004b3e54[4] CCM1Q_DATA_AT(004b3e54) = {0};
static uint8_t record_bytes_004b3e58[8] CCM1Q_DATA_AT(004b3e58) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b3e60 CCM1Q_DATA_AT(004b3e60) = ref_data_004ab070_004ab070;
static uint8_t alignment_004b3e64[4] CCM1Q_DATA_AT(004b3e64) = {0};
static const void * link_address_004b3e68 CCM1Q_DATA_AT(004b3e68) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004b3e6c[4] CCM1Q_DATA_AT(004b3e6c) = {0};
static const void * link_address_004b3e70 CCM1Q_DATA_AT(004b3e70) = ref_data_004b3e28_004b3e28;
static uint8_t alignment_004b3e74[4] CCM1Q_DATA_AT(004b3e74) = {0};
static const void * link_address_004b3e78 CCM1Q_DATA_AT(004b3e78) = ref_data_004b3e40_004b3e40;
static uint8_t alignment_004b3e7c[4] CCM1Q_DATA_AT(004b3e7c) = {0};
static const void * link_address_004b3e80 CCM1Q_DATA_AT(004b3e80) = ref_data_004b3e58_004b3e58;
static uint8_t alignment_004b3e84[4] CCM1Q_DATA_AT(004b3e84) = {0};
static uint8_t record_bytes_004b3e88[8] CCM1Q_DATA_AT(004b3e88) = { 0x30, 0x04, 0x10, 0x00, 0x00, 0x33, 0x02, 0x00 };
static const void * link_addresses_004b3e90[3] CCM1Q_DATA_AT(004b3e90) = { ref_data_004a9358_004a9358, ref_data_004b3e70_004b3e70, ref_a_clr_wlmove_brl_004b31a0 };
static uint8_t alignment_004b3e9c[4] CCM1Q_DATA_AT(004b3e9c) = {0};
static uint8_t record_bytes_004b3ea0[8] CCM1Q_DATA_AT(004b3ea0) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x33, 0x02, 0x00 };
static const void * link_addresses_004b3ea8[3] CCM1Q_DATA_AT(004b3ea8) = { ref_data_004a93b8_004a93b8, ref_data_004b3e78_004b3e78, ref_a_moveq_l0_lmove_br_004b31b8 };
static uint8_t alignment_004b3eb4[4] CCM1Q_DATA_AT(004b3eb4) = {0};
static uint8_t record_bytes_004b3eb8[8] CCM1Q_DATA_AT(004b3eb8) = { 0xc0, 0x08, 0x20, 0x00, 0x00, 0x33, 0x02, 0x00 };
static const void * link_addresses_004b3ec0[3] CCM1Q_DATA_AT(004b3ec0) = { ref_data_004a93b8_004a93b8, ref_data_004b3e80_004b3e80, ref_a_moveq_l0_lmove_wr_004b31d8 };
static uint8_t record_bytes_004b3ecc[12] CCM1Q_DATA_AT(004b3ecc) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b3ed8 CCM1Q_DATA_AT(004b3ed8) = ref_data_004ab490_004ab490;
static uint8_t alignment_004b3edc[4] CCM1Q_DATA_AT(004b3edc) = {0};
static const void * link_address_004b3ee0 CCM1Q_DATA_AT(004b3ee0) = ref_data_004a8d78_004a8d78;
static uint8_t record_bytes_004b3ee4[12] CCM1Q_DATA_AT(004b3ee4) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b3ef0 CCM1Q_DATA_AT(004b3ef0) = ref_data_004ab4a0_004ab4a0;
static uint8_t alignment_004b3ef4[4] CCM1Q_DATA_AT(004b3ef4) = {0};
static const void * link_address_004b3ef8 CCM1Q_DATA_AT(004b3ef8) = ref_data_004a8d78_004a8d78;
static uint8_t alignment_004b3efc[4] CCM1Q_DATA_AT(004b3efc) = {0};
static const void * link_address_004b3f00 CCM1Q_DATA_AT(004b3f00) = ref_data_004b3ed0_004b3ed0;
static uint8_t alignment_004b3f04[4] CCM1Q_DATA_AT(004b3f04) = {0};
static const void * link_address_004b3f08 CCM1Q_DATA_AT(004b3f08) = ref_data_004b3ee8_004b3ee8;
static uint8_t record_bytes_004b3f0c[12] CCM1Q_DATA_AT(004b3f0c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x33, 0x00, 0x05 };
static const void * link_addresses_004b3f18[3] CCM1Q_DATA_AT(004b3f18) = { ref_data_004ab4b8_004ab4b8, ref_data_004b3f00_004b3f00, ref_a_xnstod_yj2_004b2f40 };
static uint8_t record_bytes_004b3f24[12] CCM1Q_DATA_AT(004b3f24) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x33, 0x00, 0x05 };
static const void * link_addresses_004b3f30[3] CCM1Q_DATA_AT(004b3f30) = { ref_data_004ab4b8_004ab4b8, ref_data_004b3f08_004b3f08, ref_a_xndtos_yj2_004b2f58 };
static uint8_t alignment_004b3f3c[4] CCM1Q_DATA_AT(004b3f3c) = {0};
static uint8_t record_bytes_004b3f40[8] CCM1Q_DATA_AT(004b3f40) = { 0x54, 0x00, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b3f48 CCM1Q_DATA_AT(004b3f48) = ref_data_004ab490_004ab490;
static uint8_t alignment_004b3f4c[4] CCM1Q_DATA_AT(004b3f4c) = {0};
static const void * link_address_004b3f50 CCM1Q_DATA_AT(004b3f50) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004b3f54[4] CCM1Q_DATA_AT(004b3f54) = {0};
static uint8_t record_bytes_004b3f58[8] CCM1Q_DATA_AT(004b3f58) = { 0xa8, 0x0c, 0x30, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b3f60 CCM1Q_DATA_AT(004b3f60) = ref_data_004ab490_004ab490;
static uint8_t alignment_004b3f64[4] CCM1Q_DATA_AT(004b3f64) = {0};
static const void * link_address_004b3f68 CCM1Q_DATA_AT(004b3f68) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004b3f6c[4] CCM1Q_DATA_AT(004b3f6c) = {0};
static uint8_t record_bytes_004b3f70[8] CCM1Q_DATA_AT(004b3f70) = { 0x54, 0x00, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b3f78 CCM1Q_DATA_AT(004b3f78) = ref_data_004ab4a0_004ab4a0;
static uint8_t alignment_004b3f7c[4] CCM1Q_DATA_AT(004b3f7c) = {0};
static const void * link_address_004b3f80 CCM1Q_DATA_AT(004b3f80) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004b3f84[4] CCM1Q_DATA_AT(004b3f84) = {0};
static uint8_t record_bytes_004b3f88[8] CCM1Q_DATA_AT(004b3f88) = { 0xa8, 0x0c, 0x30, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b3f90 CCM1Q_DATA_AT(004b3f90) = ref_data_004ab4a0_004ab4a0;
static uint8_t alignment_004b3f94[4] CCM1Q_DATA_AT(004b3f94) = {0};
static const void * link_address_004b3f98 CCM1Q_DATA_AT(004b3f98) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004b3f9c[4] CCM1Q_DATA_AT(004b3f9c) = {0};
static const void * link_address_004b3fa0 CCM1Q_DATA_AT(004b3fa0) = ref_data_004b3f40_004b3f40;
static uint8_t alignment_004b3fa4[4] CCM1Q_DATA_AT(004b3fa4) = {0};
static const void * link_address_004b3fa8 CCM1Q_DATA_AT(004b3fa8) = ref_data_004b3f58_004b3f58;
static uint8_t alignment_004b3fac[4] CCM1Q_DATA_AT(004b3fac) = {0};
static const void * link_address_004b3fb0 CCM1Q_DATA_AT(004b3fb0) = ref_data_004b3f70_004b3f70;
static uint8_t alignment_004b3fb4[4] CCM1Q_DATA_AT(004b3fb4) = {0};
static const void * link_address_004b3fb8 CCM1Q_DATA_AT(004b3fb8) = ref_data_004b3f88_004b3f88;
static uint8_t alignment_004b3fbc[4] CCM1Q_DATA_AT(004b3fbc) = {0};
static uint8_t record_bytes_004b3fc0[8] CCM1Q_DATA_AT(004b3fc0) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x33, 0x00, 0x03 };
static const void * link_addresses_004b3fc8[3] CCM1Q_DATA_AT(004b3fc8) = { ref_data_004a94c8_004a94c8, ref_data_004b3fa0_004b3fa0, ref_a_xnstosl_yj1_004b2f70 };
static uint8_t alignment_004b3fd4[4] CCM1Q_DATA_AT(004b3fd4) = {0};
static uint8_t record_bytes_004b3fd8[8] CCM1Q_DATA_AT(004b3fd8) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x33, 0x00, 0x03 };
static const void * link_addresses_004b3fe0[3] CCM1Q_DATA_AT(004b3fe0) = { ref_data_004a94d0_004a94d0, ref_data_004b3fa8_004b3fa8, ref_a_xnstoul_yj1_004b2f88 };
static uint8_t alignment_004b3fec[4] CCM1Q_DATA_AT(004b3fec) = {0};
static uint8_t record_bytes_004b3ff0[8] CCM1Q_DATA_AT(004b3ff0) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x33, 0x00, 0x03 };
static const void * link_addresses_004b3ff8[3] CCM1Q_DATA_AT(004b3ff8) = { ref_data_004a94c8_004a94c8, ref_data_004b3fb0_004b3fb0, ref_a_xndtosl_yj1_004b2fa0 };
static uint8_t alignment_004b4004[4] CCM1Q_DATA_AT(004b4004) = {0};
static uint8_t record_bytes_004b4008[8] CCM1Q_DATA_AT(004b4008) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x33, 0x00, 0x03 };
static const void * link_addresses_004b4010[3] CCM1Q_DATA_AT(004b4010) = { ref_data_004a94d0_004a94d0, ref_data_004b3fb8_004b3fb8, ref_a_xndtoul_yj1_004b2fb8 };
static uint8_t record_bytes_004b401c[12] CCM1Q_DATA_AT(004b401c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b4028 CCM1Q_DATA_AT(004b4028) = ref_data_004a94e0_004a94e0;
static uint8_t alignment_004b402c[4] CCM1Q_DATA_AT(004b402c) = {0};
static const void * link_address_004b4030 CCM1Q_DATA_AT(004b4030) = ref_data_004a8d78_004a8d78;
static uint8_t record_bytes_004b4034[12] CCM1Q_DATA_AT(004b4034) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b4040 CCM1Q_DATA_AT(004b4040) = ref_data_004a94e8_004a94e8;
static uint8_t alignment_004b4044[4] CCM1Q_DATA_AT(004b4044) = {0};
static const void * link_address_004b4048 CCM1Q_DATA_AT(004b4048) = ref_data_004a8d78_004a8d78;
static uint8_t record_bytes_004b404c[12] CCM1Q_DATA_AT(004b404c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b4058 CCM1Q_DATA_AT(004b4058) = ref_data_004a94f0_004a94f0;
static uint8_t alignment_004b405c[4] CCM1Q_DATA_AT(004b405c) = {0};
static const void * link_address_004b4060 CCM1Q_DATA_AT(004b4060) = ref_data_004a8d78_004a8d78;
static uint8_t record_bytes_004b4064[12] CCM1Q_DATA_AT(004b4064) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b4070 CCM1Q_DATA_AT(004b4070) = ref_data_004a94f8_004a94f8;
static uint8_t alignment_004b4074[4] CCM1Q_DATA_AT(004b4074) = {0};
static const void * link_address_004b4078 CCM1Q_DATA_AT(004b4078) = ref_data_004a8d78_004a8d78;
static uint8_t record_bytes_004b407c[12] CCM1Q_DATA_AT(004b407c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b4088 CCM1Q_DATA_AT(004b4088) = ref_data_004a9500_004a9500;
static uint8_t alignment_004b408c[4] CCM1Q_DATA_AT(004b408c) = {0};
static const void * link_address_004b4090 CCM1Q_DATA_AT(004b4090) = ref_data_004a8d78_004a8d78;
static uint8_t record_bytes_004b4094[12] CCM1Q_DATA_AT(004b4094) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b40a0 CCM1Q_DATA_AT(004b40a0) = ref_data_004a9508_004a9508;
static uint8_t alignment_004b40a4[4] CCM1Q_DATA_AT(004b40a4) = {0};
static const void * link_address_004b40a8 CCM1Q_DATA_AT(004b40a8) = ref_data_004a8d78_004a8d78;
static uint8_t record_bytes_004b40ac[12] CCM1Q_DATA_AT(004b40ac) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b40b8 CCM1Q_DATA_AT(004b40b8) = ref_data_004a94e0_004a94e0;
static uint8_t alignment_004b40bc[4] CCM1Q_DATA_AT(004b40bc) = {0};
static const void * link_address_004b40c0 CCM1Q_DATA_AT(004b40c0) = ref_data_004a8d78_004a8d78;
static uint8_t record_bytes_004b40c4[12] CCM1Q_DATA_AT(004b40c4) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b40d0 CCM1Q_DATA_AT(004b40d0) = ref_data_004a94e8_004a94e8;
static uint8_t alignment_004b40d4[4] CCM1Q_DATA_AT(004b40d4) = {0};
static const void * link_address_004b40d8 CCM1Q_DATA_AT(004b40d8) = ref_data_004a8d78_004a8d78;
static uint8_t record_bytes_004b40dc[12] CCM1Q_DATA_AT(004b40dc) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b40e8 CCM1Q_DATA_AT(004b40e8) = ref_data_004a94f0_004a94f0;
static uint8_t alignment_004b40ec[4] CCM1Q_DATA_AT(004b40ec) = {0};
static const void * link_address_004b40f0 CCM1Q_DATA_AT(004b40f0) = ref_data_004a8d78_004a8d78;
static uint8_t record_bytes_004b40f4[12] CCM1Q_DATA_AT(004b40f4) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b4100 CCM1Q_DATA_AT(004b4100) = ref_data_004a94f8_004a94f8;
static uint8_t alignment_004b4104[4] CCM1Q_DATA_AT(004b4104) = {0};
static const void * link_address_004b4108 CCM1Q_DATA_AT(004b4108) = ref_data_004a8d78_004a8d78;
static uint8_t record_bytes_004b410c[12] CCM1Q_DATA_AT(004b410c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b4118 CCM1Q_DATA_AT(004b4118) = ref_data_004a9500_004a9500;
static uint8_t alignment_004b411c[4] CCM1Q_DATA_AT(004b411c) = {0};
static const void * link_address_004b4120 CCM1Q_DATA_AT(004b4120) = ref_data_004a8d78_004a8d78;
static uint8_t record_bytes_004b4124[12] CCM1Q_DATA_AT(004b4124) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b4130 CCM1Q_DATA_AT(004b4130) = ref_data_004a9508_004a9508;
static uint8_t alignment_004b4134[4] CCM1Q_DATA_AT(004b4134) = {0};
static const void * link_address_004b4138 CCM1Q_DATA_AT(004b4138) = ref_data_004a8d78_004a8d78;
static uint8_t alignment_004b413c[4] CCM1Q_DATA_AT(004b413c) = {0};
static const void * link_address_004b4140 CCM1Q_DATA_AT(004b4140) = ref_data_004b4020_004b4020;
static uint8_t alignment_004b4144[4] CCM1Q_DATA_AT(004b4144) = {0};
static const void * link_address_004b4148 CCM1Q_DATA_AT(004b4148) = ref_data_004b4038_004b4038;
static uint8_t alignment_004b414c[4] CCM1Q_DATA_AT(004b414c) = {0};
static const void * link_address_004b4150 CCM1Q_DATA_AT(004b4150) = ref_data_004b4050_004b4050;
static uint8_t alignment_004b4154[4] CCM1Q_DATA_AT(004b4154) = {0};
static const void * link_address_004b4158 CCM1Q_DATA_AT(004b4158) = ref_data_004b4068_004b4068;
static uint8_t alignment_004b415c[4] CCM1Q_DATA_AT(004b415c) = {0};
static const void * link_address_004b4160 CCM1Q_DATA_AT(004b4160) = ref_data_004b4080_004b4080;
static uint8_t alignment_004b4164[4] CCM1Q_DATA_AT(004b4164) = {0};
static const void * link_address_004b4168 CCM1Q_DATA_AT(004b4168) = ref_data_004b4098_004b4098;
static uint8_t alignment_004b416c[4] CCM1Q_DATA_AT(004b416c) = {0};
static const void * link_address_004b4170 CCM1Q_DATA_AT(004b4170) = ref_data_004b40b0_004b40b0;
static uint8_t alignment_004b4174[4] CCM1Q_DATA_AT(004b4174) = {0};
static const void * link_address_004b4178 CCM1Q_DATA_AT(004b4178) = ref_data_004b40c8_004b40c8;
static uint8_t alignment_004b417c[4] CCM1Q_DATA_AT(004b417c) = {0};
static const void * link_address_004b4180 CCM1Q_DATA_AT(004b4180) = ref_data_004b40e0_004b40e0;
static uint8_t alignment_004b4184[4] CCM1Q_DATA_AT(004b4184) = {0};
static const void * link_address_004b4188 CCM1Q_DATA_AT(004b4188) = ref_data_004b40f8_004b40f8;
static uint8_t alignment_004b418c[4] CCM1Q_DATA_AT(004b418c) = {0};
static const void * link_address_004b4190 CCM1Q_DATA_AT(004b4190) = ref_data_004b4110_004b4110;
static uint8_t alignment_004b4194[4] CCM1Q_DATA_AT(004b4194) = {0};
static const void * link_address_004b4198 CCM1Q_DATA_AT(004b4198) = ref_data_004b4128_004b4128;
static uint8_t alignment_004b419c[4] CCM1Q_DATA_AT(004b419c) = {0};
static uint8_t record_bytes_004b41a0[8] CCM1Q_DATA_AT(004b41a0) = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x33, 0x00, 0x03 };
static const void * link_addresses_004b41a8[3] CCM1Q_DATA_AT(004b41a8) = { ref_data_004ab4b0_004ab4b0, ref_data_004b4140_004b4140, ref_a_ext_wd0_ext_ld0_xz_004b2fd0 };
static uint8_t record_bytes_004b41b4[12] CCM1Q_DATA_AT(004b41b4) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x33, 0x00, 0x03 };
static const void * link_addresses_004b41c0[3] CCM1Q_DATA_AT(004b41c0) = { ref_data_004ab4b0_004ab4b0, ref_data_004b4148_004b4148, ref_a_and_l0xff_d0_xznu_004b3018 };
static uint8_t record_bytes_004b41cc[12] CCM1Q_DATA_AT(004b41cc) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x33, 0x00, 0x03 };
static const void * link_addresses_004b41d8[3] CCM1Q_DATA_AT(004b41d8) = { ref_data_004ab4b0_004ab4b0, ref_data_004b4150_004b4150, ref_a_ext_ld0_xznsltos_004b3040 };
static uint8_t record_bytes_004b41e4[12] CCM1Q_DATA_AT(004b41e4) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x33, 0x00, 0x03 };
static const void * link_addresses_004b41f0[3] CCM1Q_DATA_AT(004b41f0) = { ref_data_004ab4b0_004ab4b0, ref_data_004b4158_004b4158, ref_a_and_l0xffff_d0_xz_004b3060 };
static uint8_t record_bytes_004b41fc[12] CCM1Q_DATA_AT(004b41fc) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x33, 0x00, 0x03 };
static const void * link_addresses_004b4208[3] CCM1Q_DATA_AT(004b4208) = { ref_data_004ab4b0_004ab4b0, ref_data_004b4160_004b4160, ref_a_xznsltos_yj1_004b3088 };
static uint8_t record_bytes_004b4214[12] CCM1Q_DATA_AT(004b4214) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x33, 0x00, 0x03 };
static const void * link_addresses_004b4220[3] CCM1Q_DATA_AT(004b4220) = { ref_data_004ab4b0_004ab4b0, ref_data_004b4168_004b4168, ref_a_xznultos_yj1_004b30a0 };
static uint8_t alignment_004b422c[4] CCM1Q_DATA_AT(004b422c) = {0};
static uint8_t record_bytes_004b4230[8] CCM1Q_DATA_AT(004b4230) = { 0x00, 0x02, 0x00, 0x00, 0x00, 0x33, 0x00, 0x03 };
static const void * link_addresses_004b4238[3] CCM1Q_DATA_AT(004b4238) = { ref_data_004ab4b0_004ab4b0, ref_data_004b4170_004b4170, ref_a_ext_wd0_ext_ld0_xz_0_004b30b8 };
static uint8_t record_bytes_004b4244[12] CCM1Q_DATA_AT(004b4244) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x33, 0x00, 0x03 };
static const void * link_addresses_004b4250[3] CCM1Q_DATA_AT(004b4250) = { ref_data_004ab4b0_004ab4b0, ref_data_004b4178_004b4178, ref_a_and_l0xff_d0_xznu_0_004b3100 };
static uint8_t record_bytes_004b425c[12] CCM1Q_DATA_AT(004b425c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x33, 0x00, 0x03 };
static const void * link_addresses_004b4268[3] CCM1Q_DATA_AT(004b4268) = { ref_data_004ab4b0_004ab4b0, ref_data_004b4180_004b4180, ref_a_ext_ld0_xznsltod_004b3128 };
static uint8_t record_bytes_004b4274[12] CCM1Q_DATA_AT(004b4274) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x33, 0x00, 0x03 };
static const void * link_addresses_004b4280[3] CCM1Q_DATA_AT(004b4280) = { ref_data_004ab4b0_004ab4b0, ref_data_004b4188_004b4188, ref_a_and_l0xffff_d0_xz_0_004b3148 };
static uint8_t record_bytes_004b428c[12] CCM1Q_DATA_AT(004b428c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x33, 0x00, 0x03 };
static const void * link_addresses_004b4298[3] CCM1Q_DATA_AT(004b4298) = { ref_data_004ab4b0_004ab4b0, ref_data_004b4190_004b4190, ref_a_xznsltod_yj1_004b3170 };
static uint8_t record_bytes_004b42a4[12] CCM1Q_DATA_AT(004b42a4) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x33, 0x00, 0x03 };
static const void * link_addresses_004b42b0[3] CCM1Q_DATA_AT(004b42b0) = { ref_data_004ab4b0_004ab4b0, ref_data_004b4198_004b4198, ref_a_xznultod_yj1_004b3188 };
static uint8_t alignment_004b42bc[4] CCM1Q_DATA_AT(004b42bc) = {0};
static const void * link_addresses_004b42c0[3] CCM1Q_DATA_AT(004b42c0) = { ref_data_004b3e88_004b3e88, ref_data_004b3ea0_004b3ea0, ref_data_004b3eb8_004b3eb8 };
static const void * link_address_004b42cc CCM1Q_DATA_AT(004b42cc) = ref_data_004b3eb8_004b3eb8;
static const void * link_address_004b42d0 CCM1Q_DATA_AT(004b42d0) = ref_data_004b3eb8_004b3eb8;
static const void * conversion_rules CCM1Q_DATA_AT(004b42d4) = ref_data_004b3f10_004b3f10;
static const void * link_address_004b42d8 CCM1Q_DATA_AT(004b42d8) = ref_data_004b3f28_004b3f28;
static const void * link_addresses_004b42dc[4] CCM1Q_DATA_AT(004b42dc) = {
    ref_data_004b3fc0_004b3fc0, ref_data_004b3fd8_004b3fd8, ref_data_004b3ff0_004b3ff0,
    ref_data_004b4008_004b4008,
};
static const void * link_addresses_004b42ec[6] CCM1Q_DATA_AT(004b42ec) = {
    ref_data_004b41a0_004b41a0, ref_data_004b41b8_004b41b8, ref_data_004b41d0_004b41d0,
    ref_data_004b41e8_004b41e8, ref_data_004b4200_004b4200, ref_data_004b4218_004b4218,
};
static const void * link_addresses_004b4304[6] CCM1Q_DATA_AT(004b4304) = {
    ref_data_004b4230_004b4230, ref_data_004b4248_004b4248, ref_data_004b4260_004b4260,
    ref_data_004b4278_004b4278, ref_data_004b4290_004b4290, ref_data_004b42a8_004b42a8,
};
static uint8_t alignment_004b431c[4] CCM1Q_DATA_AT(004b431c) = {0};
static uint8_t record_bytes_004b4320[8] CCM1Q_DATA_AT(004b4320) = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x33, 0x00, 0x03 };
static const void * link_addresses_004b4328[3] CCM1Q_DATA_AT(004b4328) = { ref_data_004ab4b0_004ab4b0, ref_data_004b4140_004b4140, ref_a_extb_ld0_xznslto_004b2ff8 };
static uint8_t alignment_004b4334[4] CCM1Q_DATA_AT(004b4334) = {0};
static uint8_t record_bytes_004b4338[8] CCM1Q_DATA_AT(004b4338) = { 0x00, 0x02, 0x00, 0x00, 0x00, 0x33, 0x00, 0x03 };
static const void * link_addresses_004b4340[3] CCM1Q_DATA_AT(004b4340) = { ref_data_004ab4b0_004ab4b0, ref_data_004b4170_004b4170, ref_a_extb_ld0_xznslto_0_004b30e0 };
static uint8_t alignment_004b434c[4] CCM1Q_DATA_AT(004b434c) = {0};
static uint8_t record_bytes_004b4350[8] CCM1Q_DATA_AT(004b4350) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b4358 CCM1Q_DATA_AT(004b4358) = ref_data_004ab3a0_004ab3a0;
static uint8_t alignment_004b435c[4] CCM1Q_DATA_AT(004b435c) = {0};
static const void * link_address_004b4360 CCM1Q_DATA_AT(004b4360) = ref_a_lol_004b473c;
static uint8_t alignment_004b4364[4] CCM1Q_DATA_AT(004b4364) = {0};
static uint8_t record_bytes_004b4368[8] CCM1Q_DATA_AT(004b4368) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b4370 CCM1Q_DATA_AT(004b4370) = ref_data_004ab3a8_004ab3a8;
static uint8_t alignment_004b4374[4] CCM1Q_DATA_AT(004b4374) = {0};
static const void * link_address_004b4378 CCM1Q_DATA_AT(004b4378) = ref_a_lol_0_004b4748;
static uint8_t alignment_004b437c[4] CCM1Q_DATA_AT(004b437c) = {0};
static const void * link_address_004b4380 CCM1Q_DATA_AT(004b4380) = ref_data_004b4350_004b4350;
static uint8_t alignment_004b4384[4] CCM1Q_DATA_AT(004b4384) = {0};
static const void * link_address_004b4388 CCM1Q_DATA_AT(004b4388) = ref_data_004b4368_004b4368;
static uint8_t alignment_004b438c[4] CCM1Q_DATA_AT(004b438c) = {0};
static uint8_t record_bytes_004b4390[8] CCM1Q_DATA_AT(004b4390) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x33, 0x02, 0x00 };
static const void * link_addresses_004b4398[3] CCM1Q_DATA_AT(004b4398) = { ref_data_004a9230_004a9230, ref_data_004b4380_004b4380, ref_a_bfexts_rl_004b34a8 };
static uint8_t alignment_004b43a4[4] CCM1Q_DATA_AT(004b43a4) = {0};
static uint8_t record_bytes_004b43a8[8] CCM1Q_DATA_AT(004b43a8) = { 0xfc, 0x0c, 0x30, 0x00, 0x00, 0x33, 0x02, 0x00 };
static const void * link_addresses_004b43b0[3] CCM1Q_DATA_AT(004b43b0) = { ref_data_004a9230_004a9230, ref_data_004b4388_004b4388, ref_a_bfextu_rl_004b34b8 };
static uint8_t record_bytes_004b43bc[12] CCM1Q_DATA_AT(004b43bc) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b43c8 CCM1Q_DATA_AT(004b43c8) = ref_data_004aafe8_004aafe8;
static uint8_t alignment_004b43cc[4] CCM1Q_DATA_AT(004b43cc) = {0};
static const void * link_address_004b43d0 CCM1Q_DATA_AT(004b43d0) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004b43d4[12] CCM1Q_DATA_AT(004b43d4) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b43e0 CCM1Q_DATA_AT(004b43e0) = ref_data_004ab000_004ab000;
static uint8_t alignment_004b43e4[4] CCM1Q_DATA_AT(004b43e4) = {0};
static const void * link_address_004b43e8 CCM1Q_DATA_AT(004b43e8) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004b43ec[4] CCM1Q_DATA_AT(004b43ec) = {0};
static const void * link_address_004b43f0 CCM1Q_DATA_AT(004b43f0) = ref_data_004b43c0_004b43c0;
static uint8_t alignment_004b43f4[4] CCM1Q_DATA_AT(004b43f4) = {0};
static const void * link_address_004b43f8 CCM1Q_DATA_AT(004b43f8) = ref_data_004b43d8_004b43d8;
static uint8_t alignment_004b43fc[4] CCM1Q_DATA_AT(004b43fc) = {0};
static uint8_t record_bytes_004b4400[8] CCM1Q_DATA_AT(004b4400) = { 0x00, 0x02, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x00 };
static const void * link_addresses_004b4408[3] CCM1Q_DATA_AT(004b4408) = { ref_data_004a9650_004a9650, ref_data_004b43f0_004b43f0, ref_a_fmove_srl_1_004b31f8 };
static uint8_t record_bytes_004b4414[12] CCM1Q_DATA_AT(004b4414) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x00 };
static const void * link_addresses_004b4420[3] CCM1Q_DATA_AT(004b4420) = { ref_data_004a9648_004a9648, ref_data_004b43f8_004b43f8, ref_a_fmove_drl_0_004b3208 };
static uint8_t alignment_004b442c[4] CCM1Q_DATA_AT(004b442c) = {0};
static uint8_t record_bytes_004b4430[8] CCM1Q_DATA_AT(004b4430) = { 0x54, 0x00, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b4438 CCM1Q_DATA_AT(004b4438) = ref_data_004a9288_004a9288;
static uint8_t alignment_004b443c[4] CCM1Q_DATA_AT(004b443c) = {0};
static const void * link_address_004b4440 CCM1Q_DATA_AT(004b4440) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004b4444[4] CCM1Q_DATA_AT(004b4444) = {0};
static const void * link_address_004b4448 CCM1Q_DATA_AT(004b4448) = ref_data_004b4430_004b4430;
static uint8_t alignment_004b444c[4] CCM1Q_DATA_AT(004b444c) = {0};
static uint8_t record_bytes_004b4450[8] CCM1Q_DATA_AT(004b4450) = { 0x54, 0x00, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x06 };
static const void * link_addresses_004b4458[3] CCM1Q_DATA_AT(004b4458) = { ref_data_004ab1d8_004ab1d8, ref_data_004b4448_004b4448, ref_a_fintrz_xr1_fmove_004b3218 };
static uint8_t alignment_004b4464[4] CCM1Q_DATA_AT(004b4464) = {0};
static uint8_t record_bytes_004b4468[8] CCM1Q_DATA_AT(004b4468) = { 0x54, 0x00, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x06 };
static const void * link_addresses_004b4470[3] CCM1Q_DATA_AT(004b4470) = { ref_data_004ab230_004ab230, ref_data_004b4448_004b4448, ref_a_fintrz_xr1_fmove_0_004b3238 };
static uint8_t alignment_004b447c[4] CCM1Q_DATA_AT(004b447c) = {0};
static uint8_t record_bytes_004b4480[8] CCM1Q_DATA_AT(004b4480) = { 0x54, 0x00, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x06 };
static const void * link_addresses_004b4488[3] CCM1Q_DATA_AT(004b4488) = { ref_data_004ab288_004ab288, ref_data_004b4448_004b4448, ref_a_fintrz_xr1_fmove_1_004b3258 };
static uint8_t alignment_004b4494[4] CCM1Q_DATA_AT(004b4494) = {0};
static uint8_t record_bytes_004b4498[8] CCM1Q_DATA_AT(004b4498) = { 0xa8, 0x0c, 0x30, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b44a0 CCM1Q_DATA_AT(004b44a0) = ref_data_004a9288_004a9288;
static uint8_t alignment_004b44a4[4] CCM1Q_DATA_AT(004b44a4) = {0};
static const void * link_address_004b44a8 CCM1Q_DATA_AT(004b44a8) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004b44ac[4] CCM1Q_DATA_AT(004b44ac) = {0};
static const void * link_address_004b44b0 CCM1Q_DATA_AT(004b44b0) = ref_data_004b4498_004b4498;
static uint8_t alignment_004b44b4[4] CCM1Q_DATA_AT(004b44b4) = {0};
static uint8_t record_bytes_004b44b8[8] CCM1Q_DATA_AT(004b44b8) = { 0x80, 0x08, 0x20, 0x00, 0x00, 0x33, 0x0e, 0x06 };
static const void * link_addresses_004b44c0[3] CCM1Q_DATA_AT(004b44c0) = { ref_data_004a94d0_004a94d0, ref_data_004b44b0_004b44b0, ref_a_fintrz_xr1_fsub_s_004b3278 };
static uint8_t alignment_004b44cc[4] CCM1Q_DATA_AT(004b44cc) = {0};
static uint8_t record_bytes_004b44d0[8] CCM1Q_DATA_AT(004b44d0) = { 0xa8, 0x0c, 0x30, 0x00, 0x00, 0x33, 0x0e, 0x06 };
static const void * link_addresses_004b44d8[3] CCM1Q_DATA_AT(004b44d8) = { ref_data_004a94d0_004a94d0, ref_data_004b44b0_004b44b0, ref_a_fintrz_xr1_fmove_1_004b3258 };
static uint8_t alignment_004b44e4[4] CCM1Q_DATA_AT(004b44e4) = {0};
static uint8_t record_bytes_004b44e8[8] CCM1Q_DATA_AT(004b44e8) = { 0x54, 0x00, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b44f0 CCM1Q_DATA_AT(004b44f0) = ref_data_004a9280_004a9280;
static uint8_t alignment_004b44f4[4] CCM1Q_DATA_AT(004b44f4) = {0};
static const void * link_address_004b44f8 CCM1Q_DATA_AT(004b44f8) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004b44fc[4] CCM1Q_DATA_AT(004b44fc) = {0};
static const void * link_address_004b4500 CCM1Q_DATA_AT(004b4500) = ref_data_004b44e8_004b44e8;
static uint8_t alignment_004b4504[4] CCM1Q_DATA_AT(004b4504) = {0};
static uint8_t record_bytes_004b4508[8] CCM1Q_DATA_AT(004b4508) = { 0xa8, 0x0c, 0x30, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b4510 CCM1Q_DATA_AT(004b4510) = ref_data_004a9280_004a9280;
static uint8_t alignment_004b4514[4] CCM1Q_DATA_AT(004b4514) = {0};
static const void * link_address_004b4518 CCM1Q_DATA_AT(004b4518) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004b451c[4] CCM1Q_DATA_AT(004b451c) = {0};
static const void * link_address_004b4520 CCM1Q_DATA_AT(004b4520) = ref_data_004b4508_004b4508;
static uint8_t alignment_004b4524[4] CCM1Q_DATA_AT(004b4524) = {0};
static uint8_t record_bytes_004b4528[8] CCM1Q_DATA_AT(004b4528) = { 0x54, 0x00, 0x00, 0x00, 0x00, 0x33, 0x00, 0x00 };
static const void * link_addresses_004b4530[3] CCM1Q_DATA_AT(004b4530) = { ref_data_004a94c8_004a94c8, ref_data_004b4500_004b4500, ref_a_xfintrz_y_004b32b8 };
static uint8_t alignment_004b453c[4] CCM1Q_DATA_AT(004b453c) = {0};
static uint8_t record_bytes_004b4540[8] CCM1Q_DATA_AT(004b4540) = { 0xa8, 0x0c, 0x30, 0x00, 0x00, 0x33, 0x00, 0x00 };
static const void * link_addresses_004b4548[3] CCM1Q_DATA_AT(004b4548) = { ref_data_004a94d0_004a94d0, ref_data_004b4520_004b4520, ref_a_xfuintrz_y_004b32c8 };
static uint8_t record_bytes_004b4554[12] CCM1Q_DATA_AT(004b4554) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b4560 CCM1Q_DATA_AT(004b4560) = ref_data_004ab0c0_004ab0c0;
static uint8_t alignment_004b4564[4] CCM1Q_DATA_AT(004b4564) = {0};
static const void * link_address_004b4568 CCM1Q_DATA_AT(004b4568) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004b456c[12] CCM1Q_DATA_AT(004b456c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b4578 CCM1Q_DATA_AT(004b4578) = ref_data_004ab120_004ab120;
static uint8_t alignment_004b457c[4] CCM1Q_DATA_AT(004b457c) = {0};
static const void * link_address_004b4580 CCM1Q_DATA_AT(004b4580) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004b4584[12] CCM1Q_DATA_AT(004b4584) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b4590 CCM1Q_DATA_AT(004b4590) = ref_data_004ab180_004ab180;
static uint8_t alignment_004b4594[4] CCM1Q_DATA_AT(004b4594) = {0};
static const void * link_address_004b4598 CCM1Q_DATA_AT(004b4598) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004b459c[12] CCM1Q_DATA_AT(004b459c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b45a8 CCM1Q_DATA_AT(004b45a8) = ref_data_004ab0c8_004ab0c8;
static uint8_t alignment_004b45ac[4] CCM1Q_DATA_AT(004b45ac) = {0};
static const void * link_address_004b45b0 CCM1Q_DATA_AT(004b45b0) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004b45b4[12] CCM1Q_DATA_AT(004b45b4) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b45c0 CCM1Q_DATA_AT(004b45c0) = ref_data_004ab128_004ab128;
static uint8_t alignment_004b45c4[4] CCM1Q_DATA_AT(004b45c4) = {0};
static const void * link_address_004b45c8 CCM1Q_DATA_AT(004b45c8) = ref_data_004a8d7c_004a8d7c;
static uint8_t record_bytes_004b45cc[12] CCM1Q_DATA_AT(004b45cc) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00 };
static const void * link_address_004b45d8 CCM1Q_DATA_AT(004b45d8) = ref_data_004ab188_004ab188;
static uint8_t alignment_004b45dc[4] CCM1Q_DATA_AT(004b45dc) = {0};
static const void * link_address_004b45e0 CCM1Q_DATA_AT(004b45e0) = ref_data_004a8d7c_004a8d7c;
static uint8_t alignment_004b45e4[4] CCM1Q_DATA_AT(004b45e4) = {0};
static const void * link_address_004b45e8 CCM1Q_DATA_AT(004b45e8) = ref_data_004b4558_004b4558;
static uint8_t alignment_004b45ec[4] CCM1Q_DATA_AT(004b45ec) = {0};
static const void * link_address_004b45f0 CCM1Q_DATA_AT(004b45f0) = ref_data_004b4570_004b4570;
static uint8_t alignment_004b45f4[4] CCM1Q_DATA_AT(004b45f4) = {0};
static const void * link_address_004b45f8 CCM1Q_DATA_AT(004b45f8) = ref_data_004b4588_004b4588;
static uint8_t alignment_004b45fc[4] CCM1Q_DATA_AT(004b45fc) = {0};
static const void * link_address_004b4600 CCM1Q_DATA_AT(004b4600) = ref_data_004b45a0_004b45a0;
static uint8_t alignment_004b4604[4] CCM1Q_DATA_AT(004b4604) = {0};
static const void * link_address_004b4608 CCM1Q_DATA_AT(004b4608) = ref_data_004b45b8_004b45b8;
static uint8_t alignment_004b460c[4] CCM1Q_DATA_AT(004b460c) = {0};
static const void * link_address_004b4610 CCM1Q_DATA_AT(004b4610) = ref_data_004b45d0_004b45d0;
static uint8_t record_bytes_004b4614[12] CCM1Q_DATA_AT(004b4614) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x00 };
static const void * link_addresses_004b4620[3] CCM1Q_DATA_AT(004b4620) = { ref_data_004a9288_004a9288, ref_data_004b45e8_004b45e8, ref_a_fmove_brl_004b32d8 };
static uint8_t record_bytes_004b462c[12] CCM1Q_DATA_AT(004b462c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x00 };
static const void * link_addresses_004b4638[3] CCM1Q_DATA_AT(004b4638) = { ref_data_004a9288_004a9288, ref_data_004b45f0_004b45f0, ref_a_fmove_wrl_004b32e8 };
static uint8_t record_bytes_004b4644[12] CCM1Q_DATA_AT(004b4644) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x00 };
static const void * link_addresses_004b4650[3] CCM1Q_DATA_AT(004b4650) = { ref_data_004a9288_004a9288, ref_data_004b45f8_004b45f8, ref_a_fmove_lrl_004b32f8 };
static uint8_t record_bytes_004b465c[12] CCM1Q_DATA_AT(004b465c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x01 };
static const void * link_addresses_004b4668[3] CCM1Q_DATA_AT(004b4668) = { ref_data_004a9288_004a9288, ref_data_004b4600_004b4600, ref_a_moveq_l01_move_br_004b3308 };
static uint8_t record_bytes_004b4674[12] CCM1Q_DATA_AT(004b4674) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x01 };
static const void * link_addresses_004b4680[3] CCM1Q_DATA_AT(004b4680) = { ref_data_004a9288_004a9288, ref_data_004b4608_004b4608, ref_a_moveq_l01_move_wr_004b3338 };
static uint8_t record_bytes_004b468c[12] CCM1Q_DATA_AT(004b468c) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x33, 0x0e, 0x01 };
static const void * link_addresses_004b4698[3] CCM1Q_DATA_AT(004b4698) = { ref_data_004a9288_004a9288, ref_data_004b4610_004b4610, ref_a_move_lr1_bchg_l31_004b3368 };
static uint8_t alignment_004b46a4[4] CCM1Q_DATA_AT(004b46a4) = {0};
static const void * fpu_conversion_rules CCM1Q_DATA_AT(004b46a8) = ref_data_004b4400_004b4400;
static const void * link_address_004b46ac CCM1Q_DATA_AT(004b46ac) = ref_data_004b4418_004b4418;
static const void * link_addresses_004b46b0[11] CCM1Q_DATA_AT(004b46b0) = {
    ref_data_004b4450_004b4450, ref_data_004b4468_004b4468, ref_data_004b4480_004b4480,
    ref_data_004b44b8_004b44b8, ref_data_004b44d0_004b44d0, ref_data_004b4618_004b4618,
    ref_data_004b4630_004b4630, ref_data_004b4648_004b4648, ref_data_004b4660_004b4660,
    ref_data_004b4678_004b4678, ref_data_004b4690_004b4690,
};
static uint8_t alignment_004b46dc[4] CCM1Q_DATA_AT(004b46dc) = {0};
static const void * fpu_library_fintrz_conversion_rules CCM1Q_DATA_AT(004b46e0) = ref_data_004b4400_004b4400;
static const void * link_addresses_004b46e4[9] CCM1Q_DATA_AT(004b46e4) = {
    ref_data_004b4418_004b4418, ref_data_004b4528_004b4528, ref_data_004b4540_004b4540,
    ref_data_004b4618_004b4618, ref_data_004b4630_004b4630, ref_data_004b4648_004b4648,
    ref_data_004b4660_004b4660, ref_data_004b4678_004b4678, ref_data_004b4690_004b4690,
};
static uint8_t storage_004b4708[4] CCM1Q_DATA_AT(004b4708) = {0};
static char text_l_r_004b470c[12] CCM1Q_DATA_AT(004b470c) = "{$l}{$r}";
static char text_l_r_004b4718[12] CCM1Q_DATA_AT(004b4718) = "{$l}{$r}";
static char text_l_r_004b4724[12] CCM1Q_DATA_AT(004b4724) = "{$l}{$r}";
static char text_l_r_004b4730[12] CCM1Q_DATA_AT(004b4730) = "{$l}{$r}";
static char text_lol[12] CCM1Q_DATA_AT(004b473c) = "$l$($O:$L$)";
static char text_lol_0[12] CCM1Q_DATA_AT(004b4748) = "$l$($O:$L$)";
static char text_tok_chr[12] CCM1Q_DATA_AT(004b4754) = "tok_chr";
static char peep_window_text_2[16] CCM1Q_DATA_AT(004b4760) = "SUBQ.W\t#--1,DN\n";
static char peep_window_text_3[16] CCM1Q_DATA_AT(004b4770) = "TST.W\tDY\n";
static char peep_window_text_5[16] CCM1Q_DATA_AT(004b4780) = "CMP.W\t#-1,DN\n";
static char peep_window_text_7[16] CCM1Q_DATA_AT(004b4790) = "MOVE.W\tDN,DY\n";
static char peep_window_text_8[16] CCM1Q_DATA_AT(004b47a0) = "ADDQ.W\t#1,DY\n";
static char peep_window_text_6[16] CCM1Q_DATA_AT(004b47b0) = "CMP.W\t#-1,DN\n";
static char peep_window_text_11[16] CCM1Q_DATA_AT(004b47c0) = "MOVE.L\tAY,DN\n";
static char peep_rewrite_text_11[16] CCM1Q_DATA_AT(004b47d0) = "\tTST.L\tDN\n";
static char peep_window_text_20_end[16] CCM1Q_DATA_AT(004b47e0) = "MOVE.L\tDM,DN\n";
static char peep_rewrite_text[12] CCM1Q_DATA_AT(004b47f0) = "\tDBF\tDN,";
static char text_peeplab_bad_state[20] CCM1Q_DATA_AT(004b47fc) = "peeplab - bad state";
static char text_peeplab[8] CCM1Q_DATA_AT(004b4810) = "peeplab";
static char text_peepcmts_bad_state[24] CCM1Q_DATA_AT(004b4818) = "peepcmts - bad state";
static char text_peepcmtc_bad_state[24] CCM1Q_DATA_AT(004b4830) = "peepcmtc - bad state";
static char text_bne[8] CCM1Q_DATA_AT(004b4848) = "\tBNE\t";
static char text_beq[8] CCM1Q_DATA_AT(004b4850) = "\tBEQ\t";
static char text_bra[8] CCM1Q_DATA_AT(004b4858) = "\tBRA\t";
static char peep_branch_prefix[4] CCM1Q_DATA_AT(004b4860) = "\tB";
static char text_move_w_d[12] CCM1Q_DATA_AT(004b4864) = "MOVE.W\tD";
static char peep_move_w_comma_d[4] CCM1Q_DATA_AT(004b4870) = ",D";
static char text_subq_w_1_d[16] CCM1Q_DATA_AT(004b4874) = "SUBQ.W\t#--1,D";
static char text_move_l_d[12] CCM1Q_DATA_AT(004b4884) = "MOVE.L\tD";
static char peep_move_l_comma_a[4] CCM1Q_DATA_AT(004b4890) = ",A";
static char text_move_l_d_004b4894[12] CCM1Q_DATA_AT(004b4894) = "MOVE.L\tD";
static char peep_move_l_comma_d[4] CCM1Q_DATA_AT(004b48a0) = ",D";
static uint8_t auto_load_flags CCM1Q_DATA_AT(004b48a4) = 8;
static uint8_t alignment_004b48a5[3] CCM1Q_DATA_AT(004b48a5) = {0};
static char text_cpytrklist[16] CCM1Q_DATA_AT(004b48a8) = "; cpytrklist()\n";
static char text_copytlist[16] CCM1Q_DATA_AT(004b48b8) = "; copytlist\n";
static char text_adding_r_s_rdmem_d_used_l[36] CCM1Q_DATA_AT(004b48c8) = ";Adding:  r=%s, rdmem=%d, used=%lx\n";
static char text_settrklist[12] CCM1Q_DATA_AT(004b48ec) = "settrklist";
static char text_settrklist_theass_regs_0x_lx[36] CCM1Q_DATA_AT(004b48f8) = ";settrklist: theass.regs = 0x%lx\n";
static char text_settrklist_r_s_rdmem_d_use[40] CCM1Q_DATA_AT(004b491c) = ";settrklist:  r=%s, rdmem=%d, used=%lx\n";
static char text_removing_r_s_rdmem_d_used[40] CCM1Q_DATA_AT(004b4944) = ";Removing:  r=%s, rdmem=%d, used=%lx\n";
static char text_inveflag_eflag_0x_x[24] CCM1Q_DATA_AT(004b496c) = "inveflag( eflag = 0x%x\n";
static char text_inveflag_s[20] CCM1Q_DATA_AT(004b4984) = "inveflag --> %s \n";
static char text_invexp1_en[16] CCM1Q_DATA_AT(004b4998) = "invexp1( en = ";
static char string_004b49a8[4] CCM1Q_DATA_AT(004b49a8) = " )\n";
static char text_invexp1_s[20] CCM1Q_DATA_AT(004b49ac) = "invexp1 --> %s \n";
static char text_invmem_tc_d[20] CCM1Q_DATA_AT(004b49c0) = "invmem ( tc = %d )\n";
static char text_tcode_track_en_type_trktc[44] CCM1Q_DATA_AT(004b49d4) = "tcode( &track->en->type | trktc ) = 0x%x\n";
static char text_chkalias_tcb[16] CCM1Q_DATA_AT(004b4a00) = "chkalias - tcb";
static char text_chkalias[12] CCM1Q_DATA_AT(004b4a10) = "chkalias";
static char text_trkenr[8] CCM1Q_DATA_AT(004b4a1c) = "trkenr";
static char text_trkenr_r_s_rdmem_d_used_l[36] CCM1Q_DATA_AT(004b4a24) = ";trkenr:  r=%s, rdmem=%d, used=%lx\n";
static char text_trkass[12] CCM1Q_DATA_AT(004b4a48) = "trkass: ";
static char text_trkreg_r_s_en[20] CCM1Q_DATA_AT(004b4a54) = "trkreg( r=%s, en=";
static char text_dupflg_d_eind_x_regs_lx[36] CCM1Q_DATA_AT(004b4a68) = ", dupflg=%d, eind=%x, regs=%lx)\n";
static char text_trkadd[12] CCM1Q_DATA_AT(004b4a8c) = "trkadd: ";
static char text_s_s_not_completely_defined[32] CCM1Q_DATA_AT(004b4a98) = "%s '%s' not completely defined";
static uint8_t byte_table_004b4ab8 CCM1Q_DATA_AT(004b4ab8) = 0x16;
static uint8_t record_bytes_004b4ab9[39] CCM1Q_DATA_AT(004b4ab9) = {
    0x27, 0x25, 0x73, 0x27, 0x20, 0x64, 0x69, 0x66, 0x66, 0x65, 0x72, 0x65,
    0x6e, 0x74, 0x20, 0x74, 0x6f, 0x74, 0x61, 0x6c, 0x20, 0x61, 0x72, 0x67,
    0x75, 0x6d, 0x65, 0x6e, 0x74, 0x20, 0x73, 0x69, 0x7a, 0x65, 0x00, 0x00,
    0x00, 0x00, 0x00,
};
static char text_s_variable_being_compared_to_ou[56] CCM1Q_DATA_AT(004b4ae0) = "%s variable being compared to out-of-range constant";
static char text_cannot_change_ca[36] CCM1Q_DATA_AT(004b4b18) = "cannot change calling convention";
static uint32_t char_kind_code CCM1Q_DATA_AT(004b4b3c) = 2;
static uint8_t record_bytes_004b4b40[8] CCM1Q_DATA_AT(004b4b40) = { 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static uint8_t signed_char_type_header[8] CCM1Q_DATA_AT(004b4b48) = { 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static uint8_t shift_count_type[8] CCM1Q_DATA_AT(004b4b50) = { 0x22, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static uint8_t short_type_header[16] CCM1Q_DATA_AT(004b4b58) = {
    0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x23, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static uint8_t int_type_header[8] CCM1Q_DATA_AT(004b4b68) = { 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static uint8_t unsigned_int_type_header[8] CCM1Q_DATA_AT(004b4b70) = { 0x24, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static uint8_t long_type_header[8] CCM1Q_DATA_AT(004b4b78) = { 0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static uint8_t unsigned_long_type_header[32] CCM1Q_DATA_AT(004b4b80) = {
    0x25, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static char text_isfcncd_no_barg[20] CCM1Q_DATA_AT(004b4ba0) = "isfcncd - no barg";
static char text_ispvol_not_ptr[20] CCM1Q_DATA_AT(004b4bb4) = "ispvol - not ptr";
static char text_tcode_d[12] CCM1Q_DATA_AT(004b4bc8) = "tcode %d";
static uint8_t storage_004b4bd4[4] CCM1Q_DATA_AT(004b4bd4) = {0};
static char text_invalid_zero_sized_object[28] CCM1Q_DATA_AT(004b4bd8) = "invalid zero sized object";
static char text_this_12[8] CCM1Q_DATA_AT(004b4bf4) = "this";
static char text_this_13[8] CCM1Q_DATA_AT(004b4bfc) = "this";
static char text_this_14[8] CCM1Q_DATA_AT(004b4c04) = "this";
static char text_data_signed_004b4c0c[8] CCM1Q_DATA_AT(004b4c0c) = "signed";
static char text_data_unsigned_004b4c14[12] CCM1Q_DATA_AT(004b4c14) = "unsigned";
static uint8_t record_bytes_004b4c20[32] CCM1Q_DATA_AT(004b4c20) = {
    0x17, 0x64, 0x69, 0x66, 0x66, 0x65, 0x72, 0x65, 0x6e, 0x74, 0x20, 0x72,
    0x65, 0x74, 0x75, 0x72, 0x6e, 0x20, 0x63, 0x6f, 0x6e, 0x76, 0x65, 0x6e,
    0x74, 0x69, 0x6f, 0x6e, 0x73, 0x00, 0x00, 0x00,
};
static char state_004b4c40[4] CCM1Q_DATA_AT(004b4c40) = {0};
static char state_004b4c44[4] CCM1Q_DATA_AT(004b4c44) = {0};
static uint8_t record_bytes_004b4c48[36] CCM1Q_DATA_AT(004b4c48) = {
    0x18, 0x27, 0x25, 0x73, 0x27, 0x20, 0x75, 0x6e, 0x6b, 0x6e, 0x6f, 0x77,
    0x6e, 0x20, 0x74, 0x6f, 0x74, 0x61, 0x6c, 0x20, 0x61, 0x72, 0x67, 0x75,
    0x6d, 0x65, 0x6e, 0x74, 0x20, 0x73, 0x69, 0x7a, 0x65, 0x00, 0x00, 0x00,
};
static char state_004b4c6c[4] CCM1Q_DATA_AT(004b4c6c) = {0};
static char state_004b4c70[8] CCM1Q_DATA_AT(004b4c70) = {0};
static char text_invalid_type_combination[28] CCM1Q_DATA_AT(004b4c78) = "invalid type combination";
static char text_tag_s_already_defined[28] CCM1Q_DATA_AT(004b4c94) = "tag '%s' already defined";
static char text_invalid_use_of_type_s[28] CCM1Q_DATA_AT(004b4cb0) = "invalid use of type '%s'";
static char tag_mark_name_a[4] CCM1Q_DATA_AT(004b4ccc) = {0};
static char text_redefinition_of_tag_s[28] CCM1Q_DATA_AT(004b4cd0) = "redefinition of tag '%s'";
static char text_invalid_use_of_type_s_004b4cec[28] CCM1Q_DATA_AT(004b4cec) = "invalid use of type '%s'";
static char tag_mark_name_b[4] CCM1Q_DATA_AT(004b4d08) = {0};
static char text_illegal_use_of_inline[24] CCM1Q_DATA_AT(004b4d0c) = "illegal use of 'inline'";
static char text_linkage_specifier_not_valid_in_t[44] CCM1Q_DATA_AT(004b4d24) = "linkage specifier not valid in this context";
static char text_unrecognized_linkage_type_specif[36] CCM1Q_DATA_AT(004b4d50) = "unrecognized linkage type specifier";
static char text_storage_class_not_combinable_wit[44] CCM1Q_DATA_AT(004b4d74) = "storage class not combinable with 'inline'";
static char text_template_preceded_by_illegal_s[48] CCM1Q_DATA_AT(004b4da0) = "'template' preceded by illegal specifier(s)";
static char text_cannot_test_non_scalar_type[32] CCM1Q_DATA_AT(004b4dd0) = "cannot test non-scalar type";
static char text_invalid_operand_to_take_address_o[40] CCM1Q_DATA_AT(004b4df0) = "invalid operand to take address of";
static char text_cannot_take_address_of_register[32] CCM1Q_DATA_AT(004b4e18) = "cannot take address of register";
static char text_cannot_take_address_of_field[29] CCM1Q_DATA_AT(004b4e38) = "cannot take address of field";
static uint8_t storage_004b4e55[3] CCM1Q_DATA_AT(004b4e55) = {0};
static char cast_word_to[8] CCM1Q_DATA_AT(004b4e58) = "to";
static char cast_word_from[8] CCM1Q_DATA_AT(004b4e60) = "from";
static char text_cannot_cast_s_s[24] CCM1Q_DATA_AT(004b4e68) = "cannot cast %s %s";
static char text_cannot_convert_between_floats_an[48] CCM1Q_DATA_AT(004b4e80) = "cannot convert between floats and pointers";

/* Compiler type names in base-kind order. */
static const char * base_type_names[16] CCM1Q_DATA_AT(004b4eb0) = {
    ref_string_004b4ef4_004b4ef4,
    ref_text_void_1_004b4ef8,
    ref_text_char_1_004b4f00,
    ref_text_data_short_004b4f08,
    ref_text_int_1_004b4f10,
    ref_text_long_1_004b4f14,
    ref_text_data_float_004b4f1c,
    ref_text_data_double_004b4f24,
    ref_text_long_double_004b4f2c,
    ref_text_enum_0_004b4f38,
    ref_text_data_struct_004b4f40,
    ref_text_int_2_004b4f48,
    ref_text_data_union_004b4f4c,
    ref_text_char_2_004b4f54,
    ref_text_long_long_004b4f5c,
    ref_text_wchar_t_004b4f68,
};
static uint8_t address_conversion CCM1Q_DATA_AT(004b4ef0) = 0;
static uint8_t alignment_004b4ef1[3] CCM1Q_DATA_AT(004b4ef1) = {0};
static uint8_t storage_004b4ef4[4] CCM1Q_DATA_AT(004b4ef4) = {0};
static char text_void_1[8] CCM1Q_DATA_AT(004b4ef8) = "void";
static char text_char_1[8] CCM1Q_DATA_AT(004b4f00) = "char";
static char text_data_short_004b4f08[8] CCM1Q_DATA_AT(004b4f08) = "short";
static char text_int_1[4] CCM1Q_DATA_AT(004b4f10) = "int";
static char text_long_1[8] CCM1Q_DATA_AT(004b4f14) = "long";
static char text_data_float_004b4f1c[8] CCM1Q_DATA_AT(004b4f1c) = "float";
static char text_data_double_004b4f24[8] CCM1Q_DATA_AT(004b4f24) = "double";
static char text_long_double_004b4f2c[12] CCM1Q_DATA_AT(004b4f2c) = "long double";
static char text_enum_0[8] CCM1Q_DATA_AT(004b4f38) = "enum";
static char text_data_struct_004b4f40[8] CCM1Q_DATA_AT(004b4f40) = "struct";
static char text_int_2[4] CCM1Q_DATA_AT(004b4f48) = "int";
static char text_data_union_004b4f4c[8] CCM1Q_DATA_AT(004b4f4c) = "union";
static char text_char_2[8] CCM1Q_DATA_AT(004b4f54) = "char";
static char text_long_long[12] CCM1Q_DATA_AT(004b4f5c) = "long long";
static char text_wchar_t[8] CCM1Q_DATA_AT(004b4f68) = "wchar_t";
static char text_array[8] CCM1Q_DATA_AT(004b4f70) = "array";
static char text_function_004b4f78[12] CCM1Q_DATA_AT(004b4f78) = "function";
static uint8_t str_empty_conversion_warning[4] CCM1Q_DATA_AT(004b4f84) = {0};
static char text_array_004b4f88[8] CCM1Q_DATA_AT(004b4f88) = "array";
static char text_function_004b4f90[12] CCM1Q_DATA_AT(004b4f90) = "function";
static char text_need_pointer_operand_for_o[40] CCM1Q_DATA_AT(004b4f9c) = "need pointer operand for *, ->, or []";
static char str_op_negate[4] CCM1Q_DATA_AT(004b4fc4) = "-";
static char str_op_unary_plus[4] CCM1Q_DATA_AT(004b4fc8) = "+";
static char string_004b4fcc[4] CCM1Q_DATA_AT(004b4fcc) = "~";
static char text_need_pointer_operand_for_o_004b4fd0[40] CCM1Q_DATA_AT(004b4fd0) = "need pointer operand for *, ->, or []";
static char text_cannot_access_zero_sized_object[32] CCM1Q_DATA_AT(004b4ff8) = "cannot access zero sized object";
static char text_invalid_operand_for_or[32] CCM1Q_DATA_AT(004b5018) = "invalid operand for ++ or --";
static char text_typedef_must_declare_a_name[28] CCM1Q_DATA_AT(004b5038) = "typedef must declare a name";
static char text_anonymous_union_cannot_be_static[40] CCM1Q_DATA_AT(004b5054) = "anonymous union cannot be static member";
static char text_global_anonymous_union_must_be_s[40] CCM1Q_DATA_AT(004b507c) = "global anonymous union must be static";
static char text_function_member_illegal_in_anony[44] CCM1Q_DATA_AT(004b50a4) = "function member illegal in anonymous union";
static char text_private_protected_member_illegal[52] CCM1Q_DATA_AT(004b50d0) = "private/protected member illegal in anonymous union";
static char text_redefinition_of_tag_s_004b5104[28] CCM1Q_DATA_AT(004b5104) = "redefinition of tag '%s'";
static char text_invalid_use_of_type_s_004b5120[28] CCM1Q_DATA_AT(004b5120) = "invalid use of type '%s'";
static char text_doanon[8] CCM1Q_DATA_AT(004b513c) = "doanon";
static char text_doanon_004b5144[8] CCM1Q_DATA_AT(004b5144) = "doanon";
static char text_anonref[8] CCM1Q_DATA_AT(004b514c) = "anonref";
static char text_union_member_s_is_class_with_c[44] CCM1Q_DATA_AT(004b5154) = "union member '%s' is class with constructor";
static char text_union_member_s_is_class_with_d[44] CCM1Q_DATA_AT(004b5180) = "union member '%s' is class with destructor";
static char text_union_member_s_is_class_with_a[52] CCM1Q_DATA_AT(004b51ac) = "union member '%s' is class with assignment operator";
static char text_function_s_differs_from_virtu[56] CCM1Q_DATA_AT(004b51e0) = "function '%s' differs from virtual in return type only";
static uint8_t str_may_hide_virtual_function CCM1Q_DATA_AT(004b5218) = 0x19;
static uint8_t record_bytes_004b5219[43] CCM1Q_DATA_AT(004b5219) = {
    0x66, 0x75, 0x6e, 0x63, 0x74, 0x69, 0x6f, 0x6e, 0x20, 0x27, 0x25, 0x73,
    0x27, 0x20, 0x6d, 0x61, 0x79, 0x20, 0x68, 0x69, 0x64, 0x65, 0x20, 0x76,
    0x69, 0x72, 0x74, 0x75, 0x61, 0x6c, 0x20, 0x66, 0x75, 0x6e, 0x63, 0x74,
    0x69, 0x6f, 0x6e, 0x28, 0x73, 0x29, 0x00,
};
static char text_vtpoff[8] CCM1Q_DATA_AT(004b5244) = "vtpoff";
static char text_pvcnt[8] CCM1Q_DATA_AT(004b524c) = "pvcnt";
static char text_vtp_set[8] CCM1Q_DATA_AT(004b5254) = "vtp_set";
static char text_vt_gen[8] CCM1Q_DATA_AT(004b525c) = "vt_gen";
static char text_virtual_function_s_s_is_amb[40] CCM1Q_DATA_AT(004b5264) = "virtual function '%s::%s' is ambiguous";
static char text_vt_gen_004b528c[8] CCM1Q_DATA_AT(004b528c) = "vt_gen";
static char str_vtable_pure_entry_prefix[4] CCM1Q_DATA_AT(004b5294) = "_";
static char text_vt_gen2[8] CCM1Q_DATA_AT(004b5298) = "vt_gen2";
static char str_vtable_function_entry_prefix[4] CCM1Q_DATA_AT(004b52a0) = "_";
static char text_pure_error[12] CCM1Q_DATA_AT(004b52a4) = "_pure_error";
static uint8_t signal_restore CCM1Q_DATA_AT(004b52b0) = 1;
static uint8_t alignment_004b52b1[7] CCM1Q_DATA_AT(004b52b1) = {0};
static int32_t signal_list CCM1Q_DATA_AT(004b52b8) = 2;
static uint8_t alignment_004b52bc[4] CCM1Q_DATA_AT(004b52bc) = {0};
static uint32_t state_004b52c0 CCM1Q_DATA_AT(004b52c0) = 0;
static char text_virtual_space[16] CCM1Q_DATA_AT(004b52c4) = "virtual space";
static char text_c[8] CCM1Q_DATA_AT(004b52d4) = "(%c) ";
static uint8_t storage_004b52dc[4] CCM1Q_DATA_AT(004b52dc) = {0};
static char text_vopen_blksz[12] CCM1Q_DATA_AT(004b52e0) = "vopen blksz";
static char string_004b52ec[4] CCM1Q_DATA_AT(004b52ec) = "\n";
static char text_c_004b52f0[8] CCM1Q_DATA_AT(004b52f0) = "(%c) ";
static uint8_t storage_004b52f8[4] CCM1Q_DATA_AT(004b52f8) = {0};
static char text_vopen_bufs_per_set[20] CCM1Q_DATA_AT(004b52fc) = "vopen bufs_per_set";
static char string_004b5310[4] CCM1Q_DATA_AT(004b5310) = "\n";
static char text_c_004b5314[8] CCM1Q_DATA_AT(004b5314) = "(%c) ";
static uint8_t storage_004b531c[4] CCM1Q_DATA_AT(004b531c) = {0};
static char text_vopen_n_sets[16] CCM1Q_DATA_AT(004b5320) = "vopen n_sets";
static char string_004b5330[4] CCM1Q_DATA_AT(004b5330) = "\n";
static char text_bufd_ptrs[12] CCM1Q_DATA_AT(004b5334) = "bufd ptrs";
static char text_not_enough_memory_for_specified[48] CCM1Q_DATA_AT(004b5340) = "Not enough memory for specified -M=%ld option";
static char text_c_004b5370[8] CCM1Q_DATA_AT(004b5370) = "(%c) ";
static uint8_t storage_004b5378[4] CCM1Q_DATA_AT(004b5378) = {0};
static char string_004b537c[4] CCM1Q_DATA_AT(004b537c) = "\n";
static char text_c_004b5380[8] CCM1Q_DATA_AT(004b5380) = "(%c) ";
static char state_004b5388[4] CCM1Q_DATA_AT(004b5388) = {0};
static char text_s_not_enough_memory[24] CCM1Q_DATA_AT(004b538c) = "%s not enough memory";
static char string_004b53a4[4] CCM1Q_DATA_AT(004b53a4) = "\n";
static char text_n_sets_buf_descrs[20] CCM1Q_DATA_AT(004b53a8) = "n_sets buf descrs";
static char text_n_sets_bufs[12] CCM1Q_DATA_AT(004b53bc) = "n_sets bufs";
static char text_n_sets_buf_descrs_004b53c8[20] CCM1Q_DATA_AT(004b53c8) = "n_sets buf descrs";
static char text_bufd_ptrs_2[16] CCM1Q_DATA_AT(004b53dc) = "bufd ptrs - 2";
static char text_c_004b53ec[8] CCM1Q_DATA_AT(004b53ec) = "(%c) ";
static char state_004b53f4[4] CCM1Q_DATA_AT(004b53f4) = {0};
static char text_s_virtual_space_reached_max_siz[56] CCM1Q_DATA_AT(004b53f8) = "%s virtual space reached max size: use '-M disk=yes'";
static char string_004b5430[4] CCM1Q_DATA_AT(004b5430) = "\n";
static char text_vfree_l_x_not_a_virtual_in_sp[44] CCM1Q_DATA_AT(004b5434) = "vfree: (%lX) not a virtual in space (%s)\n";
static char text_c_004b5460[8] CCM1Q_DATA_AT(004b5460) = "(%c) ";
static uint8_t storage_004b5468[4] CCM1Q_DATA_AT(004b5468) = {0};
static char string_004b546c[4] CCM1Q_DATA_AT(004b546c) = "\n";
static char text_buffers[8] CCM1Q_DATA_AT(004b5470) = "buffers";
static char text_buf_descrs[12] CCM1Q_DATA_AT(004b5478) = "buf descrs";
static char text_buf_descr_ptrs[16] CCM1Q_DATA_AT(004b5484) = "buf descr ptrs";
static char text_virtual_space_004b5494[16] CCM1Q_DATA_AT(004b5494) = "virtual space";
static char text_data_8_8l_x[8] CCM1Q_DATA_AT(004b54a4) = "%8.8lX";
static uint8_t identifier_extra_char CCM1Q_DATA_AT(004b54ac) = 0x61;
static uint8_t alignment_004b54ad[3] CCM1Q_DATA_AT(004b54ad) = {0};
static char hex_format_buffer[17] CCM1Q_DATA_AT(004b54b0) = {0};
static uint8_t hex_digits_end[3] CCM1Q_DATA_AT(004b54c1) = {0};
static int32_t sign_bit_masks_below CCM1Q_DATA_AT(004b54c4) = 0;
static int32_t sign_bit_masks CCM1Q_DATA_AT(004b54c8) = 0;
static uint8_t record_bytes_004b54cc[132] CCM1Q_DATA_AT(004b54cc) = {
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
static uint32_t low_bit_masks[34] CCM1Q_DATA_AT(004b5550) = {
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
static const void * release_version CCM1Q_DATA_AT(004b55d8) = ref_data_004b56b0_004b56b0;
static const void * release_date CCM1Q_DATA_AT(004b55dc) = ref_a14_oct1998_004b56b4;
static char a74_copyright198[63] CCM1Q_DATA_AT(004b55e0) = "@(#)7.4 Copyright 1982-1998 Software Development Systems, Inc.";
static uint8_t storage_004b561f[5] CCM1Q_DATA_AT(004b561f) = {0};
static char text_r[4] CCM1Q_DATA_AT(004b5624) = "r";
static char str_read_binary_mode[4] CCM1Q_DATA_AT(004b5628) = "rb";
static char write_mode_text[4] CCM1Q_DATA_AT(004b562c) = "w";
static char text_wb[4] CCM1Q_DATA_AT(004b5630) = "wb";
static char text_a_0[4] CCM1Q_DATA_AT(004b5634) = "a+";
static char text_ab[4] CCM1Q_DATA_AT(004b5638) = "ab";
static char text_r_0[4] CCM1Q_DATA_AT(004b563c) = "r+";
static char text_rb[4] CCM1Q_DATA_AT(004b5640) = "r+b";
static char ccm1q_open_mode[4] CCM1Q_DATA_AT(004b5644) = "w+";
static char text_wb_004b5648[4] CCM1Q_DATA_AT(004b5648) = "w+b";
static char text_a_1[4] CCM1Q_DATA_AT(004b564c) = "a+";
static char text_ab_004b5650[4] CCM1Q_DATA_AT(004b5650) = "a+b";
static uint32_t reset_page_length CCM1Q_DATA_AT(004b5654) = 1;
static uint8_t state_004b5658 CCM1Q_DATA_AT(004b5658) = 0;
static uint8_t alignment_004b5659[7] CCM1Q_DATA_AT(004b5659) = {0};
static char text_s_from_software_development_sys[48] CCM1Q_DATA_AT(004b5660) = "%s from Software Development Systems, Inc.\n\n";
static const void * release_notices[7] CCM1Q_DATA_AT(004b5690) = {
    ref_a_this_tool_is_the_p_004b56c0, ref_a_not_be_viewed_use_004b570c, ref_a_all_rights_reser_004b5758,
    ref_a_waiver_of_rights_004b57a4, ref_data_004b57e4_004b57e4, ref_a_copyright19821_004b57e8,
    ref_data_004b5820_004b5820,
};
static uint8_t alignment_004b56ac[4] CCM1Q_DATA_AT(004b56ac) = {0};
static uint8_t record_bytes_004b56b0[4] CCM1Q_DATA_AT(004b56b0) = { 0x37, 0x2e, 0x34, 0x00 };
static char text_data_14_oct_1998[12] CCM1Q_DATA_AT(004b56b4) = "14-Oct-1998";
static char text_this_tool_is_the_property_of_sof[76] CCM1Q_DATA_AT(004b56c0) = "This tool is the property of Software Development Systems, Inc. and may\n";
static char text_not_be_viewed_used_or_reproduce[76] CCM1Q_DATA_AT(004b570c) = "not be viewed, used or reproduced except under a valid written license.\n";
static char text_all_rights_reserved_copyright_n[76] CCM1Q_DATA_AT(004b5758) = "All rights reserved.  Copyright notices herein effect no publication or\n";
static char text_waiver_of_rights_under_contract_o[64] CCM1Q_DATA_AT(004b57a4) = "waiver of rights under contract or the law of trade secrets.\n";
static char string_004b57e4[4] CCM1Q_DATA_AT(004b57e4) = "\t";
static char text_copyright_1982_1998_software_dev[56] CCM1Q_DATA_AT(004b57e8) = "Copyright 1982-1998 Software Development Systems, Inc.";
static char string_004b5820[4] CCM1Q_DATA_AT(004b5820) = "\n";
static char text_release_s_s[24] CCM1Q_DATA_AT(004b5824) = "\n[ Release %s (%s) ]\n";
static char text_release_s[20] CCM1Q_DATA_AT(004b583c) = "\n[ Release %s ]\n";
static char text_abcdefghijklmnopqrstuvwxyz[28] CCM1Q_DATA_AT(004b5850) = "abcdefghijklmnopqrstuvwxyz";
static uint32_t program_path CCM1Q_DATA_AT(004b586c) = 0;
static char str_path_variable[8] CCM1Q_DATA_AT(004b5870) = "PATH";
static char text_exe[8] CCM1Q_DATA_AT(004b5878) = ".exe";
static char derived_output_name CCM1Q_DATA_AT(004b5880) = 0;
static uint8_t storage_004b5881[51] CCM1Q_DATA_AT(004b5881) = {0};
static uint8_t opt_14_copy CCM1Q_DATA_AT(004b58b4) = 0;
static uint8_t alignment_004b58b5[3] CCM1Q_DATA_AT(004b58b5) = {0};
static uint8_t opt_15_copy CCM1Q_DATA_AT(004b58b8) = 0;
static uint8_t alignment_004b58b9[3] CCM1Q_DATA_AT(004b58b9) = {0};
static uint32_t options_warning_mask CCM1Q_DATA_AT(004b58bc) = 0;
static uint32_t enabled_warning_classes CCM1Q_DATA_AT(004b58c0) = 0;
static uint32_t error_count CCM1Q_DATA_AT(004b58c4) = 0;
static uint32_t state_004b58c8 CCM1Q_DATA_AT(004b58c8) = 0;
static uint32_t state_004b58cc CCM1Q_DATA_AT(004b58cc) = 0;
static uint32_t state_004b58d0 CCM1Q_DATA_AT(004b58d0) = 0;
static const void * report_program_name CCM1Q_DATA_AT(004b58d4) = ref_data_004b58f4_004b58f4;
static uint8_t show_column CCM1Q_DATA_AT(004b58d8) = 0;
static uint8_t alignment_004b58d9[3] CCM1Q_DATA_AT(004b58d9) = {0};
static uint32_t state_004b58dc CCM1Q_DATA_AT(004b58dc) = 0;
static uint32_t state_004b58e0 CCM1Q_DATA_AT(004b58e0) = 0;
static uint32_t resync_hook CCM1Q_DATA_AT(004b58e4) = 0;
static uint32_t state_004b58e8 CCM1Q_DATA_AT(004b58e8) = 0;
static const void * link_address_004b58ec CCM1Q_DATA_AT(004b58ec) = ref_data_004b58f8_004b58f8;
static uint32_t state_004b58f0 CCM1Q_DATA_AT(004b58f0) = 0;
static uint8_t storage_004b58f4[8] CCM1Q_DATA_AT(004b58f4) = {0};
static char text_col[4] CCM1Q_DATA_AT(004b58fc) = "COL";
static char text_error[8] CCM1Q_DATA_AT(004b5900) = "error";
static char text_warning[8] CCM1Q_DATA_AT(004b5908) = "warning";
static char text_info[8] CCM1Q_DATA_AT(004b5910) = "info";
static char text_other[8] CCM1Q_DATA_AT(004b5918) = "other";
static char text_internal[12] CCM1Q_DATA_AT(004b5920) = "internal";
static char string_004b592c[4] CCM1Q_DATA_AT(004b592c) = "x\n";
static char string_004b5930[4] CCM1Q_DATA_AT(004b5930) = ":";
static char string_004b5934[4] CCM1Q_DATA_AT(004b5934) = ":";
static char string_004b5938[4] CCM1Q_DATA_AT(004b5938) = " ";
static char text_d_1[8] CCM1Q_DATA_AT(004b593c) = "(%d)";
static char string_004b5944[4] CCM1Q_DATA_AT(004b5944) = ": ";
static char string_004b5948[4] CCM1Q_DATA_AT(004b5948) = ": ";
static char string_004b594c[4] CCM1Q_DATA_AT(004b594c) = ": ";
static char text_internal_xitfcn[20] CCM1Q_DATA_AT(004b5950) = ": internal: xitfcn\n";
static uint8_t state_004b5964 CCM1Q_DATA_AT(004b5964) = 0;
static uint8_t alignment_004b5965[3] CCM1Q_DATA_AT(004b5965) = {0};
static char text_s_s_tmp[12] CCM1Q_DATA_AT(004b5968) = "%.*s%s.tmp";
static char text_data_05_05u[8] CCM1Q_DATA_AT(004b5974) = "%05.05u";
static char text_tmp[4] CCM1Q_DATA_AT(004b597c) = "TMP";
static char text_no_malloc_space_tmpset[28] CCM1Q_DATA_AT(004b5980) = "no malloc space (tmpset)\n";
static uint8_t storage_004b599c[4] CCM1Q_DATA_AT(004b599c) = {0};
static char text_no_malloc_space_svtmpnm[32] CCM1Q_DATA_AT(004b59a0) = "no malloc space (svtmpnm)\n";
static const void * virtual_pool_options CCM1Q_DATA_AT(004b59c0) = ref_data_004a2b60_004a2b60;
static uint16_t pool_disk_disabled CCM1Q_DATA_AT(004b59c4) = 1;
static uint8_t alignment_004b59c6[2] CCM1Q_DATA_AT(004b59c6) = {0};
static uint32_t minimum_pool_scale CCM1Q_DATA_AT(004b59c8) = 0;
static uint8_t alignment_004b59cc[4] CCM1Q_DATA_AT(004b59cc) = {0};
static char text_mem_config[16] CCM1Q_DATA_AT(004b59d0) = "mem_config";
static char text_memory_configur[48] CCM1Q_DATA_AT(004b59e0) = "memory configuration options; these may be";
static char text_acomma_separate[48] CCM1Q_DATA_AT(004b5a10) = "a comma separated list of any or all of:";
static char text_disk_yes_no_do_you[48] CCM1Q_DATA_AT(004b5a40) = "  disk=[yes|no]    do you wish to swap to disk\077";
static char text_max_memory_nuse_a[56] CCM1Q_DATA_AT(004b5a70) = "  max_memory=n     use at most 'n' bytes of memory";
static char text_nmay_have_suffix[56] CCM1Q_DATA_AT(004b5aa8) = "                   'n' may have suffix of 'K' or 'M'";
static char text_scale_minimum_ps[48] CCM1Q_DATA_AT(004b5ae0) = "  scale_minimum=p  scale minimum memory by 'p'";
static char text_pmust_be_apower_o[44] CCM1Q_DATA_AT(004b5b10) = "                   'p' must be a power of 2";
static uint16_t pool_disk_option CCM1Q_DATA_AT(004b5b3c) = 0;
static uint8_t alignment_004b5b3e[2] CCM1Q_DATA_AT(004b5b3e) = {0};
static uint32_t requested_virtual_memory_limit CCM1Q_DATA_AT(004b5b40) = 0;
static uint8_t alignment_004b5b44[4] CCM1Q_DATA_AT(004b5b44) = {0};

/* Memory option definitions and destination variables. */
static SdsMultiOptionEntry memory_options[4] CCM1Q_DATA_AT(004b5b48) = {
    { .name = (char *)ref_text_disk_004b5bd4, .destination = (void *)ref_pool_disk_option_004b5b3c, .specified = (char *)0, .append_mode = (char *)0, .flags = 0x0056 },
    { .name = (char *)ref_text_max_memory_004b5bdc, .destination = (void *)ref_requested_virtual_memory_limit_004b5b40, .specified = (char *)0, .append_mode = (char *)0, .flags = 0x00a0 },
    { .name = (char *)ref_text_scale_minimum_004b5be8, .destination = (void *)ref_minimum_pool_scale_004b59c8, .specified = (char *)0, .append_mode = (char *)0, .flags = 0x0022 },
    {0},
};

/* Configuration for the memory option list parser. */
static SdsMultiOptionGroup memory_option_groups[2] CCM1Q_DATA_AT(004b5b98) = {
    { .letter = 'M', .list_separator = ',', .entries = (SdsMultiOptionEntry *)ref_data_004b5b48_004b5b48 },
    {0},
};
static char text_option_mhas_inva[36] CCM1Q_DATA_AT(004b5bb0) = "option -M has invalid multiplier";
static char text_disk[8] CCM1Q_DATA_AT(004b5bd4) = "disk";
static char text_max_memory[12] CCM1Q_DATA_AT(004b5bdc) = "max_memory";
static char text_scale_minimum[16] CCM1Q_DATA_AT(004b5be8) = "scale_minimum";
static char text_characters_not_allowed_after_mn[36] CCM1Q_DATA_AT(004b5bf8) = "characters not allowed after -Mn";
static char text_scale_minimum_004b5c1c[16] CCM1Q_DATA_AT(004b5c1c) = "scale_minimum";
static char text_m_s_must_be_a_power_of_2[28] CCM1Q_DATA_AT(004b5c2c) = "-M %s must be a power of 2";
static char text_need_after_the_m_n[24] CCM1Q_DATA_AT(004b5c48) = "need ':' after the -M=n";
static char text_characters_not_allowed_after_m[36] CCM1Q_DATA_AT(004b5c60) = "characters not allowed after -M=n:m";
static char text_m_n_m_m_must_be_a_power_of_2[32] CCM1Q_DATA_AT(004b5c84) = "-M=n:m, m must be a power of 2";
static char text_maximum_virtual_memory_is_too_lo[36] CCM1Q_DATA_AT(004b5ca4) = "maximum virtual memory is too low";
static uint16_t target_magic CCM1Q_DATA_AT(004b5cc8) = 0;
static uint8_t alignment_004b5cca[2] CCM1Q_DATA_AT(004b5cca) = {0};
static uint32_t target_index_word CCM1Q_DATA_AT(004b5ccc) = 0xffffffff;
static uint8_t target_family_filter CCM1Q_DATA_AT(004b5cd0) = 0;
static uint8_t alignment_004b5cd1[3] CCM1Q_DATA_AT(004b5cd1) = {0};
static char text_m32r[8] CCM1Q_DATA_AT(004b5cd4) = "m32r";
static char text_option_c[16] CCM1Q_DATA_AT(004b5cdc) = "option -%c: ";
static char text_sunknown_target_40s[28] CCM1Q_DATA_AT(004b5cec) = "%sunknown target '%.40s'";
static char text_m32r_0[8] CCM1Q_DATA_AT(004b5d08) = "m32r";
static char text_m32r_1[8] CCM1Q_DATA_AT(004b5d10) = "m32r";
static char text_data_0x_x_unknown_target_magic[28] CCM1Q_DATA_AT(004b5d18) = "0x%X: unknown target magic";
static char string_004b5d34[4] CCM1Q_DATA_AT(004b5d34) = "/";
static char text_m32r_2[8] CCM1Q_DATA_AT(004b5d38) = "m32r";
static char text_trgt_strv[12] CCM1Q_DATA_AT(004b5d40) = "trgt_strv";
static char text_s_12[8] CCM1Q_DATA_AT(004b5d4c) = "\"%s\"";
static char text_s_13[8] CCM1Q_DATA_AT(004b5d54) = "(%s)";
static char text_line_ld[12] CCM1Q_DATA_AT(004b5d5c) = "line %ld";
static char text_col_d[8] CCM1Q_DATA_AT(004b5d68) = " col %d";
static char line_number_zero_text[8] CCM1Q_DATA_AT(004b5d70) = "    0";
static char line_number_format[8] CCM1Q_DATA_AT(004b5d78) = "%5u";
static uint8_t state_004b5d80 CCM1Q_DATA_AT(004b5d80) = 0;
static uint8_t alignment_004b5d81[3] CCM1Q_DATA_AT(004b5d81) = {0};
static uint32_t decode_unicode_escape_mode CCM1Q_DATA_AT(004b5d84) = 0;
static char text_data_0123456789abcdef[17] CCM1Q_DATA_AT(004b5d88) = "0123456789abcdef";
static uint8_t storage_004b5d99[11] CCM1Q_DATA_AT(004b5d99) = {0};
static uint32_t virtual_memory_limit CCM1Q_DATA_AT(004b5da4) = 0;
static uint32_t size CCM1Q_DATA_AT(004b5da8) = 0;
static uint8_t minimum_memory_selected CCM1Q_DATA_AT(004b5dac) = 0;
static uint8_t record_bytes_004b5dad[19] CCM1Q_DATA_AT(004b5dad) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static char byte_table_004b5dc0 CCM1Q_DATA_AT(004b5dc0) = 0x30;
static char a123456789abcde[19] CCM1Q_DATA_AT(004b5dc1) = "123456789ABCDEF";
static const void * pager_quit_callback[2] CCM1Q_DATA_AT(004b5dd4) = { ref_quit_pager_success_00495040, ref_quit_pager_failure_00495055 };
static char text_m_o_r_e[16] CCM1Q_DATA_AT(004b5ddc) = "... M O R E ...";
static char text_storage_004b5dec[20] CCM1Q_DATA_AT(004b5dec) = "\r               \r";
static char text_return_1_line_space_1_page_5[140] CCM1Q_DATA_AT(004b5e00) = "<return>    1 line\n<space>     1 page\n5<space>    5 lines\n7<return>   7 lines (new page size)\nx           cancel \"more\"\nq           exit\n";
static uint32_t pager_byte_sink CCM1Q_DATA_AT(004b5e8c) = 0;
static uint32_t state_004b5e90 CCM1Q_DATA_AT(004b5e90) = 0;
static char text_exe_0[8] CCM1Q_DATA_AT(004b5e94) = ".exe";
static char string_004b5e9c[4] CCM1Q_DATA_AT(004b5e9c) = "/";
static uint8_t fold_path_case CCM1Q_DATA_AT(004b5ea0) = 1;
static uint8_t alignment_004b5ea1[3] CCM1Q_DATA_AT(004b5ea1) = {0};
static uint32_t state_004b5ea4 CCM1Q_DATA_AT(004b5ea4) = 0;
static uint32_t state_004b5ea8 CCM1Q_DATA_AT(004b5ea8) = 0;
static char text_system_error_code_d[24] CCM1Q_DATA_AT(004b5eac) = "system error code = %d\n";
static char text_s_14[4] CCM1Q_DATA_AT(004b5ec4) = "%s\n";
static char text_c_null_list_element[24] CCM1Q_DATA_AT(004b5ec8) = "-%c: null list element";
static char text_c_unknown_s_option[32] CCM1Q_DATA_AT(004b5ee0) = "-%c: unknown '%s' option";
static char text_c_multiple_definitions_of_s[48] CCM1Q_DATA_AT(004b5f00) = "-%c: multiple definitions of '%s' not allowed";
static char text_c_no_definition_given_for_s[40] CCM1Q_DATA_AT(004b5f30) = "-%c: no definition given for '%s'";
static char text_c_can_t_append_with_s[32] CCM1Q_DATA_AT(004b5f58) = "-%c: can't append with '%s'";
static char text_c_s_requires_a_number[32] CCM1Q_DATA_AT(004b5f78) = "-%c: '%s' requires a number";
static char text_c_no_default[16] CCM1Q_DATA_AT(004b5f98) = "-%c: no default";
static char text_c_can_t_assign_a_value_to_s[40] CCM1Q_DATA_AT(004b5fa8) = "-%c: can't assign a value to '%s'";
static char text_c_not_in_opt_multi[24] CCM1Q_DATA_AT(004b5fd0) = "-%c: not in opt_multi";
static char text_c_s_requires_a_boolean_val[40] CCM1Q_DATA_AT(004b5fe8) = "-%c: '%s' requires a boolean value";
static const void * option_true_spellings CCM1Q_DATA_AT(004b6010) = ref_data_004b603c_004b603c;
static const void * link_addresses_004b6014[3] CCM1Q_DATA_AT(004b6014) = { ref_data_004b6040_004b6040, ref_a_true_004b6044, ref_a_y_004b604c };
static uint8_t storage_004b6020[8] CCM1Q_DATA_AT(004b6020) = {0};
static const void * option_false_spellings CCM1Q_DATA_AT(004b6028) = ref_a_off_004b6050;
static const void * link_addresses_004b602c[3] CCM1Q_DATA_AT(004b602c) = { ref_a_no_0_004b6054, ref_a_false_004b6058, ref_a_n_004b6060 };
static uint8_t record_bytes_004b6038[12] CCM1Q_DATA_AT(004b6038) = { 0x00, 0x00, 0x00, 0x00, 0x6f, 0x6e, 0x00, 0x00, 0x79, 0x65, 0x73, 0x00 };
static char text_data_true[8] CCM1Q_DATA_AT(004b6044) = "true";
static char text_y[4] CCM1Q_DATA_AT(004b604c) = "y";
static char text_off[4] CCM1Q_DATA_AT(004b6050) = "off";
static char text_no_0[4] CCM1Q_DATA_AT(004b6054) = "no";
static char text_data_false[8] CCM1Q_DATA_AT(004b6058) = "false";
static char text_n[4] CCM1Q_DATA_AT(004b6060) = "n";
static uint8_t empty_option_value[4] CCM1Q_DATA_AT(004b6064) = {0};
static uint8_t console_hook_active CCM1Q_DATA_AT(004b6068) = 0;
static uint8_t alignment_004b6069[3] CCM1Q_DATA_AT(004b6069) = {0};
static uint32_t console_state_depth CCM1Q_DATA_AT(004b606c) = 0;
static uint8_t console_extended_key_pending CCM1Q_DATA_AT(004b6070) = 0;
static uint8_t alignment_004b6071[3] CCM1Q_DATA_AT(004b6071) = {0};
static int32_t console_retry_ticks CCM1Q_DATA_AT(004b6074) = 15;
static uint8_t alignment_004b6078[8] CCM1Q_DATA_AT(004b6078) = {0};
static const void * link_address_004b6080 CCM1Q_DATA_AT(004b6080) = ref_data_004beef0_004beef0;
static uint8_t storage_004b6084[4] CCM1Q_DATA_AT(004b6084) = {0};
static const void * link_address_004b6088 CCM1Q_DATA_AT(004b6088) = ref_data_004beef0_004beef0;
static uint8_t record_bytes_004b608c[20] CCM1Q_DATA_AT(004b608c) = {
    0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static uint8_t debug_output_file[32] CCM1Q_DATA_AT(004b60a0) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x02, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static uint8_t error_output_file[32] CCM1Q_DATA_AT(004b60c0) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x02, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static uint8_t storage_004b60e0[544] CCM1Q_DATA_AT(004b60e0) = {0};
static uint32_t state_004b6300 CCM1Q_DATA_AT(004b6300) = 0;
static uint8_t alignment_004b6304[12] CCM1Q_DATA_AT(004b6304) = {0};
static const void * lib_pctype[2] CCM1Q_DATA_AT(004b6310) = { ref_data_004b631a_004b631a, ref_data_004b631a_004b631a };
static uint8_t record_bytes_004b6318[516] CCM1Q_DATA_AT(004b6318) = {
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
static int32_t lib_mb_cur_max CCM1Q_DATA_AT(004b651c) = 1;
static uint8_t record_bytes_004b6520[16] CCM1Q_DATA_AT(004b6520) = {
    0x2e, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static int32_t lib_errno CCM1Q_DATA_AT(004b6530) = 0;
static int32_t crt_doserrno CCM1Q_DATA_AT(004b6534) = 0;
static uint32_t state_004b6538 CCM1Q_DATA_AT(004b6538) = 0;
static uint32_t crt_os_build CCM1Q_DATA_AT(004b653c) = 0;
static uint32_t crt_os_version CCM1Q_DATA_AT(004b6540) = 0;
static uint32_t crt_os_major CCM1Q_DATA_AT(004b6544) = 0;
static uint32_t crt_os_minor CCM1Q_DATA_AT(004b6548) = 0;
static int32_t argc CCM1Q_DATA_AT(004b654c) = 0;
static uint32_t argv CCM1Q_DATA_AT(004b6550) = 0;
static uint8_t alignment_004b6554[4] CCM1Q_DATA_AT(004b6554) = {0};
static uint32_t envp CCM1Q_DATA_AT(004b6558) = 0;
static uint32_t initial_envp CCM1Q_DATA_AT(004b655c) = 0;
static uint32_t wide_envp CCM1Q_DATA_AT(004b6560) = 0;
static uint8_t alignment_004b6564[4] CCM1Q_DATA_AT(004b6564) = {0};
static uint32_t state_004b6568 CCM1Q_DATA_AT(004b6568) = 0;
static uint8_t alignment_004b656c[4] CCM1Q_DATA_AT(004b656c) = {0};
static uint8_t state_004b6570 CCM1Q_DATA_AT(004b6570) = 0;
static uint8_t alignment_004b6571[3] CCM1Q_DATA_AT(004b6571) = {0};
static uint32_t state_004b6574 CCM1Q_DATA_AT(004b6574) = 0;
static uint32_t state_004b6578 CCM1Q_DATA_AT(004b6578) = 0;
static uint8_t alignment_004b657c[4] CCM1Q_DATA_AT(004b657c) = {0};
static uint8_t crt_clock_epoch[12] CCM1Q_DATA_AT(004b6580) = {0};
static uint8_t storage_004b658c[4] CCM1Q_DATA_AT(004b658c) = {0};
static uint32_t startup_environment_block CCM1Q_DATA_AT(004b6590) = 0;
static uint8_t alignment_004b6594[4] CCM1Q_DATA_AT(004b6594) = {0};
static const void * crt_fatal_exit CCM1Q_DATA_AT(004b6598) = ref_data_004977d0_004977d0;
static int32_t crt_error_output_mode CCM1Q_DATA_AT(004b659c) = 0;
static int32_t crt_application_type CCM1Q_DATA_AT(004b65a0) = 1;
static uint32_t crt_interrupt_handler CCM1Q_DATA_AT(004b65a4) = 0;
static uint32_t crt_break_handler CCM1Q_DATA_AT(004b65a8) = 0;
static uint32_t crt_abort_handler CCM1Q_DATA_AT(004b65ac) = 0;
static uint32_t crt_terminate_handler CCM1Q_DATA_AT(004b65b0) = 0;
static int32_t crt_console_registered CCM1Q_DATA_AT(004b65b4) = 0;

/* Runtime error messages indexed by error number. */
static const char * runtime_error_messages[44] CCM1Q_DATA_AT(004b65b8) = {
    ref_text_no_error_004a05e8,
    ref_text_operation_not_permitted_004a05d0,
    ref_text_no_such_file_or_directory_004a05b4,
    ref_text_no_such_process_004a05a4,
    ref_text_interrupted_function_call_004a0588,
    ref_text_input_output_error_004a0574,
    ref_text_no_such_device_or_address_004a0558,
    ref_text_arg_list_too_long_004a0544,
    ref_text_exec_format_error_004a0530,
    ref_text_bad_file_descriptor_004a051c,
    ref_text_no_child_processes_004a0508,
    ref_text_resource_temporarily_unavailable_004a04e4,
    ref_text_not_enough_space_004a04d0,
    ref_text_permission_denied_004a04bc,
    ref_text_bad_address_004a04b0,
    ref_text_unknown_error_004a04a0,
    ref_text_resource_device_004a0490,
    ref_text_file_exists_004a0484,
    ref_text_improper_link_004a0474,
    ref_text_no_such_device_004a0464,
    ref_text_not_a_directory_004a0454,
    ref_text_is_a_directory_004a0444,
    ref_text_invalid_argument_004a0430,
    ref_text_too_many_open_files_in_system_004a0410,
    ref_text_too_many_open_files_004a03fc,
    ref_text_inappropriate_i_o_control_operat_004a03d8,
    ref_text_unknown_error_004a04a0,
    ref_text_file_too_large_004a03c8,
    ref_text_no_space_left_on_device_004a03b0,
    ref_text_invalid_seek_004a03a0,
    ref_text_read_only_file_system_004a0388,
    ref_text_too_many_links_004a0378,
    ref_text_broken_pipe_004a036c,
    ref_text_domain_error_004a035c,
    ref_text_result_too_large_004a0348,
    ref_text_unknown_error_004a04a0,
    ref_text_resource_deadlock_avoided_004a032c,
    ref_text_unknown_error_004a04a0,
    ref_text_filename_too_long_004a0318,
    ref_text_no_locks_available_004a0304,
    ref_text_function_not_implemented_004a02e8,
    ref_text_directory_not_empty_004a02d4,
    ref_text_illegal_byte_sequence_004a02bc,
    ref_text_unknown_error_004a04a0,
};
static uint32_t lib_sys_nerr CCM1Q_DATA_AT(004b6668) = 0x0000002b;
static uint8_t alignment_004b666c[4] CCM1Q_DATA_AT(004b666c) = {0};

/* Console keys with an enhanced scan code. */
static struct extended_key_map extended_key_map[12] CCM1Q_DATA_AT(004b6670) = {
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
static unsigned char normal_key_map[89][4][2] CCM1Q_DATA_AT(004b66e8) = {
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
static uint32_t console_pending_byte CCM1Q_DATA_AT(004b69b0) = 0xffffffff;
static uint8_t alignment_004b69b4[4] CCM1Q_DATA_AT(004b69b4) = {0};
static uint8_t multibyte_types[257] CCM1Q_DATA_AT(004b69b8) = {0};
static uint8_t storage_004b6ab9[3] CCM1Q_DATA_AT(004b6ab9) = {0};
static uint32_t multibyte_code_page CCM1Q_DATA_AT(004b6abc) = 0;
static uint32_t multibyte_locale CCM1Q_DATA_AT(004b6ac0) = 0;
static uint8_t alignment_004b6ac4[4] CCM1Q_DATA_AT(004b6ac4) = {0};
static uint32_t multibyte_lowercase CCM1Q_DATA_AT(004b6ac8) = 0;
static uint16_t state_004b6acc CCM1Q_DATA_AT(004b6acc) = 0;
static uint16_t state_004b6ace CCM1Q_DATA_AT(004b6ace) = 0;
static uint16_t state_004b6ad0 CCM1Q_DATA_AT(004b6ad0) = 0;
static uint16_t state_004b6ad2 CCM1Q_DATA_AT(004b6ad2) = 0;
static int32_t multibyte_uses_system_page CCM1Q_DATA_AT(004b6ad4) = 0;
static uint8_t multibyte_range_flags CCM1Q_DATA_AT(004b6ad8) = 1;
static uint8_t record_bytes_004b6ad9[7] CCM1Q_DATA_AT(004b6ad9) = { 0x02, 0x04, 0x08, 0x00, 0x00, 0x00, 0x00 };
static uint8_t msvc_code_pages[240] CCM1Q_DATA_AT(004b6ae0) = {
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
static uint8_t storage_004b6bd0[8] CCM1Q_DATA_AT(004b6bd0) = {0};
static const void * link_address_004b6bd8 CCM1Q_DATA_AT(004b6bd8) = ref_a_null_004a0610;
static const void * link_address_004b6bdc CCM1Q_DATA_AT(004b6bdc) = ref_a_null_0_004a0600;
static uint8_t record_bytes_004b6be0[12] CCM1Q_DATA_AT(004b6be0) = { 0xff, 0xff, 0xff, 0xff, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static uint32_t state_004b6bec CCM1Q_DATA_AT(004b6bec) = 0;
static uint8_t record_bytes_004b6bf0[24] CCM1Q_DATA_AT(004b6bf0) = {
    0x20, 0x05, 0x93, 0x19, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static uint8_t crt_exception_actions[120] CCM1Q_DATA_AT(004b6c08) = {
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
static uint32_t crt_first_floating_action CCM1Q_DATA_AT(004b6c80) = 3;
static uint32_t crt_floating_action_count CCM1Q_DATA_AT(004b6c84) = 7;
static uint32_t crt_exception_action_count CCM1Q_DATA_AT(004b6c88) = 0x0000000a;
static int32_t crt_floating_subcode CCM1Q_DATA_AT(004b6c8c) = 140;
static uint32_t crt_exception_pointers CCM1Q_DATA_AT(004b6c90) = 0;
static uint8_t alignment_004b6c94[4] CCM1Q_DATA_AT(004b6c94) = {0};
static int32_t environment_api_mode CCM1Q_DATA_AT(004b6c98) = 0;
static uint8_t alignment_004b6c9c[4] CCM1Q_DATA_AT(004b6c9c) = {0};
static int32_t value_004b6ca0 CCM1Q_DATA_AT(004b6ca0) = 2;
static const void * link_address_004b6ca4 CCM1Q_DATA_AT(004b6ca4) = ref_a_r6002_floating_p_004a08c8;
static uint8_t record_bytes_004b6ca8[4] CCM1Q_DATA_AT(004b6ca8) = { 0x08, 0x00, 0x00, 0x00 };
static const void * link_address_004b6cac CCM1Q_DATA_AT(004b6cac) = ref_a_r6008_not_enough_004a089c;
static uint8_t record_bytes_004b6cb0[4] CCM1Q_DATA_AT(004b6cb0) = { 0x09, 0x00, 0x00, 0x00 };
static const void * link_address_004b6cb4 CCM1Q_DATA_AT(004b6cb4) = ref_a_r6009_not_enough_004a0870;
static uint8_t record_bytes_004b6cb8[4] CCM1Q_DATA_AT(004b6cb8) = { 0x0a, 0x00, 0x00, 0x00 };
static const void * link_address_004b6cbc CCM1Q_DATA_AT(004b6cbc) = ref_a_abnormal_progra_004a084c;
static uint8_t record_bytes_004b6cc0[4] CCM1Q_DATA_AT(004b6cc0) = { 0x10, 0x00, 0x00, 0x00 };
static const void * link_address_004b6cc4 CCM1Q_DATA_AT(004b6cc4) = ref_a_r6016_not_enough_004a0820;
static uint8_t record_bytes_004b6cc8[4] CCM1Q_DATA_AT(004b6cc8) = { 0x11, 0x00, 0x00, 0x00 };
static const void * link_address_004b6ccc CCM1Q_DATA_AT(004b6ccc) = ref_a_r6017_unexpecte_004a07f0;
static uint8_t record_bytes_004b6cd0[4] CCM1Q_DATA_AT(004b6cd0) = { 0x12, 0x00, 0x00, 0x00 };
static const void * link_address_004b6cd4 CCM1Q_DATA_AT(004b6cd4) = ref_a_r6018_unexpecte_004a07cc;
static uint8_t record_bytes_004b6cd8[4] CCM1Q_DATA_AT(004b6cd8) = { 0x13, 0x00, 0x00, 0x00 };
static const void * link_address_004b6cdc CCM1Q_DATA_AT(004b6cdc) = ref_a_r6019_unable_to_o_004a07a0;
static uint8_t record_bytes_004b6ce0[4] CCM1Q_DATA_AT(004b6ce0) = { 0x18, 0x00, 0x00, 0x00 };
static const void * link_address_004b6ce4 CCM1Q_DATA_AT(004b6ce4) = ref_a_r6024_not_enough_004a0768;
static uint8_t record_bytes_004b6ce8[4] CCM1Q_DATA_AT(004b6ce8) = { 0x19, 0x00, 0x00, 0x00 };
static const void * link_address_004b6cec CCM1Q_DATA_AT(004b6cec) = ref_a_r6025_pure_virtu_004a0740;
static uint8_t record_bytes_004b6cf0[4] CCM1Q_DATA_AT(004b6cf0) = { 0x1a, 0x00, 0x00, 0x00 };
static const void * link_address_004b6cf4 CCM1Q_DATA_AT(004b6cf4) = ref_a_r6026_not_enough_004a0708;
static uint8_t record_bytes_004b6cf8[4] CCM1Q_DATA_AT(004b6cf8) = { 0x1b, 0x00, 0x00, 0x00 };
static const void * link_address_004b6cfc CCM1Q_DATA_AT(004b6cfc) = ref_a_r6027_not_enough_004a06d0;
static uint8_t record_bytes_004b6d00[4] CCM1Q_DATA_AT(004b6d00) = { 0x78, 0x00, 0x00, 0x00 };
static const void * link_address_004b6d04 CCM1Q_DATA_AT(004b6d04) = ref_a_domain_error_0_004a06c0;
static uint8_t record_bytes_004b6d08[4] CCM1Q_DATA_AT(004b6d08) = { 0x79, 0x00, 0x00, 0x00 };
static const void * link_address_004b6d0c CCM1Q_DATA_AT(004b6d0c) = ref_a_sing_error_004a06b0;
static uint8_t record_bytes_004b6d10[4] CCM1Q_DATA_AT(004b6d10) = { 0x7a, 0x00, 0x00, 0x00 };
static const void * link_address_004b6d14 CCM1Q_DATA_AT(004b6d14) = ref_a_tloss_error_004a06a0;
static uint8_t record_bytes_004b6d18[4] CCM1Q_DATA_AT(004b6d18) = { 0xfc, 0x00, 0x00, 0x00 };
static const void * link_address_004b6d1c CCM1Q_DATA_AT(004b6d1c) = ref_data_004a069c_004a069c;
static uint8_t record_bytes_004b6d20[4] CCM1Q_DATA_AT(004b6d20) = { 0xff, 0x00, 0x00, 0x00 };
static const void * link_address_004b6d24 CCM1Q_DATA_AT(004b6d24) = ref_a_runtime_error_004a068c;
static uint32_t crt_message_banner_callback CCM1Q_DATA_AT(004b6d28) = 0;
static int32_t crt_new_mode CCM1Q_DATA_AT(004b6d2c) = 0;
static uint8_t record_bytes_004b6d30[4] CCM1Q_DATA_AT(004b6d30) = { 0x01, 0x00, 0x00, 0x00 };
static int32_t value_004b6d34 CCM1Q_DATA_AT(004b6d34) = 22;
static uint8_t record_bytes_004b6d38[352] CCM1Q_DATA_AT(004b6d38) = {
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
static uint32_t h_console_input CCM1Q_DATA_AT(004b6e98) = 0xfffffffe;
static uint32_t h_object CCM1Q_DATA_AT(004b6e9c) = 0xfffffffe;
static uint8_t storage_004b6ea0[8] CCM1Q_DATA_AT(004b6ea0) = {0};
static uint32_t ctype_locale CCM1Q_DATA_AT(004b6ea8) = 0;
static uint8_t storage_004b6eac[12] CCM1Q_DATA_AT(004b6eac) = {0};
static uint32_t locale_code_page CCM1Q_DATA_AT(004b6eb8) = 0;
static uint8_t alignment_004b6ebc[4] CCM1Q_DATA_AT(004b6ebc) = {0};
static const void * link_address_004b6ec0 CCM1Q_DATA_AT(004b6ec0) = ref_crt_fptrap_0049e2d0;
static const void * link_addresses_004b6ec4[2] CCM1Q_DATA_AT(004b6ec4) = { ref_crt_fptrap_0049e2d0, ref_crt_fptrap_0049e2d0 };
static const void * link_addresses_004b6ecc[3] CCM1Q_DATA_AT(004b6ecc) = { ref_crt_fptrap_0049e2d0, ref_crt_fptrap_0049e2d0, ref_crt_fptrap_0049e2d0 };
static uint8_t alignment_004b6ed8[8] CCM1Q_DATA_AT(004b6ed8) = {0};
static uint32_t state_004b6ee0 CCM1Q_DATA_AT(004b6ee0) = 0;
static uint8_t alignment_004b6ee4[4] CCM1Q_DATA_AT(004b6ee4) = {0};
static uint32_t value_004b6ee8 CCM1Q_DATA_AT(004b6ee8) = 0x00007080;
static uint32_t value_004b6eec CCM1Q_DATA_AT(004b6eec) = 1;
static uint32_t value_004b6ef0 CCM1Q_DATA_AT(004b6ef0) = 0xfffff1f0;
static uint8_t alignment_004b6ef4[4] CCM1Q_DATA_AT(004b6ef4) = {0};
static uint8_t record_bytes_004b6ef8[128] CCM1Q_DATA_AT(004b6ef8) = {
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
static const void * destination CCM1Q_DATA_AT(004b6f78) = ref_data_004b6ef8_004b6ef8;
static const void * link_address_004b6f7c CCM1Q_DATA_AT(004b6f7c) = ref_data_004b6f38_004b6f38;
static uint32_t state_004b6f80 CCM1Q_DATA_AT(004b6f80) = 0;
static uint8_t alignment_004b6f84[4] CCM1Q_DATA_AT(004b6f84) = {0};
static uint32_t value_004b6f88 CCM1Q_DATA_AT(004b6f88) = 0xffffffff;
static uint32_t state_004b6f8c CCM1Q_DATA_AT(004b6f8c) = 0;
static uint32_t state_004b6f90 CCM1Q_DATA_AT(004b6f90) = 0;
static uint8_t alignment_004b6f94[4] CCM1Q_DATA_AT(004b6f94) = {0};
static uint32_t value_004b6f98 CCM1Q_DATA_AT(004b6f98) = 0xffffffff;
static uint32_t state_004b6f9c CCM1Q_DATA_AT(004b6f9c) = 0;
static uint32_t state_004b6fa0 CCM1Q_DATA_AT(004b6fa0) = 0;
static uint32_t state_004b6fa4 CCM1Q_DATA_AT(004b6fa4) = 0;
static uint32_t message_box_a CCM1Q_DATA_AT(004b6fa8) = 0;
static uint32_t get_active_window CCM1Q_DATA_AT(004b6fac) = 0;
static uint32_t get_last_active_popup CCM1Q_DATA_AT(004b6fb0) = 0;
static uint8_t alignment_004b6fb4[4] CCM1Q_DATA_AT(004b6fb4) = {0};
static int32_t case_api_mode CCM1Q_DATA_AT(004b6fb8) = 0;
static uint8_t alignment_004b6fbc[4] CCM1Q_DATA_AT(004b6fbc) = {0};
static int32_t compare_api_mode CCM1Q_DATA_AT(004b6fc0) = 0;
static uint8_t alignment_004b6fc4[12] CCM1Q_DATA_AT(004b6fc4) = {0};
static uint32_t state_004b6fd0 CCM1Q_DATA_AT(004b6fd0) = 0;
static uint8_t alignment_004b6fd4[4] CCM1Q_DATA_AT(004b6fd4) = {0};
static uint32_t state_004b6fd8 CCM1Q_DATA_AT(004b6fd8) = 0;
static uint32_t state_004b6fdc CCM1Q_DATA_AT(004b6fdc) = 0;
static uint32_t state_004b6fe0 CCM1Q_DATA_AT(004b6fe0) = 0;
static uint32_t state_004b6fe4 CCM1Q_DATA_AT(004b6fe4) = 0;
static uint32_t state_004b6fe8 CCM1Q_DATA_AT(004b6fe8) = 0;
static uint32_t state_004b6fec CCM1Q_DATA_AT(004b6fec) = 0;
static uint32_t state_004b6ff0 CCM1Q_DATA_AT(004b6ff0) = 0;
static uint32_t state_004b6ff4 CCM1Q_DATA_AT(004b6ff4) = 0;
static uint32_t state_004b6ff8 CCM1Q_DATA_AT(004b6ff8) = 0;
static int32_t state_004b6ffc CCM1Q_DATA_AT(004b6ffc) = 0;
static int32_t value_004b7000 CCM1Q_DATA_AT(004b7000) = -1;
static uint8_t record_bytes_004b7004[48] CCM1Q_DATA_AT(004b7004) = {
    0x1e, 0x00, 0x00, 0x00, 0x3b, 0x00, 0x00, 0x00, 0x5a, 0x00, 0x00, 0x00,
    0x78, 0x00, 0x00, 0x00, 0x97, 0x00, 0x00, 0x00, 0xb5, 0x00, 0x00, 0x00,
    0xd4, 0x00, 0x00, 0x00, 0xf3, 0x00, 0x00, 0x00, 0x11, 0x01, 0x00, 0x00,
    0x30, 0x01, 0x00, 0x00, 0x4e, 0x01, 0x00, 0x00, 0x6d, 0x01, 0x00, 0x00,
};
static int32_t state_004b7034 CCM1Q_DATA_AT(004b7034) = 0;
static int32_t value_004b7038 CCM1Q_DATA_AT(004b7038) = -1;
static uint8_t record_bytes_004b703c[52] CCM1Q_DATA_AT(004b703c) = {
    0x1e, 0x00, 0x00, 0x00, 0x3a, 0x00, 0x00, 0x00, 0x59, 0x00, 0x00, 0x00,
    0x77, 0x00, 0x00, 0x00, 0x96, 0x00, 0x00, 0x00, 0xb4, 0x00, 0x00, 0x00,
    0xd3, 0x00, 0x00, 0x00, 0xf2, 0x00, 0x00, 0x00, 0x10, 0x01, 0x00, 0x00,
    0x2f, 0x01, 0x00, 0x00, 0x4d, 0x01, 0x00, 0x00, 0x6c, 0x01, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static int32_t cxx_deferred_qualified_lookup CCM1Q_DATA_AT(004b7070) = 0;
static uint32_t cxx_deferred_receiver_type CCM1Q_DATA_AT(004b7074) = 0;
static uint32_t cxx_deferred_access_member CCM1Q_DATA_AT(004b7078) = 0;
static int32_t cxx_deferred_static_context CCM1Q_DATA_AT(004b707c) = 0;
static uint32_t cxx_replaying_access_check CCM1Q_DATA_AT(004b7080) = 0;
static uint32_t cxx_deferred_declaring_class CCM1Q_DATA_AT(004b7084) = 0;
static int32_t cxx_deferred_inherited_access CCM1Q_DATA_AT(004b7088) = 0;
static uint32_t cxx_deferred_base_path CCM1Q_DATA_AT(004b708c) = 0;
static uint32_t allocation_list_head CCM1Q_DATA_AT(004b7090) = 0;
static uint32_t ccm1q_cost_head CCM1Q_DATA_AT(004b7094) = 0;
static uint32_t allocation_list_tail CCM1Q_DATA_AT(004b7098) = 0;
static uint8_t alignment_004b709c[4] CCM1Q_DATA_AT(004b709c) = {0};
static uint8_t storage_004b70a0[16] CCM1Q_DATA_AT(004b70a0) = {0};
static uint32_t internal_label_counter CCM1Q_DATA_AT(004b70b0) = 0;
static uint8_t alignment_004b70b4[4] CCM1Q_DATA_AT(004b70b4) = {0};
static uint32_t last_action_kind CCM1Q_DATA_AT(004b70b8) = 0;
static uint32_t last_listing_line_number CCM1Q_DATA_AT(004b70bc) = 0;
static uint8_t diagnostic_context_buffer CCM1Q_DATA_AT(004b70c0) = 0;
static uint8_t storage_004b70c1[55] CCM1Q_DATA_AT(004b70c1) = {0};
static uint8_t type_text_buffer CCM1Q_DATA_AT(004b70f8) = 0;
static uint8_t storage_004b70f9[55] CCM1Q_DATA_AT(004b70f9) = {0};
static uint32_t break_jumps CCM1Q_DATA_AT(004b7130) = 0;
static int32_t break_block CCM1Q_DATA_AT(004b7134) = 0;
static uint16_t break_scope_depth CCM1Q_DATA_AT(004b7138) = 0;
static uint8_t alignment_004b713a[6] CCM1Q_DATA_AT(004b713a) = {0};
static uint8_t switch_case_type[8] CCM1Q_DATA_AT(004b7140) = {0};
static uint8_t switch_case_unsigned CCM1Q_DATA_AT(004b7148) = 0;
static uint8_t alignment_004b7149[3] CCM1Q_DATA_AT(004b7149) = {0};
static int32_t switch_block CCM1Q_DATA_AT(004b714c) = 0;
static uint32_t switch_table CCM1Q_DATA_AT(004b7150) = 0;
static uint32_t switch_value CCM1Q_DATA_AT(004b7154) = 0;
static uint32_t continue_jumps CCM1Q_DATA_AT(004b7158) = 0;
static int32_t continue_block CCM1Q_DATA_AT(004b715c) = 0;
static uint16_t continue_scope_depth CCM1Q_DATA_AT(004b7160) = 0;
static uint8_t alignment_004b7162[2] CCM1Q_DATA_AT(004b7162) = {0};
static uint32_t switch_default_seen CCM1Q_DATA_AT(004b7164) = 0;
static uint32_t conversion_class_test CCM1Q_DATA_AT(004b7168) = 0;
static uint8_t alignment_004b716c[4] CCM1Q_DATA_AT(004b716c) = {0};
static uint8_t conversion_best_result_type[8] CCM1Q_DATA_AT(004b7170) = {0};
static uint32_t state_004b7178 CCM1Q_DATA_AT(004b7178) = 0;
static uint32_t conversion_kind CCM1Q_DATA_AT(004b717c) = 0;
static uint8_t conversion_target_type[8] CCM1Q_DATA_AT(004b7180) = {0};
static uint32_t derivation_table_out CCM1Q_DATA_AT(004b7188) = 0;
static uint8_t alignment_004b718c[4] CCM1Q_DATA_AT(004b718c) = {0};
static uint32_t header_lines CCM1Q_DATA_AT(004b7190) = 0;
static uint8_t storage_004b7194[36] CCM1Q_DATA_AT(004b7194) = {0};
static int32_t state_004b71b8 CCM1Q_DATA_AT(004b71b8) = 0;
static uint8_t alignment_004b71bc[4] CCM1Q_DATA_AT(004b71bc) = {0};
static uint32_t state_004b71c0 CCM1Q_DATA_AT(004b71c0) = 0;
static uint8_t alignment_004b71c4[4] CCM1Q_DATA_AT(004b71c4) = {0};
static int32_t state_004b71c8 CCM1Q_DATA_AT(004b71c8) = 0;
static uint8_t alignment_004b71cc[4] CCM1Q_DATA_AT(004b71cc) = {0};
static uint8_t listing_line_cache[508] CCM1Q_DATA_AT(004b71d0) = {0};
static uint32_t char_constant_cursor CCM1Q_DATA_AT(004b73cc) = 0;
static uint32_t state_004b73d0 CCM1Q_DATA_AT(004b73d0) = 0;
static uint32_t char_constant_next_cell CCM1Q_DATA_AT(004b73d4) = 0;
static uint32_t state_004b73d8 CCM1Q_DATA_AT(004b73d8) = 0;
static uint32_t replayed_token_list CCM1Q_DATA_AT(004b73dc) = 0;
static uint32_t saved_diagnostic_position CCM1Q_DATA_AT(004b73e0) = 0;
static uint8_t alignment_004b73e4[4] CCM1Q_DATA_AT(004b73e4) = {0};
static int32_t keyword_buckets CCM1Q_DATA_AT(004b73e8) = 0;
static uint8_t storage_004b73ec[60] CCM1Q_DATA_AT(004b73ec) = {0};
static uint32_t spare_token CCM1Q_DATA_AT(004b7428) = 0;
static uint8_t alignment_004b742c[4] CCM1Q_DATA_AT(004b742c) = {0};
static uint8_t first_token_buffer[112] CCM1Q_DATA_AT(004b7430) = {0};
static int32_t phase_start_time CCM1Q_DATA_AT(004b74a0) = 0;
static uint8_t alignment_004b74a4[4] CCM1Q_DATA_AT(004b74a4) = {0};
static uint8_t cxx_inline_recording_stream[20] CCM1Q_DATA_AT(004b74a8) = {0};
static uint32_t opcode_present CCM1Q_DATA_AT(004b74bc) = 0;
static uint8_t wanted_opcode CCM1Q_DATA_AT(004b74c0) = 0;
static uint8_t alignment_004b74c1[3] CCM1Q_DATA_AT(004b74c1) = {0};
static uint32_t register_mask_used CCM1Q_DATA_AT(004b74c4) = 0;
static uint32_t wanted_register_mask CCM1Q_DATA_AT(004b74c8) = 0;
static uint16_t wanted_node_flags CCM1Q_DATA_AT(004b74cc) = 0;
static uint8_t alignment_004b74ce[2] CCM1Q_DATA_AT(004b74ce) = {0};
static uint32_t first_flagged_node CCM1Q_DATA_AT(004b74d0) = 0;
static uint32_t found_register_node CCM1Q_DATA_AT(004b74d4) = 0;
static uint32_t flagged_node_count CCM1Q_DATA_AT(004b74d8) = 0;
static uint32_t wanted_register_node_value CCM1Q_DATA_AT(004b74dc) = 0;
static uint32_t tree_node_count CCM1Q_DATA_AT(004b74e0) = 0;
static uint32_t first_same_expression CCM1Q_DATA_AT(004b74e4) = 0;
static uint32_t same_expression_target CCM1Q_DATA_AT(004b74e8) = 0;
static uint32_t same_expression_count CCM1Q_DATA_AT(004b74ec) = 0;
static int32_t cxx_constructor_initializer_count CCM1Q_DATA_AT(004b74f0) = 0;
static uint32_t cxx_constructor_initializer_list CCM1Q_DATA_AT(004b74f4) = 0;
static uint8_t cxx_deferred_argument_stream[20] CCM1Q_DATA_AT(004b74f8) = {0};
static uint8_t storage_004b750c[516] CCM1Q_DATA_AT(004b750c) = {0};
static uint32_t cxx_active_class_name_buffer CCM1Q_DATA_AT(004b7710) = 0;
static uint8_t alignment_004b7714[4] CCM1Q_DATA_AT(004b7714) = {0};
static int32_t cxx_lookahead_token_stream[6] CCM1Q_DATA_AT(004b7718) = {0};
static char replay_saved_source_file[1028] CCM1Q_DATA_AT(004b7730) = {0};
static uint32_t cxx_lookahead_name_copied CCM1Q_DATA_AT(004b7b34) = 0;
static char replay_saved_presumed_file[1032] CCM1Q_DATA_AT(004b7b38) = {0};
static int32_t state_004b7f40 CCM1Q_DATA_AT(004b7f40) = 0;
static uint8_t storage_004b7f44[124] CCM1Q_DATA_AT(004b7f44) = {0};
static uint32_t derivation_cache CCM1Q_DATA_AT(004b7fc0) = 0;
static uint8_t alignment_004b7fc4[4] CCM1Q_DATA_AT(004b7fc4) = {0};
static uint32_t implicit_derivations_cache CCM1Q_DATA_AT(004b7fc8) = 0;
static uint8_t storage_004b7fcc[500] CCM1Q_DATA_AT(004b7fcc) = {0};
static uint32_t ccm1q_flow_ordinal CCM1Q_DATA_AT(004b81c0) = 0;
static uint32_t rule_mode CCM1Q_DATA_AT(004b81c4) = 0;
static uint32_t dominator_root_tail CCM1Q_DATA_AT(004b81c8) = 0;
static int32_t cxx_parameter_destructor_count CCM1Q_DATA_AT(004b81cc) = 0;
static int32_t state_004b81d0 CCM1Q_DATA_AT(004b81d0) = 0;
static uint8_t storage_004b81d4[1020] CCM1Q_DATA_AT(004b81d4) = {0};
static uint32_t float_constants_4 CCM1Q_DATA_AT(004b85d0) = 0;
static uint32_t float_constants_8 CCM1Q_DATA_AT(004b85d4) = 0;
static uint32_t unreachable_first_line CCM1Q_DATA_AT(004b85d8) = 0;
static int32_t unreachable_last_line CCM1Q_DATA_AT(004b85dc) = 0;
static uint8_t genblk_cleared_flag CCM1Q_DATA_AT(004b85e0) = 0;
static uint8_t alignment_004b85e1[7] CCM1Q_DATA_AT(004b85e1) = {0};
static uint32_t state_004b85e8 CCM1Q_DATA_AT(004b85e8) = 0;
static uint8_t storage_004b85ec[4] CCM1Q_DATA_AT(004b85ec) = {0};
static uint32_t block_handle_chunks[2] CCM1Q_DATA_AT(004b85f0) = {0};
static uint32_t lifetime_handle_chunks[2] CCM1Q_DATA_AT(004b85f8) = {0};
static uint32_t state_004b8600 CCM1Q_DATA_AT(004b8600) = 0;
static uint8_t alignment_004b8604[4] CCM1Q_DATA_AT(004b8604) = {0};
static uint32_t words CCM1Q_DATA_AT(004b8608) = 0;
static uint8_t storage_004b860c[4] CCM1Q_DATA_AT(004b860c) = {0};
static uint32_t variable_handle_chunks[2] CCM1Q_DATA_AT(004b8610) = {0};
static uint32_t object_handle_chunks[2] CCM1Q_DATA_AT(004b8618) = {0};
static int32_t cxx_saved_member_positions CCM1Q_DATA_AT(004b8620) = 0;
static uint8_t storage_004b8624[60] CCM1Q_DATA_AT(004b8624) = {0};
static uint32_t cxx_saved_member_replay[5] CCM1Q_DATA_AT(004b8660) = {0};
static uint32_t cxx_inline_method_static_record CCM1Q_DATA_AT(004b8674) = 0;
static uint32_t state_004b8678 CCM1Q_DATA_AT(004b8678) = 0;
static uint32_t state_004b867c CCM1Q_DATA_AT(004b867c) = 0;
static uint8_t storage_004b8680[4] CCM1Q_DATA_AT(004b8680) = {0};
static uint32_t mode_stack_top CCM1Q_DATA_AT(004b8684) = 0;
static uint32_t name_list_head CCM1Q_DATA_AT(004b8688) = 0;
static uint8_t state_004b868c CCM1Q_DATA_AT(004b868c) = 0;
static uint8_t alignment_004b868d[3] CCM1Q_DATA_AT(004b868d) = {0};
static uint32_t state_004b8690 CCM1Q_DATA_AT(004b8690) = 0;
static uint8_t alignment_004b8694[4] CCM1Q_DATA_AT(004b8694) = {0};
static uint8_t storage_004b8698[8] CCM1Q_DATA_AT(004b8698) = {0};
static uint8_t storage_004b86a0[8] CCM1Q_DATA_AT(004b86a0) = {0};
static uint32_t membership CCM1Q_DATA_AT(004b86a8) = 0;
static uint8_t alignment_004b86ac[4] CCM1Q_DATA_AT(004b86ac) = {0};
static uint8_t storage_004b86b0[8] CCM1Q_DATA_AT(004b86b0) = {0};
static uint8_t list[8] CCM1Q_DATA_AT(004b86b8) = {0};
static uint32_t state_004b86c0 CCM1Q_DATA_AT(004b86c0) = 0;
static uint8_t alignment_004b86c4[4] CCM1Q_DATA_AT(004b86c4) = {0};
static uint32_t state_004b86c8 CCM1Q_DATA_AT(004b86c8) = 0;
static uint8_t storage_004b86cc[124] CCM1Q_DATA_AT(004b86cc) = {0};
static uint32_t state_004b8748 CCM1Q_DATA_AT(004b8748) = 0;
static uint32_t state_004b874c CCM1Q_DATA_AT(004b874c) = 0;
static uint8_t storage_004b8750[8] CCM1Q_DATA_AT(004b8750) = {0};
static int32_t cxx_operator_new_access CCM1Q_DATA_AT(004b8758) = 0;
static uint32_t cxx_operator_new_candidate CCM1Q_DATA_AT(004b875c) = 0;
static uint32_t cxx_operator_new_base_path CCM1Q_DATA_AT(004b8760) = 0;
static uint32_t cxx_operator_new_lookup_result CCM1Q_DATA_AT(004b8764) = 0;
static uint8_t storage_004b8768[8] CCM1Q_DATA_AT(004b8768) = {0};
static uint8_t requested_type[8] CCM1Q_DATA_AT(004b8770) = {0};
static uint8_t storage_004b8778[8] CCM1Q_DATA_AT(004b8778) = {0};
static uint8_t cxx_operator_new_type[8] CCM1Q_DATA_AT(004b8780) = {0};
static uint8_t storage_004b8788[8] CCM1Q_DATA_AT(004b8788) = {0};
static uint32_t current_use_context CCM1Q_DATA_AT(004b8790) = 0;
static uint32_t state_004b8794 CCM1Q_DATA_AT(004b8794) = 0;
static uint32_t cxx_operator_conversion_mask CCM1Q_DATA_AT(004b8798) = 0;
static uint8_t cxx_selected_operator_left_rank CCM1Q_DATA_AT(004b879c) = 0;
static uint8_t cxx_selected_operator_right_rank CCM1Q_DATA_AT(004b879d) = 0;
static uint8_t alignment_004b879e[2] CCM1Q_DATA_AT(004b879e) = {0};
static uint32_t cxx_conversion_spelling_diagnosed CCM1Q_DATA_AT(004b87a0) = 0;
static uint8_t alignment_004b87a4[4] CCM1Q_DATA_AT(004b87a4) = {0};
static char state_004b87a8[256] CCM1Q_DATA_AT(004b87a8) = {0};
static uint8_t peep_pending_text CCM1Q_DATA_AT(004b88a8) = 0;
static uint8_t storage_004b88a9[255] CCM1Q_DATA_AT(004b88a9) = {0};
static uint8_t peep_pending_label CCM1Q_DATA_AT(004b89a8) = 0;
static uint8_t storage_004b89a9[255] CCM1Q_DATA_AT(004b89a9) = {0};
static char peep_input_line[256] CCM1Q_DATA_AT(004b8aa8) = {0};
static char assembler_options_buffer[52] CCM1Q_DATA_AT(004b8ba8) = {0};
static uint8_t pending_increments_initialized CCM1Q_DATA_AT(004b8bdc) = 0;
static uint8_t alignment_004b8bdd[3] CCM1Q_DATA_AT(004b8bdd) = {0};
static uint32_t pending_address_increments CCM1Q_DATA_AT(004b8be0) = 0;
static uint32_t pred_chunk_free_list CCM1Q_DATA_AT(004b8be4) = 0;
static uint8_t pushed_back_token[56] CCM1Q_DATA_AT(004b8be8) = {0};
static uint32_t state_004b8c20 CCM1Q_DATA_AT(004b8c20) = 0;
static uint32_t state_004b8c24 CCM1Q_DATA_AT(004b8c24) = 0;
static uint32_t state_004b8c28 CCM1Q_DATA_AT(004b8c28) = 0;
static uint8_t alignment_004b8c2c[4] CCM1Q_DATA_AT(004b8c2c) = {0};
static uint32_t ccm_current_node CCM1Q_DATA_AT(004b8c30) = 0;
static int32_t ccm_current_rule CCM1Q_DATA_AT(004b8c34) = 0;
static int32_t ccm_internal_name_ids CCM1Q_DATA_AT(004b8c38) = 0;
static uint32_t ccm_output_state_3c CCM1Q_DATA_AT(004b8c3c) = 0;
static uint32_t ccm_output_state_40 CCM1Q_DATA_AT(004b8c40) = 0;
static uint32_t ccm_output_state_44 CCM1Q_DATA_AT(004b8c44) = 0;
static uint8_t ccm_special_temporary_selected CCM1Q_DATA_AT(004b8c48) = 0;
static uint8_t alignment_004b8c49[7] CCM1Q_DATA_AT(004b8c49) = {0};
static uint8_t rputs_forward_text[2048] CCM1Q_DATA_AT(004b8c50) = {0};
static uint32_t ccm_left_operand CCM1Q_DATA_AT(004b9450) = 0;
static uint8_t alignment_004b9454[4] CCM1Q_DATA_AT(004b9454) = {0};
static uint8_t rputs_pending CCM1Q_DATA_AT(004b9458) = 0;
static uint8_t storage_004b9459[1022] CCM1Q_DATA_AT(004b9459) = {0};
static uint8_t rputs_backward_pending CCM1Q_DATA_AT(004b9857) = 0;
static uint32_t ccm_output_cursor CCM1Q_DATA_AT(004b9858) = 0;
static uint32_t ccm_temporary_count CCM1Q_DATA_AT(004b985c) = 0;
static uint32_t ccm_selected_temporaries CCM1Q_DATA_AT(004b9860) = 0;
static uint32_t ccm_right_operand CCM1Q_DATA_AT(004b9864) = 0;
static uint8_t alignment_004b9868[8] CCM1Q_DATA_AT(004b9868) = {0};
static uint8_t float_operand_text CCM1Q_DATA_AT(004b9870) = 0;
static char float_operand_digits[23] CCM1Q_DATA_AT(004b9871) = {0};
static char state_004b9888[24] CCM1Q_DATA_AT(004b9888) = {0};
static char state_004b98a0[24] CCM1Q_DATA_AT(004b98a0) = {0};
static char state_004b98b8[24] CCM1Q_DATA_AT(004b98b8) = {0};
static char state_004b98d0[24] CCM1Q_DATA_AT(004b98d0) = {0};
static char state_004b98e8[24] CCM1Q_DATA_AT(004b98e8) = {0};
static uint32_t subexpression_item CCM1Q_DATA_AT(004b9900) = 0;
static uint8_t alignment_004b9904[4] CCM1Q_DATA_AT(004b9904) = {0};
static uint32_t subexpression_head CCM1Q_DATA_AT(004b9908) = 0;
static uint32_t subexpression_candidates CCM1Q_DATA_AT(004b990c) = 0;
static uint8_t unit_mode CCM1Q_DATA_AT(004b9910) = 0;
static uint8_t current_mode CCM1Q_DATA_AT(004b9911) = 0;
static uint8_t pending_mode_flag CCM1Q_DATA_AT(004b9912) = 0;
static uint8_t alignment_004b9913[5] CCM1Q_DATA_AT(004b9913) = {0};
static uint32_t saved_register_bytes CCM1Q_DATA_AT(004b9918) = 0;
static int16_t scope_number CCM1Q_DATA_AT(004b991c) = 0;
static uint8_t alignment_004b991e[2] CCM1Q_DATA_AT(004b991e) = {0};
static char object_mode_stack CCM1Q_DATA_AT(004b9920) = 0;
static uint8_t storage_004b9921[63] CCM1Q_DATA_AT(004b9921) = {0};
static uint32_t object_mode_depth CCM1Q_DATA_AT(004b9960) = 0;
static uint8_t alignment_004b9964[4] CCM1Q_DATA_AT(004b9964) = {0};
static uint8_t encoded_name_buffer CCM1Q_DATA_AT(004b9968) = 0;
static uint8_t storage_004b9969[855] CCM1Q_DATA_AT(004b9969) = {0};
static uint32_t scope_stack_base CCM1Q_DATA_AT(004b9cc0) = 0;
static uint8_t object_mode CCM1Q_DATA_AT(004b9cc4) = 0;
static uint8_t alignment_004b9cc5[3] CCM1Q_DATA_AT(004b9cc5) = {0};
static int32_t encoded_name_length CCM1Q_DATA_AT(004b9cc8) = 0;
static uint32_t tail_match_groups CCM1Q_DATA_AT(004b9ccc) = 0;
static uint32_t tail_match_svstk CCM1Q_DATA_AT(004b9cd0) = 0;
static uint8_t alignment_004b9cd4[4] CCM1Q_DATA_AT(004b9cd4) = {0};
static uint8_t cxx_finalizer_saved_flag_58b4 CCM1Q_DATA_AT(004b9cd8) = 0;
static uint8_t alignment_004b9cd9[3] CCM1Q_DATA_AT(004b9cd9) = {0};
static uint32_t cxx_virtual_call_thunk_class CCM1Q_DATA_AT(004b9cdc) = 0;
static uint32_t cxx_saved_adjustment_expression CCM1Q_DATA_AT(004b9ce0) = 0;
static uint32_t cxx_virtual_call_thunk_member CCM1Q_DATA_AT(004b9ce4) = 0;
static uint8_t cxx_finalizer_saved_flag_58b8 CCM1Q_DATA_AT(004b9ce8) = 0;
static uint8_t alignment_004b9ce9[3] CCM1Q_DATA_AT(004b9ce9) = {0};
static int32_t cxx_virtual_cast_group_count CCM1Q_DATA_AT(004b9cec) = 0;
static uint32_t cxx_deferred_token_replay CCM1Q_DATA_AT(004b9cf0) = 0;
static uint32_t state_004b9cf4 CCM1Q_DATA_AT(004b9cf4) = 0;
static uint32_t state_004b9cf8 CCM1Q_DATA_AT(004b9cf8) = 0;
static uint32_t state_004b9cfc CCM1Q_DATA_AT(004b9cfc) = 0;
static uint32_t state_004b9d00 CCM1Q_DATA_AT(004b9d00) = 0;
static uint32_t cxx_virtual_call_classes CCM1Q_DATA_AT(004b9d04) = 0;
static int32_t cxx_virtual_call_thunk_count CCM1Q_DATA_AT(004b9d08) = 0;
static uint32_t cxx_default_function_derivations CCM1Q_DATA_AT(004b9d0c) = 0;
static uint32_t cxx_virtual_cast_thunk_groups CCM1Q_DATA_AT(004b9d10) = 0;
static int32_t cxx_active_thunk_original_method CCM1Q_DATA_AT(004b9d14) = 0;
static uint32_t cxx_virtual_call_symbols CCM1Q_DATA_AT(004b9d18) = 0;
static int32_t cxx_active_thunk_kind CCM1Q_DATA_AT(004b9d1c) = 0;
static uint32_t spill_closed_records CCM1Q_DATA_AT(004b9d20) = 0;
static uint32_t state_004b9d24 CCM1Q_DATA_AT(004b9d24) = 0;
static uint8_t storage_004b9d28[16] CCM1Q_DATA_AT(004b9d28) = {0};
static uint32_t spill_open_records CCM1Q_DATA_AT(004b9d38) = 0;
static uint32_t state_004b9d3c CCM1Q_DATA_AT(004b9d3c) = 0;
static uint8_t storage_004b9d40[16] CCM1Q_DATA_AT(004b9d40) = {0};
static uint32_t state_004b9d50 CCM1Q_DATA_AT(004b9d50) = 0;
static uint32_t state_004b9d54 CCM1Q_DATA_AT(004b9d54) = 0;
static uint8_t token_message_buffer[64] CCM1Q_DATA_AT(004b9d58) = {0};
static char peep_window_move_l_line[256] CCM1Q_DATA_AT(004b9d98) = {0};
static uint32_t peep_window_state CCM1Q_DATA_AT(004b9e98) = 0;
static uint8_t alignment_004b9e9c[4] CCM1Q_DATA_AT(004b9e9c) = {0};
static char peep_window_move_l_pair_line[256] CCM1Q_DATA_AT(004b9ea0) = {0};
static uint8_t peep_stage_1 CCM1Q_DATA_AT(004b9fa0) = 0;
static uint8_t storage_004b9fa1[511] CCM1Q_DATA_AT(004b9fa1) = {0};
static uint8_t peep_stage_1_label CCM1Q_DATA_AT(004ba1a0) = 0;
static uint8_t storage_004ba1a1[23] CCM1Q_DATA_AT(004ba1a1) = {0};
static uint8_t peep_stage_2 CCM1Q_DATA_AT(004ba1b8) = 0;
static uint8_t storage_004ba1b9[511] CCM1Q_DATA_AT(004ba1b9) = {0};
static uint8_t peep_stage_2_label CCM1Q_DATA_AT(004ba3b8) = 0;
static uint8_t storage_004ba3b9[23] CCM1Q_DATA_AT(004ba3b9) = {0};
static uint8_t peep_stage_3 CCM1Q_DATA_AT(004ba3d0) = 0;
static uint8_t storage_004ba3d1[511] CCM1Q_DATA_AT(004ba3d1) = {0};
static uint8_t peep_stage_3_label CCM1Q_DATA_AT(004ba5d0) = 0;
static uint8_t storage_004ba5d1[23] CCM1Q_DATA_AT(004ba5d1) = {0};
static uint8_t peep_stage_4 CCM1Q_DATA_AT(004ba5e8) = 0;
static uint8_t storage_004ba5e9[511] CCM1Q_DATA_AT(004ba5e9) = {0};
static uint8_t peep_stage_4_label CCM1Q_DATA_AT(004ba7e8) = 0;
static uint8_t alignment_004ba7e9[23] CCM1Q_DATA_AT(004ba7e9) = {0};
static uint8_t peep_stage_5 CCM1Q_DATA_AT(004ba800) = 0;
static uint8_t alignment_004ba801[511] CCM1Q_DATA_AT(004ba801) = {0};
static uint8_t peep_stage_5_label CCM1Q_DATA_AT(004baa00) = 0;
static uint8_t storage_004baa01[23] CCM1Q_DATA_AT(004baa01) = {0};
static uint8_t peep_stage_6 CCM1Q_DATA_AT(004baa18) = 0;
static uint8_t storage_004baa19[511] CCM1Q_DATA_AT(004baa19) = {0};
static uint8_t peep_stage_6_label CCM1Q_DATA_AT(004bac18) = 0;
static uint8_t storage_004bac19[23] CCM1Q_DATA_AT(004bac19) = {0};
static uint8_t peep_stage_7 CCM1Q_DATA_AT(004bac30) = 0;
static uint8_t storage_004bac31[511] CCM1Q_DATA_AT(004bac31) = {0};
static uint8_t peep_stage_7_label CCM1Q_DATA_AT(004bae30) = 0;
static uint8_t storage_004bae31[23] CCM1Q_DATA_AT(004bae31) = {0};
static uint8_t peep_stage_8 CCM1Q_DATA_AT(004bae48) = 0;
static uint8_t storage_004bae49[511] CCM1Q_DATA_AT(004bae49) = {0};
static uint8_t peep_stage_8_label CCM1Q_DATA_AT(004bb048) = 0;
static uint8_t alignment_004bb049[23] CCM1Q_DATA_AT(004bb049) = {0};
static char peep_window_move_w_line[256] CCM1Q_DATA_AT(004bb060) = {0};
static char peep_window_subq_line[256] CCM1Q_DATA_AT(004bb160) = {0};
static uint8_t peep_stage_10 CCM1Q_DATA_AT(004bb260) = 0;
static uint8_t storage_004bb261[511] CCM1Q_DATA_AT(004bb261) = {0};
static uint8_t peep_stage_10_label CCM1Q_DATA_AT(004bb460) = 0;
static uint8_t storage_004bb461[23] CCM1Q_DATA_AT(004bb461) = {0};
static uint8_t peep_stage_11 CCM1Q_DATA_AT(004bb478) = 0;
static uint8_t storage_004bb479[511] CCM1Q_DATA_AT(004bb479) = {0};
static uint8_t peep_stage_11_label CCM1Q_DATA_AT(004bb678) = 0;
static uint8_t storage_004bb679[23] CCM1Q_DATA_AT(004bb679) = {0};
static uint8_t peep_stage_20 CCM1Q_DATA_AT(004bb690) = 0;
static uint8_t storage_004bb691[511] CCM1Q_DATA_AT(004bb691) = {0};
static uint8_t peep_stage_20_label CCM1Q_DATA_AT(004bb890) = 0;
static uint8_t storage_004bb891[19] CCM1Q_DATA_AT(004bb891) = {0};
static uint32_t reuse_free_entries CCM1Q_DATA_AT(004bb8a4) = 0;
static uint32_t reuse_entries CCM1Q_DATA_AT(004bb8a8) = 0;
static uint32_t compare_saw_volatile CCM1Q_DATA_AT(004bb8ac) = 0;
static char integer_kinds CCM1Q_DATA_AT(004bb8b0) = 0;
static uint8_t alignment_004bb8b1[1] CCM1Q_DATA_AT(004bb8b1) = {0};
static uint8_t state_004bb8b2 CCM1Q_DATA_AT(004bb8b2) = 0;
static uint8_t state_004bb8b3 CCM1Q_DATA_AT(004bb8b3) = 0;
static uint8_t state_004bb8b4 CCM1Q_DATA_AT(004bb8b4) = 0;
static uint8_t state_004bb8b5 CCM1Q_DATA_AT(004bb8b5) = 0;
static uint8_t storage_004bb8b6[3] CCM1Q_DATA_AT(004bb8b6) = {0};
static uint8_t state_004bb8b9 CCM1Q_DATA_AT(004bb8b9) = 0;
static uint8_t storage_004bb8ba[1] CCM1Q_DATA_AT(004bb8ba) = {0};
static uint8_t state_004bb8bb CCM1Q_DATA_AT(004bb8bb) = 0;
static uint8_t storage_004bb8bc[3] CCM1Q_DATA_AT(004bb8bc) = {0};
static char cxx_base_override_marks CCM1Q_DATA_AT(004bb8bf) = 0;
static uint8_t alignment_004bb8c0[64] CCM1Q_DATA_AT(004bb8c0) = {0};
static int32_t poll_hook_argument CCM1Q_DATA_AT(004bb900) = 0;
static uint32_t poll_hook_pending CCM1Q_DATA_AT(004bb904) = 0;
static uint8_t poll_hook_immediate CCM1Q_DATA_AT(004bb908) = 0;
static uint8_t alignment_004bb909[3] CCM1Q_DATA_AT(004bb909) = {0};
static uint32_t poll_hook CCM1Q_DATA_AT(004bb90c) = 0;
static uint32_t allocated_bytes CCM1Q_DATA_AT(004bb910) = 0;
static uint8_t alignment_004bb914[4] CCM1Q_DATA_AT(004bb914) = {0};
static uint32_t power_out_of_range CCM1Q_DATA_AT(004bb918) = 0;
static uint32_t power_inexact CCM1Q_DATA_AT(004bb91c) = 0;
static uint32_t power_value CCM1Q_DATA_AT(004bb920) = 0;
static uint32_t power_exponent CCM1Q_DATA_AT(004bb924) = 0;
static uint32_t page_length CCM1Q_DATA_AT(004bb928) = 0;
static uint32_t page_lines_remaining CCM1Q_DATA_AT(004bb92c) = 0;
static uint32_t program_base_offset CCM1Q_DATA_AT(004bb930) = 0;
static uint8_t alignment_004bb934[4] CCM1Q_DATA_AT(004bb934) = {0};
static uint8_t found_program_path CCM1Q_DATA_AT(004bb938) = 0;
static uint8_t storage_004bb939[1031] CCM1Q_DATA_AT(004bb939) = {0};
static char state_004bbd40[1032] CCM1Q_DATA_AT(004bbd40) = {0};
static char state_004bc148[16] CCM1Q_DATA_AT(004bc148) = {0};
static char state_004bc158[8] CCM1Q_DATA_AT(004bc158) = {0};
static uint32_t destination_004bc160 CCM1Q_DATA_AT(004bc160) = 0;
static uint8_t alignment_004bc164[4] CCM1Q_DATA_AT(004bc164) = {0};
static uint32_t target_parts CCM1Q_DATA_AT(004bc168) = 0;
static uint8_t storage_004bc16c[28] CCM1Q_DATA_AT(004bc16c) = {0};
static uint8_t target_name_buffer CCM1Q_DATA_AT(004bc188) = 0;
static uint8_t storage_004bc189[79] CCM1Q_DATA_AT(004bc189) = {0};
static uint32_t state_004bc1d8 CCM1Q_DATA_AT(004bc1d8) = 0;
static uint8_t string_char_state CCM1Q_DATA_AT(004bc1dc) = 0;
static uint8_t alignment_004bc1dd[3] CCM1Q_DATA_AT(004bc1dd) = {0};
static uint8_t console_interrupted CCM1Q_DATA_AT(004bc1e0) = 0;
static uint8_t alignment_004bc1e1[3] CCM1Q_DATA_AT(004bc1e1) = {0};
static uint8_t console_read_can_fail CCM1Q_DATA_AT(004bc1e4) = 0;
static uint8_t alignment_004bc1e5[3] CCM1Q_DATA_AT(004bc1e5) = {0};
static int32_t state_004bc1e8 CCM1Q_DATA_AT(004bc1e8) = 0;
static char state_004bc1ec CCM1Q_DATA_AT(004bc1ec) = 0;
static uint8_t alignment_004bc1ed[19] CCM1Q_DATA_AT(004bc1ed) = {0};
static uint32_t previous_console_hook CCM1Q_DATA_AT(004bc200) = 0;
static uint8_t alignment_004bc204[4] CCM1Q_DATA_AT(004bc204) = {0};
static uint8_t console_time_sample[12] CCM1Q_DATA_AT(004bc208) = {0};
static uint8_t storage_004bc214[4] CCM1Q_DATA_AT(004bc214) = {0};
static uint8_t command[260] CCM1Q_DATA_AT(004bc218) = {0};
static uint32_t block CCM1Q_DATA_AT(004bc31c) = 0;
static uint32_t lp_find_file_data CCM1Q_DATA_AT(004bc320) = 0;
static uint32_t h_find_file CCM1Q_DATA_AT(004bc324) = 0;
static uint32_t state_004bc328 CCM1Q_DATA_AT(004bc328) = 0;
static uint32_t crt_new_handler CCM1Q_DATA_AT(004bc32c) = 0;
static uint32_t state_004bc330 CCM1Q_DATA_AT(004bc330) = 0;
static uint8_t alignment_004bc334[4] CCM1Q_DATA_AT(004bc334) = {0};
static uint8_t time_zone_information[172] CCM1Q_DATA_AT(004bc338) = {0};
static int32_t cxx_anonymous_member_path_count CCM1Q_DATA_AT(004bc3e4) = 0;
static uint32_t cxx_anonymous_member_paths CCM1Q_DATA_AT(004bc3e8) = 0;
static uint32_t last_declared_tag CCM1Q_DATA_AT(004bc3ec) = 0;
static uint32_t identifier_pending CCM1Q_DATA_AT(004bc3f0) = 0;
static uint32_t cxx_declaration_seen CCM1Q_DATA_AT(004bc3f4) = 0;
static uint32_t cxx_class_flags CCM1Q_DATA_AT(004bc3f8) = 0;
static uint8_t alignment_004bc3fc[4] CCM1Q_DATA_AT(004bc3fc) = {0};
static uint8_t cxx_access_scope_names[68] CCM1Q_DATA_AT(004bc400) = {0};
static uint32_t specifiers_declared_tag CCM1Q_DATA_AT(004bc444) = 0;
static int32_t cxx_access_scope_kind CCM1Q_DATA_AT(004bc448) = 0;
static uint32_t cxx_access_symbol CCM1Q_DATA_AT(004bc44c) = 0;
static uint32_t cxx_access_scope_found CCM1Q_DATA_AT(004bc450) = 0;
static uint32_t char_type_class CCM1Q_DATA_AT(004bc454) = 0;
static uint32_t shift_count_type_class CCM1Q_DATA_AT(004bc458) = 0;
static uint32_t clone_dependency_mask CCM1Q_DATA_AT(004bc45c) = 0;
static uint8_t crunching_stack_pop CCM1Q_DATA_AT(004bc460) = 0;
static uint8_t clone_memory_class CCM1Q_DATA_AT(004bc461) = 0;
static uint8_t peep_label_dangling CCM1Q_DATA_AT(004bc462) = 0;
static uint8_t alignment_004bc463[1] CCM1Q_DATA_AT(004bc463) = {0};
static uint32_t cxx_static_destructor_list CCM1Q_DATA_AT(004bc464) = 0;
static uint32_t cxx_static_constructor_list CCM1Q_DATA_AT(004bc468) = 0;
static uint32_t cxx_deferred_definitions CCM1Q_DATA_AT(004bc46c) = 0;
static uint32_t cxx_referenced_static_functions CCM1Q_DATA_AT(004bc470) = 0;
static uint32_t cxx_static_initializers CCM1Q_DATA_AT(004bc474) = 0;
static uint32_t cxx_deferred_virtual_thunks CCM1Q_DATA_AT(004bc478) = 0;
static uint32_t reserved_registers CCM1Q_DATA_AT(004bc47c) = 0;
static uint32_t frame_link_bytes CCM1Q_DATA_AT(004bc480) = 0;
static uint8_t alignment_004bc484[12] CCM1Q_DATA_AT(004bc484) = {0};
static uint32_t register_masks CCM1Q_DATA_AT(004bc490) = 0;
static uint32_t state_004bc494 CCM1Q_DATA_AT(004bc494) = 0;
static uint32_t state_004bc498 CCM1Q_DATA_AT(004bc498) = 0;
static uint32_t state_004bc49c CCM1Q_DATA_AT(004bc49c) = 0;
static uint32_t state_004bc4a0 CCM1Q_DATA_AT(004bc4a0) = 0;
static uint32_t state_004bc4a4 CCM1Q_DATA_AT(004bc4a4) = 0;
static uint32_t state_004bc4a8 CCM1Q_DATA_AT(004bc4a8) = 0;
static uint32_t state_004bc4ac CCM1Q_DATA_AT(004bc4ac) = 0;
static uint32_t state_004bc4b0 CCM1Q_DATA_AT(004bc4b0) = 0;
static uint32_t state_004bc4b4 CCM1Q_DATA_AT(004bc4b4) = 0;
static uint32_t state_004bc4b8 CCM1Q_DATA_AT(004bc4b8) = 0;
static uint32_t state_004bc4bc CCM1Q_DATA_AT(004bc4bc) = 0;
static uint32_t state_004bc4c0 CCM1Q_DATA_AT(004bc4c0) = 0;
static uint32_t state_004bc4c4 CCM1Q_DATA_AT(004bc4c4) = 0;
static uint32_t state_004bc4c8 CCM1Q_DATA_AT(004bc4c8) = 0;
static uint32_t state_004bc4cc CCM1Q_DATA_AT(004bc4cc) = 0;
static uint32_t state_004bc4d0 CCM1Q_DATA_AT(004bc4d0) = 0;
static uint32_t state_004bc4d4 CCM1Q_DATA_AT(004bc4d4) = 0;
static uint32_t state_004bc4d8 CCM1Q_DATA_AT(004bc4d8) = 0;
static uint32_t state_004bc4dc CCM1Q_DATA_AT(004bc4dc) = 0;
static uint32_t state_004bc4e0 CCM1Q_DATA_AT(004bc4e0) = 0;
static uint32_t state_004bc4e4 CCM1Q_DATA_AT(004bc4e4) = 0;
static uint32_t state_004bc4e8 CCM1Q_DATA_AT(004bc4e8) = 0;
static uint32_t state_004bc4ec CCM1Q_DATA_AT(004bc4ec) = 0;
static uint8_t storage_004bc4f0[160] CCM1Q_DATA_AT(004bc4f0) = {0};
static int16_t register_type_class_masks CCM1Q_DATA_AT(004bc590) = 0;
static uint16_t state_004bc592 CCM1Q_DATA_AT(004bc592) = 0;
static uint16_t state_004bc594 CCM1Q_DATA_AT(004bc594) = 0;
static uint16_t state_004bc596 CCM1Q_DATA_AT(004bc596) = 0;
static uint16_t state_004bc598 CCM1Q_DATA_AT(004bc598) = 0;
static uint16_t state_004bc59a CCM1Q_DATA_AT(004bc59a) = 0;
static uint16_t state_004bc59c CCM1Q_DATA_AT(004bc59c) = 0;
static uint16_t state_004bc59e CCM1Q_DATA_AT(004bc59e) = 0;
static uint16_t state_004bc5a0 CCM1Q_DATA_AT(004bc5a0) = 0;
static uint16_t state_004bc5a2 CCM1Q_DATA_AT(004bc5a2) = 0;
static uint16_t state_004bc5a4 CCM1Q_DATA_AT(004bc5a4) = 0;
static uint16_t state_004bc5a6 CCM1Q_DATA_AT(004bc5a6) = 0;
static uint16_t state_004bc5a8 CCM1Q_DATA_AT(004bc5a8) = 0;
static uint16_t state_004bc5aa CCM1Q_DATA_AT(004bc5aa) = 0;
static uint16_t state_004bc5ac CCM1Q_DATA_AT(004bc5ac) = 0;
static uint16_t state_004bc5ae CCM1Q_DATA_AT(004bc5ae) = 0;
static uint16_t state_004bc5b0 CCM1Q_DATA_AT(004bc5b0) = 0;
static uint16_t state_004bc5b2 CCM1Q_DATA_AT(004bc5b2) = 0;
static uint16_t state_004bc5b4 CCM1Q_DATA_AT(004bc5b4) = 0;
static uint16_t state_004bc5b6 CCM1Q_DATA_AT(004bc5b6) = 0;
static uint16_t state_004bc5b8 CCM1Q_DATA_AT(004bc5b8) = 0;
static uint16_t state_004bc5ba CCM1Q_DATA_AT(004bc5ba) = 0;
static uint16_t state_004bc5bc CCM1Q_DATA_AT(004bc5bc) = 0;
static uint16_t state_004bc5be CCM1Q_DATA_AT(004bc5be) = 0;
static uint8_t storage_004bc5c0[80] CCM1Q_DATA_AT(004bc5c0) = {0};
static int32_t register_rules CCM1Q_DATA_AT(004bc610) = 0;
static uint8_t register_rules_1[296] CCM1Q_DATA_AT(004bc614) = {0};
static uint32_t stack_pointer_register CCM1Q_DATA_AT(004bc73c) = 0;
static uint8_t storage_004bc740[44] CCM1Q_DATA_AT(004bc740) = {0};
static uint32_t third_frame_register CCM1Q_DATA_AT(004bc76c) = 0;
static uint8_t alignment_004bc770[16] CCM1Q_DATA_AT(004bc770) = {0};
static uint32_t scratch_registers CCM1Q_DATA_AT(004bc780) = 0;
static uint32_t formal_area_bias CCM1Q_DATA_AT(004bc784) = 0;
static uint32_t interrupt_saved_registers CCM1Q_DATA_AT(004bc788) = 0;
static uint32_t ccm_internal_stack_adjustment CCM1Q_DATA_AT(004bc78c) = 0;
static uint32_t condition_never_code CCM1Q_DATA_AT(004bc790) = 0;
static uint8_t alignment_004bc794[12] CCM1Q_DATA_AT(004bc794) = {0};
static uint8_t frame_pointer_node[28] CCM1Q_DATA_AT(004bc7a0) = {0};
static uint32_t frame_register CCM1Q_DATA_AT(004bc7bc) = 0;
static uint8_t storage_004bc7c0[16] CCM1Q_DATA_AT(004bc7c0) = {0};
static uint32_t function_alignment CCM1Q_DATA_AT(004bc7d0) = 0;
static uint8_t alignment_004bc7d4[12] CCM1Q_DATA_AT(004bc7d4) = {0};
static uint8_t second_frame_base_node[28] CCM1Q_DATA_AT(004bc7e0) = {0};
static uint32_t second_frame_register CCM1Q_DATA_AT(004bc7fc) = 0;
static uint8_t storage_004bc800[16] CCM1Q_DATA_AT(004bc800) = {0};
static int32_t stack_alignment CCM1Q_DATA_AT(004bc810) = 0;
static int32_t branch_always_code CCM1Q_DATA_AT(004bc814) = 0;
static uint32_t tail_merged_flag CCM1Q_DATA_AT(004bc818) = 0;
static uint32_t internal_symbol_tail CCM1Q_DATA_AT(004bc81c) = 0;
static int32_t identifier_buckets CCM1Q_DATA_AT(004bc820) = 0;
static uint8_t storage_004bc824[1020] CCM1Q_DATA_AT(004bc824) = {0};
static uint32_t register_mask_flagged CCM1Q_DATA_AT(004bcc20) = 0;
static uint32_t scope_stack_top CCM1Q_DATA_AT(004bcc24) = 0;
static uint32_t internal_symbol_head CCM1Q_DATA_AT(004bcc28) = 0;
static uint32_t cxx_class_pending_names CCM1Q_DATA_AT(004bcc2c) = 0;
static uint8_t cxx_class_depth[68] CCM1Q_DATA_AT(004bcc30) = {0};
static uint32_t cxx_current_class CCM1Q_DATA_AT(004bcc74) = 0;
static uint32_t cxx_base_classes CCM1Q_DATA_AT(004bcc78) = 0;
static uint32_t member_access_current CCM1Q_DATA_AT(004bcc7c) = 0;
static uint32_t cxx_base_flags CCM1Q_DATA_AT(004bcc80) = 0;
static uint32_t cxx_destructor_seen CCM1Q_DATA_AT(004bcc84) = 0;
static uint32_t cxx_pending_names CCM1Q_DATA_AT(004bcc88) = 0;
static uint32_t cxx_pending_names_count CCM1Q_DATA_AT(004bcc8c) = 0;
static uint32_t cxx_class_scopes CCM1Q_DATA_AT(004bcc90) = 0;
static uint8_t storage_004bcc94[60] CCM1Q_DATA_AT(004bcc94) = {0};
static uint8_t member_storage_class CCM1Q_DATA_AT(004bccd0) = 0;
static uint8_t alignment_004bccd1[3] CCM1Q_DATA_AT(004bccd1) = {0};
static uint32_t emitted_stack_pop_bytes CCM1Q_DATA_AT(004bccd4) = 0;
static uint8_t alignment_004bccd8[8] CCM1Q_DATA_AT(004bccd8) = {0};
static int32_t pending_stack_pop_bytes CCM1Q_DATA_AT(004bcce0) = 0;
static int32_t stack_pop_region_begin CCM1Q_DATA_AT(004bcce4) = 0;
static int32_t stack_pop_region_end CCM1Q_DATA_AT(004bcce8) = 0;
static uint32_t requested_stack_pop_bytes CCM1Q_DATA_AT(004bccec) = 0;
static uint32_t state_004bccf0 CCM1Q_DATA_AT(004bccf0) = 0;
static uint8_t alignment_004bccf4[4] CCM1Q_DATA_AT(004bccf4) = {0};
static uint8_t ccm_right_header[8] CCM1Q_DATA_AT(004bccf8) = {0};
static uint32_t ccm_fragment_x CCM1Q_DATA_AT(004bcd00) = 0;
static uint32_t ccm_fragment_y CCM1Q_DATA_AT(004bcd04) = 0;
static uint8_t ccm_left_header[8] CCM1Q_DATA_AT(004bcd08) = {0};
static uint8_t state_004bcd10 CCM1Q_DATA_AT(004bcd10) = 0;
static uint8_t alignment_004bcd11[15] CCM1Q_DATA_AT(004bcd11) = {0};
static uint8_t ccm_output_storage CCM1Q_DATA_AT(004bcd20) = 0;
static uint8_t storage_004bcd21[1023] CCM1Q_DATA_AT(004bcd21) = {0};
static uint32_t ccm_condition_text CCM1Q_DATA_AT(004bd120) = 0;
static uint8_t ccm_drop_left_fragment CCM1Q_DATA_AT(004bd124) = 0;
static uint8_t alignment_004bd125[3] CCM1Q_DATA_AT(004bd125) = {0};
static uint32_t ccm_fragment_z CCM1Q_DATA_AT(004bd128) = 0;
static uint32_t token_text_end CCM1Q_DATA_AT(004bd12c) = 0;
static int32_t token_text_room CCM1Q_DATA_AT(004bd130) = 0;
static uint32_t current_token CCM1Q_DATA_AT(004bd134) = 0;
static uint32_t last_token_text_cell CCM1Q_DATA_AT(004bd138) = 0;
static uint8_t alignment_004bd13c[4] CCM1Q_DATA_AT(004bd13c) = {0};
static uint8_t storage_004bd140[4] CCM1Q_DATA_AT(004bd140) = {0};
static char state_004bd144[252] CCM1Q_DATA_AT(004bd144) = {0};
static uint32_t state_004bd240 CCM1Q_DATA_AT(004bd240) = 0;
static uint32_t cxx_default_argument_scope_markers CCM1Q_DATA_AT(004bd244) = 0;
static int32_t default_argument_count CCM1Q_DATA_AT(004bd248) = 0;
static uint8_t in_parameter_list CCM1Q_DATA_AT(004bd24c) = 0;
static uint8_t alignment_004bd24d[3] CCM1Q_DATA_AT(004bd24d) = {0};
static uint32_t cxx_default_argument_fragments CCM1Q_DATA_AT(004bd250) = 0;
static uint8_t alignment_004bd254[12] CCM1Q_DATA_AT(004bd254) = {0};
static uint32_t backend_parent_rules_by_opcode CCM1Q_DATA_AT(004bd260) = 0;
static uint8_t storage_004bd264[60] CCM1Q_DATA_AT(004bd264) = {0};
static uint32_t state_004bd2a0 CCM1Q_DATA_AT(004bd2a0) = 0;
static uint32_t state_004bd2a4 CCM1Q_DATA_AT(004bd2a4) = 0;
static uint8_t storage_004bd2a8[28] CCM1Q_DATA_AT(004bd2a8) = {0};
static uint32_t state_004bd2c4 CCM1Q_DATA_AT(004bd2c4) = 0;
static uint8_t alignment_004bd2c8[8] CCM1Q_DATA_AT(004bd2c8) = {0};
static uint32_t state_004bd2d0 CCM1Q_DATA_AT(004bd2d0) = 0;
static uint32_t state_004bd2d4 CCM1Q_DATA_AT(004bd2d4) = 0;
static uint32_t parent_rules_for_opcode_30 CCM1Q_DATA_AT(004bd2d8) = 0;
static uint32_t state_004bd2dc CCM1Q_DATA_AT(004bd2dc) = 0;
static uint8_t storage_004bd2e0[4] CCM1Q_DATA_AT(004bd2e0) = {0};
static uint32_t state_004bd2e4 CCM1Q_DATA_AT(004bd2e4) = 0;
static uint32_t state_004bd2e8 CCM1Q_DATA_AT(004bd2e8) = 0;
static uint8_t storage_004bd2ec[64] CCM1Q_DATA_AT(004bd2ec) = {0};
static uint32_t load_rule_table CCM1Q_DATA_AT(004bd32c) = 0;
static uint32_t state_004bd330 CCM1Q_DATA_AT(004bd330) = 0;
static uint32_t parent_rules_for_opcode_53 CCM1Q_DATA_AT(004bd334) = 0;
static uint32_t state_004bd338 CCM1Q_DATA_AT(004bd338) = 0;
static uint32_t state_004bd33c CCM1Q_DATA_AT(004bd33c) = 0;
static uint32_t state_004bd340 CCM1Q_DATA_AT(004bd340) = 0;
static uint32_t state_004bd344 CCM1Q_DATA_AT(004bd344) = 0;
static uint32_t state_004bd348 CCM1Q_DATA_AT(004bd348) = 0;
static uint32_t state_004bd34c CCM1Q_DATA_AT(004bd34c) = 0;
static uint8_t alignment_004bd350[16] CCM1Q_DATA_AT(004bd350) = {0};
static uint32_t state_004bd360 CCM1Q_DATA_AT(004bd360) = 0;
static uint32_t state_004bd364 CCM1Q_DATA_AT(004bd364) = 0;
static uint32_t parent_rules_for_opcode_66 CCM1Q_DATA_AT(004bd368) = 0;
static uint32_t state_004bd36c CCM1Q_DATA_AT(004bd36c) = 0;
static uint32_t state_004bd370 CCM1Q_DATA_AT(004bd370) = 0;
static uint32_t state_004bd374 CCM1Q_DATA_AT(004bd374) = 0;
static uint32_t state_004bd378 CCM1Q_DATA_AT(004bd378) = 0;
static uint32_t state_004bd37c CCM1Q_DATA_AT(004bd37c) = 0;
static uint32_t state_004bd380 CCM1Q_DATA_AT(004bd380) = 0;
static uint32_t parent_rules_for_opcode_73 CCM1Q_DATA_AT(004bd384) = 0;
static uint32_t state_004bd388 CCM1Q_DATA_AT(004bd388) = 0;
static uint32_t state_004bd38c CCM1Q_DATA_AT(004bd38c) = 0;
static uint32_t state_004bd390 CCM1Q_DATA_AT(004bd390) = 0;
static uint32_t state_004bd394 CCM1Q_DATA_AT(004bd394) = 0;
static uint8_t alignment_004bd398[8] CCM1Q_DATA_AT(004bd398) = {0};
static uint32_t state_004bd3a0 CCM1Q_DATA_AT(004bd3a0) = 0;
static uint32_t state_004bd3a4 CCM1Q_DATA_AT(004bd3a4) = 0;
static uint32_t state_004bd3a8 CCM1Q_DATA_AT(004bd3a8) = 0;
static uint32_t state_004bd3ac CCM1Q_DATA_AT(004bd3ac) = 0;
static uint32_t state_004bd3b0 CCM1Q_DATA_AT(004bd3b0) = 0;
static uint32_t state_004bd3b4 CCM1Q_DATA_AT(004bd3b4) = 0;
static uint8_t storage_004bd3b8[56] CCM1Q_DATA_AT(004bd3b8) = {0};
static uint8_t target_option_words[16] CCM1Q_DATA_AT(004bd3f0) = {0};
static int32_t register_shift_map CCM1Q_DATA_AT(004bd400) = 0;
static uint8_t storage_004bd404[92] CCM1Q_DATA_AT(004bd404) = {0};
static int32_t condition_code_map CCM1Q_DATA_AT(004bd460) = 0;
static uint32_t condition_inverse_1 CCM1Q_DATA_AT(004bd464) = 0;
static uint32_t condition_inverse_2 CCM1Q_DATA_AT(004bd468) = 0;
static uint32_t condition_inverse_3 CCM1Q_DATA_AT(004bd46c) = 0;
static uint32_t condition_inverse_4 CCM1Q_DATA_AT(004bd470) = 0;
static uint32_t condition_inverse_5 CCM1Q_DATA_AT(004bd474) = 0;
static uint32_t condition_inverse_6 CCM1Q_DATA_AT(004bd478) = 0;
static uint32_t condition_inverse_7 CCM1Q_DATA_AT(004bd47c) = 0;
static uint32_t condition_inverse_8 CCM1Q_DATA_AT(004bd480) = 0;
static uint32_t condition_inverse_9 CCM1Q_DATA_AT(004bd484) = 0;
static uint32_t condition_inverse_10 CCM1Q_DATA_AT(004bd488) = 0;
static uint32_t condition_inverse_11 CCM1Q_DATA_AT(004bd48c) = 0;
static uint32_t condition_inverse_12 CCM1Q_DATA_AT(004bd490) = 0;
static uint32_t condition_inverse_13 CCM1Q_DATA_AT(004bd494) = 0;
static uint32_t condition_inverse_14 CCM1Q_DATA_AT(004bd498) = 0;
static uint32_t condition_inverse_15 CCM1Q_DATA_AT(004bd49c) = 0;
static uint32_t condition_inverse_16 CCM1Q_DATA_AT(004bd4a0) = 0;
static uint32_t condition_inverse_17 CCM1Q_DATA_AT(004bd4a4) = 0;
static uint32_t condition_inverse_18 CCM1Q_DATA_AT(004bd4a8) = 0;
static uint32_t condition_inverse_19 CCM1Q_DATA_AT(004bd4ac) = 0;
static uint32_t condition_inverse_20 CCM1Q_DATA_AT(004bd4b0) = 0;
static uint32_t condition_inverse_21 CCM1Q_DATA_AT(004bd4b4) = 0;
static uint32_t condition_inverse_22 CCM1Q_DATA_AT(004bd4b8) = 0;
static uint8_t drop_region_open CCM1Q_DATA_AT(004bd4bc) = 0;
static uint8_t alignment_004bd4bd[3] CCM1Q_DATA_AT(004bd4bd) = {0};
static uint32_t cxx_suppress_lifetime_inlining CCM1Q_DATA_AT(004bd4c0) = 0;
static uint8_t alignment_004bd4c4[12] CCM1Q_DATA_AT(004bd4c4) = {0};
static int16_t backend_opcode_register_classes CCM1Q_DATA_AT(004bd4d0) = 0;
static uint8_t storage_004bd4d2[54] CCM1Q_DATA_AT(004bd4d2) = {0};
static uint16_t state_004bd508 CCM1Q_DATA_AT(004bd508) = 0;
static uint16_t state_004bd50a CCM1Q_DATA_AT(004bd50a) = 0;
static uint16_t state_004bd50c CCM1Q_DATA_AT(004bd50c) = 0;
static uint8_t storage_004bd50e[42] CCM1Q_DATA_AT(004bd50e) = {0};
static uint16_t state_004bd538 CCM1Q_DATA_AT(004bd538) = 0;
static uint16_t state_004bd53a CCM1Q_DATA_AT(004bd53a) = 0;
static uint16_t state_004bd53c CCM1Q_DATA_AT(004bd53c) = 0;
static uint16_t state_004bd53e CCM1Q_DATA_AT(004bd53e) = 0;
static uint16_t state_004bd540 CCM1Q_DATA_AT(004bd540) = 0;
static uint8_t alignment_004bd542[2] CCM1Q_DATA_AT(004bd542) = {0};
static uint16_t state_004bd544 CCM1Q_DATA_AT(004bd544) = 0;
static uint8_t storage_004bd546[16] CCM1Q_DATA_AT(004bd546) = {0};
static uint16_t state_004bd556 CCM1Q_DATA_AT(004bd556) = 0;
static uint16_t state_004bd558 CCM1Q_DATA_AT(004bd558) = 0;
static uint16_t state_004bd55a CCM1Q_DATA_AT(004bd55a) = 0;
static uint16_t state_004bd55c CCM1Q_DATA_AT(004bd55c) = 0;
static uint16_t state_004bd55e CCM1Q_DATA_AT(004bd55e) = 0;
static uint8_t storage_004bd560[52] CCM1Q_DATA_AT(004bd560) = {0};
static uint32_t alignment_floor CCM1Q_DATA_AT(004bd594) = 0;
static uint8_t alignment_004bd598[8] CCM1Q_DATA_AT(004bd598) = {0};
static char backend_opcode_class_flags CCM1Q_DATA_AT(004bd5a0) = 0;
static uint8_t storage_004bd5a1[27] CCM1Q_DATA_AT(004bd5a1) = {0};
static uint8_t state_004bd5bc CCM1Q_DATA_AT(004bd5bc) = 0;
static uint8_t state_004bd5bd CCM1Q_DATA_AT(004bd5bd) = 0;
static uint8_t state_004bd5be CCM1Q_DATA_AT(004bd5be) = 0;
static uint8_t state_004bd5bf CCM1Q_DATA_AT(004bd5bf) = 0;
static uint8_t storage_004bd5c0[16] CCM1Q_DATA_AT(004bd5c0) = {0};
static uint8_t state_004bd5d0 CCM1Q_DATA_AT(004bd5d0) = 0;
static uint8_t storage_004bd5d1[2] CCM1Q_DATA_AT(004bd5d1) = {0};
static uint8_t state_004bd5d3 CCM1Q_DATA_AT(004bd5d3) = 0;
static uint8_t state_004bd5d4 CCM1Q_DATA_AT(004bd5d4) = 0;
static uint8_t state_004bd5d5 CCM1Q_DATA_AT(004bd5d5) = 0;
static uint8_t state_004bd5d6 CCM1Q_DATA_AT(004bd5d6) = 0;
static uint8_t state_004bd5d7 CCM1Q_DATA_AT(004bd5d7) = 0;
static uint8_t state_004bd5d8 CCM1Q_DATA_AT(004bd5d8) = 0;
static uint8_t alignment_004bd5d9[1] CCM1Q_DATA_AT(004bd5d9) = {0};
static uint8_t state_004bd5da CCM1Q_DATA_AT(004bd5da) = 0;
static uint8_t state_004bd5db CCM1Q_DATA_AT(004bd5db) = 0;
static uint8_t storage_004bd5dc[7] CCM1Q_DATA_AT(004bd5dc) = {0};
static uint8_t state_004bd5e3 CCM1Q_DATA_AT(004bd5e3) = 0;
static uint8_t state_004bd5e4 CCM1Q_DATA_AT(004bd5e4) = 0;
static uint8_t state_004bd5e5 CCM1Q_DATA_AT(004bd5e5) = 0;
static uint8_t state_004bd5e6 CCM1Q_DATA_AT(004bd5e6) = 0;
static uint8_t state_004bd5e7 CCM1Q_DATA_AT(004bd5e7) = 0;
static uint8_t storage_004bd5e8[14] CCM1Q_DATA_AT(004bd5e8) = {0};
static uint8_t state_004bd5f6 CCM1Q_DATA_AT(004bd5f6) = 0;
static uint8_t state_004bd5f7 CCM1Q_DATA_AT(004bd5f7) = 0;
static uint8_t state_004bd5f8 CCM1Q_DATA_AT(004bd5f8) = 0;
static uint8_t state_004bd5f9 CCM1Q_DATA_AT(004bd5f9) = 0;
static uint8_t state_004bd5fa CCM1Q_DATA_AT(004bd5fa) = 0;
static uint8_t state_004bd5fb CCM1Q_DATA_AT(004bd5fb) = 0;
static uint8_t storage_004bd5fc[8] CCM1Q_DATA_AT(004bd5fc) = {0};
static uint32_t current_section CCM1Q_DATA_AT(004bd604) = 0;
static uint32_t last_statement_symbol CCM1Q_DATA_AT(004bd608) = 0;
static uint32_t alignment_ceiling CCM1Q_DATA_AT(004bd60c) = 0;
static uint32_t loop_roots CCM1Q_DATA_AT(004bd610) = 0;
static uint32_t cxx_inline_scope_markers CCM1Q_DATA_AT(004bd614) = 0;
static uint32_t cxx_inline_fragments CCM1Q_DATA_AT(004bd618) = 0;
static int32_t cxx_saved_inline_count CCM1Q_DATA_AT(004bd61c) = 0;
static uint32_t cxx_inline_owner_records CCM1Q_DATA_AT(004bd620) = 0;
static uint32_t initializer_pending_count CCM1Q_DATA_AT(004bd624) = 0;
static uint32_t initializer_not_file_scope CCM1Q_DATA_AT(004bd628) = 0;
static uint32_t initializer_offset CCM1Q_DATA_AT(004bd62c) = 0;
static uint32_t initializer_symbol CCM1Q_DATA_AT(004bd630) = 0;
static uint32_t initializer_has_code CCM1Q_DATA_AT(004bd634) = 0;
static uint32_t initializer_space_kind CCM1Q_DATA_AT(004bd638) = 0;
static uint32_t block_set_bits CCM1Q_DATA_AT(004bd63c) = 0;
static uint32_t membership_set_bits CCM1Q_DATA_AT(004bd640) = 0;
static uint32_t definition_count CCM1Q_DATA_AT(004bd644) = 0;
static uint32_t statement_count CCM1Q_DATA_AT(004bd648) = 0;
static uint32_t membership_count CCM1Q_DATA_AT(004bd64c) = 0;
static uint32_t scope_owner_list CCM1Q_DATA_AT(004bd650) = 0;
static uint32_t state_004bd654 CCM1Q_DATA_AT(004bd654) = 0;
static uint32_t state_004bd658 CCM1Q_DATA_AT(004bd658) = 0;
static int32_t block_ordinal_count CCM1Q_DATA_AT(004bd65c) = 0;
static uint32_t owner_ordinal_count CCM1Q_DATA_AT(004bd660) = 0;
static uint32_t definition_set_bits CCM1Q_DATA_AT(004bd664) = 0;
static uint32_t ccm1q_index_chunks CCM1Q_DATA_AT(004bd668) = 0;
static uint32_t current_block CCM1Q_DATA_AT(004bd66c) = 0;
static uint32_t unit_block CCM1Q_DATA_AT(004bd670) = 0;
static uint32_t function_call_count CCM1Q_DATA_AT(004bd674) = 0;
static uint8_t alignment_004bd678[8] CCM1Q_DATA_AT(004bd678) = {0};
static uint8_t return_type[8] CCM1Q_DATA_AT(004bd680) = {0};
static uint32_t return_rule CCM1Q_DATA_AT(004bd688) = 0;
static uint32_t return_in_memory CCM1Q_DATA_AT(004bd68c) = 0;
static uint8_t returns_void CCM1Q_DATA_AT(004bd690) = 0;
static uint8_t returns_plain_int CCM1Q_DATA_AT(004bd691) = 0;
static uint8_t alignment_004bd692[2] CCM1Q_DATA_AT(004bd692) = {0};
static uint32_t frame_temporary_bytes CCM1Q_DATA_AT(004bd694) = 0;
static uint32_t return_location CCM1Q_DATA_AT(004bd698) = 0;
static uint32_t ccm_adjusted_negative_constant CCM1Q_DATA_AT(004bd69c) = 0;
static uint8_t shift_registers CCM1Q_DATA_AT(004bd6a0) = 0;
static uint8_t frame_pointer_mode CCM1Q_DATA_AT(004bd6a1) = 0;
static uint8_t alignment_004bd6a2[2] CCM1Q_DATA_AT(004bd6a2) = {0};
static uint32_t cxx_static_objects CCM1Q_DATA_AT(004bd6a4) = 0;
static uint32_t current_function_symbol CCM1Q_DATA_AT(004bd6a8) = 0;
static uint32_t return_label CCM1Q_DATA_AT(004bd6ac) = 0;
static uint8_t function_type[8] CCM1Q_DATA_AT(004bd6b0) = {0};
static uint32_t stack_directive_emitted CCM1Q_DATA_AT(004bd6b8) = 0;
static uint32_t frame_object_bytes CCM1Q_DATA_AT(004bd6bc) = 0;
static uint8_t temporaries_closed CCM1Q_DATA_AT(004bd6c0) = 0;
static uint8_t no_effect_reported CCM1Q_DATA_AT(004bd6c1) = 0;
static uint8_t alignment_004bd6c2[2] CCM1Q_DATA_AT(004bd6c2) = {0};
static uint32_t cxx_call_object CCM1Q_DATA_AT(004bd6c4) = 0;
static uint32_t cxx_call_object_flags CCM1Q_DATA_AT(004bd6c8) = 0;
static uint32_t symbol_use_limit_message CCM1Q_DATA_AT(004bd6cc) = 0;
static uint32_t symbol_use_limit_active CCM1Q_DATA_AT(004bd6d0) = 0;
static uint16_t symbol_use_limit_position CCM1Q_DATA_AT(004bd6d4) = 0;
static uint8_t no_pointer_scaling CCM1Q_DATA_AT(004bd6d6) = 0;
static uint8_t alignment_004bd6d7[1] CCM1Q_DATA_AT(004bd6d7) = {0};
static uint32_t cxx_expression_destructor_records CCM1Q_DATA_AT(004bd6d8) = 0;
static uint32_t cxx_local_static_dtors CCM1Q_DATA_AT(004bd6dc) = 0;
static int32_t local_frame_bytes CCM1Q_DATA_AT(004bd6e0) = 0;
static uint32_t cxx_parameter_destructors CCM1Q_DATA_AT(004bd6e4) = 0;
static uint32_t cxx_nested_expression_depth CCM1Q_DATA_AT(004bd6e8) = 0;
static uint32_t cxx_temporaries_pending CCM1Q_DATA_AT(004bd6ec) = 0;
static uint32_t dominator_root_head CCM1Q_DATA_AT(004bd6f0) = 0;
static uint32_t sizeof_result_type CCM1Q_DATA_AT(004bd6f4) = 0;
static uint8_t labels_used CCM1Q_DATA_AT(004bd6f8) = 0;
static uint8_t alignment_004bd6f9[1] CCM1Q_DATA_AT(004bd6f9) = {0};
static uint16_t far_call_mode CCM1Q_DATA_AT(004bd6fa) = 0;
static uint16_t object_size_option CCM1Q_DATA_AT(004bd6fc) = 0;
static uint8_t alignment_004bd6fe[2] CCM1Q_DATA_AT(004bd6fe) = {0};
static uint8_t output_base_name CCM1Q_DATA_AT(004bd700) = 0;
static uint8_t storage_004bd701[1025] CCM1Q_DATA_AT(004bd701) = {0};
static uint8_t include_unit_flag CCM1Q_DATA_AT(004bdb02) = 0;
static uint8_t byte_order_flag CCM1Q_DATA_AT(004bdb03) = 0;
static uint32_t pointer_difference_type CCM1Q_DATA_AT(004bdb04) = 0;
static uint8_t alignment_004bdb08[8] CCM1Q_DATA_AT(004bdb08) = {0};
static char backend_normalized_opcodes CCM1Q_DATA_AT(004bdb10) = 0;
static uint8_t alignment_004bdb11[15] CCM1Q_DATA_AT(004bdb11) = {0};
static uint8_t state_004bdb20 CCM1Q_DATA_AT(004bdb20) = 0;
static uint8_t state_004bdb21 CCM1Q_DATA_AT(004bdb21) = 0;
static uint8_t storage_004bdb22[7] CCM1Q_DATA_AT(004bdb22) = {0};
static uint8_t state_004bdb29 CCM1Q_DATA_AT(004bdb29) = 0;
static uint8_t storage_004bdb2a[31] CCM1Q_DATA_AT(004bdb2a) = {0};
static uint8_t state_004bdb49 CCM1Q_DATA_AT(004bdb49) = 0;
static uint8_t storage_004bdb4a[14] CCM1Q_DATA_AT(004bdb4a) = {0};
static uint8_t state_004bdb58 CCM1Q_DATA_AT(004bdb58) = 0;
static uint8_t state_004bdb59 CCM1Q_DATA_AT(004bdb59) = 0;
static uint8_t state_004bdb5a CCM1Q_DATA_AT(004bdb5a) = 0;
static uint8_t state_004bdb5b CCM1Q_DATA_AT(004bdb5b) = 0;
static uint8_t state_004bdb5c CCM1Q_DATA_AT(004bdb5c) = 0;
static uint8_t state_004bdb5d CCM1Q_DATA_AT(004bdb5d) = 0;
static uint8_t alignment_004bdb5e[2] CCM1Q_DATA_AT(004bdb5e) = {0};
static uint8_t state_004bdb60 CCM1Q_DATA_AT(004bdb60) = 0;
static uint8_t state_004bdb61 CCM1Q_DATA_AT(004bdb61) = 0;
static uint8_t state_004bdb62 CCM1Q_DATA_AT(004bdb62) = 0;
static uint8_t state_004bdb63 CCM1Q_DATA_AT(004bdb63) = 0;
static uint8_t state_004bdb64 CCM1Q_DATA_AT(004bdb64) = 0;
static uint8_t state_004bdb65 CCM1Q_DATA_AT(004bdb65) = 0;
static uint8_t storage_004bdb66[14] CCM1Q_DATA_AT(004bdb66) = {0};
static uint32_t size_type CCM1Q_DATA_AT(004bdb74) = 0;
static uint16_t ccm_internal_object_unit CCM1Q_DATA_AT(004bdb78) = 0;
static uint16_t ptrf_option CCM1Q_DATA_AT(004bdb7a) = 0;
static uint32_t unit_symbol CCM1Q_DATA_AT(004bdb7c) = 0;
static int16_t ccm_type_widths CCM1Q_DATA_AT(004bdb80) = 0;
static uint16_t state_004bdb82 CCM1Q_DATA_AT(004bdb82) = 0;
static uint16_t char_type_width CCM1Q_DATA_AT(004bdb84) = 0;
static uint16_t short_type_width CCM1Q_DATA_AT(004bdb86) = 0;
static uint16_t int_type_width CCM1Q_DATA_AT(004bdb88) = 0;
static uint16_t long_type_width CCM1Q_DATA_AT(004bdb8a) = 0;
static uint16_t state_004bdb8c CCM1Q_DATA_AT(004bdb8c) = 0;
static uint16_t state_004bdb8e CCM1Q_DATA_AT(004bdb8e) = 0;
static uint16_t state_004bdb90 CCM1Q_DATA_AT(004bdb90) = 0;
static uint16_t state_004bdb92 CCM1Q_DATA_AT(004bdb92) = 0;
static uint16_t state_004bdb94 CCM1Q_DATA_AT(004bdb94) = 0;
static uint16_t state_004bdb96 CCM1Q_DATA_AT(004bdb96) = 0;
static uint16_t state_004bdb98 CCM1Q_DATA_AT(004bdb98) = 0;
static uint16_t state_004bdb9a CCM1Q_DATA_AT(004bdb9a) = 0;
static uint8_t alignment_004bdb9c[4] CCM1Q_DATA_AT(004bdb9c) = {0};
static uint32_t ccm1q_flow_head CCM1Q_DATA_AT(004bdba0) = 0;
static uint32_t ccm1q_flow_tail CCM1Q_DATA_AT(004bdba4) = 0;
static uint32_t variable_dimension CCM1Q_DATA_AT(004bdba8) = 0;
static uint32_t cxx_scope_qualifier CCM1Q_DATA_AT(004bdbac) = 0;
static uint8_t cxx_operator_type[8] CCM1Q_DATA_AT(004bdbb0) = {0};
static uint8_t storage_004bdbb8[8] CCM1Q_DATA_AT(004bdbb8) = {0};
static uint8_t name_lookup_cache[68] CCM1Q_DATA_AT(004bdbc0) = {0};
static uint32_t cxx_lookup_pending CCM1Q_DATA_AT(004bdc04) = 0;
static int32_t cxx_operator_symbol CCM1Q_DATA_AT(004bdc08) = 0;
static int32_t cxx_explicit_scope CCM1Q_DATA_AT(004bdc0c) = 0;
static uint32_t cxx_constructor_initializer CCM1Q_DATA_AT(004bdc10) = 0;
static uint8_t current_storage_class CCM1Q_DATA_AT(004bdc14) = 0;
static uint8_t alignment_004bdc15[3] CCM1Q_DATA_AT(004bdc15) = {0};
static uint32_t cxx_function_record CCM1Q_DATA_AT(004bdc18) = 0;
static uint8_t alignment_004bdc1c[4] CCM1Q_DATA_AT(004bdc1c) = {0};
static int32_t allocation_size CCM1Q_DATA_AT(004bdc20) = 0;
static int32_t registers_taken CCM1Q_DATA_AT(004bdc24) = 0;
static uint32_t token_recording_stream CCM1Q_DATA_AT(004bdc28) = 0;
static uint32_t token_replay_list CCM1Q_DATA_AT(004bdc2c) = 0;
static uint32_t cxx_conflicting_base_path CCM1Q_DATA_AT(004bdc30) = 0;
static uint32_t symbol_out CCM1Q_DATA_AT(004bdc34) = 0;
static uint32_t initializer_aggregate CCM1Q_DATA_AT(004bdc38) = 0;
static int32_t cxx_access_flags CCM1Q_DATA_AT(004bdc3c) = 0;
static uint32_t cxx_access_class CCM1Q_DATA_AT(004bdc40) = 0;
static uint32_t state_004bdc44 CCM1Q_DATA_AT(004bdc44) = 0;
static uint32_t ccm_busy_register_mask CCM1Q_DATA_AT(004bdc48) = 0;
static uint8_t alignment_004bdc4c[4] CCM1Q_DATA_AT(004bdc4c) = {0};
static uint32_t backend_operand_text CCM1Q_DATA_AT(004bdc50) = 0;
static uint8_t alignment_004bdc54[4] CCM1Q_DATA_AT(004bdc54) = {0};
static uint32_t backend_operand_mask CCM1Q_DATA_AT(004bdc58) = 0;
static uint32_t backend_operand_header_words[2] CCM1Q_DATA_AT(004bdc5c) = {0};
static uint32_t backend_pending_node_bits CCM1Q_DATA_AT(004bdc64) = 0;
static uint32_t backend_pending_rule_bits CCM1Q_DATA_AT(004bdc68) = 0;
static uint32_t backend_pending_score_bits CCM1Q_DATA_AT(004bdc6c) = 0;
static uint32_t conflict_register_mask CCM1Q_DATA_AT(004bdc70) = 0;
static uint8_t alignment_004bdc74[12] CCM1Q_DATA_AT(004bdc74) = {0};
static uint32_t backend_auxiliary_operand_text CCM1Q_DATA_AT(004bdc80) = 0;
static uint8_t alignment_004bdc84[4] CCM1Q_DATA_AT(004bdc84) = {0};
static uint32_t backend_auxiliary_operand_mask CCM1Q_DATA_AT(004bdc88) = 0;
static uint8_t storage_004bdc8c[8] CCM1Q_DATA_AT(004bdc8c) = {0};
static uint32_t backend_auxiliary_node_bits CCM1Q_DATA_AT(004bdc94) = 0;
static uint32_t backend_auxiliary_rule_bits CCM1Q_DATA_AT(004bdc98) = 0;
static uint32_t backend_auxiliary_score_bits CCM1Q_DATA_AT(004bdc9c) = 0;
static uint32_t codegen_expression_root CCM1Q_DATA_AT(004bdca0) = 0;
static uint32_t scratch_registers_used CCM1Q_DATA_AT(004bdca4) = 0;
static uint32_t cxx_user_assignment_operator CCM1Q_DATA_AT(004bdca8) = 0;
static uint32_t diagnostic_position CCM1Q_DATA_AT(004bdcac) = 0;
static uint32_t diagnostic_position_alternate CCM1Q_DATA_AT(004bdcb0) = 0;
static uint8_t saved_name_known CCM1Q_DATA_AT(004bdcb4) = 0;
static uint8_t presumed_name_known CCM1Q_DATA_AT(004bdcb5) = 0;
static uint8_t alignment_004bdcb6[10] CCM1Q_DATA_AT(004bdcb6) = {0};
static char saved_source_file_name[1040] CCM1Q_DATA_AT(004bdcc0) = {0};
static char saved_presumed_name[1026] CCM1Q_DATA_AT(004be0d0) = {0};
static uint8_t position_saved CCM1Q_DATA_AT(004be4d2) = 0;
static uint8_t alignment_004be4d3[1] CCM1Q_DATA_AT(004be4d3) = {0};
static uint32_t token_position CCM1Q_DATA_AT(004be4d4) = 0;
static uint8_t storage_004be4d8[7] CCM1Q_DATA_AT(004be4d8) = {0};
static char ccm_diagnostic_text_prebyte CCM1Q_DATA_AT(004be4df) = 0;
static uint8_t identifier_text CCM1Q_DATA_AT(004be4e0) = 0;
static char identifier_text_second CCM1Q_DATA_AT(004be4e1) = 0;
static char state_004be4e2 CCM1Q_DATA_AT(004be4e2) = 0;
static uint8_t storage_004be4e3[253] CCM1Q_DATA_AT(004be4e3) = {0};
static uint32_t section_names CCM1Q_DATA_AT(004be5e0) = 0;
static uint8_t storage_004be5e4[92] CCM1Q_DATA_AT(004be5e4) = {0};
static uint32_t options_block CCM1Q_DATA_AT(004be640) = 0;
static uint32_t opt_04 CCM1Q_DATA_AT(004be644) = 0;
static uint16_t opt_08 CCM1Q_DATA_AT(004be648) = 0;
static uint16_t opt_0a CCM1Q_DATA_AT(004be64a) = 0;
static uint16_t opt_0c CCM1Q_DATA_AT(004be64c) = 0;
static uint16_t opt_0e CCM1Q_DATA_AT(004be64e) = 0;
static uint16_t opt_10 CCM1Q_DATA_AT(004be650) = 0;
static uint16_t opt_12 CCM1Q_DATA_AT(004be652) = 0;
static uint8_t opt_14 CCM1Q_DATA_AT(004be654) = 0;
static uint8_t opt_15 CCM1Q_DATA_AT(004be655) = 0;
static uint8_t opt_16 CCM1Q_DATA_AT(004be656) = 0;
static uint8_t opt_17 CCM1Q_DATA_AT(004be657) = 0;
static uint8_t opt_18 CCM1Q_DATA_AT(004be658) = 0;
static uint8_t opt_19 CCM1Q_DATA_AT(004be659) = 0;
static uint8_t opt_1a CCM1Q_DATA_AT(004be65a) = 0;
static uint8_t opt_1b CCM1Q_DATA_AT(004be65b) = 0;
static uint8_t opt_1c CCM1Q_DATA_AT(004be65c) = 0;
static uint8_t opt_1d CCM1Q_DATA_AT(004be65d) = 0;
static uint8_t opt_1e CCM1Q_DATA_AT(004be65e) = 0;
static uint8_t opt_1f CCM1Q_DATA_AT(004be65f) = 0;
static uint8_t opt_20 CCM1Q_DATA_AT(004be660) = 0;
static uint8_t opt_21 CCM1Q_DATA_AT(004be661) = 0;
static uint8_t opt_22 CCM1Q_DATA_AT(004be662) = 0;
static uint8_t opt_23 CCM1Q_DATA_AT(004be663) = 0;
static uint8_t opt_24 CCM1Q_DATA_AT(004be664) = 0;
static uint8_t opt_25 CCM1Q_DATA_AT(004be665) = 0;
static uint8_t opt_26_frame_pointer_elimination CCM1Q_DATA_AT(004be666) = 0;
static uint8_t opt_27 CCM1Q_DATA_AT(004be667) = 0;
static uint8_t opt_28 CCM1Q_DATA_AT(004be668) = 0;
static uint8_t opt_29 CCM1Q_DATA_AT(004be669) = 0;
static uint8_t opt_2a CCM1Q_DATA_AT(004be66a) = 0;
static uint8_t opt_2b CCM1Q_DATA_AT(004be66b) = 0;
static uint8_t opt_2c CCM1Q_DATA_AT(004be66c) = 0;
static uint8_t opt_2d CCM1Q_DATA_AT(004be66d) = 0;
static uint8_t opt_2e CCM1Q_DATA_AT(004be66e) = 0;
static uint8_t opt_2f CCM1Q_DATA_AT(004be66f) = 0;
static uint8_t opt_30_scope_lifetimes CCM1Q_DATA_AT(004be670) = 0;
static uint8_t opt_31[1] CCM1Q_DATA_AT(004be671) = {0};
static uint8_t opt_32 CCM1Q_DATA_AT(004be672) = 0;
static uint8_t opt_33 CCM1Q_DATA_AT(004be673) = 0;
static uint8_t opt_34 CCM1Q_DATA_AT(004be674) = 0;
static uint8_t opt_35 CCM1Q_DATA_AT(004be675) = 0;
static uint8_t opt_36 CCM1Q_DATA_AT(004be676) = 0;
static uint8_t opt_37 CCM1Q_DATA_AT(004be677) = 0;
static uint8_t opt_38 CCM1Q_DATA_AT(004be678) = 0;
static uint8_t opt_39 CCM1Q_DATA_AT(004be679) = 0;
static uint8_t opt_3a CCM1Q_DATA_AT(004be67a) = 0;
static uint8_t opt_3b CCM1Q_DATA_AT(004be67b) = 0;
static uint8_t opt_3c[1] CCM1Q_DATA_AT(004be67c) = {0};
static uint8_t opt_3d CCM1Q_DATA_AT(004be67d) = 0;
static uint8_t opt_3e CCM1Q_DATA_AT(004be67e) = 0;
static uint8_t opt_3f CCM1Q_DATA_AT(004be67f) = 0;
static uint8_t opt_40 CCM1Q_DATA_AT(004be680) = 0;
static uint8_t opt_41 CCM1Q_DATA_AT(004be681) = 0;
static uint8_t opt_42 CCM1Q_DATA_AT(004be682) = 0;
static uint8_t opt_43 CCM1Q_DATA_AT(004be683) = 0;
static uint8_t opt_44 CCM1Q_DATA_AT(004be684) = 0;
static uint8_t opt_45 CCM1Q_DATA_AT(004be685) = 0;
static uint8_t opt_46 CCM1Q_DATA_AT(004be686) = 0;
static uint8_t opt_47 CCM1Q_DATA_AT(004be687) = 0;
static uint8_t opt_48 CCM1Q_DATA_AT(004be688) = 0;
static uint8_t opt_49 CCM1Q_DATA_AT(004be689) = 0;
static uint8_t opt_4a CCM1Q_DATA_AT(004be68a) = 0;
static uint8_t opt_4b CCM1Q_DATA_AT(004be68b) = 0;
static uint8_t opt_4c CCM1Q_DATA_AT(004be68c) = 0;
static uint8_t opt_4d CCM1Q_DATA_AT(004be68d) = 0;
static uint8_t opt_4e[2] CCM1Q_DATA_AT(004be68e) = {0};
static uint8_t opt_50_dialect CCM1Q_DATA_AT(004be690) = 0;
static uint8_t opt_51 CCM1Q_DATA_AT(004be691) = 0;
static uint8_t opt_52_fold_dump CCM1Q_DATA_AT(004be692) = 0;
static uint8_t opt_53 CCM1Q_DATA_AT(004be693) = 0;
static uint8_t opt_54 CCM1Q_DATA_AT(004be694) = 0;
static uint8_t opt_55 CCM1Q_DATA_AT(004be695) = 0;
static uint8_t opt_56 CCM1Q_DATA_AT(004be696) = 0;
static uint8_t opt_57 CCM1Q_DATA_AT(004be697) = 0;
static uint8_t opt_58 CCM1Q_DATA_AT(004be698) = 0;
static uint8_t opt_59 CCM1Q_DATA_AT(004be699) = 0;
static uint8_t opt_5a CCM1Q_DATA_AT(004be69a) = 0;
static uint8_t opt_5b_function_dump CCM1Q_DATA_AT(004be69b) = 0;
static uint8_t opt_5c CCM1Q_DATA_AT(004be69c) = 0;
static uint8_t opt_5d CCM1Q_DATA_AT(004be69d) = 0;
static uint8_t opt_5e CCM1Q_DATA_AT(004be69e) = 0;
static uint8_t opt_5f CCM1Q_DATA_AT(004be69f) = 0;
static uint8_t opt_60[1] CCM1Q_DATA_AT(004be6a0) = {0};
static uint8_t opt_61 CCM1Q_DATA_AT(004be6a1) = 0;
static uint8_t opt_62 CCM1Q_DATA_AT(004be6a2) = 0;
static uint8_t opt_63[1] CCM1Q_DATA_AT(004be6a3) = {0};
static uint8_t opt_64 CCM1Q_DATA_AT(004be6a4) = 0;
static uint8_t opt_65_phase_timing CCM1Q_DATA_AT(004be6a5) = 0;
static uint8_t opt_66 CCM1Q_DATA_AT(004be6a6) = 0;
static uint8_t opt_67 CCM1Q_DATA_AT(004be6a7) = 0;
static uint8_t opt_68 CCM1Q_DATA_AT(004be6a8) = 0;
static uint8_t opt_69[2] CCM1Q_DATA_AT(004be6a9) = {0};
static uint8_t opt_6b CCM1Q_DATA_AT(004be6ab) = 0;
static uint8_t opt_6c CCM1Q_DATA_AT(004be6ac) = 0;
static uint8_t opt_6d CCM1Q_DATA_AT(004be6ad) = 0;
static uint8_t opt_6e CCM1Q_DATA_AT(004be6ae) = 0;
static uint8_t opt_6f CCM1Q_DATA_AT(004be6af) = 0;
static uint8_t opt_70 CCM1Q_DATA_AT(004be6b0) = 0;
static uint8_t opt_71 CCM1Q_DATA_AT(004be6b1) = 0;
static uint8_t opt_72 CCM1Q_DATA_AT(004be6b2) = 0;
static uint8_t opt_73 CCM1Q_DATA_AT(004be6b3) = 0;
static uint8_t opt_74 CCM1Q_DATA_AT(004be6b4) = 0;
static uint8_t opt_75 CCM1Q_DATA_AT(004be6b5) = 0;
static uint8_t opt_76 CCM1Q_DATA_AT(004be6b6) = 0;
static uint8_t opt_77 CCM1Q_DATA_AT(004be6b7) = 0;
static uint8_t opt_78 CCM1Q_DATA_AT(004be6b8) = 0;
static uint8_t opt_79[3] CCM1Q_DATA_AT(004be6b9) = {0};
static uint32_t opt_7c_magic CCM1Q_DATA_AT(004be6bc) = 0;
static uint32_t compile_abort_jump[16] CCM1Q_DATA_AT(004be6c0) = {0};
static uint8_t home_frames_wanted CCM1Q_DATA_AT(004be700) = 0;
static uint8_t alignment_004be701[15] CCM1Q_DATA_AT(004be701) = {0};
static uint8_t state_004be710 CCM1Q_DATA_AT(004be710) = 0;
static uint8_t state_004be711 CCM1Q_DATA_AT(004be711) = 0;
static uint8_t storage_004be712[66] CCM1Q_DATA_AT(004be712) = {0};
static uint32_t home_frames_off CCM1Q_DATA_AT(004be754) = 0;
static uint8_t alignment_004be758[8] CCM1Q_DATA_AT(004be758) = {0};
static int16_t scope_initializer_counts CCM1Q_DATA_AT(004be760) = 0;
static uint8_t storage_004be762[126] CCM1Q_DATA_AT(004be762) = {0};
static uint32_t statement_kinds_seen CCM1Q_DATA_AT(004be7e0) = 0;
static uint32_t single_expression_record CCM1Q_DATA_AT(004be7e4) = 0;
static uint32_t label_list CCM1Q_DATA_AT(004be7e8) = 0;
static uint8_t alignment_004be7ec[4] CCM1Q_DATA_AT(004be7ec) = {0};
static int16_t scope_frame_bytes CCM1Q_DATA_AT(004be7f0) = 0;
static uint8_t storage_004be7f2[126] CCM1Q_DATA_AT(004be7f2) = {0};
static uint32_t block_nesting_depth CCM1Q_DATA_AT(004be870) = 0;
static uint32_t diagnostic_function_symbol CCM1Q_DATA_AT(004be874) = 0;
static uint32_t current_block_scope CCM1Q_DATA_AT(004be878) = 0;
static uint8_t has_inline_asm CCM1Q_DATA_AT(004be87c) = 0;
static uint8_t alignment_004be87d[3] CCM1Q_DATA_AT(004be87d) = {0};
static uint32_t function_block_scope CCM1Q_DATA_AT(004be880) = 0;
static uint32_t const_assignment_allowed CCM1Q_DATA_AT(004be884) = 0;
static uint8_t state_004be888 CCM1Q_DATA_AT(004be888) = 0;
static uint8_t state_004be889 CCM1Q_DATA_AT(004be889) = 0;
static uint8_t state_004be88a CCM1Q_DATA_AT(004be88a) = 0;
static uint8_t alignment_004be88b[1] CCM1Q_DATA_AT(004be88b) = {0};
static uint32_t member_pointer_index CCM1Q_DATA_AT(004be88c) = 0;
static uint8_t state_004be890 CCM1Q_DATA_AT(004be890) = 0;
static uint8_t state_004be891 CCM1Q_DATA_AT(004be891) = 0;
static uint8_t char_constant_quote CCM1Q_DATA_AT(004be892) = 0;
static uint8_t alignment_004be893[1] CCM1Q_DATA_AT(004be893) = {0};
static uint32_t state_004be894 CCM1Q_DATA_AT(004be894) = 0;
static uint8_t alignment_004be898[8] CCM1Q_DATA_AT(004be898) = {0};
static uint8_t diagnostic_location CCM1Q_DATA_AT(004be8a0) = 0;
static uint8_t storage_004be8a1[511] CCM1Q_DATA_AT(004be8a1) = {0};
static char diagnostic_message CCM1Q_DATA_AT(004beaa0) = 0;
static uint8_t storage_004beaa1[511] CCM1Q_DATA_AT(004beaa1) = {0};
static uint32_t release_banner_hook CCM1Q_DATA_AT(004beca0) = 0;
static uint32_t release_notice_second CCM1Q_DATA_AT(004beca4) = 0;
static uint32_t release_notice_first CCM1Q_DATA_AT(004beca8) = 0;
static uint32_t release_notice_fourth CCM1Q_DATA_AT(004becac) = 0;
static uint32_t release_notice_third CCM1Q_DATA_AT(004becb0) = 0;
static uint8_t hex_overflow CCM1Q_DATA_AT(004becb4) = 0;
static uint8_t alignment_004becb5[11] CCM1Q_DATA_AT(004becb5) = {0};
static char ccm_digit_values CCM1Q_DATA_AT(004becc0) = 0;
static uint8_t storage_004becc1[255] CCM1Q_DATA_AT(004becc1) = {0};
static uint32_t poll_break_counter CCM1Q_DATA_AT(004bedc0) = 0;
static uint32_t crt_heap CCM1Q_DATA_AT(004bedc4) = 0;
static uint8_t alignment_004bedc8[8] CCM1Q_DATA_AT(004bedc8) = {0};
static int32_t state_004bedd0 CCM1Q_DATA_AT(004bedd0) = 0;
static uint8_t storage_004bedd4[252] CCM1Q_DATA_AT(004bedd4) = {0};
static uint32_t u_number CCM1Q_DATA_AT(004beed0) = 0;
static uint32_t state_004beed4 CCM1Q_DATA_AT(004beed4) = 0;
static uint32_t state_004beed8 CCM1Q_DATA_AT(004beed8) = 0;
static uint32_t state_004beedc CCM1Q_DATA_AT(004beedc) = 0;
static uint32_t state_004beee0 CCM1Q_DATA_AT(004beee0) = 0;
static uint32_t state_004beee4 CCM1Q_DATA_AT(004beee4) = 0;
static uint8_t alignment_004beee8[8] CCM1Q_DATA_AT(004beee8) = {0};
static uint8_t storage_004beef0[4096] CCM1Q_DATA_AT(004beef0) = {0};
static uint32_t count CCM1Q_DATA_AT(004bfef0) = 0;

#include "compiler_data_aliases.inc"
