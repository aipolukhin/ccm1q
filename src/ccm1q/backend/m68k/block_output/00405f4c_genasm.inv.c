/* Inverse of genasm (00405f4c), from its code: each piece of an asm statement's list (+5
   its raw mode, +6 its kind) written through genasm_put_raw (the "any written" and "line
   begun" flags carried): kind 1 its text (+8); kind 2 its variable (+8): a class-102 one's
   location at the event (get_local_data: 96 frame or 97 register), another's class (+0x14)
   and value (+4): 1, 8, 16 "_" and its gensym (the number +0x0c: octal digits)
   or its name (+0x30); 96 the offset forms (A6 under frame_pointer_mode 3, else A7: the
   table's entries 4..7): with the variable's flag 0x100 entry 4, "-", the negated value's
   format_number, entry 5 (and DAT_004bd69c 1 without A6), else entry 6, the value's
   format_number, entry 7; 97 the register's text; then a newline for a begun line, and
   "=\n" for the last piece's raw mode when anything was written.  So the text written,
   read against the list, gives the event: the fixed pieces must be written so; a
   class-102 piece's location read from the text (the offset's digits, every split that
   leaves the rest readable; the register names that start there) gives the events whose
   location it is (inv_get_local_data); the events are the intersection over those pieces
   (the union over the readings).  The intervals (*lows, *highs, at most max), their
   number (one [0, 0xffffffff] with no class-102 piece), or -1 when the text is not the
   list's. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned char frame_pointer_mode_genasm __asm__("DAT_004bd6a1");
extern char *a6_forms_genasm[8] __asm__("PTR_DAT_004ae7d8");
extern char *a7_forms_genasm[8] __asm__("PTR_DAT_004ae7f8");
extern char underscore_genasm[] __asm__("DAT_004a16bc");
extern char minus_genasm[] __asm__("DAT_004a16b8");
extern char terminator_genasm[] __asm__("DAT_004a16e8");
extern char line_terminator_genasm[] __asm__("DAT_004a16ec");
extern char *register_placeholders_genasm[] __asm__("PTR_DAT_004ac0a8");
extern char *register_names_genasm[] __asm__("PTR_DAT_004abf78");
extern char shift_registers_genasm __asm__("DAT_004bd6a0");
extern unsigned char register_count_genasm __asm__("DAT_004ac10c");
extern char *__cdecl format_number_genasm(char *destination, unsigned int number, int is_signed) __asm__("FUN_0048f510");
int snprintf(char *out, unsigned int size, const char *format, ...);

typedef struct { const char *w; int any, begun; } State;

/* a text as genasm_put_raw writes it, matched at the state's place */
static int put(State *s, const char *text, int raw)
{
  for ( ; *text; ++text )
  {
    s->any = 1;
    if ( raw && !s->begun && *s->w++ != '!' )
      return 0;
    if ( *s->w++ != *text )
      return 0;
    s->begun = 1;
    if ( *text == '\n' )
    {
      unsigned int n = (unsigned int)strlen(line_terminator_genasm);
      s->begun = 0;
      if ( raw )
      {
        if ( strncmp(s->w, line_terminator_genasm, n) )
          return 0;
        s->w += n, s->any = 0;
      }
    }
  }
  return 1;
}

#define RANGES 64
typedef struct { unsigned int low[RANGES], high[RANGES]; int n; } Ranges;
static Ranges result;
static const char *text_end;

static void add_ranges(const Ranges *r)
{
  int k;
  for ( k = 0; k < r->n && result.n < RANGES; ++k )
    result.low[result.n] = r->low[k], result.high[result.n++] = r->high[k];
}

/* two sorted range lists' intersection */
static void intersect(const Ranges *a, const unsigned int *lows, const unsigned int *highs, int n, Ranges *out)
{
  int i = 0, j = 0;
  out->n = 0;
  while ( i < a->n && j < n && out->n < RANGES )
  {
    unsigned int low = a->low[i] > lows[j] ? a->low[i] : lows[j], high = a->high[i] < highs[j] ? a->high[i] : highs[j];
    if ( low <= high )
      out->low[out->n] = low, out->high[out->n++] = high;
    if ( a->high[i] < highs[j] )
      ++i;
    else
      ++j;
  }
}

static int walk(const unsigned char *piece, State s, const Ranges *events, int last_raw, int depth);

/* a class-102 piece read as (class, value): its events met with the walk's, then the rest */
static int located(const unsigned char *piece, State s, const Ranges *events, const unsigned char *variable, int location_class, unsigned int value, int depth)
{
  unsigned int lows[RANGES], highs[RANGES];
  int n = inv_get_local_data((const unsigned int *const *)variable, (signed char)location_class, value, lows, highs, RANGES);
  Ranges met;
  intersect(events, lows, highs, n, &met);
  return met.n ? walk(*(const unsigned char *const *)piece, s, &met, piece[5], depth + 1) : 0;
}

