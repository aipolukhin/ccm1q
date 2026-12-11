/* Inverse of opt_freq (00401cb0), from its code, parsed once in the code's order over the
   objects' words (a journal: the cost head, the cost list's bindings, their owners and
   variables, the function's symbols and parameter records, the lifetime records, the poll
   counter, shift_registers, owner_ordinal_count and statement_count at entry and whenever a
   record changed them): the lifetimes made (make_lifetimes, under opt_29 or opt_2b) from
   cleared cost and allocation lists, the cost order raised from the head until it ends
   (cost_order_raise), the disjoint bindings grouped (group_disjoint_bindings), the placed
   byte from shift_registers, allocfreq first under opt_29; without opt_29 or with inline
   assembly the register parameters (the function's parameter records: ccm_function_descriptor,
   next_parameter_record; flag 0x200, class 96, ccm_source_lookup 0 1, a wanted register)
   given their register scope (alloc_reg_scope, placed; sym_to_objn's owner flagged 8, its
   free bindings recorded in the register 97); the frame parameters (flag 0x200, under opt_29
   class 102) their owner's bindings recorded at the frame offset (avail_asn,
   record_allocation 96, mark_frame_lives; a class other than 102 flags the owner 0x20); each
   local (flag 0x100, class 96 or 102; the counter polled) of a wanted kind (flag 2, under
   opt_29 0x20000, inline assembly, or within opt_0e owners) bound by its scope's bindings
   (opt_30: alloc_register_binding, else a frame slot: avail_asn, allocate_frame_slot,
   record_allocation 96, the owner flagged 0x20 for a single whole binding else 8,
   mark_frame_lives) or by an address-taken frame slot over its lifetime (bv_new, bv_cpy,
   bv_or, free_bitmap), or its register scope, or a frame slot over its lifetime, or class 102
   (none); allocfreq without opt_29; the actions replaced (repl_actions) and the first action's
   registers taken (get_act_handle, get_ian_asn).  So the journal and the trace give the
   course (inv_opt_freq_member: 1, 0, or -1 for the dumps, the internal errors and an object
   the journal does not give). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_38_freq __asm__("DAT_004be678");
extern char opt_29_freq __asm__("DAT_004be669");
extern char opt_2b_freq __asm__("DAT_004be66b");
extern char opt_5b_freq __asm__("DAT_004be69b");
extern char opt_24_freq __asm__("DAT_004be664");
extern char opt_30_freq __asm__("DAT_004be670");
extern unsigned short opt_0e_freq __asm__("DAT_004be64e");
extern char has_inline_asm_freq __asm__("DAT_004be87c");
extern unsigned int cost_head_freq __asm__("DAT_004b7094");
extern int poll_break_counter_freq __asm__("DAT_004bedc0");
extern unsigned int function_symbol_freq __asm__("DAT_004bd6a8");
extern unsigned int shift_registers_freq __asm__("DAT_004bd6a0");
extern unsigned int owner_ordinal_count_freq __asm__("DAT_004bd660");
extern unsigned int statement_count_freq __asm__("DAT_004bd648");
extern char function_type_freq __asm__("DAT_004bd6b0");

typedef struct { unsigned int pointer, count, words[25]; } OfObject;
typedef struct
{
  const InvObjectAt *journal;
  int journal_count, applied;
  void *root;
  OfObject *pool;
  int pool_count, pool_max;
  const InvDriverCall *calls;
  int count, k;
  unsigned int cursor_at;   /* (the parameter cursor on the stack) */
  int placed;
} OfState;

static int compare_pointer(const void *a, const void *b)
{
  unsigned int x = ((const OfObject *)a)->pointer, y = ((const OfObject *)b)->pointer;
  return (x > y) - (x < y);
}

static void kept(void *node)
{
  (void)node;
}

static int object_set(OfState *s, const InvObjectAt *entry)
{
  OfObject **found;
  if ( s->pool_count >= s->pool_max )
    return 0;
  s->pool[s->pool_count].pointer = entry->pointer;
  if ( !(found = tsearch(&s->pool[s->pool_count], &s->root, compare_pointer)) )
    return 0;
  if ( *found == &s->pool[s->pool_count] )
    ++s->pool_count;
  (*found)->count = entry->count, memcpy((*found)->words, entry->words, entry->count * 4);
  return 1;
}

static unsigned int *word_at(OfState *s, unsigned int pointer, unsigned int offset)
{
  OfObject key, **found;
  key.pointer = pointer;
  if ( !(found = tfind(&key, &s->root, compare_pointer)) || offset / 4 >= (*found)->count )
    return 0;
  return &(*found)->words[offset / 4];
}

