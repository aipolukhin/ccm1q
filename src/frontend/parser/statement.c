#include "compiler_abi.h"
#include "expression_operands.h"
#include "type_queries.h"
#include "flow_blocks.h"
#include "record_copy.h"
#include "cxx_parse_state.h"
#include "frontend_scope.h"
#include "switch_strategy.h"
#include "ir_action_codes.h"
#include "compiler_operators.h"
#include "scanner_tokens.h"
#include "symbol_kinds.h"
#include "goto_labels.h"
#include "options_file.h"
#include "symbol_lookup.h"

int poll_break(void);
extern int poll_break_counter;
extern int identifier_pending;
int next_token(void);
unsigned int clear_unreachable_statement(int);
extern char identifier_text;
int report_error_with_text(char *Format, int);
extern char str_statement_label_already_use[];
int bb_beg(void);
int *ccm_create_internal_symbol(int *, char *Source, char, int);
extern int token_position;
extern char labels_used;
SdsAction *add_label_action(unsigned int *, unsigned int);
int listing_note_label(char *Buffer, int);
extern char listing_open;
int name_in_list(char *Str2);
int unget_token(void);
extern char no_effect_reported;
extern int cxx_declaration_seen;
extern int local_frame_bytes;
extern short scope_initializer_counts[64];
extern int block_nesting_depth;
int declaration_statement(int, int);
extern int statement_kinds_seen;
extern short scope_frame_bytes[64];
unsigned int warn_and_clear_unreachable_statement(int);
int cxx_begin_full_expression(void);
SdsExpression *parse_expression(int);
int check_const_assignments(int);
SdsExpression *effects_of(int);
SdsExpression *cxx_destroy_temporaries(SdsExpression **, int);
extern int cxx_temporaries_pending;
unsigned int place_new_label(int);
void append_expression_sequence(SdsExpression **, SdsExpression *);
extern int single_expression_record;
SdsAction *add_statement_expression(int);
char ccm_pragma_warning(char *Source);
extern char no_effect_warning;
int expect_token(int);
int cxx_declaration_follows(int, int);
int ccm_template_error(char *Source);
extern char str_blknest[];
int compound_statement(int);
int scope_bytes_above(int);
extern short break_scope_depth;
void cxx_emit_scope_destructors(int);
int new_label_symbol(int);
int ccm_raw_template_message(char *Source);
extern char str_break_found_outside_all_switches[];
extern char str_jump_past_initializer[];
SdsExpression *backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
int report_warning_with_values(char *Format, int, int);
extern char unreachable_case_warning[];
int warning_enabled(int, char *, ...);
int fits_unsigned(int, int);
int fits_signed(int, int);
extern char str_case_value_or_default_already_us[];
extern int low_bit_masks[34];
extern int sign_bit_masks[34];
int record_switch_case_value(int);
int add_predecessors(int, int);
extern char str_case_value_must_be_a_constant_in[];
extern char str_case_or_default_found_outside_al[];
extern short continue_scope_depth;
extern char str_continue_found_outside_all_loops[];
void set_jump_target(int, int);
extern int switch_default_seen;
extern char str_statement_after_cannot_be_d[];
extern char keyword_do_text[];
SdsExpression *parse_parenthesized_condition(int flags);
void cxx_convert_condition(SdsExpression **, char);
int report_syntax_error(char *Source);
extern char str_missing_while_for_do_stateme[];
SdsExpression *make_int_constant(unsigned int);
int bb_ebcc(ccm1q_expression_view *);
SdsAction *add_scope_begin(void);
extern SdsSymbol *internal_symbol_tail;
int peek_token(void);
int ccm1q_record_existing(int);
SdsSourceFlowBlock *ccm1q_set_node_record(SdsSourceFlowBlock *, SdsExpression *);
extern char keyword_for_text[];
int push_diagnostic_position(int);
int pop_diagnostic_position(void);
SdsAction *add_scope_end(void);
char *copy_token_name(void);
int close_with_labelled_jump(int, int);
int cxx_current_scope_mark(void);
extern char str_goto_needs_label_identifier[];
extern char keyword_if_text[];
extern char keyword_else_text[];
extern char str_missing_return_expression[];
extern char returns_void;
extern int cxx_function_record;
int report_warning_with_text(char *Format, int);
extern char implicit_int_return_warning;
extern char returns_plain_int;
int report_message_0x12(char *Source);
extern char str_return_without_expression[];
void cxx_finish_destructor_body(void);
SdsSymbol *cxx_this_symbol(void);
SdsExpression *make_variable_node(int);
int bb_eret(SdsExpression *);
unsigned int return_memory_without_value(int);
extern int return_in_memory;
extern char str_void_function_cannot_return_a_va[];
extern char str_constructor_cannot_return_a_valu[];
void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsTypeHeader return_type;
SdsExpression *cxx_find_indirection_operand(const SdsExpression *);
int pointer_targets_compatible(SdsTypeHeader *, SdsTypeHeader *);
extern char str_trying_to_return_const_as_a_non[];
int ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
SdsExpression *cxx_convert_reference_return(SdsTypeHeader *target, SdsExpression *value, int argument_index);
SdsExpression *convert_for_assignment(SdsTypeHeader *first_type, SdsExpression *node, int);
int derivation_has_kind8(SdsTypeHeader *type_header);
void cxx_return_with_cleanup(SdsExpression **, int);
SdsExpression *make_address_node(SdsTypeHeader *source);
extern char str_switch_expression_must_have_inte[];
unsigned char bit_field_kind_code(SdsTypeHeader *type_header);
SdsSourceBranchTable **allocate_switch_table(SdsSourceBranchTable **);
int reset_current_mode(void);
int take_pending_mode_flag(void);
int arithmetic_conversion_code(SdsTypeHeader *first_type, SdsTypeHeader *second_type);
int backend_type_size_bytes(SdsTypeHeader *type_header);
extern char str_blknest_2[];
extern char str_switch[];
unsigned int fold_to_width(unsigned int value_word, int bit_width, int signed_requested);
extern char str_while[];
int parse_asm_statement(char, int);
extern SdsClassLookupState name_lookup_cache;
extern char str_statement_expected_use_for_n[];
unsigned int statement(int parse_flags);

static unsigned int parse_expression_or_declaration_statement(unsigned int statement_flags, int token,
                                                               int lookahead, unsigned int result_flags)
{
  SdsExpression *expression_tree;
  int expression_checked;
  int frame_bytes_before;
  SdsExpression *condition;
  unsigned int expression_flags;

  unget_token();
  no_effect_reported = 0;
  if ( compiler_options.dialect && cxx_declaration_follows(token == TOKEN_IDENTIFIER, lookahead) )
  {
    if ( token == TOKEN_IDENTIFIER )
      cxx_declaration_seen = 1;
    frame_bytes_before = local_frame_bytes;
    if ( declaration_statement((statement_flags & SDS_STATEMENT_UNREACHABLE) == 0 ? 4 : 2, 0) )
      ++scope_initializer_counts[block_nesting_depth];
    result_flags |= SDS_STATEMENT_IS_DECLARATION;
    statement_kinds_seen |= SDS_INLINE_BODY_DECLARATION;
    if ( (statement_flags & SDS_PARSE_NO_ACTIONS) == 0 && frame_bytes_before != local_frame_bytes )
      scope_frame_bytes[block_nesting_depth] = local_frame_bytes + scope_frame_bytes[block_nesting_depth] - frame_bytes_before;
  }
  else
  {
    expression_flags = warn_and_clear_unreachable_statement(statement_flags);
    if ( compiler_options.dialect )
      cxx_begin_full_expression();
    expression_tree = parse_expression(token == TOKEN_IDENTIFIER);
    expression_checked = check_const_assignments((int)expression_tree);
    condition = effects_of(expression_checked);
    if ( compiler_options.dialect && cxx_temporaries_pending )
      cxx_destroy_temporaries(&condition, 0);
    if ( (expression_flags & SDS_PARSE_NO_ACTIONS) == 0 )
      place_new_label(SDS_SYMBOL_EXPRESSION_STATEMENT);
    if ( condition )
    {
      if ( (expression_flags & SDS_PARSE_NO_ACTIONS) != 0 && !statement_kinds_seen )
        append_expression_sequence((SdsExpression **)&single_expression_record, condition);
      if ( (expression_flags & SDS_PARSE_NO_ACTIONS) == 0 )
        add_statement_expression((int)condition);
    }
    else if ( !no_effect_reported )
    {
      ccm_pragma_warning(&no_effect_warning);
    }
    expect_token(TOKEN_SEMICOLON);
  }
  return result_flags;
}

