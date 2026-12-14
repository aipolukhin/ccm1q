/* Bind the member type to the class selected during qualified lookup. */
#include "expression_operands.h"
#include "record_copy.h"
#include "cxx_parse_state.h"

extern SdsClassLookupState name_lookup_cache;
int cxx_bind_member_function(SdsTypeHeader *source_type, SdsTypeHeader *target_type, SdsSymbol *owner);

SdsExpression *cxx_static_member_value(SdsSymbol *member)
{
    SdsExpression *address = allocate_expression();
    SdsSymbol *owner = name_lookup_cache.scopes[name_lookup_cache.depth - 1];
    SdsExpression *value;

    address->opcode = EXPR_SYMBOL;
    cxx_bind_member_function(&member->type_header, &address->type_header, owner);
    address->symbol = member;
    address->symbol_addend = 0;

    value = allocate_expression();
    value->opcode = EXPR_INDIRECTION;
    copy_type_header(&value->type_header, &member->type_header);
    value->left_operand = address;
    return value;
}
