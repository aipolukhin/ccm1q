/* Publish the initializer as an integral constant symbol.
 * The four bytes at +4 hold the constant instead of ordinary symbol flags. */
#include "compiler_abi.h"
#include "ir_action_codes.h"
#include "symbol_kinds.h"
extern SdsSymbol *initializer_symbol;
extern int initializer_offset;
extern int cxx_explicit_scope;
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *);
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *, char *, char, int);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl types_assignable(unsigned int *, unsigned int *, int);
extern SdsAction *__cdecl find_last_block_action_of_kind(int);

int __cdecl cxx_record_const_value(SdsTypeHeader *type, unsigned int value);

int __cdecl cxx_record_const_value(SdsTypeHeader *type, unsigned int value)
{
    SdsSymbol *symbol = initializer_symbol;
    if (!ccm_header_is_integer(&symbol->type_header))
        return 0;
    if (symbol->record_class == SDS_SYMBOL_FRAME_OBJECT || (!(symbol->flags & 1u) && cxx_explicit_scope)) {
        SdsSymbol *constant;
        ccm_create_internal_symbol((unsigned int *)&constant, symbol->name, SDS_SYMBOL_INTEGRAL_CONSTANT, 1);
        copy_words8((unsigned int *)&constant->type_header, (unsigned int *)type);
        __builtin_memcpy(&constant->payload, &value, sizeof(value));
        if (constant->record_class != SDS_SYMBOL_FRAME_OBJECT)
            return 0;
        initializer_symbol->flags |= 8u;
        return 1;
    }
    if ((symbol->flags & 1u) && !initializer_offset &&
        types_assignable((unsigned int *)type, (unsigned int *)&symbol->type_header, 1)) {
        symbol = initializer_symbol;
        symbol->record_class = SDS_SYMBOL_INTEGRAL_CONSTANT;
        __builtin_memcpy(&symbol->payload, &value, sizeof(value));
        SdsAction *action = find_last_block_action_of_kind(17);
        if (action)
            action->kind = SDS_ACTION_NO_OP;
        return 1;
    }
    return 0;
}
