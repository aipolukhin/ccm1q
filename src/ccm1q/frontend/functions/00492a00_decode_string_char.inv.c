/* Inverse of decode_string_char (00492a00), from its code: the next character of a string at
   the cursor, its state across calls in globals (DAT_004bc1dc the state, DAT_004bc1d8 the
   value, DAT_004be894 the escape's start, DAT_004be890 a numeric escape seen, DAT_004be891
   an overflow): a plain byte its value (the quote DAT_004be892 the end, doubled under
   DAT_004b5d80 one quote); a backslash starts an escape: a letter escape its code, \x hex
   digits (hex_digit_value), \u four of them (under DAT_004b5d84; a non-digit the value
   0x10000 and the end), octal digits (octal_digit_value, at most three); the end byte the
   end; the end flag *end, the cursor moved, the value the character.  The string's bytes
   are not changed, so with the globals before and the trace of the digit calls it is a
   member when the replay of the automaton gives the calls and the globals, cursor, flag and
   value now (inv_decode_string_char_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int state_decode __asm__("DAT_004bc1dc");
extern int value_decode __asm__("DAT_004bc1d8");
extern const char *escape_decode __asm__("DAT_004be894");
extern char numeric_decode __asm__("DAT_004be890");
extern char overflow_decode __asm__("DAT_004be891");
extern char quote_decode __asm__("DAT_004be892");
extern char doubled_decode __asm__("DAT_004b5d80");
extern int unicode_decode __asm__("DAT_004b5d84");
static const InvDriverCall *trace;
static int trace_count, trace_at, broken;
static int digit(int kind, int c)
{
  if ( broken || trace_at >= trace_count || trace[trace_at].kind != kind || (int)trace[trace_at].a != c )
    return broken = 1, -1;
  return (int)trace[trace_at++].value;
}
int inv_decode_string_char_member(const char *cursor_before, const char *const *cursor, const char *end_flag, int value, const InvDecodeBefore *before,
                                  const InvDriverCall *calls, int count)
{
  const unsigned char *p = (const unsigned char *)cursor_before;
  int state = before->state, v = before->value, ended = 0, k, d;
  const char *escape = before->escape;
  char numeric = before->numeric, overflow = before->overflow;
  trace = calls, trace_count = count, trace_at = 0, broken = 0;
  if ( !state )
    overflow = 0, numeric = 0;
  for ( ;; )
  {
    unsigned char c = *p++;
    if ( !c )
    {
      ended = 1;
      if ( !state )
        v = 0;
      break;
    }
    if ( state == 0 )
    {
      if ( c == 92 )
      {
        escape = (const char *)p - 1, v = 0, state = 1;
        continue;
      }
      if ( (unsigned char)quote_decode == c )
      {
        if ( doubled_decode && *p == (unsigned char)quote_decode )
          ++p;
        else
          ended = 1;
      }
      v = c;
      break;
    }
    if ( state == 1 )
    {
      static const char letters[] = "abfnrtv";
      static const int codes[] = {7, 8, 12, 10, 13, 9, 11};
      const char *at = c ? strchr(letters, c) : 0;
      if ( at )
      {
        v = codes[at - letters], state = 0;
        break;
      }
      if ( c == 'u' && unicode_decode )
      {
        for ( k = 4; k; --k )
        {
          d = digit(INV_DRIVER_HEX_DIGIT, (signed char)*p++);
          if ( d < 0 )
          {
            v = 0x10000, --p, ended = 1;
            break;
          }
          v = v * 16 + d;
        }
        if ( !k )
          state = 0;
        break;
      }
      if ( c == 'x' )
      {
        v = 120, state = 2;
        continue;
      }
      d = digit(INV_DRIVER_OCTAL_DIGIT, c);
      if ( d < 0 )
      {
        v = c, state = 0;
        break;
      }
      v = d, state = 4, numeric = 1;
      continue;
    }
    if ( state == 2 || state == 3 )
    {
      d = digit(INV_DRIVER_HEX_DIGIT, c);
      if ( d < 0 )
      {
        --p, state = 0;
        break;
      }
      if ( state == 2 )
        v = 0;
      if ( (unsigned int)v > 0x0fffffffu )
        overflow = 1;
      v = v * 16 + d, state = 3, numeric = 1;
      continue;
    }
    if ( state == 4 || state == 5 )
    {
      d = digit(INV_DRIVER_OCTAL_DIGIT, c);
      if ( d < 0 )
      {
        --p, state = 0;
        break;
      }
      v = v * 8 + d;
      if ( state != 4 )
      {
        state = 0;
        break;
      }
      state = 5;
      continue;
    }
    break;
  }
  if ( !state )
    escape = 0;
  return !broken && trace_at == count && state_decode == state && value_decode == v && escape_decode == escape && numeric_decode == numeric
         && overflow_decode == overflow && *cursor == (const char *)p && *end_flag == (char)ended && value == v;
}
