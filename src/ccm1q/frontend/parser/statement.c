#include "compiler_abi.h"
#include "ir_action_codes.h"
#include "scanner_tokens.h"
#include "options_file.h"
extern int poll_break();
extern int poll_break_counter;
extern int identifier_pending;
extern int next_token();
extern unsigned int __cdecl clear_unreachable_statement(int);
extern int __cdecl find_label_record(char *Source);
extern char identifier_text;
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_statement_label_already_use[];
extern int bb_beg();
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int);
extern int token_position;
extern char labels_used;
extern SdsAction *__cdecl add_label_action(unsigned int *, unsigned int);
extern int current_block;
extern int __cdecl define_label_here(int, int);
extern int __cdecl listing_note_label(char *Buffer, int);
extern char listing_open;
extern int __cdecl name_in_list(char *Str2);
extern int unget_token();
extern char no_effect_reported;
extern int cxx_declaration_seen;
extern int local_frame_bytes;
extern short scope_initializer_counts[64];
extern int block_nesting_depth;
extern int __cdecl declaration_statement(int, int);
extern int statement_kinds_seen;
extern short scope_frame_bytes[64];
extern unsigned int __cdecl warn_and_clear_unreachable_statement(int);
extern int cxx_begin_full_expression(void);
extern SdsExpression *__cdecl parse_expression(int);
extern int __cdecl check_const_assignments(int);
extern SdsExpression *__cdecl effects_of(int);
extern SdsExpression *__cdecl cxx_destroy_temporaries(SdsExpression **, int);
extern int cxx_temporaries_pending;
extern unsigned int __cdecl place_new_label(int);
extern void __cdecl append_expression_sequence(SdsExpression **, SdsExpression *);
extern int single_expression_record;
extern SdsAction *__cdecl add_statement_expression(int);
extern char __cdecl ccm_pragma_warning(char *Source);
extern char no_effect_warning;
extern int __cdecl expect_token(int);
extern int __cdecl cxx_declaration_follows(int, int);
extern unsigned int *__cdecl enter_block_scope(int);
extern int __cdecl ccm_template_error(char *Source);
extern char str_blknest[];
extern int __cdecl compound_statement(int);
extern void __cdecl leave_block_scope(int);
extern int __cdecl scope_bytes_above(int);
extern short break_scope_depth;
extern void __cdecl cxx_emit_scope_destructors(int);
extern int __cdecl new_label_symbol(int);
extern int __cdecl ccm1q_prepare_record(unsigned int *, int);
extern int break_jumps;
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_break_found_outside_all_switches[];
extern char str_jump_past_initializer[];
extern SdsExpression *__cdecl decay_operand(SdsExpression *source);
extern int switch_table;
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsTypeHeader switch_case_type;
extern int switch_block;
extern int switch_value;
extern int __cdecl report_warning_with_values(char *Format, int, int);
extern char unreachable_case_warning[];
extern int warning_enabled(int, char *, ...);
extern char switch_case_unsigned;
extern int __cdecl fits_unsigned(int, int);
extern int __cdecl fits_signed(int, int);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern char str_case_value_or_default_already_us[];
extern int *__cdecl allocate_block128(int *);
extern int low_bit_masks[34];
extern int sign_bit_masks[34];
extern int __cdecl record_switch_case_value(int);
extern int __cdecl add_predecessors(int, int);
extern char str_case_value_must_be_a_constant_in[];
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern char str_case_or_default_found_outside_al[];
extern short continue_scope_depth;
extern int continue_jumps;
extern char str_continue_found_outside_all_loops[];
extern void __cdecl set_jump_target(int, int);
extern int switch_default_seen;
extern unsigned int *__cdecl save_jump_list(unsigned int *, unsigned int *);
extern char str_statement_after_cannot_be_d[];
extern char keyword_do_text[];
extern int __cdecl parse_parenthesized_condition(int);
extern void __cdecl cxx_convert_condition(SdsExpression **, char);
extern int __cdecl report_syntax_error(char *Source);
extern char str_missing_while_for_do_stateme[];
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern int __cdecl constant_condition(int, unsigned char *);
extern int continue_block;
extern unsigned int *__cdecl patch_jumps(unsigned int *, int);
extern SdsExpression *__cdecl make_logical_not(SdsExpression *);
extern int __cdecl bb_ebcc(ccm1q_expression_view *);
extern int break_block;
extern int __cdecl restore_jump_list(unsigned int *, unsigned int *);
extern SdsAction *add_scope_begin();
extern int internal_symbol_tail;
extern int peek_token();
extern int __cdecl ccm1q_record_existing(int);
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
extern int __cdecl ccm1q_set_node_record(int, ccm1q_expression_view *C);
extern char keyword_for_text[];
extern int __cdecl push_diagnostic_position(int);
extern int pop_diagnostic_position();
extern SdsAction *add_scope_end();
extern char *copy_token_name();
extern int __cdecl close_with_labelled_jump(int, int);
extern void __cdecl cxx_note_defined_goto(const void *label_record, unsigned int statement_flags);
extern int *__cdecl allocate_pending_goto(int *);
extern int cxx_current_scope_mark(void);
extern char str_goto_needs_label_identifier[];
extern char keyword_if_text[];
extern char keyword_else_text[];
extern char str_missing_return_expression[];
extern char returns_void;
extern int cxx_function_record;
extern int current_function_symbol;
extern int __cdecl report_warning_with_text(char *Format, int);
extern char implicit_int_return_warning;
extern char returns_plain_int;
extern int __cdecl report_message_0x12(char *Source);
extern char str_return_without_expression[];
extern void cxx_finish_destructor_body(void);
extern SdsSymbol *__cdecl cxx_this_symbol(void);
extern SdsExpression *__cdecl make_variable_node(int);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern int __cdecl bb_eret(SdsExpression *);
extern unsigned int __cdecl return_memory_without_value(int);
extern int return_in_memory;
extern char str_void_function_cannot_return_a_va[];
extern char str_constructor_cannot_return_a_valu[];
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsTypeHeader return_type;
extern SdsExpression *__cdecl cxx_find_indirection_operand(const SdsExpression *);
extern int __cdecl types_assignable(unsigned int *, unsigned int *, int);
extern int __cdecl type_base_code(SdsTypeHeader *type_header);
extern int __cdecl pointer_targets_compatible(SdsTypeHeader *, SdsTypeHeader *);
extern char str_trying_to_return_const_as_a_non[];
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern SdsExpression *__cdecl cxx_convert_reference_return(SdsTypeHeader *target, SdsExpression *value, int argument_index);
extern SdsExpression *__cdecl convert_for_assignment(SdsTypeHeader *first_type, SdsExpression *node, int);
extern int __cdecl derivation_has_kind8(SdsTypeHeader *type_header);
extern void __cdecl cxx_return_with_cleanup(SdsExpression **, int);
extern SdsExpression *__cdecl make_address_node(SdsTypeHeader *source);
extern char str_switch_expression_must_have_inte[];
extern unsigned char __cdecl bit_field_kind_code(SdsTypeHeader *type_header);
extern int *__cdecl allocate_switch_table(int *);
extern int reset_current_mode();
extern int take_pending_mode_flag();
extern unsigned int *__cdecl bb_esw(int, SdsExpression *);
extern int __cdecl arithmetic_conversion_code(SdsTypeHeader *first_type, SdsTypeHeader *second_type);
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern char str_blknest_2[];
extern char str_switch[];
extern unsigned int __cdecl fold_to_width(unsigned int value_word, int bit_width, int signed_requested);
extern SdsExpression *__cdecl ccm1q_prepare_node_record(unsigned int *, ccm1q_expression_view *C);
extern char str_while[];
extern int __cdecl parse_asm_statement(char, int);
extern int name_lookup_cache[];
extern char str_statement_expected_use_for_n[];
unsigned int __cdecl statement(int parse_flags);

