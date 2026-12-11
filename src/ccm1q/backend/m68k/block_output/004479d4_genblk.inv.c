/* Inverse of genblk (004479d4) for a function's code, at the level of its items, from its
   code.  Per block genblk prints:

     the block's label (emit_pending_label: put_internal_label_line, "_<octal>");
     per action: an expression (1) or asm (4), its statement label when opt_30 and opt_32
       give it one (emit_pending_label with flag 1: put_stmt_label_line, "_8<octal>"; flag
       0: the internal form), then codexp's lines; a temporary load (2): the line
       "%c ; %s <- (temp %d) = " with the loaded tree and " (Loading)", then codexp's
       lines; a label (5) as above; a home note (10: "%c ; %s <- %s", the frame forms
       "; %s-%s%s <- %s" / "; %s%s%s <- %s", "; unused <- %s", "; dead <- %s");
     the block's exit: a jump (2, 7: emit_jump_to_label, a branch to a label); a
       condition (3: emit_conditional_branch, its compare and a conditional branch); a
       return (4: codexp with the return rule, then a jump to the exit unless the exit
       block follows); a switch (5: emit_switch).

   inv_genblk splits a function's lines into these items: label lines, home notes,
   temporary loads, runs of instruction lines.  A run ending with a conditional branch
   to a label is a condition exit; a run ending with an unconditional branch is the code
   before it (a statement: an expression or a return's value) and a jump; any other run
   is a statement (codexp's lines).  A statement run followed by a statement label and a
   lone conditional branch may instead be a folded exit's condition code (alternative). */
#include "ccm1q_raw.h"
#include "inverse.h"

static int starts_with(const char *text, const char *prefix)
{
  while ( *prefix && *text == *prefix )
    ++text, ++prefix;
  return !*prefix;
}

static int strstr_pc(const char *line)
{
  for ( ; *line; ++line )
    if ( starts_with(line, "(PC,") )
      return 1;
  return 0;
}

/* a label line of genblk's: "_<octal>" or "_8<octal>" alone */
static int label_line(const char *line, int *statement, int *id)
{
  int k = 1, value = 0;
  if ( line[0] != '_' || !line[1] )
    return 0;
  *statement = line[1] == '8';
  if ( *statement )
    k = 2;
  if ( !line[k] )
    return 0;
  for ( ; line[k]; ++k )
  {
    if ( line[k] < '0' || line[k] > '7' )
      return 0;
    value = value * 8 + (line[k] - '0');
  }
  *id = value;
  return 1;
}

/* a home note or a temporary load: a comment line */
static int comment_line(const char *line, int *temporary)
{
  int k = 0;
  while ( line[k] == '\t' || line[k] == '?' )
    ++k;
  if ( line[k] != ';' )
    return 0;
  *temporary = 0;
  {
    const char *t = line + k;
    for ( ; *t; ++t )
      if ( starts_with(t, "<- (temp ") )
        *temporary = 1;
  }
  return 1;
}

/* the branch an instruction line makes to a label: 1 unconditional (BRA), 2 conditional
   (Bcc), 0 none */
static int branch_line(const char *line)
{
  const char *t = line;
  if ( *t != '\t' )
    return 0;
  ++t;
  if ( t[0] != 'B' || starts_with(t, "BSR") || starts_with(t, "BTST") || starts_with(t, "BCLR") || starts_with(t, "BSET")
       || starts_with(t, "BCHG") || starts_with(t, "BFEXTU") )
    return 0;
  while ( *t && *t != '\t' )
    ++t;
  if ( *t != '\t' || t[1] != '_' )
    return 0;
  return starts_with(line + 1, "BRA") ? 1 : 2;
}

/* put_stk_directive's three lines: "", "!\t.STK\t_999", "=" */
static int stk_directive(char (*lines)[INV_LINE], int i, int n)
{
  return i + 2 < n && !lines[i][0] && starts_with(lines[i + 1], "!\t.STK\t_999") && lines[i + 2][0] == '=';
}

/* a switch table's entry (emit_switch's table strategy): "\tDC.W\t_<case>-_<table>" */
static int table_line(const char *line)
{
  return starts_with(line, "\tDC.W\t_") || starts_with(line, "\tDC.L\t_");
}

/* a table dispatch: "\tJMP\t_<table>(PC," */
static int dispatch_line(const char *line)
{
  return starts_with(line, "\tJMP\t_") && strstr_pc(line);
}

