/* Create the opcode-12 member address and its opcode-19 lvalue from the active lookup owner. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "compiler_operators.h"
extern SdsClassLookupState name_lookup_cache;
extern SdsExpression **__cdecl node_allocate(SdsExpression **output);
extern int __cdecl cxx_bind_member_function(SdsTypeHeader *source_type, SdsTypeHeader *target_type, SdsSymbol *owner);
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source);
SdsExpression *__cdecl cxx_static_member_value(SdsSymbol *member);

SdsExpression *__cdecl cxx_static_member_value(SdsSymbol *member)
{
    SdsExpression *address;
    SdsExpression *slot = *node_allocate(&address);
    slot->opcode = EXPR_SYMBOL;
    /* The lookup index addresses 32-bit words from the depth header. */
    const unsigned int *scope_words = (const unsigned int *)&name_lookup_cache;
    SdsSymbol *owner = (SdsSymbol *)scope_words[name_lookup_cache.depth];
    cxx_bind_member_function(&member->type_header, &slot->type_header, owner);
    slot->value_or_left = (unsigned int)member;
    slot->high_word_or_right = 0;

    SdsExpression *value;
    slot = *node_allocate(&value);
    slot->opcode = EXPR_INDIRECTION;
    copy_words8((unsigned int *)&slot->type_header, (const unsigned int *)&member->type_header);
    slot->value_or_left = (unsigned int)address;
    return value;
}
