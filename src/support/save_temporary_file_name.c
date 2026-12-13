/* Copy the transient temporary name into caller-owned storage. */
#include "compiler_abi.h"
extern char *ccm1q_make_output_name(const char *);
extern size_t lib_strlen(const char *);
extern void *checked_malloc(size_t);
extern char *lib_strcpy(char *, const char *);
extern int lib_fprintf(FILE *, const char *, ...);
extern void __noreturn lib_exit(int);
extern FILE error_output_file;
extern const char save_name_allocation_error[];
char *save_temporary_file_name(const char *tag);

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
