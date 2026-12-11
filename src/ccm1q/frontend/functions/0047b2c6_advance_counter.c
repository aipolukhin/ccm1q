/* 0047b2c6. Advance the scope stack top by one four-byte slot. */
#include "ccm1q_types.h"
#include "ccm1q_elf_label.h"

extern ccm1q_u32 scope_stack_top CCM1Q_ELF_LABEL(DAT_004bcc24);
void __stdcall advance_counter(void) CCM1Q_ELF_LABEL(FUN_0047b2c6);

void __stdcall advance_counter(void)
{
    scope_stack_top += 4u;
}
