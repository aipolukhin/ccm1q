/* 0044146f. Intern a floating constant in the pool for its storage width. */
#include "ccm1q_raw.h"

typedef struct SdsFloatConstantEntry {
    struct SdsFloatConstantEntry *next;
    unsigned int encoding[2];
    SdsNominalRecordCandidate *label;
} SdsFloatConstantEntry;

_Static_assert(sizeof(SdsFloatConstantEntry) == 16 &&
    __builtin_offsetof(SdsFloatConstantEntry, encoding) == 4 &&
    __builtin_offsetof(SdsFloatConstantEntry, label) == 12,
    "floating literal pool entry layout");

extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern SdsFloatConstantEntry *float_constants_4 __asm__("DAT_004b85d0");
extern SdsFloatConstantEntry *float_constants_8 __asm__("DAT_004b85d4");
extern int __cdecl ccm_compare_fp(const unsigned int *left, const unsigned int *right) __asm__("FUN_0048fbc8");
extern _DWORD *__cdecl allocate_block16(_DWORD *slot) __asm__("FUN_00429b89");
extern int __cdecl type_alignment(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486713");
extern int __cdecl emit_aligned_label(int section, int alignment) __asm__("FUN_00454e71");
extern void __cdecl emit_float_constant(int section, unsigned int *words, int width) __asm__("FUN_00449c4e");
int __cdecl float_constant_label(SdsTypeHeaderCandidate *constant_type, unsigned int *words) __asm__("FUN_0044146f");

/* O(n) time for a pool of n entries and O(1) additional space. */
int __cdecl float_constant_label(SdsTypeHeaderCandidate *constant_type, unsigned int *words)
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
    _DWORD entry_address;
    allocate_block16(&entry_address);
    SdsFloatConstantEntry *entry = (SdsFloatConstantEntry *)entry_address;
    entry->next = successor;
    unsigned int low_word = words[1];
    entry->encoding[0] = words[0];
    entry->encoding[1] = low_word;
    entry->label = (SdsNominalRecordCandidate *)emit_aligned_label(CONSTANT_SECTION, type_alignment(constant_type));
    entry->label->flags_08 |= 1u;
    emit_float_constant(CONSTANT_SECTION, words, constant_size);
    *link = entry;
    return (int)entry->label;
}
