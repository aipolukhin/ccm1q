/* Expand a matched backend rule and reserve its temporaries. Selector 9 can reuse the
 * tracked special temporary. */
#include "ccm1q_types.h"
#include "compiler_operators.h"
extern ccm1q_u8 ccm_special_temporary_selected;
extern ccm1q_u8 ccm_special_temporary_mode;
extern ccm1q_instruction_rule_view ***__cdecl ccm_temporary_lists(int);
extern int __cdecl ccm_copy_header_words(void *,const void *);
extern ccm1q_expression_view *__cdecl ccm_make_slot_expression(ccm1q_u32,ccm1q_type_header_view *);
extern int __cdecl ccm_slot_type_matches(int register_id, ccm1q_expression_view *slot_expression);
extern int __cdecl ccm_reserve_temporary(ccm1q_instruction_rule_view *,int);
extern int __cdecl ccm_template_error(char *);
extern char ccm_temporary_error_text[];
extern int __cdecl ccm_choose_temporaries(ccm1q_instruction_rule_view ***,ccm1q_u32,ccm1q_instruction_rule_view **,int);
extern void __cdecl ccm_invalidate_registers(ccm1q_u32);
extern ccm1q_u32 ccm_register_masks[24];
extern ccm1q_instruction_rule_view *ccm_current_rule;
extern ccm1q_expression_view *ccm_current_node;
extern char *ccm_left_operand;
extern char *ccm_right_operand;
extern char *ccm_output_cursor;
extern char ccm_output_storage;
extern int ccm_output_state_44;
extern int ccm_output_state_40;
extern int ccm_output_state_3c;
extern int ccm_internal_name_ids[];
extern int ccm_temporary_count;
extern ccm1q_instruction_rule_view **ccm_selected_temporaries;
extern char *__cdecl ccm_expand_template(char *,int,int);
extern int __cdecl ccm_bind_special_temporary(ccm1q_u32,ccm1q_type_header_view *);
extern ccm1q_u32 ccm_busy_register_mask;
ccm1q_u32 __cdecl ccm_expand_rule(ccm1q_instruction_rule_view *,ccm1q_expression_view *,ccm1q_u32,char *,char *);

/* These are the original bounded local capacities (9 choices, 12 bytes).
   The special path and all helper/global effects remain in their original order. */
ccm1q_u32 __cdecl ccm_expand_rule(ccm1q_instruction_rule_view *record,
    ccm1q_expression_view *node,ccm1q_u32 excluded_mask,char *left,char *right)
{
    ccm1q_instruction_rule_view ***slot_lists;
    ccm1q_instruction_rule_view **candidates;
    ccm1q_instruction_rule_view *choices[9];
    ccm1q_u8 saved_busy[12];
    ccm1q_type_header_view slot_header;
    ccm1q_expression_view *slot_expression;
    ccm1q_instruction_rule_view *rule;
    ccm1q_u32 selected_mask;
    int count=0;

    ccm_special_temporary_selected=0;
    ccm_special_temporary_mode=0;
    if(record->temporary_selector && record->temporary_selector!=255 && record->node_opcode!=EXPR_REGISTER) {
        slot_lists=ccm_temporary_lists(record->temporary_selector);
        if(ccm_special_temporary_mode) {
            ccm_copy_header_words(&slot_header,node);
            slot_expression=ccm_make_slot_expression(
                ((ccm1q_expression_view *)node->high_word_or_right)->value_or_left,&slot_header);
            for(candidates=*slot_lists;*candidates &&
                !ccm_slot_type_matches((*candidates)->opcode_aux,slot_expression);++candidates) { }
            if(*candidates) {
                ccm_special_temporary_selected=1;
                choices[count]=*candidates;
                saved_busy[count++]=(ccm1q_u8)ccm_reserve_temporary(*candidates,1);
            }
        }
        if(!count) {
            if(ccm_choose_temporaries(slot_lists,excluded_mask,choices,9)==-1)
                ccm_template_error(ccm_temporary_error_text);
            while(*slot_lists++) {
                rule=choices[count];
                saved_busy[count]=(ccm1q_u8)ccm_reserve_temporary(rule,1);
                ccm_invalidate_registers(ccm_register_masks[rule->opcode_aux]);
                ++count;
            }
        }
    }
    ccm_current_rule=record;
    ccm_current_node=node;
    ccm_left_operand=left;
    ccm_right_operand=right;
    ccm_output_cursor=&ccm_output_storage;
    ccm_output_state_44=0;
    ccm_output_state_40=0;
    ccm_output_state_3c=0;
    ccm_internal_name_ids[0]=0;
    ccm_temporary_count=count;
    ccm_selected_temporaries=choices;
    ccm_expand_template((char *)record->template_text,0,0);
    if(ccm_special_temporary_mode) {
        if(!ccm_special_temporary_selected)
            ccm_bind_special_temporary(choices[0]->opcode_aux,&slot_expression->type_header);
        ccm_special_temporary_mode=0;
        count=0;
        ccm_special_temporary_selected=0;
        ccm_busy_register_mask&=~ccm_register_masks[choices[0]->opcode_aux];
    }
    selected_mask=0;
    while(count) {
        rule=choices[--count];
        if(saved_busy[count]) selected_mask|=ccm_register_masks[rule->opcode_aux];
        else ccm_busy_register_mask&=~ccm_register_masks[rule->opcode_aux];
    }
    return selected_mask;
}
