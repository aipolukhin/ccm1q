/* Inverse of extend_lives (00451c6a), from its code: a statement bitmap (bv_new of
   DAT_004bd648, empty) kept over the scope owners (DAT_004bd650, by word 0); an owner with
   cost kind (+0x30) not 19, a membership (+0x20 not -1) and a variable (+0x24) of kind 102
   (+0x14) without flag 8 (+8): the bitmap its descriptor's (+0x2c's +0x10) when it has one
   (else left as the last owner left it), the last statement's bit set, the statements of
   each binding without a redirect (+0x58 list by +4: +0x20 none, +0x2c) taken out, the bits
   counted (bv_count_bits).  While some are left, passes: the window's actions none and
   positions -1; along the blocks (DAT_004bdba4, by +0x40) and their statements (+0x18, by
   +4) one whose bit (+0x18) is in the bitmap and whose action (+0x10) is not of kind 4
   (+0x15) gets the binding of its sources (common_binding_of_sources) when its home fits
   (home_fits_entry: the kind and place outs), else its successor's (successor_binding)
   when that fits; taken: the bit set in the binding's statements and cleared in the
   bitmap, the statement's entry set (set_ian_asn_by_kind of the outs), the window slid to
   the bit (slide_life_window), then by the three kinds (next + 8 (current + 8 previous))
   the lives cut (remove_life), their events moved (set_record_event), the current one's
   home set (set_tagged_word) or new lives added (add_sclife), the window's words changed;
   another kind the template error.  Passes go on while one took a bit and bits are left.
   The callees never write the words read here (owners, variables, bindings' lists and
   redirects, blocks, statements); the bindings' statements only gain the bits set.  So
   the state before is the state now but for those bits: at an owner's start a binding's
   statements are its now without the bits set into it from then on, exactly when every
   one set into it after its owner's passes is none (a bit set during them was in the
   bitmap, so in no binding then); the window's words are its slides' (each slide's words
   before and after recorded) and the code's changes.  So the trace of the top calls is a
   member when the code run on that state gives it, each slide's words before the model's
   (those defined: the first slide's kinds and bindings are the frame's), the bitmap now
   the model's and the value 0 (inv_extend_lives_member: 1, or 0; -1 unmodelled: the debug
   prints (DAT_004be69c), the timing (DAT_004be6a5), the template errors, a bit set into a
   binding after its owner).  Each call's effects are its inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *scope_owner_list_extend __asm__("DAT_004bd650");
extern unsigned int statement_count_extend __asm__("DAT_004bd648");
extern unsigned int *flow_tail_extend __asm__("DAT_004bdba4");
extern char debug_lives_extend __asm__("DAT_004be69c");
extern char phase_timing_extend __asm__("DAT_004be6a5");
extern unsigned int bit_masks_extend[32] __asm__("DAT_004a1ed0");

#define WORDS 4096
static unsigned int destination[WORDS], scratch[WORDS];
static int words;

static const InvDriverCall *trace;
static const unsigned int *slide_words, *shape;
static int trace_count, trace_at;

/* the bits set into the bindings' statements: by vector, then by trace place */
typedef struct { unsigned int vector; int at; unsigned int bit; } SetBit;
static SetBit *sets;   /* (malloc: one per record at most) */
static int set_count;

static int by_vector_at(const void *a, const void *b)
{
  const SetBit *x = a, *y = b;
  return x->vector != y->vector ? (x->vector < y->vector ? -1 : 1) : x->at - y->at;
}

static int by_vector(const void *a, const void *b)
{
  const SetBit *x = a, *y = b;
  return x->vector != y->vector ? (x->vector < y->vector ? -1 : 1) : 0;
}

/* the first set into the vector (its run in the sorted sets), none: 0 */
static const SetBit *first_set(unsigned int vector)
{
  SetBit key = {vector, 0, 0};
  const SetBit *at = bsearch(&key, sets, set_count, sizeof(*sets), by_vector);
  while ( at && at > sets && at[-1].vector == vector )
    --at;
  return at;
}

static const InvDriverCall *next_call(int kind, unsigned int a, unsigned int b, unsigned int c)
{
  const InvDriverCall *t;
  if ( trace_at >= trace_count )
    return 0;
  t = &trace[trace_at++];
  return t->kind == kind && t->a == a && t->b == b && t->c == c ? t : 0;
}