static unsigned int parse_named_statement(unsigned int statement_flags, unsigned int controlled_statement)
{
  SdsGotoLabel *label_record;
  int next_token_value;
  int result_flags = 0;
  int label_entry;
  int label_symbol;
  unsigned int label_flags;

  next_token_value = next_token();
  if ( next_token_value == TOKEN_COLON )
  {
    label_flags = clear_unreachable_statement(statement_flags);
    label_record = find_label_record(&identifier_text);
    if ( label_record->state == SDS_GOTO_LABEL_DEFINED )
    {
      report_error_with_text(str_statement_label_already_use, (int)&identifier_text);
    }
    else
    {
      if ( (label_flags & SDS_PARSE_NO_ACTIONS) == 0 )
      {
        bb_beg();
        label_entry = *ccm_create_internal_symbol(&label_symbol, &identifier_text, SDS_SYMBOL_USER_LABEL, 0);
        ((SdsSymbol *)label_entry)->generated_label = 0;
        ((SdsSymbol *)label_entry)->flags &= ~SDS_SYMBOL_SOURCE_LABEL;
        ((SdsSymbol *)label_entry)->label_source_position = token_position;
        labels_used = 1;
        add_label_action((unsigned int *)current_block, label_symbol);
      }
      define_label_here(label_record, label_flags);
      if ( (label_flags & SDS_PARSE_NO_ACTIONS) == 0 )
      {
        current_block->flags |= SDS_BLOCK_ENDED;
        bb_beg();
      }
    }
    if ( listing_open )
      listing_note_label(&identifier_text, 1);
    return statement(label_flags | controlled_statement);
  }
  if (next_token_value == TOKEN_LEFT_PAREN && name_in_list(&identifier_text))
    result_flags = SDS_STATEMENT_UNREACHABLE;
  return parse_expression_or_declaration_statement(statement_flags, TOKEN_IDENTIFIER,
                                                   next_token_value, result_flags);
}

static unsigned int parse_break_statement(unsigned int statement_flags)
{
  int result_flags = 0;
  int label_symbol;
  int body_flags;

  result_flags = SDS_STATEMENT_UNREACHABLE;
  if ( (statement_flags & SDS_STATEMENT_UNREACHABLE) == 0 )
    result_flags |= SDS_STATEMENT_HAS_BREAK;
  if ( (statement_flags & SDS_PARSE_ALLOW_BREAK) != 0 )
  {
    if ( (statement_flags & SDS_PARSE_NO_ACTIONS) == 0 )
    {
      body_flags = scope_bytes_above((unsigned short)break_scope_depth);
      if ( body_flags )
        cxx_emit_scope_destructors(body_flags);
      place_new_label(SDS_SYMBOL_BREAK_STATEMENT);
      label_symbol = new_label_symbol(SDS_SYMBOL_INTERNAL_BRANCH_LABEL);
      queue_statement_jump(&break_jumps, label_symbol);
    }
  }
  else
  {
    ccm_raw_template_message(str_break_found_outside_all_switches);
  }
  expect_token(TOKEN_SEMICOLON);
  return result_flags;
}

static unsigned int parse_case_statement(unsigned int statement_flags, unsigned int controlled_statement)
{
  SdsExpression *case_expression;
  int warning_argument_1;
  int warning_argument_2;
  int case_count_before;
  int case_value_extended;
  int case_width_mask;
  int case_sign_mask;
  SdsExpression *node;
  char case_duplicate;
  SdsSwitchCaseChunk *case_chunk;
  unsigned int case_index;
  SdsSourceBranchTable *case_switch_table;
  SdsSwitchCaseChunk *case_scan;
  int case_value;
  SdsExpression *condition;
  SdsTypeHeader target_type;

  do
  {
    statement_flags = clear_unreachable_statement(statement_flags);
    if ( compiler_options.dialect && scope_initializer_counts[block_nesting_depth] )
      ccm_raw_template_message(str_jump_past_initializer);
    case_expression = parse_expression(0);
    condition = decay_operand(case_expression);
    expect_token(TOKEN_COLON);
    if ( (statement_flags & SDS_PARSE_ALLOW_CASE) != 0 )
    {
      if ( condition->opcode == EXPR_CONSTANT && ccm_header_is_integer(&condition->type_header) )
      {
        case_switch_table = active_switch.table;
        condition = backend_convert_expression_type(condition, &active_switch.case_type);
        case_value = condition->value_or_left;
        if ( case_switch_table->case_width > case_switch_table->selector_width
          && !(active_switch.case_unsigned
             ? fits_unsigned(case_value, case_switch_table->selector_width)
             : fits_signed(case_value, case_switch_table->selector_width)) )
        {
          if ( (statement_flags & SDS_PARSE_NO_ACTIONS) == 0 )
          {
            node = active_switch.block->branch_expression;
            active_switch.value = backend_convert_expression_type(node, &active_switch.case_type);
            active_switch.block->branch_expression = active_switch.value;
          }
          if ( warning_enabled(compiler_options.additional_warning_level, unreachable_case_warning, warning_argument_1, warning_argument_2) )
            report_warning_with_values(unreachable_case_warning, case_value, case_value);
        }
        copy_type_header(&target_type, &active_switch.case_type);
        target_type.kind_qualifiers |= CCM1Q_TYPE_UNSIGNED;
        condition = backend_convert_expression_type(condition, &target_type);
        case_value = condition->value_or_left;
        case_chunk = case_switch_table->last_target_chunk;
        case_scan = case_switch_table->targets;
        case_duplicate = 0;
        while ( !case_duplicate && case_scan )
        {
          for ( case_index = 0; case_scan->count > case_index && case_scan->entries[case_index].value != case_value; ++case_index )
            ;
          if ( case_scan->count > case_index )
            case_duplicate = 1;
          case_scan = case_scan->next;
        }
        if ( case_duplicate )
        {
          ccm_raw_template_message(str_case_value_or_default_already_us);
        }
        else
        {
          if ( (statement_flags & SDS_PARSE_NO_ACTIONS) == 0 )
            bb_beg();
          if ( !case_chunk || case_chunk->count == SDS_SWITCH_CASES_PER_CHUNK )
          {
            allocate_block128(&case_scan);
            case_scan->next = 0;
            case_scan->count = 0;
            case_switch_table = active_switch.table;
            if ( case_chunk )
            {
              case_switch_table->last_target_chunk = case_scan;
              case_chunk->next = case_scan;
            }
            else
            {
              case_switch_table->last_target_chunk = case_scan;
              case_switch_table->targets = case_switch_table->last_target_chunk;
            }
            case_chunk = case_scan;
          }
          case_chunk->entries[case_chunk->count].target = (int)current_block;
          case_chunk->entries[case_chunk->count++].value = case_value;
          case_switch_table = active_switch.table;
          case_switch_table->combined_case_bits |= case_value;
          case_count_before = case_switch_table->case_count;
          case_switch_table->case_count = case_count_before + 1;
          if ( case_count_before )
          {
            if ( case_switch_table->minimum > (unsigned int)case_value )
              case_switch_table->minimum = case_value;
            if ( case_switch_table->maximum < (unsigned int)case_value )
              case_switch_table->maximum = case_value;
            case_width_mask = low_bit_masks[case_switch_table->case_width];
            case_sign_mask = sign_bit_masks[case_switch_table->case_width];
            case_value_extended = case_value & case_width_mask;
            if ( (case_value & case_width_mask & case_sign_mask) != 0 )
              case_value_extended |= ~case_width_mask;
            if ( case_switch_table->signed_minimum > case_value_extended )
              case_switch_table->signed_minimum = case_value_extended;
            if ( case_switch_table->signed_maximum < case_value_extended )
              case_switch_table->signed_maximum = case_value_extended;
          }
          else
          {
            case_switch_table->maximum = case_value;
            case_switch_table->minimum = case_switch_table->maximum;
            case_switch_table->signed_maximum = case_value;
            case_switch_table->signed_minimum = case_switch_table->signed_maximum;
          }
          if ( (statement_flags & SDS_PARSE_NO_ACTIONS) == 0 )
          {
            place_new_label(SDS_SYMBOL_CASE_LABEL);
            record_switch_case_value(case_value);
            add_predecessors((int)current_block, 1);
          }
          if ( controlled_statement )
            statement_flags |= SDS_PARSE_CONTROLLED_STATEMENT;
        }
      }
      else
      {
        ccm_raw_template_message(str_case_value_must_be_a_constant_in);
      }
    }
    else
    {
      ccm_raw_template_message(str_case_or_default_found_outside_al);
    }
  }
  while ( next_token() == TOKEN_KEYWORD_CASE );
  unget_token();
  return statement(statement_flags);
}

