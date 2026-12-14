#include "compiler_abi.h"
#include "function_codegen.h"
#include "expression_operands.h"
#include "register_text.h"
#include "driver_streams.h"
#include "register_reuse.h"
#include "inline_assembly.h"
#include "statement_allocation.h"
#include "options_file.h"
#include "ir_action_codes.h"
#include "symbol_kinds.h"

int ccm_template_error(char *Source);
extern char str_using_fp_and_notreg_inconsistent[];
extern unsigned int register_masks[24];
extern int frame_register;
extern int reserved_registers;
extern SdsSymbol *last_statement_symbol;
extern char genblk_cleared_flag;
unsigned int dump_blocks(SdsBasicBlock *);
int ccm_new_internal_name_id(void);
void mark_label_awaiting_code(SdsSymbol *);
int debug_line_wanted(const SdsSymbol *);
extern char str_gen_cnvt_local[];
extern char str_unknown_action_4[];
extern char str_gen_svstk_head[];
int push_diagnostic_position(int);
extern int registers_taken;
extern int allocation_size;
int restore_reuse_list(SdsReuseSnapshot *snapshot);
void reuse_entries_clear(int);
int block_count_expected(SdsBasicBlock *block);
unsigned int emit_pending_label(unsigned int, unsigned int, int);
int select_section(int);
int put_stk_directive(void);
extern unsigned int ccm_internal_stack_adjustment;
extern char str_using_fp_and_notreg_inconsistent_3[];
extern unsigned int scratch_registers_used;
void codexp(SdsInstructionRule *, SdsTypeHeader *);
long long record_statement_allocation(long long context_pair, void *source_context, unsigned int previous_committed_mask);
extern char str_gen_unknown_action[];
extern char str_gen_bad_exp2[];
int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern char str_temp[];
extern char shift_registers;
void print_expression_tree(FILE *, SdsExpression *);
extern char str_loading[];
int check_output_stream(int);
extern int current_section;
extern int tail_merged_flag;
int set_statement_position(SdsSymbol *);
int open_source_listing(char *FileName);
unsigned int *push_source_listing(void);
void pop_source_listing(void);
void copy_source_lines(unsigned int);
extern char str_empty_8[];
void backend_invalidate_register_mask(unsigned int invalidated_mask);
char *format_number(char *Destination, unsigned int, int);
extern char str_empty_10[];
extern char str_empty_12[];
extern char str_unused[];
extern char str_dead[];
extern char str_gen_bad_baat[];
int put_internal_label(unsigned int);
int lib_fputs(const char *Buffer, FILE *Stream);
extern char *align_directive_text;
int lib_flsbuf(int Ch, FILE *File);
extern char string_alignment_flush_digits[];
extern char string_alignment_digits[];
int put_data_directive(int);
extern short char_type_width;
FILE *emit_data_word(int, unsigned int, int);
void emit_float_constant(int section, unsigned int *words, int width);
unsigned int emit_bit_field_fill(unsigned int);
int put_data_line(char *Buffer, int);
int emit_labelled_block(char *Buffer, int, signed int);
int put_export_line(char *Buffer);
extern char str_empty_14[];
extern char str_empty_16[];
extern char str_empty_18[];
int *allocate_block16_pool(int *);
extern int pending_stack_pop_bytes;
extern int stack_pop_region_begin;
extern int stack_pop_region_end;
void backend_begin_saved_codegen_context(void);
void backend_end_saved_codegen_context(void);
extern char str_gen_svstk_head_empty[];
extern char str_gen_bad_action[];
extern char str_using_fp_and_notreg_inconsistent_5[];
void emit_jump_to_label(int, unsigned int, char *Source);
extern int branch_always_code;
extern char jump_comment_none[4];
void emit_folded_exit(SdsSymbol *, SdsTypeHeader *, unsigned int, char *source);
extern char folded_exit_comment_none[4];
void emit_conditional_branch(SdsTypeHeader *, unsigned int, char *Source);
extern char branch_comment_none[4];
SdsReuseSnapshot *save_reuse_list(void);
extern SdsInstructionRuleView *return_rule;
extern char str_gen_bad_fold_closesym[];
extern char str_return[];
void emit_switch(int, int);

