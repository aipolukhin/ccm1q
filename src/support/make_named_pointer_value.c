#include "compiler_abi.h"
#include "symbol_kinds.h"
#include "symbol_lookup.h"
#include "expression_operands.h"
#include "record_copy.h"

extern char listing_open;
int listing_note_label(char *label, int is_definition);
void make_named_pointer_value(SdsExpression *destination, char *name)
{
    SdsSymbol *symbol = ccm_create_internal_symbol(name, SDS_SYMBOL_EXTERNAL_DECLARATION, 1);
    if (listing_open)
        listing_note_label(name, 0);

    SdsTypeHeader type = {
        .kind_qualifiers = 0,
        .derivation_count = 1,
        .derivation_index = -4,
        .derivation_table = NULL,
    };
    SdsExpression *value = make_symbol_value(symbol, &type, 0);
    copy_expression_record((unsigned int *)destination, (const unsigned int *)value);

    type.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
    copy_type_header(&symbol->type_header, &type);
}
