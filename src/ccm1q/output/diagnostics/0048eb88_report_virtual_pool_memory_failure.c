/* 0048eb88 BINARY: include the virtual pool identifier in the memory diagnostic. */
#include "ccm1q_raw.h"

extern int lib_sprintf(char *destination, const char *format, ...) __asm__("_sprintf");
extern char *__cdecl lib_strchr(const char *text, int character) __asm__("_strchr");
extern char diagnostic_message[] __asm__("DAT_004beaa0");
extern const char pool_memory_message_prefix[] __asm__("DAT_004b5388");
extern char __cdecl report_virtual_memory_failure(void) __asm__("FUN_00418e6f");
char __cdecl report_virtual_pool_memory_failure(const char *pool_tag) __asm__("FUN_0048eb88");

char __cdecl report_virtual_pool_memory_failure(const char *pool_tag)
{
  lib_sprintf(diagnostic_message, "(%c) ", *pool_tag);
  lib_sprintf(lib_strchr(diagnostic_message, '\0'), "%s not enough memory", pool_memory_message_prefix);
  lib_sprintf(lib_strchr(diagnostic_message, '\0'), "\n");
  return report_virtual_memory_failure();
}
