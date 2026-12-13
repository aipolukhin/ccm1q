/* Builds the initializer assignment, appends temporary cleanup and queues the expression on the original initialization list. The native EAX value is discarded. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "compiler_operators.h"
extern unsigned int initializer_offset;
extern SdsExpression *__cdecl make_symbol_value(SdsDerivationEntry *, SdsTypeHeader *, int);
extern SdsSymbol *initializer_symbol;
extern SdsExpression *__cdecl make_address_of_function(int);
extern ccm1q_expression_view *__cdecl cxx_make_offset_argument_pair(SdsExpression *first, unsigned int byte_offset, SdsTypeHeader *offset_type);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
extern SdsExpression *__cdecl cxx_destroy_temporaries(SdsExpression **expression_slot, int preserve_value);
extern int cxx_temporaries_pending;
extern int initializer_has_code;
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *symbol, SdsNameListBlock **head);
extern SdsNameListBlock *initializer_pending_count;
extern void __cdecl redirect_static_initializer_actions(int action_kind);
extern int initializer_space_kind;
extern SdsNameListBlock *cxx_static_constructor_list;
extern int initializer_not_file_scope;

void __cdecl cxx_queue_static_initialization(SdsTypeHeader *initializer_type, SdsExpression *initializer_value);

void __cdecl cxx_queue_static_initialization(
    SdsTypeHeader *initializer_type, SdsExpression *initializer_value)
{
    SdsDerivationEntry *symbol = (SdsDerivationEntry *)initializer_symbol;
    SdsExpression *destination;
    if (initializer_offset) {
        unsigned int byte_offset = initializer_offset;
        SdsExpression *base = make_symbol_value(symbol, initializer_type, 0);
        SdsExpression *base_address = make_address_of_function((int)base);
        SdsExpression *member_address = (SdsExpression *)
            cxx_make_offset_argument_pair(base_address, byte_offset, initializer_type);
        destination = make_indirection(member_address);
    } else {
        destination = make_symbol_value(symbol, initializer_type, 0);
    }
    SdsExpression *assignment = make_assignment(EXPR_ASSIGN, destination, initializer_value);
    if (cxx_temporaries_pending)
        cxx_destroy_temporaries(&assignment, 0);

    /* The two initialization lists use different action kinds. */
    if (initializer_not_file_scope) {
        initializer_has_code = 1;
        append_symbol_to_block_list((SdsSymbol *)assignment, &initializer_pending_count);
        if (initializer_space_kind == 4)
            redirect_static_initializer_actions(16);
    } else {
        if (initializer_space_kind == 4)
            redirect_static_initializer_actions(17);
        append_symbol_to_block_list((SdsSymbol *)assignment, &cxx_static_constructor_list);
    }
}
