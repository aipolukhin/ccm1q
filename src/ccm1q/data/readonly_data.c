/* Read-only compiler constants at 004a0000. */
#define CCM1Q_DATA_SECTION ".rodata"
#include "data_layout.h"

struct TargetDoubleWords { uint32_t high; uint32_t low; };
#define BINARY64_BITS(value) __builtin_bit_cast(uint64_t, (double)(value))
#define CCM1Q_TARGET_DOUBLE(value) { (uint32_t)(BINARY64_BITS(value) >> 32), (uint32_t)BINARY64_BITS(value) }

/* Typed names for targets used by the initializers. */
extern const unsigned char ref_data_0049845f_0049845f[] __asm__("ccm_4441545f3030343938343566");
extern const unsigned char ref_data_0049847a_0049847a[] __asm__("ccm_4441545f3030343938343761");
extern const unsigned char ref_data_0049b37c_0049b37c[] __asm__("ccm_4441545f3030343962333763");
extern const unsigned char ref_data_0049b390_0049b390[] __asm__("ccm_4441545f3030343962333930");

static const char text_bad_options_file[24] CCM1Q_DATA_START(004a0000) = "bad options file";
static const char text_invalid_s_directive[24] CCM1Q_DATA_AT(004a0018) = "invalid #%s directive";
static const char text_sunexpected_new[24] CCM1Q_DATA_AT(004a0030) = "#%s: unexpected newline";
static const char text_sunexpected_tok[32] CCM1Q_DATA_AT(004a0048) = "#%s: unexpected token: %s";
static const char text_spathname_too_lo[24] CCM1Q_DATA_AT(004a0068) = "#%s pathname too long";
static const char text_illegal_newline_in_character_or_s[40] CCM1Q_DATA_AT(004a0080) = "illegal newline in character or string";
static const char text_illegal_newline_in_header_file_n[40] CCM1Q_DATA_AT(004a00a8) = "illegal newline in header file name";
static const char text_comment_not_terminated[24] CCM1Q_DATA_AT(004a00d0) = "comment not terminated";
static const uint8_t byte_table_004a00e8 CCM1Q_DATA_AT(004a00e8) = 2;
static const uint8_t record_bytes_004a00e9[23] CCM1Q_DATA_AT(004a00e9) = {
    0x63, 0x6f, 0x6d, 0x6d, 0x65, 0x6e, 0x74, 0x73, 0x20, 0x64, 0x6f, 0x20,
    0x6e, 0x6f, 0x74, 0x20, 0x6e, 0x65, 0x73, 0x74, 0x00, 0x00, 0x00,
};
static const char text_missing_newline[40] CCM1Q_DATA_AT(004a0100) = "\013missing newline before end-of-file";
static const uint8_t record_bytes_004a0128[32] CCM1Q_DATA_AT(004a0128) = {
    0x12, 0x73, 0x69, 0x67, 0x6e, 0x65, 0x64, 0x20, 0x6f, 0x76, 0x65, 0x72,
    0x66, 0x6c, 0x6f, 0x77, 0x20, 0x69, 0x6e, 0x20, 0x65, 0x78, 0x70, 0x72,
    0x65, 0x73, 0x73, 0x69, 0x6f, 0x6e, 0x00, 0x00,
};

