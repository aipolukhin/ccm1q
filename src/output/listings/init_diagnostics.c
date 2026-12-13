#include "compiler_abi.h"
extern char *set_program_path(char *Str);
extern int set_report_context(const char *program_name, void (*on_fatal_exit)(void));
extern void __noreturn fatal_error_exit(void);
extern int (*resync_hook)(unsigned int);
extern int error_resync(short);
int init_diagnostics(char *program_name)
{
  char *program_base_name;
  int result;

  program_base_name = set_program_path(program_name);
  result = set_report_context(program_base_name, fatal_error_exit);
  resync_hook = (int (*)(unsigned int))error_resync;
  return result;
}
