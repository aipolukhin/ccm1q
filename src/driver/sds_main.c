#include <stddef.h>

#include "driver_diagnostics.h"
#include "driver_lifecycle.h"
#include "driver_options.h"
#include "driver_regions.h"

extern int __cdecl init_diagnostics(char *program_name);
extern int close_all_handles(void);
extern unsigned char *clear_operand_text_slots(void);
extern int init_digit_values(void);
extern int init_register_placeholders(void);
extern char default_program_name[];
extern char usage_message[];
extern const char *report_program_name;

_Noreturn int __cdecl sds_main(int argc, char **argv, char **envp)
{
    error_count = 0;
    total_error_count = 0;
    install_poll_hook(compiler_exit);
    init_diagnostics(default_program_name);
    close_all_handles();
    clear_operand_text_slots();
    init_digit_values();
    init_register_placeholders();
    copy_region_names();

    if (argc < 3) {
        report_fatal_with_text(usage_message, report_program_name);
    }
    read_options_file(argv[1]);
    for (int pass = 0; pass <= COMPILE_INPUTS; ++pass) {
        for (int file_index = 2; file_index < argc; ++file_index) {
            compile_pass(pass, argv[file_index]);
        }
        compile_pass(pass, NULL);
    }
    fatal_exit(0);
}