static int applied(OfState *s)
{
  for ( ; s->applied < s->journal_count && s->journal[s->applied].record <= s->k; ++s->applied )
    if ( !object_set(s, &s->journal[s->applied]) )
      return 0;
  return 1;
}

static const InvDriverCall *take(OfState *s, int kind, unsigned int a, int any, int *status)
{
  const InvDriverCall *c;
  if ( s->k >= s->count || s->calls[s->k].kind != kind || (!any && s->calls[s->k].a != a) )
    return *status = 0, (const InvDriverCall *)0;
  c = &s->calls[s->k++];
  if ( !applied(s) )
    return *status = -1, (const InvDriverCall *)0;
  return c;
}

#define TAKE(kind, a) do { if ( !(c = take(s, (kind), (unsigned int)(a), 0, &status)) ) return status; } while ( 0 )
#define TAKE_ANY(kind) do { if ( !(c = take(s, (kind), 0, 1, &status)) ) return status; } while ( 0 )
#define NEED(x) do { if ( !(x) ) return 0; } while ( 0 )
#define WORD(w, pointer, offset) do { if ( !((w) = word_at(s, (unsigned int)(pointer), (offset))) ) return -1; } while ( 0 )
#define RUN(x) do { if ( (status = (x)) != 1 ) return status; } while ( 0 )

static unsigned int byte_at(const unsigned int *w, unsigned int offset)
{
  return (*w >> (8 * (offset & 3))) & 0xff;
}

static void byte_set(unsigned int *w, unsigned int offset, unsigned int value)
{
  unsigned int shift = 8 * (offset & 3);
  *w = (*w & ~(0xffu << shift)) | ((value & 0xff) << shift);
}

/* the next parameter record (next_parameter_record of the cursor): the record */
static int next_record(OfState *s, unsigned int *record)
{
  const InvDriverCall *c;
  int status;
  TAKE_ANY(INV_DRIVER_NEXT_PARAMETER);
  if ( !s->cursor_at )
    s->cursor_at = c->a;
  NEED(c->a == s->cursor_at && c->value == s->cursor_at);
  *record = c->b;
  return 1;
}

static int value_of(OfState *s, int kind, unsigned int a, unsigned int *value)
{
  const InvDriverCall *c;
  int status;
  TAKE(kind, a);
  *value = c->value;
  return 1;
}

static int source_lookup(OfState *s, unsigned int variable, unsigned int require, unsigned int force, unsigned int *value)
{
  const InvDriverCall *c;
  int status;
  TAKE(INV_DRIVER_SOURCE_LOOKUP, variable);
  NEED(c->b == require && c->c == force);
  *value = c->value;
  return 1;
}

static int polled(OfState *s)
{
  const InvDriverCall *c;
  unsigned int *w;
  int status;
  WORD(w, &poll_break_counter_freq, 0);
  if ( ++*w >= 0x32 )
    TAKE(INV_DRIVER_FOLD_STEP, 0x48e538);   /* (poll_break) */
  return 1;
}

/* a frame slot of the variable's type over the statements (avail_asn, allocate_frame_slot): its offset */
static int frame_slot(OfState *s, unsigned int variable, unsigned int statements, unsigned int *offset)
{
  const InvDriverCall *c;
  int status;
  TAKE(INV_DRIVER_AVAIL_ASN, statements);
  NEED(c->b == 1);
  TAKE(INV_DRIVER_FRAME_SLOT, variable + 0x18);
  NEED(!c->b);
  *offset = c->value;
  return 1;
}

static int allocation_recorded(OfState *s, unsigned int binding, unsigned int location_class, unsigned int value)
{
  const InvDriverCall *c;
  int status;
  TAKE(INV_DRIVER_RECORD_ALLOCATION, binding);
  NEED(c->b == location_class && c->c == value);
  return 1;
}

static int frame_lives(OfState *s, unsigned int variable, unsigned int offset)
{
  const InvDriverCall *c;
  int status;
  TAKE(INV_DRIVER_MARK_FRAME_LIVES, variable);
  NEED(c->b == offset);
  return 1;
}

/* a variable without storage: class 102, value 0 */
static int unstored(OfState *s, unsigned int variable)
{
  unsigned int *w;
  WORD(w, variable, 0x14);
  byte_set(w, 0x14, 102);
  WORD(w, variable, 4);
  *w = 0;
  return 1;
}

static int allocfreq_called(OfState *s)
{
  const InvDriverCall *c;
  unsigned int *w;
  int status;
  WORD(w, &cost_head_freq, 0);
  TAKE(INV_DRIVER_ALLOCFREQ, *w);
  NEED(c->b == (unsigned int)s->placed);
  return 1;
}

