/* Find an owner with a matching expression in the identity bucket, or create one when
 * the flags permit. */
#include "ccm1q_types.h"
#include "compiler_operators.h"
extern ccm1q_u32 __cdecl ccm_expression_identity(ccm1q_expression_view *);
extern ccm1q_scope_owner_view *__cdecl ccm_identity_bucket(ccm1q_u32);
extern int __cdecl ccm_same_expression(ccm1q_expression_view *,ccm1q_expression_view *);
extern ccm1q_scope_owner_view **__cdecl ccm_allocate_owner(ccm1q_scope_owner_view **);
extern ccm1q_u32 __cdecl ccm_assign_owner_ordinal(ccm1q_scope_owner_view *);
extern int __cdecl ccm_release_pool_bytes(void *,void *);
extern ccm1q_u32 __cdecl ccm_assign_owner_membership(ccm1q_scope_owner_view *);
extern int __cdecl ccm_owner_error(char *);
extern ccm1q_u32 __cdecl ccm_header_grouping_key(ccm1q_type_header_view *);
extern int __cdecl ccm_copy_header_words(void *,const void *);
extern void __cdecl ccm_header_base_step(ccm1q_type_header_view *,ccm1q_type_header_view *);
extern int __cdecl ccm_header_class(ccm1q_type_header_view *);
extern int __cdecl ccm_source_lookup(void *,int,int);
extern ccm1q_expression_view *__cdecl ccm_copy_expression(ccm1q_expression_view *);
extern ccm1q_u32 __cdecl ccm_insert_identity_owner(ccm1q_scope_owner_view *,ccm1q_u32);
extern void *ccm_owner_pool;
extern char ccm_missing_owner_source[];
extern char ccm_bad_owner_expression[];
ccm1q_scope_owner_view *__cdecl ccm_get_expression_owner(ccm1q_expression_view *,ccm1q_i8,void *);

/* Names refer only to the local physical contract. Polymorphic slots are
   opaque; this code does not claim a universal SourceRecord interpretation. */
ccm1q_scope_owner_view *__cdecl ccm_get_expression_owner(
    ccm1q_expression_view *expression,ccm1q_i8 flags,void *source_record)
{
    ccm1q_u32 identity;
    ccm1q_scope_owner_view *owner;
    ccm1q_symbol_view *source_view;
    ccm1q_type_header_view stripped_header;
    int flags_match;

    identity=ccm_expression_identity(expression);
    for(owner=ccm_identity_bucket(identity);owner;owner=owner->identity_next) {
        /* Original MOVSX extends both flags bytes before AND/comparison. */
        flags_match=!owner->binding_flags || !flags ||
            (flags & (ccm1q_i8)owner->binding_flags)==flags;
        if(flags_match && owner->expression_identity==identity &&
           ccm_same_expression(expression,owner->promotion_expression))
            break;
    }
    if(owner) return owner;

    ccm_allocate_owner(&owner);
    owner->ordinal=ccm_assign_owner_ordinal(owner);
    if(owner->ordinal==0xffffffffu) {
        ccm_release_pool_bytes(ccm_owner_pool,owner);
        return 0;
    }
    if(flags & 4) owner->membership=ccm_assign_owner_membership(owner);
    else owner->membership=0xffffffffu;
    owner->promotion_expression=expression;
    owner->binding_flags=(ccm1q_u8)flags;
    owner->expression_identity=identity;
    owner->source_analysis_or_payload=source_record;
    owner->event_index=0xffffffffu;
    owner->selected_register=-1;
    owner->first_binding=0;
    owner->second_binding=0;
    owner->reserved_owner_state=0;
    owner->reserved_binding_state=0;
    owner->related_records=0;

    if(flags & 4) {
        owner->binding_flags|=2u;
        if(owner->promotion_expression->opcode==EXPR_VARIABLE) {
            if(!source_record) ccm_owner_error(ccm_missing_owner_source);
            source_view=(ccm1q_symbol_view *)source_record;
            /* Preserve the original byte+9 access, not a widened flags read. */
            if(((ccm1q_u8 *)source_record)[9] & 2u) {
                owner->binding_flags|=1u;
                owner->guarded_source_value=source_view->payload;
            }
            if(ccm_source_lookup(source_record,0,1)) {
                owner->guarded_alias_class=0;
                owner->register_set_or_grouping_key=ccm_header_grouping_key(&source_view->type_header);
            } else {
                /* All eight copied bytes are preserved; no zero-filled header. */
                ccm_copy_header_words(&stripped_header,&source_view->type_header);
                while(ccm_header_class(&stripped_header)==31)
                    ccm_header_base_step(&stripped_header,&stripped_header);
                owner->guarded_alias_class=(ccm1q_u32)ccm_header_class(&stripped_header);
                owner->register_set_or_grouping_key=0;
            }
        } else ccm_owner_error(ccm_bad_owner_expression);
    } else {
        owner->register_set_or_grouping_key=ccm_header_grouping_key(&expression->type_header);
        owner->guarded_alias_class=0;
        owner->promotion_expression=ccm_copy_expression(expression);
    }
    ccm_insert_identity_owner(owner,identity);
    return owner;
}
