/* Inverse of sds_replace (0046e0ad), from its code: the template walked as it walks it
   (quoted text skipped with skip_quoted, characters outside the target region skipped,
   braces counting regions, the target region's end ending the expansion), literal
   characters copied, and per '$' directive:
     % 0 ~   the current node's constant: an integer (the value, its lowest set bit or of
             its complement; ":s" the adjusted bits), printed by format_number signed or
             unsigned, with flag 8 behind '%' [adjust text "-_998"] ['+'];  a float part
             (":0", ":1": a word, unsigned); a symbol '_' name ['+'] [signed offset].
             (":b", ":B", ":w" call emit_constant_part, a trap stub of the Linux build:
             outside it; no template of the binary has them); without ':' a floating
             constant's text by ccm_float_operand_text: ':' and 1 to 16 hexadecimal
             digits, the last not '0' unless the only one.
     ( )     "$(", "$)"
     1..9 l r c x y z   an operand fragment: an expansion the inverse does not see into
             (any text), its ":n" region, ":z", and ":x" displacement / '%' address edits
             (taken back out by their inverses)
     C I     with the drop-left / special-temporary state the template on past "$Z"
     E       the end;  J  the stack text "\n\t.STK\t-<count>" when the internal stack
             adjustment is on (count = unit * digit);  N  the template's text to its next '$'
     L O P R m   a size / mode number (unsigned);  g G h H  '_' and an internal name id
   With inv_sds_replace_rputs the output is rputs's (0046f698: the expansion's braces dropped, "$(" "$)" written as
   '{' '}'), the text the stream and the bytes have.
   So an output parses into parts (each directive's segment and value) along the
   template; the state the code reads (node kind, signedness, flags, policy, drop-left,
   special temporary, stack adjustment) is the alternatives.  The parses are counted from
   each (template place, output place, region, brace depth, named) state (glibc tsearch
   keeps the counts) and given out up to max. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char digit_values_template[256] __asm__("DAT_004becc0");
extern char constant_adjust_text_template[] __asm__("s_-_998_004ace0c");
extern char stack_format_template[] __asm__("s_.STK_-%s_004ace5c");
extern char *__cdecl format_number_template(char *out, unsigned int number, int is_signed) __asm__("FUN_0048f510");
void *tsearch(const void *key, void **root, int (*compare)(const void *, const void *));
void tdestroy(void *root, void (*free_node)(void *));
int snprintf(char *out, unsigned int size, const char *format, ...);

typedef struct
{
  int t, o, region, depth, named;
} State;
typedef struct
{
  State key;
  double count;
} Memo;
typedef struct
{
  const char *template, *output;
  int target, skip_quoted, length;
  void *memo;
  InvTemplateParse *parses;
  int max, found, emitting;
  InvTemplatePart parts[INV_TEMPLATE_PARTS];
  int nparts;
  int (*filter)(void *ctx, const InvTemplatePart *part, const char *output);
  void *filter_ctx;
} Context;

static int compare_states(const void *a, const void *b)
{
  return memcmp(&((const Memo *)a)->key, &((const Memo *)b)->key, sizeof(State));
}

static double walk(Context *c, State s);
int inv_sds_replace_rputs;   /* the output as rputs (0046f698) wrote it: braces dropped, "$(" "$)" as '{' '}' */

/* a directive's part and the state after it: counted, or (emitting) given out along the
   branches whose count is not 0 */
static double next_part(Context *c, State s, const InvTemplatePart *part)
{
  double n;
  if ( !c->emitting )
    return walk(c, s);
  if ( c->found >= c->max || c->nparts >= INV_TEMPLATE_PARTS )
    return 0;
  c->emitting = 0, n = walk(c, s), c->emitting = 1;
  if ( !n )
    return 0;
  c->parts[c->nparts++] = *part;
  walk(c, s);
  --c->nparts;
  return n;
}

/* the format_number spellings at the output place: their ends and values */
static int numbers(const Context *c, int o, int signed_allowed, int *ends, int *values)
{
  char text[16];
  int n = 0, e, value;
  for ( e = o + 1; e <= c->length && e - o < 13; ++e )
  {
    memcpy(text, c->output + o, (unsigned int)(e - o)), text[e - o] = 0;
    if ( inv_format_number(text, &value) == e - o && (signed_allowed || text[0] != '-') )
      ends[n] = e, values[n++] = value;
  }
  return n;
}