/* The branch-specific tail is shared with the optimizer's flow blocks. */
_Static_assert(__builtin_offsetof(SdsSourceFlowBlock, branch_expression) == 0x30
               && __builtin_offsetof(SdsSourceFlowBlock, case_table) == 0x34,
               "block output branch data");

typedef struct SdsSavedStackPop {
  struct SdsSavedStackPop *previous;
  int byte_count;
  int region_begin;
  int region_end;
} SdsSavedStackPop;

_Static_assert(sizeof(SdsSavedStackPop) == 16, "saved stack-pop pool entry");
extern char str_genblk_bad_br_type[];
extern char str_genblk_unused_fold_sn[];
extern char str_gen_stack_not_cleaned[];
extern int emitted_stack_pop_bytes;
extern int requested_stack_pop_bytes;
int pop_diagnostic_position(void);
extern int error_count;
int genblk(SdsBasicBlock *first_block)
{
  int return_value;
  const char *temp_register_text;
  const char *home_register_text;
  const char *param_register_text;
  unsigned int temp_number;
  const char *home_name;
  const char *param_name;
  struct SdsBasicBlock *jump_target;
  char param_offset_text[20];
  SdsSourceVariableAnalysis *param_symbol;
  char positive_offset_text[20];
  char negative_offset_text[20];
  int context_found;
  SdsAction *context_action;
  char needs_fresh_cache;
  SdsSymbol *fold_close_symbol;
  char cache_fresh;
  SdsBasicBlock *relabeled_block;
  char label_is_new;
  SdsSymbol *label_symbol;
  SdsAction *current_action;
  SdsBasicBlock *label_start_block;
  SdsAction *label_start_action;
  const SdsFrameOffsetSyntax *offset_syntax;
  SdsBasicBlock *block;
  SdsSourceStatement *source_context;
  int temp_register;
  SdsSymbol *label_awaiting_code;
  char follows_jump;
  unsigned int pending_label;
  SdsAction *action;
  SdsExpression *loaded_tree;
  SdsSymbol *fold_label_symbol;
  SdsSavedStackPop *saved_stack;
  SdsSavedStackPop *new_saved_stack;
  SdsSavedStackPop *saved_stack_head;
  long long context_pair;
  struct SdsBasicBlock *next_block;
  struct SdsBasicBlock *return_target;
  unsigned int previous_committed_mask;

  return_value = (unsigned char)frame_pointer_mode;
  if ( frame_pointer_mode == SDS_FRAME_POINTER_REQUIRED )
  {
    offset_syntax = &a6_frame_offset_syntax;
  }
  else
  {
    return_value = (int)&a7_frame_offset_syntax;
    offset_syntax = &a7_frame_offset_syntax;
  }
  if ( !error_count )
  {
    if ( frame_pointer_mode == SDS_FRAME_POINTER_REQUIRED && (register_masks[frame_register] & reserved_registers) == 0 )
      ccm_template_error(str_using_fp_and_notreg_inconsistent);
    saved_stack_head = 0;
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
            if ( debug_line_wanted(action->source_label) )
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
              label_symbol = action->source_label;
              label_symbol->generated_label = pending_label;
              if ( label_symbol->record_class == SDS_SYMBOL_FUNCTION_EXIT )
                ccm_new_internal_name_id();
              if ( label_symbol->record_class != 80
                && label_symbol->saved_token_position
                && (label_symbol->flags & SDS_SOURCE_LABEL_MOVED) == 0 )
              {
                label_awaiting_code = label_symbol;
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
            if ( compiler_options.track_scope_lifetimes && compiler_options.emit_debug_info && source_context && source_context->statement_index != (unsigned int)-1 )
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
      if ( saved_stack_head )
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
          label_symbol = ((const SdsSourceFlowBlock *)block)->case_table->selector_symbol;
          label_symbol->generated_label = ccm_new_internal_name_id();
          label_symbol->flags |= SDS_SOURCE_LABEL_AWAITING_CODE | SDS_SYMBOL_SOURCE_LABEL;
          break;
        default:
          continue;
      }
    }
    mark_label_awaiting_code(label_awaiting_code);
    push_diagnostic_position(0);
    context_pair = pack_statement_allocation(allocation_size, registers_taken);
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
      if ( block->emission_label && !(block->flags & SDS_BLOCK_DEFER_LABEL) )
        pending_label = emit_pending_label(0, block->emission_label, 0);
      if ( follows_jump && ccm_internal_stack_adjustment && (block->flags & SDS_BLOCK_SYNC_STACK_AFTER_JUMP) != 0 )
      {
        follows_jump = 0;
        select_section(0);
        put_stk_directive();
      }
      for ( action = block->first_action; action; action = action->next )
      {
        if ( frame_pointer_mode == SDS_FRAME_POINTER_REQUIRED && (register_masks[frame_register] & reserved_registers) == 0 )
          ccm_template_error(str_using_fp_and_notreg_inconsistent_3);
        needs_fresh_cache = 0;
        current_action = action;
        switch ( action->kind )
        {
          case SDS_ACTION_EXPRESSION:
            source_context = current_action->source_statement;
            if ( compiler_options.track_scope_lifetimes && compiler_options.emit_debug_info )
              pending_label = emit_pending_label(pending_label, current_action->emission_label, current_action->flags & 1);
            CCM1Q_SPLIT_U64(registers_taken, allocation_size, read_statement_allocation(source_context));
            previous_committed_mask = scratch_registers_used;
            codexp(0, (SdsTypeHeader *)current_action->payload);
            context_pair = record_statement_allocation(context_pair, source_context, previous_committed_mask);
            follows_jump = 0;
            break;
          case SDS_ACTION_BIND_TEMPORARY:
          case SDS_ACTION_ASSIGN_PARAMETER:
            loaded_tree = current_action->expression;
            temp_register = ((SdsExpression *)loaded_tree->value_or_left)->value_or_left;
            loaded_tree = backend_clone_expression_form(loaded_tree->right_operand, 1);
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
            CCM1Q_SPLIT_U64(registers_taken, allocation_size, read_statement_allocation(source_context));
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
              ccm_bind_special_temporary(temp_register, (SdsExpression *)loaded_tree);
            break;
          case SDS_ACTION_INLINE_ASSEMBLY:
            source_context = current_action->source_statement;
            if ( source_context->statement_index != (unsigned int)-1 )
            {
              if ( compiler_options.track_scope_lifetimes && compiler_options.emit_debug_info )
                pending_label = emit_pending_label(pending_label, current_action->emission_label, current_action->flags & 1);
              CCM1Q_SPLIT_U64(registers_taken, allocation_size, read_statement_allocation(source_context));
              context_pair = record_statement_allocation(context_pair, source_context, scratch_registers_used);
              select_section(0);
            }
            genasm(current_action->first_asm_text_record, source_context->statement_index);
            follows_jump = 0;
            current_section = 8;
            break;
          case SDS_ACTION_SOURCE_LABEL:
            label_symbol = current_action->source_label;
            if ( follows_jump
              && label_symbol->record_class >= SDS_SYMBOL_FIRST_STATEMENT_RECORD
              && label_symbol->record_class <= SDS_SYMBOL_LAST_STATEMENT_RECORD
              && (label_symbol->flags & SDS_SOURCE_LABEL_MOVED) == 0
              && ccm_internal_stack_adjustment
              && tail_merged_flag )
            {
              follows_jump = 0;
              select_section(0);
              put_stk_directive();
            }
            if ( debug_line_wanted(label_symbol) )
            {
              if ( fold_label_symbol )
              {
                label_symbol->flags |= SDS_SYMBOL_SOURCE_LABEL;
                if ( current_action->emission_label == fold_label_symbol->generated_label )
                  fold_close_symbol = label_symbol;
              }
              else if ( (current_action->flags & 2) != 0 )
              {
                fold_label_symbol = label_symbol;
                fold_close_symbol = fold_label_symbol;
              }
              else
              {
                pending_label = emit_pending_label(pending_label, current_action->emission_label, current_action->flags & 1);
                if ( (current_action->flags & 1) != 0 )
                  label_symbol->flags |= SDS_SYMBOL_SOURCE_LABEL;
              }
            }
            if ( !fold_label_symbol )
              set_statement_position(label_symbol);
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
            switch ( current_action->home_kind )
            {
              case SDS_HOME_REGISTER:
                home_name = current_action->home_name;
                home_register_text = ccm_register_text(current_action->home_register);
                lib_fprintf(asm_output, str_empty_8, shift_registers == 0 ? 9 : 63, home_register_text, home_name);
                backend_invalidate_register_mask(register_masks[current_action->home_register]);
                break;
              case SDS_HOME_FRAME:
                format_number(negative_offset_text, current_action->home_stack_offset, 0);
                lib_fprintf(asm_output, str_empty_10,
                            offset_syntax->local_equate_prefix, negative_offset_text,
                            offset_syntax->local_equate_suffix, current_action->home_name);
                break;
              case SDS_HOME_ARGUMENT:
                format_number(positive_offset_text, current_action->home_stack_offset, 0);
                lib_fprintf(asm_output, str_empty_12,
                            offset_syntax->argument_equate_prefix, positive_offset_text,
                            offset_syntax->argument_equate_suffix, current_action->home_name);
                break;
              case SDS_HOME_UNUSED:
                lib_fprintf(asm_output, str_unused, current_action->home_name);
                break;
              case SDS_HOME_DEAD:
                lib_fprintf(asm_output, str_dead, current_action->home_name);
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
            if ( current_action->export_symbol )
              put_export_line((char *)current_action->space_name_address);
            emit_labelled_block((char *)current_action->space_name_address, current_action->sequence_or_payload, current_action->space_size);
            break;
          case SDS_ACTION_DECLARE_PARAMETER:
            param_symbol = current_action->parameter;
            format_number(param_offset_text, param_symbol->parameter_offset, 0);
            if ( param_symbol->storage_class == SDS_SYMBOL_REGISTER_OBJECT )
            {
              lib_fprintf(asm_output, str_empty_14,
                          offset_syntax->argument_equate_prefix, param_offset_text,
                          offset_syntax->argument_equate_suffix, param_symbol->name);
              param_name = param_symbol->name;
              param_register_text = ccm_register_text(param_symbol->storage_value);
              lib_fprintf(asm_output, str_empty_16, shift_registers == 0 ? 9 : 63, param_register_text, param_name);
            }
            else
            {
              lib_fprintf(asm_output, str_empty_18,
                          offset_syntax->argument_equate_prefix, param_offset_text,
                          offset_syntax->argument_equate_suffix, param_symbol->name);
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
            if ( compiler_options.track_scope_lifetimes && compiler_options.emit_debug_info && !fold_label_symbol && source_context && source_context->statement_index != (unsigned int)-1 )
            {
              pending_label = emit_pending_label(pending_label, current_action->emission_label, current_action->flags & 1);
              follows_jump = 0;
            }
            break;
          case SDS_ACTION_SAVE_CODEGEN_CONTEXT:
            allocate_block16_pool((int *)&new_saved_stack);
            new_saved_stack->previous = saved_stack_head;
            new_saved_stack->byte_count = pending_stack_pop_bytes;
            new_saved_stack->region_begin = stack_pop_region_begin;
            new_saved_stack->region_end = stack_pop_region_end;
            saved_stack_head = new_saved_stack;
            backend_begin_saved_codegen_context();
            break;
          case SDS_ACTION_RESTORE_CODEGEN_CONTEXT:
            backend_end_saved_codegen_context();
            if ( !saved_stack_head )
              ccm_template_error(str_gen_svstk_head_empty);
            saved_stack = saved_stack_head;
            saved_stack_head = saved_stack->previous;
            pending_stack_pop_bytes = saved_stack->byte_count;
            stack_pop_region_begin = saved_stack->region_begin;
            stack_pop_region_end = saved_stack->region_end;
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
      if ( frame_pointer_mode == SDS_FRAME_POINTER_REQUIRED && (register_masks[frame_register] & reserved_registers) == 0 )
        ccm_template_error(str_using_fp_and_notreg_inconsistent_5);
      switch ( block->branch_kind )
      {
        case SDS_BRANCH_FALL_THROUGH:
          if ( block->source_context )
          {
            source_context = block->source_context;
            CCM1Q_SPLIT_U64(registers_taken, allocation_size, read_statement_allocation(source_context));
            context_pair = record_statement_allocation(context_pair, source_context, scratch_registers_used);
          }
          follows_jump = 0;
          break;
        case SDS_BRANCH_JUMP:
        case SDS_BRANCH_JUMP_WITH_CONDITION:
          source_context = block->source_context;
          CCM1Q_SPLIT_U64(registers_taken, allocation_size, read_statement_allocation(source_context));
          previous_committed_mask = scratch_registers_used;
          emit_jump_to_label(branch_always_code, block->target_block->emission_label, jump_comment_none);
          context_pair = record_statement_allocation(context_pair, source_context, previous_committed_mask);
          follows_jump = 1;
          goto visit_jump_target;
        case SDS_BRANCH_CONDITIONAL:
          source_context = block->source_context;
          CCM1Q_SPLIT_U64(registers_taken, allocation_size, read_statement_allocation(block->source_context));
          previous_committed_mask = scratch_registers_used;
          if ( (block->flags & SDS_BLOCK_FOLDED_EXIT) != 0 && fold_label_symbol )
          {
            set_statement_position(fold_label_symbol);
            emit_folded_exit(
              fold_label_symbol,
              (SdsTypeHeader *)((const SdsSourceFlowBlock *)block)->branch_expression,
              block->target_block->emission_label,
              folded_exit_comment_none);
            fold_label_symbol->flags |= SDS_SYMBOL_SOURCE_LABEL;
            fold_label_symbol = 0;
          }
          else
          {
            emit_conditional_branch(
              (SdsTypeHeader *)((const SdsSourceFlowBlock *)block)->branch_expression,
              block->target_block->emission_label,
              branch_comment_none);
          }
          context_pair = record_statement_allocation(context_pair, source_context, previous_committed_mask);
          follows_jump = 0;
visit_jump_target:
          block->flags |= SDS_BLOCK_OUTPUT_STARTED;
          jump_target = block->target_block;
          if ( (jump_target->flags & SDS_BLOCK_OUTPUT_STARTED) == 0 && block_count_expected(jump_target) )
            jump_target->cache_snapshot = save_reuse_list();
          break;
        case SDS_BRANCH_RETURN_VALUE:
          source_context = block->source_context;
          CCM1Q_SPLIT_U64(registers_taken, allocation_size, read_statement_allocation(block->source_context));
          previous_committed_mask = scratch_registers_used;
          codexp((SdsInstructionRule *)return_rule, (SdsTypeHeader *)((const SdsSourceFlowBlock *)block)->branch_expression);
          return_target = block->target_block;
          next_block = block->next;
          if ( (block->flags & SDS_BLOCK_FOLDED_EXIT) != 0 && fold_label_symbol )
          {
            set_statement_position(fold_label_symbol);
            emit_pending_label(0, fold_label_symbol->generated_label, 1);
            fold_label_symbol->flags |= SDS_SYMBOL_SOURCE_LABEL;
            if ( next_block == return_target )
            {
              if ( !fold_close_symbol || fold_close_symbol->generated_label != fold_label_symbol->generated_label || (fold_close_symbol->flags & SDS_SOURCE_LABEL_AWAITING_CODE) == 0 )
                ccm_template_error(str_gen_bad_fold_closesym);
              fold_close_symbol->flags &= ~SDS_SOURCE_LABEL_AWAITING_CODE;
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
          CCM1Q_SPLIT_U64(registers_taken, allocation_size, read_statement_allocation(block->source_context));
          previous_committed_mask = scratch_registers_used;
          emit_switch((int)((const SdsSourceFlowBlock *)block)->case_table, (int)block);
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
      block->flags |= SDS_BLOCK_OUTPUT_STARTED;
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