/* the register parameters (without opt_29 or with inline assembly) */
static int register_parameters(OfState *s)
{
  const InvDriverCall *c;
  unsigned int *w, record, got, flags, record_class;
  int status;
  RUN(value_of(s, INV_DRIVER_DESCRIPTOR, (unsigned int)&function_type_freq, &got));
  for ( ;; )
  {
    RUN(next_record(s, &record));
    WORD(w, record, 0x14);
    if ( (record_class = byte_at(w, 0x14)) == 115 )
      return 1;
    WORD(w, record, 8);
    flags = *w;
    if ( !(flags & 0x200) || record_class != 96 )
      continue;
    RUN(source_lookup(s, record, 0, 1, &got));
    if ( !got || !((has_inline_asm_freq && (flags & 0x800)) || (!opt_29_freq && (opt_24_freq || (flags & 0x800)))) )
      continue;
    RUN(value_of(s, INV_DRIVER_ALLOC_REG_SCOPE, record, &got));
    if ( !got )
      continue;
    s->placed = 1;
    RUN(value_of(s, INV_DRIVER_SYM_TO_OBJN, record, &got));
    if ( got )
    {
      unsigned int owner = got, binding, parameter_register;
      WORD(w, owner, 0x14);
      *w |= 8;
      WORD(w, record, 4);
      parameter_register = *w;
      WORD(w, owner, 0x58);
      for ( binding = *w; binding; binding = *w )
      {
        unsigned int *redirect, *binding_flags, *kind;
        WORD(redirect, binding, 0x20);
        WORD(binding_flags, binding, 0x30);
        if ( !*redirect && !(byte_at(binding_flags, 0x30) & 1) )
        {
          WORD(kind, owner, 0x30);
          byte_set(binding_flags, 0x31, byte_at(kind, 0x30));
          RUN(allocation_recorded(s, binding, 97, parameter_register));
        }
        WORD(w, binding, 4);
      }
    }
  }
}

/* the frame parameters */
static int frame_parameters(OfState *s)
{
  unsigned int *w, record, got, flags, record_class;
  int status;
  RUN(value_of(s, INV_DRIVER_DESCRIPTOR, (unsigned int)&function_type_freq, &got));
  for ( ;; )
  {
    unsigned int owner, binding;
    RUN(next_record(s, &record));
    WORD(w, record, 0x14);
    if ( (record_class = byte_at(w, 0x14)) == 115 )
      return 1;
    WORD(w, record, 8);
    flags = *w;
    if ( !(flags & 0x200) || (opt_29_freq && record_class != 102) )
      continue;
    RUN(value_of(s, INV_DRIVER_SYM_TO_OBJN, record, &owner));
    if ( !owner )
      return -1;   /* (opt_freq, no obj_ndx: an internal error) */
    if ( record_class != 102 )
    {
      WORD(w, owner, 0x14);
      *w |= 0x20;
    }
    WORD(w, owner, 0x58);
    for ( binding = *w; binding; binding = *w )
    {
      unsigned int *redirect, *binding_flags, *bitmap, *kind, offset;
      const InvDriverCall *c;
      WORD(redirect, binding, 0x20);
      WORD(binding_flags, binding, 0x30);
      if ( !*redirect && !(byte_at(binding_flags, 0x30) & 1) )
      {
        WORD(bitmap, binding, 0x2c);
        TAKE(INV_DRIVER_AVAIL_ASN, *bitmap);
        NEED(c->b == 1);
        WORD(w, owner, 0x44);
        offset = *w;
        WORD(kind, owner, 0x30);
        WORD(binding_flags, binding, 0x30);
        byte_set(binding_flags, 0x31, byte_at(kind, 0x30));
        RUN(allocation_recorded(s, binding, 96, offset));
        RUN(frame_lives(s, record, offset));
      }
      WORD(w, binding, 4);
    }
  }
}

