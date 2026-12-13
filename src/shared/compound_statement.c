#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "options_file.h"
extern int local_frame_bytes;
extern int block_nesting_depth;
extern short scope_initializer_counts[64];
extern short scope_frame_bytes[64];
extern int __cdecl cxx_queue_parameter_destructors(void);
extern int __cdecl expect_token(int);
extern SdsAction *add_scope_begin();
extern unsigned int __cdecl place_new_label(int);
extern int current_block;
extern int bb_beg();
extern int __cdecl declaration_statement(int, int);
extern void cxx_begin_constructor_body(void);
extern int cxx_function_record;
extern void cxx_begin_destructor_body(void);
extern int peek_token();
extern unsigned int __cdecl statement(int);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_no_closing_brace_before_end_of_s[];
extern void __cdecl cxx_emit_scope_destructors(int);
extern SdsAction *add_scope_end();
extern int __cdecl new_label_symbol(int);
extern SdsAction *__cdecl add_label_action(unsigned int *, unsigned int);
extern int __cdecl is_empty_jump_block(int);
extern int __cdecl is_empty_void_return_block(int);
extern int __cdecl falls_into(unsigned int *, int);
extern int __cdecl block_is_empty(int);
extern int __cdecl block_has_label_action(int);
int __cdecl compound_statement(int parse_flags);

int __cdecl compound_statement(int parse_flags)
{
  unsigned int end_label;
  int saved_frame_bytes;
  unsigned int *first_block;
  int token;
  int loop_flags;
  int function_body;
  char statement_result;
  unsigned int statement_flags;

  loop_flags = 0;
  function_body = parse_flags & 0x10;
  saved_frame_bytes = local_frame_bytes;
  statement_flags = parse_flags & 0xFFFFFFEF;
  if ( function_body )
    block_nesting_depth = 0;
  scope_initializer_counts[block_nesting_depth] = 0;
  if ( (statement_flags & 0x200) == 0 )
  {
    if ( compiler_options.dialect && function_body )
      scope_frame_bytes[block_nesting_depth] = cxx_queue_parameter_destructors();
    else
      scope_frame_bytes[block_nesting_depth] = 0;
  }
  expect_token(TOKEN_LEFT_BRACE);
  if ( (statement_flags & 0x200) == 0 )
  {
    add_scope_begin();
    place_new_label(18);
  }
  first_block = (unsigned int *)current_block;
  if ( function_body && (statement_flags & 0x200) == 0 )
  {
    *(unsigned int *)(current_block + 4) |= 8u;
    bb_beg();
  }
  if ( !compiler_options.dialect && declaration_statement((statement_flags & 0x40) == 0 ? 4 : 2, 0) )
    statement_flags &= ~0x40u;
  if ( compiler_options.dialect && function_body && cxx_function_record )
  {
    if ( (*(unsigned char *)(cxx_function_record + 6) & 4) != 0 )
      cxx_begin_constructor_body();
    if ( (*(unsigned char *)(cxx_function_record + 6) & 8) != 0 )
      cxx_begin_destructor_body();
  }
  while ( 1 )
  {
    token = peek_token();
    if ( token == TOKEN_RIGHT_BRACE || token == TOKEN_END_OF_FILE )
      break;
    statement_result = statement(statement_flags);
    loop_flags |= statement_result & 2;
    statement_flags = statement_result & 0x40 | statement_flags & 0xFFFFFFBF;
  }
  if ( token == TOKEN_END_OF_FILE )
    ccm_raw_template_message(str_no_closing_brace_before_end_of_s);
  expect_token(TOKEN_RIGHT_BRACE);
  if ( (statement_flags & 0x200) == 0 )
  {
    if ( (statement_flags & 0x40) == 0 && scope_frame_bytes[block_nesting_depth] )
      cxx_emit_scope_destructors((unsigned short)scope_frame_bytes[block_nesting_depth]);
    add_scope_end();
    if ( !function_body
      && (is_empty_jump_block((int)first_block) || is_empty_void_return_block((int)first_block))
      && falls_into(first_block, current_block)
      && block_is_empty(current_block)
      && !block_has_label_action(current_block) )
    {
      end_label = new_label_symbol(19);
      add_label_action(first_block, end_label);
    }
    else
    {
      if ( function_body )
        bb_beg();
      place_new_label(19);
    }
  }
  local_frame_bytes = saved_frame_bytes;
  return loop_flags | statement_flags & 0x40;
}
