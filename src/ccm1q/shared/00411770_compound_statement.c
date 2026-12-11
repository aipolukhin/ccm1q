/* 00411770 compound_statement (READ: { declarations statements }: add_scope_begin/add_scope_end, "no closing brace before end of source") */
#include "ccm1q_raw.h"
extern int local_frame_bytes __asm__("DAT_004bd6e0");
extern int block_nesting_depth __asm__("DAT_004be870");
extern __int16 scope_initializer_counts[64] __asm__("DAT_004be760");
extern __int16 scope_frame_bytes[64] __asm__("DAT_004be7f0");
extern int __cdecl cxx_queue_parameter_destructors(void) __asm__("FUN_0043b4f4");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int __cdecl expect_token(int) __asm__("FUN_0045519a");
extern SdsCompilerActionCandidate *add_scope_begin() __asm__("FUN_00409bb3");
extern unsigned int __cdecl place_new_label(int) __asm__("FUN_00454de0");
extern int current_block __asm__("DAT_004bd66c");
extern int bb_beg() __asm__("FUN_00407a5a");
extern int __cdecl declaration_statement(int, int) __asm__("FUN_004358e3");
extern void cxx_begin_constructor_body(void) __asm__("FUN_00425a0f");
extern int cxx_function_record __asm__("DAT_004bdc18");
extern void cxx_begin_destructor_body(void) __asm__("FUN_0043aef7");
extern int peek_token() __asm__("FUN_0041a8b7");
extern unsigned int __cdecl statement(int) __asm__("FUN_00411a57");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_no_closing_brace_before_end_of_s[] __asm__("s_no_closing_brace_before_end_of_s_004a2388");
extern void __cdecl cxx_emit_scope_destructors(int) __asm__("FUN_0043b78e");
extern SdsCompilerActionCandidate *add_scope_end() __asm__("FUN_00409bf6");
extern int __cdecl new_label_symbol(int) __asm__("FUN_00454d7b");
extern SdsCompilerActionCandidate *__cdecl add_label_action(_DWORD *, unsigned int) __asm__("FUN_00408411");
extern BOOL __cdecl is_empty_jump_block(int) __asm__("FUN_0040a386");
extern BOOL __cdecl is_empty_void_return_block(int) __asm__("FUN_0040a3c3");
extern BOOL __cdecl falls_into(_DWORD *, int) __asm__("FUN_0040a454");
extern BOOL __cdecl block_is_empty(int) __asm__("FUN_0040a35d");
extern BOOL __cdecl block_has_label_action(int) __asm__("FUN_0040a487");
int __cdecl compound_statement(int parse_flags) __asm__("FUN_00411770");

int __cdecl compound_statement(int parse_flags)
{
  unsigned int end_label; // [esp+Ch] [ebp-20h]
  int saved_frame_bytes; // [esp+14h] [ebp-18h]
  _DWORD *first_block; // [esp+18h] [ebp-14h]
  int token; // [esp+1Ch] [ebp-10h]
  int loop_flags; // [esp+20h] [ebp-Ch]
  int function_body; // [esp+24h] [ebp-8h]
  char statement_result; // [esp+28h] [ebp-4h]
  unsigned int statement_flags; // [esp+34h] [ebp+8h]

  loop_flags = 0;
  function_body = parse_flags & 0x10;
  saved_frame_bytes = local_frame_bytes;
  statement_flags = parse_flags & 0xFFFFFFEF;
  if ( function_body )
    block_nesting_depth = 0;
  scope_initializer_counts[block_nesting_depth] = 0;
  if ( (statement_flags & 0x200) == 0 )
  {
    if ( opt_50_dialect && function_body )
      scope_frame_bytes[block_nesting_depth] = cxx_queue_parameter_destructors();
    else
      scope_frame_bytes[block_nesting_depth] = 0;
  }
  expect_token(39);
  if ( (statement_flags & 0x200) == 0 )
  {
    add_scope_begin();
    place_new_label(18);
  }
  first_block = (_DWORD *)current_block;
  if ( function_body && (statement_flags & 0x200) == 0 )
  {
    *(_DWORD *)(current_block + 4) |= 8u;
    bb_beg();
  }
  if ( !opt_50_dialect && declaration_statement((statement_flags & 0x40) == 0 ? 4 : 2, 0) )
    statement_flags &= ~0x40u;
  if ( opt_50_dialect && function_body && cxx_function_record )
  {
    if ( (*(_BYTE *)(cxx_function_record + 6) & 4) != 0 )
      cxx_begin_constructor_body();
    if ( (*(_BYTE *)(cxx_function_record + 6) & 8) != 0 )
      cxx_begin_destructor_body();
  }
  while ( 1 )
  {
    token = peek_token();
    if ( token == 40 || token == 63 )
      break;
    statement_result = statement(statement_flags);
    loop_flags |= statement_result & 2;
    statement_flags = statement_result & 0x40 | statement_flags & 0xFFFFFFBF;
  }
  if ( token == 63 )
    ccm_raw_template_message(str_no_closing_brace_before_end_of_s);
  expect_token(40);
  if ( (statement_flags & 0x200) == 0 )
  {
    if ( (statement_flags & 0x40) == 0 && scope_frame_bytes[block_nesting_depth] )
      cxx_emit_scope_destructors((unsigned __int16)scope_frame_bytes[block_nesting_depth]);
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