/* a local with scope lifetimes (opt_30) and an owner */
static int scoped_local(OfState *s, unsigned int variable, unsigned int owner)
{
  const InvDriverCall *c;
  unsigned int *w, flags, got, first;
  int status;
  WORD(w, variable, 8);
  flags = *w;
  WORD(w, owner, 0x58);
  first = *w;
  if ( (flags & 0x400000) && !(flags & 0x400) && !first )
    return unstored(s, variable);
  WORD(w, owner, 0x14);
  got = 0;
  if ( !(byte_at(w, 0x14) & 0x10) )
  {
    RUN(source_lookup(s, variable, 0, 0, &got));
    if ( got )
    {
      WORD(w, owner, 0x58);
      got = *w != 0;
    }
  }
  if ( got )
  {
    unsigned int binding, single, *next, *second;
    WORD(w, owner, 0x58);
    binding = *w;
    WORD(next, binding, 4);
    single = 0;
    if ( !*next )
    {
      unsigned int *bitmap, *other;
      WORD(bitmap, binding, 0x2c);
      WORD(second, owner, 0x5c);
      WORD(other, *second, 0x2c);
      TAKE(INV_DRIVER_BV_CMP, *bitmap);
      NEED(c->b == *other);
      single = !c->value;
    }
    while ( binding )
    {
      unsigned int *redirect, *binding_flags;
      WORD(redirect, binding, 0x20);
      WORD(binding_flags, binding, 0x30);
      if ( !*redirect && !(byte_at(binding_flags, 0x30) & 1) )
      {
        RUN(source_lookup(s, variable, 0, 0, &got));
        if ( got )
        {
          TAKE(INV_DRIVER_ALLOC_REGISTER_BINDING, variable);
          NEED(c->b == binding);
          got = c->value;
        }
        if ( got )
          s->placed = 1;
        else
        {
          unsigned int *bitmap, offset, *kind, *storage_class;
          WORD(bitmap, binding, 0x2c);
          RUN(frame_slot(s, variable, *bitmap, &offset));
          WORD(storage_class, variable, 0x14);
          if ( byte_at(storage_class, 0x14) != 102 )
          {
            WORD(w, variable, 4);
            *w = offset;
          }
          WORD(kind, owner, 0x30);
          WORD(binding_flags, binding, 0x30);
          byte_set(binding_flags, 0x31, byte_at(kind, 0x30));
          RUN(allocation_recorded(s, binding, 96, offset));
          WORD(w, owner, 0x14);
          *w |= single ? 0x20 : 8;
          RUN(frame_lives(s, variable, offset));
        }
      }
      WORD(w, binding, 4);
      binding = *w;
    }
    return 1;
  }
  {
    unsigned int *storage_class, *lifetime, *live_words, *live_bitmap, *second, source, destination = 0;
    WORD(storage_class, variable, 0x14);
    if ( byte_at(storage_class, 0x14) != 96 )
      return -1;   /* (bad objn address: an internal error) */
    WORD(w, owner, 0x14);
    got = 0;
    if ( !(byte_at(w, 0x14) & 0x10) )
    {
      RUN(source_lookup(s, variable, 0, 0, &got));
      if ( got )
        RUN(value_of(s, INV_DRIVER_ALLOC_REG_SCOPE, variable, &got));
    }
    if ( got )
      return 1;
    WORD(lifetime, variable, 0x2c);
    WORD(live_bitmap, *lifetime, 16);
    WORD(live_words, *lifetime, 20);
    source = *live_bitmap;
    if ( !*live_words )
      return unstored(s, variable);
    WORD(second, owner, 0x5c);
    if ( *second )
    {
      unsigned int *second_bitmap;
      TAKE(INV_DRIVER_BV_NEW, statement_count_freq);
      NEED(!c->b);
      destination = c->value;
      WORD(second_bitmap, *second, 0x2c);
      TAKE(INV_DRIVER_BV_CPY, destination);
      NEED(c->b == *second_bitmap);
      TAKE(INV_DRIVER_BV_OR, destination);
      NEED(c->b == source);
      source = destination;
    }
    {
      unsigned int offset;
      RUN(frame_slot(s, variable, source, &offset));
      WORD(w, variable, 4);
      *w = offset;
      WORD(w, owner, 0x14);
      *w |= 0x20;
      RUN(frame_lives(s, 0, offset));
    }
    WORD(second, owner, 0x5c);
    if ( *second )
      TAKE(INV_DRIVER_FREE_BITMAP, destination);
    return 1;
  }
}

static int locals(OfState *s)
{
  unsigned int *w, variable;
  int status;
  WORD(w, &function_symbol_freq, 0);
  for ( variable = *w; variable; variable = *w )
  {
    unsigned int record_class, flags;
    RUN(polled(s));
    WORD(w, variable, 0x14);
    record_class = byte_at(w, 0x14);
    if ( record_class == 114 )
    {
      unsigned int record;
      for ( ;; )
      {
        RUN(next_record(s, &record));
        WORD(w, record, 0x14);
        if ( byte_at(w, 0x14) == 115 )
          break;
      }
      variable = record;
    }
    else
    {
      WORD(w, variable, 8);
      flags = *w;
      if ( (flags & 0x100) && record_class != 97 )
      {
        unsigned int *ordinals;
        if ( record_class != 96 && record_class != 102 )
          return -1;   /* (opt_freq - bad locvar: an internal error) */
        WORD(ordinals, &owner_ordinal_count_freq, 0);
        if ( ((opt_29_freq ? 0x20000u : 2u) & flags) || has_inline_asm_freq || (opt_0e_freq && opt_0e_freq <= *ordinals + 1) )
        {
          unsigned int owner, got;
          RUN(value_of(s, INV_DRIVER_SYM_TO_OBJN, variable, &owner));
          if ( opt_30_freq && owner )
            RUN(scoped_local(s, variable, owner));
          else
          {
            RUN(source_lookup(s, variable, 0, 0, &got));
            if ( got )
              RUN(value_of(s, INV_DRIVER_ALLOC_REG_SCOPE, variable, &got));
            if ( got )
              s->placed = 1;
            else
            {
              unsigned int *lifetime, *live_words, *live_bitmap, offset;
              WORD(lifetime, variable, 0x2c);
              WORD(live_words, *lifetime, 20);
              if ( *live_words )
              {
                WORD(live_bitmap, *lifetime, 16);
                RUN(frame_slot(s, variable, *live_bitmap, &offset));
                WORD(w, variable, 4);
                *w = offset;
                RUN(frame_lives(s, 0, offset));
              }
              else
                RUN(unstored(s, variable));
            }
          }
        }
        else
          RUN(unstored(s, variable));
      }
    }
    WORD(w, variable, 0);
  }
  return 1;
}

