#include "instruction_rules.h"
#include "target_profile.h"

void copy_fpu_conversion_rules(void)
{
  struct SdsInstructionRule *const *source = (target_profile.cpu_flags & M68K_CPU_FPU_FINTRZ)
      ? fpu_conversion_rules : fpu_library_fintrz_conversion_rules;
  struct SdsInstructionRule **destination = conversion_rules;
  do {
    *destination++ = *source;
  } while (*source++);
}