/* Target binary64 values used by decimal scaling. The high word comes first. */
static const struct TargetDoubleWords decimal_scaling_constants[44] CCM1Q_DATA_AT(004a0148) = {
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
static const uint32_t state_004a02a8 CCM1Q_DATA_AT(004a02a8) = 0;
static const uint32_t state_004a02ac CCM1Q_DATA_AT(004a02ac) = 0;
static const uint8_t record_bytes_004a02b0[4] CCM1Q_DATA_AT(004a02b0) = { 0xff, 0xff, 0xff, 0xff };
static const void * const link_addresses_004a02b4[2] CCM1Q_DATA_AT(004a02b4) = { ref_data_0049845f_0049845f, ref_data_0049847a_0049847a };
static const char text_illegal_byte_sequence[24] CCM1Q_DATA_AT(004a02bc) = "Illegal byte sequence";
static const char text_directory_not_empty[20] CCM1Q_DATA_AT(004a02d4) = "Directory not empty";
static const char text_function_not_implemented[28] CCM1Q_DATA_AT(004a02e8) = "Function not implemented";
static const char text_no_locks_available[20] CCM1Q_DATA_AT(004a0304) = "No locks available";
static const char text_filename_too_long[20] CCM1Q_DATA_AT(004a0318) = "Filename too long";
static const char text_resource_deadlock_avoided[28] CCM1Q_DATA_AT(004a032c) = "Resource deadlock avoided";
static const char text_result_too_large[20] CCM1Q_DATA_AT(004a0348) = "Result too large";
static const char text_domain_error[16] CCM1Q_DATA_AT(004a035c) = "Domain error";
static const char text_broken_pipe[12] CCM1Q_DATA_AT(004a036c) = "Broken pipe";
static const char text_too_many_links[16] CCM1Q_DATA_AT(004a0378) = "Too many links";
static const char text_read_only_file_system[24] CCM1Q_DATA_AT(004a0388) = "Read-only file system";
static const char text_invalid_seek[16] CCM1Q_DATA_AT(004a03a0) = "Invalid seek";
static const char text_no_space_left_on_device[24] CCM1Q_DATA_AT(004a03b0) = "No space left on device";
static const char text_file_too_large[16] CCM1Q_DATA_AT(004a03c8) = "File too large";
static const char text_inappropriate_i_o_control_operat[36] CCM1Q_DATA_AT(004a03d8) = "Inappropriate I/O control operation";
static const char text_too_many_open_files[20] CCM1Q_DATA_AT(004a03fc) = "Too many open files";
static const char text_too_many_open_files_in_system[32] CCM1Q_DATA_AT(004a0410) = "Too many open files in system";
static const char text_invalid_argument[20] CCM1Q_DATA_AT(004a0430) = "Invalid argument";
static const char text_is_a_directory[16] CCM1Q_DATA_AT(004a0444) = "Is a directory";
static const char text_not_a_directory[16] CCM1Q_DATA_AT(004a0454) = "Not a directory";
static const char text_no_such_device[16] CCM1Q_DATA_AT(004a0464) = "No such device";
static const char text_improper_link[16] CCM1Q_DATA_AT(004a0474) = "Improper link";
static const char text_file_exists[12] CCM1Q_DATA_AT(004a0484) = "File exists";
static const char text_resource_device[16] CCM1Q_DATA_AT(004a0490) = "Resource device";
static const char text_unknown_error[16] CCM1Q_DATA_AT(004a04a0) = "Unknown error";
static const char text_bad_address[12] CCM1Q_DATA_AT(004a04b0) = "Bad address";
static const char text_permission_denied[20] CCM1Q_DATA_AT(004a04bc) = "Permission denied";
static const char text_not_enough_space[20] CCM1Q_DATA_AT(004a04d0) = "Not enough space";
static const char text_resource_temporarily_unavailable[36] CCM1Q_DATA_AT(004a04e4) = "Resource temporarily unavailable";
static const char text_no_child_processes[20] CCM1Q_DATA_AT(004a0508) = "No child processes";
static const char text_bad_file_descriptor[20] CCM1Q_DATA_AT(004a051c) = "Bad file descriptor";
static const char text_exec_format_error[20] CCM1Q_DATA_AT(004a0530) = "Exec format error";
static const char text_arg_list_too_long[20] CCM1Q_DATA_AT(004a0544) = "Arg list too long";
static const char text_no_such_device_or_address[28] CCM1Q_DATA_AT(004a0558) = "No such device or address";
static const char text_input_output_error[20] CCM1Q_DATA_AT(004a0574) = "Input/output error";
static const char text_interrupted_function_call[28] CCM1Q_DATA_AT(004a0588) = "Interrupted function call";
static const char text_no_such_process[16] CCM1Q_DATA_AT(004a05a4) = "No such process";
static const char text_no_such_file_or_directory[28] CCM1Q_DATA_AT(004a05b4) = "No such file or directory";
static const char text_operation_not_permitted[24] CCM1Q_DATA_AT(004a05d0) = "Operation not permitted";
static const char text_no_error[12] CCM1Q_DATA_AT(004a05e8) = "No error";
static const uint8_t control CCM1Q_DATA_AT(004a05f4) = 0x2a;
static const uint8_t record_bytes_004a05f5[3] CCM1Q_DATA_AT(004a05f5) = { 0x3f, 0x00, 0x00 };
static const uint8_t byte_table_004a05f8 CCM1Q_DATA_AT(004a05f8) = 0x2e;
static const uint8_t record_bytes_004a05f9[3] CCM1Q_DATA_AT(004a05f9) = { 0x2e, 0x00, 0x00 };
static const uint8_t byte_table_004a05fc CCM1Q_DATA_AT(004a05fc) = 0x2e;
static const uint8_t alignment_004a05fd[3] CCM1Q_DATA_AT(004a05fd) = {0};
static const uint8_t a_null_0[14] CCM1Q_DATA_AT(004a0600) = {
    0x28, 0x00, 0x6e, 0x00, 0x75, 0x00, 0x6c, 0x00, 0x6c, 0x00, 0x29, 0x00,
    0x00, 0x00,
};
static const uint8_t alignment_004a060e[2] CCM1Q_DATA_AT(004a060e) = {0};
static const char text_null[8] CCM1Q_DATA_AT(004a0610) = "(null)";
static const uint8_t byte_table_004a0618 CCM1Q_DATA_AT(004a0618) = 6;
static const uint8_t record_bytes_004a0619[91] CCM1Q_DATA_AT(004a0619) = {
    0x00, 0x00, 0x06, 0x00, 0x01, 0x00, 0x00, 0x10, 0x00, 0x03, 0x06, 0x00,
    0x06, 0x02, 0x10, 0x04, 0x45, 0x45, 0x45, 0x05, 0x05, 0x05, 0x05, 0x05,
    0x35, 0x30, 0x00, 0x50, 0x00, 0x00, 0x00, 0x00, 0x20, 0x28, 0x38, 0x50,
    0x58, 0x07, 0x08, 0x00, 0x37, 0x30, 0x30, 0x57, 0x50, 0x07, 0x00, 0x00,
    0x20, 0x20, 0x08, 0x00, 0x00, 0x00, 0x00, 0x08, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x00, 0x00, 0x70, 0x70, 0x78, 0x78, 0x78, 0x78, 0x08, 0x07,
    0x08, 0x00, 0x00, 0x07, 0x00, 0x08, 0x08, 0x08, 0x00, 0x00, 0x08, 0x00,
    0x08, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00,
};
static const uint8_t string2[4] CCM1Q_DATA_AT(004a0674) = {0};
static const uint16_t string1 CCM1Q_DATA_AT(004a0678) = 0;
static const uint8_t alignment_004a067a[6] CCM1Q_DATA_AT(004a067a) = {0};
static const uint8_t record_bytes_004a0680[4] CCM1Q_DATA_AT(004a0680) = { 0xff, 0xff, 0xff, 0xff };
static const void * const link_addresses_004a0684[2] CCM1Q_DATA_AT(004a0684) = { ref_data_0049b37c_0049b37c, ref_data_0049b390_0049b390 };
static const char text_runtime_error[16] CCM1Q_DATA_AT(004a068c) = "runtime error ";
static const char string_004a069c[4] CCM1Q_DATA_AT(004a069c) = "\r\n";
static const char text_tloss_error[16] CCM1Q_DATA_AT(004a06a0) = "TLOSS error\r\n";
static const char text_sing_error[16] CCM1Q_DATA_AT(004a06b0) = "SING error\r\n";
static const char text_domain_error_004a06c0[16] CCM1Q_DATA_AT(004a06c0) = "DOMAIN error\r\n";
static const char text_r6027_not_enough_space_for_low[56] CCM1Q_DATA_AT(004a06d0) = "R6027\r\n- not enough space for lowio initialization\r\n";
static const char text_r6026_not_enough_space_for_std[56] CCM1Q_DATA_AT(004a0708) = "R6026\r\n- not enough space for stdio initialization\r\n";
static const char text_r6025_pure_virtual_function_ca[40] CCM1Q_DATA_AT(004a0740) = "R6025\r\n- pure virtual function call\r\n";
static const char text_r6024_not_enough_space_for_on[56] CCM1Q_DATA_AT(004a0768) = "R6024\r\n- not enough space for _onexit/atexit table\r\n";
static const char text_r6019_unable_to_open_console_d[44] CCM1Q_DATA_AT(004a07a0) = "R6019\r\n- unable to open console device\r\n";
static const char text_r6018_unexpected_heap_error[36] CCM1Q_DATA_AT(004a07cc) = "R6018\r\n- unexpected heap error\r\n";
static const char text_r6017_unexpected_multithread_l[48] CCM1Q_DATA_AT(004a07f0) = "R6017\r\n- unexpected multithread lock error\r\n";
static const char text_r6016_not_enough_space_for_thr[44] CCM1Q_DATA_AT(004a0820) = "R6016\r\n- not enough space for thread data\r\n";
static const char text_abnormal_program_termination[36] CCM1Q_DATA_AT(004a084c) = "\r\nabnormal program termination\r\n";
static const char text_r6009_not_enough_space_for_env[44] CCM1Q_DATA_AT(004a0870) = "R6009\r\n- not enough space for environment\r\n";
static const char text_r6008_not_enough_space_for_arg[44] CCM1Q_DATA_AT(004a089c) = "R6008\r\n- not enough space for arguments\r\n";
static const char text_r6002_floating_point_not_loade[40] CCM1Q_DATA_AT(004a08c8) = "R6002\r\n- floating point not loaded\r\n";
static const char text_microsoft_visual_c_runtime_lib[40] CCM1Q_DATA_AT(004a08f0) = "Microsoft Visual C++ Runtime Library";
static const char string_004a0918[4] CCM1Q_DATA_AT(004a0918) = "\n\n";
static const char text_runtime_error_program[28] CCM1Q_DATA_AT(004a091c) = "Runtime Error!\n\nProgram: ";
static const char string_004a0938[4] CCM1Q_DATA_AT(004a0938) = "...";
static const char text_program_name_unknown[24] CCM1Q_DATA_AT(004a093c) = "<program name unknown>";
static const char text_conin[12] CCM1Q_DATA_AT(004a0954) = "CONIN$";
static const char text_sunmontuewedth[24] CCM1Q_DATA_AT(004a0960) = "SunMonTueWedThuFriSat";
static const char text_janfebmaraprma[40] CCM1Q_DATA_AT(004a0978) = "JanFebMarAprMayJunJulAugSepOctNovDec";
static const char var_name[4] CCM1Q_DATA_AT(004a09a0) = "TZ";
static const char text_get_last_active_popup[20] CCM1Q_DATA_AT(004a09a4) = "GetLastActivePopup";
static const char text_get_active_window[16] CCM1Q_DATA_AT(004a09b8) = "GetActiveWindow";
static const char text_message_box_a[12] CCM1Q_DATA_AT(004a09c8) = "MessageBoxA";
static const char text_user32_dll[12] CCM1Q_DATA_AT(004a09d4) = "user32.dll";
static const char text_com[8] CCM1Q_DATA_AT(004a09e0) = ".com";
static const char text_bat[8] CCM1Q_DATA_AT(004a09e8) = ".bat";
static const char text_cmd[8] CCM1Q_DATA_AT(004a09f0) = ".cmd";
static const char text_exe_1[8] CCM1Q_DATA_AT(004a09f8) = ".exe";
static const char string_004a0a00[4] CCM1Q_DATA_AT(004a0a00) = "./\\";
static const uint8_t byte_table_004a0a04 CCM1Q_DATA_AT(004a0a04) = 0x3f;
static const uint8_t record_bytes_004a0a05[507] CCM1Q_DATA_AT(004a0a05) = {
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
