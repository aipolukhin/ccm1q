/* Inverse of backend_expand_rule_template (0046ddc0, ccm_expand_rule), from its code: the
   special temporary flags cleared; a rule with a temporary selector (+7, not 0 or 255) on a
   non-register opcode (+5 not 10) gets its slot lists (tmpneeds of the selector, which may
   set the special temporary mode): in special mode the slot expression (make_typed_constant
   of the right operand's word and the node's type) is matched against the first list's
   rules in order (ccm_slot_type_matches of each rule's register): the first match is
   reserved (tmpreg, busy-special allowed) as the one selected; else the temporaries are
   chosen (ccm_choose_temporaries over 9 places: -1 is the "replace" internal error, which
   exits: -1) and each list's choice reserved (tmpreg) and its register invalidated
   (backend_invalidate_register_mask).  The expansion state is set (the rule, the node, the
   operand texts, the output cursor at its storage, the counters cleared, the choices) and
   the template expanded (sds_replace, no region, not quoted); in special mode (as the
   expansion leaves it) an unselected temporary is bound to the slot expression
   (ccm_bind_special_temporary), the mode and choices dropped and the first choice's
   register freed from the busy mask; then each choice from the last frees its register
   (reserved ones not busy before: their tmpreg value 0) or adds it to the value (busy
   ones).  So the trace (the lists' record with the mode after, the slot, the matches, the
   reservations, the invalidations, the expansion's record with the busy mask and mode after
   it, the binding) and the busy mask after give the value; the special flags and the
   expansion state before are overwritten: any (inv_backend_expand_rule_template_member:
   1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int register_masks_expand[24] __asm__("DAT_004bc490");
extern unsigned int busy_register_mask_expand __asm__("DAT_004bdc48");
int inv_backend_expand_rule_template_member(const unsigned char *record, const unsigned char *node, unsigned int excluded_mask, unsigned int value,
                                            const InvDriverCall *calls, int count)
{
  unsigned int choice_rule[9], choice_reserved[9], busy, selected_mask = 0;
  int k = 0, chosen = 0, special = 0, selected = 0, q;
  unsigned int slot = 0;
  if ( record[7] && record[7] != 255 && record[5] != 10 )
  {
    const unsigned int *const *lists;
    if ( count < 1 || calls[0].kind != INV_DRIVER_TEMP_LISTS || calls[0].a != record[7] )
      return 0;
    lists = (const unsigned int *const *)calls[0].value, special = calls[0].out != 0, k = 1;
    if ( special )
    {
      const unsigned int *const *candidate;
      if ( k >= count || calls[k].kind != INV_DRIVER_TYPED_CONSTANT || calls[k].a != ((const unsigned int *)*(const unsigned int *)(node + 32))[7]
           || calls[k].c != ((const unsigned int *)node)[0] )
        return 0;
      slot = calls[k++].value;
      for ( candidate = (const unsigned int *const *)lists[0]; *candidate; ++candidate )
      {
        if ( k >= count || calls[k].kind != INV_DRIVER_SLOT_MATCHES || calls[k].a != ((const unsigned char *)*candidate)[6] || calls[k].b != slot )
          return 0;
        if ( calls[k++].value )
          break;
      }
      if ( *candidate )
      {
        if ( k >= count || calls[k].kind != INV_DRIVER_TMPREG || calls[k].a != (unsigned int)*candidate || calls[k].b != 1 )
          return 0;
        selected = 1, choice_rule[0] = (unsigned int)*candidate, choice_reserved[0] = calls[k++].value, chosen = 1;
      }
    }
    if ( !chosen )
    {
      int list;
      if ( k >= count || calls[k].kind != INV_DRIVER_CHOOSE || calls[k].a != (unsigned int)lists || calls[k].b != excluded_mask || calls[k].d != 9 )
        return 0;
      if ( (int)calls[k++].value == -1 )
        return -1;
      for ( list = 0; lists[list]; ++list )
      {
        unsigned int rule;
        if ( list >= 9 || k + 1 >= count || calls[k].kind != INV_DRIVER_TMPREG || calls[k].b != 1 || calls[k + 1].kind != INV_DRIVER_INVALIDATE_MASK )
          return 0;
        rule = calls[k].a;
        if ( ((const unsigned char *)rule)[6] >= 24 || calls[k + 1].a != register_masks_expand[((const unsigned char *)rule)[6]] )
          return 0;
        choice_rule[chosen] = rule, choice_reserved[chosen++] = calls[k].value, k += 2;
      }
    }
  }
  if ( k >= count || calls[k].kind != INV_DRIVER_EXPAND || calls[k].a != *(const unsigned int *)(record + 16) || calls[k].b || calls[k].c )
    return 0;
  busy = calls[k].d, special = calls[k].out != 0, ++k;
  if ( special )
  {
    if ( !chosen || ((const unsigned char *)choice_rule[0])[6] >= 24 )
      return 0;
    if ( !selected )
    {
      if ( k >= count || calls[k].kind != INV_DRIVER_BIND_SPECIAL || calls[k].a != ((const unsigned char *)choice_rule[0])[6] || calls[k].b != slot )
        return 0;
      ++k;
    }
    busy &= ~register_masks_expand[((const unsigned char *)choice_rule[0])[6]], chosen = 0;
  }
  for ( q = chosen - 1; q >= 0; --q )
  {
    unsigned int mask = register_masks_expand[((const unsigned char *)choice_rule[q])[6] % 24];
    if ( choice_reserved[q] & 0xff )
      selected_mask |= mask;
    else
      busy &= ~mask;
  }
  return k == count && value == selected_mask && busy_register_mask_expand == busy;
}

/* The generating inverse (phase 12.2 task 7): the expansion's text, its value and the busy mask after -> the
   preimages for a record its caller gives (inv_backend_expand_rule_template_generate), the code's branches in order:
     a temporary selector (+7 not 0 or 255) on a non-register opcode (+5 not 10): the slot lists (tmpneeds 00470e45,
       its special mode for selector 9);
     the template (sds_replace, region 0, not quoted) parsed (inv_sds_replace): the fixed fragments ($x $y $z) their
       texts, a repeated operand the same text (its quoted spans dropped from the second use); each parse one
       preimage, its parts
       the operand fragments ($l $r), the node's constant or symbol ($% $0 $~), the sizes ($L $O $P $R);
     a printed temporary ($1..$9, its slot below the lists' count: sds_replace's diagnostic otherwise) is the rule of
       its slot list whose fragment (its template, else its register's text: ccm_register_text 00466793) expands to
       the segment (inv_sds_replace on the fragment, the part's region, quoted text skipped from its second use); the
       chosen registers disjoint (ccm_choose_temporaries 0042122f); an unprinted slot's rule stays open (any of its
       list: the caller's masks decide, inv_ccm_choose_temporaries);
     the value: the chosen registers busy before (their tmpreg 004213f1 value), the rest freed after, so the busy mask
       before is the one after and the printed choices' busy bits are the value's (special mode: the count cleared,
       value 0, the first choice's bit freed: its bit before any).
   O(parses x parts x slot rules) after inv_sds_replace's memoized count; memory O(max). */
