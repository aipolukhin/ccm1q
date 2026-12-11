/* Inverse of ccm_scan_token (0046c252), from its code: a token pushed back (DAT_004acae4)
   copied into the record (0x38 bytes of DAT_004b8be8), the flag cleared, and given (the
   diagnostic position DAT_004bdcac its line) unless mode 1 wants white space (codes 56, 55)
   or mode 2 a newline (56).  Else, token by token: a character read (source_getc), the
   record started at its line (source_char_line, start_token), the last two lines kept
   (DAT_004acae8 the one before, DAT_004acaec and the diagnostic position this); the end
   (-1) code 63; white space (class 8 of the table PTR_DAT_004b6310), and "/" before "*"
   (as 99) or, when line comments are allowed, "/" (as 67), skipped by mode
   (skip_white_and_comments, stop for modes other than 1): mode 1 the next token, 2 a
   newline (55) given else the next, 3 its code given; another "/" read back (src_push).
   Then the flag DAT_004acae0 cleared; "L" before a quote a wide literal
   (scan_quoted_literal, codes 59 for "'", 58 for '"'); a letter, "_" or DAT_004b54ac an
   identifier (the characters of classes 0x107, "_" and it appended; the next read back;
   57); a digit or "." before one a number (scan_number_token); in a header line
   (DAT_004a3a5c) '"' or "<" a header name to its closer ('"', ">"; a newline the message
   and read back) (61); a quote a literal; another character appended and by it the
   operator's code (two- and three-character ones: the doubled character +32, "=" after
   it +16, "->" 31, "->*" 52, ".*" 51, "..." 30, "::" 53, "##" 48; the dialect option for
   the C++ ones); the code given unless mode 0 (its print: a trap stub, as the other mode
   0 paths).  Appended characters: the token's length (+2) one more, the byte at the text
   end (DAT_004bd12c) while room is left (DAT_004bd130), else spill_token_text.  So the
   state before (the pushed flag, the last line, the flag DAT_004acae0) and the trace of the
   top calls (start_token with the text end and room it left) are a member when the replay
   of the code on them gives the calls, the value and the state now: the record copied or
   the length, room, end and bytes since the last start or spill, the lines, the position,
   the flags (inv_ccm_scan_token_member: 1, or 0; -1 unmodelled: mode 0's trap stubs, the
   wide character classes (DAT_004b651c above 1)).  Each call's effects are its inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned char saved_token_scan[56] __asm__("DAT_004b8be8");
extern int pushed_scan __asm__("DAT_004acae4");
extern int line_before_scan __asm__("DAT_004acae8");
extern int line_scan __asm__("DAT_004acaec");
extern int flag_scan __asm__("DAT_004acae0");
extern int diagnostic_position_scan __asm__("DAT_004bdcac");
extern int wide_classes_scan __asm__("DAT_004b651c");
extern const unsigned short *class_table_scan __asm__("PTR_DAT_004b6310");
extern unsigned char extra_letter_scan __asm__("DAT_004b54ac");
extern char header_line_scan __asm__("DAT_004a3a5c");
extern unsigned char spill_buffer_scan[252] __asm__("DAT_004bd144");
extern unsigned char *text_end_scan __asm__("DAT_004bd12c");
extern int room_scan __asm__("DAT_004bd130");
extern const unsigned char *token_record_scan __asm__("DAT_004bd134");

#define PENDING 4096
static const InvDriverCall *trace;
static int trace_count, trace_at, broken, room, appended, pending;
static unsigned char *end, *pending_at[PENDING], pending_char[PENDING];

/* broken: 1 not the code's, 2 unmodelled */
static const InvDriverCall *expect(int kind, unsigned int a)
{
  if ( broken || trace_at >= trace_count || trace[trace_at].kind != kind || trace[trace_at].a != a )
    return broken = broken ? broken : 1, (const InvDriverCall *)0;
  return &trace[trace_at++];
}

static unsigned int next(void)
{
  const InvDriverCall *g = expect(INV_DRIVER_GETC, 0);
  return g ? g->value : 0xfffffffeu;
}

static void push(unsigned int c)
{
  expect(INV_DRIVER_SRC_PUSH, c);
}

static int classed(unsigned int c, int mask)
{
  if ( c >= 0x80 )
    return 0;
  if ( wide_classes_scan > 1 )
    return broken = 2, 0;
  return (class_table_scan[c] & mask) != 0;
}