static int frequencies(OfState *s, unsigned int phase_graph)
{
  const InvDriverCall *c;
  unsigned int *w, raised, *placed_source;
  int status;
  if ( opt_38_freq || opt_5b_freq )
    return -1;   /* (the dumps) */
  WORD(w, &cost_head_freq, 0);
  *w = 0;
  if ( opt_29_freq || opt_2b_freq )
    TAKE(INV_DRIVER_MAKE_LIFETIMES, phase_graph);
  WORD(w, &cost_head_freq, 0);
  for ( raised = *w; raised; raised = c->value )
    TAKE(INV_DRIVER_COST_ORDER_RAISE, raised);
  TAKE_ANY(INV_DRIVER_GROUP_DISJOINT);
  WORD(placed_source, &shift_registers_freq, 0);
  s->placed = (*placed_source & 0xff) != 0;
  if ( opt_29_freq )
    RUN(allocfreq_called(s));
  if ( !opt_29_freq || has_inline_asm_freq )
    RUN(register_parameters(s));
  RUN(frame_parameters(s));
  RUN(locals(s));
  if ( !opt_29_freq )
    RUN(allocfreq_called(s));
  TAKE(INV_DRIVER_REPL_ACTIONS, phase_graph);
  TAKE(INV_DRIVER_ACT_HANDLE, 0);
  TAKE(INV_DRIVER_GET_IAN_ASN, c->value);
  return 1;
}

int inv_opt_freq_member(const void *phase_graph, const InvObjectAt *journal, int journal_count, const InvDriverCall *calls, int count, void *work,
                        unsigned int work_size)
{
  OfState s;
  int status;
  memset(&s, 0, sizeof(s));
  s.journal = journal, s.journal_count = journal_count, s.pool = work, s.pool_max = (int)(work_size / sizeof(OfObject)), s.calls = calls, s.count = count;
  status = !applied(&s) ? -1 : frequencies(&s, (unsigned int)phase_graph);
  if ( status == 1 )
    status = s.k == count;
  tdestroy(s.root, kept);
  return status;
}

/* the temporary area's slot several locals share, read back at the lines (opt_freq at 205-228 in the generating
   direction).  A local alloc_register_binding refuses gets, per binding, a slot below avail_asn's free top over the
   binding's statements (allocate_frame_slot 00434378, record_allocation 96, mark_frame_lives 00406aaa: add_location_life
   004518f0's note "%-_998-N(A7) <- name" at the life's start, "dead <- name" at its end) and its storage_value_04 the
   slot: locals whose bindings are disjoint share one, and their records (SDS debug records's, in the declarations' order) keep
   no statements (traced: the original compiler trace analysis/phase12/traces/frame-webs-v1.txt). */
static int fw_parent[INV_OWNER_STATEMENTS], fw_web[INV_OWNER_STATEMENTS];
static char fw_use[INV_OWNER_STATEMENTS], fw_def[INV_OWNER_STATEMENTS], fw_ref[INV_OWNER_STATEMENTS], fw_in[INV_OWNER_STATEMENTS],
            fw_out[INV_OWNER_STATEMENTS], fw_has_def[INV_OWNER_STATEMENTS];

/* (the union-find's root, the path halved.  O(near 1) amortized) */
static int fw_find(int x)
{
  while ( fw_parent[x] != x )
    x = fw_parent[x] = fw_parent[fw_parent[x]];
  return x;
}

static void fw_union(int a, int b)
{
  a = fw_find(a), b = fw_find(b);
  if ( a != b )
    fw_parent[a > b ? a : b] = a < b ? a : b;
}

/* (a line's mentions of the slot: its own offset -offset, a displacement within its size after it ("%-_998-8+4(A7)":
   a double's second half, as the compiler spells it); a slot whose bytes another's lie in (the recorded example's
   float REL at -4 in double v1's -8 .. -1) is that one's at its own offset, so the bindings at one offset alone; per
   mention 1 when it is the line's second operand (a top-level comma before it), else 0; at most two.  O(the line)) */