int inv_genblk(char (*lines)[INV_LINE], int n, InvGenItem *items, int max)
{
  int i = 0, count = 0;
  while ( i < n && count < max )
  {
    int statement, id, temporary, j, last, dispatch;
    InvGenItem *item = &items[count];
    item->first = i;
    item->count = 1;
    item->label = -1;
    item->alternative = 0;
    if ( stk_directive(lines, i, n) )
    {
      item->kind = INV_ITEM_STK;
      item->count = 3;
      ++count, i += 3;
      continue;
    }
    if ( table_line(lines[i]) )
    {
      for ( j = i; j < n && table_line(lines[j]); ++j )
        ;
      item->kind = INV_ITEM_SWITCH;
      item->count = j - i;
      ++count, i = j;
      continue;
    }
    if ( label_line(lines[i], &statement, &id) )
    {
      item->kind = statement ? INV_ITEM_STATEMENT_LABEL : INV_ITEM_LABEL;
      item->label = id;
      ++count, ++i;
      continue;
    }
    if ( comment_line(lines[i], &temporary) )
    {
      item->kind = temporary ? INV_ITEM_TEMPORARY : INV_ITEM_HOME;
      ++count, ++i;
      continue;
    }
    /* a run of instruction lines */
    dispatch = 0;
    for ( j = i; j < n && !label_line(lines[j], &statement, &id) && !comment_line(lines[j], &temporary) && !stk_directive(lines, j, n)
                 && !table_line(lines[j]); ++j )
    {
      if ( dispatch_line(lines[j]) )
        dispatch = 1;
      if ( branch_line(lines[j]) )
      {
        ++j;
        break;
      }
    }
    last = j - 1;
    if ( dispatch )
    {
      item->kind = INV_ITEM_SWITCH;   /* emit_switch's table dispatch */
      item->count = j - i;
      ++count;
    }
    else if ( branch_line(lines[last]) == 2 )
    {
      item->kind = INV_ITEM_CONDITION;
      item->count = j - i;
      ++count;
    }
    else if ( branch_line(lines[last]) == 1 )
    {
      if ( last > i )
      {
        item->kind = INV_ITEM_STATEMENT;
        item->count = last - i;
        ++count;
        if ( count >= max )
          break;
        item = &items[count];
      }
      item->kind = INV_ITEM_JUMP;
      item->first = last;
      item->count = 1;
      item->label = -1;
      item->alternative = 0;
      ++count;
    }
    else
    {
      item->kind = INV_ITEM_STATEMENT;
      item->count = j - i;
      ++count;
    }
    i = j;
  }
  /* a statement run, a statement label and a lone conditional branch: either a statement
     whose flags the exit reuses, or a folded exit (004500de: the condition's code from
     00421dc1, the fold's label, the branch): both kept (alternative) */
  {
    int k;
    for ( k = 0; k + 2 < count; ++k )
      if ( items[k].kind == INV_ITEM_STATEMENT && items[k + 1].kind == INV_ITEM_STATEMENT_LABEL && items[k + 2].kind == INV_ITEM_CONDITION
           && items[k + 2].count == 1 )
        items[k].alternative = 1;
  }
  return count;
}

/* Trace inverse of genblk (004479d4), from its code, parsed once in the code's order over the
   objects' words (a journal: the blocks, their actions, the actions' label symbols, source
   contexts, temporary loads and parameter symbols, the switch blocks' tables and label
   symbols, the stack pop, frame and section globals at entry and whenever a record changed
   them).  Pass 1 gives the labels: a block's emission label (a new internal name when it
   has none and is a target), a statement's or an asm's under opt_30 and opt_32, a wanted
   label symbol's (debug_line_wanted; a fresh label for a fold start), a lifetime action's
   with a live source context; a label run moved onto the next target block after a
   fall-through exit; the label awaiting code marked (mark_label_awaiting_code) at
   statements, exits and the end; a switch block's label symbol a new name, flagged 0x2004.
   Pass 2 (push_diagnostic_position 0; the context pair the registers taken and the
   allocation size) codes each block: its reuse list restored or cleared
   (restore_reuse_list, block_count_expected, reuse_entries_clear), its label emitted
   (emit_pending_label), a stack directive after a jump (select_section, put_stk_directive);
   per action as the code: expressions and temporary loads coded (get_ian_asn, codexp,
   record_statement_allocation; a load's tree cloned, its note printed, its register bound),
   asm (genasm), labels (folds, emit_pending_label, set_statement_position), listings, home
   and parameter notes, data (emit_data_word, emit_float_constant, emit_bit_field_fill,
   put_data_line, emit_labelled_block, put_export_line), saved contexts pushed and popped;
   then its exit: a jump, a condition or a folded exit, a return (codexp with the return
   rule), a switch (emit_switch), each recorded, a jump's target given the reuse list
   (save_reuse_list); the saved context ended.  The registers taken and the allocation size
   the context pair after, the value pop_diagnostic_position's.  So the journal and the
   trace give the course (inv_genblk_member: 1, 0, or -1 for the internal errors, the block
   dump and an object the journal does not give). */
extern char frame_pointer_mode_gb __asm__("DAT_004bd6a1");
extern char a7_offset_forms_gb __asm__("PTR_DAT_004ae7f8");
extern unsigned int register_masks_gb[24] __asm__("DAT_004bc490");
extern int frame_register_gb __asm__("DAT_004bc7bc");
extern unsigned int reserved_registers_gb __asm__("DAT_004bc47c");
extern char opt_38_gb __asm__("DAT_004be678");
extern char opt_30_gb __asm__("DAT_004be670");
extern char opt_32_gb __asm__("DAT_004be672");
extern unsigned int asm_output_gb __asm__("DAT_004a26c0");
extern short char_type_width_gb __asm__("DAT_004bdb84");
extern unsigned int branch_always_code_gb __asm__("DAT_004bc814");
extern char jump_comment_none_gb[4] __asm__("DAT_004a71a4");
extern char folded_exit_comment_none_gb[4] __asm__("DAT_004a71a8");
extern char branch_comment_none_gb[4] __asm__("DAT_004a71ac");
extern char str_return_gb[] __asm__("s_;_return_004a71e0");
extern unsigned int return_rule_gb __asm__("DAT_004bd688");
extern unsigned int scratch_registers_used_gb __asm__("DAT_004bdca4");
extern unsigned int stack_adjustment_gb __asm__("DAT_004bc78c");
extern unsigned int tail_merged_gb __asm__("DAT_004bc818");
extern unsigned int stack_pop_pending_gb __asm__("DAT_004bcce0");   /* (the region's begin and end after it) */
extern unsigned int current_section_gb __asm__("DAT_004bd604");
extern unsigned int allocation_size_gb __asm__("DAT_004bdc20");   /* (registers_taken after it) */
extern unsigned int emitted_stack_pop_gb __asm__("DAT_004bccd4");
extern unsigned int requested_stack_pop_gb __asm__("DAT_004bccec");

#define GB_SAVED 256
typedef struct { unsigned int pointer, count, words[25]; } GbObject;
typedef struct
{
  const InvObjectAt *journal;
  int journal_count, applied;
  void *root;
  GbObject *pool;
  int pool_count, pool_max;
  const InvDriverCall *calls;
  int count, k;
  unsigned int saved[GB_SAVED][3];   /* (the saved contexts' stack pop words) */
  int saved_count;
} GbState;

