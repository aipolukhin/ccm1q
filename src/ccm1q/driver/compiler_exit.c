#include "driver_lifecycle.h"
#include "driver_streams.h"

enum { IGNORE_BREAK_SIGNALS = 1 };

extern int finish_output(void);
extern int close_listing_output(void);
extern void __cdecl release_source_stacks(int reserved);
extern void print_space_sizes(void);
extern CompilerStream *primary_source_stream;
extern CompilerStream *options_stream;
_Noreturn void rt_exit(int status);

_Noreturn void __cdecl compiler_exit(int count_error)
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
