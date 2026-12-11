/* 00439914. Read the current backend rule mode. */
#include "ccm1q_types.h"
#include "ccm1q_elf_label.h"

extern ccm1q_u32 rule_mode CCM1Q_ELF_LABEL(DAT_004b81c4);
ccm1q_u32 __stdcall get_state(void) CCM1Q_ELF_LABEL(FUN_00439914);

ccm1q_u32 __stdcall get_state(void)
{
    return rule_mode;
}
