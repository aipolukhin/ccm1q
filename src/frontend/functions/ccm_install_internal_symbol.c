/* Move the bucket's leading symbol past the entries at or above the scope threshold. */
#include "compiler_abi.h"
#include "symbol_lookup.h"

extern SdsSymbol *identifier_buckets[256];
int identifier_hash(const char *identifier);

/* O(n) time for n examined links and O(1) additional space. */
void ccm_install_internal_symbol(SdsSymbol *symbol, int minimum_scope)
{
    SdsSymbol *previous = 0;
    SdsSymbol *next = symbol->hash_next;
    while (next && next->lookup_scope >= minimum_scope)
    {
        previous = next;
        next = next->hash_next;
    }
    if (!previous)
        return;

    identifier_buckets[identifier_hash(symbol->name)] = symbol->hash_next;
    symbol->hash_next = previous->hash_next;
    previous->hash_next = symbol;
}
