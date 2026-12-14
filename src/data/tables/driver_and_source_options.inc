/* Driver options, section names and source listing state. */

static char text_file_name_conflict_s[24] CCM1Q_DATA_AT(text_file_name_conflict_s) = "file name conflict '%s'";
static char text_l_or_pragma_invalid_region[32] CCM1Q_DATA_AT(text_l_or_pragma_invalid_region) = "-L or #pragma: invalid region";
static CompilerStream *primary_source_stream CCM1Q_DATA_AT(primary_source_stream) = 0;
static uint8_t suppress_quoted_newline_diagnostic_storage CCM1Q_DATA_AT(suppress_quoted_newline_diagnostic_storage) = 0;
CCM1Q_ZERO_SPAN(3);
static CompilerStream *options_stream CCM1Q_DATA_AT(options_stream) = 0;
static uint8_t keep_output_flag CCM1Q_DATA_AT(keep_output_flag) = 0;
CCM1Q_ZERO_SPAN(3);
static uint8_t listing_open CCM1Q_DATA_AT(listing_open) = 0;
CCM1Q_ZERO_SPAN(3);
static uint8_t output_file_given CCM1Q_DATA_AT(output_file_given) = 0;
CCM1Q_ZERO_SPAN(3);
static CompilerStream *active_stream_storage CCM1Q_DATA_AT(ccm1q_active_stream) = 0;
static CompilerStream *final_output CCM1Q_DATA_AT(final_output) = 0;
static CompilerStream *assembly_output_storage CCM1Q_DATA_AT(asm_output) = 0;
static uint8_t ccm1q_output_pending CCM1Q_DATA_AT(ccm1q_output_pending) = 0;
CCM1Q_ZERO_SPAN(3);
static char *output_file_name CCM1Q_DATA_AT(output_file_name) = 0;
static char *listing_file_name CCM1Q_DATA_AT(listing_file_name) = 0;
static uint32_t total_error_count_storage CCM1Q_DATA_AT(total_error_count_storage) = 0;
static uint32_t reserved_register_mask CCM1Q_DATA_AT(reserved_register_mask) = 0;
static ReservedRegister reserved_register_storage[REGISTER_RESERVATION_LIMIT + 1]
    CCM1Q_DATA_AT(reserved_register_storage) = {{.register_index = -1}};
