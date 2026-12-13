#include <stddef.h>
#include <stdint.h>

#include "driver_diagnostics.h"
#include "driver_memory.h"
#include "driver_options.h"
#include "driver_streams.h"
#include "options_file.h"

extern int __cdecl read_fully(char *buffer, size_t size, size_t count, CompilerStream *stream);
extern void *__cdecl malloc_or_fatal(size_t size);
extern int __cdecl parse_target_spec(int option, char *text);
extern int __cdecl trgt_init(unsigned short magic, int target_index);
extern void disable_pool_disk(void);
_Noreturn void __cdecl rt_quick_exit(int status);

extern CompilerStream *options_stream;
extern char options_read_mode[];
extern char *output_file_name;
extern char *listing_file_name;
extern char output_file_given;
extern char home_frames_wanted;
extern char keep_output_flag;
extern char suppress_warnings;
extern char suppress_info;
extern uint32_t suppressed_info_classes;
extern uint32_t info_as_error_classes;
extern uint16_t symbol_length_limit;
extern char symbol_length_set;

short __cdecl read_options_file(char *path)
{
    const uint32_t signature = 0x13371512;
    options_stream = ccm1q_open_output(path, options_read_mode);
    size_t file_size = (size_t)stream_size(options_stream);
    if (file_size == (size_t)-1 || file_size < sizeof(compiler_options)) {
        report_fatal_error(invalid_options_file);
        return 0;
    }

    size_t strings_size = file_size - sizeof(compiler_options);
    char *option_strings = malloc_or_fatal(strings_size);
    if (!read_fully((char *)&compiler_options, sizeof(compiler_options), 1, options_stream)
        || !read_fully(option_strings, 1, strings_size, options_stream)) {
        report_fatal_error(invalid_options_file);
        return 0;
    }
    close_stream_slot(&options_stream);
    if (compiler_options.signature != signature) {
        report_fatal_error(invalid_options_file);
        return 0;
    }

    option_strings_end = option_strings + strings_size;
    option_cursor = option_strings;
    output_file_name = next_option_string();
    listing_file_name = next_option_string();
    char *target_spec = next_option_string();
    output_file_given = output_file_name != NULL;
    if (target_spec) {
        parse_target_spec('V', target_spec);
    } else {
        trgt_init(0, -1);
    }

    while (option_cursor < option_strings_end && *option_cursor) {
        unsigned char letter = (unsigned char)*option_cursor++;
        switch (letter) {
        case 'L':
        case 'M':
        case 'r': {
            const char *text_start = option_cursor;
            char *text = next_option_string();
            if (!text) {
                /* An empty string for these options terminates at the handler. */
                if (text_start < option_strings_end && !*text_start) {
                    rt_quick_exit(5);
                }
                return 0;
            }
            if (letter == 'L') {
                region_name_option(letter, text);
            } else if (letter == 'M') {
                read_memory_option(letter, text);
            } else {
                reserve_register_option(letter, text);
            }
            break;
        }
        case 'a':
            header_line_option(letter, next_option_string());
            break;
        case 'l':
            home_frames_wanted = 1;
            next_option_string();
            break;
        default:
            report_fatal_error(invalid_options_file);
            return 0;
        }
    }
    if (option_cursor != option_strings_end - 1) {
        report_fatal_error(invalid_options_file);
        return 0;
    }

    if (compiler_options.disable_virtual_pool_disk) {
        disable_pool_disk();
    }
    keep_output_flag = compiler_options.keep_output_on_error;
    suppress_warnings = compiler_options.suppress_warnings;
    suppress_info = compiler_options.suppress_info;
    suppressed_info_classes = compiler_options.suppressed_info_classes;
    info_as_error_classes = compiler_options.info_as_error_classes;
    uint16_t symbol_length = compiler_options.symbol_length;
    if (symbol_length) {
        symbol_length_limit = symbol_length > 254 ? 254 : symbol_length;
        symbol_length_set = 1;
    }
    return (short)symbol_length;
}
