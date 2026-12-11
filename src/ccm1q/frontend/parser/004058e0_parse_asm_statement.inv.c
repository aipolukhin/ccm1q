/* Inverse of parse_asm_statement (004058e0), from its code: '(' expected (expect_token 13),
   a string token (58) opens an asm text record of the kind (new_asm_text_record; another
   token is the "missing string" message, a trap stub: -1), the token pushed back; then each
   string token (next_token 58) has its characters (begin_char_constant,
   next_char_constant_char up to the end flag) appended (append_asm_text_char) by the
   delimiters (asm_symbol_open, _close, _escape: "{", "}", "\" unless #pragma asm_symbols set
   others): the escape is held and kept unless the open follows (then the open alone), and an
   unescaped open starts a symbol reference: the identifier text saved (backend_save_operand_text), up to 255 identifier
   characters (the C library's ctype masks 0x103 then 0x107, '_' and identifier_extra_char)
   read; the close after them names an internal symbol (ccm_find_internal_symbol, found: the text
   split at it, split_asm_text_record; none: "undeclared symbol", a trap stub: -1), else the
   open, the characters and the breaking one are appended; the identifier text restored
   (ccm_restore_diagnostic_text); a held escape at the string's end appended; strings are joined
   by ',' (44) into lines (a 10 appended), another token pushed back; the text terminated
   (terminate_counted_text) and added as an asm action of the current block (add_asm_action)
   unless the flag; ')' expected (expect_token 14), the value its.  So the trace, parsed once
   in this order, gives the arguments (inv_parse_asm_statement_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int current_block_asm __asm__("DAT_004bd66c");
extern char identifier_extra_char_asm __asm__("DAT_004b54ac");
extern int lib_mb_cur_max_asm __asm__("DAT_004b651c");
extern unsigned short *lib_pctype_asm __asm__("PTR_DAT_004b6310");
extern int __cdecl lib_isctype_asm(int c, int type) __asm__("__isctype");
extern char identifier_text_asm[] __asm__("DAT_004be4e0");
extern char asm_symbol_open_asm __asm__("DAT_004a7b6c");
extern char asm_symbol_escape_asm __asm__("DAT_004a7b70");
extern char asm_symbol_close_asm __asm__("DAT_004a7b74");

static int identifier_char_asm(unsigned int c, int first)
{
  int mask = first ? 0x103 : 0x107;
  if ( c < 0x80 && (lib_mb_cur_max_asm <= 1 ? lib_pctype_asm[c] & mask : lib_isctype_asm((int)c, mask)) )
    return 1;
  return c == '_' || c == (unsigned char)identifier_extra_char_asm;
}

/* the next character's record: 1 and the character, 0 at the end flag, -1 another trace */
static int next_char_asm(const InvDriverCall *calls, int count, int *k, unsigned int *c)
{
  if ( *k >= count || calls[*k].kind != INV_DRIVER_NEXT_CHAR )
    return -1;
  *c = calls[*k].value;
  return calls[(*k)++].d ? 0 : 1;
}

static int appended_asm(const InvDriverCall *calls, int count, int *k, unsigned int *text, unsigned int c)
{
  if ( *k >= count || calls[*k].kind != INV_DRIVER_APPEND_ASM || calls[*k].a != *text || (unsigned char)calls[*k].b != (unsigned char)c )
    return 0;
  *text = calls[(*k)++].value;
  return 1;
}

