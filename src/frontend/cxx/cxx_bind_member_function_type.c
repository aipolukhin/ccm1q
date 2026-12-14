/* Turn a function typedef declared in class scope into a member
 * function type with a new parameter scope and an implicit this argument. */
#include "compiler_abi.h"
#include "symbol_lookup.h"
#include "type_queries.h"
#include "record_copy.h"
#include "frontend_scope.h"
#include "symbol_kinds.h"

unsigned int ccm_function_descriptor(SdsTypeHeader *);
int push_numbered_scope(void);
SdsSymbol **next_parameter_record(SdsSymbol **, SdsSymbol **);
extern char implicit_this_name[];
extern char copied_parameter_name[];
void cxx_bind_member_function_type(SdsTypeHeader *type, SdsSymbol *owner)
{
    SdsSymbol *parameter = (SdsSymbol *)ccm_function_descriptor(type);
    SdsSymbol *scope_start;
    SdsSymbol *new_parameter;
    push_numbered_scope();
    scope_start = ccm_create_internal_symbol(0, SDS_SYMBOL_FORMAL_LIST, 0);
    __builtin_memcpy(&scope_start->payload, &parameter->payload, sizeof(unsigned int));

    new_parameter = ccm_create_internal_symbol(implicit_this_name, SDS_SYMBOL_FRAME_OBJECT, 0);
    new_parameter->flags |= 0x200u;
    SdsTypeHeader member_type;
    make_tagged_type(&member_type, owner);
    member_type.derivation_count = 1;
    member_type.derivation_index = -5;
    copy_type_header(&new_parameter->type_header, &member_type);

    while ((*next_parameter_record(&parameter, &parameter))->record_class != SDS_SYMBOL_FORMAL_END) {
        new_parameter = ccm_create_internal_symbol(copied_parameter_name, SDS_SYMBOL_FRAME_OBJECT, 0);
        new_parameter->flags = parameter->flags;
        copy_type_header(&new_parameter->type_header, &parameter->type_header);
    }
    new_parameter = ccm_create_internal_symbol(0, SDS_SYMBOL_FORMAL_END, 0);
    advance_counter();
    copy_type_derivations(type, &member_type, 0);
    set_derivation_at(&member_type, 0, 2, (int)scope_start);
    copy_type_header((unsigned int *)type, &member_type);
}
