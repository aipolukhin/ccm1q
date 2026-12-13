#include "compiler_abi.h"
#include "options_file.h"
#include "ir_action_codes.h"
extern char frame_pointer_mode;
extern char *a6_offset_forms;
extern char *a7_offset_forms;
extern int __cdecl ccm_template_error(char *Source);
extern char str_using_fp_and_notreg_inconsistent[];
extern unsigned int register_masks[24];
extern int frame_register;
extern int reserved_registers;
extern int last_statement_symbol;
extern char genblk_cleared_flag;
extern unsigned int __cdecl dump_blocks(SdsBasicBlock *);
extern int ccm_new_internal_name_id();
extern void __cdecl mark_label_awaiting_code(int);
extern int __cdecl debug_line_wanted(int);
extern char str_gen_cnvt_local[];
extern char str_unknown_action_4[];
extern char str_gen_svstk_head[];
extern int __cdecl push_diagnostic_position(int);
extern int registers_taken;
extern int allocation_size;
extern int __cdecl restore_reuse_list(SdsReuseSnapshot *snapshot);
extern void __cdecl reuse_entries_clear(int);
extern int __cdecl block_count_expected(SdsBasicBlock *block);
extern unsigned int __cdecl emit_pending_label(unsigned int, unsigned int, int);
extern int __cdecl select_section(int);
extern int put_stk_directive();
extern unsigned int ccm_internal_stack_adjustment;
extern char str_using_fp_and_notreg_inconsistent_3[];
extern long long __cdecl get_ian_asn(void *source_context);
extern unsigned int scratch_registers_used;
extern void __cdecl codexp(SdsInstructionRule *, SdsTypeHeader *);
extern long long __cdecl record_statement_allocation(long long context_pair, void *source_context, unsigned int previous_committed_mask);
extern SdsExpression *__cdecl backend_clone_expression_form(SdsExpression *, int);
extern char str_gen_unknown_action[];
extern char str_gen_bad_exp2[];
extern char *__cdecl ccm_register_text(unsigned char);
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern FILE *asm_output;
extern char str_temp[];
extern char shift_registers;
extern void __cdecl print_expression_tree(FILE *Stream, int);
extern char str_loading[];
extern int __cdecl check_output_stream(int);
extern unsigned int __cdecl ccm_bind_special_temporary(int, SdsTypeHeader *);
extern int __cdecl genasm(int *, unsigned int event_index);
extern int current_section;
extern int tail_merged_flag;
extern int __cdecl set_statement_position(int);
extern int __cdecl open_source_listing(char *FileName);
extern unsigned int *push_source_listing();
extern void pop_source_listing();
extern void __cdecl copy_source_lines(unsigned int);
extern char str_empty_8[];
extern void __cdecl backend_invalidate_register_mask(unsigned int invalidated_mask);
extern char *__cdecl format_number(char *Destination, unsigned int, int);
extern char str_empty_10[];
extern char str_empty_12[];
extern char str_unused[];
extern char str_dead[];
extern char str_gen_bad_baat[];
extern int __cdecl put_internal_label(unsigned int);
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char *align_directive_text;
extern int __cdecl lib_flsbuf(int Ch, FILE *File);
extern char string_alignment_flush_digits[];
extern char string_alignment_digits[];
extern int __cdecl put_data_directive(int);
extern short char_type_width;
extern FILE *__cdecl emit_data_word(int, unsigned int, int);
extern void __cdecl emit_float_constant(int section, unsigned int *words, int width);
extern unsigned int __cdecl emit_bit_field_fill(unsigned int);
extern int __cdecl put_data_line(char *Buffer, int);
extern int __cdecl emit_labelled_block(char *Buffer, int, signed int);
extern int __cdecl put_export_line(char *Buffer);
extern char str_empty_14[];
extern char str_empty_16[];
extern char str_empty_18[];
extern int *__cdecl allocate_block16_pool(int *);
extern int pending_stack_pop_bytes;
extern int stack_pop_region_begin;
extern int stack_pop_region_end;
extern void __cdecl backend_begin_saved_codegen_context();
extern void backend_end_saved_codegen_context();
extern char str_gen_svstk_head_empty[];
extern char str_gen_bad_action[];
extern char str_using_fp_and_notreg_inconsistent_5[];
extern void __cdecl emit_jump_to_label(int, unsigned int, char *Source);
extern int branch_always_code;
extern char jump_comment_none[4];
extern void __cdecl emit_folded_exit(int, SdsTypeHeader *, unsigned int, char *Source);
extern char folded_exit_comment_none[4];
extern void __cdecl emit_conditional_branch(SdsTypeHeader *, unsigned int, char *Source);
extern char branch_comment_none[4];
extern SdsReuseSnapshot *__cdecl save_reuse_list();
extern SdsInstructionRuleView *return_rule;
extern char str_gen_bad_fold_closesym[];
extern char str_return[];
extern void __cdecl emit_switch(int, int);

