#ifndef CCM1Q_NOMINAL_RECORD_FIELDS_H
#define CCM1Q_NOMINAL_RECORD_FIELDS_H

/* 0042ff5d inserts the symbol and stores its scope ID. 004305d4 reads the
 * same ID before it considers a name match. The scope occupies two bytes. */
_Static_assert(__builtin_offsetof(SdsNominalRecordCandidate, lookup_scope_10) == 0x10,
               "scope ID in a C++ nominal record");
_Static_assert(__builtin_offsetof(SdsNominalRecordCandidate, unknown_20) == 0x20,
               "name hash link in a C++ nominal record");

/* O(1) time and space. */
static inline unsigned short cxx_symbol_scope_id(const SdsNominalRecordCandidate *symbol)
{
    return *(const unsigned short *)&symbol->unknown_0c[4];
}

/* O(1) time and space. */
static inline void cxx_set_symbol_scope_id(SdsNominalRecordCandidate *symbol, unsigned short scope_id)
{
    *(unsigned short *)&symbol->unknown_0c[4] = scope_id;
}

/* O(1) time and space. Unlinking advances the slot, so it can update either
 * a bucket head or the preceding symbol's next link. */
static inline SdsNominalRecordCandidate **cxx_symbol_hash_next_slot(SdsNominalRecordCandidate *symbol)
{
    return (SdsNominalRecordCandidate **)symbol->unknown_20;
}

/* O(1) time and space. 0042c318 assigns this ID and passes it to gensym.
 * It is the label word for records that carry a generated symbol. */
static inline unsigned int *nominal_record_label_slot(SdsNominalRecordCandidate *symbol)
{
    return (unsigned int *)symbol->unknown_0c;
}

#endif
