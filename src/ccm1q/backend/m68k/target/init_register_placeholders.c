/* Assign register bit masks and format the template placeholders. */
#include "compiler_abi.h"
#include "options_file.h"

extern unsigned int register_masks[24];
extern char *register_placeholders[];
extern unsigned char register_count;
extern unsigned int register_mask_flagged;
int init_register_placeholders(void);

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
    if (!compiler_options.use_fixed_frame_layout)
        register_mask_flagged = 0xff0000;
    return compiler_options.use_fixed_frame_layout;
}