static int gb_compare(const void *a, const void *b)
{
  unsigned int x = ((const GbObject *)a)->pointer, y = ((const GbObject *)b)->pointer;
  return (x > y) - (x < y);
}

static void gb_kept(void *node)
{
  (void)node;
}

static int gb_set(GbState *s, const InvObjectAt *entry)
{
  GbObject **found;
  if ( s->pool_count >= s->pool_max )
    return 0;
  s->pool[s->pool_count].pointer = entry->pointer;
  if ( !(found = tsearch(&s->pool[s->pool_count], &s->root, gb_compare)) )
    return 0;
  if ( *found == &s->pool[s->pool_count] )
    ++s->pool_count;
  (*found)->count = entry->count, memcpy((*found)->words, entry->words, entry->count * 4);
  return 1;
}

static unsigned int *gb_word_at(GbState *s, unsigned int pointer, unsigned int offset)
{
  GbObject key, **found;
  key.pointer = pointer;
  if ( !(found = tfind(&key, &s->root, gb_compare)) || offset / 4 >= (*found)->count )
    return 0;
  return &(*found)->words[offset / 4];
}

static int gb_applied(GbState *s)
{
  for ( ; s->applied < s->journal_count && s->journal[s->applied].record <= s->k; ++s->applied )
    if ( !gb_set(s, &s->journal[s->applied]) )
      return 0;
  return 1;
}

static const InvDriverCall *gb_take(GbState *s, int kind, unsigned int a, int any, int *status)
{
  const InvDriverCall *c;
  if ( s->k >= s->count || s->calls[s->k].kind != kind || (!any && s->calls[s->k].a != a) )
    return *status = 0, (const InvDriverCall *)0;
  c = &s->calls[s->k++];
  if ( !gb_applied(s) )
    return *status = -1, (const InvDriverCall *)0;
  return c;
}

#define GB_TAKE(kind, a) do { if ( !(c = gb_take(s, (kind), (unsigned int)(a), 0, &status)) ) return status; } while ( 0 )
#define GB_TAKE_ANY(kind) do { if ( !(c = gb_take(s, (kind), 0, 1, &status)) ) return status; } while ( 0 )
#define GB_NEED(x) do { if ( !(x) ) return 0; } while ( 0 )
#define GB_WORD(w, pointer, offset) do { if ( !((w) = gb_word_at(s, (unsigned int)(pointer), (offset))) ) return -1; } while ( 0 )
#define GB_RUN(x) do { if ( (status = (x)) != 1 ) return status; } while ( 0 )

/* a word's value (the offset any within it: its byte, halfword or word read by the caller) */
static int gb_value(GbState *s, unsigned int pointer, unsigned int offset, unsigned int *value)
{
  unsigned int *w;
  if ( !(w = gb_word_at(s, pointer, offset & ~3u)) )
    return -1;
  *value = *w >> (8 * (offset & 3));
  return 1;
}

#define GB_GET(v, pointer, offset) GB_RUN(gb_value(s, (unsigned int)(pointer), (offset), &(v)))

/* the action's label and its new-label bit (flags_14 bit 0) */
static int gb_label_action(GbState *s, unsigned int action, unsigned int label, int is_new)
{
  unsigned int *w;
  GB_WORD(w, action, 0x10);
  *w = label;
  GB_WORD(w, action, 0x14);
  *w = (*w & ~1u) | (is_new ? 1u : 0u);
  return 1;
}

static int gb_new_name(GbState *s, unsigned int *name)
{
  const InvDriverCall *c;
  int status;
  GB_TAKE(INV_DRIVER_NEW_NAME_ID, 0);
  *name = c->value;
  return 1;
}

static int gb_awaiting(GbState *s, unsigned int *awaiting)
{
  const InvDriverCall *c;
  int status;
  GB_TAKE(INV_DRIVER_MARK_AWAITING, *awaiting);
  *awaiting = 0;
  return 1;
}

static int gb_fp_consistent(void)
{
  return !(frame_pointer_mode_gb == 3 && !(register_masks_gb[frame_register_gb] & reserved_registers_gb));
}