/* a bitmap's words in order (the chunks'), its count (-1 not chunk by chunk the bitmap's
   size: bv_cpy's and bv_sub's template errors) */
static int flatten(const unsigned int *vector, unsigned int *flat)
{
  const unsigned int *chunk = shape;
  int n = 0;
  for ( ; vector && chunk; vector = (const unsigned int *)vector[0], chunk = (const unsigned int *)chunk[0] )
  {
    if ( vector[1] != chunk[1] || n + (int)vector[1] > WORDS )
      return -1;
    memcpy(flat + n, vector + 2, 4 * vector[1]);
    n += (int)vector[1];
  }
  return vector || chunk || n != words ? -1 : n;
}

/* the owner's start: its bindings without a redirect taken out as they were then */
static int take_bindings(const unsigned int *owner, int start)
{
  const unsigned int *binding;
  const SetBit *s;
  int k;
  for ( binding = (const unsigned int *)owner[22]; binding; binding = (const unsigned int *)binding[1] )
  {
    if ( binding[8] )
      continue;
    if ( flatten((const unsigned int *)binding[11], scratch) < 0 )
      return -1;
    for ( s = first_set(binding[11]); s && s < sets + set_count && s->vector == binding[11]; ++s )
      if ( s->at >= start )
        scratch[s->bit >> 5] &= ~bit_masks_extend[s->bit & 31];
    for ( k = 0; k < words; ++k )
      destination[k] &= ~scratch[k];
  }
  return 1;
}

/* none set into the owner's bindings without a redirect after its passes (else unknown) */
static int none_after(const unsigned int *owner, int end)
{
  const unsigned int *binding;
  const SetBit *s;
  for ( binding = (const unsigned int *)owner[22]; binding; binding = (const unsigned int *)binding[1] )
    if ( !binding[8] )
      for ( s = first_set(binding[11]); s && s < sets + set_count && s->vector == binding[11]; ++s )
        if ( s->at >= end )
          return 0;
  return 1;
}

/* the window: previous, current, next of five words (kind, action, binding, position, other) */
enum { PK, PA, PB, PE, PU, CK, CA, CB, CE, CU, NK, NA, NB, NE, NU };
static unsigned int window[15];
static unsigned char defined[15];
static unsigned int window_at;

static int cut(unsigned int lives, unsigned int life)
{
  return next_call(INV_DRIVER_REMOVE_LIFE, lives, life, 0) != 0;
}

static int moved(unsigned int record, unsigned int index)
{
  return next_call(INV_DRIVER_RECORD_EVENT, record, index, 0) != 0;
}

static int homed(unsigned int record, int kind, int place)
{
  return next_call(INV_DRIVER_TAGGED, record, (unsigned char)kind, (unsigned int)place) != 0;
}

static const InvDriverCall *added(unsigned int lives, int kind, int place, unsigned int position)
{
  const InvDriverCall *t = next_call(INV_DRIVER_SCLIFE, lives, (unsigned int)kind, (unsigned int)place);
  return t && t->d == position && t->e == 1 ? t : 0;
}