static void keep(unsigned char *at, unsigned int c)
{
  if ( pending == PENDING )
    broken = 2;
  else
    pending_at[pending] = at, pending_char[pending++] = (unsigned char)c;
}

static void append(unsigned int c)
{
  ++appended;
  if ( --room )
    keep(end++, c);
  else if ( expect(INV_DRIVER_SPILL_TEXT, (unsigned char)c) )
    room = 249, end = spill_buffer_scan + 1, pending = 0, keep(spill_buffer_scan, c);
}

static int dialect(void)
{
  const InvDriverCall *d = expect(INV_DRIVER_DIALECT, 0);
  return d ? (int)d->value : 0;
}

/* the token finished by the scanner itself: the code's record and the text state now */
static int finished(int code, int value)
{
  int k;
  expect(INV_DRIVER_FINISH_TEXT, (unsigned short)code);
  if ( broken )
    return broken == 2 ? -1 : 0;
  for ( k = 0; k < pending; ++k )
    if ( *pending_at[k] != pending_char[k] )
      return 0;
  return (short)value == (short)code && token_record_scan && *(const short *)token_record_scan == (short)code
         && *(const unsigned short *)(token_record_scan + 2) == (unsigned short)appended && room_scan == room && text_end_scan == end;
}

/* an operator's code from its first character (appended), its finish included: 1, 0, -1 */
static int operator(unsigned int c, int value)
{
  unsigned int after;
  int code;
  switch ( c )
  {
    case '!': code = 12; goto l175;
    case '%': code = 9; goto l175;
    case '*': code = 7; goto l175;
    case '/': code = 8; goto l175;
    case '=': code = 11; goto l175;
    case '^': code = 10; goto l175;
    case '&': code = 5; goto l163;
    case '+': code = 3; goto l163;
    case '|': code = 6; goto l163;
    case '<': code = 1; goto l142;
    case '>': code = 2; goto l142;
    case '(': return finished(13, value);
    case ')': return finished(14, value);
    case ',': return finished(44, value);
    case ';': return finished(32, value);
    case '?': return finished(42, value);
    case '[': return finished(15, value);
    case ']': return finished(16, value);
    case '{': return finished(39, value);
    case '}': return finished(40, value);
    case '~': return finished(41, value);
    case '#':
      if ( (after = next()) == '#' )
        return append('#'), finished(48, value);
      return push(after), finished(47, value);
    case '-':
      code = 4;
      if ( (after = next()) != '>' )
        goto l164;
      append('>');
      if ( !dialect() )
        return finished(31, value);
      if ( (after = next()) == '*' )
        return append('*'), finished(52, value);
      return push(after), finished(31, value);
    case '.':
      if ( (after = next()) == '*' && dialect() )
        return append('*'), finished(51, value);
      if ( after != '.' )
        return push(after), finished(29, value);
      if ( (after = next()) != '.' )
        return push(after), push('.'), finished(29, value);
      return append('.'), append('.'), finished(30, value);
    case ':':
      if ( !dialect() )
        return finished(43, value);
      if ( (after = next()) == ':' )
        return append(':'), finished(53, value);
      return push(after), finished(43, value);
    default:
      return finished(62, value);
  }
l142:
  if ( (after = next()) != c )
    goto l176;
  append(c), code += 32;
l175:
  after = next();
l176:
  if ( after == '=' )
    append('='), code += 16;
  else
    push(after);
  return finished(code, value);
l163:
  after = next();
l164:
  if ( after != c )
    goto l176;
  append(after), code += 32;
  return finished(code, value);
}

/* a literal or number scanned by its callee: the call and the value its (or the record's) */
static int literal(const unsigned char *token, unsigned int quote, int wide, int value)
{
  if ( !expect(INV_DRIVER_SCAN_QUOTED, (unsigned int)token) || trace[trace_at - 1].b != quote || trace[trace_at - 1].c != (unsigned int)wide )
    return broken == 2 ? -1 : 0;
  expect(INV_DRIVER_FINISH_TEXT, (unsigned short)(59 - (quote == '"')));
  if ( broken )
    return broken == 2 ? -1 : 0;
  return (short)value == *(const short *)token;
}

/* the lines, position and flag the code (or the last skip) left; the flag unknown after a
   skip (it may set it) until a start reads it */
static int line_before, line, position, flag, flag_known;
static int kept(void)
{
  return line_before_scan == line_before && line_scan == line && diagnostic_position_scan == position && (!flag_known || flag_scan == flag) && !pushed_scan;
}

