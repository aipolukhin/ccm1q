/* 0046ddc0. Expand a matched backend rule and reserve its temporaries. Selector 9 can reuse the
 * tracked special temporary. */
#include "ccm1q_types.h"
extern ccm1q_u8 ccm_special_temporary_selected __asm__("DAT_004b8c48");
extern ccm1q_u8 ccm_special_temporary_mode __asm__("DAT_004bcd10");
extern ccm1q_rule_candidate ***__cdecl ccm_temporary_lists(int) __asm__("FUN_00470e45");
extern int __cdecl ccm_copy_header_words(void *,const void *) __asm__("FUN_004291da");
extern ccm1q_node_candidate *__cdecl ccm_make_slot_expression(ccm1q_u32,ccm1q_type_header_candidate *) __asm__("FUN_004553a0");
extern int __cdecl ccm_slot_type_matches(int register_id, ccm1q_node_candidate *slot_expression) __asm__("FUN_004853e1");
extern int __cdecl ccm_reserve_temporary(ccm1q_rule_candidate *,int) __asm__("FUN_004213f1");
extern int __cdecl ccm_template_error(char *) __asm__("FUN_0048e300");
extern char ccm_temporary_error_text[] __asm__("s_replace_004acdd8");
extern int __cdecl ccm_choose_temporaries(ccm1q_rule_candidate ***,ccm1q_u32,ccm1q_rule_candidate **,int) __asm__("FUN_0042122f");
extern void __cdecl ccm_invalidate_registers(ccm1q_u32) __asm__("FUN_00483cf4");
extern ccm1q_u32 ccm_register_masks[24] __asm__("DAT_004bc490");
extern ccm1q_rule_candidate *ccm_current_rule __asm__("DAT_004b8c34");
extern ccm1q_node_candidate *ccm_current_node __asm__("DAT_004b8c30");
extern char *ccm_left_operand __asm__("DAT_004b9450");
extern char *ccm_right_operand __asm__("DAT_004b9864");
extern char *ccm_output_cursor __asm__("DAT_004b9858");
extern char ccm_output_storage __asm__("DAT_004bcd20");
extern int ccm_output_state_44 __asm__("DAT_004b8c44");
extern int ccm_output_state_40 __asm__("DAT_004b8c40");
extern int ccm_output_state_3c __asm__("DAT_004b8c3c");
extern int ccm_internal_name_ids[] __asm__("DAT_004b8c38");
extern int ccm_temporary_count __asm__("DAT_004b985c");
extern ccm1q_rule_candidate **ccm_selected_temporaries __asm__("DAT_004b9860");
extern char *__cdecl ccm_expand_template(char *,int,int) __asm__("FUN_0046e0ad");
extern int __cdecl ccm_bind_special_temporary(ccm1q_u32,ccm1q_type_header_candidate *) __asm__("FUN_004842ba");
extern ccm1q_u32 ccm_busy_register_mask __asm__("DAT_004bdc48");
ccm1q_u32 __cdecl ccm_expand_rule(ccm1q_rule_candidate *,ccm1q_node_candidate *,ccm1q_u32,char *,char *) __asm__("FUN_0046ddc0");

/* These are the original bounded local capacities (9 choices, 12 bytes).
   The special path and all helper/global effects remain in their original order. */
ccm1q_u32 __cdecl ccm_expand_rule(ccm1q_rule_candidate *record,
    ccm1q_node_candidate *node,ccm1q_u32 excluded_mask,char *left,char *right)
{
    ccm1q_rule_candidate ***slot_lists;
    ccm1q_rule_candidate **candidates;
    ccm1q_rule_candidate *choices[9];
    ccm1q_u8 saved_busy[12];
    ccm1q_type_header_candidate slot_header;
    ccm1q_node_candidate *slot_expression;
    ccm1q_rule_candidate *rule;
    ccm1q_u32 selected_mask;
    int count=0;

    ccm_special_temporary_selected=0;
    ccm_special_temporary_mode=0;
    if(record->temporary_selector_07 && record->temporary_selector_07!=255 && record->node_opcode_05!=10) {
        slot_lists=ccm_temporary_lists(record->temporary_selector_07);
        if(ccm_special_temporary_mode) {
            ccm_copy_header_words(&slot_header,node);
            slot_expression=ccm_make_slot_expression(
                ((ccm1q_node_candidate *)node->high_or_right_20)->value_or_left_1c,&slot_header);
            for(candidates=*slot_lists;*candidates &&
                !ccm_slot_type_matches((*candidates)->opcode_aux_06,slot_expression);++candidates) { }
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
                ccm_invalidate_registers(ccm_register_masks[rule->opcode_aux_06]);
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
    ccm_expand_template((char *)record->template_10,0,0);
    if(ccm_special_temporary_mode) {
        if(!ccm_special_temporary_selected)
            ccm_bind_special_temporary(choices[0]->opcode_aux_06,&slot_expression->type_00);
        ccm_special_temporary_mode=0;
        count=0;
        ccm_special_temporary_selected=0;
        ccm_busy_register_mask&=~ccm_register_masks[choices[0]->opcode_aux_06];
    }
    selected_mask=0;
    while(count) {
        rule=choices[--count];
        if(saved_busy[count]) selected_mask|=ccm_register_masks[rule->opcode_aux_06];
        else ccm_busy_register_mask&=~ccm_register_masks[rule->opcode_aux_06];
    }
    return selected_mask;
}
