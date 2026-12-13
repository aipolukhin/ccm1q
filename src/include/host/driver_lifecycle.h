#ifndef CCM1Q_DRIVER_LIFECYCLE_H
#define CCM1Q_DRIVER_LIFECYCLE_H

typedef void (*CompilerPollHook)(int);

enum { COLLECT_INPUTS = 1, COMPILE_INPUTS = 2, COMPILER_ABORT_WORDS = 16 };

extern int error_count;
extern int total_error_count;

CompilerPollHook install_poll_hook(CompilerPollHook hook);
void compile_pass(int pass, char *source_name);
_Noreturn void compiler_exit(int count_error);
_Noreturn int sds_main(int argc, char **argv, char **envp);

#endif
