/* 00454736. Set the current section index to slot 8. */
#include "ccm1q_types.h"
#include "ccm1q_elf_label.h"

extern ccm1q_u32 current_section CCM1Q_ELF_LABEL(DAT_004bd604);
void __stdcall set_mode(void) CCM1Q_ELF_LABEL(FUN_00454736);

void __stdcall set_mode(void)
{
    current_section = 8u;
}
