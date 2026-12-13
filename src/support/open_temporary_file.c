/* Open the temporary name derived from the supplied three-letter tag. */
#include "compiler_abi.h"
extern char *ccm1q_make_output_name(const char *);
extern FILE *lib_fopen(const char *, const char *);
FILE *open_temporary_file(const char *tag, const char *mode);

FILE *open_temporary_file(const char *tag, const char *mode)
{
    return lib_fopen(ccm1q_make_output_name(tag), mode);
}
