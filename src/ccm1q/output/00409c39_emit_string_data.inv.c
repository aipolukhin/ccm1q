/* Inverse of emit_string_data (00409c39), from its code: a data string action
   (new_data_string_action of the section and the two words) is filled with the string's
   characters (begin_char_constant, next_char_constant_char up to its end flag), each folded
   to the char width (fold_to_width, unsigned): within the limit (0: none) a printable one
   (the C library's ctype mask 0x157 for a one-byte char, not '\\', '$' or '"') joins a
   quoted run, another is a number (format_number, unsigned) after a ',' (a run closed by
   '"'); a line past 32 characters is closed (the run, the 0) and put before the block's tail
   (insert_action_before_tail) for a new action of the section; the end closes the run, adds
   ",0" (the terminator, within the limit) and puts the last action; the value the bytes
   counted.  So the trace (the actions', the characters' and the foldings' records) and the
   actions' texts, read back (a number by format_number's inverse), give the value
   (inv_emit_string_data_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern short char_type_width_string __asm__("DAT_004bdb84");
extern unsigned int current_block_string __asm__("DAT_004bd66c");
extern int lib_mb_cur_max_string __asm__("DAT_004b651c");
extern unsigned short *lib_pctype_string __asm__("PTR_DAT_004b6310");
extern int __cdecl lib_isctype_string(int c, int type) __asm__("__isctype");
int inv_format_number(const char *text, int *value);

static int printable_string(unsigned int c)
{
  return c < 0x80 && (lib_mb_cur_max_string <= 1 ? lib_pctype_string[c] & 0x157 : lib_isctype_string((int)c, 343)) && c != '\\' && c != '$' && c != '"';
}

int inv_emit_string_data_member(int section, int second_word, int third_word, unsigned int limit, unsigned int value, const InvDriverCall *calls, int count)
{
  int width = char_type_width_string, k = 2, line = 0, quoted = 0, n, number;
  unsigned int bytes = 0, action;
  const char *text;
  if ( count < 2 || calls[0].kind != INV_DRIVER_NEW_DATA_STRING || (int)calls[0].a != section || (int)calls[0].b != second_word || (int)calls[0].c != third_word
       || calls[1].kind != INV_DRIVER_BEGIN_CHAR )
    return 0;
  action = calls[0].value, text = *(const char *const *)(action + 36);
  for ( ;; )
  {
    unsigned int c;
    if ( k >= count || calls[k].kind != INV_DRIVER_NEXT_CHAR )
      return 0;
    if ( calls[k++].d )   /* (the end flag) */
      break;
    if ( k >= count || calls[k].kind != INV_DRIVER_FOLD_WIDTH || calls[k].a != calls[k - 1].value || (int)calls[k].b != 8 * width || calls[k].c )
      return 0;
    c = calls[k++].value;
    if ( !limit || bytes < limit )
    {
      if ( line > 32 )   /* (the line closed and put; a new action) */
      {
        if ( quoted )
        {
          if ( *text++ != '"' )
            return 0;
          quoted = 0;
        }
        if ( *text || k + 1 >= count || calls[k].kind != INV_DRIVER_INSERT_TAIL || calls[k].a != current_block_string || calls[k].b != action || calls[k].c
             || calls[k + 1].kind != INV_DRIVER_NEW_DATA_STRING || (int)calls[k + 1].a != section || calls[k + 1].b || calls[k + 1].c )
          return 0;
        action = calls[k + 1].value, text = *(const char *const *)(action + 36), k += 2, line = 0;
      }
      if ( width != 1 || !printable_string(c) )
      {
        if ( quoted )
        {
          if ( *text++ != '"' )
            return 0;
          ++line, quoted = 0;
        }
        if ( line )
        {
          if ( *text++ != ',' )
            return 0;
          ++line;
        }
        if ( *text == '-' || (n = inv_format_number(text, &number)) < 0 || (unsigned int)number != c )
          return 0;
        text += n, line += n;
      }
      else
      {
        if ( !quoted )
        {
          if ( line )
          {
            if ( *text++ != ',' )
              return 0;
            ++line;
          }
          if ( *text++ != '"' )
            return 0;
          ++line, quoted = 1;
        }
        if ( (unsigned char)*text++ != c )
          return 0;
        ++line;
      }
    }
    bytes += (unsigned int)width;
  }
  if ( quoted )
  {
    if ( *text++ != '"' )
      return 0;
    ++line;
  }
  if ( !limit || bytes < limit )
  {
    bytes += (unsigned int)width;
    if ( line && *text++ != ',' )
      return 0;
    if ( *text++ != '0' )
      return 0;
  }
  return !*text && k + 1 == count && calls[k].kind == INV_DRIVER_INSERT_TAIL && calls[k].a == current_block_string && calls[k].b == action && !calls[k].c
         && value == bytes;
}