/* an operand fragment: any text, its edits taken back out; then the template past them */
static double fragment(Context *c, State s, int directive)
{
  const char *tpl = c->template;
  int modifier = 0, e, after, displacement = 0, has_x = 0, address_at = -1, address_count = 0;
  double total = 0;
  InvTemplatePart part;
  memset(&part, 0, sizeof(part));
  part.directive = (char)directive;
  if ( (directive == 'l' || directive == 'r' || directive == 'c' || directive == 'x' || directive == 'y' || directive == 'z') && tpl[s.t] == ':'
       && tpl[s.t + 1] == 'z' )
    s.t += 2, part.form = 'z';
  if ( tpl[s.t] == ':' && (unsigned char)digit_values_template[(unsigned char)tpl[s.t + 1]] <= 9 )
    modifier = digit_values_template[(unsigned char)tpl[s.t + 1]], s.t += 2;
  part.extra = modifier;
  after = s.t;
  if ( tpl[after] == ':' && tpl[after + 1] == 'x' )
  {
    has_x = 1, after += 2;
    while ( (unsigned char)digit_values_template[(unsigned char)tpl[after]] < 16 )
      displacement = (int)((unsigned int)displacement * 16u + (unsigned int)digit_values_template[(unsigned char)tpl[after]]), ++after;
    if ( tpl[after] == ';' )
      ++after;
    else if ( tpl[after] == '%' )
    {
      const char *closing = strchr(tpl + after + 1, '%');
      if ( !closing )
        return 0;   /* (an internal error) */
      address_at = after + 1, address_count = (int)(closing - (tpl + after + 1)), after = (int)(closing - tpl) + 1;
    }
  }
  for ( e = s.o; e <= c->length; ++e )
  {
    State next = s;
    next.t = after, next.o = e;
    part.at = (short)s.o, part.length = (short)(e - s.o), part.value = displacement;
    if ( has_x && (displacement || address_at >= 0) )
      part.form = 'e';   /* (an edited fragment: its segment is the edit's output) */
    if ( has_x && (displacement || address_at >= 0) )
    {
      char text[512];
      int length = e - s.o;
      if ( length >= (int)sizeof(text) )
        break;
      memcpy(text, c->output + s.o, (unsigned int)length), text[length] = 0;
      if ( address_at >= 0 && (length = inv_ccm_edit_address_fragment(tpl + address_at, address_count, text, length)) < 0 )
        continue;
      if ( displacement && inv_lines_undo_displacement(displacement, text, length) < 0 )
        continue;
    }
    if ( c->filter && !c->filter(c->filter_ctx, &part, c->output) )
      continue;   /* (a fragment the caller knows otherwise) */
    total += next_part(c, next, &part);
  }
  return total;
}