static int walk(const unsigned char *piece, State s, const Ranges *events, int last_raw, int depth)
{
  const unsigned char *variable;
  char **forms = frame_pointer_mode_genasm == 3 ? a6_forms_genasm : a7_forms_genasm;
  int raw, found = 0;
  if ( depth > 4096 )
    return 0;
  if ( !piece )
  {
    /* the end: the line's newline, the last piece's terminator, nothing more */
    if ( s.begun && *s.w++ != '\n' )
      return 0;
    if ( last_raw && s.any && strncmp(s.w, terminator_genasm, strlen(terminator_genasm)) )
      return 0;
    if ( last_raw && s.any )
      s.w += strlen(terminator_genasm);
    if ( s.w != text_end )
      return 0;
    add_ranges(events);
    return 1;
  }
  raw = piece[5];
  if ( piece[6] == 1 )
    return put(&s, (const char *)piece + 8, raw) ? walk(*(const unsigned char *const *)piece, s, events, raw, depth + 1) : 0;
  if ( piece[6] != 2 )
    return 0;
  variable = *(const unsigned char *const *)(piece + 8);
  if ( (signed char)variable[20] != 102 )
  {
    /* a fixed location: its text as the code makes it */
    char number[64];
    int location_class = (signed char)variable[20];
    unsigned int value = *(const unsigned int *)(variable + 4), symbol = *(const unsigned int *)(variable + 12);
    if ( location_class == 1 || location_class == 8 || location_class == 16 )
    {
      if ( !put(&s, underscore_genasm, raw) )
        return 0;
      if ( symbol )
        snprintf(number, sizeof(number), "%o", symbol);
      if ( !put(&s, symbol ? number : (const char *)variable + 48, raw) )
        return 0;
    }
    else if ( location_class == 96 )
    {
      if ( *(const unsigned int *)(variable + 8) & 0x100 )
      {
        format_number_genasm(number, -value, 0);
        if ( !put(&s, forms[4], raw) || !put(&s, minus_genasm, raw) || !put(&s, number, raw) || !put(&s, forms[5], raw) )
          return 0;
      }
      else if ( format_number_genasm(number, value, 0), !put(&s, forms[6], raw) || !put(&s, number, raw) || !put(&s, forms[7], raw) )
        return 0;
    }
    else if ( location_class == 97 )
    {
      char **table = shift_registers_genasm ? register_placeholders_genasm : register_names_genasm;
      if ( value >= register_count_genasm || !table[value] || !put(&s, table[value], raw) )
        return 0;
    }
    else
      return 0;
    return walk(*(const unsigned char *const *)piece, s, events, raw, depth + 1);
  }
  {
    /* a class-102 location: an offset (every split of its digits) or a register */
    State t = s;
    int flagged = (*(const unsigned int *)(variable + 8) & 0x100) != 0, r, k;
    char **table = shift_registers_genasm ? register_placeholders_genasm : register_names_genasm;
    if ( put(&t, forms[flagged ? 4 : 6], raw) && (!flagged || put(&t, minus_genasm, raw)) )
    {
      const char *start;
      int bang = raw && !t.begun;
      if ( !bang || *t.w == '!' )
      {
        start = t.w + bang;
        for ( k = 1; k <= 10 && start[k - 1]; ++k )
        {
          char digits[16];
          int value;
          State u = t;
          memcpy(digits, start, (unsigned int)k), digits[k] = 0;
          if ( inv_format_number(digits, &value) != k || digits[0] == '-' )
            continue;
          u.w = start + k, u.begun = 1, u.any = 1;
          if ( put(&u, forms[flagged ? 5 : 7], raw) )
            found |= located(piece, u, events, variable, 96, flagged ? (unsigned int)-value : (unsigned int)value, depth);
        }
      }
    }
    for ( r = 0; r < register_count_genasm && table[r]; ++r )
    {
      State u = s;
      if ( table[r][0] && put(&u, table[r], raw) )
        found |= located(piece, u, events, variable, 97, (unsigned int)r, depth);
    }
  }
  return found;
}

int inv_genasm(const char *written, const unsigned char *list, unsigned int *lows, unsigned int *highs, int max)
{
  State s;
  Ranges all;
  int k;
  s.w = written, s.any = 0, s.begun = 0, text_end = written + strlen(written), result.n = 0;
  all.n = 1, all.low[0] = 0, all.high[0] = 0xffffffffu;
  if ( !walk(list, s, &all, 0, 0) )
    return -1;
  for ( k = 0; k < result.n && k < max; ++k )
    lows[k] = result.low[k], highs[k] = result.high[k];
  return result.n;
}