static int fw_mentions(const char *line, int offset, int size, int *second)
{
  const char *p = line, *q;
  int n = 0, depth, comma;
  while ( n < 2 && (p = strstr(p, "%-_998")) )
  {
    char *end;
    long at = strtol(p + 6, &end, 0), displacement = 0;
    if ( *end == '+' )
      displacement = strtol(end, &end, 0);
    if ( *end == '}' )
      ++end;   /* (the compiler's own text "{%-_998-4}(A7)") */
    if ( !strncmp(end, "(A7)", 4) && at == -offset && displacement >= 0 && displacement < size )
    {
      for ( q = line, depth = comma = 0; q < p; ++q )
        depth += *q == '(' ? 1 : *q == ')' ? -1 : 0, comma |= *q == ',' && !depth;
      second[n++] = comma;
    }
    p += 6;
  }
  return n;
}

/* (a reference in statement s: a read before the statement's first write its use, a write its definition.  O(1)) */
static void fw_reference(int s, int *written, int write)
{
  fw_ref[s] = 1;
  if ( write )
    fw_def[s] = 1, *written = 1;
  else if ( !*written )
    fw_use[s] = 1;
}

/* the slot's bindings from the code, as opt_freq's lives are statements (the bindings' statement bitmaps): each line's
   reads and writes of its bytes (a push of its address read by the call that takes it, written by an internal function
   whose result is memory through the last pushed address, inv_inst_helper's -1, read first by a compound assignment's,
   inv_inst_helper_in_place; a move or clear into it a write, a compare or test a read, another operation into it
   both; its address loaded into A1 for a call written by the call, a result in memory: the original compiler trace
   analysis/phase12/traces/frame-result-v1.txt; any other mention a read) give each statement a use (a read before its
   first write) and a definition; the slot live into and out of the statements (the flow's backward liveness), and a
   binding the statements joined by an edge it is live across (union-find; a statement reading the value and writing
   the next one is one binding's, as its bit is one).  Which record owns which binding the compiler loses
   (lossy_rules.md): the bindings in their first statements' order go to the records in theirs, one each, and
   the last binding to the last record (the bindings past the records' all its).  owner[s]: the record whose binding
   statement s reads or writes, -1 none.  Returns the bindings, 0 when none or the rule is off.  O(lines + statements x
   the liveness' passes) */