/* pass 1: the labels */
static int gb_labels(GbState *s, unsigned int first_block)
{
  unsigned int block, action, awaiting = 0, start_action = 0, start_block = 0, pending = 0, v, *w;
  int is_new = 0, status;
  for ( block = first_block; block; )
  {
    unsigned int branch_kind;
    const InvDriverCall *c;
    if ( !start_action )
    {
      GB_GET(pending, block, 0x0c);
      is_new = 0;
    }
    GB_GET(v, block, 0x08);
    if ( !pending && v )
    {
      GB_RUN(gb_new_name(s, &pending));
      GB_WORD(w, block, 0x0c);
      *w = pending, is_new = 0;
    }
    GB_GET(action, block, 0x10);
    for ( ; action; )
    {
      unsigned int kind, payload, flags;
      GB_GET(kind, action, 0x15);
      GB_GET(flags, action, 0x14);
      GB_GET(payload, action, 0x18);
      switch ( kind & 0xff )
      {
      case 1: case 4:
        if ( opt_30_gb && opt_32_gb )
        {
          if ( !pending )
          {
            GB_RUN(gb_new_name(s, &pending));
            is_new = 1;
          }
          GB_RUN(gb_label_action(s, action, pending, is_new));
        }
        /* fall through */
      case 2: case 3:
        GB_RUN(gb_awaiting(s, &awaiting));
        pending = 0, start_action = 0;
        break;
      case 5:
        {
          GB_TAKE(INV_DRIVER_DEBUG_LINE_WANTED, payload);
          if ( c->value )
          {
            unsigned int symbol_class, line, symbol_flags;
            if ( !pending || (flags & 2) )
            {
              GB_RUN(gb_new_name(s, &pending));
              is_new = 1, start_action = action, start_block = block;
              if ( flags & 2 )
                GB_RUN(gb_awaiting(s, &awaiting));
            }
            GB_RUN(gb_label_action(s, action, pending, is_new));
            GB_WORD(w, payload, 12);
            *w = pending;
            GB_GET(symbol_class, payload, 20);
            if ( (symbol_class & 0xff) == 17 )
              GB_RUN(gb_new_name(s, &v));
            GB_GET(line, payload, 18);
            GB_GET(symbol_flags, payload, 10);
            if ( (symbol_class & 0xff) != 80 && (line & 0xffff) && !(symbol_flags & 8) )
              awaiting = payload;
          }
        }
        break;
      case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 19: case 20: case 24: case 25: case 26: case 27:
        break;
      case 0x17: case 0x1c: case 0x1d: case 0x1e:
        {
          unsigned int context, event = 0;
          GB_GET(context, action, 0x0c);
          if ( context )
            GB_GET(event, context, 24);
          if ( opt_30_gb && opt_32_gb && context && event != 0xffffffffu )
          {
            if ( !pending )
            {
              GB_RUN(gb_new_name(s, &pending));
              is_new = 1, start_action = action, start_block = block;
            }
            GB_RUN(gb_label_action(s, action, pending, is_new));
          }
        }
        break;
      default:
        return -1;   /* (gen - cnvt/local, unknown action - 4: internal errors) */
      }
      GB_GET(action, action, 0);
    }
    GB_GET(branch_kind, block, 0x24);
    branch_kind &= 0xff;
    if ( pending && start_action )
    {
      if ( branch_kind == 1 || !branch_kind )
      {
        unsigned int next, next_target = 0, relabeled, flagged;
        GB_GET(next, block, 0);
        if ( next )
          GB_GET(next_target, next, 0x08);
        if ( next && next_target )
        {
          for ( relabeled = start_block; next != relabeled; )
          {
            if ( start_block == relabeled )
              action = start_action;
            else
              GB_GET(action, relabeled, 0x10);
            while ( action )
            {
              GB_WORD(w, action, 0x14);
              *w &= ~1u;
              GB_GET(action, action, 0);
            }
            GB_GET(relabeled, relabeled, 0);
          }
          GB_WORD(w, next, 0x0c);
          *w = pending;
          GB_WORD(w, next, 0x04);
          flagged = *w | 0x80, *w = flagged;
          start_action = 0;
        }
      }
      else
        start_action = 0;
    }
    switch ( branch_kind )
    {
    case 2: case 3: case 4: case 6: case 7:
      GB_RUN(gb_awaiting(s, &awaiting));
      break;
    case 5:
      {
        unsigned int table, symbol, name;
        GB_RUN(gb_awaiting(s, &awaiting));
        GB_GET(table, block, 0x34);
        GB_GET(symbol, table, 0);
        GB_RUN(gb_new_name(s, &name));
        GB_WORD(w, symbol, 12);
        *w = name;
        GB_WORD(w, symbol, 8);
        *w |= 0x2004;
      }
      break;
    }
    GB_GET(block, block, 0);
  }
  return gb_awaiting(s, &awaiting);
}

/* the registers taken and the allocation size from get_ian_asn of the source context; the
   committed mask then */
static int gb_context(GbState *s, unsigned int context, unsigned int *committed)
{
  const InvDriverCall *c;
  unsigned int *w;
  int status;
  GB_TAKE(INV_DRIVER_GET_IAN_ASN, context);
  GB_WORD(w, &allocation_size_gb, 0);
  w[0] = c->value, w[1] = c->out;
  GB_WORD(w, &scratch_registers_used_gb, 0);
  *committed = *w;
  return 1;
}

static int gb_recorded(GbState *s, unsigned long long *pair, unsigned int context, unsigned int committed)
{
  const InvDriverCall *c;
  int status;
  GB_TAKE(INV_DRIVER_RECORD_STATEMENT_ALLOCATION, (unsigned int)*pair);
  GB_NEED(c->b == (unsigned int)(*pair >> 32) && c->c == context && c->d == committed);
  *pair = (unsigned long long)c->out << 32 | c->value;
  return 1;
}

static int gb_pending_label(GbState *s, unsigned int *pending, unsigned int label, unsigned int flag)
{
  const InvDriverCall *c;
  int status;
  GB_TAKE(INV_DRIVER_PENDING_LABEL, *pending);
  GB_NEED(c->b == label && c->c == flag);
  *pending = c->value;
  return 1;
}

static int gb_section(GbState *s, unsigned int section)
{
  const InvDriverCall *c;
  int status;
  GB_TAKE(INV_DRIVER_SELECT_SECTION, section);
  return 1;
}

static int gb_stack_directive(GbState *s)
{
  const InvDriverCall *c;
  int status;
  GB_RUN(gb_section(s, 0));
  GB_TAKE(INV_DRIVER_PUT_STK, 0);
  return 1;
}

static int gb_output_checked(GbState *s)
{
  const InvDriverCall *c;
  int status;
  GB_TAKE(INV_DRIVER_CHECK_OUTPUT, asm_output_gb);
  return 1;
}

typedef struct { unsigned int pending, fold, fold_close; int follows_jump; unsigned long long pair; } GbCourse;

