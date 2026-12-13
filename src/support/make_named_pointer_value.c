#include "compiler_abi.h"

extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *symbol_out, char *name, char symbol_class, int hash_it);
extern char listing_open;
extern int __cdecl listing_note_label(char *label, int is_definition);
extern int __cdecl make_symbol_value(int symbol, int reference_type, int reference_offset);
extern void __cdecl copy_words48(unsigned int *destination, const unsigned int *source);
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source);
void __cdecl make_named_pointer_value(SdsExpression *destination, char *name);

void __cdecl make_named_pointer_value(SdsExpression *destination, char *name)
{
    unsigned int symbol_address;
    ccm_create_internal_symbol(&symbol_address, name, 1, 1);
    if (listing_open)
        listing_note_label(name, 0);

    SdsTypeHeader type = {
        .kind_qualifiers = 0,
        .derivation_count = 1,
        .derivation_index = -4,
        .derivation_table = NULL,
    };
    SdsExpression *value = (SdsExpression *)make_symbol_value(symbol_address, (int)&type, 0);
    copy_words48((unsigned int *)destination, (const unsigned int *)value);

    SdsSymbol *symbol = (SdsSymbol *)symbol_address;
    type.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
    copy_words8((unsigned int *)&symbol->type_header, (const unsigned int *)&type);
}