extern void ***__cdecl tmpneeds_generate(int selector) __asm__("FUN_00470e45");
extern char special_table_mode_generate __asm__("DAT_004bcd10");
extern char *__cdecl register_text_generate(unsigned char index) __asm__("FUN_00466793");

/* the slot lists of a selector (tmpneeds), its special mode returned and the global kept */
static void ***slot_lists(int selector, int *special)
{
  char mode = special_table_mode_generate;
  void ***lists;
  special_table_mode_generate = 0;
  lists = tmpneeds_generate(selector);
  *special = special_table_mode_generate != 0;
  special_table_mode_generate = mode;
  return lists;
}

/* the rule of a slot list whose fragment expands to the segment (0: none) */
static const void *printing_rule(void **list, int region, int seen, const char *segment, int length)
{
  for ( ; *list; ++list )
  {
    const unsigned char *rule = *list;
    const char *fragment = *(const char *const *)(rule + 16);
    if ( !fragment )
      fragment = register_text_generate(rule[6]);
    if ( fragment && inv_sds_replace(fragment, region, seen, segment, length, 0, 0) > 0 )
      return rule;
  }
  return 0;
}

/* the target's fixed fragments ($x $y $z: the call's texts, init_target_description 0046772f): a part of one is its
   text when the text expands to itself (no directive, brace or quote); the condition text ($c) is state, any */