/* a temporary load (2) or its use (3): the source context the next statement's */
static int gb_temporary(GbState *s, GbCourse *g, unsigned int action, unsigned int kind)
{
  const InvDriverCall *c;
  unsigned int tree, value_node, register_node, temp_register, loaded, context = 0, scan, committed, payload;
  int found = 0, status;
  GB_GET(payload, action, 0x18);
  tree = payload;
  GB_GET(register_node, tree, 28);
  GB_GET(temp_register, register_node, 28);
  GB_GET(value_node, tree, 32);
  GB_TAKE(INV_DRIVER_CLONE, value_node);
  GB_NEED(c->b == 1);
  loaded = c->value;
  for ( scan = action; !found && scan; )
  {
    unsigned int scan_kind;
    GB_GET(scan_kind, scan, 0x15);
    switch ( scan_kind & 0xff )
    {
    case 1: case 4: case 0x17:
      GB_GET(context, scan, 0x0c);
      found = 1;
      break;
    case 2: case 3: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20:
    case 21: case 24: case 25: case 26: case 27: case 28: case 29: case 30:
      break;
    default:
      return -1;   /* (gen: unknown action) */
    }
    GB_GET(scan, scan, 0);
  }
  if ( !found )
    return -1;   /* (gen: bad exp2) */
  GB_RUN(gb_context(s, context, &committed));
  if ( kind == 2 )
  {
    GB_TAKE(INV_DRIVER_REGISTER_TEXT, temp_register & 0xff);
    GB_TAKE(INV_DRIVER_PRINT_TREE, asm_output_gb);
    GB_NEED(c->b == loaded);
    GB_RUN(gb_output_checked(s));
  }
  GB_RUN(gb_value(s, (unsigned int)&scratch_registers_used_gb, 0, &committed));
  GB_TAKE(INV_DRIVER_CODEXP, 0);
  GB_NEED(c->b == payload);
  GB_RUN(gb_recorded(s, &g->pair, context, committed));
  g->follows_jump = 0;
  if ( kind == 2 )
  {
    GB_TAKE(INV_DRIVER_BIND_SPECIAL, temp_register);
    GB_NEED(c->b == loaded);
  }
  return 1;
}

/* an action of pass 2, as the code */
static int gb_action(GbState *s, GbCourse *g, unsigned int action)
{
  const InvDriverCall *c;
  unsigned int kind, flags, payload, label, context, committed, w1c, w20, w24, w28, *w;
  int status;
  if ( !gb_fp_consistent() )
    return -1;   /* (using fp and notreg inconsistent) */
  GB_GET(kind, action, 0x15);
  GB_GET(flags, action, 0x14);
  GB_GET(payload, action, 0x18);
  GB_GET(label, action, 0x10);
  GB_GET(w1c, action, 0x1c);
  GB_GET(w20, action, 0x20);
  GB_GET(w24, action, 0x24);
  GB_GET(w28, action, 0x28);
  kind &= 0xff;
  switch ( kind )
  {
  case 1:
    GB_GET(context, action, 0x0c);
    if ( opt_30_gb && opt_32_gb )
      GB_RUN(gb_pending_label(s, &g->pending, label, flags & 1));
    GB_RUN(gb_context(s, context, &committed));
    GB_TAKE(INV_DRIVER_CODEXP, 0);
    GB_NEED(c->b == payload);
    GB_RUN(gb_recorded(s, &g->pair, context, committed));
    g->follows_jump = 0;
    break;
  case 2: case 3:
    GB_RUN(gb_temporary(s, g, action, kind));
    break;
  case 4:
    {
      unsigned int event;
      GB_GET(context, action, 0x0c);
      GB_GET(event, context, 24);
      if ( event != 0xffffffffu )
      {
        if ( opt_30_gb && opt_32_gb )
          GB_RUN(gb_pending_label(s, &g->pending, label, flags & 1));
        GB_RUN(gb_context(s, context, &committed));
        GB_RUN(gb_recorded(s, &g->pair, context, committed));
        GB_RUN(gb_section(s, 0));
      }
      GB_TAKE(INV_DRIVER_GENASM, payload);
      GB_NEED(c->b == event);
      g->follows_jump = 0;
      GB_WORD(w, &current_section_gb, 0);
      *w = 8;
    }
    break;
  case 5:
    {
      unsigned int symbol_class, symbol_flags, adjustment, tail_merged;
      GB_GET(symbol_class, payload, 20);
      GB_GET(symbol_flags, payload, 10);
      GB_GET(adjustment, &stack_adjustment_gb, 0);
      GB_GET(tail_merged, &tail_merged_gb, 0);
      if ( g->follows_jump && (signed char)symbol_class >= 32 && (signed char)symbol_class <= 79 && !(symbol_flags & 8) && adjustment && tail_merged )
      {
        g->follows_jump = 0;
        GB_RUN(gb_stack_directive(s));
      }
      GB_TAKE(INV_DRIVER_DEBUG_LINE_WANTED, payload);
      if ( c->value )
      {
        if ( g->fold )
        {
          unsigned int fold_label;
          GB_WORD(w, payload, 8);
          *w |= 4;
          GB_GET(fold_label, g->fold, 12);
          if ( label == fold_label )
            g->fold_close = payload;
        }
        else if ( flags & 2 )
          g->fold = g->fold_close = payload;
        else
        {
          GB_RUN(gb_pending_label(s, &g->pending, label, flags & 1));
          if ( flags & 1 )
          {
            GB_WORD(w, payload, 8);
            *w |= 4;
          }
        }
      }
      if ( !g->fold )
        GB_TAKE(INV_DRIVER_STATEMENT_POSITION, payload);
    }
    break;
  case 6:
    GB_TAKE(INV_DRIVER_OPEN_LISTING, payload);
    break;
  case 7:
    GB_TAKE(INV_DRIVER_PUSH_LISTING, 0);
    break;
  case 8:
    GB_TAKE(INV_DRIVER_POP_LISTING, 0);
    break;
  case 9:
    GB_TAKE(INV_DRIVER_COPY_SOURCE_LINES, payload);
    break;
  case 10:
    switch ( payload & 0xff )
    {
    case 1:
      GB_TAKE(INV_DRIVER_REGISTER_TEXT, w1c & 0xff);
      if ( w1c >= 24 )
        return -1;   /* (a register beyond the masks) */
      GB_TAKE(INV_DRIVER_INVALIDATE_MASK, register_masks_gb[w1c]);
      break;
    case 2: case 3:
      GB_TAKE_ANY(INV_DRIVER_FORMAT_NUMBER);
      GB_NEED(c->b == w1c && !c->c);
      break;
    case 4: case 5:
      break;
    default:
      return -1;   /* (gen - bad BAAT) */
    }
    GB_RUN(gb_output_checked(s));
    break;
  case 11:
    GB_RUN(gb_section(s, payload));
    if ( w20 )
      GB_TAKE(INV_DRIVER_PUT_INTERNAL_LABEL, w20);
    GB_TAKE(INV_DRIVER_PUT_DATA_DIRECTIVE, (int)char_type_width_gb);
    GB_RUN(gb_output_checked(s));
    break;
  case 12:
    GB_TAKE(INV_DRIVER_EMIT_DATA_WORD, payload);
    GB_NEED(c->b == w1c && c->c == w20);
    break;
  case 13:
    GB_TAKE(INV_DRIVER_EMIT_FLOAT, payload);
    GB_NEED(c->b == action + 0x1c && c->c == w24);
    break;
  case 14:
    GB_RUN(gb_section(s, payload));
    GB_TAKE(INV_DRIVER_EMIT_BIT_FILL, w1c);
    break;
  case 15:
    GB_RUN(gb_section(s, payload));
    GB_TAKE(INV_DRIVER_PUT_DATA_LINE, w24);
    GB_NEED(c->b == w1c);
    break;
  case 16:
    GB_RUN(gb_section(s, payload));
    GB_TAKE(INV_DRIVER_EMIT_LABELLED_BLOCK, w20);
    GB_NEED(c->b == w1c && !c->c);
    break;
  case 17:
    GB_RUN(gb_section(s, payload));
    if ( w1c & 0xff )
      GB_TAKE(INV_DRIVER_PUT_EXPORT, w28);
    GB_TAKE(INV_DRIVER_EMIT_LABELLED_BLOCK, w28);
    GB_NEED(c->b == w20 && c->c == w24);
    break;
  case 19:
    {
      unsigned int offset, symbol_class, home;
      GB_GET(offset, payload, 40);
      GB_TAKE_ANY(INV_DRIVER_FORMAT_NUMBER);
      GB_NEED(c->b == offset && !c->c);
      GB_GET(symbol_class, payload, 20);
      if ( (symbol_class & 0xff) == 97 )
      {
        GB_GET(home, payload, 4);
        GB_TAKE(INV_DRIVER_REGISTER_TEXT, home & 0xff);
      }
      GB_RUN(gb_output_checked(s));
    }
    break;
  case 20: case 24: case 25:
    break;
  case 0x17: case 0x1c: case 0x1d: case 0x1e:
    {
      unsigned int event = 0;
      GB_GET(context, action, 0x0c);
      if ( context )
        GB_GET(event, context, 24);
      if ( opt_30_gb && opt_32_gb && !g->fold && context && event != 0xffffffffu )
      {
        GB_RUN(gb_pending_label(s, &g->pending, label, flags & 1));
        g->follows_jump = 0;
      }
    }
    break;
  case 0x1a:
    {
      unsigned int *pop;
      GB_TAKE_ANY(INV_DRIVER_ALLOC_BLOCK16);
      GB_NEED(c->out);
      if ( s->saved_count >= GB_SAVED )
        return -1;
      GB_WORD(pop, &stack_pop_pending_gb, 0);
      memcpy(s->saved[s->saved_count++], pop, 12);
      GB_TAKE(INV_DRIVER_BEGIN_SAVED, pop[0]);
    }
    break;
  case 0x1b:
    {
      unsigned int *pop;
      GB_TAKE(INV_DRIVER_END_SAVED, 0);
      if ( !s->saved_count )
        return -1;   /* (gen: svstk_head empty) */
      GB_WORD(pop, &stack_pop_pending_gb, 0);
      memcpy(pop, s->saved[--s->saved_count], 12);
    }
    break;
  default:
    return -1;   /* (gen - bad action) */
  }
  return 1;
}

