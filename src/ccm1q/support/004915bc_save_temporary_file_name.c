/* 004915bc. Copy the transient temporary name into caller-owned storage. */
#include "ccm1q_raw.h"
extern char *ccm1q_make_output_name(const char *) __asm__("FUN_00491440");
extern size_t lib_strlen(const char *) __asm__("_strlen");
extern void *checked_malloc(size_t) __asm__("FUN_004905df");
extern char *lib_strcpy(char *, const char *) __asm__("FUN_00496ee0");
extern int lib_fprintf(FILE *, const char *, ...) __asm__("FID_conflict:_fwprintf");
extern void __noreturn lib_exit(int) __asm__("FUN_004977b0");
extern FILE error_output_file __asm__("DAT_004b60c0");
extern const char save_name_allocation_error[] __asm__("s_no_malloc_space_(svtmpnm)_004b59a0");
char *save_temporary_file_name(const char *tag) __asm__("FUN_004915bc");

char *save_temporary_file_name(const char *tag)
{
    const char *transient_name = ccm1q_make_output_name(tag);
    char *saved_name = checked_malloc(lib_strlen(transient_name) + 1);
    if (!saved_name) {
        lib_fprintf(&error_output_file, save_name_allocation_error);
        lib_exit(1);
    }
    return lib_strcpy(saved_name, transient_name);
}
