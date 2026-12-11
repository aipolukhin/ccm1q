/* 00480c18. Install the alternate rule table at 004b1080 in slot 004b105c.
 * select_cpu_tables_480b70 calls this when target_cpu_flags byte 1 has bit 0x40. */
#include "ccm1q_storage.h"

extern ccm1q_u8 alternate_rule_table __asm__("DAT_004b1080");
extern ccm1q_u8 *active_rule_table __asm__("PTR_DAT_004b105c");

void __stdcall select_table_4b105c(void) __asm__("FUN_00480c18");

void __stdcall select_table_4b105c(void)
{
    active_rule_table = &alternate_rule_table;
}