static unsigned int parse_continue_statement(unsigned int statement_flags)
{
  int result_flags = 0;
  int label_symbol;
  int body_flags;
  unsigned int continue_flags;

  continue_flags = warn_and_clear_unreachable_statement(statement_flags);
  result_flags = SDS_STATEMENT_UNREACHABLE;
  if ( (continue_flags & SDS_PARSE_ALLOW_CONTINUE) != 0 )
  {
    if ( (continue_flags & SDS_PARSE_NO_ACTIONS) == 0 )
    {
      body_flags = scope_bytes_above((unsigned short)continue_scope_depth);
      if ( body_flags )
        cxx_emit_scope_destructors(body_flags);
      place_new_label(SDS_SYMBOL_CONTINUE_STATEMENT);
      label_symbol = new_label_symbol(SDS_SYMBOL_INTERNAL_BRANCH_LABEL);
      queue_statement_jump(&continue_jumps, label_symbol);
    }
  }
  else
  {
    ccm_raw_template_message(str_continue_found_outside_all_loops);
  }
e_statement_semicolon:
  expect_token(TOKEN_SEMICOLON);
  return result_flags;
}

static unsigned int parse_default_statement(unsigned int statement_flags)
{
  unsigned int default_flags;

  default_flags = clear_unreachable_statement(statement_flags);
  if ( compiler_options.dialect && scope_initializer_counts[block_nesting_depth] )
    ccm_raw_template_message(str_jump_past_initializer);
  expect_token(TOKEN_COLON);
  if ( (default_flags & SDS_PARSE_ALLOW_CASE) != 0 )
  {
    if ( switch_default_seen )
    {
      ccm_raw_template_message(str_case_value_or_default_already_us);
    }
    else if ( (default_flags & SDS_PARSE_NO_ACTIONS) == 0 )
    {
      bb_beg();
      set_jump_target((int)active_switch.block, (int)current_block);
      place_new_label(SDS_SYMBOL_DEFAULT_CASE);
    }
    switch_default_seen = 1;
  }
  else
  {
    ccm_raw_template_message(str_case_or_default_found_outside_al);
  }
  return statement(default_flags);
}

static unsigned int parse_do_statement(unsigned int statement_flags)
{
  SdsExpression *do_test_negated;
  SdsExpression *do_test_condition;
  int do_back_branch;
  int do_back_target;
  SdsAction *do_reserved_label;
  SdsStatementJumpList saved_break_jumps;
  unsigned char constant_truth;
  SdsExpression *condition;
  int result_flags = 0;
  short saved_continue_depth;
  int condition_constant;
  short saved_break_depth;
  int label_symbol;
  SdsStatementJumpList saved_continue_jumps;
  int body_flags;
  int branch_block;
  unsigned int do_flags;

  statement_kinds_seen |= SDS_INLINE_BODY_LOOP;
  do_flags = clear_unreachable_statement(statement_flags);
  if ( (do_flags & SDS_PARSE_NO_ACTIONS) == 0 )
  {
    save_jump_list(&break_jumps, &saved_break_jumps);
    save_jump_list(&continue_jumps, &saved_continue_jumps);
    saved_break_depth = break_scope_depth;
    saved_continue_depth = continue_scope_depth;
    continue_scope_depth = block_nesting_depth;
    break_scope_depth = block_nesting_depth;
    branch_block = bb_beg();
    place_new_label(SDS_SYMBOL_DO_STATEMENT);
    do_reserved_label = add_label_action((unsigned int *)current_block, 0);
  }
  body_flags = statement((do_flags & (SDS_PARSE_NO_ACTIONS | SDS_PARSE_ALLOW_CASE))
                        | SDS_PARSE_ALLOW_BREAK | SDS_PARSE_ALLOW_CONTINUE);
  if ( compiler_options.dialect && (body_flags & SDS_STATEMENT_IS_DECLARATION) != 0 )
    report_error_with_text(str_statement_after_cannot_be_d, (int)keyword_do_text);
  if ( next_token() == TOKEN_KEYWORD_WHILE )
  {
    if ( compiler_options.dialect )
      cxx_begin_full_expression();
    condition = parse_parenthesized_condition(0);
    expect_token(TOKEN_SEMICOLON);
    if ( compiler_options.dialect )
      cxx_convert_condition(&condition, 2);
  }
  else
  {
    unget_token();
    report_syntax_error(str_missing_while_for_do_stateme);
    condition = make_int_constant(0);
  }
  condition_constant = constant_condition(condition, &constant_truth);
  if ( condition_constant && constant_truth && (body_flags & SDS_STATEMENT_HAS_BREAK) == 0 )
    result_flags = SDS_STATEMENT_UNREACHABLE;
  if ( (do_flags & SDS_PARSE_NO_ACTIONS) == 0 )
  {
    continue_jumps.target = (SdsSourceFlowBlock *)bb_beg();
    patch_jumps(&continue_jumps);
    place_new_label(SDS_SYMBOL_DO_TEST);
    label_symbol = new_label_symbol(SDS_SYMBOL_INTERNAL_BRANCH_LABEL);
    do_reserved_label->payload = label_symbol;
    do_back_target = branch_block;
    do_test_negated = make_logical_not(condition);
    do_test_condition = make_logical_not(do_test_negated);
    do_back_branch = bb_ebcc((ccm1q_expression_view *)do_test_condition);
    set_jump_target(do_back_branch, do_back_target);
    break_jumps.target = (SdsSourceFlowBlock *)bb_beg();
    patch_jumps(&break_jumps);
    restore_jump_list(&break_jumps, &saved_break_jumps);
    restore_jump_list(&continue_jumps, &saved_continue_jumps);
    break_scope_depth = saved_break_depth;
    continue_scope_depth = saved_continue_depth;
  }
  return result_flags;
}