/* the constant directives % 0 ~ */
static double constant(Context *c, State s, int directive)
{
  const char *tpl = c->template, *out = c->output;
  double total = 0;
  int ends[16], values[16], n, k, sgn, o = s.o;
  InvTemplatePart part;
  memset(&part, 0, sizeof(part));
  part.directive = (char)directive;
  /* an integer: ":s" (for 0), then the modifier (b, B, w: outside the build) */
  {
    State t2 = s;
    if ( directive == '0' && tpl[t2.t] == ':' && tpl[t2.t + 1] == 's' )
      t2.t += 2;
    if ( !(tpl[t2.t] == ':' && (tpl[t2.t + 1] == 'b' || tpl[t2.t + 1] == 'B' || tpl[t2.t + 1] == 'w')) )
    {
      for ( sgn = 0; sgn < 2; ++sgn )
      {
        int start = o, percent, adjust, plus;
        for ( percent = 0; percent < 2; ++percent )
          for ( adjust = 0; adjust < 1 + percent; ++adjust )
            for ( plus = 0; plus < 1 + percent; ++plus )
            {
              int at = start, alen = (int)strlen(constant_adjust_text_template);
              if ( percent && (at >= c->length || out[at] != '%') )
                continue;
              at += percent;
              if ( adjust && (c->length - at < alen || strncmp(out + at, constant_adjust_text_template, (unsigned int)alen)) )
                continue;
              at += adjust ? alen : 0;
              if ( plus && (at >= c->length || out[at] != '+') )
                continue;
              at += plus;
              n = numbers(c, at, sgn, ends, values);
              for ( k = 0; k < n; ++k )
              {
                int bits = values[k], wants_plus = !sgn || bits >= 0, adjust_cond = (!sgn && !bits) || (sgn && bits <= 0);
                State next = t2;
                if ( percent && (plus != wants_plus || (adjust && !adjust_cond)) )
                  continue;
                if ( !sgn && bits < 0 && out[at] == '-' )
                  continue;
                if ( sgn && (bits < 0) != (out[at] == '-') )
                  continue;   /* (format_number 0048f510 prints a negative signed value with its '-') */
                next.o = ends[k];
                part.form = percent ? 'p' : 'i', part.at = (short)o, part.length = (short)(ends[k] - o), part.value = bits;
                part.extra = sgn | adjust << 1 | (directive == '0' && t2.t != s.t) << 2;
                total += next_part(c, next, &part);
              }
            }
      }
    }
  }
  /* a float part ":0" / ":1" (an unsigned word; the adapter's text of the bytes may spell it signed, inv_gen_sign_open:
     its words are the same bits) */
  if ( tpl[s.t] == ':' && (tpl[s.t + 1] == '0' || tpl[s.t + 1] == '1') )
  {
    State next = s;
    next.t += 2;
    n = numbers(c, o, inv_gen_sign_open, ends, values);
    for ( k = 0; k < n; ++k )
    {
      next.o = ends[k];
      part.form = 'f', part.at = (short)o, part.length = (short)(ends[k] - o), part.value = values[k], part.extra = tpl[s.t + 1] - '0';
      total += next_part(c, next, &part);
    }
  }
  /* the float operand text (no ':' after the directive): ':' and 1 to 16 hexadecimal digits,
     the last not '0' unless the only one (ccm_float_operand_text) */
  if ( tpl[s.t] != ':' && o < c->length && out[o] == ':' )
  {
    int run = (int)strspn(out + o + 1, "0123456789ABCDEF"), length;
    if ( run > c->length - o - 1 )
      run = c->length - o - 1;
    for ( length = 1; length <= run && length <= 16; ++length )
      if ( length == 1 || out[o + length] != '0' )
      {
        State next = s;
        next.o = o + 1 + length;
        part.form = 'F', part.at = (short)o, part.length = (short)(length + 1), part.value = length, part.extra = 0;
        total += next_part(c, next, &part);
      }
  }
  /* a symbol: '_' name ['+' number | '-' number] */
  if ( o < c->length && out[o] == '_' )
  {
    static const char name_characters[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_$";
    int run = (int)strspn(out + o + 1, name_characters), length;
    if ( run > c->length - o - 1 )
      run = c->length - o - 1;
    for ( length = 1; length <= run; ++length )
    {
      int at = o + 1 + length;
      State next = s;
      part.form = 's', part.at = (short)o, part.extra = length;
      /* offset 0 */
      next.o = at, part.length = (short)(at - o), part.value = 0;
      total += next_part(c, next, &part);
      if ( at < c->length && (out[at] == '+' || out[at] == '-') )
      {
        n = numbers(c, out[at] == '+' ? at + 1 : at, 1, ends, values);
        for ( k = 0; k < n; ++k )
          if ( out[at] == '+' ? values[k] > 0 : values[k] < 0 )
          {
            next.o = ends[k], part.length = (short)(ends[k] - o), part.value = values[k];
            total += next_part(c, next, &part);
          }
      }
    }
  }
  return total;
}

/* a directive's parts at the output's cursor (each one's printed forms: the template's next parse from each).
   O(the forms a directive has) per call */
static double directive_parts(Context *c, State s)
{
  const char *tpl = c->template, *out = c->output;
  int directive = tpl[s.t++], ends[16], values[16], n, k;
  double total = 0;
  InvTemplatePart part;
  memset(&part, 0, sizeof(part));
  part.directive = (char)directive, part.at = (short)s.o;
  switch ( directive )
  {
    case '%': case '0': case '~':
      return constant(c, s, directive);
    case '(': case ')':
      if ( inv_sds_replace_rputs )
      {
        /* (rputs 0046f698 writes "$(" as '{', "$)" as '}') */
        if ( c->length - s.o < 1 || out[s.o] != (directive == '(' ? '{' : '}') )
          return 0;
        s.o += 1, part.length = 1;
        return next_part(c, s, &part);
      }
      if ( c->length - s.o < 2 || out[s.o] != '$' || out[s.o + 1] != directive )
        return 0;
      s.o += 2, part.length = 2;
      return next_part(c, s, &part);
    case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
    case 'l': case 'r': case 'c': case 'x': case 'y': case 'z':
      return fragment(c, s, directive);
    case 'C': case 'I':
    {
      /* the state on (nothing) or off past "$Z" */
      State skipped = s;
      const char *p = tpl + s.t;
      while ( *p && (*p != '$' || p[1] != 'Z') )
        ++p;
      skipped.t = (int)(*p ? p + 2 - tpl : p - tpl);
      part.form = 0, part.length = 0;
      total += next_part(c, s, &part);
      part.form = 'k';
      total += next_part(c, skipped, &part);
      return total;
    }
    case 'E':
      /* the template ends here */
      part.length = 0;
      s.t = (int)strlen(tpl);
      return next_part(c, s, &part);
    case 'J':
    {
      int digit;
      if ( tpl[s.t] < '0' || tpl[s.t] > '9' )
        return 0;
      digit = tpl[s.t++] - '0';
      /* no count (unit 0 or digit 0), or no stack adjustment: nothing printed */
      part.form = 0, part.length = 0, part.value = 0, part.extra = digit;
      total += next_part(c, s, &part);   /* (a count without the internal name is an internal error: the unit 0 then) */
      if ( digit && s.named )
      {
        char prefix[32];
        int plength;
        snprintf(prefix, sizeof(prefix), stack_format_template, "");
        plength = (int)strlen(prefix);
        if ( c->length - s.o > plength && !strncmp(out + s.o, prefix, (unsigned int)plength) )
        {
          n = numbers(c, s.o + plength, 0, ends, values);
          for ( k = 0; k < n; ++k )
            if ( values[k] && values[k] % digit == 0 )
            {
              State next = s;
              next.o = ends[k];
              part.form = 'a', part.length = (short)(ends[k] - s.o), part.value = values[k];
              total += next_part(c, next, &part);
            }
        }
      }
      return total;
    }
    case 'L': case 'O': case 'P': case 'R': case 'm':
      n = numbers(c, s.o, 0, ends, values);
      for ( k = 0; k < n; ++k )
      {
        State next = s;
        next.o = ends[k];
        part.length = (short)(ends[k] - s.o), part.value = values[k];
        total += next_part(c, next, &part);
      }
      return total;
    case 'N':
    {
      const char *p = tpl + s.t;
      int length;
      if ( s.named )
        return 0;   /* (a second name: an internal error) */
      while ( *p && *p != '$' )
        ++p;
      length = (int)(p - (tpl + s.t));
      if ( c->length - s.o < length || strncmp(out + s.o, tpl + s.t, (unsigned int)length) )
        return 0;
      s.t += length, s.o += length, s.named = 1;
      part.length = (short)length;
      return next_part(c, s, &part);
    }
    case 'Z':
      part.length = 0;
      return next_part(c, s, &part);
    case 'g': case 'G': case 'h': case 'H':
    {
      int e;
      char digits[16];
      unsigned int id;
      if ( s.o < c->length && out[s.o] == 'L' )
      {
        /* (the generating direction's text: the adapter's label L<hex>, its address the label's identity -- the
           gensym number is not in the bytes) */
        State next = s;
        char *end;
        unsigned long address = strtoul(out + s.o + 1, &end, 16);
        if ( end == out + s.o + 1 || end > out + c->length )
          return 0;
        next.o = (int)(end - out);
        part.length = (short)(next.o - s.o), part.value = (int)address;
        return next_part(c, next, &part);
      }
      if ( s.o >= c->length || out[s.o] != '_' )
        return 0;
      for ( e = s.o + 2; e <= c->length && e - s.o - 1 < 12; ++e )
      {
        State next = s;
        memcpy(digits, out + s.o + 1, (unsigned int)(e - s.o - 1)), digits[e - s.o - 1] = 0;
        if ( inv_gensym(digits, &id) )
          continue;
        next.o = e;
        part.length = (short)(e - s.o), part.value = (int)id;
        total += next_part(c, next, &part);
      }
      return total;
    }
  }
  return 0;   /* K and unknown directives: internal errors */
}

/* the template from a state: the characters the code copies or skips, to a directive or
   the end (a complete parse when the output is used up there).  O(the template's characters) per state (memoized) */
static double walk(Context *c, State s)
{
  const char *tpl = c->template, *out = c->output;
  Memo key, *memo = 0, **slot;
  double count = 0;
  int end = 0;
  if ( !c->emitting )
  {
    key.key = s, key.count = 0;
    slot = tsearch(&key, &c->memo, compare_states);
    if ( *slot != &key )
      return (*slot)->count;
    memo = malloc(sizeof(Memo)), *memo = key, *slot = memo;
  }
  for ( ;; )
  {
    int ch;
    if ( !tpl[s.t] )
    {
      end = 1;
      break;
    }
    while ( (tpl[s.t] == '`' || tpl[s.t] == '\'') && c->skip_quoted )
    {
      int quote = tpl[s.t++];
      while ( tpl[s.t] )
        if ( tpl[s.t++] == quote )
          break;
    }
    if ( !tpl[s.t] )
    {
      end = 1;   /* (past a quote at the end the code would read on: outside) */
      break;
    }
    if ( s.region < c->target && tpl[s.t] != '{' && tpl[s.t] != '}' )
    {
      ++s.t;
      continue;
    }
    ch = tpl[s.t++];
    if ( ch == '$' )
    {
      count = directive_parts(c, s);
      break;
    }
    if ( ch == '{' && c->target >= 1 )
    {
      if ( s.depth++ )
      {
        if ( s.region >= c->target )
          goto literal;
      }
      else
        ++s.region;
      continue;
    }
    if ( ch == '}' && c->target >= 1 )
    {
      if ( --s.depth )
      {
        if ( s.region >= c->target )
          goto literal;
        continue;
      }
      if ( s.region == c->target )
      {
        end = 1;
        break;
      }
      continue;
    }
  literal:
    if ( inv_sds_replace_rputs && (ch == '{' || ch == '}') )
      continue;   /* (rputs 0046f698's third pass drops the braces) */
    if ( s.o >= c->length || (out[s.o] != ch && !(ch >= 'a' && ch <= 'f' && out[s.o] == ch - 'a' + 'A' && strstr(tpl, "$N"))) )
      break;   /* (a helper rule's own hexadecimal literal in small letters, `AND.L #0xffff,D0` before $N__ultos: the input
                  adapter prints the digits as capitals; elsewhere a literal so is another rule's, e.g. an AND of 0xFF) */
    ++s.o;
  }
  if ( end && s.o == c->length )
  {
    count = 1;
    if ( c->emitting && c->found < c->max )
    {
      InvTemplateParse *p = &c->parses[c->found++];
      p->count = c->nparts;
      memcpy(p->part, c->parts, sizeof(InvTemplatePart) * (unsigned int)c->nparts);
    }
  }
  if ( memo )
    memo->count = count;
  return count;
}

double inv_sds_replace_known(const char *template, int target_region, int skip_quoted, const char *output, int length, InvTemplateParse *parses, int max,
                             int (*filter)(void *ctx, const InvTemplatePart *part, const char *output), void *filter_ctx);

double inv_sds_replace(const char *template, int target_region, int skip_quoted, const char *output, int length, InvTemplateParse *parses, int max)
{
  return inv_sds_replace_known(template, target_region, skip_quoted, output, length, parses, max, 0, 0);
}

/* the same with a filter on the fragment parts (the fragments a caller knows).  O(template places x output places x
   regions x depth) states, memoized (walk) */
double inv_sds_replace_known(const char *template, int target_region, int skip_quoted, const char *output, int length, InvTemplateParse *parses, int max,
                             int (*filter)(void *ctx, const InvTemplatePart *part, const char *output), void *filter_ctx)
{
  Context c;
  State s;
  double count;
  if ( !template )
  {
    /* no template: the current rule's register text (inv_ccm_register_text) */
    char text[64];
    InvValueSet registers;
    if ( length <= 0 || length >= (int)sizeof(text) )
      return 0;
    memcpy(text, output, (unsigned int)length), text[length] = 0;
    if ( !inv_ccm_register_text(text, &registers) )
      return 0;
    if ( parses && max > 0 )
      parses[0].count = 1, memset(&parses[0].part[0], 0, sizeof(InvTemplatePart)), parses[0].part[0].length = (short)length,
      parses[0].part[0].value = registers.value[0];
    return 1;
  }
  /* (the fields set one by one: parts[] is written before it is read (nparts), and zeroing its 800 bytes per call was a
     tenth of the core's time) */
  c.template = template, c.output = output, c.target = target_region, c.skip_quoted = skip_quoted, c.length = length;
  c.memo = 0, c.parses = parses, c.max = max, c.found = 0, c.emitting = 0, c.nparts = 0, c.filter = filter, c.filter_ctx = filter_ctx;
  memset(&s, 0, sizeof(s));
  count = walk(&c, s);
  if ( parses && max > 0 && count > 0 )
    c.emitting = 1, walk(&c, s);
  tdestroy(c.memo, free);
  return count;
}
