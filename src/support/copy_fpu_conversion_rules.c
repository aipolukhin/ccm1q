#include "compiler_abi.h"
#include "target_profile.h"
extern char *fpu_conversion_rules;
extern char *fpu_library_fintrz_conversion_rules;
extern char *conversion_rules;
unsigned int *copy_fpu_conversion_rules();

unsigned int *copy_fpu_conversion_rules()
{
  unsigned int *last_slot;
  unsigned int *destination_slot;
  unsigned int *source_cursor;
  char **destination_cursor;

  if ( (target_profile.cpu_flags & M68K_CPU_FPU_FINTRZ) != 0 )
    source_cursor = &fpu_conversion_rules;
  else
    source_cursor = &fpu_library_fintrz_conversion_rules;
  destination_cursor = &conversion_rules;
  do
  {
    destination_slot = destination_cursor++;
    *destination_slot = *source_cursor++;
    last_slot = destination_slot;
  }
  while ( *destination_slot );
  return last_slot;
}
