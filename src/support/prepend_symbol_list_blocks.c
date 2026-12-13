/* Prepend a chain of symbol blocks without changing its order. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
void __cdecl prepend_symbol_list_blocks(SdsNameListBlock **head, SdsNameListBlock *prefix);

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
