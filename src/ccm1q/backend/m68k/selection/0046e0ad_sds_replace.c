/* 0046e0ad sds_replace (BINARY_PREFIX: strings replace - ...; repsub_* are its inlined helpers; C identifier sds_replace (replace is a header identifier)) */
#include "output_bindings.h"
char *__cdecl ccm_expand_template(char *,int,int) __asm__("FUN_0046e0ad");

/* This is the complete function containing interior block 46e920.
   Only the observed nine temporary-use bytes are initialized; all strings,
   globals, original diagnostics and recursive side effects are preserved. */
char *__cdecl ccm_expand_template(char *text,int target_region,int skip_quoted_text)
{
    char *cursor=text;
    char *fragment;
    char *fragment_start;
    char *internal_name=0;
    char *closing_percent;
    char *saved_diagnostic;
    char *symbol_name;
    char *register_name;
    ccm1q_source_symbol_candidate *symbol;
    SdsFunctionDescriptorCandidate *descriptor;
    ccm1q_node_candidate *node;
    ccm1q_type_header_candidate *header;
    ccm1q_u32 internal_name_length=0;
    ccm1q_u32 narrow_float_word;
    ccm1q_i32 constant_bits;
    ccm1q_i32 float_part_first,float_part_second;
    ccm1q_i32 displacement;
    ccm1q_u8 temporary_seen[12];
    char left_seen=0,right_seen=0,fragment_seen;
    char count_text[12];
    int region_count=0,brace_depth=0;
    int character,directive,modifier,quote,index;
    int signed_constant,requested_count;
    int i;

    for(i=0;i<9;++i) temporary_seen[i]=0;
    if(!cursor) {
        if(ccm_current_rule->node_opcode_05==10) {
            register_name=ccm_register_text(ccm_current_rule->opcode_aux_06);
            ccm_copy_text(ccm_output_cursor,register_name);
            ccm_output_cursor+=ccm_text_length(register_name);
        } else ccm_missing_template_diagnostic(ccm_error_missing_template,(int)ccm_current_rule);
        goto terminate_output;
    }
    for(;;) {
        if(!*cursor) goto terminate_output;
        while((*cursor=='`'||*cursor=='\'') && skip_quoted_text) {
            quote=*cursor++;
            while(*cursor) { character=*cursor++; if(character==quote) break; }
        }
        if(region_count<target_region && *cursor!='{' && *cursor!='}') {
            ++cursor;
            continue;
        }
        character=*cursor++;
        if(character=='$') {
            directive=*cursor++;
            switch(directive) {
            case '%': case '0': case '~':
                node=ccm_current_node;
                header=&node->type_00;
                if(node->opcode_0a==8) {
                    if(ccm_header_is_integer(header)||ccm_header_is_second_integer(header)) {
                        if(directive=='~') constant_bits=ccm_lowest_set_bit(~(int)node->value_or_left_1c);
                        else if(directive=='%') constant_bits=ccm_lowest_set_bit((int)node->value_or_left_1c);
                        else if(cursor[0]==':'&&cursor[1]=='s') {
                            cursor+=2;
                            constant_bits=(ccm1q_i32)ccm_adjust_constant_bits((int)node->value_or_left_1c,(_BYTE *)header);
                        } else constant_bits=(ccm1q_i32)node->value_or_left_1c;
                        modifier=0;
                        if(*cursor==':') {
                            modifier=cursor[1];
                            if(modifier=='b'||modifier=='B'||modifier=='w') cursor+=2;
                        }
                        if(modifier=='B') {
                            ccm_emit_constant_part((ccm1q_u32)constant_bits>>24);
                            ccm_emit_constant_part(((ccm1q_u32)constant_bits>>16)&255u);
                        } else if(modifier!='b') {
                            if(modifier=='w') {
                                if(node->flags_08&8u) ccm_template_error(ccm_error_wide_constant);
                                ccm_emit_constant_part((ccm1q_u32)constant_bits>>16);
                                ccm_emit_constant_part((ccm1q_u16)constant_bits);
                            } else {
                                signed_constant=!(header->kind_qualifiers_00&0x20u)&&ccm_header_is_integer(header);
                                if(node->flags_08&8u) {
                                    *ccm_output_cursor++='%';
                                    if(!ccm_constant_policy &&
                                       ((!signed_constant&&!constant_bits)||(signed_constant&&constant_bits<=0))) {
                                        ccm_copy_text(ccm_output_cursor,ccm_constant_adjust_text);
                                        ccm_output_cursor+=ccm_text_length(ccm_output_cursor);
                                        ccm_adjusted_negative_constant=1;
                                    }
                                    if(!signed_constant||constant_bits>=0) *ccm_output_cursor++='+';
                                }
                                ccm_format_integer(ccm_output_cursor,(ccm1q_u32)constant_bits,signed_constant);
                                ccm_output_cursor+=ccm_text_length(ccm_output_cursor);
                            }
                            continue;
                        }
                        if(node->flags_08&8u) ccm_template_error(ccm_error_byte_constant);
                        ccm_emit_constant_part(((ccm1q_u32)constant_bits>>8)&255u);
                        ccm_emit_constant_part((ccm1q_u8)constant_bits);
                    } else if(ccm_header_is_floating(header)) {
                        if(*cursor==':') {
                            ++cursor;
                            if(ccm_type_widths[header->kind_qualifiers_00&15u]==8) {
                                float_part_first=(ccm1q_i32)node->value_or_left_1c;
                                float_part_second=(ccm1q_i32)node->high_or_right_20;
                            } else {
                                ccm_narrow_float_encoding((int)&narrow_float_word,(int)&node->value_or_left_1c);
                                float_part_first=(ccm1q_i32)narrow_float_word;
                                float_part_second=0;
                            }
                            character=*cursor++;
                            if(character=='0') ccm_format_integer(ccm_output_cursor,(ccm1q_u32)float_part_first,0);
                            else if(character=='1') ccm_format_integer(ccm_output_cursor,(ccm1q_u32)float_part_second,0);
                            else ccm_template_error(ccm_error_float_part);
                            if(character=='0'||character=='1') ccm_output_cursor+=ccm_text_length(ccm_output_cursor);
                        } else {
                            fragment=ccm_float_operand_text((int *)&node->value_or_left_1c,ccm_current_rule->opcode_aux_06);
                            ccm_copy_text(ccm_output_cursor,fragment);
                            ccm_output_cursor+=ccm_text_length(ccm_output_cursor);
                        }
                    } else ccm_opcode_diagnostic(ccm_error_constant_opcode,(signed char)node->opcode_0a);
                } else if(node->opcode_0a==12||node->opcode_0a==13) {
                    *ccm_output_cursor++='_';
                    symbol_name=(char *)ccm_symbol_text((int)node->value_or_left_1c);
                    ccm_copy_text(ccm_output_cursor,symbol_name);
                    ccm_output_cursor+=ccm_text_length(ccm_output_cursor);
                    if((ccm1q_i32)node->high_or_right_20>0) *ccm_output_cursor++='+';
                    if(node->high_or_right_20) {
                        ccm_format_integer(ccm_output_cursor,node->high_or_right_20,1);
                        ccm_output_cursor+=ccm_text_length(ccm_output_cursor);
                    }
                } else ccm_opcode_diagnostic(ccm_error_constant_opcode,(signed char)node->opcode_0a);
                continue;
            case '(':
                *ccm_output_cursor++='$';*ccm_output_cursor++='(';continue;
            case ')':
                *ccm_output_cursor++='$';*ccm_output_cursor++=')';continue;
            case '1':case '2':case '3':case '4':case '5':case '6':case '7':case '8':case '9':
                index=directive-'1';
                fragment_seen=(char)temporary_seen[index];temporary_seen[index]=1;
                if(index>=ccm_temporary_count) ccm_template_diagnostic(ccm_error_temporary,(int)text);
                fragment=(char *)ccm_selected_temporaries[index]->template_10;
                if(!fragment) fragment=ccm_register_text(ccm_selected_temporaries[index]->opcode_aux_06);
                goto expand_operand;
            case 'C':
                if(ccm_drop_left_fragment) { ccm_strip_operand_fragments(ccm_left_operand);cursor=(char *)ccm_skip_fragment((_BYTE *)cursor,'Z'); }
                continue;
            case 'E':
                ccm_raw_template_message(cursor);cursor=ccm_find_character(cursor,0);continue;
            case 'I':
                if(ccm_special_temporary_selected) cursor=(char *)ccm_skip_fragment((_BYTE *)cursor,'Z');
                continue;
            case 'J':
                if(*cursor<'0'||*cursor>'9') ccm_template_error(ccm_error_stack_directive);
                requested_count=ccm_internal_object_unit*(*cursor++-'0');
                if(!requested_count) continue;
                if(ccm_internal_stack_adjustment) {
                    ccm_format_integer(count_text,(ccm1q_u32)requested_count,0);
                    ccm_print_buffer(ccm_output_cursor,ccm_stack_format,count_text);
                    ccm_output_cursor=ccm_find_character(ccm_output_cursor,0);
                }
                if(!internal_name) ccm_template_error(ccm_error_missing_internal_name);
                saved_diagnostic=ccm_save_diagnostic_text(&ccm_diagnostic_text);
                ccm_copy_text_count(&ccm_diagnostic_text,internal_name+1,internal_name_length-1);
                ccm_diagnostic_text_prebyte[internal_name_length]=0;
                symbol=(ccm1q_source_symbol_candidate *)ccm_find_internal_symbol(16);
                if(symbol) {
                    if(ccm_derivation_kind(&symbol->type_18)==2) {
                        if(symbol->record_class_14==1) {
                            if(((ccm1q_u8 *)&symbol->flags_08)[0]&0x20u)
                                ccm_template_diagnostic(ccm_error_internal_symbol,(int)&ccm_diagnostic_text);
                            symbol->flags_08|=0x200000u;
                            symbol->payload_04=(ccm1q_u32)requested_count;
                        }
                        descriptor=(SdsFunctionDescriptorCandidate *)ccm_function_descriptor(&symbol->type_18);
                        if(!descriptor) ccm_template_error(ccm_error_descriptor);
                        ccm_set_descriptor_count(descriptor,requested_count,&ccm_diagnostic_text,1);
                    } else if(symbol->record_class_14!=1 ||
                              !(((ccm1q_u8 *)&symbol->flags_08)[2]&0x20u) ||
                              symbol->payload_04!=(ccm1q_u32)requested_count)
                        ccm_template_diagnostic(ccm_error_internal_symbol,(int)&ccm_diagnostic_text);
                } else {
                    ccm_create_internal_symbol((int *)&symbol,&ccm_diagnostic_text,1,1);
                    symbol->flags_08|=0x200000u;
                    symbol->scope_id_10=0;
                    symbol->payload_04=(ccm1q_u32)requested_count;
                    ccm_install_internal_symbol((int)symbol,1);
                }
                ccm_restore_diagnostic_text(&ccm_diagnostic_text,saved_diagnostic);
                continue;
            case 'K':
                ccm_template_error(ccm_error_directive_K);continue;
            case 'L':requested_count=ccm_object_size(&ccm_right_header);goto format_size;
            case 'O':requested_count=(ccm1q_u8)(ccm_header_mode_word(&ccm_right_header)>>16);goto format_size;
            case 'P':requested_count=(ccm1q_u8)(ccm_header_mode_word(&ccm_left_header)>>16);goto format_size;
            case 'R':requested_count=ccm_object_size(&ccm_left_header);
format_size:
                ccm_format_integer(ccm_output_cursor,(ccm1q_u32)requested_count,0);
                ccm_output_cursor+=ccm_text_length(ccm_output_cursor);continue;
            case 'N':
                if(internal_name) ccm_template_error(ccm_error_duplicate_name);
                internal_name=cursor;cursor=(char *)ccm_skip_fragment((_BYTE *)cursor,0);
                internal_name_length=(ccm1q_u32)(cursor-internal_name);
                ccm_copy_text_count(ccm_output_cursor,internal_name,internal_name_length);
                ccm_output_cursor+=internal_name_length;continue;
            case 'Z':continue;
            case 'g':index=0;goto internal_name_id;
            case 'G':index=1;goto internal_name_id;
            case 'h':index=2;goto internal_name_id;
            case 'H':index=3;
internal_name_id:
                *ccm_output_cursor++='_';
                if(!ccm_internal_name_ids[index]) ccm_internal_name_ids[index]=ccm_new_internal_name_id();
                symbol_name=(char *)ccm_internal_name_text((unsigned int)ccm_internal_name_ids[index]);
                ccm_copy_text(ccm_output_cursor,symbol_name);
                ccm_output_cursor+=ccm_text_length(ccm_output_cursor);continue;
            case 'm':
                ccm_format_integer(ccm_output_cursor,(ccm1q_u32)ccm_mode_value,0);
                ccm_output_cursor+=ccm_text_length(ccm_output_cursor);continue;
            case 'l':
                fragment=ccm_left_operand;fragment_seen=left_seen;left_seen=1;goto operand_strip;
            case 'r':
                fragment=ccm_right_operand;fragment_seen=right_seen;right_seen=1;
operand_strip:
                if(cursor[0]==':'&&cursor[1]=='z') { cursor+=2;ccm_strip_operand_fragments(fragment); }
                goto expand_operand;
            case 'c':fragment=(char *)ccm_condition_text;goto clobber_operand;
            case 'x':fragment=(char *)ccm_fragment_x;goto clobber_operand;
            case 'y':fragment=(char *)ccm_fragment_y;goto clobber_operand;
            case 'z':fragment=(char *)ccm_fragment_z;
clobber_operand:
                fragment_seen=1;
                if(cursor[0]==':'&&cursor[1]=='z') {
                    cursor+=2;ccm_committed_usage_mask|=ccm_call_clobber_mask;ccm_note_call_clobbers();
                }
expand_operand:
                modifier=0;
                if(*cursor==':' && (modifier=(ccm1q_u8)ccm_digit_values[(ccm1q_u8)cursor[1]])<=9) {
                    if((ccm_find_character(fragment,'`')||ccm_find_character(fragment,'\'')) && modifier)
                        ccm_template_diagnostic(ccm_error_quoted_operand,(int)text);
                    cursor+=2;
                } else modifier=0;
                fragment_start=ccm_output_cursor;
                ccm_expand_template(fragment,modifier,fragment_seen);
                if(cursor[0]==':'&&cursor[1]=='x') {
                    cursor+=2;displacement=0;
                    while((modifier=(ccm1q_u8)ccm_digit_values[(ccm1q_u8)*cursor])<16) {
                        /* Preserve Win32 two's-complement accumulation. */
                        displacement=(ccm1q_i32)((ccm1q_u32)displacement*16u+(ccm1q_u32)modifier);
                        ++cursor;
                    }
                    if(displacement) ccm_edit_displacement((unsigned int)displacement,fragment_start,&ccm_output_cursor,(unsigned int)&ccm_condition_text);
                    if(*cursor==';') ++cursor;
                    else if(*cursor=='%') {
                        closing_percent=ccm_find_character(++cursor,'%');
                        if(!closing_percent) ccm_template_diagnostic(ccm_error_address_fragment,(int)text);
                        ccm_edit_address_fragment(cursor,(int)(closing_percent-cursor),fragment_start,
                            (unsigned int *)&ccm_output_cursor,(unsigned int)&ccm_condition_text);
                        cursor=closing_percent+1;
                    }
                }
                continue;
            default:
                ccm_template_diagnostic(ccm_error_directive,(int)text);continue;
            }
        }
        if(character=='{') {
            if(target_region<1) goto copy_literal;
            if(brace_depth++) { if(region_count>=target_region) goto copy_literal; }
            else ++region_count;
            continue;
        }
        if(character=='}' && target_region>=1) {
            if(--brace_depth) { if(region_count>=target_region) goto copy_literal; }
            else if(region_count==target_region) goto terminate_output;
            continue;
        }
copy_literal:
        /* PE32 flat address compare against DAT4bd120-1; do not load that cell. */
        if(CCM_OUTPUT_LIMIT_ADDRESS <= (ccm1q_u32)(void *)ccm_output_cursor)
            ccm_template_diagnostic(ccm_error_output_overflow,(int)text);
        *ccm_output_cursor++=cursor[-1];
    }
terminate_output:
    *ccm_output_cursor=0;
    return ccm_output_cursor;
}
