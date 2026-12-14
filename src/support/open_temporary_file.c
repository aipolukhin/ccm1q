/* Open the temporary name derived from the supplied three-letter tag. */
#include "compiler_abi.h"
#include "driver_source.h"

FILE *lib_fopen(const char *, const char *);
FILE *open_temporary_file(const char *tag, const char *mode)
{
    return lib_fopen(temporary_output_name(tag), mode);
}
