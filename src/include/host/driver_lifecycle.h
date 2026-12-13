#ifndef CCM1Q_DRIVER_LIFECYCLE_H
#define CCM1Q_DRIVER_LIFECYCLE_H

typedef void (__cdecl *CompilerPollHook)(int);

enum { COLLECT_INPUTS = 1, COMPILE_INPUTS = 2, COMPILER_ABORT_WORDS = 16 };

extern int error_count;
extern int total_error_count;

extern CompilerPollHook __cdecl install_poll_hook(CompilerPollHook hook);
extern void __cdecl compile_pass(int pass, char *source_name);
extern _Noreturn void __cdecl compiler_exit(int count_error);
extern _Noreturn int __cdecl sds_main(int argc, char **argv, char **envp);

#endif
