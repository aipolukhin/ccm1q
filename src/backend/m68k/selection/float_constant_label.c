/* Intern a floating constant in the pool for its storage width. */
#include "compiler_abi.h"

typedef struct SdsFloatConstantEntry {
    struct SdsFloatConstantEntry *next;
    unsigned int encoding[2];
    SdsSymbol *label;
} SdsFloatConstantEntry;

_Static_assert(sizeof(SdsFloatConstantEntry) == 16 &&
    __builtin_offsetof(SdsFloatConstantEntry, encoding) == 4 &&
    __builtin_offsetof(SdsFloatConstantEntry, label) == 12,
    "floating literal pool entry layout");

extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern SdsFloatConstantEntry *float_constants_4;
extern SdsFloatConstantEntry *float_constants_8;
extern int __cdecl ccm_compare_fp(const unsigned int *left, const unsigned int *right);
extern unsigned int *__cdecl allocate_block16(unsigned int *slot);
extern int __cdecl type_alignment(SdsTypeHeader *type_header);
extern int __cdecl emit_aligned_label(int section, int alignment);
extern void __cdecl emit_float_constant(int section, unsigned int *words, int width);
int __cdecl float_constant_label(SdsTypeHeader *constant_type, unsigned int *words);

/* O(n) time for a pool of n entries and O(1) additional space. */
int __cdecl float_constant_label(SdsTypeHeader *constant_type, unsigned int *words)
{
    enum { CONSTANT_SECTION = 4 };
    int constant_size = backend_type_size_bytes(constant_type);
    SdsFloatConstantEntry **link = constant_size == 4 ? &float_constants_4 : &float_constants_8;
    for (; *link; link = &(*link)->next)
    {
        int ordering = ccm_compare_fp((*link)->encoding, words);
        if (!ordering)
            return (int)(*link)->label;
        if (ordering != -1)
            break;
    }

    SdsFloatConstantEntry *successor = *link;
    unsigned int entry_address;
    allocate_block16(&entry_address);
    SdsFloatConstantEntry *entry = (SdsFloatConstantEntry *)entry_address;
    entry->next = successor;
    unsigned int low_word = words[1];
    entry->encoding[0] = words[0];
    entry->encoding[1] = low_word;
    entry->label = (SdsSymbol *)emit_aligned_label(CONSTANT_SECTION, type_alignment(constant_type));
    entry->label->flags |= 1u;
    emit_float_constant(CONSTANT_SECTION, words, constant_size);
    *link = entry;
    return (int)entry->label;
}
