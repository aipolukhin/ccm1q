/* 00467575. Assign register bit masks and format the template placeholders. */
#include "ccm1q_raw.h"

extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern char *register_placeholders[] __asm__("PTR_DAT_004ac0a8");
extern unsigned char register_count __asm__("DAT_004ac10c");
extern signed char opt_6f __asm__("DAT_004be6af");
extern unsigned int register_mask_flagged __asm__("DAT_004bcc20");
int init_register_placeholders(void) __asm__("FUN_00467575");

/* O(R) time for R configured placeholders and O(1) extra space. */
int init_register_placeholders(void)
{
    for (unsigned int register_index = 0; register_index < 24; ++register_index)
        register_masks[register_index] = 1u << register_index;
    for (int register_index = 0; register_index < register_count; ++register_index)
    {
        char *placeholder = register_placeholders[register_index];
        placeholder[2] = '&';
        placeholder[0] = '&';
        /* Retain the native offsets in both ranges. */
        placeholder[1] = register_index + (register_index < 26 ? 'A' : 'a');
    }
    if (!opt_6f)
        register_mask_flagged = 0xff0000;
    return opt_6f;
}