int inv_opt_freq_frame_webs(const InvOwnerInput *in, int offset, int size, int records, int *owner)
{
  int s, g, k, t, webs = 0, last, changed, helper_result, mixed = records < 0;
  /* (records < 0: -records records of a slot another offset's overlaps, inv_opt_freq_frame_webs_wanted's 1: a write no
     read follows is a binding of its own too, the compiler's note there; the recorded example's REL = 0.0f) */
  records = mixed ? -records : records;
  if ( in->statements > INV_OWNER_STATEMENTS || in->lines > INV_OWNER_LINES || records < 1 || inv_rules_off("opt_freq_frame_webs") )
    return 0;
  for ( s = 0; s < in->statements; ++s )
  {
    int written = 0, pending = 0, last_slot = 0, result = 0;
    fw_use[s] = fw_def[s] = fw_ref[s] = fw_in[s] = fw_out[s] = fw_has_def[s] = 0, fw_parent[s] = s, fw_web[s] = -1, owner[s] = -1;
    for ( g = in->first[s]; g < in->first[s + 1]; ++g )
    {
      const char *line = in->line[g];
      char op[16] = "", name[64] = "";
      int second[2], m = fw_mentions(line, offset, size, second), bytes;
      const char *to = strrchr(line, ',');
      sscanf(line, " %15s %63s", op, name);
      if ( !strcmp(op, "BSR") || !strcmp(op, "JSR") )
      {
        /* (the call's operands read, then a memory result written through the last pushed address; a compound
           assignment's reads it first, inv_inst_helper_in_place) */
        int writes = last_slot && inv_inst_helper(name, &bytes, &helper_result) && helper_result == -1;
        for ( k = 0; k < pending - writes + (writes && inv_inst_helper_in_place(name)); ++k )
          fw_reference(s, &written, 0);
        if ( writes || result )
          fw_reference(s, &written, 1);
        pending = last_slot = result = 0;
        continue;
      }
      if ( !strcmp(op, "LEA") && m > 0 && to && !strncmp(to, ",A1", 3) && strspn(to + 3, " \t\r\n") == strlen(to + 3)
           && !inv_rules_off("opt_freq_frame_webs_result_address") )
      {
        result = 1;   /* (the slot's address in A1: the next call's result written there, a result in memory crunch
                         00421eaf takes as the right of ASSIGN to INDIRECT (00421eaf_crunch.c 1030-1050, the non-register
                         return; analysis/phase12/traces/hidden-result-v1.txt: LEA %-_998-8(A7),A1 / BSR _modf)) */
        continue;
      }
      if ( result && strstr(line, "A1") )
        fw_reference(s, &written, 0), result = 0;   /* (A1 read before a call: the address an operand's) */
      if ( !strcmp(op, "PEA") )
      {
        pending += m > 0;   /* (the slot's address: the call taking it reads or writes it) */
        last_slot = m > 0;
        continue;
      }
      for ( k = 0; k < m; ++k )
      {
        int write = second[k] && (!strncmp(op, "MOVE", 4) || !strncmp(op, "CLR", 3)), read = !second[k];
        if ( second[k] && (!strncmp(op, "CMP", 3) || !strncmp(op, "TST", 3) || !strncmp(op, "BTST", 4)) )
          read = 1;
        else if ( second[k] && !write )
          read = write = 1;   /* (an operation into the slot: it reads and writes it) */
        if ( read )
          fw_reference(s, &written, 0);
        if ( write )
          fw_reference(s, &written, 1);
      }
      if ( strstr(line, ",-(A7)") || !strncmp(name, "-(A7)", 5) )
        last_slot = 0;   /* (another push: the slot's no longer the last) */
    }
    for ( k = 0; k < pending + result; ++k )
      fw_reference(s, &written, 0);   /* (pushed, or its address in A1, for no call of the statement: read) */
  }
  do
  {
    /* (live out: a successor's live in; live in: a use, or live out and no definition) */
    changed = 0;
    for ( s = in->statements - 1; s >= 0; --s )
    {
      char out = 0, live;
      for ( k = 0; k < 2; ++k )
        if ( (t = in->successors[2 * s + k]) >= 0 && t < in->statements )
          out |= fw_in[t];
      live = (char)(fw_use[s] || (out && !fw_def[s]));
      changed |= out != fw_out[s] || live != fw_in[s];
      fw_out[s] = out, fw_in[s] = live;
    }
  } while ( changed );
  for ( s = 0; s < in->statements; ++s )
    for ( k = 0; k < 2; ++k )
      if ( (t = in->successors[2 * s + k]) >= 0 && t < in->statements && fw_out[s] && fw_in[t] )
        fw_union(s, t);   /* (the value live across the edge) */
  for ( s = 0; s < in->statements; ++s )
    if ( fw_def[s] && fw_out[s] )
      fw_has_def[fw_find(s)] = 1;   /* (a binding: a definition live out of its statement) */
  for ( s = 0; s < in->statements; ++s )
    if ( ((fw_in[s] || fw_out[s]) && fw_has_def[t = fw_find(s)] && fw_web[t] < 0)
         || (mixed && fw_def[s] && !fw_out[s] && fw_web[t = fw_find(s)] < 0) )
      fw_web[t] = webs++;   /* (numbered by their first statements) */
  last = (webs < records ? webs : records) - 1;
  for ( s = 0; s < in->statements; ++s )
    if ( fw_ref[s] && (fw_in[s] || fw_out[s] || mixed) && (k = fw_web[fw_find(s)]) >= 0 )
      owner[s] = k < last ? k : records - 1;
  return webs;
}

/* The temporary area's slots whose records need their webs statement by statement (SDS debug records's frame records by offset:
   offset[k], the widest record's size[k], records[k]): two or more records at one offset (the slot's bindings shared:
   two webs at least, inv_opt_freq_frame_webs), or one record whose bytes another offset's record overlaps (a float at
   -4 inside a double at -8 .. -1, the recorded example's REL and v1): the code spells each one's own offset (a double's
   second half `%-_998-8+4(A7)`, fw_mentions), opt_freq's frame lives give each variable the bytes in its own statements
   (the compiler's notes `%-_998-4(A7) <- REL` at each life), so its webs at its own offset are its statements, one web
   enough (switch opt_freq_frame_webs_mixed).  Returns the webs slot k needs, 0 none.  O(slots) */
int inv_opt_freq_frame_webs_wanted(const int *offset, const int *size, const int *records, int n, int k)
{
  int j;
  for ( j = 0; j < n && !inv_rules_off("opt_freq_frame_webs_mixed"); ++j )
    if ( j != k && offset[j] != offset[k] && size[j] > 0 && size[k] > 0 && -offset[k] < -offset[j] + size[j] && -offset[j] < -offset[k] + size[k] )
      return 1;   /* (its own offset's statements, however many of its records: the overlapping slot's notes end it there) */
  return records[k] >= 2 ? 2 : 0;
}