static unsigned int parse_for_statement(unsigned int statement_flags, unsigned int controlled_statement)
{
  SdsExpression *for_init_expression;
  int for_init_checked;
  SdsExpression *for_condition_expression;
  SdsExpression *for_increment_expression;
  SdsExpression *for_condition_copy;
  SdsExpression *for_copy_negated;
  SdsExpression *for_copy_condition;
  SdsExpression *for_back_negated;
  SdsExpression *for_back_condition;
  int for_back_branch;
  int for_back_target;
  int for_body_unreached;
  SdsSymbol *for_init_label;
  SdsSymbol *for_init_tail;
  unsigned int for_break_label;
  int for_declares;
  int increment_position;
  unsigned int for_test_label;
  unsigned int for_continue_label;
  int frame_bytes_before;
  SdsStatementJumpList saved_break_jumps;
  unsigned char constant_truth;
  SdsExpression *condition;
  int result_flags = 0;
  short saved_continue_depth;
  int condition_constant;
  short saved_break_depth;
  SdsExpression *increment;
  int join_block;
  int label_symbol;
  SdsStatementJumpList saved_continue_jumps;
  int body_flags;
  int branch_block;
  unsigned int for_flags;

  for_declares = 0;
  statement_kinds_seen |= SDS_INLINE_BODY_LOOP;
  if ( (statement_flags & SDS_PARSE_NO_ACTIONS) == 0 )
  {
    save_jump_list(&break_jumps, &saved_break_jumps);
    save_jump_list(&continue_jumps, &saved_continue_jumps);
    saved_break_depth = break_scope_depth;
    saved_continue_depth = continue_scope_depth;
    continue_scope_depth = block_nesting_depth;
    break_scope_depth = block_nesting_depth;
  }
  expect_token(TOKEN_LEFT_PAREN);
  if ( peek_token() == TOKEN_SEMICOLON )
  {
    if ( (statement_flags & SDS_PARSE_NO_ACTIONS) == 0 )
      place_new_label(SDS_SYMBOL_FOR_INITIALIZER);
  }
  else
  {
    statement_flags = warn_and_clear_unreachable_statement(statement_flags);
    no_effect_reported = 0;
    if ( compiler_options.dialect && cxx_declaration_follows(0, 0) )
    {
      for_declares = 1;
      statement_kinds_seen |= SDS_INLINE_BODY_DECLARATION;
      frame_bytes_before = local_frame_bytes;
      if ( controlled_statement )
      {
        enter_block_scope(1);
        if ( (statement_flags & SDS_PARSE_NO_ACTIONS) == 0 )
        {
          add_scope_begin();
          label_symbol = place_new_label(SDS_SYMBOL_SCOPE_ENTRY);
          ((SdsSymbol *)label_symbol)->label_source_position = 0;
        }
      }
      if ( (statement_flags & SDS_PARSE_NO_ACTIONS) == 0 )
      {
        for_init_tail = internal_symbol_tail;
        for_init_label = (SdsSymbol *)place_new_label(SDS_SYMBOL_FOR_INITIALIZER);
      }
      if ( declaration_statement((statement_flags & SDS_STATEMENT_UNREACHABLE) == 0 ? 4 : 2, 1) )
      {
        statement_flags &= ~SDS_STATEMENT_UNREACHABLE;
        if ( !controlled_statement )
          ++scope_initializer_counts[block_nesting_depth];
      }
      if ( (statement_flags & SDS_PARSE_NO_ACTIONS) == 0 && controlled_statement && internal_symbol_tail != for_init_label )
      {
        for_init_tail->next = for_init_label->next;
        internal_symbol_tail->next = for_init_label;
        for_init_label->next = 0;
        internal_symbol_tail = for_init_label;
      }
      if ( (statement_flags & SDS_PARSE_NO_ACTIONS) == 0 && frame_bytes_before != local_frame_bytes )
        scope_frame_bytes[block_nesting_depth] = local_frame_bytes + scope_frame_bytes[block_nesting_depth] - frame_bytes_before;
    }
    else
    {
      if ( (statement_flags & SDS_PARSE_NO_ACTIONS) == 0 )
        place_new_label(SDS_SYMBOL_FOR_INITIALIZER);
      if ( compiler_options.dialect )
        cxx_begin_full_expression();
      for_init_expression = parse_expression(0);
      for_init_checked = check_const_assignments((int)for_init_expression);
      condition = effects_of(for_init_checked);
      if ( compiler_options.dialect && cxx_temporaries_pending )
        cxx_destroy_temporaries(&condition, 0);
      if ( condition )
      {
        if ( (statement_flags & SDS_PARSE_NO_ACTIONS) == 0 )
          add_statement_expression((int)condition);
      }
      else if ( !no_effect_reported )
      {
        ccm_pragma_warning(&no_effect_warning);
      }
    }
  }
  if ( !for_declares )
    expect_token(TOKEN_SEMICOLON);
  for_flags = clear_unreachable_statement(statement_flags);
  if ( peek_token() == TOKEN_SEMICOLON )
  {
    condition = make_int_constant(1u);
  }
  else
  {
    if ( compiler_options.dialect )
      cxx_begin_full_expression();
    for_condition_expression = parse_expression(0);
    condition = (SdsExpression *)check_const_assignments((int)for_condition_expression);
    if ( compiler_options.dialect )
      cxx_convert_condition(&condition, 2);
  }
  condition_constant = constant_condition(condition, &constant_truth);
  if ( (for_flags & SDS_PARSE_NO_ACTIONS) == 0 )
    for_test_label = new_label_symbol(SDS_SYMBOL_FOR_TEST);
  expect_token(TOKEN_SEMICOLON);
  if ( peek_token() == TOKEN_RIGHT_PAREN )
  {
    increment = 0;
  }
  else
  {
    no_effect_reported = 0;
    if ( compiler_options.dialect )
      cxx_begin_full_expression();
    for_increment_expression = parse_expression(0);
    increment = effects_of((int)for_increment_expression);
    if ( compiler_options.dialect && cxx_temporaries_pending )
      cxx_destroy_temporaries((SdsExpression **)&increment, 0);
    if ( !increment && !no_effect_reported )
      ccm_pragma_warning(&no_effect_warning);
  }
  increment_position = token_position;
  if ( (for_flags & SDS_PARSE_NO_ACTIONS) == 0 )
  {
    for_continue_label = new_label_symbol(SDS_SYMBOL_FOR_CONTINUE);
    for_break_label = new_label_symbol(SDS_SYMBOL_INTERNAL_BRANCH_LABEL);
  }
  expect_token(TOKEN_RIGHT_PAREN);
  if ( (for_flags & SDS_PARSE_NO_ACTIONS) == 0 )
  {
    if ( condition_constant && constant_truth )
    {
      add_label_action((unsigned int *)current_block, for_test_label);
      add_label_action((unsigned int *)current_block, for_break_label);
    }
    else
    {
      if ( condition_constant )
      {
        ccm1q_record_existing((int)current_block);
      }
      else
      {
        for_condition_copy = copy_expression_tree(condition);
        for_copy_negated = make_logical_not(for_condition_copy);
        for_copy_condition = make_logical_not(for_copy_negated);
        ccm1q_set_node_record(current_block, for_copy_condition);
      }
      branch_block = (int)current_block;
    }
    join_block = bb_beg();
  }
  if ( peek_token() == TOKEN_SEMICOLON )
  {
    next_token();
    if ( condition_constant )
    {
      if ( constant_truth )
      {
        result_flags = SDS_STATEMENT_UNREACHABLE;
      }
      else if ( warning_enabled(compiler_options.additional_warning_level, &no_effect_warning) )
      {
        ccm_pragma_warning(&no_effect_warning);
      }
    }
    if ( (for_flags & SDS_PARSE_NO_ACTIONS) == 0 )
      place_new_label(SDS_SYMBOL_EMPTY_STATEMENT);
  }
  else
  {
    if ( !condition_constant || constant_truth )
      for_body_unreached = 0;
    else
      for_body_unreached = SDS_STATEMENT_UNREACHABLE;
    body_flags = statement(for_body_unreached | (for_flags & (SDS_PARSE_NO_ACTIONS | SDS_PARSE_ALLOW_CASE))
                           | SDS_PARSE_CONTROLLED_STATEMENT | SDS_PARSE_ALLOW_BREAK | SDS_PARSE_ALLOW_CONTINUE);
    if ( compiler_options.dialect && (body_flags & SDS_STATEMENT_IS_DECLARATION) != 0 )
      report_error_with_text(str_statement_after_cannot_be_d, (int)keyword_for_text);
    if ( condition_constant && constant_truth && (body_flags & SDS_STATEMENT_HAS_BREAK) == 0 )
      result_flags = SDS_STATEMENT_UNREACHABLE;
  }
  if ( (for_flags & SDS_PARSE_NO_ACTIONS) == 0 )
  {
    continue_jumps.target = (SdsSourceFlowBlock *)bb_beg();
    patch_jumps(&continue_jumps);
    add_label_action((unsigned int *)current_block, for_continue_label);
    label_symbol = place_new_label(SDS_SYMBOL_FOR_INCREMENT);
    ((SdsSymbol *)label_symbol)->label_source_position = 0;
    place_new_label(SDS_SYMBOL_INTERNAL_BRANCH_LABEL);
    if ( increment )
      add_statement_expression((int)increment);
  }
  push_diagnostic_position(increment_position);
  check_const_assignments((int)increment);
  pop_diagnostic_position();
  if ( for_declares && controlled_statement )
    leave_block_scope(1);
  if ( (for_flags & SDS_PARSE_NO_ACTIONS) == 0 )
  {
    if ( !condition_constant || !constant_truth )
    {
      bb_beg();
      set_jump_target(branch_block, (int)current_block);
      add_label_action((unsigned int *)current_block, for_test_label);
      add_label_action((unsigned int *)current_block, for_break_label);
    }
    if ( condition_constant )
    {
      if ( constant_truth )
      {
        ccm1q_record_existing((int)current_block);
        set_jump_target((int)current_block, join_block);
      }
    }
    else
    {
      for_back_target = join_block;
      for_back_negated = make_logical_not(condition);
      for_back_condition = make_logical_not(for_back_negated);
      for_back_branch = bb_ebcc((ccm1q_expression_view *)for_back_condition);
      set_jump_target(for_back_branch, for_back_target);
    }
    break_jumps.target = (SdsSourceFlowBlock *)bb_beg();
    patch_jumps(&break_jumps);
    if ( for_declares && controlled_statement )
    {
      frame_bytes_before = local_frame_bytes - frame_bytes_before;
      if ( frame_bytes_before )
      {
        cxx_emit_scope_destructors(frame_bytes_before);
        scope_frame_bytes[block_nesting_depth] -= frame_bytes_before;
        local_frame_bytes -= frame_bytes_before;
      }
      add_scope_end();
      label_symbol = place_new_label(SDS_SYMBOL_SCOPE_EXIT);
      ((SdsSymbol *)label_symbol)->label_source_position = 0;
    }
    restore_jump_list(&break_jumps, &saved_break_jumps);
    restore_jump_list(&continue_jumps, &saved_continue_jumps);
    break_scope_depth = saved_break_depth;
    continue_scope_depth = saved_continue_depth;
  }
  return result_flags;
}