static int header_line_count_storage CCM1Q_DATA_AT(header_line_count_storage) = 0;
static uint16_t symbol_length_limit CCM1Q_DATA_AT(symbol_length_limit) = 0x00fe;
CCM1Q_ZERO_SPAN(2);
static uint8_t symbol_length_set CCM1Q_DATA_AT(symbol_length_set) = 0;
CCM1Q_ZERO_SPAN(7);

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
CCM1Q_ZERO_SPAN(3);
static uint8_t second_frame_used CCM1Q_DATA_AT(second_frame_used) = 0;
CCM1Q_ZERO_SPAN(3);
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
static char assembly_filename_suffix[4] CCM1Q_DATA_AT(assembly_filename_suffix) = ".s";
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
CCM1Q_ZERO_SPAN(3);
static char text_compile_aborted[16] CCM1Q_DATA_AT(text_compile_aborted) = "compile aborted";
static char text_invalid_pragma_srcpath[24] CCM1Q_DATA_AT(text_invalid_pragma_srcpath) = "invalid #pragma srcpath";
static char text_invalid_pragma_srcfile[24] CCM1Q_DATA_AT(text_invalid_pragma_srcfile) = "invalid #pragma srcfile";
static char text_invalid_pragma_srcdiff[24] CCM1Q_DATA_AT(text_invalid_pragma_srcdiff) = "invalid #pragma srcdiff";
static char text_unable_to_read_s[20] CCM1Q_DATA_AT(text_unable_to_read_s) = "unable to read '%s'";
static uint32_t source_position_depth CCM1Q_DATA_AT(source_position_depth) = 0;
static uint32_t current_source_line CCM1Q_DATA_AT(current_source_line) = 1;
static uint32_t current_character_line CCM1Q_DATA_AT(current_character_line) = 1;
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

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(str_file_name_conflict, text_file_name_conflict_s, 0)
CCM1Q_DATA_ALIAS(invalid_region_name, text_l_or_pragma_invalid_region, 0)
CCM1Q_DATA_ALIAS(primary_source_stream, primary_source_stream, 0)
CCM1Q_DATA_ALIAS(suppress_quoted_newline_diagnostic, suppress_quoted_newline_diagnostic_storage, 0)
CCM1Q_DATA_ALIAS(options_stream, options_stream, 0)
CCM1Q_DATA_ALIAS(keep_output_flag, keep_output_flag, 0)
CCM1Q_DATA_ALIAS(listing_open, listing_open, 0)
CCM1Q_DATA_ALIAS(output_file_given, output_file_given, 0)
CCM1Q_DATA_ALIAS(ccm1q_active_stream, ccm1q_active_stream, 0)
CCM1Q_DATA_ALIAS(final_output, final_output, 0)
CCM1Q_DATA_ALIAS(asm_output, asm_output, 0)
CCM1Q_DATA_ALIAS(ccm1q_output_pending, ccm1q_output_pending, 0)
CCM1Q_DATA_ALIAS(output_file_name, output_file_name, 0)
CCM1Q_DATA_ALIAS(listing_file_name, listing_file_name, 0)
CCM1Q_DATA_ALIAS(total_error_count, total_error_count_storage, 0)
CCM1Q_DATA_ALIAS(reserved_register_mask, reserved_register_mask, 0)
CCM1Q_DATA_ALIAS(reserved_register_specs, reserved_register_storage, 0)
CCM1Q_DATA_ALIAS(header_line_count, header_line_count_storage, 0)
CCM1Q_DATA_ALIAS(symbol_length_limit, symbol_length_limit, 0)
CCM1Q_DATA_ALIAS(symbol_length_set, symbol_length_set, 0)
CCM1Q_DATA_ALIAS(default_region_names, region_names, 0)
CCM1Q_DATA_ALIAS(third_frame_used, third_frame_used, 0)
CCM1Q_DATA_ALIAS(second_frame_used, second_frame_used, 0)
CCM1Q_DATA_ALIAS(source_file_count, source_file_count_storage, 0)
CCM1Q_DATA_ALIAS(option_cursor, option_cursor_storage, 0)
CCM1Q_DATA_ALIAS(ref_text_code, text_code, 0)
CCM1Q_DATA_ALIAS(ref_text_string, text_string, 0)
CCM1Q_DATA_ALIAS(ref_text_data_0, text_data_0, 0)
CCM1Q_DATA_ALIAS(ref_text_ram, text_ram, 0)
CCM1Q_DATA_ALIAS(ref_text_data_const, text_data_const_4, 0)
CCM1Q_DATA_ALIAS(ref_text_init_1, text_init_1, 0)
CCM1Q_DATA_ALIAS(ref_text_exit_0, text_exit_0, 0)
CCM1Q_DATA_ALIAS(ref_text_tags, text_tags, 0)
CCM1Q_DATA_ALIAS(assembly_suffix_text, assembly_suffix_text, 0)
CCM1Q_DATA_ALIAS(standard_stream_name, standard_stream_name, 0)
CCM1Q_DATA_ALIAS(assembly_filename_suffix, assembly_filename_suffix, 0)
CCM1Q_DATA_ALIAS(standard_output_filename, standard_output_filename, 0)
CCM1Q_DATA_ALIAS(ccm1q_source_suffix, ccm1q_source_suffix, 0)
CCM1Q_DATA_ALIAS(source_temporary_tag, text_src_0, 0)
CCM1Q_DATA_ALIAS(usage_message, text_usage_s_optfile_source_c, 0)
CCM1Q_DATA_ALIAS(no_input_file_message, text_no_input_file_specified, 0)
CCM1Q_DATA_ALIAS(explicit_output_with_multiple_inputs, text_cannot_use_o_with_multiple_sour, 0)
CCM1Q_DATA_ALIAS(too_many_register_options, text_more_than_d_r_register_specifi, 0)
CCM1Q_DATA_ALIAS(invalid_register_option, text_invalid_register_s_in_r_sp, 0)
CCM1Q_DATA_ALIAS(register_already_busy, text_register_s_already_busy, 0)
CCM1Q_DATA_ALIAS(data_const_frame_name, text_data_const_6, 0)
CCM1Q_DATA_ALIAS(const_data_frame_name, text_const_data, 0)
CCM1Q_DATA_ALIAS(data_frame_name, text_data, 0)
CCM1Q_DATA_ALIAS(const_frame_name, text_data_const_8, 0)
CCM1Q_DATA_ALIAS(too_many_header_lines, text_too_many_a_options, 0)
CCM1Q_DATA_ALIAS(source_name_too_long, text_source_filename_too_long, 0)
CCM1Q_DATA_ALIAS(str_out_of_memory_compile_again_wit, text_out_of_memory_compile_again_wit, 0)
CCM1Q_DATA_ALIAS(compile_abort_reported, compile_abort_reported, 0)
CCM1Q_DATA_ALIAS(str_compile_aborted, text_compile_aborted, 0)
CCM1Q_DATA_ALIAS(str_invalid_pragma_srcpath, text_invalid_pragma_srcpath, 0)
CCM1Q_DATA_ALIAS(str_invalid_pragma_srcfile, text_invalid_pragma_srcfile, 0)
CCM1Q_DATA_ALIAS(str_invalid_pragma_srcdiff, text_invalid_pragma_srcdiff, 0)
CCM1Q_DATA_ALIAS(str_unable_to_read, text_unable_to_read_s, 0)
CCM1Q_DATA_ALIAS(source_position_depth, source_position_depth, 0)
CCM1Q_DATA_ALIAS(current_source_line, current_source_line, 0)
CCM1Q_DATA_ALIAS(current_character_line, current_character_line, 0)
CCM1Q_DATA_ALIAS(source_at_line_start, source_at_line_start_storage, 0)
CCM1Q_DATA_ALIAS(str_src_push, text_src_push, 0)
CCM1Q_DATA_ALIAS(listing_stream, listing_stream, 0)
CCM1Q_DATA_ALIAS(str_missing_parenthesis, text_missing_parenthesis, 0)
CCM1Q_DATA_ALIAS(str_extra_tokens_on_pragma_line, text_extra_tokens_on_pragma_line, 0)
CCM1Q_DATA_ALIAS(str_invalid_pragma_argument, text_invalid_pragma_argument, 0)
CCM1Q_DATA_ALIAS(str_invalid_pragma_delimeter, text_invalid_pragma_delimeter, 0)
CCM1Q_DATA_ALIAS(str_pragma_interrupt_not_allowed_i, text_pragma_interrupt_not_allowed_i, 0)
CCM1Q_DATA_ALIAS(str_pragma_region_not_allowed_insi, text_pragma_region_not_allowed_insi, 0)
CCM1Q_DATA_ALIAS(empty_pragma_text, empty_pragma_text, 0)
CCM1Q_DATA_ALIAS(str_numeric_token_overflows_buffer, text_numeric_token_overflows_buffer, 0)
