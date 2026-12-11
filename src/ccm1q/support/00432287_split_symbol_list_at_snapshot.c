/* 00432287. Keep a saved block and count in the current list and return
 * the records added since that snapshot, in their original list order. */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern char __cdecl ccm_template_error(const char *) __asm__("FUN_0048e300");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *, SdsNameListBlock **) __asm__("FUN_00431f0b");
extern void __cdecl prepend_symbol_list_blocks(SdsNameListBlock **, SdsNameListBlock *) __asm__("FUN_0043237e");
SdsNameListBlock *__cdecl split_symbol_list_at_snapshot(SdsNameListBlock **, SdsNameListBlock *, short) __asm__("FUN_00432287");

/* O(b + k) time and O(k) new slots for b detached blocks and k copied records. */
SdsNameListBlock *__cdecl split_symbol_list_at_snapshot(SdsNameListBlock **head,
                                                       SdsNameListBlock *saved_block, short saved_count)
{
    SdsNameListBlock **link = head;
    while (*link && *link != saved_block)
        link = &(*link)->next;
    if (!*link || saved_block->count < saved_count)
        ccm_template_error("vlspl");

    SdsNameListBlock *added = 0;
    for (int i = saved_count; i < saved_block->count; ++i)
        append_symbol_to_block_list(saved_block->records[i], &added);
    saved_block->count = saved_count;
    if (link != head) {
        *link = 0;
        prepend_symbol_list_blocks(&added, *head);
        *head = saved_block;
    }
    return added;
}
