/* Read-only compiler constants. */
#define CCM1Q_DATA_SECTION ".rodata"
#include "data_layout.h"

struct TargetDoubleWords { uint32_t high; uint32_t low; };
#define BINARY64_BITS(value) __builtin_bit_cast(uint64_t, (double)(value))
#define CCM1Q_TARGET_DOUBLE(value) { (uint32_t)(BINARY64_BITS(value) >> 32), (uint32_t)BINARY64_BITS(value) }

/* Typed names for targets used by the initializers. */
extern const unsigned char ref_data_slot_7[] __asm__("ccm_link_storage");
extern const unsigned char ref_data_slot_9[] __asm__("ccm_link_storage_3");
extern const unsigned char ref_data_slot_11[] __asm__("ccm_link_probe_access_filter");
extern const unsigned char ref_data_slot_13[] __asm__("ccm_link_probe_access_handler");

static const char text_bad_options_file[24] CCM1Q_DATA_START(text_bad_options_file) = "bad options file";
static const char text_invalid_s_directive[24] CCM1Q_DATA_AT(text_invalid_s_directive) = "invalid #%s directive";
static const char text_sunexpected_new[24] CCM1Q_DATA_AT(text_sunexpected_new) = "#%s: unexpected newline";
static const char text_sunexpected_tok[32] CCM1Q_DATA_AT(text_sunexpected_tok) = "#%s: unexpected token: %s";
static const char text_spathname_too_lo[24] CCM1Q_DATA_AT(text_spathname_too_lo) = "#%s pathname too long";
static const char text_illegal_newline_in_character_or_s[40] CCM1Q_DATA_AT(text_illegal_newline_in_character_or_s) = "illegal newline in character or string";
static const char text_illegal_newline_in_header_file_n[40] CCM1Q_DATA_AT(text_illegal_newline_in_header_file_n) = "illegal newline in header file name";
static const char text_comment_not_terminated[24] CCM1Q_DATA_AT(text_comment_not_terminated) = "comment not terminated";
static const char nested_comment_warning_storage[24] CCM1Q_DATA_AT(nested_comment_warning_storage) =
    "\002" "comments do not nest";
static const char text_missing_newline[40] CCM1Q_DATA_AT(text_missing_newline) = "\013missing newline before end-of-file";
static const uint8_t record_bytes_2[32] CCM1Q_DATA_AT(record_bytes_2) = {
    0x12, 0x73, 0x69, 0x67, 0x6e, 0x65, 0x64, 0x20, 0x6f, 0x76, 0x65, 0x72,
    0x66, 0x6c, 0x6f, 0x77, 0x20, 0x69, 0x6e, 0x20, 0x65, 0x78, 0x70, 0x72,
    0x65, 0x73, 0x73, 0x69, 0x6f, 0x6e, 0x00, 0x00,
};