int inv_parse_asm_statement_member(char kind, int no_action, int value, const InvDriverCall *calls, int count)
{
  unsigned int text = 0, first_text = 0, c, previous = 0;
  unsigned int open = (unsigned char)asm_symbol_open_asm, close = (unsigned char)asm_symbol_close_asm, escape = (unsigned char)asm_symbol_escape_asm;   /* (the delimiters the statement was read with) */
  int k = 2, joined = 0, r;
  if ( count < 2 || calls[0].kind != INV_DRIVER_EXPECT_TOKEN || calls[0].a != 13 || calls[1].kind != INV_DRIVER_NEXT_TOKEN )
    return 0;
  if ( calls[1].value != 58 )
    return -1;
  if ( k + 1 >= count || calls[k].kind != INV_DRIVER_NEW_ASM || (char)calls[k].a != kind || calls[k + 1].kind != INV_DRIVER_UNGET_TOKEN )
    return 0;
  first_text = text = calls[k].value, k += 2;
  for ( ;; )
  {
    if ( k >= count || calls[k].kind != INV_DRIVER_NEXT_TOKEN )
      return 0;
    if ( calls[k++].value != 58 )   /* (the loop's own test: the token not pushed back) */
      break;
    joined = 1, c = 0;
    if ( k >= count || calls[k].kind != INV_DRIVER_BEGIN_CHAR )
      return 0;
    ++k;
    for ( ;; )
    {
      previous = c;
      if ( (r = next_char_asm(calls, count, &k, &c)) < 0 )
        return 0;
      if ( !r )
        break;
      if ( c != open || (escape && previous == escape) )
      {
        if ( c == open && escape && previous == escape )
        {
          if ( !appended_asm(calls, count, &k, &text, c) )
            return 0;
        }
        else
        {
          if ( escape && previous == escape && !appended_asm(calls, count, &k, &text, previous) )
            return 0;
          if ( escape && c != escape && !appended_asm(calls, count, &k, &text, c) )
            return 0;
        }
      }
      else
      {
        static unsigned int identifier[256];
        int i, end = 0, q;
        unsigned int saved;
        if ( k >= count || calls[k].kind != INV_DRIVER_SAVE_TEXT || calls[k].a != (unsigned int)identifier_text_asm )
          return 0;
        saved = calls[k++].value;
        for ( i = 0; i < 255; ++i )
        {
          if ( (r = next_char_asm(calls, count, &k, &c)) < 0 )
            return 0;
          if ( !r )
          {
            end = 1;
            break;
          }
          if ( c == close || !identifier_char_asm(c, i == 0) )
            break;
          identifier[i] = c;
        }
        if ( i == 255 || end || c != close )
        {
          if ( !appended_asm(calls, count, &k, &text, open) )
            return 0;
          for ( q = 0; q < i; ++q )
            if ( !appended_asm(calls, count, &k, &text, identifier[q]) )
              return 0;
          if ( i != 255 && !end && !appended_asm(calls, count, &k, &text, c) )
            return 0;
        }
        else
        {
          if ( k >= count || calls[k].kind != INV_DRIVER_FIND_SYMBOL || calls[k].a )
            return 0;
          if ( !calls[k].value )
            return -1;
          if ( k + 1 >= count || calls[k + 1].kind != INV_DRIVER_SPLIT_ASM || calls[k + 1].a != text || calls[k + 1].b != calls[k].value )
            return 0;
          text = calls[k + 1].value, k += 2;
        }
        if ( k >= count || calls[k].kind != INV_DRIVER_RESTORE_TEXT || calls[k].a != (unsigned int)identifier_text_asm || calls[k].b != saved )
          return 0;
        ++k;
        if ( end )
          break;
      }
    }
    if ( escape && previous == escape && !appended_asm(calls, count, &k, &text, previous) )
      return 0;
    if ( k >= count || calls[k].kind != INV_DRIVER_NEXT_TOKEN )
      return 0;
    if ( calls[k++].value != 44 )
    {
      if ( k >= count || calls[k].kind != INV_DRIVER_UNGET_TOKEN )
        return 0;
      ++k;
      break;
    }
    if ( !appended_asm(calls, count, &k, &text, 10) )
      return 0;
  }
  if ( joined )
  {
    if ( k >= count || calls[k].kind != INV_DRIVER_TERMINATE_TEXT || calls[k].a != text )
      return 0;
    text = calls[k++].value;
    if ( !no_action )
    {
      if ( k >= count || calls[k].kind != INV_DRIVER_ADD_ASM || calls[k].a != current_block_asm || calls[k].b != first_text || calls[k].c != text )
        return 0;
      ++k;
    }
  }
  return k + 1 == count && calls[k].kind == INV_DRIVER_EXPECT_TOKEN && calls[k].a == 14 && (int)calls[k].value == value;
}