/* a jump's or a condition's target given the reuse list (LABEL_208) */
static int gb_target_saved(GbState *s, unsigned int block)
{
  const InvDriverCall *c;
  unsigned int target, target_flags, *w;
  int status;
  GB_WORD(w, block, 0x04);
  *w |= 0x800;
  GB_GET(target, block, 0x28);
  GB_GET(target_flags, target, 0x04);
  if ( !(target_flags & 0x800) )
  {
    GB_TAKE(INV_DRIVER_BLOCK_COUNT_EXPECTED, target);
    if ( c->value )
    {
      GB_TAKE(INV_DRIVER_SAVE_REUSE, 0);
      GB_WORD(w, target, 0x20);
      *w = c->value;
    }
  }
  return 1;
}

/* a block's exit, as the code */
static int gb_exit(GbState *s, GbCourse *g, unsigned int block)
{
  const InvDriverCall *c;
  unsigned int branch_kind, context, committed, target, target_label, expression, flags, *w;
  int status;
  GB_GET(branch_kind, block, 0x24);
  GB_GET(context, block, 0x1c);
  GB_GET(flags, block, 0x04);
  GB_GET(target, block, 0x28);
  GB_GET(expression, block, 0x30);
  switch ( branch_kind & 0xff )
  {
  case 1:
    if ( context )
    {
      GB_RUN(gb_context(s, context, &committed));
      GB_RUN(gb_recorded(s, &g->pair, context, committed));
    }
    g->follows_jump = 0;
    break;
  case 2: case 7:
    GB_RUN(gb_context(s, context, &committed));
    GB_GET(target_label, target, 0x0c);
    GB_TAKE(INV_DRIVER_EMIT_JUMP, branch_always_code_gb);
    GB_NEED(c->b == target_label && c->c == (unsigned int)jump_comment_none_gb);
    GB_RUN(gb_recorded(s, &g->pair, context, committed));
    g->follows_jump = 1;
    GB_RUN(gb_target_saved(s, block));
    break;
  case 3:
    GB_RUN(gb_context(s, context, &committed));
    GB_GET(target_label, target, 0x0c);
    if ( (flags & 0x10000) && g->fold )
    {
      GB_TAKE(INV_DRIVER_STATEMENT_POSITION, g->fold);
      GB_TAKE(INV_DRIVER_EMIT_FOLDED_EXIT, g->fold);
      GB_NEED(c->b == expression && c->c == target_label && c->d == (unsigned int)folded_exit_comment_none_gb);
      GB_WORD(w, g->fold, 8);
      *w |= 4;
      g->fold = 0;
    }
    else
    {
      GB_TAKE(INV_DRIVER_EMIT_COND_BRANCH, expression);
      GB_NEED(c->b == target_label && c->c == (unsigned int)branch_comment_none_gb);
    }
    GB_RUN(gb_recorded(s, &g->pair, context, committed));
    g->follows_jump = 0;
    GB_RUN(gb_target_saved(s, block));
    break;
  case 4:
    {
      unsigned int rule, next;
      GB_RUN(gb_context(s, context, &committed));
      GB_GET(rule, &return_rule_gb, 0);
      GB_TAKE(INV_DRIVER_CODEXP, rule);
      GB_NEED(c->b == expression);
      GB_GET(next, block, 0);
      if ( (flags & 0x10000) && g->fold )
      {
        unsigned int fold_label, close_label = 0, close_flags = 0;
        GB_TAKE(INV_DRIVER_STATEMENT_POSITION, g->fold);
        GB_GET(fold_label, g->fold, 12);
        GB_TAKE(INV_DRIVER_PENDING_LABEL, 0);
        GB_NEED(c->b == fold_label && c->c == 1);
        GB_WORD(w, g->fold, 8);
        *w |= 4;
        if ( next == target )
        {
          if ( g->fold_close )
          {
            GB_GET(close_label, g->fold_close, 12);
            GB_GET(close_flags, g->fold_close, 8);
          }
          if ( !g->fold_close || close_label != fold_label || !(close_flags & 0x2000) )
            return -1;   /* (gen - bad fold closesym) */
          GB_WORD(w, g->fold_close, 8);
          *w &= ~0x2000u;
        }
        g->fold = 0;
      }
      if ( next != target )
      {
        GB_GET(target_label, target, 0x0c);
        GB_TAKE(INV_DRIVER_EMIT_JUMP, branch_always_code_gb);
        GB_NEED(c->b == target_label && c->c == (unsigned int)str_return_gb);
      }
      GB_RUN(gb_recorded(s, &g->pair, context, committed));
      g->follows_jump = 0;
    }
    break;
  case 5:
    {
      unsigned int table;
      GB_RUN(gb_context(s, context, &committed));
      GB_GET(table, block, 0x34);
      GB_TAKE(INV_DRIVER_EMIT_SWITCH, table);
      GB_NEED(c->b == block);
      GB_RUN(gb_recorded(s, &g->pair, context, committed));
      g->follows_jump = 0;
    }
    break;
  case 6:
    return -1;   /* (genblk - bad br type) */
  }
  return 1;
}