/* Target binary64 values used by decimal scaling. The high word comes first. */
static const struct TargetDoubleWords decimal_scaling_constants[44] CCM1Q_DATA_AT(decimal_scaling_constants) = {
    CCM1Q_TARGET_DOUBLE(0.0),
    CCM1Q_TARGET_DOUBLE(1.0),
    CCM1Q_TARGET_DOUBLE(2.0),
    CCM1Q_TARGET_DOUBLE(3.0),
    CCM1Q_TARGET_DOUBLE(4.0),
    CCM1Q_TARGET_DOUBLE(5.0),
    CCM1Q_TARGET_DOUBLE(6.0),
    CCM1Q_TARGET_DOUBLE(7.0),
    CCM1Q_TARGET_DOUBLE(8.0),
    CCM1Q_TARGET_DOUBLE(9.0),
    CCM1Q_TARGET_DOUBLE(1e1),
    CCM1Q_TARGET_DOUBLE(1e2),
    CCM1Q_TARGET_DOUBLE(1e3),
    CCM1Q_TARGET_DOUBLE(1e4),
    CCM1Q_TARGET_DOUBLE(1e5),
    CCM1Q_TARGET_DOUBLE(1e6),
    CCM1Q_TARGET_DOUBLE(1e7),
    CCM1Q_TARGET_DOUBLE(1e8),
    CCM1Q_TARGET_DOUBLE(1e9),
    CCM1Q_TARGET_DOUBLE(1e10),
    CCM1Q_TARGET_DOUBLE(1e11),
    CCM1Q_TARGET_DOUBLE(1e12),
    CCM1Q_TARGET_DOUBLE(1e13),
    CCM1Q_TARGET_DOUBLE(1e14),
    CCM1Q_TARGET_DOUBLE(1e15),
    CCM1Q_TARGET_DOUBLE(1e16),
    CCM1Q_TARGET_DOUBLE(1e32),
    CCM1Q_TARGET_DOUBLE(1e48),
    CCM1Q_TARGET_DOUBLE(1e64),
    CCM1Q_TARGET_DOUBLE(1e80),
    CCM1Q_TARGET_DOUBLE(1e96),
    CCM1Q_TARGET_DOUBLE(1e112),
    CCM1Q_TARGET_DOUBLE(1e128),
    CCM1Q_TARGET_DOUBLE(1e144),
    CCM1Q_TARGET_DOUBLE(1e160),
    CCM1Q_TARGET_DOUBLE(1e176),
    CCM1Q_TARGET_DOUBLE(1e192),
    CCM1Q_TARGET_DOUBLE(1e208),
    CCM1Q_TARGET_DOUBLE(1e224),
    CCM1Q_TARGET_DOUBLE(1e240),
    CCM1Q_TARGET_DOUBLE(1e256),
    CCM1Q_TARGET_DOUBLE(1e272),
    CCM1Q_TARGET_DOUBLE(1e288),
    CCM1Q_TARGET_DOUBLE(1e304),
};
static const uint32_t floating_rounding_direction_value CCM1Q_DATA_AT(floating_rounding_direction_value) = 0;
static const uint32_t floating_rounding_precision_value CCM1Q_DATA_AT(floating_rounding_precision_value) = 0;
static const uint8_t record_bytes_4[4] CCM1Q_DATA_AT(record_bytes_4) = { 0xff, 0xff, 0xff, 0xff };
static const void * const link_addresses[2] CCM1Q_DATA_AT(link_addresses) = { ref_data_slot_7, ref_data_slot_9 };
static const char text_illegal_byte_sequence[24] CCM1Q_DATA_AT(text_illegal_byte_sequence) = "Illegal byte sequence";
static const char text_directory_not_empty[20] CCM1Q_DATA_AT(text_directory_not_empty) = "Directory not empty";
static const char text_function_not_implemented[28] CCM1Q_DATA_AT(text_function_not_implemented) = "Function not implemented";
static const char text_no_locks_available[20] CCM1Q_DATA_AT(text_no_locks_available) = "No locks available";
static const char text_filename_too_long[20] CCM1Q_DATA_AT(text_filename_too_long) = "Filename too long";
static const char text_resource_deadlock_avoided[28] CCM1Q_DATA_AT(text_resource_deadlock_avoided) = "Resource deadlock avoided";
static const char text_result_too_large[20] CCM1Q_DATA_AT(text_result_too_large) = "Result too large";
static const char text_domain_error[16] CCM1Q_DATA_AT(text_domain_error) = "Domain error";
static const char text_broken_pipe[12] CCM1Q_DATA_AT(text_broken_pipe) = "Broken pipe";
static const char text_too_many_links[16] CCM1Q_DATA_AT(text_too_many_links) = "Too many links";
static const char text_read_only_file_system[24] CCM1Q_DATA_AT(text_read_only_file_system) = "Read-only file system";
static const char text_invalid_seek[16] CCM1Q_DATA_AT(text_invalid_seek) = "Invalid seek";
static const char text_no_space_left_on_device[24] CCM1Q_DATA_AT(text_no_space_left_on_device) = "No space left on device";
static const char text_file_too_large[16] CCM1Q_DATA_AT(text_file_too_large) = "File too large";
static const char text_inappropriate_i_o_control_operat[36] CCM1Q_DATA_AT(text_inappropriate_i_o_control_operat) = "Inappropriate I/O control operation";
static const char text_too_many_open_files[20] CCM1Q_DATA_AT(text_too_many_open_files) = "Too many open files";
static const char text_too_many_open_files_in_system[32] CCM1Q_DATA_AT(text_too_many_open_files_in_system) = "Too many open files in system";
static const char text_invalid_argument[20] CCM1Q_DATA_AT(text_invalid_argument) = "Invalid argument";
static const char text_is_a_directory[16] CCM1Q_DATA_AT(text_is_a_directory) = "Is a directory";
static const char text_not_a_directory[16] CCM1Q_DATA_AT(text_not_a_directory) = "Not a directory";
static const char text_no_such_device[16] CCM1Q_DATA_AT(text_no_such_device) = "No such device";
static const char text_improper_link[16] CCM1Q_DATA_AT(text_improper_link) = "Improper link";
static const char text_file_exists[12] CCM1Q_DATA_AT(text_file_exists) = "File exists";
static const char text_resource_device[16] CCM1Q_DATA_AT(text_resource_device) = "Resource device";
static const char text_unknown_error[16] CCM1Q_DATA_AT(text_unknown_error) = "Unknown error";
static const char text_bad_address[12] CCM1Q_DATA_AT(text_bad_address) = "Bad address";
static const char text_permission_denied[20] CCM1Q_DATA_AT(text_permission_denied) = "Permission denied";
static const char text_not_enough_space[20] CCM1Q_DATA_AT(text_not_enough_space) = "Not enough space";
static const char text_resource_temporarily_unavailable[36] CCM1Q_DATA_AT(text_resource_temporarily_unavailable) = "Resource temporarily unavailable";
static const char text_no_child_processes[20] CCM1Q_DATA_AT(text_no_child_processes) = "No child processes";
static const char text_bad_file_descriptor[20] CCM1Q_DATA_AT(text_bad_file_descriptor) = "Bad file descriptor";
static const char text_exec_format_error[20] CCM1Q_DATA_AT(text_exec_format_error) = "Exec format error";
static const char text_arg_list_too_long[20] CCM1Q_DATA_AT(text_arg_list_too_long) = "Arg list too long";
static const char text_no_such_device_or_address[28] CCM1Q_DATA_AT(text_no_such_device_or_address) = "No such device or address";
static const char text_input_output_error[20] CCM1Q_DATA_AT(text_input_output_error) = "Input/output error";
static const char text_interrupted_function_call[28] CCM1Q_DATA_AT(text_interrupted_function_call) = "Interrupted function call";
static const char text_no_such_process[16] CCM1Q_DATA_AT(text_no_such_process) = "No such process";
static const char text_no_such_file_or_directory[28] CCM1Q_DATA_AT(text_no_such_file_or_directory) = "No such file or directory";
static const char text_operation_not_permitted[24] CCM1Q_DATA_AT(text_operation_not_permitted) = "Operation not permitted";
static const char text_no_error[12] CCM1Q_DATA_AT(text_no_error) = "No error";
static const uint8_t control CCM1Q_DATA_AT(control) = 0x2a;
static const uint8_t record_bytes_6[3] CCM1Q_DATA_AT(record_bytes_6) = { 0x3f, 0x00, 0x00 };
static const uint8_t byte_table CCM1Q_DATA_AT(byte_table) = 0x2e;
static const uint8_t record_bytes_8[3] CCM1Q_DATA_AT(record_bytes_8) = { 0x2e, 0x00, 0x00 };
static const uint8_t byte_table_3 CCM1Q_DATA_AT(byte_table_3) = 0x2e;
static const uint8_t alignment_2[3] CCM1Q_DATA_AT(alignment_2) = {0};
static const uint8_t a_null_0[14] CCM1Q_DATA_AT(a_null_0) = {
    0x28, 0x00, 0x6e, 0x00, 0x75, 0x00, 0x6c, 0x00, 0x6c, 0x00, 0x29, 0x00,
    0x00, 0x00,
};
static const uint8_t alignment_4[2] CCM1Q_DATA_AT(alignment_4) = {0};
static const char text_null[8] CCM1Q_DATA_AT(text_null) = "(null)";
static const uint8_t byte_table_5 CCM1Q_DATA_AT(byte_table_5) = 6;
static const uint8_t record_bytes_10[91] CCM1Q_DATA_AT(record_bytes_10) = {
    0x00, 0x00, 0x06, 0x00, 0x01, 0x00, 0x00, 0x10, 0x00, 0x03, 0x06, 0x00,
    0x06, 0x02, 0x10, 0x04, 0x45, 0x45, 0x45, 0x05, 0x05, 0x05, 0x05, 0x05,
    0x35, 0x30, 0x00, 0x50, 0x00, 0x00, 0x00, 0x00, 0x20, 0x28, 0x38, 0x50,
    0x58, 0x07, 0x08, 0x00, 0x37, 0x30, 0x30, 0x57, 0x50, 0x07, 0x00, 0x00,
    0x20, 0x20, 0x08, 0x00, 0x00, 0x00, 0x00, 0x08, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x00, 0x00, 0x70, 0x70, 0x78, 0x78, 0x78, 0x78, 0x08, 0x07,
    0x08, 0x00, 0x00, 0x07, 0x00, 0x08, 0x08, 0x08, 0x00, 0x00, 0x08, 0x00,
    0x08, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00,
};
static const uint8_t string2[4] CCM1Q_DATA_AT(string2) = {0};
static const uint16_t string1 CCM1Q_DATA_AT(string1) = 0;
static const uint8_t alignment_6[6] CCM1Q_DATA_AT(alignment_6) = {0};
static const uint8_t record_bytes_12[4] CCM1Q_DATA_AT(record_bytes_12) = { 0xff, 0xff, 0xff, 0xff };
static const void * const link_addresses_3[2] CCM1Q_DATA_AT(link_addresses_3) = { ref_data_slot_11, ref_data_slot_13 };
static const char text_runtime_error[16] CCM1Q_DATA_AT(text_runtime_error) = "runtime error ";
static const char runtime_error_line_end[4] CCM1Q_DATA_AT(runtime_error_line_end) = "\r\n";
static const char text_tloss_error[16] CCM1Q_DATA_AT(text_tloss_error) = "TLOSS error\r\n";
static const char text_sing_error[16] CCM1Q_DATA_AT(text_sing_error) = "SING error\r\n";
static const char text_domain_error_2[16] CCM1Q_DATA_AT(text_domain_error_2) = "DOMAIN error\r\n";
static const char text_r6027_not_enough_space_for_low[56] CCM1Q_DATA_AT(text_r6027_not_enough_space_for_low) = "R6027\r\n- not enough space for lowio initialization\r\n";
static const char text_r6026_not_enough_space_for_std[56] CCM1Q_DATA_AT(text_r6026_not_enough_space_for_std) = "R6026\r\n- not enough space for stdio initialization\r\n";
static const char text_r6025_pure_virtual_function_ca[40] CCM1Q_DATA_AT(text_r6025_pure_virtual_function_ca) = "R6025\r\n- pure virtual function call\r\n";
static const char text_r6024_not_enough_space_for_on[56] CCM1Q_DATA_AT(text_r6024_not_enough_space_for_on) = "R6024\r\n- not enough space for _onexit/atexit table\r\n";
static const char text_r6019_unable_to_open_console_d[44] CCM1Q_DATA_AT(text_r6019_unable_to_open_console_d) = "R6019\r\n- unable to open console device\r\n";
static const char text_r6018_unexpected_heap_error[36] CCM1Q_DATA_AT(text_r6018_unexpected_heap_error) = "R6018\r\n- unexpected heap error\r\n";
static const char text_r6017_unexpected_multithread_l[48] CCM1Q_DATA_AT(text_r6017_unexpected_multithread_l) = "R6017\r\n- unexpected multithread lock error\r\n";
static const char text_r6016_not_enough_space_for_thr[44] CCM1Q_DATA_AT(text_r6016_not_enough_space_for_thr) = "R6016\r\n- not enough space for thread data\r\n";
static const char text_abnormal_program_termination[36] CCM1Q_DATA_AT(text_abnormal_program_termination) = "\r\nabnormal program termination\r\n";
static const char text_r6009_not_enough_space_for_env[44] CCM1Q_DATA_AT(text_r6009_not_enough_space_for_env) = "R6009\r\n- not enough space for environment\r\n";
static const char text_r6008_not_enough_space_for_arg[44] CCM1Q_DATA_AT(text_r6008_not_enough_space_for_arg) = "R6008\r\n- not enough space for arguments\r\n";
static const char text_r6002_floating_point_not_loade[40] CCM1Q_DATA_AT(text_r6002_floating_point_not_loade) = "R6002\r\n- floating point not loaded\r\n";
static const char text_microsoft_visual_c_runtime_lib[40] CCM1Q_DATA_AT(text_microsoft_visual_c_runtime_lib) = "Microsoft Visual C++ Runtime Library";
static const char runtime_message_paragraph_break[4] CCM1Q_DATA_AT(runtime_message_paragraph_break) = "\n\n";
static const char text_runtime_error_program[28] CCM1Q_DATA_AT(text_runtime_error_program) = "Runtime Error!\n\nProgram: ";
static const char shortened_program_name_prefix[4] CCM1Q_DATA_AT(shortened_program_name_prefix) = "...";
static const char text_program_name_unknown[24] CCM1Q_DATA_AT(text_program_name_unknown) = "<program name unknown>";
static const char text_conin[12] CCM1Q_DATA_AT(text_conin) = "CONIN$";
static const char text_sunmontuewedth[24] CCM1Q_DATA_AT(text_sunmontuewedth) = "SunMonTueWedThuFriSat";
static const char text_janfebmaraprma[40] CCM1Q_DATA_AT(text_janfebmaraprma) = "JanFebMarAprMayJunJulAugSepOctNovDec";
static const char var_name[4] CCM1Q_DATA_AT(var_name) = "TZ";
static const char text_get_last_active_popup[20] CCM1Q_DATA_AT(text_get_last_active_popup) = "GetLastActivePopup";
static const char text_get_active_window[16] CCM1Q_DATA_AT(text_get_active_window) = "GetActiveWindow";
static const char text_message_box_a[12] CCM1Q_DATA_AT(text_message_box_a) = "MessageBoxA";
static const char text_user32_dll[12] CCM1Q_DATA_AT(text_user32_dll) = "user32.dll";
static const char text_com[8] CCM1Q_DATA_AT(text_com) = ".com";
static const char text_bat[8] CCM1Q_DATA_AT(text_bat) = ".bat";
static const char text_cmd[8] CCM1Q_DATA_AT(text_cmd) = ".cmd";
static const char text_exe_1[8] CCM1Q_DATA_AT(text_exe_1) = ".exe";
static const char executable_name_path_characters[4] CCM1Q_DATA_AT(executable_name_path_characters) = "./\\";
static const uint8_t byte_table_7 CCM1Q_DATA_AT(byte_table_7) = 0x3f;
static const uint8_t record_bytes_14[507] CCM1Q_DATA_AT(record_bytes_14) = {
    0x2a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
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
    0x00, 0x00, 0x00,
};

#include "readonly_data_aliases.inc"
