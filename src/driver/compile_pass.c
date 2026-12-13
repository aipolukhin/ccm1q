#include "driver_diagnostics.h"
#include "options_file.h"
#include "driver_lifecycle.h"
#include "driver_source.h"
#include "driver_unit.h"

extern int source_file_count;
extern char no_input_file_message[];
extern int open_token_space(void);
extern int open_listing_output(void);
extern unsigned int init_backend_tables(void);
extern char explicit_output_with_multiple_inputs[];
extern char output_file_given;
extern CompilerStream *primary_source_stream;
extern char source_read_mode[];
extern int reset_token_pool(void);
extern int reset_symbol_tables(void);
extern char include_unit_flag;
extern int __cdecl lib_setjmp3(int *snapshot, int registration_words);
extern int compile_abort_jump[COMPILER_ABORT_WORDS];
extern void __cdecl release_source_stacks(int reserved);
extern int finish_output(void);

void __cdecl compile_pass(int pass_number, char *source_name)
{
    if (pass_number == COLLECT_INPUTS) {
        if (source_name) {
            ++source_file_count;
            return;
        }
        if (!source_file_count) {
            report_fatal_error(no_input_file_message);
        }
        if (compiler_options.pc_relative_constants) {
            compiler_options.pc_relative_functions = 1;
        }
        if (compiler_options.skip_code_and_symbol_output) {
            compiler_options.skip_expression_codegen = 1;
        }
        if (compiler_options.limit_debug_info || compiler_options.emit_debug_labels) {
            compiler_options.emit_debug_info = 1;
        }
        open_token_space();
        open_listing_output();
        init_backend_tables();
        return;
    }
    if (pass_number != COMPILE_INPUTS || !source_name) {
        return;
    }

    if (output_file_given && source_file_count > 1) {
        report_fatal_error(explicit_output_with_multiple_inputs);
    }
    if (!lib_setjmp3(compile_abort_jump, 0)) {
        primary_source_stream = ccm1q_open_output(source_name, source_read_mode);
        reset_token_pool();
        reset_symbol_tables();
        include_unit_flag = 0;
        begin_source_file(primary_source_stream, source_name, compiler_options.strict_c_syntax);
        if (!include_unit_flag) {
            begin_unit(source_name, 0);
        }
        compile_unit();
    }
    release_source_stacks(0);
    close_stream_slot(&primary_source_stream);
    finish_output();
    total_error_count += error_count;
    error_count = 0;
}