/* pass 2: the code */
static int gb_code(GbState *s, unsigned int first_block, unsigned int *value)
{
  const InvDriverCall *c;
  GbCourse g;
  unsigned int block, *w;
  int status;
  memset(&g, 0, sizeof(g));
  GB_TAKE(INV_DRIVER_FOLD_STEP, 0x41ba4c);
  GB_NEED(!c->b);
  GB_WORD(w, &allocation_size_gb, 0);
  g.pair = (unsigned long long)w[1] << 32 | w[0];
  for ( block = first_block; block; )
  {
    unsigned int snapshot, flags, label, action, adjustment;
    GB_GET(snapshot, block, 0x20);
    GB_GET(flags, block, 0x04);
    if ( snapshot )
      GB_TAKE(INV_DRIVER_RESTORE_REUSE, snapshot);
    else
    {
      int expected = 0;
      if ( flags & 2 )
      {
        GB_TAKE(INV_DRIVER_BLOCK_COUNT_EXPECTED, block);
        expected = c->value != 0;
      }
      if ( !expected )
        GB_TAKE(INV_DRIVER_REUSE_CLEAR, 0);
    }
    GB_GET(label, block, 0x0c);
    if ( label && !(flags & 0x80) )
    {
      GB_TAKE(INV_DRIVER_PENDING_LABEL, 0);
      GB_NEED(c->b == label && !c->c);
      g.pending = c->value;
    }
    GB_GET(adjustment, &stack_adjustment_gb, 0);
    if ( g.follows_jump && adjustment && (flags & 0x20000) )
    {
      g.follows_jump = 0;
      GB_RUN(gb_stack_directive(s));
    }
    GB_GET(action, block, 0x10);
    while ( action )
    {
      GB_RUN(gb_action(s, &g, action));
      GB_GET(action, action, 0);
    }
    if ( !gb_fp_consistent() )
      return -1;   /* (using fp and notreg inconsistent) */
    GB_RUN(gb_exit(s, &g, block));
    GB_TAKE(INV_DRIVER_END_SAVED, 0);
    GB_WORD(w, block, 0x04);
    *w |= 0x800;
    if ( g.fold )
      return -1;   /* (genblk: unused fold sn) */
    GB_GET(block, block, 0);
  }
  {
    unsigned int emitted, requested;
    GB_GET(emitted, &emitted_stack_pop_gb, 0);
    GB_GET(requested, &requested_stack_pop_gb, 0);
    if ( emitted != requested )
      return -1;   /* (gen: stack not cleaned) */
  }
  GB_WORD(w, &allocation_size_gb, 0);
  w[0] = (unsigned int)g.pair, w[1] = (unsigned int)(g.pair >> 32);
  GB_TAKE(INV_DRIVER_FOLD_STEP, 0x41baf2);
  *value = c->value;
  return 1;
}

