/* Runtime file state, errors and console key tables. */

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
CCM1Q_ZERO_SPAN(544);
static uint32_t native_buffer_allocations CCM1Q_DATA_AT(native_buffer_allocations) = 0;
CCM1Q_ZERO_SPAN(12);
static const unsigned short *lib_pctype[2] CCM1Q_DATA_AT(lib_pctype) = { crt_character_classes_data, crt_character_classes_data };
static uint16_t crt_byte_classification[258] CCM1Q_DATA_AT(crt_byte_classification) = {
    0x0000, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020,
    0x0020, 0x0020, 0x0028, 0x0028, 0x0028, 0x0028, 0x0028, 0x0020,
    0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020,
    0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020,
    0x0020, 0x0048, 0x0010, 0x0010, 0x0010, 0x0010, 0x0010, 0x0010,
    0x0010, 0x0010, 0x0010, 0x0010, 0x0010, 0x0010, 0x0010, 0x0010,
    0x0010, 0x0084, 0x0084, 0x0084, 0x0084, 0x0084, 0x0084, 0x0084,
    0x0084, 0x0084, 0x0084, 0x0010, 0x0010, 0x0010, 0x0010, 0x0010,
    0x0010, 0x0010, 0x0081, 0x0081, 0x0081, 0x0081, 0x0081, 0x0081,
    0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001,
    0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001,
    0x0001, 0x0001, 0x0001, 0x0001, 0x0010, 0x0010, 0x0010, 0x0010,
    0x0010, 0x0010, 0x0082, 0x0082, 0x0082, 0x0082, 0x0082, 0x0082,
    0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002,
    0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002,
    0x0002, 0x0002, 0x0002, 0x0002, 0x0010, 0x0010, 0x0010, 0x0010,
    0x0020, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000,
};
static int32_t lib_mb_cur_max CCM1Q_DATA_AT(lib_mb_cur_max) = 1;
static uint32_t crt_numeric_locale_defaults[4] CCM1Q_DATA_AT(crt_numeric_locale_defaults) = { 0x0000002eu, 1, 0, 0 };
static int32_t lib_errno CCM1Q_DATA_AT(lib_errno) = 0;
static int32_t crt_doserrno CCM1Q_DATA_AT(crt_doserrno) = 0;
static uint32_t creation_mask CCM1Q_DATA_AT(creation_mask) = 0;
static uint32_t crt_os_build CCM1Q_DATA_AT(crt_os_build) = 0;
static uint32_t crt_os_version CCM1Q_DATA_AT(crt_os_version) = 0;
static uint32_t crt_os_major CCM1Q_DATA_AT(crt_os_major) = 0;
static uint32_t crt_os_minor CCM1Q_DATA_AT(crt_os_minor) = 0;
static int32_t argc CCM1Q_DATA_AT(argc) = 0;
static uint32_t argv CCM1Q_DATA_AT(argv) = 0;
CCM1Q_ZERO_SPAN(4);
static uint32_t envp CCM1Q_DATA_AT(envp) = 0;
static uint32_t initial_envp CCM1Q_DATA_AT(initial_envp) = 0;
static uint32_t wide_envp CCM1Q_DATA_AT(wide_envp) = 0;
CCM1Q_ZERO_SPAN(4);
static uint32_t crt_program_path CCM1Q_DATA_AT(crt_program_path) = 0;
CCM1Q_ZERO_SPAN(4);
static uint8_t crt_exit_returns CCM1Q_DATA_AT(crt_exit_returns) = 0;
CCM1Q_ZERO_SPAN(3);
static uint32_t crt_exit_started CCM1Q_DATA_AT(crt_exit_started) = 0;
static uint32_t crt_exit_complete CCM1Q_DATA_AT(crt_exit_complete) = 0;
CCM1Q_ZERO_SPAN(4);
static uint8_t crt_clock_epoch[12] CCM1Q_DATA_AT(crt_clock_epoch) = {0};
CCM1Q_ZERO_SPAN(4);
static uint32_t startup_environment_block CCM1Q_DATA_AT(startup_environment_block) = 0;
CCM1Q_ZERO_SPAN(4);
static void (*crt_fatal_exit)(int) CCM1Q_DATA_AT(crt_fatal_exit) = compiler_quick_exit;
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
CCM1Q_ZERO_SPAN(4);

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
CCM1Q_ZERO_SPAN(4);
static uint8_t multibyte_types[257] CCM1Q_DATA_AT(multibyte_types) = {0};
CCM1Q_ZERO_SPAN(3);
static uint32_t multibyte_code_page CCM1Q_DATA_AT(multibyte_code_page) = 0;
static uint32_t multibyte_locale CCM1Q_DATA_AT(multibyte_locale) = 0;
CCM1Q_ZERO_SPAN(4);
static struct multibyte_case_range multibyte_lowercase[2] CCM1Q_DATA_AT(multibyte_lowercase) = {0};
static int32_t multibyte_uses_system_page CCM1Q_DATA_AT(multibyte_uses_system_page) = 0;
static unsigned char multibyte_range_flags[4] CCM1Q_DATA_AT(multibyte_range_flags) = { 1, 2, 4, 8 };
CCM1Q_ZERO_SPAN(4);
static struct msvc_code_page msvc_code_pages[5] CCM1Q_DATA_AT(msvc_code_pages) = {
    { 932, { { 0x8260, 0x8279, 0x0021 }, { 0x0000, 0x0000, 0x0000 } },
        { { 0xa6, 0xdf, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, { 0xa1, 0xa5, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, { 0x81, 0x9f, 0xe0, 0xfc, 0x00, 0x00, 0x00, 0x00 }, { 0x40, 0x7e, 0x80, 0xfc, 0x00, 0x00, 0x00, 0x00 } } },
    { 936, { { 0xa3c1, 0xa3da, 0x0020 }, { 0x0000, 0x0000, 0x0000 } },
        { {0}, {0}, { 0x81, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, { 0x40, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } } },
    { 949, { { 0xa3c1, 0xa3da, 0x0020 }, { 0x0000, 0x0000, 0x0000 } },
        { {0}, {0}, { 0x81, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, { 0x41, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } } },
    { 950, { { 0xa2cf, 0xa2e4, 0x001a }, { 0xa2e5, 0xa2e8, 0x005b } },
        { {0}, {0}, { 0x81, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, { 0x40, 0x7e, 0xa1, 0xfe, 0x00, 0x00, 0x00, 0x00 } } },
    { 1361, { { 0xda51, 0xda5e, 0x0020 }, { 0xda5f, 0xda6a, 0x0032 } },
        { {0}, {0}, { 0x81, 0xd3, 0xd8, 0xde, 0xe0, 0xf9, 0x00, 0x00 }, { 0x31, 0x7e, 0x81, 0xfe, 0x00, 0x00, 0x00, 0x00 } } },
};
static char * native_stdio_buffers[2] CCM1Q_DATA_AT(native_stdio_buffers) = {0};
static const char * crt_null_text CCM1Q_DATA_AT(crt_null_text) = (const char *)null_text;
static const uint16_t * crt_null_wide_text CCM1Q_DATA_AT(crt_null_wide_text) = (const uint16_t *)a_null_0_text;
static uint32_t crt_locale_and_conversion_state[3] CCM1Q_DATA_AT(crt_locale_and_conversion_state) = { -1, 0x00000a00u, 0 };
CCM1Q_ZERO_SPAN(4);
static struct {
    uint32_t scope_signature;
    uintptr_t destination;
    uint32_t reason;
    uintptr_t frame;
    uint32_t scope_storage[2];
} nonlocal_jump_state CCM1Q_DATA_AT(nonlocal_jump_state) = { 0x19930520, 0, 0, 0, { 4096, 0 } };
static CrtExceptionTable crt_exception_actions CCM1Q_DATA_AT(crt_exception_actions) = {
    .actions = {
        { 0xc0000005, 11, 0 },
        { 0xc000001d, 4, 0 },
        { 0xc0000096, 4, 0 },
        { 0xc000008d, 8, 0 },
        { 0xc000008e, 8, 0 },
        { 0xc000008f, 8, 0 },
        { 0xc0000090, 8, 0 },
        { 0xc0000091, 8, 0 },
        { 0xc0000092, 8, 0 },
        { 0xc0000093, 8, 0 },
    },
    .first_floating_action = 3,
    .floating_action_count = 7,
    .action_count = 10,
    .floating_subcode = 140,
};
CCM1Q_ZERO_SPAN(4);
static int32_t environment_api_mode CCM1Q_DATA_AT(environment_api_mode) = 0;
CCM1Q_ZERO_SPAN(4);
static CrtErrorMessage crt_error_messages[17] CCM1Q_DATA_AT(crt_error_messages) = {
    { 2, (const char *)r6002_floating_point_not_loade_text },
    { 8, (const char *)r6008_not_enough_space_for_arg_text },
    { 9, (const char *)r6009_not_enough_space_for_env_text },
    { 10, (const char *)abnormal_program_termination_text },
    { 16, (const char *)r6016_not_enough_space_for_thr_text },
    { 17, (const char *)r6017_unexpected_multithread_l_text },
    { 18, (const char *)r6018_unexpected_heap_error_text },
    { 19, (const char *)r6019_unable_to_open_console_d_text },
    { 24, (const char *)r6024_not_enough_space_for_on_text },
    { 25, (const char *)r6025_pure_virtual_function_ca_text },
    { 26, (const char *)r6026_not_enough_space_for_std_text },
    { 27, (const char *)r6027_not_enough_space_for_low_text },
    { 120, (const char *)domain_error_2_text },
    { 121, (const char *)sing_error_text },
    { 122, (const char *)tloss_error_text },
    { 252, (const char *)ref_runtime_error_line_end },
    { 255, (const char *)runtime_error_text },
};
static uint32_t crt_message_banner_callback CCM1Q_DATA_AT(crt_message_banner_callback) = 0;
static int32_t crt_new_mode CCM1Q_DATA_AT(crt_new_mode) = 0;
static struct { uint32_t dos_error; int crt_error; } dos_error_translation[] CCM1Q_DATA_AT(dos_error_translation) = {
    { 1, 22 }, { 2, 2 }, { 3, 2 }, { 4, 24 }, { 5, 13 },
    { 6, 9 }, { 7, 12 }, { 8, 12 }, { 9, 12 }, { 10, 7 },
    { 11, 8 }, { 12, 22 }, { 13, 22 }, { 15, 2 }, { 16, 13 },
    { 17, 18 }, { 18, 2 }, { 33, 13 }, { 53, 2 }, { 65, 13 },
    { 67, 2 }, { 80, 17 }, { 82, 13 }, { 83, 13 }, { 87, 22 },
    { 89, 11 }, { 108, 13 }, { 109, 32 }, { 112, 28 }, { 114, 9 },
    { 6, 22 }, { 128, 10 }, { 129, 10 }, { 130, 9 }, { 131, 22 },
    { 132, 13 }, { 145, 41 }, { 158, 13 }, { 161, 2 }, { 164, 11 },
    { 167, 13 }, { 183, 17 }, { 206, 2 }, { 215, 11 }, { 1816, 12 },
};
static uint32_t h_console_input CCM1Q_DATA_AT(h_console_input) = 0xfffffffe;
static uint32_t h_object CCM1Q_DATA_AT(h_object) = 0xfffffffe;
CCM1Q_ZERO_SPAN(8);
static uint32_t ctype_locale CCM1Q_DATA_AT(ctype_locale) = 0;
CCM1Q_ZERO_SPAN(12);
static uint32_t locale_code_page CCM1Q_DATA_AT(locale_code_page) = 0;
CCM1Q_ZERO_SPAN(4);
typedef void (*CrtFloatingPointTrap)(void);
static CrtFloatingPointTrap floating_point_trap_entry CCM1Q_DATA_AT(floating_point_trap_entry) = compiler_floating_point_trap;
static CrtFloatingPointTrap floating_point_trap_pair[2] CCM1Q_DATA_AT(floating_point_trap_pair) = { compiler_floating_point_trap, compiler_floating_point_trap };
static CrtFloatingPointTrap floating_point_trap_triple[3] CCM1Q_DATA_AT(floating_point_trap_triple) = { compiler_floating_point_trap, compiler_floating_point_trap, compiler_floating_point_trap };
CCM1Q_ZERO_SPAN(8);
static uint32_t default_commit_mode CCM1Q_DATA_AT(default_commit_mode) = 0;
CCM1Q_ZERO_SPAN(4);
static uint32_t crt_timezone_seconds CCM1Q_DATA_AT(crt_timezone_seconds) = 0x00007080;
static uint32_t crt_daylight CCM1Q_DATA_AT(crt_daylight) = 1;
static uint32_t crt_daylight_bias CCM1Q_DATA_AT(crt_daylight_bias) = 0xfffff1f0;
CCM1Q_ZERO_SPAN(4);
static char crt_zone_names[2][64] CCM1Q_DATA_AT(crt_zone_names) = { "PST", "PDT" };
static const void * destination CCM1Q_DATA_AT(destination) = crt_zone_names_data;
static const void * daylight_name_destination CCM1Q_DATA_AT(daylight_name_destination) = crt_daylight_zone_name_data;
CCM1Q_ZERO_SPAN(8);
static uint32_t crt_dst_start_year CCM1Q_DATA_AT(crt_dst_start_year) = 0xffffffff;
static uint32_t crt_dst_start_day CCM1Q_DATA_AT(crt_dst_start_day) = 0;
static uint32_t crt_dst_start_ms CCM1Q_DATA_AT(crt_dst_start_ms) = 0;
CCM1Q_ZERO_SPAN(4);
static uint32_t crt_dst_end_year CCM1Q_DATA_AT(crt_dst_end_year) = 0xffffffff;
static uint32_t crt_dst_end_day CCM1Q_DATA_AT(crt_dst_end_day) = 0;
static uint32_t crt_dst_end_ms CCM1Q_DATA_AT(crt_dst_end_ms) = 0;
static uint32_t crt_zone_initialized CCM1Q_DATA_AT(crt_zone_initialized) = 0;
static uint32_t message_box_a CCM1Q_DATA_AT(message_box_a) = 0;
static uint32_t get_active_window CCM1Q_DATA_AT(get_active_window) = 0;
static uint32_t get_last_active_popup CCM1Q_DATA_AT(get_last_active_popup) = 0;
CCM1Q_ZERO_SPAN(4);
static int32_t case_api_mode CCM1Q_DATA_AT(case_api_mode) = 0;
CCM1Q_ZERO_SPAN(4);
static int32_t compare_api_mode CCM1Q_DATA_AT(compare_api_mode) = 0;
CCM1Q_ZERO_SPAN(12);
static uint32_t default_open_mode CCM1Q_DATA_AT(default_open_mode) = 0;
CCM1Q_ZERO_SPAN(4);
static SdsCrtTm32 crt_calendar_buffer CCM1Q_DATA_AT(crt_calendar_buffer) = {0};
CCM1Q_ZERO_SPAN(4);
static int crt_leap_month_end[13] CCM1Q_DATA_AT(crt_leap_month_end) = { -1, 30, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365 };
CCM1Q_ZERO_SPAN(4);
static int crt_regular_month_end[13] CCM1Q_DATA_AT(crt_regular_month_end) = { -1, 30, 58, 89, 119, 150, 180, 211, 242, 272, 303, 333, 364 };
CCM1Q_ZERO_SPAN(4);
static int32_t cxx_deferred_qualified_lookup CCM1Q_DATA_AT(cxx_deferred_qualified_lookup) = 0;
static uint32_t cxx_deferred_receiver_type CCM1Q_DATA_AT(cxx_deferred_receiver_type) = 0;
static uint32_t cxx_deferred_access_member CCM1Q_DATA_AT(cxx_deferred_access_member) = 0;
static int32_t cxx_deferred_static_context CCM1Q_DATA_AT(cxx_deferred_static_context) = 0;
static uint32_t cxx_replaying_access_check CCM1Q_DATA_AT(cxx_replaying_access_check) = 0;
static uint32_t cxx_deferred_declaring_class CCM1Q_DATA_AT(cxx_deferred_declaring_class) = 0;
static int32_t cxx_deferred_inherited_access CCM1Q_DATA_AT(cxx_deferred_inherited_access) = 0;
static SdsSymbol *cxx_deferred_base_path_storage CCM1Q_DATA_AT(cxx_deferred_base_path) = 0;

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(debug_output_file, debug_output_file, 0)
CCM1Q_DATA_ALIAS(error_output_file, error_output_file, 0)
CCM1Q_DATA_ALIAS(native_buffer_allocations, native_buffer_allocations, 0)
CCM1Q_DATA_ALIAS(native_ctype_table, lib_pctype, 0)
CCM1Q_DATA_ALIAS(crt_character_classes_data, crt_byte_classification, 2)
CCM1Q_DATA_ALIAS(ctype_maximum_bytes, lib_mb_cur_max, 0)
CCM1Q_DATA_ALIAS(native_errno, lib_errno, 0)
CCM1Q_DATA_ALIAS(native_doserrno, crt_doserrno, 0)
CCM1Q_DATA_ALIAS(creation_mask, creation_mask, 0)
CCM1Q_DATA_ALIAS(crt_argc, argc, 0)
CCM1Q_DATA_ALIAS(crt_argv, argv, 0)
CCM1Q_DATA_ALIAS(crt_environment, envp, 0)
CCM1Q_DATA_ALIAS(crt_initial_environment, initial_envp, 0)
CCM1Q_DATA_ALIAS(crt_wide_environment, wide_envp, 0)
CCM1Q_DATA_ALIAS(crt_program_path, crt_program_path, 0)
CCM1Q_DATA_ALIAS(crt_exit_returns, crt_exit_returns, 0)
CCM1Q_DATA_ALIAS(crt_exit_started, crt_exit_started, 0)
CCM1Q_DATA_ALIAS(crt_exit_complete, crt_exit_complete, 0)
CCM1Q_DATA_ALIAS(crt_clock_epoch, crt_clock_epoch, 0)
CCM1Q_DATA_ALIAS(crt_startup_environment, startup_environment_block, 0)
CCM1Q_DATA_ALIAS(crt_fatal_exit, crt_fatal_exit, 0)
CCM1Q_DATA_ALIAS(crt_error_output_mode, crt_error_output_mode, 0)
CCM1Q_DATA_ALIAS(crt_application_type, crt_application_type, 0)
CCM1Q_DATA_ALIAS(native_interrupt_handler, crt_interrupt_handler, 0)
CCM1Q_DATA_ALIAS(native_break_handler, crt_break_handler, 0)
CCM1Q_DATA_ALIAS(native_abort_handler, crt_abort_handler, 0)
CCM1Q_DATA_ALIAS(native_terminate_handler, crt_terminate_handler, 0)
CCM1Q_DATA_ALIAS(native_console_handler_registered, crt_console_registered, 0)
CCM1Q_DATA_ALIAS(lib_sys_errlist, runtime_error_messages, 0)
CCM1Q_DATA_ALIAS(lib_sys_nerr, lib_sys_nerr, 0)
CCM1Q_DATA_ALIAS(extended_key_map, extended_key_map, 0)
CCM1Q_DATA_ALIAS(normal_key_map, normal_key_map, 0)
CCM1Q_DATA_ALIAS(native_console_pending, console_pending_byte, 0)
CCM1Q_DATA_ALIAS(multibyte_types, multibyte_types, 0)
CCM1Q_DATA_ALIAS(multibyte_code_page, multibyte_code_page, 0)
CCM1Q_DATA_ALIAS(multibyte_locale, multibyte_locale, 0)
CCM1Q_DATA_ALIAS(multibyte_lowercase, multibyte_lowercase, 0)
CCM1Q_DATA_ALIAS(multibyte_uses_system_page, multibyte_uses_system_page, 0)
CCM1Q_DATA_ALIAS(multibyte_range_flags, multibyte_range_flags, 0)
CCM1Q_DATA_ALIAS(msvc_code_pages, msvc_code_pages, 0)
CCM1Q_DATA_ALIAS(native_stdio_buffers, native_stdio_buffers, 0)
CCM1Q_DATA_ALIAS(crt_null_text, crt_null_text, 0)
CCM1Q_DATA_ALIAS(crt_null_wide_text, crt_null_wide_text, 0)
CCM1Q_DATA_ALIAS(nlg_destination, nonlocal_jump_state, 4)
CCM1Q_DATA_ALIAS(nlg_reason, nonlocal_jump_state, 8)
CCM1Q_DATA_ALIAS(nlg_frame, nonlocal_jump_state, 12)
CCM1Q_DATA_ALIAS(native_exception_table, crt_exception_actions, 0)
CCM1Q_DATA_ALIAS(crt_environment_api_mode, environment_api_mode, 0)
CCM1Q_DATA_ALIAS(crt_error_messages, crt_error_messages, 0)
CCM1Q_DATA_ALIAS(crt_message_banner_callback, crt_message_banner_callback, 0)
CCM1Q_DATA_ALIAS(native_new_mode, crt_new_mode, 0)
CCM1Q_DATA_ALIAS(native_conin, h_console_input, 0)
CCM1Q_DATA_ALIAS(native_conout, h_object, 0)
CCM1Q_DATA_ALIAS(ctype_locale, ctype_locale, 0)
CCM1Q_DATA_ALIAS(locale_code_page, locale_code_page, 0)
CCM1Q_DATA_ALIAS(default_commit_mode, default_commit_mode, 0)
CCM1Q_DATA_ALIAS(crt_timezone_seconds, crt_timezone_seconds, 0)
CCM1Q_DATA_ALIAS(crt_daylight, crt_daylight, 0)
CCM1Q_DATA_ALIAS(crt_daylight_bias, crt_daylight_bias, 0)
CCM1Q_DATA_ALIAS(crt_zone_names_data, crt_zone_names, 0)
CCM1Q_DATA_ALIAS(crt_daylight_zone_name_data, crt_zone_names, 64)
CCM1Q_DATA_ALIAS(crt_dst_start_year, crt_dst_start_year, 0)
CCM1Q_DATA_ALIAS(crt_dst_start_day, crt_dst_start_day, 0)
CCM1Q_DATA_ALIAS(crt_dst_start_ms, crt_dst_start_ms, 0)
CCM1Q_DATA_ALIAS(crt_dst_end_year, crt_dst_end_year, 0)
CCM1Q_DATA_ALIAS(crt_dst_end_day, crt_dst_end_day, 0)
CCM1Q_DATA_ALIAS(crt_dst_end_ms, crt_dst_end_ms, 0)
CCM1Q_DATA_ALIAS(crt_zone_initialized, crt_zone_initialized, 0)
CCM1Q_DATA_ALIAS(case_api_mode, case_api_mode, 0)
CCM1Q_DATA_ALIAS(crt_compare_api_mode, compare_api_mode, 0)
CCM1Q_DATA_ALIAS(default_open_mode, default_open_mode, 0)
CCM1Q_DATA_ALIAS(crt_calendar_buffer, crt_calendar_buffer, 0)
CCM1Q_DATA_ALIAS(crt_leap_month_end, crt_leap_month_end, 0)
CCM1Q_DATA_ALIAS(crt_regular_month_end, crt_regular_month_end, 0)
CCM1Q_DATA_ALIAS(cxx_deferred_qualified_lookup, cxx_deferred_qualified_lookup, 0)
CCM1Q_DATA_ALIAS(cxx_deferred_receiver_type, cxx_deferred_receiver_type, 0)
CCM1Q_DATA_ALIAS(cxx_deferred_access_member, cxx_deferred_access_member, 0)
CCM1Q_DATA_ALIAS(cxx_deferred_static_context, cxx_deferred_static_context, 0)
CCM1Q_DATA_ALIAS(cxx_replaying_access_check, cxx_replaying_access_check, 0)
CCM1Q_DATA_ALIAS(cxx_deferred_declaring_class, cxx_deferred_declaring_class, 0)
CCM1Q_DATA_ALIAS(cxx_deferred_inherited_access, cxx_deferred_inherited_access, 0)
CCM1Q_DATA_ALIAS(cxx_deferred_base_path, cxx_deferred_base_path, 0)