extern const char *fragment_x_generate __asm__("DAT_004bcd00");
extern const char *fragment_y_generate __asm__("DAT_004bcd04");
extern const char *fragment_z_generate __asm__("DAT_004bd128");
char *strpbrk(const char *text, const char *accept);
static int fixed_fragment(void *ctx, const InvTemplatePart *part, const char *output)
{
  const char *fixed = part->directive == 'x' ? fragment_x_generate : part->directive == 'y' ? fragment_y_generate
                      : part->directive == 'z' ? fragment_z_generate : 0;
  (void)ctx;
  if ( !fixed && part->directive != 'x' && part->directive != 'y' && part->directive != 'z' )
    return 1;
  if ( !fixed )
    fixed = "";
  if ( part->form == 'e' || part->extra || strpbrk(fixed, "${}`'") )
    return 1;
  return part->length == (int)strlen(fixed) && !memcmp(output + part->at, fixed, (unsigned int)part->length);
}

/* a repeated operand ($l, $r, $c, $x, $y, $z: sds_replace expands the same text again, quoted text skipped from its
   second use: left_seen / right_seen / fragment_seen) prints, in the same region, the first use's segment without its
   quoted spans; 1 when every repetition of the parse does */
static int same_repetitions(const InvTemplateParse *parse, const char *text)
{
  int q, j;
  for ( q = 0; q < parse->count; ++q )
  {
    const InvTemplatePart *first = &parse->part[q];
    if ( !strchr("lrcxyz", first->directive) || !first->directive || first->form == 'e' )
      continue;
    for ( j = 0; j < q && (parse->part[j].directive != first->directive || parse->part[j].form == 'e' || parse->part[j].extra != first->extra); ++j )
      ;
    if ( j < q )
    {
      /* a repetition of part j: part j's segment, its quoted spans dropped */
      const char *a = text + parse->part[j].at, *end = a + parse->part[j].length, *b = text + first->at, *b_end = b + first->length;
      while ( a < end )
      {
        if ( *a == '`' || *a == '\'' )
        {
          const char *close = memchr(a + 1, *a, (unsigned int)(end - a - 1));
          a = close ? close + 1 : end;
          continue;
        }
        if ( b >= b_end || *b != *a )
          return 0;
        ++a, ++b;
      }
      if ( b != b_end )
        return 0;
    }
  }
  return 1;
}