int inv_genblk_member(const void *first_block, int value, const InvGenblkState *before, const InvGenblkState *after, const InvObjectAt *journal, int journal_count,
                      const InvDriverCall *calls, int count, void *work, unsigned int work_size)
{
  GbState *s;
  unsigned int got = 0, *w;
  int status;
  if ( before->error_count )   /* (no code: the offset forms' choice) */
    return !count && (unsigned int)value == (frame_pointer_mode_gb == 3 ? 3u : (unsigned int)&a7_offset_forms_gb) && after->registers_taken == before->registers_taken
           && after->allocation_size == before->allocation_size;
  if ( !gb_fp_consistent() || opt_38_gb )
    return -1;   /* (using fp and notreg inconsistent; the block dump) */
  if ( work_size < sizeof(GbState) + sizeof(GbObject) )
    return -1;
  s = work;
  memset(s, 0, sizeof(*s));
  s->journal = journal, s->journal_count = journal_count, s->pool = (GbObject *)(s + 1);
  s->pool_max = (int)((work_size - sizeof(GbState)) / sizeof(GbObject)), s->calls = calls, s->count = count;
  status = !gb_applied(s) ? -1 : gb_labels(s, (unsigned int)first_block);
  if ( status == 1 )
    status = gb_code(s, (unsigned int)first_block, &got);
  if ( status == 1 )
  {
    status = s->k == count && got == (unsigned int)value;
    if ( status && (w = gb_word_at(s, (unsigned int)&allocation_size_gb, 0)) )
      status = w[0] == after->allocation_size && w[1] == after->registers_taken;
  }
  tdestroy(s->root, gb_kept);
  return status;
}

/* The reuse list at a block's entry, the generating direction (genblk at 358-367 and 715-719).  A jump (2, 7: after
   clear_and_jump 00450063 emptied the list) or a condition's branch (3) to a block not emitted yet that expects that
   one reference (block_count_expected 0040a2b2: no flag 0x20; with flag 2, the fall-through into it, no jump; without
   it, one jump) gives the target the list as the jump leaves it (save_reuse_list 004834a0); the target restores it
   (restore_reuse_list 00483673), else keeps the list when only falling through into it (flag 2, no jump) and clears it
   otherwise (reuse_entries_clear 004837e2).  From the code: the block's jumps in (references), a fall-through into it,
   whether its one jump is a condition's branch before it.  2 the snapshot restored, 1 the list kept, 0 cleared.
   Traced on known C: the original compiler trace analysis/phase12/traces/else-reuse-v1.txt (the else arm reads
   A1 the condition loaded).  O(1) */
int inv_genblk_generate_entry(int references, int falls_through, int conditional_before)
{
  if ( falls_through )
    return references == 0;
  if ( inv_rules_off("genblk_entry_snapshot") )
    return 0;
  return references == 1 && conditional_before ? 2 : 0;
}

/* the snapshots by the target block's index (the caller's statements), taken at the branch and restored at the target's
   entry (inv_genblk_generate_entry 2); the reset drops them at a function's start (the compiler's own heap entries, not
   freed: reuse_entries_clear(1) drops lists alike).  O(1) each, O(INV_GENBLK_SNAPSHOTS) memory once */
#define INV_GENBLK_SNAPSHOTS 4096
extern SdsCacheSnapshotWrapperCandidate *__cdecl save_reuse_list_gb(void) __asm__("FUN_004834a0");
extern int __cdecl restore_reuse_list_gb(SdsCacheSnapshotWrapperCandidate *snapshot) __asm__("FUN_00483673");
static SdsCacheSnapshotWrapperCandidate **snapshots_gb;
void inv_genblk_generate_save(int target)
{
  if ( target < 0 || target >= INV_GENBLK_SNAPSHOTS
       || (!snapshots_gb && !(snapshots_gb = calloc(INV_GENBLK_SNAPSHOTS, sizeof(*snapshots_gb)))) )
    return;
  snapshots_gb[target] = save_reuse_list_gb();
}
/* the target's snapshot restored (restore_reuse_list frees the list there and takes the snapshot's): 1, else 0 none
   was taken.  O(the list) */
int inv_genblk_generate_restore(int target)
{
  if ( target < 0 || target >= INV_GENBLK_SNAPSHOTS || !snapshots_gb || !snapshots_gb[target] )
    return 0;
  restore_reuse_list_gb(snapshots_gb[target]);
  snapshots_gb[target] = 0;
  return 1;
}
void inv_genblk_generate_reset(void)
{
  if ( snapshots_gb )
    memset(snapshots_gb, 0, INV_GENBLK_SNAPSHOTS * sizeof(*snapshots_gb));
}

/* A statement's home notes, the generating direction (genblk at 520-532: action kind 10, class 1, "; Rn <- var" and
   backend_invalidate_register_mask 00483cf4 of the register before the statement's code).  avail_asn 00406726 marks
   each run of a binding's statements by index (a run's first event 2, its last 4) and mark_register_lives 0040696f's
   add_location_life gives a run's first statement the variable's note: every reuse entry held in the register or
   reading it goes (the recorded example: FifoAvail dead along the then arm, its D7 note again at the else
   arm's label drops the condition's D0 = (unsigned) FifoAvail the branch's snapshot restored, the arm loads it
   again).  From the code: the registers a variable homes that are live at the statement and not at the one before
   by index (the bindings' statements, before extend_lives), held there by a variable's binding (`variables`: an opt_freq
   temporary's binding, mark_register_lives without a variable, has no note).  Traced:
   the original compiler trace analysis/phase12/traces/home-note-reuse-v1.txt.  The registers noted.
   O(16 x the list) */
extern void __cdecl backend_invalidate_register_mask_gb(unsigned int mask) __asm__("FUN_00483cf4");
unsigned int inv_genblk_generate_home_notes(unsigned int live_before, unsigned int live_now, unsigned int variables, const InvHomes *homes)
{
  unsigned int starts = live_now & ~live_before & variables & 0xffffu, noted = 0;
  int r;
  if ( inv_rules_off("genblk_home_note_invalidate") )
    return 0;
  for ( r = 0; r < 16; ++r )
    if ( (starts >> r & 1) && homes->reg[r] )
      backend_invalidate_register_mask_gb(register_masks_gb[r]), noted |= 1u << r;
  return noted;
}