/* The generating direction (Phase 12.2 task 12): block-scoped locals whose frame homes overlap (SDS debug records's records of a
   double at -8 and a float at -4 inside it, the recorded example's TFix / TFix_2 and Limit).  allocate_frame_slot
   00434378 under the scopes' lifetimes (opt_30_scope_lifetimes) reuses the bytes only for disjoint blocks, and a frame
   temporary (a call's result in memory, a helper's) takes the bytes no block holds; SDS debug records keeps the homes, not the
   blocks (lossy point: the original compiler trace frame scopes).  Each home's (offset and size) webs
   (inv_opt_freq_frame_webs, one web each to the home's records in the declarations' order) in their first statements'
   order: the first ones to the home's records in theirs, one each, as frame_webs gives them; a web past the records'
   the last record's when its block, joined with the web's statements, stays disjoint from every other record's over the
   same bytes, else a temporary's (the webs taken in their first statements' order across the homes).  first[r] ..
   last[r] a record's block, the hull of its webs' statements (-1 none); active[r * statements + s] 1 inside it.
   Returns the records given a web.  Traced: the original compiler trace analysis/phase12/traces/
   frame-result-v1.txt (switch opt_freq_frame_scopes).
   O(homes x (lines + statements x the liveness' passes) + webs log webs + webs x records + records x statements) */
typedef struct { int lo, hi, record, extra; } FsWeb;
/* (the webs by their first statements.  O(1)) */
static int by_first_statement(const void *a, const void *b)
{
  const FsWeb *x = a, *y = b;
  return (x->lo > y->lo) - (x->lo < y->lo);
}
/* (the blocks described above.  O(homes x (lines + statements x the liveness' passes) + webs log webs + webs x records +
   records x statements)) */
int inv_opt_freq_frame_scopes(const InvOwnerInput *in, int n, const int *offset, const int *size, int *first, int *last, char *active)
{
  static int web[INV_OWNER_STATEMENTS], members[64];
  static FsWeb all[INV_OWNER_STATEMENTS];
  int r, q, s, w, webs, m, count = 0, k;
  if ( n < 2 || n > 64 || in->statements > INV_OWNER_STATEMENTS || inv_rules_off("opt_freq_frame_scopes") )
    return 0;
  for ( r = 0; r < n; ++r )
    first[r] = last[r] = -1;
  for ( r = 0; r < n; ++r )
  {
    for ( q = 0; q < r && !(offset[q] == offset[r] && size[q] == size[r]); ++q )
      ;
    if ( q < r )
      continue;   /* (a home once: its records r and the later ones of its offset and size) */
    for ( m = 0, q = r; q < n; ++q )
      if ( offset[q] == offset[r] && size[q] == size[r] )
        members[m++] = q;
    /* (the home's webs apart: as many records as webs gives web[s] each web's own number, by first statements) */
    if ( (webs = inv_opt_freq_frame_webs(in, offset[r], size[r], 1, web)) < 1
         || inv_opt_freq_frame_webs(in, offset[r], size[r], webs, web) < 1 )
      continue;
    for ( w = 0; w < webs && count + w < INV_OWNER_STATEMENTS; ++w )
      all[count + w].lo = all[count + w].hi = -1, all[count + w].record = members[w < m ? w : m - 1], all[count + w].extra = w >= m;
    for ( s = 0; s < in->statements; ++s )
      if ( (w = web[s]) >= 0 && w < webs && count + w < INV_OWNER_STATEMENTS )
        all[count + w].lo = all[count + w].lo < 0 ? s : all[count + w].lo, all[count + w].hi = s;
    count = count + webs < INV_OWNER_STATEMENTS ? count + webs : INV_OWNER_STATEMENTS;
  }
  qsort(all, (unsigned int)count, sizeof(FsWeb), by_first_statement);
  for ( k = 0; k < count; ++k )
  {
    const FsWeb *x = &all[k];
    int a, b, o, fits = 1;
    if ( x->lo < 0 )
      continue;
    q = x->record;
    a = first[q] < 0 || x->lo < first[q] ? x->lo : first[q], b = last[q] > x->hi ? last[q] : x->hi;
    for ( o = 0; o < n && fits && x->extra; ++o )
      if ( o != q && first[o] >= 0 && -offset[o] < -offset[q] + size[q] && -offset[q] < -offset[o] + size[o] )
        fits = b < first[o] || last[o] < a;   /* (a web past the records': another record's block over the bytes) */
    if ( fits )
      first[q] = a, last[q] = b;
  }
  for ( m = r = 0; r < n; ++r )
  {
    m += first[r] >= 0;
    for ( s = 0; s < in->statements; ++s )
      active[r * in->statements + s] = (char)(first[r] >= 0 && first[r] <= s && s <= last[r]);
  }
  return m;
}