static unsigned int parse_goto_statement(unsigned int statement_flags)
{
  SdsGotoLabel *goto_label_record;
  SdsPendingGoto *pending_goto;
  int result_flags = 0;
  int label_symbol;
  unsigned int goto_flags;

  statement_kinds_seen |= SDS_INLINE_BODY_GOTO;
  goto_flags = warn_and_clear_unreachable_statement(statement_flags);
  result_flags = SDS_STATEMENT_UNREACHABLE;
  if ( next_token() == TOKEN_IDENTIFIER )
  {
    copy_token_name();
    expect_token(TOKEN_SEMICOLON);
    if ( (goto_flags & SDS_PARSE_NO_ACTIONS) == 0 )
    {
      place_new_label(SDS_SYMBOL_GOTO_STATEMENT);
      label_symbol = new_label_symbol(SDS_SYMBOL_INTERNAL_BRANCH_LABEL);
      close_with_labelled_jump((int)current_block, label_symbol);
    }
    goto_label_record = find_label_record(&identifier_text);
    if ( goto_label_record->state == SDS_GOTO_LABEL_DEFINED )
    {
      if ( (goto_flags & SDS_PARSE_NO_ACTIONS) == 0 )
        set_jump_target((int)current_block, (int)goto_label_record->target);
      if ( compiler_options.dialect )
        cxx_note_defined_goto(goto_label_record, goto_flags);
    }
    else
    {
      pending_goto = allocate_pending_goto();
      pending_goto->source = current_block;
      pending_goto->scope_mark = compiler_options.dialect ? cxx_current_scope_mark() : 0;
      pending_goto->next = goto_label_record->pending;
      goto_label_record->pending = pending_goto;
    }
    if ( (goto_flags & SDS_PARSE_NO_ACTIONS) == 0 )
      bb_beg();
    if ( listing_open )
      listing_note_label(&identifier_text, 0);
  }
  else
  {
    report_syntax_error(str_goto_needs_label_identifier);
  }
  return result_flags;
}

static unsigned int parse_if_statement(unsigned int statement_flags)
{
  SdsExpression *if_false_condition;
  int else_body_unreached;
  int then_body_unreached;
  unsigned char constant_truth;
  SdsExpression *condition;
  int result_flags = 0;
  int condition_constant;
  int join_block;
  int body_flags;
  int branch_block;
  unsigned int if_flags;

  statement_kinds_seen |= SDS_INLINE_BODY_CONDITIONAL;
  if_flags = warn_and_clear_unreachable_statement(statement_flags);
  if ( (if_flags & SDS_PARSE_NO_ACTIONS) == 0 )
    place_new_label(SDS_SYMBOL_IF_STATEMENT);
  if ( compiler_options.dialect )
    cxx_begin_full_expression();
  condition = parse_parenthesized_condition(0);
  if ( compiler_options.dialect )
    cxx_convert_condition(&condition, 2);
  condition_constant = constant_condition(condition, &constant_truth);
  if ( (if_flags & SDS_PARSE_NO_ACTIONS) == 0 )
  {
    if ( condition_constant )
    {
      if ( constant_truth )
      {
        branch_block = 0;
      }
      else
      {
        ccm1q_record_existing((int)current_block);
        branch_block = (int)current_block;
      }
    }
    else
    {
      if_false_condition = make_logical_not(condition);
      branch_block = bb_ebcc((ccm1q_expression_view *)if_false_condition);
    }
    bb_beg();
  }
  if ( !condition_constant || constant_truth )
    then_body_unreached = 0;
  else
    then_body_unreached = SDS_STATEMENT_UNREACHABLE;
  body_flags = statement(then_body_unreached | if_flags | SDS_PARSE_CONTROLLED_STATEMENT);
  if ( (body_flags & SDS_STATEMENT_IS_DECLARATION) != 0 )
  {
    report_error_with_text(str_statement_after_cannot_be_d, (int)keyword_if_text);
    body_flags &= ~SDS_STATEMENT_IS_DECLARATION;
  }
  result_flags = body_flags;
  if ( next_token() == TOKEN_KEYWORD_ELSE )
  {
    if ( (if_flags & SDS_PARSE_NO_ACTIONS) == 0 )
    {
      if ( (result_flags & SDS_STATEMENT_UNREACHABLE) != 0 )
      {
        join_block = 0;
      }
      else
      {
        ccm1q_record_existing((int)current_block);
        join_block = (int)current_block;
      }
      bb_beg();
      set_jump_target(branch_block, (int)current_block);
      branch_block = join_block;
    }
    if ( (if_flags & SDS_PARSE_NO_ACTIONS) == 0 )
      place_new_label(SDS_SYMBOL_ELSE_BRANCH);
    if ( condition_constant && constant_truth )
      else_body_unreached = SDS_STATEMENT_UNREACHABLE;
    else
      else_body_unreached = 0;
    body_flags = statement(else_body_unreached | if_flags | SDS_PARSE_CONTROLLED_STATEMENT);
    if ( (body_flags & SDS_STATEMENT_IS_DECLARATION) != 0 )
    {
      report_error_with_text(str_statement_after_cannot_be_d, (int)keyword_else_text);
      body_flags &= ~SDS_STATEMENT_IS_DECLARATION;
    }
    result_flags = (unsigned char)result_flags & (unsigned char)body_flags & SDS_STATEMENT_UNREACHABLE | (result_flags | body_flags) & ~SDS_STATEMENT_UNREACHABLE;
  }
  else
  {
    unget_token();
    if ( !condition_constant || !constant_truth )
      result_flags &= ~SDS_STATEMENT_UNREACHABLE;
  }
  if ( (if_flags & SDS_PARSE_NO_ACTIONS) == 0 && branch_block )
  {
    bb_beg();
    set_jump_target(branch_block, (int)current_block);
  }
  return result_flags;
}