/* the switch on the slid window for the binding taken at the bit: 1, 0, -1 */
static int extend(unsigned int lives, unsigned int binding, unsigned int bit, int kind, int place)
{
  unsigned int *w = window;
  const InvDriverCall *t, *u;
  switch ( (int)(w[NK] + 8 * (w[CK] + 8 * w[PK])) )
  {
    case 16:
      if ( w[PB] == binding )
      {
        if ( !cut(lives, w[CA]) )
          return 0;
        w[CK] = 1;
        return 1;
      }
      if ( w[NB] != binding )
        goto homed38;
      if ( !cut(lives, w[CA]) || !moved(w[NA], bit) )
        return 0;
      w[CK] = 0, w[CA] = w[NA], w[CB] = binding, w[NK] = 1;
      return 1;
    case 17:
      if ( w[PB] != binding )
        goto added45;
      if ( !moved(w[CA], bit + 1) )
        return 0;
      w[CK] = 1, w[NK] = 2, w[NA] = w[CA];
      return 1;
    case 20:
      if ( w[PB] != binding )
        goto homed52;
      w[CK] = 1, w[NK] = 3;
      return cut(lives, w[CA]);
    case 72:
      if ( w[NB] != binding )
        goto added59;
      if ( !moved(w[NA], bit) )
        return 0;
      w[CK] = 0, w[CB] = binding, w[CA] = w[NA], w[NK] = 1;
      return 1;
    case 73:
    case 137:
      if ( !(t = added(lives, kind, place, bit)) || !(u = added(lives, 0, 0, bit + 1)) )
        return 0;
      w[CK] = 0, w[CB] = binding, w[CA] = t->value, w[NK] = 2, w[NB] = binding, w[NA] = u->value;
      return 1;
    case 76:
    case 140:
      if ( !(t = added(lives, kind, place, bit)) )
        return 0;
      w[CK] = 0, w[CB] = binding, w[CA] = t->value, w[NK] = 3;
      return 1;
    case 80:
      if ( w[NB] != binding )
        goto homed38;
      if ( !cut(lives, w[CA]) || !moved(w[NA], bit) )
        return 0;
      w[CK] = 0, w[CB] = binding, w[CA] = w[NA], w[NK] = 1;
      return 1;
    case 81:
      goto added45;
    case 84:
      goto homed52;
    case 136:
      if ( w[NB] != binding )
        goto added59;
      if ( !moved(w[NA], bit) )
        return 0;
      w[CK] = 0, w[CA] = w[NA], w[CB] = binding, w[NK] = 1;
      return 1;
    default:
      return -1;
  }
homed38:
  if ( !homed(w[CA], kind, place) )
    return 0;
  w[CK] = 0, w[CB] = binding;
  return 1;
added45:
  if ( !moved(w[CA], bit + 1) || !(t = added(lives, kind, place, bit)) )
    return 0;
  w[NK] = 2, w[NA] = w[CA], w[CK] = 0, w[CB] = binding, w[CA] = t->value;
  return 1;
homed52:
  w[NK] = 3, w[CK] = 0, w[CB] = binding;
  return homed(w[CA], kind, place);
added59:
  if ( !(t = added(lives, kind, place, bit)) )
    return 0;
  w[CK] = 0, w[CB] = binding, w[CA] = t->value;
  return 1;
}

/* the slide's words before as the model's (where defined), the window then its after */
static int slid(unsigned int lives, unsigned int bit, const unsigned int *owner)
{
  const InvDriverCall *t;
  const unsigned int *before;
  int k;
  if ( trace_at >= trace_count || (t = &trace[trace_at])->kind != INV_DRIVER_SLIDE || t->b != lives || t->c != bit || t->d != (unsigned int)owner
       || (window_at && t->a != window_at) )
    return 0;
  if ( t->e == 0xffffffffu )
    return -1;
  ++trace_at, window_at = t->a, before = slide_words + t->e;
  for ( k = 0; k < 15; ++k )
    if ( defined[k] && before[k] != window[k] )
      return 0;
  memcpy(window, before + 15, sizeof(window));
  memset(defined, 1, sizeof(defined));
  return 1;
}

/* the binding the statement takes (its sources' or successor's whose home fits), none: 0 */
static int taken(const unsigned int *block, const unsigned int *statement, const unsigned int *owner, unsigned int *binding, int *kind, int *place)
{
  const InvDriverCall *t, *h;
  int round;
  for ( round = 0; round < 2; ++round )
  {
    if ( !(t = next_call(round ? INV_DRIVER_SUCCESSOR : INV_DRIVER_COMMON_BINDING, (unsigned int)block, (unsigned int)statement, (unsigned int)owner)) )
      return -2;
    if ( !(*binding = t->value) )
      continue;
    if ( !(h = next_call(INV_DRIVER_HOME_FITS, (unsigned int)owner, *binding, (unsigned int)statement)) )
      return -2;
    if ( h->value )
      return *kind = (int)h->d, *place = (int)h->e, 1;
  }
  return 0;
}

static int member(int value, const InvDriverCall *calls, int count, const unsigned int *window_words);

int inv_extend_lives_member(int value, const InvDriverCall *calls, int count, const unsigned int *window_words)
{
  int r;
  if ( !(sets = malloc(count * sizeof(*sets) + 1)) )
    return -1;
  r = member(value, calls, count, window_words);
  free(sets), sets = 0;
  return r;
}

