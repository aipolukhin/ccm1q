/* Turn a function typedef declared in class scope into a member
 * function type with a new parameter scope and an implicit this argument. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *);
extern int push_numbered_scope(void);
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *, char *, char, int);
extern int __cdecl make_tagged_type(int, int);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **, SdsSymbol **);
extern void __stdcall advance_counter(void);
extern void *__cdecl copy_type_derivations(SdsTypeHeader *, int, int);
extern int __cdecl set_derivation_at(int, int, int, int);
extern char implicit_this_name[];
extern char copied_parameter_name[];
void __cdecl cxx_bind_member_function_type(SdsTypeHeader *type, SdsSymbol *owner);

void __cdecl cxx_bind_member_function_type(SdsTypeHeader *type, SdsSymbol *owner)
{
    SdsSymbol *parameter = (SdsSymbol *)ccm_function_descriptor(type);
    SdsSymbol *scope_start;
    SdsSymbol *new_parameter;
    push_numbered_scope();
    ccm_create_internal_symbol((unsigned int *)&scope_start, 0, SDS_SYMBOL_FORMAL_LIST, 0);
    __builtin_memcpy(&scope_start->payload, &parameter->payload, sizeof(unsigned int));

    ccm_create_internal_symbol((unsigned int *)&new_parameter, implicit_this_name, SDS_SYMBOL_FRAME_OBJECT, 0);
    new_parameter->flags |= 0x200u;
    SdsTypeHeader member_type;
    make_tagged_type((int)&member_type, (int)owner);
    member_type.derivation_count = 1;
    member_type.derivation_index = -5;
    copy_words8((unsigned int *)&new_parameter->type_header, (unsigned int *)&member_type);

    while ((*next_parameter_record(&parameter, &parameter))->record_class != SDS_SYMBOL_FORMAL_END) {
        ccm_create_internal_symbol((unsigned int *)&new_parameter, copied_parameter_name, SDS_SYMBOL_FRAME_OBJECT, 0);
        new_parameter->flags = parameter->flags;
        copy_words8((unsigned int *)&new_parameter->type_header, (unsigned int *)&parameter->type_header);
    }
    ccm_create_internal_symbol((unsigned int *)&new_parameter, 0, SDS_SYMBOL_FORMAL_END, 0);
    advance_counter();
    copy_type_derivations(type, (int)&member_type, 0);
    set_derivation_at((int)&member_type, 0, 2, (int)scope_start);
    copy_words8((unsigned int *)type, (unsigned int *)&member_type);
}