static unsigned int parse_return_statement(unsigned int statement_flags)
{
  SdsSymbol *constructed_object;
  SdsExpression *constructed_object_node;
  SdsExpression *return_expression;
  int return_scope_bytes;
  SdsTypeHeader returned_type;
  int returned_class_object;
  SdsTypeHeader destination;
  SdsExpression *condition;
  int result_flags = 0;
  int body_flags;
  unsigned int return_flags;

  return_flags = warn_and_clear_unreachable_statement(statement_flags);
  result_flags = SDS_STATEMENT_UNREACHABLE;
  if ( next_token() == TOKEN_SEMICOLON )
  {
    condition = 0;
    body_flags = scope_bytes_above(-1);
    if ( (return_flags & SDS_PARSE_NO_ACTIONS) == 0 && body_flags )
      cxx_emit_scope_destructors(body_flags);
    if ( compiler_options.dialect )
    {
      if ( !returns_void && (!cxx_function_record || (((const SdsSymbol *)cxx_function_record)->member_function_flags & SDS_MEMBER_CONSTRUCTOR) == 0) )
        ccm_raw_template_message(str_missing_return_expression);
    }
    else if ( returns_void || returns_plain_int )
    {
      if ( returns_plain_int && warning_enabled(compiler_options.additional_warning_level, &implicit_int_return_warning) )
      {
        report_warning_with_text(&implicit_int_return_warning, (int)current_function_symbol->name);
      }
    }
    else
    {
      report_message_0x12(str_return_without_expression);
    }
    if ( compiler_options.dialect && cxx_function_record && (((const SdsSymbol *)cxx_function_record)->member_function_flags & SDS_MEMBER_DESTRUCTOR) != 0 )
      cxx_finish_destructor_body();
    if ( (return_flags & SDS_PARSE_NO_ACTIONS) == 0 )
    {
      place_new_label(SDS_SYMBOL_RETURN_STATEMENT);
      if ( returns_void || !return_in_memory )
      {
        if ( compiler_options.dialect && cxx_function_record && (((const SdsSymbol *)cxx_function_record)->member_function_flags & SDS_MEMBER_CONSTRUCTOR) != 0 )
        {
          constructed_object = cxx_this_symbol();
          constructed_object_node = make_variable_node((int)constructed_object);
          condition = make_indirection(constructed_object_node);
        }
        bb_eret(condition);
      }
      else
      {
        return_memory_without_value((int)current_block);
      }
      bb_beg();
    }
  }
  else
  {
    unget_token();
    if ( compiler_options.dialect )
      cxx_begin_full_expression();
    return_expression = parse_expression(0);
    condition = (SdsExpression *)check_const_assignments((int)return_expression);
    expect_token(TOKEN_SEMICOLON);
    if ( returns_void )
    {
      ccm_raw_template_message(str_void_function_cannot_return_a_va);
    }
    else if ( compiler_options.dialect && cxx_function_record && (((const SdsSymbol *)cxx_function_record)->flags & SDS_MEMBER_NO_VALUE_RETURN) != 0 )
    {
      ccm_raw_template_message(str_constructor_cannot_return_a_valu);
    }
    else
    {
      if ( (return_flags & SDS_PARSE_NO_ACTIONS) == 0 )
        place_new_label(SDS_SYMBOL_RETURN_STATEMENT);
      if ( derivation_has_kind8(&return_type) )
      {
        ccm_header_base_step(&return_type, &destination);
        if ( ccm_qualifier_test(&destination, CCM1Q_TYPE_CONST, SDS_DERIVATION_CONST) || !ccm_qualifier_test(&condition->type_header, CCM1Q_TYPE_CONST, SDS_DERIVATION_CONST) )
        {
          copy_type_header(&returned_type, condition);
          returned_class_object = (int)cxx_find_indirection_operand(condition);
          if ( returned_class_object
            && !types_assignable(&destination, &returned_type, 32)
            && (type_base_code(&destination) != 10
             || type_base_code(&returned_type) != 10
             || !pointer_targets_compatible(&returned_type, &destination)) )
          {
            condition = backend_convert_expression_type(condition, &return_type);
          }
        }
        else
        {
          report_message_0x12(str_trying_to_return_const_as_a_non);
        }
        condition = cxx_convert_reference_return(&return_type, condition, 0);
      }
      else
      {
        condition = convert_for_assignment(&return_type, condition, 0);
      }
      if ( condition )
      {
        if ( compiler_options.dialect )
        {
          return_scope_bytes = scope_bytes_above(-1);
          cxx_return_with_cleanup(&condition, return_scope_bytes);
        }
        else if ( return_in_memory )
        {
          condition = make_address_node(&condition->type_header);
        }
      }
      else
      {
        condition = make_int_constant(0);
      }
      if ( (return_flags & SDS_PARSE_NO_ACTIONS) != 0 && !statement_kinds_seen )
      {
        append_expression_sequence((SdsExpression **)&single_expression_record, condition);
        statement_kinds_seen |= SDS_INLINE_BODY_RETURN_EXPRESSION;
      }
      if ( (return_flags & SDS_PARSE_NO_ACTIONS) == 0 )
      {
        bb_eret(condition);
        bb_beg();
      }
    }
  }
  return result_flags;
}

