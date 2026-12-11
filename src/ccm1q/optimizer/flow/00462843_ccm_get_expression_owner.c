/* 00462843. Find an owner with a matching expression in the identity bucket, or create one when
 * the flags permit. */
/* IDA 00462843. New expression owners clear both phase words at +0x40 and +0x60. Their uses are outside this
 * constructor. */
#include "ccm1q_types.h"
extern ccm1q_u32 __cdecl ccm_expression_identity(ccm1q_node_candidate *) __asm__("FUN_0043cf60");
extern ccm1q_owner_candidate *__cdecl ccm_identity_bucket(ccm1q_u32) __asm__("FUN_0043d125");
extern int __cdecl ccm_same_expression(ccm1q_node_candidate *,ccm1q_node_candidate *) __asm__("FUN_004848f7");
extern ccm1q_owner_candidate **__cdecl ccm_allocate_owner(ccm1q_owner_candidate **) __asm__("FUN_00429ceb");
extern ccm1q_u32 __cdecl ccm_assign_owner_ordinal(ccm1q_owner_candidate *) __asm__("FUN_00449664");
extern int __cdecl ccm_release_pool_bytes(void *,void *) __asm__("FUN_0048efd2");
extern ccm1q_u32 __cdecl ccm_assign_owner_membership(ccm1q_owner_candidate *) __asm__("FUN_0044971b");
extern int __cdecl ccm_owner_error(char *) __asm__("FUN_0048e300");
extern ccm1q_u32 __cdecl ccm_header_grouping_key(ccm1q_type_header_candidate *) __asm__("FUN_004342a4");
extern int __cdecl ccm_copy_header_words(void *,const void *) __asm__("FUN_004291da");
extern void __cdecl ccm_header_base_step(ccm1q_type_header_candidate *,ccm1q_type_header_candidate *) __asm__("FUN_00486a80");
extern int __cdecl ccm_header_class(ccm1q_type_header_candidate *) __asm__("FUN_00486135");
extern int __cdecl ccm_source_lookup(void *,int,int) __asm__("FUN_004045d8");
extern ccm1q_node_candidate *__cdecl ccm_copy_expression(ccm1q_node_candidate *) __asm__("FUN_00421931");
extern ccm1q_u32 __cdecl ccm_insert_identity_owner(ccm1q_owner_candidate *,ccm1q_u32) __asm__("FUN_0043d0eb");
extern void *ccm_owner_pool __asm__("DAT_004a2b50");
extern char ccm_missing_owner_source[] __asm__("s_add_object_2_004a8718");
extern char ccm_bad_owner_expression[] __asm__("s_add_object_3_004a8728");
ccm1q_owner_candidate *__cdecl ccm_get_expression_owner(ccm1q_node_candidate *,ccm1q_i8,void *) __asm__("FUN_00462843");

/* Names refer only to the local physical contract. Polymorphic slots are
   opaque; this code does not claim a universal SourceRecord interpretation. */
ccm1q_owner_candidate *__cdecl ccm_get_expression_owner(
    ccm1q_node_candidate *expression,ccm1q_i8 flags,void *source_record)
{
    ccm1q_u32 identity;
    ccm1q_owner_candidate *owner;
    ccm1q_source_symbol_candidate *source_view;
    ccm1q_type_header_candidate stripped_header;
    int flags_match;

    identity=ccm_expression_identity(expression);
    for(owner=ccm_identity_bucket(identity);owner;owner=owner->identity_next_08) {
        /* Original MOVSX extends both flags bytes before AND/comparison. */
        flags_match=!owner->binding_flags_14 || !flags ||
            (flags & (ccm1q_i8)owner->binding_flags_14)==flags;
        if(flags_match && owner->expression_identity_10==identity &&
           ccm_same_expression(expression,owner->promotion_expression_0c))
            break;
    }
    if(owner) return owner;

    ccm_allocate_owner(&owner);
    owner->ordinal_1c=ccm_assign_owner_ordinal(owner);
    if(owner->ordinal_1c==0xffffffffu) {
        ccm_release_pool_bytes(ccm_owner_pool,owner);
        return 0;
    }
    if(flags & 4) owner->membership_20=ccm_assign_owner_membership(owner);
    else owner->membership_20=0xffffffffu;
    owner->promotion_expression_0c=expression;
    owner->binding_flags_14=(ccm1q_u8)flags;
    owner->expression_identity_10=identity;
    owner->source_analysis_or_payload_24=source_record;
    owner->event_index_18=0xffffffffu;
    owner->selected_register_2c=-1;
    owner->first_binding_58=0;
    owner->second_binding_5c=0;
    owner->unknown_40=0;
    owner->unknown_60=0;
    owner->related_records_50=0;

    if(flags & 4) {
        owner->binding_flags_14|=2u;
        if(owner->promotion_expression_0c->opcode_0a==9) {
            if(!source_record) ccm_owner_error(ccm_missing_owner_source);
            source_view=(ccm1q_source_symbol_candidate *)source_record;
            /* Preserve the original byte+9 access, not a widened flags read. */
            if(((ccm1q_u8 *)source_record)[9] & 2u) {
                owner->binding_flags_14|=1u;
                owner->guarded_source_value_44=source_view->payload_04;
            }
            if(ccm_source_lookup(source_record,0,1)) {
                owner->guarded_alias_class_28=0;
                owner->register_set_or_grouping_key_48=ccm_header_grouping_key(&source_view->type_18);
            } else {
                /* All eight copied bytes are preserved; no zero-filled header. */
                ccm_copy_header_words(&stripped_header,&source_view->type_18);
                while(ccm_header_class(&stripped_header)==31)
                    ccm_header_base_step(&stripped_header,&stripped_header);
                owner->guarded_alias_class_28=(ccm1q_u32)ccm_header_class(&stripped_header);
                owner->register_set_or_grouping_key_48=0;
            }
        } else ccm_owner_error(ccm_bad_owner_expression);
    } else {
        owner->register_set_or_grouping_key_48=ccm_header_grouping_key(&expression->type_00);
        owner->guarded_alias_class_28=0;
        owner->promotion_expression_0c=ccm_copy_expression(expression);
    }
    ccm_insert_identity_owner(owner,identity);
    return owner;
}