int inv_backend_expand_rule_template_generate(const void *record, const char *text, int length, unsigned int value, unsigned int busy_after,
                                              InvExpandPreimage *out, int max, int *total)
{
  static InvTemplateParse *parses;
  const unsigned char *r = record;
  void ***lists = 0;
  int special = 0, slots = 0, n, p, found = 0;
  double count;
  if ( !parses && !(parses = malloc(sizeof(InvTemplateParse) * INV_EXPAND_PARSES)) )
    return 0;
  if ( !*(const char *const *)(r + 16) )
  {
    /* no template: a register rule prints its register's text (sds_replace's first branch), another rule is a
       diagnostic */
    const char *name = r[5] == 10 ? register_text_generate(r[6]) : 0;
    *total = 0;
    if ( !name || (int)strlen(name) != length || memcmp(name, text, (unsigned int)length) || value || max < 1 )
      return 0;
    memset(&out[0], 0, sizeof(out[0]));
    out[0].busy_before = busy_after, *total = 1;
    return 1;
  }
  if ( r[7] && r[7] != 255 && r[5] != 10 )
    for ( lists = slot_lists(r[7], &special); lists[slots]; ++slots )
      ;
  count = inv_sds_replace_known(*(const char *const *)(r + 16), 0, 0, text, length, parses, INV_EXPAND_PARSES, fixed_fragment, 0);
  n = count < INV_EXPAND_PARSES ? (int)count : INV_EXPAND_PARSES;
  *total = count < 1e9 ? (int)count : 1000000000;
  for ( p = 0; p < n; ++p )
  {
    InvExpandPreimage e;
    int q, ok = 1, seen[9], open = 0;
    memset(&e, 0, sizeof(e));
    memset(seen, 0, sizeof(seen));
    e.parse = parses[p], e.temporaries = slots, e.special = special;
    if ( !same_repetitions(&e.parse, text) )
      continue;
    for ( q = 0; q < e.parse.count && ok; ++q )
    {
      const InvTemplatePart *part = &e.parse.part[q];
      const void *rule;
      int k = part->directive - '1';
      if ( k < 0 || k > 8 )
        continue;
      if ( k >= slots )
        ok = 0;   /* (an index past the count: sds_replace's diagnostic) */
      else if ( part->form != 'e' )
      {
        rule = printing_rule(lists[k], part->extra, seen[k], text + part->at, part->length);
        if ( !rule || (e.temporary[k] && e.temporary[k] != rule) )
          ok = 0;
        e.temporary[k] = rule, seen[k] = 1;
      }
    }
    for ( q = 0; q < slots && ok; ++q )
    {
      unsigned int mask;
      if ( !e.temporary[q] )
      {
        ++open;
        continue;
      }
      mask = register_masks_expand[((const unsigned char *)e.temporary[q])[6] % 24];
      if ( mask & e.chosen_mask )
        ok = 0;   /* (the chosen registers are disjoint) */
      e.chosen_mask |= mask;
    }
    if ( !ok )
      continue;
    if ( special )
      ok = value == 0;
    else if ( (value & e.chosen_mask) != (busy_after & e.chosen_mask) || ((value & ~e.chosen_mask) && !open) )
      ok = 0;
    e.busy_before = busy_after;
    if ( ok && found < max )
      out[found++] = e;
  }
  return found;
}

/* The generating direction (the decompiler, Phase 12 task 12): a rule template's own label -- sds_replace 0046e0ad's
   generated name "$g", a line of its own, the copy templates' loop "$g / MOVE (r)+,(l)+ / DBF $1,$g" (the rule tables
   at 0xb13a0, 0xb12b8, 0xb10c0, the structure pushes' 0xae6c8, 0xae5c0, 0xae3d0) -- is no genblk block: SDS debug records's
   marks and the adapter start a statement at every label, but the template's lines are one codexp's.  joins[s] is 1
   for a statement whose label no branch goes to (emit_branch's: inv_lines_statement_flow's targets) but a DBcc of its
   own statement does, and which the statement before falls into: it continues that statement, its label one of its
   lines.  The count of joins.  O(statements + lines) time, O(statements) memory */
int inv_backend_expand_rule_template_joins(const InvOwnerInput *in, const char (*labels)[64], int *joins)
{
  int *targeted = calloc((unsigned int)in->statements + 1, sizeof(int)), s, q, count = 0;
  if ( !targeted )
    return -1;
  for ( s = 0; s < in->statements; ++s )
    if ( in->successors[2 * s + 1] >= 0 )
      targeted[in->successors[2 * s + 1]] = 1;
  for ( s = 0; s < in->statements; ++s )
  {
    joins[s] = 0;
    if ( !s || !labels[s][0] || targeted[s] || in->successors[2 * (s - 1)] != s )
      continue;
    for ( q = in->first[s]; q < in->first[s + 1] && !joins[s]; ++q )
    {
      const char *comma = strrchr(in->line[q], ',');
      size_t n = strlen(labels[s]);
      if ( !strncmp(in->line[q], "\tDB", 3) && comma && !strncmp(comma + 1, labels[s], n) && (comma[1 + n] == '\n' || !comma[1 + n]) )
        joins[s] = 1, ++count;
    }
  }
  free(targeted);
  return count;
}
