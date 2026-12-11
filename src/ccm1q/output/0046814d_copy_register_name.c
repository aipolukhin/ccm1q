/* 0046814d. Copy the name from a rule fragment into a terminated buffer. */
#include "ccm1q_raw.h"

extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300");
extern char str_tregname[] __asm__("s_tregname_004ac74c");
extern char *__cdecl lib_strncpy(char *destination, const char *source, size_t count) __asm__("_strncpy");
char *__cdecl copy_register_name(const char *name, size_t length, char *name_buffer,
                                 int buffer_size) __asm__("FUN_0046814d");

char *__cdecl copy_register_name(const char *name, size_t length, char *name_buffer, int buffer_size)
{
    if ((int)(length + 1) > buffer_size)
        ccm_template_error(str_tregname);
    lib_strncpy(name_buffer, name, length);
    name_buffer[length] = '\0';
    return name_buffer;
}