/* A kind-5 block has a case-set pointer at +0x34 beyond its common prefix.
 * bb_esw stores it. The first entry provides the internal label symbol. */
typedef struct SdsSwitchBlock {
  SdsBasicBlock common;
  unsigned char branch_extension[8];
  unsigned int case_set;
} SdsSwitchBlock;
_Static_assert(__builtin_offsetof(SdsSwitchBlock, case_set) == 0x34, "switch block case set");
extern char str_genblk_bad_br_type[];
extern char str_genblk_unused_fold_sn[];
extern char str_gen_stack_not_cleaned[];
extern int emitted_stack_pop_bytes;
extern int requested_stack_pop_bytes;
extern int pop_diagnostic_position();
extern int error_count;
int __cdecl genblk(SdsBasicBlock *first_block);

int __cdecl genblk(SdsBasicBlock *first_block)
{
  int return_value;
  char *temp_register_text;
  char *home_register_text;
  char *param_register_text;
  unsigned int *saved_context_words;
  unsigned int temp_number;
  const char *home_name;
  const char *param_name;
  struct SdsBasicBlock *jump_target;
  char param_offset_text[20];
  unsigned int param_symbol;
  char positive_offset_text[20];
  char negative_offset_text[20];
  int context_found;
  SdsAction *context_action;
  char needs_fresh_cache;
  int fold_close_symbol;
  char cache_fresh;
  SdsBasicBlock *relabeled_block;
  char label_is_new;
  unsigned int label_symbol;
  SdsAction *current_action;
  SdsBasicBlock *label_start_block;
  SdsAction *label_start_action;
  const char **offset_forms;
  SdsBasicBlock *block;
  void *source_context;
  int temp_register;
  int label_awaiting_code;
  char follows_jump;
  unsigned int pending_label;
  SdsAction *action;
  int loaded_tree;
  int fold_label_symbol;
  unsigned int *svstk_entry;
  unsigned int *new_svstk_entry;
  unsigned int *svstk_head;
  long long context_pair;
  struct SdsBasicBlock *next_block;
  struct SdsBasicBlock *return_target;
  unsigned int previous_committed_mask;

  return_value = (unsigned char)frame_pointer_mode;
  if ( frame_pointer_mode == 3 )
  {
    offset_forms = (const char **)&a6_offset_forms;
  }
  else
  {
    return_value = (int)&a7_offset_forms;
    offset_forms = (const char **)&a7_offset_forms;
  }
  if ( !error_count )
  {
    if ( frame_pointer_mode == 3 && (register_masks[frame_register] & reserved_registers) == 0 )
      ccm_template_error(str_using_fp_and_notreg_inconsistent);
    svstk_head = 0;
    last_statement_symbol = 0;
    genblk_cleared_flag = 0;
    if ( compiler_options.dump_flow_optimization )
      dump_blocks(first_block);
    label_awaiting_code = 0;
    label_start_action = 0;
    fold_label_symbol = 0;
    for ( block = first_block; block; block = block->next )
    {
      if ( !label_start_action )
      {
        pending_label = block->emission_label;
        label_is_new = 0;
      }
      if ( !pending_label && block->incoming_branches )
      {
        pending_label = ccm_new_internal_name_id();
        block->emission_label = pending_label;
        label_is_new = 0;
      }
      for ( action = block->first_action; action; action = action->next )
      {
        switch ( action->kind )
        {
          case SDS_ACTION_EXPRESSION:
          case SDS_ACTION_INLINE_ASSEMBLY:
            if ( compiler_options.track_scope_lifetimes && compiler_options.emit_debug_info )
            {
              if ( !pending_label )
              {
                pending_label = ccm_new_internal_name_id();
                label_is_new = 1;
              }
              current_action = action;
              action->emission_label = pending_label;
              current_action->flags &= ~1u;
              if ( label_is_new )
                current_action->flags |= 1u;
            }
            goto finish_pending_label;
          case SDS_ACTION_BIND_TEMPORARY:
          case SDS_ACTION_ASSIGN_PARAMETER:
finish_pending_label:
            mark_label_awaiting_code(label_awaiting_code);
            label_awaiting_code = 0;
            pending_label = 0;
            label_start_action = 0;
            break;
          case SDS_ACTION_SOURCE_LABEL:
            if ( debug_line_wanted(action->payload) )
            {
              if ( !pending_label || (action->flags & 2) != 0 )
              {
                pending_label = ccm_new_internal_name_id();
                label_is_new = 1;
                label_start_action = action;
                label_start_block = block;
                if ( (action->flags & 2) != 0 )
                {
                  mark_label_awaiting_code(label_awaiting_code);
                  label_awaiting_code = 0;
                }
              }
              current_action = action;
              action->emission_label = pending_label;
              current_action->flags &= ~1u;
              if ( label_is_new )
                current_action->flags |= 1u;
              label_symbol = action->payload;
              *(unsigned int *)(label_symbol + 12) = pending_label;
              if ( *(unsigned char *)(label_symbol + 20) == 17 )
                ccm_new_internal_name_id();
              if ( *(unsigned char *)(label_symbol + 20) != 80
                && *(unsigned short *)(label_symbol + 18)
                && (*(unsigned char *)(label_symbol + 10) & 8) == 0 )
              {
                label_awaiting_code = action->payload;
              }
            }
            break;
          case SDS_ACTION_LISTING_OPEN:
          case SDS_ACTION_LISTING_SUSPEND:
          case SDS_ACTION_LISTING_RESUME:
          case SDS_ACTION_LISTING_LINES:
          case SDS_ACTION_VARIABLE_HOME:
          case SDS_ACTION_DATA_STRING:
          case SDS_ACTION_DATA_INTEGER:
          case SDS_ACTION_DATA_FLOAT:
          case SDS_ACTION_DATA_PADDING:
          case SDS_ACTION_DATA_ADDRESS:
          case SDS_ACTION_DATA_LABEL:
          case SDS_ACTION_DATA_SPACE:
          case SDS_ACTION_DECLARE_PARAMETER:
          case SDS_ACTION_NO_OP:
          case SDS_ACTION_SCOPE_BEGIN:
          case SDS_ACTION_SCOPE_END:
          case SDS_ACTION_SAVE_CODEGEN_CONTEXT:
          case SDS_ACTION_RESTORE_CODEGEN_CONTEXT:
            continue;
          case SDS_ACTION_DECLARE_LOCAL:
          case SDS_ACTION_CONVERT_PARAMETER:
            ccm_template_error(str_gen_cnvt_local);
            break;
          case SDS_ACTION_BLOCK_TAIL:
          case SDS_ACTION_COLLAPSED_INCREMENT:
          case SDS_ACTION_ELIDED_EXPRESSION:
          case SDS_ACTION_FUNCTION_ENTRY:
            source_context = action->source_statement;
            if ( compiler_options.track_scope_lifetimes && compiler_options.emit_debug_info && source_context && *((unsigned int *)source_context + 6) != -1 )
            {
              if ( !pending_label )
              {
                pending_label = ccm_new_internal_name_id();
                label_is_new = 1;
                label_start_action = action;
                label_start_block = block;
              }
              current_action = action;
              action->emission_label = pending_label;
              current_action->flags &= ~1u;
              if ( label_is_new )
                current_action->flags |= 1u;
            }
            break;
          default:
            ccm_template_error(str_unknown_action_4);
            break;
        }
      }
      if ( pending_label && label_start_action )
      {
        if ( block->branch_kind == SDS_BRANCH_FALL_THROUGH || !block->branch_kind )
        {
          next_block = block->next;
          if ( next_block && next_block->incoming_branches )
          {
            for ( relabeled_block = label_start_block; next_block != relabeled_block; relabeled_block = relabeled_block->next )
            {
              if ( label_start_block == relabeled_block )
                action = label_start_action;
              else
                action = relabeled_block->first_action;
              while ( action )
              {
                action->flags &= ~1u;
                action = action->next;
              }
            }
            next_block->emission_label = pending_label;
            next_block->flags |= 0x80u;
            label_start_action = 0;
          }
        }
        else
        {
          label_start_action = 0;
        }
      }
      if ( svstk_head )
        ccm_template_error(str_gen_svstk_head);
      switch ( block->branch_kind )
      {
        case SDS_BRANCH_JUMP:
        case SDS_BRANCH_CONDITIONAL:
        case SDS_BRANCH_RETURN_VALUE:
        case SDS_BRANCH_RETURN_MEMORY:
        case SDS_BRANCH_JUMP_WITH_CONDITION:
          mark_label_awaiting_code(label_awaiting_code);
          label_awaiting_code = 0;
          break;
        case SDS_BRANCH_SWITCH:
          mark_label_awaiting_code(label_awaiting_code);
          label_awaiting_code = 0;
          label_symbol = *(unsigned int *)((const SdsSwitchBlock *)block)->case_set;
          *(unsigned int *)(label_symbol + 12) = ccm_new_internal_name_id();
          *(unsigned int *)(label_symbol + 8) |= 0x2004u;
          break;
        default:
          continue;
      }
    }
    mark_label_awaiting_code(label_awaiting_code);
    push_diagnostic_position(0);
    context_pair = CCM1Q_JOIN_U32(registers_taken, allocation_size);
    pending_label = 0;
    follows_jump = 0;
    for ( block = first_block; block; block = block->next )
    {
      if ( block->cache_snapshot )
      {
        restore_reuse_list(block->cache_snapshot);
      }
      else if ( (block->flags & 2) == 0 || !block_count_expected(block) )
      {
        reuse_entries_clear(0);
      }
      cache_fresh = 1;
      if ( block->emission_label && CCM1Q_LOW_CHAR(block->flags) >= 0 )
        pending_label = emit_pending_label(0, block->emission_label, 0);
      if ( follows_jump && ccm_internal_stack_adjustment && (block->flags & 0x20000) != 0 )
      {
        follows_jump = 0;
        select_section(0);
        put_stk_directive();
      }
      for ( action = block->first_action; action; action = action->next )
      {
        if ( frame_pointer_mode == 3 && (register_masks[frame_register] & reserved_registers) == 0 )
          ccm_template_error(str_using_fp_and_notreg_inconsistent_3);
        needs_fresh_cache = 0;
        current_action = action;
        switch ( action->kind )
        {
          case SDS_ACTION_EXPRESSION:
            source_context = current_action->source_statement;
            if ( compiler_options.track_scope_lifetimes && compiler_options.emit_debug_info )
              pending_label = emit_pending_label(pending_label, current_action->emission_label, current_action->flags & 1);
            CCM1Q_SPLIT_U64(registers_taken, allocation_size, get_ian_asn(source_context));
            previous_committed_mask = scratch_registers_used;
            codexp(0, (SdsTypeHeader *)current_action->payload);
            context_pair = record_statement_allocation(context_pair, source_context, previous_committed_mask);
            follows_jump = 0;
            break;
          case SDS_ACTION_BIND_TEMPORARY:
          case SDS_ACTION_ASSIGN_PARAMETER:
            loaded_tree = current_action->payload;
            temp_register = *(unsigned int *)(*(unsigned int *)(loaded_tree + 28) + 28);
            loaded_tree = (int)backend_clone_expression_form(*(SdsExpression **)(loaded_tree + 32), 1);
            context_found = 0;
            for ( context_action = action; !context_found && context_action; context_action = context_action->next )
            {
              switch ( context_action->kind )
              {
                case SDS_ACTION_EXPRESSION:
                case SDS_ACTION_INLINE_ASSEMBLY:
                case SDS_ACTION_BLOCK_TAIL:
                  source_context = context_action->source_statement;
                  context_found = 1;
                  break;
                case SDS_ACTION_BIND_TEMPORARY:
                case SDS_ACTION_ASSIGN_PARAMETER:
                case SDS_ACTION_SOURCE_LABEL:
                case SDS_ACTION_LISTING_OPEN:
                case SDS_ACTION_LISTING_SUSPEND:
                case SDS_ACTION_LISTING_RESUME:
                case SDS_ACTION_LISTING_LINES:
                case SDS_ACTION_VARIABLE_HOME:
                case SDS_ACTION_DATA_STRING:
                case SDS_ACTION_DATA_INTEGER:
                case SDS_ACTION_DATA_FLOAT:
                case SDS_ACTION_DATA_PADDING:
                case SDS_ACTION_DATA_ADDRESS:
                case SDS_ACTION_DATA_LABEL:
                case SDS_ACTION_DATA_SPACE:
                case SDS_ACTION_DECLARE_LOCAL:
                case SDS_ACTION_DECLARE_PARAMETER:
                case SDS_ACTION_NO_OP:
                case SDS_ACTION_CONVERT_PARAMETER:
                case SDS_ACTION_SCOPE_BEGIN:
                case SDS_ACTION_SCOPE_END:
                case SDS_ACTION_SAVE_CODEGEN_CONTEXT:
                case SDS_ACTION_RESTORE_CODEGEN_CONTEXT:
                case SDS_ACTION_COLLAPSED_INCREMENT:
                case SDS_ACTION_ELIDED_EXPRESSION:
                case SDS_ACTION_FUNCTION_ENTRY:
                  continue;
                default:
                  ccm_template_error(str_gen_unknown_action);
                  break;
              }
            }
            if ( !context_found )
              ccm_template_error(str_gen_bad_exp2);
            CCM1Q_SPLIT_U64(registers_taken, allocation_size, get_ian_asn(source_context));
            current_action = action;
            if ( action->kind == SDS_ACTION_BIND_TEMPORARY )
            {
              temp_number = current_action->sequence_or_payload;
              temp_register_text = ccm_register_text(temp_register);
              lib_fprintf(asm_output, str_temp, shift_registers == 0 ? 9 : 63, temp_register_text, temp_number);
              print_expression_tree(asm_output, loaded_tree);
              lib_fprintf(asm_output, str_loading);
              check_output_stream((int)asm_output);
            }
            previous_committed_mask = scratch_registers_used;
            codexp(0, (SdsTypeHeader *)current_action->payload);
            context_pair = record_statement_allocation(context_pair, source_context, previous_committed_mask);
            follows_jump = 0;
            if ( action->kind == SDS_ACTION_BIND_TEMPORARY )
              ccm_bind_special_temporary(temp_register, (SdsTypeHeader *)loaded_tree);
            break;
          case SDS_ACTION_INLINE_ASSEMBLY:
            source_context = current_action->source_statement;
            if ( *((unsigned int *)source_context + 6) != -1 )
            {
              if ( compiler_options.track_scope_lifetimes && compiler_options.emit_debug_info )
                pending_label = emit_pending_label(pending_label, current_action->emission_label, current_action->flags & 1);
              CCM1Q_SPLIT_U64(registers_taken, allocation_size, get_ian_asn(source_context));
              context_pair = record_statement_allocation(context_pair, source_context, scratch_registers_used);
              select_section(0);
            }
            genasm((int *)current_action->payload, *((unsigned int *)source_context + 6));
            follows_jump = 0;
            current_section = 8;
            break;
          case SDS_ACTION_SOURCE_LABEL:
            if ( follows_jump
              && *(char *)(current_action->payload + 20) >= 32
              && *(char *)(current_action->payload + 20) <= 79
              && (*(unsigned char *)(current_action->payload + 10) & 8) == 0
              && ccm_internal_stack_adjustment
              && tail_merged_flag )
            {
              follows_jump = 0;
              select_section(0);
              put_stk_directive();
            }
            if ( debug_line_wanted(current_action->payload) )
            {
              if ( fold_label_symbol )
              {
                *(unsigned int *)(current_action->payload + 8) |= 4u;
                if ( current_action->emission_label == *(unsigned int *)(fold_label_symbol + 12) )
                  fold_close_symbol = current_action->payload;
              }
              else if ( (current_action->flags & 2) != 0 )
              {
                fold_label_symbol = current_action->payload;
                fold_close_symbol = fold_label_symbol;
              }
              else
              {
                pending_label = emit_pending_label(pending_label, current_action->emission_label, current_action->flags & 1);
                if ( (current_action->flags & 1) != 0 )
                  *(unsigned int *)(current_action->payload + 8) |= 4u;
              }
            }
            if ( !fold_label_symbol )
              set_statement_position(current_action->payload);
            break;
          case SDS_ACTION_LISTING_OPEN:
            open_source_listing((char *)current_action->payload);
            break;
          case SDS_ACTION_LISTING_SUSPEND:
            push_source_listing();
            break;
          case SDS_ACTION_LISTING_RESUME:
            pop_source_listing();
            break;
          case SDS_ACTION_LISTING_LINES:
            copy_source_lines(current_action->payload);
            break;
          case SDS_ACTION_VARIABLE_HOME:
            switch ( CCM1Q_LOW_U8(current_action->payload) )
            {
              case 1:
                home_name = (const char *)current_action->sequence_or_payload;
                home_register_text = ccm_register_text(current_action->home_register);
                lib_fprintf(asm_output, str_empty_8, shift_registers == 0 ? 9 : 63, home_register_text, home_name);
                backend_invalidate_register_mask(register_masks[current_action->home_register]);
                break;
              case 2:
                format_number(negative_offset_text, current_action->home_stack_offset, 0);
                lib_fprintf(asm_output, str_empty_10, *offset_forms, negative_offset_text, offset_forms[1], (const char *)current_action->sequence_or_payload);
                break;
              case 3:
                format_number(positive_offset_text, current_action->home_stack_offset, 0);
                lib_fprintf(asm_output, str_empty_12, offset_forms[2], positive_offset_text, offset_forms[3], (const char *)current_action->sequence_or_payload);
                break;
              case 4:
                lib_fprintf(asm_output, str_unused, (const char *)current_action->sequence_or_payload);
                break;
              case 5:
                lib_fprintf(asm_output, str_dead, (const char *)current_action->sequence_or_payload);
                break;
              default:
                ccm_template_error(str_gen_bad_baat);
                break;
            }
            goto check_emitted_output;
          case SDS_ACTION_DATA_STRING:
            select_section(current_action->payload);
            if ( current_action->sequence_or_payload )
            {
              put_internal_label(current_action->sequence_or_payload);
              if ( current_action->string_alignment != 1 )
              {
                lib_fputs(align_directive_text, asm_output);
                if ( --asm_output->_cnt < 0 )
                  lib_flsbuf(string_alignment_flush_digits[current_action->string_alignment], asm_output);
                else
                  *asm_output->_ptr++ = string_alignment_digits[current_action->string_alignment];
              }
              if ( --asm_output->_cnt < 0 )
                lib_flsbuf(10, asm_output);
              else
                *asm_output->_ptr++ = 10;
            }
            put_data_directive(char_type_width);
            lib_fputs((const char *)current_action->data_text_address, asm_output);
            if ( --asm_output->_cnt < 0 )
              lib_flsbuf(10, asm_output);
            else
              *asm_output->_ptr++ = 10;
            goto check_emitted_output;
          case SDS_ACTION_DATA_INTEGER:
            emit_data_word(current_action->payload, current_action->integer_value, current_action->sequence_or_payload);
            break;
          case SDS_ACTION_DATA_FLOAT:
            emit_float_constant(current_action->payload, &current_action->first_float_word, current_action->float_size);
            break;
          case SDS_ACTION_DATA_PADDING:
            select_section(current_action->payload);
            emit_bit_field_fill(current_action->padding_bytes);
            break;
          case SDS_ACTION_DATA_ADDRESS:
            select_section(current_action->payload);
            put_data_line((char *)current_action->data_text_address, current_action->address_size);
            break;
          case SDS_ACTION_DATA_LABEL:
            select_section(current_action->payload);
            emit_labelled_block((char *)current_action->sequence_or_payload, current_action->label_alignment, 0);
            break;
          case SDS_ACTION_DATA_SPACE:
            select_section(current_action->payload);
            if ( CCM1Q_LOW_U8(current_action->space_export_word) )
              put_export_line((char *)current_action->space_name_address);
            emit_labelled_block((char *)current_action->space_name_address, current_action->sequence_or_payload, current_action->space_size);
            break;
          case SDS_ACTION_DECLARE_PARAMETER:
            param_symbol = current_action->payload;
            format_number(param_offset_text, *(unsigned int *)(param_symbol + 40), 0);
            if ( *(unsigned char *)(param_symbol + 20) == 97 )
            {
              lib_fprintf(asm_output, str_empty_14, offset_forms[2], param_offset_text, offset_forms[3], (const char *)(param_symbol + 48));
              param_name = (const char *)(param_symbol + 48);
              param_register_text = ccm_register_text(*(unsigned int *)(param_symbol + 4));
              lib_fprintf(asm_output, str_empty_16, shift_registers == 0 ? 9 : 63, param_register_text, param_name);
            }
            else
            {
              lib_fprintf(asm_output, str_empty_18, offset_forms[2], param_offset_text, offset_forms[3], (const char *)(param_symbol + 48));
            }
check_emitted_output:
            check_output_stream((int)asm_output);
            break;
          case SDS_ACTION_NO_OP:
          case SDS_ACTION_SCOPE_BEGIN:
          case SDS_ACTION_SCOPE_END:
            break;
          case SDS_ACTION_BLOCK_TAIL:
          case SDS_ACTION_COLLAPSED_INCREMENT:
          case SDS_ACTION_ELIDED_EXPRESSION:
          case SDS_ACTION_FUNCTION_ENTRY:
            source_context = current_action->source_statement;
            if ( compiler_options.track_scope_lifetimes && compiler_options.emit_debug_info && !fold_label_symbol && source_context && *((unsigned int *)source_context + 6) != -1 )
            {
              pending_label = emit_pending_label(pending_label, current_action->emission_label, current_action->flags & 1);
              follows_jump = 0;
            }
            break;
          case SDS_ACTION_SAVE_CODEGEN_CONTEXT:
            allocate_block16_pool((int *)&new_svstk_entry);
            svstk_entry = new_svstk_entry;
            *new_svstk_entry = svstk_head;
            saved_context_words = svstk_entry + 1;
            svstk_entry[1] = pending_stack_pop_bytes;
            saved_context_words[1] = stack_pop_region_begin;
            saved_context_words[2] = stack_pop_region_end;
            svstk_head = new_svstk_entry;
            backend_begin_saved_codegen_context();
            break;
          case SDS_ACTION_RESTORE_CODEGEN_CONTEXT:
            backend_end_saved_codegen_context();
            if ( !svstk_head )
              ccm_template_error(str_gen_svstk_head_empty);
            svstk_entry = svstk_head;
            svstk_head = (unsigned int *)*svstk_head;
            pending_stack_pop_bytes = svstk_entry[1];
            stack_pop_region_begin = svstk_entry[2];
            stack_pop_region_end = svstk_entry[3];
            break;
          default:
            ccm_template_error(str_gen_bad_action);
            break;
        }
        if ( needs_fresh_cache )
        {
          if ( !cache_fresh )
            reuse_entries_clear(0);
          cache_fresh = 1;
        }
        else
        {
          cache_fresh = 0;
        }
      }
      if ( frame_pointer_mode == 3 && (register_masks[frame_register] & reserved_registers) == 0 )
        ccm_template_error(str_using_fp_and_notreg_inconsistent_5);
      switch ( block->branch_kind )
      {
        case SDS_BRANCH_FALL_THROUGH:
          if ( block->source_context )
          {
            source_context = block->source_context;
            CCM1Q_SPLIT_U64(registers_taken, allocation_size, get_ian_asn(source_context));
            context_pair = record_statement_allocation(context_pair, source_context, scratch_registers_used);
          }
          follows_jump = 0;
          break;
        case SDS_BRANCH_JUMP:
        case SDS_BRANCH_JUMP_WITH_CONDITION:
          source_context = block->source_context;
          CCM1Q_SPLIT_U64(registers_taken, allocation_size, get_ian_asn(source_context));
          previous_committed_mask = scratch_registers_used;
          emit_jump_to_label(branch_always_code, block->target_block->emission_label, jump_comment_none);
          context_pair = record_statement_allocation(context_pair, source_context, previous_committed_mask);
          follows_jump = 1;
          goto visit_jump_target;
        case SDS_BRANCH_CONDITIONAL:
          source_context = block->source_context;
          CCM1Q_SPLIT_U64(registers_taken, allocation_size, get_ian_asn(block->source_context));
          previous_committed_mask = scratch_registers_used;
          if ( (block->flags & 0x10000) != 0 && fold_label_symbol )
          {
            set_statement_position(fold_label_symbol);
            emit_folded_exit(
              fold_label_symbol,
              (SdsTypeHeader *)block[1].flags,
              block->target_block->emission_label,
              folded_exit_comment_none);
            *(unsigned int *)(fold_label_symbol + 8) |= 4u;
            fold_label_symbol = 0;
          }
          else
          {
            emit_conditional_branch(
              (SdsTypeHeader *)block[1].flags,
              block->target_block->emission_label,
              branch_comment_none);
          }
          context_pair = record_statement_allocation(context_pair, source_context, previous_committed_mask);
          follows_jump = 0;
visit_jump_target:
          block->flags |= 0x800u;
          jump_target = block->target_block;
          if ( (jump_target->flags & 0x800) == 0 && block_count_expected(jump_target) )
            jump_target->cache_snapshot = save_reuse_list();
          break;
        case SDS_BRANCH_RETURN_VALUE:
          source_context = block->source_context;
          CCM1Q_SPLIT_U64(registers_taken, allocation_size, get_ian_asn(block->source_context));
          previous_committed_mask = scratch_registers_used;
          codexp((SdsInstructionRule *)return_rule, (SdsTypeHeader *)block[1].flags);
          return_target = block->target_block;
          next_block = block->next;
          if ( (block->flags & 0x10000) != 0 && fold_label_symbol )
          {
            set_statement_position(fold_label_symbol);
            emit_pending_label(0, *(unsigned int *)(fold_label_symbol + 12), 1);
            *(unsigned int *)(fold_label_symbol + 8) |= 4u;
            if ( next_block == return_target )
            {
              if ( !fold_close_symbol || *(unsigned int *)(fold_close_symbol + 12) != *(unsigned int *)(fold_label_symbol + 12) || (*(unsigned char *)(fold_close_symbol + 9) & 0x20) == 0 )
                ccm_template_error(str_gen_bad_fold_closesym);
              *(unsigned int *)(fold_close_symbol + 8) &= ~0x2000u;
            }
            fold_label_symbol = 0;
          }
          if ( next_block != return_target )
            emit_jump_to_label(branch_always_code, block->target_block->emission_label, str_return);
          context_pair = record_statement_allocation(context_pair, source_context, previous_committed_mask);
          follows_jump = 0;
          break;
        case SDS_BRANCH_SWITCH:
          source_context = block->source_context;
          CCM1Q_SPLIT_U64(registers_taken, allocation_size, get_ian_asn(block->source_context));
          previous_committed_mask = scratch_registers_used;
          emit_switch(((const SdsSwitchBlock *)block)->case_set, (int)block);
          context_pair = record_statement_allocation(context_pair, source_context, previous_committed_mask);
          follows_jump = 0;
          break;
        case SDS_BRANCH_RETURN_MEMORY:
          ccm_template_error(str_genblk_bad_br_type);
          break;
        default:
          break;
      }
      backend_end_saved_codegen_context();
      block->flags |= 0x800u;
      if ( fold_label_symbol )
        ccm_template_error(str_genblk_unused_fold_sn);
    }
    if ( emitted_stack_pop_bytes != requested_stack_pop_bytes )
      ccm_template_error(str_gen_stack_not_cleaned);
    CCM1Q_SPLIT_U64(registers_taken, allocation_size, context_pair);
    return pop_diagnostic_position();
  }
  return return_value;
}
