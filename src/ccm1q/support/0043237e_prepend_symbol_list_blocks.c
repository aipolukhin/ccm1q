/* 0043237e. Prepend a chain of symbol blocks without changing its order. */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
void __cdecl prepend_symbol_list_blocks(SdsNameListBlock **head, SdsNameListBlock *prefix) __asm__("FUN_0043237e");

/* O(b) time for b prefix blocks, O(1) auxiliary space. */
void __cdecl prepend_symbol_list_blocks(SdsNameListBlock **head, SdsNameListBlock *prefix)
{
    if (!prefix)
        return;
    SdsNameListBlock *last = prefix;
    while (last->next)
        last = last->next;
    last->next = *head;
    *head = prefix;
}
