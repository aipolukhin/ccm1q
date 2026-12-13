#include "compiler_abi.h"
#include "cxx_parse_state.h"

char ccm_template_error(char *message);
extern char str_rmvid[];
unsigned int remove_symbol_list_entries(int remaining, SdsNameListBlock **head)
{
    SdsNameListBlock *block = *head;
    while (!block->count && block->next)
        block = block->next;

    if (!remaining) {
        /* Return the first nonempty block count, or zero when the list is empty. */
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
