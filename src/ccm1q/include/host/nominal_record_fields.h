#ifndef CCM1Q_NOMINAL_RECORD_FIELDS_H
#define CCM1Q_NOMINAL_RECORD_FIELDS_H

/* cxx_insert_symbol_at_scope inserts the symbol and stores its scope ID. cxx_next_same_name_in_scope reads the
 * same ID before it considers a name match. The scope occupies two bytes. */
_Static_assert(__builtin_offsetof(SdsSymbol, lookup_scope) == 0x10,
               "scope ID in a C++ nominal record");
_Static_assert(__builtin_offsetof(SdsSymbol, hash_next) == 0x20,
               "name hash link in a C++ nominal record");

/* O(1) time and space. */
static inline unsigned short cxx_symbol_scope_id(const SdsSymbol *symbol)
{
    return symbol->lookup_scope;
}

/* O(1) time and space. */
static inline void cxx_set_symbol_scope_id(SdsSymbol *symbol, unsigned short scope_id)
{
    symbol->lookup_scope = scope_id;
}

/* O(1) time and space. Unlinking advances the slot, so it can update either
 * a bucket head or the preceding symbol's next link. */
static inline SdsSymbol **cxx_symbol_hash_next_slot(SdsSymbol *symbol)
{
    return &symbol->hash_next;
}

/* O(1) time and space. cxx_make_static_initializer_guard assigns this ID and passes it to gensym.
 * It is the label word for records that carry a generated symbol. */
static inline unsigned int *nominal_record_label_slot(SdsSymbol *symbol)
{
    return &symbol->generated_label;
}

#endif