int inv_ccm_scan_token_member(const unsigned char *token, int mode, int value, const InvScanBefore *before, const InvDriverCall *calls, int count)
{
  const InvDriverCall *t;
  unsigned int c, after;
  int r;
  trace = calls, trace_count = count, trace_at = 0, broken = 0;
  line = before->line, flag = before->flag, flag_known = 1;
  if ( before->pushed )
  {
    short code = *(const short *)saved_token_scan;
    if ( (mode != 1 || (code != 56 && code != 55)) && (mode != 2 || code != 56) )
      return !count && !memcmp(token, saved_token_scan, 56) && (short)value == code && diagnostic_position_scan == ((const int *)token)[1]
             && line_scan == line && !pushed_scan;
  }
  for ( ;; )
  {
    c = next();
    if ( !(t = expect(INV_DRIVER_CHAR_LINE, 0)) || !(t = expect(INV_DRIVER_START_TOKEN, (unsigned int)token)) || t->b != trace[trace_at - 2].value )
      return broken == 2 ? -1 : 0;
    if ( flag_known && (int)t->e != flag )
      return 0;
    room = (int)t->d, end = (unsigned char *)t->c, appended = 0, pending = 0;
    line_before = line, position = line = (int)t->b, flag = (int)t->e, flag_known = 1;
    if ( c == 0xffffffffu )
    {
      expect(INV_DRIVER_FINISH_TEXT, 63);
      if ( broken )
        return broken == 2 ? -1 : 0;
      return trace_at == count && (short)value == 63 && kept();
    }
    if ( classed(c, 8) )
      goto white;
    if ( broken )
      return -1;
  slash:
    if ( c != '/' )
      goto letters;
    if ( (after = next()) == '*' )
    {
      c = 99;
      goto white;
    }
    if ( (t = expect(INV_DRIVER_LINE_COMMENTS, 0)) && t->value && after == '/' )
    {
      c = 67;
      goto white;
    }
    push(after);
    goto letters;
  white:
    if ( !mode )
      return -1;
    if ( !(t = expect(INV_DRIVER_SKIP_WHITE, (unsigned int)token)) || t->b != c || t->c != (unsigned int)(mode != 1) )
      return broken == 2 ? -1 : 0;
    line = (int)t->d, line_before = (int)t->e, position = (int)t->out, flag_known = 0;
    if ( mode == 1 || (mode == 2 && (short)t->value != 55) )
      continue;
    if ( mode == 2 || mode == 3 )
      return trace_at == count && (short)value == (short)t->value && kept();
    goto slash;
  letters:
    flag = 0, flag_known = 1;
    if ( c == 'L' )
    {
      after = next();
      if ( after == '"' || after == '\'' )
      {
        if ( !mode )
          return -1;
        return (r = literal(token, after, 1, value)) != 1 ? r : trace_at == count && kept();
      }
      push(after);
    }
    if ( classed(c, 0x103) || c == '_' || c == extra_letter_scan )
    {
      do
      {
        do
        {
          append(c);
          c = next();
          if ( c >= 0x80 || broken )
            break;
        }
        while ( classed(c, 0x107) );
      }
      while ( !broken && (c == '_' || c == extra_letter_scan) );
      push(c);
      return (r = finished(57, value)) != 1 ? r : trace_at == count && kept();
    }
    if ( c == '.' )
    {
      after = next();
      push(after);
    }
    if ( (c == '.' && classed(after, 4)) || classed(c, 4) )
    {
      if ( !mode )
        return -1;
      if ( !(t = expect(INV_DRIVER_SCAN_NUMBER, (unsigned int)token)) || t->b != (unsigned char)c )
        return broken == 2 ? -1 : 0;
      return trace_at == count && (short)value == (short)t->value && kept();
    }
    if ( broken )
      return broken == 2 ? -1 : 0;
    if ( header_line_scan && (c == '"' || c == '<') )
    {
      unsigned int closer = c == '"' ? '"' : '>';
      append(c);
      while ( !broken && (c = next()) != closer )
      {
        if ( c == 10 )
        {
          push(10);
          break;
        }
        append(c);
      }
      append(closer);
      return (r = finished(61, value)) != 1 ? r : trace_at == count && kept();
    }
    if ( c == '"' || c == '\'' )
    {
      if ( !mode )
        return -1;
      return (r = literal(token, c, 0, value)) != 1 ? r : trace_at == count && kept();
    }
    append(c);
    if ( (r = operator(c, value)) != 1 )
      return r;
    if ( !mode && *(const short *)token != 47 )
      return -1;
    return trace_at == count && kept();
  }
}
