/* 0047e71d builds a value node for a newly created pointer symbol.
 * The inline kind -4 has no derivation table. The original copies the
 * inactive table word from an unwritten stack slot. */
#include "ccm1q_raw.h"

extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *symbol_out, char *name, char symbol_class, int hash_it) __asm__("FUN_004291f5");
extern char listing_open __asm__("DAT_004a26b0");
extern int __cdecl listing_note_label(char *label, int is_definition) __asm__("FUN_004199b0");
extern int __cdecl make_symbol_value(int symbol, int reference_type, int reference_offset) __asm__("FUN_0043e365");
extern void __cdecl copy_words48(unsigned int *destination, const unsigned int *source) __asm__("FUN_004291a0");
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source) __asm__("FUN_004291da");
void __cdecl make_named_pointer_value(SdsNodeCandidate *destination, char *name) __asm__("FUN_0047e71d");

void __cdecl make_named_pointer_value(SdsNodeCandidate *destination, char *name)
{
    _DWORD symbol_address;
    ccm_create_internal_symbol(&symbol_address, name, 1, 1);
    if (listing_open)
        listing_note_label(name, 0);

    SdsTypeHeaderCandidate type = {
        .kind_qualifiers = 0,
        .derivation_count = 1,
        .derivation_index = -4,
        .derivation_table = NULL,
    };
    SdsNodeCandidate *value = (SdsNodeCandidate *)make_symbol_value(symbol_address, (int)&type, 0);
    copy_words48((unsigned int *)destination, (const unsigned int *)value);

    SdsNominalRecordCandidate *symbol = (SdsNominalRecordCandidate *)symbol_address;
    type.kind_qualifiers = 4;
    copy_words8((unsigned int *)&symbol->type_header_18, (const unsigned int *)&type);
}
