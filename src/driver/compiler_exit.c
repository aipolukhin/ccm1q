#include "driver_lifecycle.h"
#include "driver_streams.h"

enum { IGNORE_BREAK_SIGNALS = 1 };

int finish_output(void);
int close_listing_output(void);
void release_source_stacks(int reserved);
void print_space_sizes(void);
extern CompilerStream *primary_source_stream;
extern CompilerStream *options_stream;
_Noreturn void rt_exit(int status);

_Noreturn void compiler_exit(int count_error)
{
    install_poll_hook((CompilerPollHook)IGNORE_BREAK_SIGNALS);
    if (count_error) {
        ++error_count;
    }
    total_error_count += error_count;
    finish_output();
    close_listing_output();
    release_source_stacks(0);
    close_stream_slot(&primary_source_stream);
    close_stream_slot(&options_stream);
    print_space_sizes();
    rt_exit(total_error_count != 0);
}