unsigned int __cdecl statement(int parse_flags)
{
  SdsExpression *if_false_condition;
  SdsExpression *while_test_negated;
  SdsExpression *while_test_condition;
  SdsExpression *while_condition_copy;
  SdsExpression *while_copy_negated;
  SdsExpression *while_copy_condition;
  SdsExpression *while_back_negated;
  SdsExpression *while_back_condition;
  int while_back_branch;
  SdsExpression *do_test_negated;
  SdsExpression *do_test_condition;
  int do_back_branch;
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
  char switch_type_bytes;
  char case_type_bytes;
  unsigned int folded_case_bits;
  unsigned int folded_case_minimum;
  unsigned int folded_case_maximum;
  SdsExpression *case_expression;
  int constructed_object;
  SdsExpression *constructed_object_node;
  SdsExpression *return_expression;
  int return_scope_bytes;
  SdsExpression *expression_tree;
  int expression_checked;
  int while_back_target;
  int do_back_target;
  int for_back_target;
  int warning_argument_1;
  int warning_argument_2;
  int case_count_before;
  int for_body_unreached;
  int while_body_unreached;
  int else_body_unreached;
  int then_body_unreached;
  int label_record;
  unsigned int *pending_goto_slot;
  int pending_label;
  int goto_label_record;
  unsigned int *pending_goto;
  SdsTypeHeader returned_type;
  int returned_class_object;
  SdsTypeHeader destination;
  int case_value_extended;
  int case_width_mask;
  int case_sign_mask;
  SdsExpression *node;
  char case_duplicate;
  int *case_chunk_scan;
  int *case_chunk;
  unsigned int case_index;
  int case_switch_table;
  int *case_scan;
  unsigned int *folded_chunk;
  unsigned int fold_index;
  unsigned int *fold_chunk;
  SdsTypeHeader switch_value_type;
  int bit_width;
  int saved_default_seen;
  unsigned char saved_switch_state[24];
  int switch_table_record;
  int switch_record;
  unsigned int *for_init_label;
  unsigned int *for_init_tail;
  unsigned int for_break_label;
  int for_declares;
  int increment_position;
  unsigned int for_test_label;
  unsigned int for_continue_label;
  SdsAction *do_reserved_label;
  int while_body_block;
  int while_test_branch;
  unsigned int test_label;
  SdsAction *reserved_label;
  int frame_bytes_before;
  unsigned int saved_break_jumps[2];
  char constant_truth[4];
  int case_value;
  SdsTypeHeader *condition;
  int next_token_value;
  int token;
  int result_flags;
  short saved_continue_depth;
  SdsTypeHeader target_type;
  SdsTypeHeader *case_node;
  int loop_body_flag;
  int condition_constant;
  int label_entry;
  short saved_break_depth;
  SdsExpression *increment;
  int join_block;
  int label_symbol;
  unsigned int saved_continue_jumps[2];
  int body_flags;
  int branch_block;
  unsigned int statement_flags;
  unsigned int if_flags;
  short while_flags;
  short do_flags;
  short for_flags;
  short switch_flags;
  unsigned int default_flags;
  short continue_flags;
  unsigned int return_flags;
  unsigned int goto_flags;
  short asm_flags;
  unsigned int label_flags;
  unsigned int expression_flags;

  result_flags = 0;
  if ( (unsigned int)++poll_break_counter >= 5 )
    poll_break();
  loop_body_flag = parse_flags & 0x100;
  statement_flags = parse_flags & 0xFFFFFEFF;
  if ( identifier_pending )
  {
    token = TOKEN_IDENTIFIER;
    identifier_pending = 0;
read_label_colon:
    next_token_value = next_token();
    if ( next_token_value == TOKEN_COLON )
    {
      label_flags = clear_unreachable_statement(statement_flags);
      label_record = find_label_record(&identifier_text);
      if ( *(unsigned char *)(label_record + 8) == 1 )
      {
        report_error_with_text(str_statement_label_already_use, (int)&identifier_text);
      }
      else
      {
        if ( (label_flags & 0x200) == 0 )
        {
          bb_beg();
          label_entry = *ccm_create_internal_symbol(&label_symbol, &identifier_text, 20, 0);
          *(unsigned int *)(label_entry + 12) = 0;
          *(unsigned int *)(label_entry + 8) &= ~4u;
          *(unsigned short *)(label_entry + 18) = token_position;
          labels_used = 1;
          add_label_action((unsigned int *)current_block, label_symbol);
        }
        define_label_here(label_record, label_flags);
        if ( (label_flags & 0x200) == 0 )
        {
          *(unsigned int *)(current_block + 4) |= 8u;
          bb_beg();
        }
      }
      if ( listing_open )
        listing_note_label(&identifier_text, 1);
      return statement(label_flags | (loop_body_flag == 0 ? 0 : 0x100));
    }
    else
    {
      if ( next_token_value == TOKEN_LEFT_PAREN && name_in_list(&identifier_text) )
        result_flags = 64;
parse_declaration_or_expression:
      unget_token();
      no_effect_reported = 0;
      if ( compiler_options.dialect && cxx_declaration_follows(token == TOKEN_IDENTIFIER, next_token_value) )
      {
        if ( token == TOKEN_IDENTIFIER )
          cxx_declaration_seen = 1;
        frame_bytes_before = local_frame_bytes;
        if ( declaration_statement((statement_flags & SDS_STATEMENT_UNREACHABLE) == 0 ? 4 : 2, 0) )
          ++scope_initializer_counts[block_nesting_depth];
        result_flags |= 0x80u;
        statement_kinds_seen |= 0x80u;
        if ( (statement_flags & 0x200) == 0 && frame_bytes_before != local_frame_bytes )
          scope_frame_bytes[block_nesting_depth] = local_frame_bytes + scope_frame_bytes[block_nesting_depth] - frame_bytes_before;
      }
      else
      {
        expression_flags = warn_and_clear_unreachable_statement(statement_flags);
        if ( compiler_options.dialect )
          cxx_begin_full_expression();
        expression_tree = parse_expression(token == TOKEN_IDENTIFIER);
        expression_checked = check_const_assignments((int)expression_tree);
        condition = (SdsTypeHeader *)effects_of(expression_checked);
        if ( compiler_options.dialect && cxx_temporaries_pending )
          cxx_destroy_temporaries((SdsExpression **)&condition, 0);
        if ( (expression_flags & 0x200) == 0 )
          place_new_label(35);
        if ( condition )
        {
          if ( (expression_flags & 0x200) != 0 && !statement_kinds_seen )
            append_expression_sequence((SdsExpression **)&single_expression_record, (SdsExpression *)condition);
          if ( (expression_flags & 0x200) == 0 )
            add_statement_expression((int)condition);
        }
        else if ( !no_effect_reported )
        {
          ccm_pragma_warning(&no_effect_warning);
        }
        expect_token(TOKEN_SEMICOLON);
      }
    }
  }
  else
  {
    token = next_token();
    switch ( token )
    {
      case TOKEN_SEMICOLON:
        result_flags = statement_flags & SDS_STATEMENT_UNREACHABLE;
        if ( (statement_flags & 0x200) == 0 )
          place_new_label(33);
        return result_flags;
      case TOKEN_LEFT_BRACE:
        unget_token();
        enter_block_scope(1);
        if ( ++block_nesting_depth == 64 )
          ccm_template_error(str_blknest);
        result_flags = compound_statement(statement_flags);
        --block_nesting_depth;
        leave_block_scope(1);
        return result_flags;
      case TOKEN_KEYWORD_BREAK:
        result_flags = 64;
        if ( (statement_flags & SDS_STATEMENT_UNREACHABLE) == 0 )
          result_flags |= 2u;
        if ( (statement_flags & 2) != 0 )
        {
          if ( (statement_flags & 0x200) == 0 )
          {
            body_flags = scope_bytes_above((unsigned short)break_scope_depth);
            if ( body_flags )
              cxx_emit_scope_destructors(body_flags);
            place_new_label(70);
            label_symbol = new_label_symbol(80);
            ccm1q_prepare_record(&break_jumps, label_symbol);
          }
        }
        else
        {
          ccm_raw_template_message(str_break_found_outside_all_switches);
        }
        goto consume_statement_semicolon;
      case TOKEN_KEYWORD_CASE:
        do
        {
          statement_flags = clear_unreachable_statement(statement_flags);
          if ( compiler_options.dialect && scope_initializer_counts[block_nesting_depth] )
            ccm_raw_template_message(str_jump_past_initializer);
          case_expression = parse_expression(0);
          condition = (SdsTypeHeader *)decay_operand(case_expression);
          expect_token(TOKEN_COLON);
          if ( (statement_flags & 4) != 0 )
          {
            case_node = condition;
            if ( CCM1Q_LOW_U8(condition[1].derivation_index) == 8 && ccm_header_is_integer(case_node) )
            {
              case_switch_table = switch_table;
              condition = (SdsTypeHeader *)backend_convert_expression_type((SdsExpression *)condition, &switch_case_type);
              case_value = (int)condition[3].derivation_table;
              if ( *(char *)(case_switch_table + 87) > *(char *)(case_switch_table + 86)
                && !(switch_case_unsigned
                   ? fits_unsigned(case_value, *(char *)(case_switch_table + 86))
                   : fits_signed(case_value, *(char *)(case_switch_table + 86))) )
              {
                if ( (statement_flags & 0x200) == 0 )
                {
                  node = *(SdsExpression **)(switch_block + 48);
                  switch_value = (int)backend_convert_expression_type(node, &switch_case_type);
                  *(unsigned int *)(switch_block + 48) = switch_value;
                }
                if ( warning_enabled(compiler_options.additional_warning_level, unreachable_case_warning, warning_argument_1, warning_argument_2) )
                  report_warning_with_values(unreachable_case_warning, case_value, case_value);
              }
              copy_words8(&target_type, &switch_case_type);
              target_type.kind_qualifiers |= CCM1Q_TYPE_UNSIGNED;
              condition = (SdsTypeHeader *)backend_convert_expression_type((SdsExpression *)condition, &target_type);
              case_value = (int)condition[3].derivation_table;
              case_chunk = *(int **)(case_switch_table + 8);
              case_scan = *(int **)(case_switch_table + 4);
              case_duplicate = 0;
              while ( !case_duplicate && case_scan )
              {
                case_chunk_scan = case_scan;
                for ( case_index = 0; case_chunk_scan[1] > case_index && case_chunk_scan[2 * case_index + 2] != case_value; ++case_index )
                  ;
                if ( case_chunk_scan[1] > case_index )
                  case_duplicate = 1;
                case_scan = (int *)*case_scan;
              }
              if ( case_duplicate )
              {
                ccm_raw_template_message(str_case_value_or_default_already_us);
              }
              else
              {
                if ( (statement_flags & 0x200) == 0 )
                  bb_beg();
                if ( !case_chunk || case_chunk[1] == 15 )
                {
                  allocate_block128((int *)&case_scan);
                  case_chunk_scan = case_scan;
                  *case_scan = 0;
                  case_chunk_scan[1] = 0;
                  case_switch_table = switch_table;
                  if ( case_chunk )
                  {
                    *(unsigned int *)(case_switch_table + 8) = case_scan;
                    *case_chunk = (int)case_scan;
                  }
                  else
                  {
                    *(unsigned int *)(case_switch_table + 8) = case_scan;
                    *(unsigned int *)(case_switch_table + 4) = *(unsigned int *)(case_switch_table + 8);
                  }
                  case_chunk = case_scan;
                }
                case_chunk_scan = case_chunk;
                case_chunk[2 * case_chunk[1] + 3] = current_block;
                case_chunk_scan[2 * case_chunk_scan[1]++ + 2] = case_value;
                case_switch_table = switch_table;
                *(unsigned int *)(switch_table + 32) |= case_value;
                case_count_before = *(unsigned int *)(case_switch_table + 20);
                *(unsigned int *)(case_switch_table + 20) = case_count_before + 1;
                if ( case_count_before )
                {
                  if ( *(unsigned int *)(case_switch_table + 12) > (unsigned int)case_value )
                    *(unsigned int *)(case_switch_table + 12) = case_value;
                  if ( *(unsigned int *)(case_switch_table + 16) < (unsigned int)case_value )
                    *(unsigned int *)(case_switch_table + 16) = case_value;
                  case_width_mask = low_bit_masks[*(char *)(case_switch_table + 87)];
                  case_sign_mask = sign_bit_masks[*(char *)(case_switch_table + 87)];
                  case_value_extended = case_value & case_width_mask;
                  if ( (case_value & case_width_mask & case_sign_mask) != 0 )
                    case_value_extended |= ~case_width_mask;
                  if ( (signed int)*(unsigned int *)(case_switch_table + 24) > (signed int)case_value_extended )
                    *(unsigned int *)(case_switch_table + 24) = case_value_extended;
                  if ( (signed int)*(unsigned int *)(case_switch_table + 28) < (signed int)case_value_extended )
                    *(unsigned int *)(case_switch_table + 28) = case_value_extended;
                }
                else
                {
                  *(unsigned int *)(case_switch_table + 16) = case_value;
                  *(unsigned int *)(case_switch_table + 12) = *(unsigned int *)(case_switch_table + 16);
                  *(unsigned int *)(case_switch_table + 28) = case_value;
                  *(unsigned int *)(case_switch_table + 24) = *(unsigned int *)(case_switch_table + 28);
                }
                if ( (statement_flags & 0x200) == 0 )
                {
                  place_new_label(56);
                  record_switch_case_value(case_value);
                  add_predecessors(current_block, 1);
                }
                if ( loop_body_flag )
                  statement_flags |= 0x100u;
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
      case TOKEN_KEYWORD_CONTINUE:
        continue_flags = warn_and_clear_unreachable_statement(statement_flags);
        result_flags = 64;
        if ( (continue_flags & 8) != 0 )
        {
          if ( (continue_flags & 0x200) == 0 )
          {
            body_flags = scope_bytes_above((unsigned short)continue_scope_depth);
            if ( body_flags )
              cxx_emit_scope_destructors(body_flags);
            place_new_label(68);
            label_symbol = new_label_symbol(80);
            ccm1q_prepare_record(&continue_jumps, label_symbol);
          }
        }
        else
        {
          ccm_raw_template_message(str_continue_found_outside_all_loops);
        }
consume_statement_semicolon:
        expect_token(TOKEN_SEMICOLON);
        return result_flags;
      case TOKEN_KEYWORD_DEFAULT:
        default_flags = clear_unreachable_statement(statement_flags);
        if ( compiler_options.dialect && scope_initializer_counts[block_nesting_depth] )
          ccm_raw_template_message(str_jump_past_initializer);
        expect_token(TOKEN_COLON);
        if ( (default_flags & 4) != 0 )
        {
          if ( switch_default_seen )
          {
            ccm_raw_template_message(str_case_value_or_default_already_us);
          }
          else if ( (default_flags & 0x200) == 0 )
          {
            bb_beg();
            set_jump_target(switch_block, current_block);
            place_new_label(44);
          }
          switch_default_seen = 1;
        }
        else
        {
          ccm_raw_template_message(str_case_or_default_found_outside_al);
        }
        return statement(default_flags);
      case TOKEN_KEYWORD_DO:
        statement_kinds_seen |= 8u;
        do_flags = clear_unreachable_statement(statement_flags);
        if ( (do_flags & 0x200) == 0 )
        {
          save_jump_list(&break_jumps, saved_break_jumps);
          save_jump_list(&continue_jumps, saved_continue_jumps);
          saved_break_depth = break_scope_depth;
          saved_continue_depth = continue_scope_depth;
          continue_scope_depth = block_nesting_depth;
          break_scope_depth = block_nesting_depth;
          branch_block = bb_beg();
          place_new_label(39);
          do_reserved_label = add_label_action((unsigned int *)current_block, 0);
        }
        body_flags = statement(do_flags & 0x204 | 0xA);
        if ( compiler_options.dialect && (body_flags & 0x80u) != 0 )
          report_error_with_text(str_statement_after_cannot_be_d, (int)keyword_do_text);
        if ( next_token() == TOKEN_KEYWORD_WHILE )
        {
          if ( compiler_options.dialect )
            cxx_begin_full_expression();
          condition = (SdsTypeHeader *)parse_parenthesized_condition(0);
          expect_token(TOKEN_SEMICOLON);
          if ( compiler_options.dialect )
            cxx_convert_condition((SdsExpression **)&condition, 2);
        }
        else
        {
          unget_token();
          report_syntax_error(str_missing_while_for_do_stateme);
          condition = (SdsTypeHeader *)make_int_constant(0);
        }
        condition_constant = constant_condition((int)condition, constant_truth);
        if ( condition_constant && constant_truth[0] && (body_flags & 2) == 0 )
          result_flags = 64;
        if ( (do_flags & 0x200) == 0 )
        {
          continue_block = bb_beg();
          patch_jumps((unsigned int *)continue_jumps, continue_block);
          place_new_label(67);
          label_symbol = new_label_symbol(80);
          do_reserved_label->payload = label_symbol;
          do_back_target = branch_block;
          do_test_negated = make_logical_not((SdsExpression *)condition);
          do_test_condition = make_logical_not(do_test_negated);
          do_back_branch = bb_ebcc((ccm1q_expression_view *)do_test_condition);
          set_jump_target(do_back_branch, do_back_target);
          break_block = bb_beg();
          patch_jumps((unsigned int *)break_jumps, break_block);
          restore_jump_list(&break_jumps, saved_break_jumps);
          restore_jump_list(&continue_jumps, saved_continue_jumps);
          break_scope_depth = saved_break_depth;
          continue_scope_depth = saved_continue_depth;
        }
        return result_flags;
      case TOKEN_KEYWORD_FOR:
        for_declares = 0;
        statement_kinds_seen |= 8u;
        if ( (statement_flags & 0x200) == 0 )
        {
          save_jump_list(&break_jumps, saved_break_jumps);
          save_jump_list(&continue_jumps, saved_continue_jumps);
          saved_break_depth = break_scope_depth;
          saved_continue_depth = continue_scope_depth;
          continue_scope_depth = block_nesting_depth;
          break_scope_depth = block_nesting_depth;
        }
        expect_token(TOKEN_LEFT_PAREN);
        if ( peek_token() == TOKEN_SEMICOLON )
        {
          if ( (statement_flags & 0x200) == 0 )
            place_new_label(40);
        }
        else
        {
          statement_flags = warn_and_clear_unreachable_statement(statement_flags);
          no_effect_reported = 0;
          if ( compiler_options.dialect && cxx_declaration_follows(0, 0) )
          {
            for_declares = 1;
            statement_kinds_seen |= 0x80u;
            frame_bytes_before = local_frame_bytes;
            if ( loop_body_flag )
            {
              enter_block_scope(1);
              if ( (statement_flags & 0x200) == 0 )
              {
                add_scope_begin();
                label_symbol = place_new_label(18);
                *(unsigned short *)(label_symbol + 18) = 0;
              }
            }
            if ( (statement_flags & 0x200) == 0 )
            {
              for_init_tail = (unsigned int *)internal_symbol_tail;
              for_init_label = (unsigned int *)place_new_label(40);
            }
            if ( declaration_statement((statement_flags & SDS_STATEMENT_UNREACHABLE) == 0 ? 4 : 2, 1) )
            {
              statement_flags &= ~SDS_STATEMENT_UNREACHABLE;
              if ( !loop_body_flag )
                ++scope_initializer_counts[block_nesting_depth];
            }
            if ( (statement_flags & 0x200) == 0 && loop_body_flag && (unsigned int *)internal_symbol_tail != for_init_label )
            {
              *for_init_tail = *for_init_label;
              *(unsigned int *)internal_symbol_tail = for_init_label;
              *for_init_label = 0;
              internal_symbol_tail = (int)for_init_label;
            }
            if ( (statement_flags & 0x200) == 0 && frame_bytes_before != local_frame_bytes )
              scope_frame_bytes[block_nesting_depth] = local_frame_bytes + scope_frame_bytes[block_nesting_depth] - frame_bytes_before;
          }
          else
          {
            if ( (statement_flags & 0x200) == 0 )
              place_new_label(40);
            if ( compiler_options.dialect )
              cxx_begin_full_expression();
            for_init_expression = parse_expression(0);
            for_init_checked = check_const_assignments((int)for_init_expression);
            condition = (SdsTypeHeader *)effects_of(for_init_checked);
            if ( compiler_options.dialect && cxx_temporaries_pending )
              cxx_destroy_temporaries((SdsExpression **)&condition, 0);
            if ( condition )
            {
              if ( (statement_flags & 0x200) == 0 )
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
          condition = (SdsTypeHeader *)make_int_constant(1u);
        }
        else
        {
          if ( compiler_options.dialect )
            cxx_begin_full_expression();
          for_condition_expression = parse_expression(0);
          condition = (SdsTypeHeader *)check_const_assignments((int)for_condition_expression);
          if ( compiler_options.dialect )
            cxx_convert_condition((SdsExpression **)&condition, 2);
        }
        condition_constant = constant_condition((int)condition, constant_truth);
        if ( (for_flags & 0x200) == 0 )
          for_test_label = new_label_symbol(41);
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
        if ( (for_flags & 0x200) == 0 )
        {
          for_continue_label = new_label_symbol(69);
          for_break_label = new_label_symbol(80);
        }
        expect_token(TOKEN_RIGHT_PAREN);
        if ( (for_flags & 0x200) == 0 )
        {
          if ( condition_constant && constant_truth[0] )
          {
            add_label_action((unsigned int *)current_block, for_test_label);
            add_label_action((unsigned int *)current_block, for_break_label);
          }
          else
          {
            if ( condition_constant )
            {
              ccm1q_record_existing(current_block);
            }
            else
            {
              for_condition_copy = copy_expression_tree(condition);
              for_copy_negated = make_logical_not(for_condition_copy);
              for_copy_condition = make_logical_not(for_copy_negated);
              ccm1q_set_node_record(current_block, (ccm1q_expression_view *)for_copy_condition);
            }
            branch_block = current_block;
          }
          join_block = bb_beg();
        }
        if ( peek_token() == TOKEN_SEMICOLON )
        {
          next_token();
          if ( condition_constant )
          {
            if ( constant_truth[0] )
            {
              result_flags = 64;
            }
            else if ( warning_enabled(compiler_options.additional_warning_level, &no_effect_warning) )
            {
              ccm_pragma_warning(&no_effect_warning);
            }
          }
          if ( (for_flags & 0x200) == 0 )
            place_new_label(33);
        }
        else
        {
          if ( !condition_constant || constant_truth[0] )
            for_body_unreached = 0;
          else
            for_body_unreached = 64;
          body_flags = statement(for_body_unreached | for_flags & 0x204 | 0x10A);
          if ( compiler_options.dialect && (body_flags & 0x80u) != 0 )
            report_error_with_text(str_statement_after_cannot_be_d, (int)keyword_for_text);
          if ( condition_constant && constant_truth[0] && (body_flags & 2) == 0 )
            result_flags = 64;
        }
        if ( (for_flags & 0x200) == 0 )
        {
          continue_block = bb_beg();
          patch_jumps((unsigned int *)continue_jumps, continue_block);
          add_label_action((unsigned int *)current_block, for_continue_label);
          label_symbol = place_new_label(71);
          *(unsigned short *)(label_symbol + 18) = 0;
          place_new_label(80);
          if ( increment )
            add_statement_expression((int)increment);
        }
        push_diagnostic_position(increment_position);
        check_const_assignments((int)increment);
        pop_diagnostic_position();
        if ( for_declares && loop_body_flag )
          leave_block_scope(1);
        if ( (for_flags & 0x200) == 0 )
        {
          if ( !condition_constant || !constant_truth[0] )
          {
            bb_beg();
            set_jump_target(branch_block, current_block);
            add_label_action((unsigned int *)current_block, for_test_label);
            add_label_action((unsigned int *)current_block, for_break_label);
          }
          if ( condition_constant )
          {
            if ( constant_truth[0] )
            {
              ccm1q_record_existing(current_block);
              set_jump_target(current_block, join_block);
            }
          }
          else
          {
            for_back_target = join_block;
            for_back_negated = make_logical_not((SdsExpression *)condition);
            for_back_condition = make_logical_not(for_back_negated);
            for_back_branch = bb_ebcc((ccm1q_expression_view *)for_back_condition);
            set_jump_target(for_back_branch, for_back_target);
          }
          break_block = bb_beg();
          patch_jumps((unsigned int *)break_jumps, break_block);
          if ( for_declares && loop_body_flag )
          {
            frame_bytes_before = local_frame_bytes - frame_bytes_before;
            if ( frame_bytes_before )
            {
              cxx_emit_scope_destructors(frame_bytes_before);
              scope_frame_bytes[block_nesting_depth] -= frame_bytes_before;
              local_frame_bytes -= frame_bytes_before;
            }
            add_scope_end();
            label_symbol = place_new_label(19);
            *(unsigned short *)(label_symbol + 18) = 0;
          }
          restore_jump_list(&break_jumps, saved_break_jumps);
          restore_jump_list(&continue_jumps, saved_continue_jumps);
          break_scope_depth = saved_break_depth;
          continue_scope_depth = saved_continue_depth;
        }
        return result_flags;
      case TOKEN_KEYWORD_GOTO:
        statement_kinds_seen |= 2u;
        goto_flags = warn_and_clear_unreachable_statement(statement_flags);
        result_flags = 64;
        if ( next_token() == TOKEN_IDENTIFIER )
        {
          copy_token_name();
          expect_token(TOKEN_SEMICOLON);
          if ( (goto_flags & 0x200) == 0 )
          {
            place_new_label(65);
            label_symbol = new_label_symbol(80);
            close_with_labelled_jump(current_block, label_symbol);
          }
          goto_label_record = find_label_record(&identifier_text);
          if ( *(unsigned char *)(goto_label_record + 8) == 1 )
          {
            if ( (goto_flags & 0x200) == 0 )
              set_jump_target(current_block, *(unsigned int *)(goto_label_record + 12));
            if ( compiler_options.dialect )
              cxx_note_defined_goto((const void *)goto_label_record, goto_flags);
          }
          else
          {
            allocate_pending_goto((int *)&pending_goto_slot);
            pending_goto = pending_goto_slot;
            pending_goto_slot[1] = current_block;
            if ( compiler_options.dialect )
              pending_goto[2] = cxx_current_scope_mark();
            else
              pending_goto[2] = 0;
            pending_label = goto_label_record;
            *pending_goto = *(unsigned int *)(goto_label_record + 12);
            *(unsigned int *)(pending_label + 12) = pending_goto_slot;
          }
          if ( (goto_flags & 0x200) == 0 )
            bb_beg();
          if ( listing_open )
            listing_note_label(&identifier_text, 0);
        }
        else
        {
          report_syntax_error(str_goto_needs_label_identifier);
        }
        return result_flags;
      case TOKEN_KEYWORD_IF:
        statement_kinds_seen |= 0x100u;
        if_flags = warn_and_clear_unreachable_statement(statement_flags);
        if ( (if_flags & 0x200) == 0 )
          place_new_label(36);
        if ( compiler_options.dialect )
          cxx_begin_full_expression();
        condition = (SdsTypeHeader *)parse_parenthesized_condition(0);
        if ( compiler_options.dialect )
          cxx_convert_condition((SdsExpression **)&condition, 2);
        condition_constant = constant_condition((int)condition, constant_truth);
        if ( (if_flags & 0x200) == 0 )
        {
          if ( condition_constant )
          {
            if ( constant_truth[0] )
            {
              branch_block = 0;
            }
            else
            {
              ccm1q_record_existing(current_block);
              branch_block = current_block;
            }
          }
          else
          {
            if_false_condition = make_logical_not((SdsExpression *)condition);
            branch_block = bb_ebcc((ccm1q_expression_view *)if_false_condition);
          }
          bb_beg();
        }
        if ( !condition_constant || constant_truth[0] )
          then_body_unreached = 0;
        else
          then_body_unreached = 64;
        body_flags = statement(then_body_unreached | if_flags | 0x100);
        if ( (body_flags & 0x80u) != 0 )
        {
          report_error_with_text(str_statement_after_cannot_be_d, (int)keyword_if_text);
          body_flags &= ~0x80u;
        }
        result_flags = body_flags;
        if ( next_token() == TOKEN_KEYWORD_ELSE )
        {
          if ( (if_flags & 0x200) == 0 )
          {
            if ( (result_flags & SDS_STATEMENT_UNREACHABLE) != 0 )
            {
              join_block = 0;
            }
            else
            {
              ccm1q_record_existing(current_block);
              join_block = current_block;
            }
            bb_beg();
            set_jump_target(branch_block, current_block);
            branch_block = join_block;
          }
          if ( (if_flags & 0x200) == 0 )
            place_new_label(37);
          if ( condition_constant && constant_truth[0] )
            else_body_unreached = 64;
          else
            else_body_unreached = 0;
          body_flags = statement(else_body_unreached | if_flags | 0x100);
          if ( (body_flags & 0x80u) != 0 )
          {
            report_error_with_text(str_statement_after_cannot_be_d, (int)keyword_else_text);
            body_flags &= ~0x80u;
          }
          result_flags = (unsigned char)result_flags & (unsigned char)body_flags & 0x40 | (result_flags | body_flags) & ~SDS_STATEMENT_UNREACHABLE;
        }
        else
        {
          unget_token();
          if ( !condition_constant || !constant_truth[0] )
            result_flags &= ~SDS_STATEMENT_UNREACHABLE;
        }
        if ( (if_flags & 0x200) == 0 && branch_block )
        {
          bb_beg();
          set_jump_target(branch_block, current_block);
        }
        return result_flags;
      case TOKEN_KEYWORD_RETURN:
        return_flags = warn_and_clear_unreachable_statement(statement_flags);
        result_flags = 64;
        if ( next_token() == TOKEN_SEMICOLON )
        {
          condition = 0;
          body_flags = scope_bytes_above(-1);
          if ( (return_flags & 0x200) == 0 && body_flags )
            cxx_emit_scope_destructors(body_flags);
          if ( compiler_options.dialect )
          {
            if ( !returns_void && (!cxx_function_record || (*(unsigned char *)(cxx_function_record + 6) & 4) == 0) )
              ccm_raw_template_message(str_missing_return_expression);
          }
          else if ( returns_void || returns_plain_int )
          {
            if ( returns_plain_int && warning_enabled(compiler_options.additional_warning_level, &implicit_int_return_warning) )
            {
              label_entry = current_function_symbol;
              report_warning_with_text(&implicit_int_return_warning, current_function_symbol + 48);
            }
          }
          else
          {
            report_message_0x12(str_return_without_expression);
          }
          if ( compiler_options.dialect && cxx_function_record && (*(unsigned char *)(cxx_function_record + 6) & 8) != 0 )
            cxx_finish_destructor_body();
          if ( (return_flags & 0x200) == 0 )
          {
            place_new_label(34);
            if ( returns_void || !return_in_memory )
            {
              if ( compiler_options.dialect && cxx_function_record && (*(unsigned char *)(cxx_function_record + 6) & 4) != 0 )
              {
                constructed_object = cxx_this_symbol();
                constructed_object_node = make_variable_node(constructed_object);
                condition = (SdsTypeHeader *)make_indirection(constructed_object_node);
              }
              bb_eret((SdsExpression *)condition);
            }
            else
            {
              return_memory_without_value(current_block);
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
          condition = (SdsTypeHeader *)check_const_assignments((int)return_expression);
          expect_token(TOKEN_SEMICOLON);
          if ( returns_void )
          {
            ccm_raw_template_message(str_void_function_cannot_return_a_va);
          }
          else if ( compiler_options.dialect && cxx_function_record && (*(unsigned char *)(cxx_function_record + 10) & 4) != 0 )
          {
            ccm_raw_template_message(str_constructor_cannot_return_a_valu);
          }
          else
          {
            if ( (return_flags & 0x200) == 0 )
              place_new_label(34);
            if ( derivation_has_kind8(&return_type) )
            {
              ccm_header_base_step(&return_type, &destination);
              if ( ccm_qualifier_test(&destination, 0x40u, 1u) || !ccm_qualifier_test(condition, 0x40u, 1u) )
              {
                copy_words8(&returned_type, condition);
                returned_class_object = (int)cxx_find_indirection_operand((const SdsExpression *)condition);
                if ( returned_class_object
                  && !types_assignable(&destination, &returned_type, 32)
                  && (type_base_code(&destination) != 10
                   || type_base_code(&returned_type) != 10
                   || !pointer_targets_compatible(&returned_type, &destination)) )
                {
                  condition = (SdsTypeHeader *)backend_convert_expression_type((SdsExpression *)condition, &return_type);
                }
              }
              else
              {
                report_message_0x12(str_trying_to_return_const_as_a_non);
              }
              condition = (SdsTypeHeader *)cxx_convert_reference_return(&return_type, (SdsExpression *)condition, 0);
            }
            else
            {
              condition = (SdsTypeHeader *)convert_for_assignment(&return_type, (SdsExpression *)condition, 0);
            }
            if ( condition )
            {
              if ( compiler_options.dialect )
              {
                return_scope_bytes = scope_bytes_above(-1);
                cxx_return_with_cleanup((SdsExpression **)&condition, return_scope_bytes);
              }
              else if ( return_in_memory )
              {
                condition = (SdsTypeHeader *)make_address_node(condition);
              }
            }
            else
            {
              condition = (SdsTypeHeader *)make_int_constant(0);
            }
            if ( (return_flags & 0x200) != 0 && !statement_kinds_seen )
            {
              append_expression_sequence((SdsExpression **)&single_expression_record, (SdsExpression *)condition);
              statement_kinds_seen |= 0x10u;
            }
            if ( (return_flags & 0x200) == 0 )
            {
              bb_eret((SdsExpression *)condition);
              bb_beg();
            }
          }
        }
        return result_flags;
      case TOKEN_KEYWORD_SWITCH:
        statement_kinds_seen |= 4u;
        switch_flags = warn_and_clear_unreachable_statement(statement_flags);
        if ( (switch_flags & 0x200) == 0 )
          place_new_label(42);
        if ( compiler_options.dialect )
          cxx_begin_full_expression();
        condition = (SdsTypeHeader *)parse_parenthesized_condition(0);
        if ( compiler_options.dialect )
          cxx_convert_condition((SdsExpression **)&condition, 3);
        copy_words8(&target_type, condition);
        if ( !ccm_header_is_integer(&target_type) )
        {
          ccm_raw_template_message(str_switch_expression_must_have_inte);
          condition = (SdsTypeHeader *)make_int_constant(0);
          target_type.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
          target_type.derivation_count = 0;
        }
        if ( (target_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_BIT_FIELD )
        {
          target_type.kind_qualifiers = bit_field_kind_code(&target_type);
          target_type.derivation_count = 0;
          condition = (SdsTypeHeader *)backend_convert_expression_type((SdsExpression *)condition, &target_type);
        }
        ccm_copy_bytes_forward(saved_switch_state, &switch_case_type, sizeof(saved_switch_state));
        saved_default_seen = switch_default_seen;
        switch_default_seen = 0;
        if ( (switch_flags & 0x200) == 0 )
        {
          save_jump_list(&break_jumps, saved_break_jumps);
          saved_break_depth = break_scope_depth;
          break_scope_depth = block_nesting_depth;
        }
        allocate_switch_table(&switch_table_record);
        switch_table = switch_table_record;
        switch_record = switch_table_record;
        if ( (switch_flags & 0x200) == 0 )
          *(unsigned int *)switch_record = new_label_symbol(43);
        *(unsigned int *)(switch_record + 4) = 0;
        *(unsigned int *)(switch_record + 8) = 0;
        *(unsigned int *)(switch_record + 32) = 0;
        *(unsigned int *)(switch_record + 20) = 0;
        *(unsigned char *)(switch_record + 84) = reset_current_mode();
        *(unsigned char *)(switch_record + 85) = take_pending_mode_flag();
        if ( (switch_flags & 0x200) != 0 )
        {
          switch_value = (int)condition;
          switch_block = current_block;
        }
        else
        {
          bb_esw(switch_table_record, (SdsExpression *)condition);
          switch_value = *(unsigned int *)(current_block + 48);
          switch_block = current_block;
          bb_beg();
        }
        switch_case_type.kind_qualifiers = arithmetic_conversion_code(&target_type, &target_type);
        switch_case_type.derivation_count = 0;
        switch_case_unsigned = target_type.kind_qualifiers & CCM1Q_TYPE_UNSIGNED;
        switch_type_bytes = backend_type_size_bytes(&target_type);
        *(unsigned char *)(switch_table_record + 86) = 8 * switch_type_bytes;
        case_type_bytes = backend_type_size_bytes(&switch_case_type);
        *(unsigned char *)(switch_table_record + 87) = 8 * case_type_bytes;
        if ( !compiler_options.dialect || peek_token() == TOKEN_LEFT_BRACE )
        {
          body_flags = statement(switch_flags & 0x208 | 0x146);
        }
        else
        {
          if ( ++block_nesting_depth == 64 )
            ccm_template_error(str_blknest_2);
          scope_initializer_counts[block_nesting_depth] = 0;
          body_flags = statement(switch_flags & 0x208 | 0x146);
          --block_nesting_depth;
        }
        if ( compiler_options.dialect && (body_flags & 0x80u) != 0 )
          report_error_with_text(str_statement_after_cannot_be_d, (int)str_switch);
        if ( (switch_flags & 0x200) == 0 )
        {
          break_block = bb_beg();
          patch_jumps((unsigned int *)break_jumps, break_block);
        }
        if ( !switch_default_seen )
        {
          if ( (switch_flags & 0x200) == 0 )
            set_jump_target(switch_block, current_block);
          body_flags |= 2u;
        }
        switch_record = switch_table_record;
        copy_words8(&switch_value_type, (unsigned int *)switch_value);
        bit_width = 8 * backend_type_size_bytes(&switch_value_type);
        if ( *(char *)(switch_record + 86) == bit_width && *(char *)(switch_record + 87) > bit_width )
        {
          for ( fold_chunk = *(unsigned int **)(switch_record + 4); fold_chunk; fold_chunk = (unsigned int *)*fold_chunk )
          {
            folded_chunk = fold_chunk;
            for ( fold_index = 0; folded_chunk[1] > fold_index; ++fold_index )
              folded_chunk[2 * fold_index + 2] = fold_to_width(folded_chunk[2 * fold_index + 2], bit_width, 0);
          }
          switch_record = switch_table_record;
          *(unsigned char *)(switch_table_record + 87) = bit_width;
          folded_case_bits = fold_to_width(*(unsigned int *)(switch_record + 32), bit_width, 0);
          *(unsigned int *)(switch_record + 32) = folded_case_bits;
          folded_case_minimum = fold_to_width(*(unsigned int *)(switch_record + 12), bit_width, 0);
          *(unsigned int *)(switch_record + 12) = folded_case_minimum;
          folded_case_maximum = fold_to_width(*(unsigned int *)(switch_record + 16), bit_width, 0);
          *(unsigned int *)(switch_record + 16) = folded_case_maximum;
        }
        if ( (switch_flags & 0x200) == 0 )
        {
          restore_jump_list(&break_jumps, saved_break_jumps);
          break_scope_depth = saved_break_depth;
        }
        switch_default_seen = saved_default_seen;
        ccm_copy_bytes_forward(&switch_case_type, saved_switch_state, 0x18u);
        if ( (body_flags & 0x40) != 0 && (body_flags & 2) == 0 )
          result_flags = 64;
        if ( (switch_flags & 0x200) == 0 )
          place_new_label(45);
        return result_flags;
      case TOKEN_KEYWORD_WHILE:
        statement_kinds_seen |= 8u;
        while_flags = clear_unreachable_statement(statement_flags);
        if ( (while_flags & 0x200) == 0 )
        {
          save_jump_list(&break_jumps, saved_break_jumps);
          save_jump_list(&continue_jumps, saved_continue_jumps);
          saved_break_depth = break_scope_depth;
          saved_continue_depth = continue_scope_depth;
          continue_scope_depth = block_nesting_depth;
          break_scope_depth = block_nesting_depth;
          test_label = new_label_symbol(38);
        }
        if ( compiler_options.dialect )
          cxx_begin_full_expression();
        condition = (SdsTypeHeader *)parse_parenthesized_condition(0);
        if ( compiler_options.dialect )
          cxx_convert_condition((SdsExpression **)&condition, 2);
        condition_constant = constant_condition((int)condition, constant_truth);
        if ( peek_token() == TOKEN_SEMICOLON )
        {
          next_token();
          if ( (while_flags & 0x200) == 0 )
          {
            place_new_label(33);
            bb_beg();
            add_label_action((unsigned int *)current_block, test_label);
          }
          if ( condition_constant )
          {
            if ( constant_truth[0] )
            {
              result_flags = 64;
              if ( (while_flags & 0x200) == 0 )
              {
                ccm1q_record_existing(current_block);
                set_jump_target(current_block, current_block);
              }
            }
            else if ( warning_enabled(compiler_options.additional_warning_level, &no_effect_warning) )
            {
              ccm_pragma_warning(&no_effect_warning);
            }
          }
          else if ( (while_flags & 0x200) == 0 )
          {
            while_body_block = current_block;
            while_test_negated = make_logical_not((SdsExpression *)condition);
            while_test_condition = make_logical_not(while_test_negated);
            while_test_branch = bb_ebcc((ccm1q_expression_view *)while_test_condition);
            set_jump_target(while_test_branch, while_body_block);
          }
          if ( (while_flags & 0x200) == 0 )
          {
            bb_beg();
            reserved_label = add_label_action((unsigned int *)current_block, 0);
          }
        }
        else
        {
          if ( (while_flags & 0x200) == 0 )
          {
            if ( condition_constant )
            {
              bb_beg();
              continue_block = current_block;
              add_label_action((unsigned int *)current_block, test_label);
              reserved_label = add_label_action((unsigned int *)current_block, 0);
              if ( !constant_truth[0] )
                ccm1q_prepare_record(&break_jumps, 0);
            }
            else
            {
              while_condition_copy = copy_expression_tree(condition);
              while_copy_negated = make_logical_not(while_condition_copy);
              while_copy_condition = make_logical_not(while_copy_negated);
              ccm1q_prepare_node_record(&continue_jumps, (ccm1q_expression_view *)while_copy_condition);
            }
            bb_beg();
            branch_block = current_block;
          }
          if ( !condition_constant || constant_truth[0] )
            while_body_unreached = 0;
          else
            while_body_unreached = 64;
          body_flags = statement(while_body_unreached | while_flags & 0x204 | 0x10A);
          if ( compiler_options.dialect && (body_flags & 0x80u) != 0 )
            report_error_with_text(str_statement_after_cannot_be_d, (int)str_while);
          if ( condition_constant )
          {
            if ( constant_truth[0] && (body_flags & 2) == 0 )
              result_flags = 64;
            if ( (while_flags & 0x200) == 0 )
              ccm1q_prepare_record(&continue_jumps, 0);
          }
          else if ( (while_flags & 0x200) == 0 )
          {
            continue_block = bb_beg();
            patch_jumps((unsigned int *)continue_jumps, continue_block);
            add_label_action((unsigned int *)current_block, test_label);
            reserved_label = add_label_action((unsigned int *)current_block, 0);
            while_back_target = branch_block;
            while_back_negated = make_logical_not((SdsExpression *)condition);
            while_back_condition = make_logical_not(while_back_negated);
            while_back_branch = bb_ebcc((ccm1q_expression_view *)while_back_condition);
            set_jump_target(while_back_branch, while_back_target);
          }
          if ( (while_flags & 0x200) == 0 )
          {
            break_block = bb_beg();
            patch_jumps((unsigned int *)break_jumps, break_block);
          }
        }
        if ( (while_flags & 0x200) == 0 )
        {
          label_symbol = place_new_label(66);
          *(unsigned short *)(label_symbol + 18) = 0;
          label_symbol = new_label_symbol(80);
          reserved_label->payload = label_symbol;
          restore_jump_list(&break_jumps, saved_break_jumps);
          restore_jump_list(&continue_jumps, saved_continue_jumps);
          break_scope_depth = saved_break_depth;
          continue_scope_depth = saved_continue_depth;
        }
        return result_flags;
      case TOKEN_KEYWORD_ASM:
        statement_kinds_seen |= 0x200u;
        asm_flags = clear_unreachable_statement(statement_flags);
        if ( (asm_flags & 0x200) == 0 )
        {
          bb_beg();
          place_new_label(46);
        }
        parse_asm_statement(1, asm_flags & 0x200);
        expect_token(TOKEN_SEMICOLON);
        if ( (asm_flags & 0x200) == 0 )
          bb_beg();
        return result_flags;
      default:
        next_token_value = TOKEN_NONE;
        if ( token == TOKEN_IDENTIFIER )
        {
          copy_token_name();
          CCM1Q_LOW_U16(name_lookup_cache[0]) = -1;
          goto read_label_colon;
        }
        if ( token != TOKEN_RIGHT_BRACE )
          goto parse_declaration_or_expression;
        unget_token();
        ccm_raw_template_message(str_statement_expected_use_for_n);
        break;
    }
  }
  return result_flags;
}
