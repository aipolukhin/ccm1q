#include "compiler_abi.h"
#include "flow_labels.h"
#include "scanner_token_source.h"
#include "driver_diagnostics.h"
#include "flow_blocks.h"
#include "symbol_kinds.h"
#include "ir_action_codes.h"
#include "scanner_tokens.h"
#include "options_file.h"

extern int local_frame_bytes;
extern int block_nesting_depth;
extern short scope_initializer_counts[64];
extern short scope_frame_bytes[64];
int cxx_queue_parameter_destructors(void);
SdsAction *add_scope_begin(void);
int declaration_statement(int, int);
void cxx_begin_constructor_body(void);
extern int cxx_function_record;
void cxx_begin_destructor_body(void);
int peek_token(void);
unsigned int statement(int);
extern char str_no_closing_brace_before_end_of_s[];
void cxx_emit_scope_destructors(int);
SdsAction *add_scope_end(void);
int block_has_label_action(int);
int compound_statement(int parse_flags)
{
  SdsSymbol *end_label;
  int saved_frame_bytes;
  SdsSourceFlowBlock *first_block;
  int token;
  int loop_flags;
  int function_body;
  char statement_result;
  unsigned int statement_flags;

  loop_flags = 0;
  function_body = parse_flags & SDS_PARSE_FUNCTION_BODY;
  saved_frame_bytes = local_frame_bytes;
  statement_flags = parse_flags & ~SDS_PARSE_FUNCTION_BODY;
  if ( function_body )
    block_nesting_depth = 0;
  scope_initializer_counts[block_nesting_depth] = 0;
  if ( (statement_flags & SDS_PARSE_NO_ACTIONS) == 0 )
  {
    if ( compiler_options.dialect && function_body )
      scope_frame_bytes[block_nesting_depth] = cxx_queue_parameter_destructors();
    else
      scope_frame_bytes[block_nesting_depth] = 0;
  }
  expect_token(TOKEN_LEFT_BRACE);
  if ( (statement_flags & SDS_PARSE_NO_ACTIONS) == 0 )
  {
    add_scope_begin();
    place_new_label(SDS_SYMBOL_SCOPE_ENTRY);
  }
  first_block = current_block;
  if ( function_body && (statement_flags & SDS_PARSE_NO_ACTIONS) == 0 )
  {
    current_block->flags |= SDS_BLOCK_ENDED;
    begin_flow_block();
  }
  if ( !compiler_options.dialect && declaration_statement((statement_flags & SDS_STATEMENT_UNREACHABLE) == 0 ? 4 : 2, 0) )
    statement_flags &= ~SDS_STATEMENT_UNREACHABLE;
  if ( compiler_options.dialect && function_body && cxx_function_record )
  {
    if ( (((const SdsSymbol *)cxx_function_record)->member_function_flags & SDS_MEMBER_CONSTRUCTOR) != 0 )
      cxx_begin_constructor_body();
    if ( (((const SdsSymbol *)cxx_function_record)->member_function_flags & SDS_MEMBER_DESTRUCTOR) != 0 )
      cxx_begin_destructor_body();
  }
  while ( 1 )
  {
    token = peek_token();
    if ( token == TOKEN_RIGHT_BRACE || token == TOKEN_END_OF_FILE )
      break;
    statement_result = statement(statement_flags);
    loop_flags |= statement_result & SDS_STATEMENT_HAS_BREAK;
    statement_flags = (statement_result & SDS_STATEMENT_UNREACHABLE) | (statement_flags & ~SDS_STATEMENT_UNREACHABLE);
  }
  if ( token == TOKEN_END_OF_FILE )
    ccm_raw_template_message(str_no_closing_brace_before_end_of_s);
  expect_token(TOKEN_RIGHT_BRACE);
  if ( (statement_flags & SDS_PARSE_NO_ACTIONS) == 0 )
  {
    if ( (statement_flags & SDS_STATEMENT_UNREACHABLE) == 0 && scope_frame_bytes[block_nesting_depth] )
      cxx_emit_scope_destructors((unsigned short)scope_frame_bytes[block_nesting_depth]);
    add_scope_end();
    if ( !function_body
      && (is_empty_jump_block(first_block) || is_empty_void_return_block(first_block))
      && falls_into(first_block, current_block)
      && block_is_empty(current_block)
      && !block_has_label_action((int)current_block) )
    {
      end_label = new_label_symbol(SDS_SYMBOL_SCOPE_EXIT);
      add_label_action(first_block, end_label);
    }
    else
    {
      if ( function_body )
        begin_flow_block();
      place_new_label(SDS_SYMBOL_SCOPE_EXIT);
    }
  }
  local_frame_bytes = saved_frame_bytes;
  return loop_flags | statement_flags & SDS_STATEMENT_UNREACHABLE;
}
