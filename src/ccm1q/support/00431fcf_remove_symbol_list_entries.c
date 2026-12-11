/* 00431fcf (rmvid). Drop records by decreasing the counts in the shared
 * blocks. A depleted block stays linked and its stored pointers stay intact. */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"

extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300");
extern char str_rmvid[] __asm__("s_rmvid_004a5aa8");
unsigned int __cdecl remove_symbol_list_entries(int remaining, SdsNameListBlock **head) __asm__("FUN_00431fcf");

unsigned int __cdecl remove_symbol_list_entries(int remaining, SdsNameListBlock **head)
{
    SdsNameListBlock *block = *head;
    while (!block->count && block->next)
        block = block->next;

    if (!remaining) {
        /* EAX carries the first nonzero count or the final empty block. */
        return block->count ? (unsigned int)block->count : (unsigned int)block;
    }

    do {
        if (!block) {
            ccm_template_error(str_rmvid);
            return 0;
        }
        if (block->count >= remaining) {
            block->count -= remaining;
            remaining = 0;
        } else {
            remaining -= block->count;
            block->count = 0;
        }
        block = block->next;
    } while (remaining);

    return (unsigned int)block;
}
