/* 004617f0. Empty the free list of expression rewrite-use records. */
#include "ccm1q_types.h"
#include "ccm1q_elf_label.h"

extern ccm1q_u32 rewrite_use_free_list CCM1Q_ELF_LABEL(DAT_004b8794);
void __stdcall reset_state(void) CCM1Q_ELF_LABEL(FUN_004617f0);

void __stdcall reset_state(void)
{
    rewrite_use_free_list = 0u;
}