static unsigned int parse_switch_statement(unsigned int statement_flags)
{
  char switch_type_bytes;
  char case_type_bytes;
  unsigned int fold_index;
  SdsSwitchCaseChunk *fold_chunk;
  SdsTypeHeader switch_value_type;
  int bit_width;
  int saved_default_seen;
  SdsSwitchParseState saved_switch;
  SdsSourceBranchTable *switch_table_record;
  SdsStatementJumpList saved_break_jumps;
  SdsExpression *condition;
  int result_flags = 0;
  SdsTypeHeader target_type;
  short saved_break_depth;
  int body_flags;
  unsigned int switch_flags;

  statement_kinds_seen |= SDS_INLINE_BODY_SWITCH;
  switch_flags = warn_and_clear_unreachable_statement(statement_flags);
  if ( (switch_flags & SDS_PARSE_NO_ACTIONS) == 0 )
    place_new_label(SDS_SYMBOL_SWITCH_STATEMENT);
  if ( compiler_options.dialect )
    cxx_begin_full_expression();
  condition = parse_parenthesized_condition(0);
  if ( compiler_options.dialect )
    cxx_convert_condition(&condition, 3);
  copy_type_header(&target_type, condition);
  if ( !ccm_header_is_integer(&target_type) )
  {
    ccm_raw_template_message(str_switch_expression_must_have_inte);
    condition = make_int_constant(0);
    target_type.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
    target_type.derivation_count = 0;
  }
  if ( (target_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_BIT_FIELD )
  {
    target_type.kind_qualifiers = bit_field_kind_code(&target_type);
    target_type.derivation_count = 0;
    condition = backend_convert_expression_type(condition, &target_type);
  }
  saved_switch = active_switch;
  saved_default_seen = switch_default_seen;
  switch_default_seen = 0;
  if ( (switch_flags & SDS_PARSE_NO_ACTIONS) == 0 )
  {
    save_jump_list(&break_jumps, &saved_break_jumps);
    saved_break_depth = break_scope_depth;
    break_scope_depth = block_nesting_depth;
  }
  allocate_switch_table(&switch_table_record);
  active_switch.table = switch_table_record;
  if ( (switch_flags & SDS_PARSE_NO_ACTIONS) == 0 )
    switch_table_record->selector_symbol = (SdsSymbol *)new_label_symbol(SDS_SYMBOL_SWITCH_SELECTOR_MARKER);
  switch_table_record->targets = 0;
  switch_table_record->last_target_chunk = 0;
  switch_table_record->combined_case_bits = 0;
  switch_table_record->case_count = 0;
  switch_table_record->mode = reset_current_mode();
  switch_table_record->forced_strategy = take_pending_mode_flag();
  if ( (switch_flags & SDS_PARSE_NO_ACTIONS) != 0 )
  {
    active_switch.value = condition;
    active_switch.block = current_block;
  }
  else
  {
    bb_esw(switch_table_record, condition);
    active_switch.value = current_block->branch_expression;
    active_switch.block = current_block;
    bb_beg();
  }
  active_switch.case_type.kind_qualifiers = arithmetic_conversion_code(&target_type, &target_type);
  active_switch.case_type.derivation_count = 0;
  active_switch.case_unsigned = target_type.kind_qualifiers & CCM1Q_TYPE_UNSIGNED;
  switch_type_bytes = backend_type_size_bytes(&target_type);
  switch_table_record->selector_width = 8 * switch_type_bytes;
  case_type_bytes = backend_type_size_bytes(&active_switch.case_type);
  switch_table_record->case_width = 8 * case_type_bytes;
  if ( !compiler_options.dialect || peek_token() == TOKEN_LEFT_BRACE )
  {
    body_flags = statement((switch_flags & (SDS_PARSE_NO_ACTIONS | SDS_PARSE_ALLOW_CONTINUE))
                           | SDS_PARSE_CONTROLLED_STATEMENT | SDS_STATEMENT_UNREACHABLE
                           | SDS_PARSE_ALLOW_CASE | SDS_PARSE_ALLOW_BREAK);
  }
  else
  {
    if ( ++block_nesting_depth == 64 )
      ccm_template_error(str_blknest_2);
    scope_initializer_counts[block_nesting_depth] = 0;
    body_flags = statement((switch_flags & (SDS_PARSE_NO_ACTIONS | SDS_PARSE_ALLOW_CONTINUE))
                           | SDS_PARSE_CONTROLLED_STATEMENT | SDS_STATEMENT_UNREACHABLE
                           | SDS_PARSE_ALLOW_CASE | SDS_PARSE_ALLOW_BREAK);
    --block_nesting_depth;
  }
  if ( compiler_options.dialect && (body_flags & SDS_STATEMENT_IS_DECLARATION) != 0 )
    report_error_with_text(str_statement_after_cannot_be_d, (int)str_switch);
  if ( (switch_flags & SDS_PARSE_NO_ACTIONS) == 0 )
  {
    break_jumps.target = (SdsSourceFlowBlock *)bb_beg();
    patch_jumps(&break_jumps);
  }
  if ( !switch_default_seen )
  {
    if ( (switch_flags & SDS_PARSE_NO_ACTIONS) == 0 )
      set_jump_target((int)active_switch.block, (int)current_block);
    body_flags |= SDS_STATEMENT_HAS_BREAK;
  }
  copy_type_header(&switch_value_type, active_switch.value);
  bit_width = 8 * backend_type_size_bytes(&switch_value_type);
  if ( switch_table_record->selector_width == bit_width && switch_table_record->case_width > bit_width )
  {
    for ( fold_chunk = switch_table_record->targets; fold_chunk; fold_chunk = fold_chunk->next )
    {
      for ( fold_index = 0; fold_chunk->count > fold_index; ++fold_index )
        fold_chunk->entries[fold_index].value = fold_to_width(fold_chunk->entries[fold_index].value, bit_width, 0);
    }
    switch_table_record->case_width = bit_width;
    switch_table_record->combined_case_bits = fold_to_width(switch_table_record->combined_case_bits, bit_width, 0);
    switch_table_record->minimum = fold_to_width(switch_table_record->minimum, bit_width, 0);
    switch_table_record->maximum = fold_to_width(switch_table_record->maximum, bit_width, 0);
  }
  if ( (switch_flags & SDS_PARSE_NO_ACTIONS) == 0 )
  {
    restore_jump_list(&break_jumps, &saved_break_jumps);
    break_scope_depth = saved_break_depth;
  }
  switch_default_seen = saved_default_seen;
  active_switch = saved_switch;
  if ( (body_flags & SDS_STATEMENT_UNREACHABLE) != 0 && (body_flags & SDS_STATEMENT_HAS_BREAK) == 0 )
    result_flags = SDS_STATEMENT_UNREACHABLE;
  if ( (switch_flags & SDS_PARSE_NO_ACTIONS) == 0 )
    place_new_label(SDS_SYMBOL_SWITCH_EXIT);
  return result_flags;
}

static unsigned int parse_while_statement(unsigned int statement_flags)
{
  SdsExpression *while_test_negated;
  SdsExpression *while_test_condition;
  SdsExpression *while_condition_copy;
  SdsExpression *while_copy_negated;
  SdsExpression *while_copy_condition;
  SdsExpression *while_back_negated;
  SdsExpression *while_back_condition;
  int while_back_branch;
  int while_back_target;
  int while_body_unreached;
  int while_body_block;
  int while_test_branch;
  unsigned int test_label;
  SdsAction *reserved_label;
  SdsStatementJumpList saved_break_jumps;
  unsigned char constant_truth;
  SdsExpression *condition;
  int result_flags = 0;
  short saved_continue_depth;
  int condition_constant;
  short saved_break_depth;
  int label_symbol;
  SdsStatementJumpList saved_continue_jumps;
  int body_flags;
  int branch_block;
  unsigned int while_flags;

  statement_kinds_seen |= SDS_INLINE_BODY_LOOP;
  while_flags = clear_unreachable_statement(statement_flags);
  if ( (while_flags & SDS_PARSE_NO_ACTIONS) == 0 )
  {
    save_jump_list(&break_jumps, &saved_break_jumps);
    save_jump_list(&continue_jumps, &saved_continue_jumps);
    saved_break_depth = break_scope_depth;
    saved_continue_depth = continue_scope_depth;
    continue_scope_depth = block_nesting_depth;
    break_scope_depth = block_nesting_depth;
    test_label = new_label_symbol(SDS_SYMBOL_WHILE_TEST);
  }
  if ( compiler_options.dialect )
    cxx_begin_full_expression();
  condition = parse_parenthesized_condition(0);
  if ( compiler_options.dialect )
    cxx_convert_condition(&condition, 2);
  condition_constant = constant_condition(condition, &constant_truth);
  if ( peek_token() == TOKEN_SEMICOLON )
  {
    next_token();
    if ( (while_flags & SDS_PARSE_NO_ACTIONS) == 0 )
    {
      place_new_label(SDS_SYMBOL_EMPTY_STATEMENT);
      bb_beg();
      add_label_action((unsigned int *)current_block, test_label);
    }
    if ( condition_constant )
    {
      if ( constant_truth )
      {
        result_flags = SDS_STATEMENT_UNREACHABLE;
        if ( (while_flags & SDS_PARSE_NO_ACTIONS) == 0 )
        {
          ccm1q_record_existing((int)current_block);
          set_jump_target((int)current_block, (int)current_block);
        }
      }
      else if ( warning_enabled(compiler_options.additional_warning_level, &no_effect_warning) )
      {
        ccm_pragma_warning(&no_effect_warning);
      }
    }
    else if ( (while_flags & SDS_PARSE_NO_ACTIONS) == 0 )
    {
      while_body_block = (int)current_block;
      while_test_negated = make_logical_not(condition);
      while_test_condition = make_logical_not(while_test_negated);
      while_test_branch = bb_ebcc((ccm1q_expression_view *)while_test_condition);
      set_jump_target(while_test_branch, while_body_block);
    }
    if ( (while_flags & SDS_PARSE_NO_ACTIONS) == 0 )
    {
      bb_beg();
      reserved_label = add_label_action((unsigned int *)current_block, 0);
    }
  }
  else
  {
    if ( (while_flags & SDS_PARSE_NO_ACTIONS) == 0 )
    {
      if ( condition_constant )
      {
        bb_beg();
        continue_jumps.target = current_block;
        add_label_action((unsigned int *)current_block, test_label);
        reserved_label = add_label_action((unsigned int *)current_block, 0);
        if ( !constant_truth )
          queue_statement_jump(&break_jumps, 0);
      }
      else
      {
        while_condition_copy = copy_expression_tree(condition);
        while_copy_negated = make_logical_not(while_condition_copy);
        while_copy_condition = make_logical_not(while_copy_negated);
        queue_conditional_statement_jump(&continue_jumps, while_copy_condition);
      }
      bb_beg();
      branch_block = (int)current_block;
    }
    if ( !condition_constant || constant_truth )
      while_body_unreached = 0;
    else
      while_body_unreached = SDS_STATEMENT_UNREACHABLE;
    body_flags = statement(while_body_unreached | (while_flags & (SDS_PARSE_NO_ACTIONS | SDS_PARSE_ALLOW_CASE))
                           | SDS_PARSE_CONTROLLED_STATEMENT | SDS_PARSE_ALLOW_BREAK | SDS_PARSE_ALLOW_CONTINUE);
    if ( compiler_options.dialect && (body_flags & SDS_STATEMENT_IS_DECLARATION) != 0 )
      report_error_with_text(str_statement_after_cannot_be_d, (int)str_while);
    if ( condition_constant )
    {
      if ( constant_truth && (body_flags & SDS_STATEMENT_HAS_BREAK) == 0 )
        result_flags = SDS_STATEMENT_UNREACHABLE;
      if ( (while_flags & SDS_PARSE_NO_ACTIONS) == 0 )
        queue_statement_jump(&continue_jumps, 0);
    }
    else if ( (while_flags & SDS_PARSE_NO_ACTIONS) == 0 )
    {
      continue_jumps.target = (SdsSourceFlowBlock *)bb_beg();
      patch_jumps(&continue_jumps);
      add_label_action((unsigned int *)current_block, test_label);
      reserved_label = add_label_action((unsigned int *)current_block, 0);
      while_back_target = branch_block;
      while_back_negated = make_logical_not(condition);
      while_back_condition = make_logical_not(while_back_negated);
      while_back_branch = bb_ebcc((ccm1q_expression_view *)while_back_condition);
      set_jump_target(while_back_branch, while_back_target);
    }
    if ( (while_flags & SDS_PARSE_NO_ACTIONS) == 0 )
    {
      break_jumps.target = (SdsSourceFlowBlock *)bb_beg();
      patch_jumps(&break_jumps);
    }
  }
  if ( (while_flags & SDS_PARSE_NO_ACTIONS) == 0 )
  {
    label_symbol = place_new_label(SDS_SYMBOL_WHILE_EXIT);
    ((SdsSymbol *)label_symbol)->label_source_position = 0;
    label_symbol = new_label_symbol(SDS_SYMBOL_INTERNAL_BRANCH_LABEL);
    reserved_label->payload = label_symbol;
    restore_jump_list(&break_jumps, &saved_break_jumps);
    restore_jump_list(&continue_jumps, &saved_continue_jumps);
    break_scope_depth = saved_break_depth;
    continue_scope_depth = saved_continue_depth;
  }
  return result_flags;
}

static unsigned int parse_asm_keyword_statement(unsigned int statement_flags)
{
  int result_flags = 0;
  unsigned int asm_flags;

  statement_kinds_seen |= SDS_INLINE_BODY_OTHER_ACTION;
  asm_flags = clear_unreachable_statement(statement_flags);
  if ( (asm_flags & SDS_PARSE_NO_ACTIONS) == 0 )
  {
    bb_beg();
    place_new_label(SDS_SYMBOL_ASM_STATEMENT);
  }
  parse_asm_statement(1, asm_flags & SDS_PARSE_NO_ACTIONS);
  expect_token(TOKEN_SEMICOLON);
  if ( (asm_flags & SDS_PARSE_NO_ACTIONS) == 0 )
    bb_beg();
  return result_flags;
}

unsigned int statement(int parse_flags)
{
  unsigned int controlled_statement = parse_flags & SDS_PARSE_CONTROLLED_STATEMENT;
  unsigned int statement_flags = parse_flags & ~SDS_PARSE_CONTROLLED_STATEMENT;
  int result_flags;
  int token;

  if ((unsigned int)++poll_break_counter >= 5)
    poll_break();
  if (identifier_pending) {
    identifier_pending = 0;
    return parse_named_statement(statement_flags, controlled_statement);
  }
  token = next_token();
  switch (token) {
    case TOKEN_SEMICOLON:
      if (!(statement_flags & SDS_PARSE_NO_ACTIONS))
        place_new_label(SDS_SYMBOL_EMPTY_STATEMENT);
      return statement_flags & SDS_STATEMENT_UNREACHABLE;
    case TOKEN_LEFT_BRACE:
      unget_token();
      enter_block_scope(1);
      if (++block_nesting_depth == 64)
        ccm_template_error(str_blknest);
      result_flags = compound_statement(statement_flags);
      --block_nesting_depth;
      leave_block_scope(1);
      return result_flags;
    case TOKEN_KEYWORD_BREAK:
      return parse_break_statement(statement_flags);
    case TOKEN_KEYWORD_CASE:
      return parse_case_statement(statement_flags, controlled_statement);
    case TOKEN_KEYWORD_CONTINUE:
      return parse_continue_statement(statement_flags);
    case TOKEN_KEYWORD_DEFAULT:
      return parse_default_statement(statement_flags);
    case TOKEN_KEYWORD_DO:
      return parse_do_statement(statement_flags);
    case TOKEN_KEYWORD_FOR:
      return parse_for_statement(statement_flags, controlled_statement);
    case TOKEN_KEYWORD_GOTO:
      return parse_goto_statement(statement_flags);
    case TOKEN_KEYWORD_IF:
      return parse_if_statement(statement_flags);
    case TOKEN_KEYWORD_RETURN:
      return parse_return_statement(statement_flags);
    case TOKEN_KEYWORD_SWITCH:
      return parse_switch_statement(statement_flags);
    case TOKEN_KEYWORD_WHILE:
      return parse_while_statement(statement_flags);
    case TOKEN_KEYWORD_ASM:
      return parse_asm_keyword_statement(statement_flags);
    case TOKEN_IDENTIFIER:
      copy_token_name();
      name_lookup_cache.depth = -1;
      return parse_named_statement(statement_flags, controlled_statement);
    case TOKEN_RIGHT_BRACE:
      unget_token();
      ccm_raw_template_message(str_statement_expected_use_for_n);
      return 0;
    default:
      return parse_expression_or_declaration_statement(statement_flags, token, TOKEN_NONE, 0);
  }
}
