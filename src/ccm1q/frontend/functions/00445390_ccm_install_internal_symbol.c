/* 00445390. Move the bucket's leading symbol past the entries at or above the scope threshold. */
#include "ccm1q_raw.h"

extern ccm1q_source_symbol_candidate *identifier_buckets[256] __asm__("DAT_004bc820");
extern int __cdecl identifier_hash(const char *identifier) __asm__("FUN_0047b5b9");
int __cdecl ccm_install_internal_symbol(int symbol_address, int minimum_scope) __asm__("FUN_00445390");

/* O(n) time for n examined links and O(1) additional space. */
int __cdecl ccm_install_internal_symbol(int symbol_address, int minimum_scope)
{
    ccm1q_source_symbol_candidate *symbol = (ccm1q_source_symbol_candidate *)symbol_address;
    ccm1q_source_symbol_candidate *previous = nullptr;
    ccm1q_source_symbol_candidate *next = symbol->hash_next_20;
    while (next && next->scope_id_10 >= minimum_scope)
    {
        previous = next;
        next = next->hash_next_20;
    }
    if (!previous)
        return (int)next;

    identifier_buckets[identifier_hash(symbol->name_30)] = symbol->hash_next_20;
    symbol->hash_next_20 = previous->hash_next_20;
    previous->hash_next_20 = symbol;
    return symbol_address;
}