static int member(int value, const InvDriverCall *calls, int count, const unsigned int *window_words)
{
  const unsigned int *owner, *block, *statement, *vector;
  const InvDriverCall *t;
  unsigned int last;
  int k, left, changed, r, start;
  trace = calls, trace_count = count, trace_at = 0, slide_words = window_words;
  if ( debug_lives_extend || phase_timing_extend )
    return -1;
  words = (int)(statement_count_extend >> 5) + 1;
  if ( words > WORDS || !(t = next_call(INV_DRIVER_BV_NEW, statement_count_extend, 0, 0)) )
    return words > WORDS ? -1 : 0;
  shape = vector = (const unsigned int *)t->value;
  memset(destination, 0, 4 * words);
  for ( set_count = 0, k = 0; k < count; ++k )
    if ( calls[k].kind == INV_DRIVER_BV_SET && calls[k].c && calls[k].a != (unsigned int)vector )
      sets[set_count].vector = calls[k].a, sets[set_count].at = k, sets[set_count++].bit = calls[k].b;
  qsort(sets, set_count, sizeof(*sets), by_vector_at);
  memset(defined, 0, sizeof(defined)), window_at = 0;
  last = statement_count_extend - 1;
  for ( owner = scope_owner_list_extend; owner; owner = (const unsigned int *)owner[0] )
  {
    const unsigned int *lives = (const unsigned int *)owner[9];
    if ( ((const signed char *)owner)[0x30] == 19 || owner[8] == 0xffffffffu || ((const unsigned char *)lives)[20] != 102 || (lives[2] & 8) )
      continue;
    start = trace_at;
    if ( lives[11] && flatten((const unsigned int *)((const unsigned int *)lives[11])[4], destination) < 0 )
      return -1;
    if ( !next_call(INV_DRIVER_BV_SET, (unsigned int)vector, last, 1) )
      return 0;
    destination[last >> 5] |= bit_masks_extend[last & 31];
    if ( take_bindings(owner, start) < 0 )
      return -1;
    for ( left = 0, k = 0; k < words; ++k )
      left += __builtin_popcount(destination[k]);
    if ( !(t = next_call(INV_DRIVER_BV_COUNT, (unsigned int)vector, 0, 0)) || (int)t->value != left )
      return 0;
    if ( left )
      do
      {
        changed = 0;
        window[PA] = window[CA] = window[NA] = 0, window[PE] = window[CE] = window[NE] = 0xffffffffu;
        defined[PA] = defined[CA] = defined[NA] = defined[PE] = defined[CE] = defined[NE] = 1;
        for ( block = flow_tail_extend; block; block = (const unsigned int *)block[16] )
          for ( statement = (const unsigned int *)block[6]; statement; statement = (const unsigned int *)statement[1] )
          {
            unsigned int bit = statement[6], binding;
            int kind, place;
            if ( (int)(bit >> 5) >= words )
              return -1;
            if ( !(destination[bit >> 5] & bit_masks_extend[bit & 31]) || ((const unsigned char *)statement[4])[21] == 4 )
              continue;
            if ( (r = taken(block, statement, owner, &binding, &kind, &place)) != 1 )
            {
              if ( r )
                return 0;
              continue;
            }
            if ( !next_call(INV_DRIVER_BV_SET, ((const unsigned int *)binding)[11], bit, 1) || !next_call(INV_DRIVER_BV_SET, (unsigned int)vector, bit, 0) )
              return 0;
            destination[bit >> 5] &= ~bit_masks_extend[bit & 31], --left;
            if ( !next_call(INV_DRIVER_SET_IAN_KIND, (unsigned int)statement, (unsigned int)kind, (unsigned int)place) )
              return 0;
            if ( (r = slid((unsigned int)lives, bit, owner)) != 1 || (r = extend((unsigned int)lives, binding, bit, kind, place)) != 1 )
              return r;
            changed = 1;
          }
      }
      while ( changed && left );
    if ( !none_after(owner, trace_at) )
      return -1;
  }
  if ( flatten(vector, scratch) < 0 )
    return -1;
  return trace_at == trace_count && !memcmp(scratch, destination, 4 * words) && value == 0;
}
