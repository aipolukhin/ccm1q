/* Move the bucket's leading symbol past the entries at or above the scope threshold. */
#include "compiler_abi.h"

extern ccm1q_symbol_view *identifier_buckets[256];
extern int __cdecl identifier_hash(const char *identifier);
int __cdecl ccm_install_internal_symbol(int symbol_address, int minimum_scope);

/* O(n) time for n examined links and O(1) additional space. */
int __cdecl ccm_install_internal_symbol(int symbol_address, int minimum_scope)
{
    ccm1q_symbol_view *symbol = (ccm1q_symbol_view *)symbol_address;
    ccm1q_symbol_view *previous = 0;
    ccm1q_symbol_view *next = symbol->hash_next;
    while (next && next->scope_id >= minimum_scope)
    {
        previous = next;
        next = next->hash_next;
    }
    if (!previous)
        return (int)next;

    identifier_buckets[identifier_hash(symbol->name)] = symbol->hash_next;
    symbol->hash_next = previous->hash_next;
    previous->hash_next = symbol;
    return symbol_address;
}
