#include "compiler_abi.h"

extern int lib_sprintf(char *destination, const char *format, ...);
extern char *__cdecl lib_strchr(const char *text, int character);
extern char diagnostic_message[];
extern const char pool_memory_message_prefix[];
extern char __cdecl report_virtual_memory_failure(void);
char __cdecl report_virtual_pool_memory_failure(const char *pool_tag);

char __cdecl report_virtual_pool_memory_failure(const char *pool_tag)
{
  lib_sprintf(diagnostic_message, "(%c) ", *pool_tag);
  lib_sprintf(lib_strchr(diagnostic_message, '\0'), "%s not enough memory", pool_memory_message_prefix);
  lib_sprintf(lib_strchr(diagnostic_message, '\0'), "\n");
  return report_virtual_memory_failure();
}
