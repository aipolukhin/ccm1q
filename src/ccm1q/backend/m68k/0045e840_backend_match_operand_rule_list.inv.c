/* Inverse of backend_match_operand_rule_list (0045e840), from its code and its own recursion
   (a direct call: its records inline), parsed once in the code's order with the matcher's
   global state modelled (the pending best candidate, the auxiliary one, the operand text,
   mask and header words, the busy registers through the expansions' records): the excluded
   registers (the context's, the operand mask outside the blocked ones); with flag 2 the
   auxiliary candidate cleared; the node copied (its type class: backend_type_class, a class 19
   its selector: backend_query_type_selector); the rules in order, each of the node's class and
   selector set (strchr of type_selector_sets): a register rule (10, without flag 2) a candidate
   when its register is not excluded and not blocked unless it is the node's register (the
   node's own register matched at once), scored (an unassigned register 1, the wanted one +1)
   and kept when better (a free register over a busy one, then the score); an empty rule (14)
   likewise (score 1) unless the node is one; a pass-through rule (40) or one of the node's
   opcode (a memory read with enough nodes: ccm_count_tree_nodes; 64/65 with +0x24 bit 1 or aux
   1 skipped) matched: a leaf (class flag 0x10) by its kind (8: an integer or pointer constant
   checked, chkcon or the frame offset fit ccm_frame_offset_fit_allowed, a floating one chkfcon;
   10 a register not in the context; 12, 13 as is; 14 empty) expanded (backend_expand_rule_template)
   and published; another kind a table failure (a trap); an inner node by its operands' rule
   lists (the left, then the right with the left's registers: a pass-through rule the node
   itself), their texts saved (backend_save_operand_text) and both expanded, then released; a
   failed operand's pending candidate kept as the best when better (its high score the operand
   itself for a test, else its own), a right operand tried with it, the auxiliary candidate
   kept; a commutative node (72, 74, 76, 77, 83, 84, 85) tried swapped once (its operands
   swapped in place, back after).  No rule: the best candidate published as pending, 0.  So the
   rule lists, the node, the masks and the trace give the value and the published state
   (inv_backend_match_operand_rule_list_member: 1, 0, or -1 for the table failure; inside, a
   record the code does not make is -2, apart from an unmatched list's 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int backend_context_register_mask_match __asm__("DAT_004a8468");
extern unsigned int backend_blocked_register_mask_match __asm__("DAT_004bdc24");
extern char *type_selector_sets_match[] __asm__("PTR_DAT_004acff0");
extern unsigned int backend_register_masks_match[24] __asm__("DAT_004bc490");
extern unsigned char backend_opcode_class_flags_match[98] __asm__("DAT_004bd5a0");
extern char ccm_output_storage_match __asm__("DAT_004bcd20");
char *strchr(const char *text, int character);

typedef struct { unsigned int node, rule, mask, score; } MatchCandidate;
typedef struct
{
  const InvDriverCall *calls;
  int count, k;
  MatchCandidate pending, auxiliary;   /* (backend_pending_* with backend_operand_mask when unmatched; backend_auxiliary_*) */
  int auxiliary_written;   /* (the auxiliary candidate set by this call: else it keeps its word before) */
  unsigned int operand_mask, text, header[2], busy;
} MatchState;

static int record_is(const InvDriverCall *calls, int count, int k, int kind, unsigned int a)
{
  return k < count && calls[k].kind == kind && calls[k].a == a;
}

/* a record whose first argument is the node's copy on the stack: bound per call */
static int snapshot_record(MatchState *s, int kind, unsigned int *snapshot)
{
  if ( s->k >= s->count || s->calls[s->k].kind != kind )
    return 0;
  if ( !*snapshot )
    *snapshot = s->calls[s->k].a;
  return s->calls[s->k].a == *snapshot;
}

static int expanded(MatchState *s, unsigned int rule, unsigned int node, unsigned int left, unsigned int right)
{
  const InvDriverCall *c = &s->calls[s->k];
  if ( !record_is(s->calls, s->count, s->k, INV_DRIVER_RULE_EXPAND, rule) || c->b != node || c->c != 0 || c->d != left || c->e != right )
    return 0;
  s->busy = c->out, ++s->k;
  return 1;
}

static int matched(MatchState *s, unsigned int records, unsigned int node, unsigned int operand_mask, int wanted, unsigned int flags);

static int matched(MatchState *s, unsigned int records, unsigned int node_address, unsigned int operand_mask, int wanted, unsigned int flags)
{
  InvNode snap;
  MatchCandidate best = {0, 0, 0, 0}, saved;
  unsigned int excluded = backend_context_register_mask_match | (operand_mask & ~backend_blocked_register_mask_match), consider = flags & 2;
  unsigned int type_mask, cmask = 0, cmask_known = 0, carrier, snapshot = 0, left_buffer, right_buffer, left_mask, right_mask, *next;
  const SdsRuleCandidate *rule;
  int type_selector = 0, opcode, score, got, swapped, high;
  if ( consider )
    s->auxiliary.node = 0, s->auxiliary_written = 1, flags &= ~2u;
  snap = *(const InvNode *)node_address;
  if ( !records )
    goto unmatched;
  if ( s->k >= s->count || s->calls[s->k].kind != INV_DRIVER_TYPE_CLASS )   /* (of the node's copy on the stack: it binds the copy) */
    return -2;
  snapshot = s->calls[s->k].a, type_mask = 1u << s->calls[s->k++].value;
  if ( type_mask == 1u << 19 )
  {
    if ( !record_is(s->calls, s->count, s->k, INV_DRIVER_QUERY_SELECTOR, snapshot) )
      return -2;
    type_selector = (int)s->calls[s->k++].value;
  }
  next = (unsigned int *)records;
  for ( ;; )
  {
  try_next_rule:
    if ( !(rule = (const SdsRuleCandidate *)*next++) )
      goto unmatched;
    opcode = (signed char)snap.opcode_0a;
    if ( !(rule->type_class_mask & type_mask) || (type_selector && !strchr(type_selector_sets_match[rule->type_subselector], type_selector)) )
      continue;
    if ( !consider && rule->node_opcode == 10 )
    {
      carrier = rule->opcode_dependent_aux, cmask = backend_register_masks_match[carrier], cmask_known = 1;
      if ( (cmask & excluded) || ((backend_blocked_register_mask_match & cmask) && !(opcode == 10 && snap.left_1c == carrier)) )
        continue;
      if ( opcode == 10 && snap.left_1c == carrier )
        goto leaf;
      score = (opcode == 10 && snap.left_1c == 0xffffffffu) + (wanted == (int)carrier);
      if ( !best.node )
        best.node = node_address, best.rule = (unsigned int)rule, best.mask = cmask, best.score = (unsigned short)score;
      else
      {
        int fresh = !(backend_register_masks_match[carrier] & s->busy), old = !(backend_register_masks_match[((const SdsRuleCandidate *)best.rule)->opcode_dependent_aux] & s->busy);
        if ( fresh > old || (fresh == old && (short)best.score < score) )
          best.node = node_address, best.rule = (unsigned int)rule, best.mask = cmask, best.score = (unsigned short)score;
      }
      continue;
    }
    if ( !consider && rule->node_opcode == 14 )
    {
      if ( opcode == 14 )
        goto leaf;
      if ( !best.node || (short)best.score < 1 )
        best.node = node_address, best.rule = (unsigned int)rule, best.mask = 0, best.score = 1;
      continue;
    }
    if ( rule->node_opcode == 40 )
      opcode = 40;
    else
    {
      if ( (signed char)rule->node_opcode != opcode )
        continue;
      if ( opcode == 19 && rule->opcode_dependent_aux )
      {
        if ( !record_is(s->calls, s->count, s->k, INV_DRIVER_COUNT_NODES, node_address) )
          return -2;
        if ( (int)s->calls[s->k++].value < rule->opcode_dependent_aux )
          continue;
      }
      if ( (opcode == 64 || opcode == 65) && !(snap.third_24 & 1) && rule->opcode_dependent_aux == 1 )
        continue;
    }
  leaf:
    if ( !(backend_opcode_class_flags_match[opcode] & 0x10) )
      break;
    switch ( opcode )
    {
      case 8:
      {
        int integer, pointer;
        if ( !snapshot_record(s, INV_DRIVER_IS_INTEGER, &snapshot) )
          return -2;
        integer = (int)s->calls[s->k++].value, pointer = 0;
        if ( !integer )
        {
          if ( !snapshot_record(s, INV_DRIVER_IS_POINTER, &snapshot) )
            return -2;
          pointer = (int)s->calls[s->k++].value;
        }
        if ( integer || pointer )
        {
          if ( snap.flags_08 & 8 )
          {
            if ( !record_is(s->calls, s->count, s->k, INV_DRIVER_FRAME_FIT, rule->opcode_dependent_aux) )
              return -2;
            if ( !s->calls[s->k++].value )
              goto try_next_rule;
          }
          else
          {
            if ( !record_is(s->calls, s->count, s->k, INV_DRIVER_CHKCON, snap.left_1c) || s->calls[s->k].b != rule->opcode_dependent_aux
                 || s->calls[s->k].c != snapshot )
              return -2;
            if ( !s->calls[s->k++].value )
              goto try_next_rule;
          }
        }
        if ( !snapshot_record(s, INV_DRIVER_IS_FLOATING, &snapshot) )
          return -2;
        if ( s->calls[s->k++].value )
        {
          if ( !record_is(s->calls, s->count, s->k, INV_DRIVER_CHKFCON, snapshot + 0x1c) || s->calls[s->k].b != rule->opcode_dependent_aux )
            return -2;
          if ( !s->calls[s->k++].value )
            continue;
        }
      }
        /* (fall through: LABEL_63) */
      case 12: case 13:
        if ( !expanded(s, (unsigned int)rule, node_address, 0, 0) )
          return -2;
        s->text = (unsigned int)&ccm_output_storage_match, s->operand_mask = 0, s->header[0] = snap.type.kind_qualifiers | snap.type.derivation_count << 8 | (unsigned short)snap.type.derivation_index << 16,
        s->header[1] = (unsigned int)snap.type.derivation_table;
        return 1;
      case 10:
        if ( !cmask_known )
          return -1;   /* (the register mask of a rule never scored: the frame's word, not determined) */
        if ( cmask & backend_context_register_mask_match )
          goto try_next_rule;
        s->operand_mask = cmask;
        if ( !expanded(s, (unsigned int)rule, node_address, 0, 0) )
          return -2;
        s->text = (unsigned int)&ccm_output_storage_match, s->header[0] = snap.type.kind_qualifiers | snap.type.derivation_count << 8 | (unsigned short)snap.type.derivation_index << 16,
        s->header[1] = (unsigned int)snap.type.derivation_table;
        return 1;
      case 14:
        s->operand_mask = 0, s->text = (unsigned int)&ccm_output_storage_match;
        s->header[0] = snap.type.kind_qualifiers | snap.type.derivation_count << 8 | (unsigned short)snap.type.derivation_index << 16, s->header[1] = (unsigned int)snap.type.derivation_table;
        return 1;
      default:
        return -1;   /* (modes %d: ccm1q_table_failure) */
    }
  }
  for ( swapped = 0;; swapped = 1 )   /* (match_child_lists) */
  {
    got = opcode == 40 ? matched(s, (unsigned int)rule->left_rule_list, node_address, operand_mask, wanted, flags)
                       : matched(s, (unsigned int)rule->left_rule_list, snap.left_1c, operand_mask, -1, flags);
    if ( got < 0 )
      return got;
    if ( !got )
    {
      if ( opcode != 92 && opcode != 93 && s->pending.node )
      {
        high = s->pending.node == snap.left_1c && (backend_opcode_class_flags_match[opcode] & 0x84) ? 1 : (short)(s->pending.score >> 16);
        if ( ((!high || ((flags & 0x20) && ((const InvNode *)s->pending.node)->opcode_0a != 14)) && !best.node) || (short)best.score < (short)s->pending.score )
        {
          saved = best;
          best.node = s->pending.node, best.rule = s->pending.rule, best.mask = s->pending.mask;
          best.score = (s->pending.score & 0xffff) | (unsigned int)(unsigned short)high << 16;
          if ( backend_opcode_class_flags_match[opcode] & 0x40 )
          {
            if ( (got = matched(s, (unsigned int)rule->right_rule_list, snap.right_20, operand_mask | best.mask, -1, flags)) < 0 )
              return got;
            if ( got )
              s->auxiliary.node = 0, s->auxiliary_written = 1, best.mask |= s->operand_mask;
            else if ( consider && s->pending.node && (!s->auxiliary.node || (short)s->auxiliary.score < (short)s->pending.score) )
              s->auxiliary = s->pending, s->auxiliary_written = 1;
            else
              best = saved;
          }
        }
      }
      goto retry_swapped;
    }
    if ( !record_is(s->calls, s->count, s->k, INV_DRIVER_SAVE_TEXT, s->text) )
      return -2;
    left_buffer = s->calls[s->k++].value, left_mask = s->operand_mask;
    if ( !(backend_opcode_class_flags_match[opcode] & 0x40) )
    {
      right_buffer = 0, right_mask = 0;
      goto publish;
    }
    if ( (got = matched(s, (unsigned int)rule->right_rule_list, snap.right_20, operand_mask | s->operand_mask, -1, flags)) < 0 )
      return got;
    if ( got )
    {
      if ( !record_is(s->calls, s->count, s->k, INV_DRIVER_SAVE_TEXT, s->text) )
        return -2;
      right_buffer = s->calls[s->k++].value, right_mask = s->operand_mask;
      goto publish;
    }
    if ( opcode != 92 && opcode != 93 )
    {
      if ( !record_is(s->calls, s->count, s->k, INV_DRIVER_RELEASE_TEXT, left_buffer) )
        return -2;
      ++s->k;
      if ( s->pending.node && (!best.node || (short)best.score < (short)s->pending.score) )
        s->auxiliary.node = 0, s->auxiliary_written = 1, best.node = s->pending.node, best.rule = s->pending.rule, best.mask = left_mask | s->pending.mask, best.score = s->pending.score;
    }
  retry_swapped:
    if ( opcode == 72 || opcode == 74 || opcode == 76 || opcode == 77 || opcode == 83 || opcode == 85 || opcode == 84 )
    {
      unsigned int t = snap.left_1c;
      snap.left_1c = snap.right_20, snap.right_20 = t;   /* (the node's operands swapped in place: the copy follows) */
      if ( !swapped )
        continue;
    }
    break;
  }
  goto try_next_rule_after;
publish:
  if ( !expanded(s, (unsigned int)rule, node_address, left_buffer, right_buffer) )
    return -2;
  s->text = (unsigned int)&ccm_output_storage_match, s->operand_mask = right_mask | left_mask;
  s->header[0] = snap.type.kind_qualifiers | snap.type.derivation_count << 8 | (unsigned short)snap.type.derivation_index << 16, s->header[1] = (unsigned int)snap.type.derivation_table;
  if ( !record_is(s->calls, s->count, s->k, INV_DRIVER_RELEASE_TEXT, left_buffer) )
    return -2;
  ++s->k;
  if ( right_buffer )
  {
    if ( !record_is(s->calls, s->count, s->k, INV_DRIVER_RELEASE_TEXT, right_buffer) )
      return -2;
    ++s->k;
  }
  return 1;
unmatched:
  s->pending = best, s->operand_mask = best.mask;
  return 0;
try_next_rule_after:
  goto try_next_rule;
}

int inv_backend_match_operand_rule_list_member(const void *records, const void *node, unsigned int operand_mask, int wanted, unsigned int flags,
                                               unsigned int busy, int value, const InvDriverCall *calls, int count, InvMatchPublished *published)
{
  MatchState s;
  int got;
  memset(&s, 0, sizeof(s));
  s.calls = calls, s.count = count, s.busy = busy;
  if ( (got = matched(&s, (unsigned int)records, (unsigned int)node, operand_mask, wanted, flags)) < 0 )
    return got == -2 ? 0 : got;   /* (-2: a record the code does not make) */
  published->pending_node = s.pending.node, published->pending_rule = s.pending.rule, published->pending_score = s.pending.score;
  published->operand_mask = s.operand_mask, published->auxiliary_node = s.auxiliary.node, published->auxiliary_written = s.auxiliary_written, published->matched = got;
  return s.k == count && got == value;
}

/* ---------------------------------------------------------------------------------------------------------------
   The generating inverse (phase 12.2 task 7): a matched operand (the value 1) as its parent's expansion printed it
   (segments: the whole text, or the regions the parent selected) -> the subtrees and the rules that print it
   (inv_backend_match_operand_rule_list_generate), the code's branches in order.  The records in order: a rule takes a
   node whose class its mask holds (and a class-19 node's selector its set: open here);
     a register rule (+5 10, no flag 2): the node that register (opcode 10, its carrier the rule's aux), printed by its
       expansion (the register's text: link 1, inv_backend_expand_rule_template_generate);
     an empty rule (14): the node empty (opcode 14), no expansion, the text empty;
     a pass-through rule (40): the same node through the rule's left list, its expansion's $l the list's text;
     a rule of the node's opcode: a leaf (class flag 0x10) by its kind: 8 a constant (its printed value, the
       expansion's $0 / $% / $~ part; an integer or pointer one through chkcon 00470647's set for the rule's aux and the
       class's size, inv_chkcon; a frame offset (flag 8) through ccm_frame_offset_fit_allowed 00470ccd; the printed sign
       the classes that print so: signed for an integer header without the unsigned bit, sds_replace 0046e0ad), 12 / 13
       a symbol (its name and offset), 14 empty; an inner node by its operand lists (the expansion's $l / $r segments
       parsed by them, recursively), a binary one (class flag 0x40) with both, a memory read with a node count (19 with
       aux: ccm_count_tree_nodes 00420930), the conditions 64 / 65 with aux 1 only when +0x24 bit 0 (open here); a
       commutative node (72 74 76 77 83 84 85) also in its other order (the matcher tries it swapped once and swaps it
       back: both orders print the same), unless the unswapped order matches first;
     the first rule that matches is the one: a preimage's classes lose those an earlier rule of the list takes (the
       earlier rule's own test on the preimage, every class of its children: inv_backend_match_operand_rule_list_accepts).
   A region segment (the parent's $l:1) is the operand text's region: its template's parse on that region
   (inv_sds_replace with the target region), or a pass-through template's own operand.  Excluded registers (the parent's
   operand masks) and the busy and blocked masks are the parent's: the preimage's registers give them.
   Time O(rules x parses x the children's sets), memory O(INV_GEN_TREES) per level (malloc). */
extern char *__cdecl register_text_matcher(unsigned char index) __asm__("FUN_00466793");
extern int __cdecl class_size_bytes_matcher(unsigned int type_class) __asm__("FUN_004863f0");
extern char integer_kinds_matcher[] __asm__("DAT_004bb8b0");
extern int __cdecl frame_offset_fit_allowed_matcher(int operand_mode) __asm__("FUN_00470ccd");
void *malloc(unsigned int size);
void free(void *p);

#define GEN_PARSES 32
typedef struct
{
  int count;
  InvTemplatePart part[INV_TEMPLATE_PARTS];
  const char *base[INV_TEMPLATE_PARTS];   /* the text each part's place is in (a region's segment) */
} GenParse;

/* the classes by their types' headers, from the classes' ways (inv_backend_type_class): some type of the class prints
   a constant unsigned [0] / signed [1] (sds_replace: signed when the header is an integer one without the unsigned
   bit); every type of it is an integer or a pointer (the matcher's chkcon branch: ccm_header_is_integer 00485a6d,
   header_is_pointer 00485bb3: base 256 without the aggregate bit), a floating one (base 6..8: chkfcon) */
static unsigned int print_classes[2], checked_classes, floating_classes;
int inv_gen_sign_open;
static void sign_classes(void)
{
  InvTypeClassWay ways[24];
  int c, k, n;
  if ( print_classes[0] | print_classes[1] )
    return;
  for ( c = 0; c < 32; ++c )
  {
    int all_checked = 1, all_floating = 1;
    for ( n = inv_backend_type_class(c, ways), k = 0; k < n; ++k )
    {
      int integer = ways[k].base_code >= 0 && ways[k].base_code < 16 && integer_kinds_matcher[ways[k].base_code];
      int pointer = ways[k].base_code == 256 && ways[k].kind16 != 1;
      if ( integer && ways[k].unsigned_bit != 1 )
        print_classes[1] |= 1u << c;
      if ( !integer || ways[k].unsigned_bit != 0 )
        print_classes[0] |= 1u << c;
      all_checked &= integer || pointer, all_floating &= ways[k].base_code >= 6 && ways[k].base_code <= 8;
    }
    if ( n > 0 && all_checked )
      checked_classes |= 1u << c;
    if ( n > 0 && all_floating )
      floating_classes |= 1u << c;
  }
}

/* the classes of `classes` for which a constant rule of chkcon kind `aux` takes the constant (value: exact, frame:
   flag 8): an integer or pointer class through chkcon's set for its size (inv_chkcon) or the frame fit (00470ccd); a
   floating class through chkfcon (its words: open, so `all` drops it); another class as is.  all: only classes whose
   every type is so (the earlier rules' first fit) */
static unsigned int constant_classes(unsigned int classes, int aux, int value, int frame, int all)
{
  unsigned int taken = 0;
  int c;
  sign_classes();
  for ( c = 0; c < 32; ++c )
  {
    InvConstantSet set;
    unsigned int bit = 1u << c;
    if ( !(classes & bit) )
      continue;
    if ( checked_classes & bit )
    {
      if ( frame )
        taken |= frame_offset_fit_allowed_matcher(aux) ? bit : 0;
      else if ( inv_chkcon(aux, class_size_bytes_matcher((unsigned int)c), 1, &set) >= 0 && inv_chkcon_constant_set_has(&set, value) )
        taken |= bit;
    }
    else if ( floating_classes & bit )
      taken |= all ? 0 : bit;
    else if ( !all )
      taken |= bit;   /* (a class some type of which is an integer or pointer: chkcon for those, open) */
  }
  return taken;
}

/* the classes of node i for which `rule` matches it (every class of its children: the earlier rules' first fit
   must hold whatever the children's types) */
static unsigned int rule_accepts(const InvRule *rule, const InvGenTree *t, int i)
{
  const InvGenNode *n = &t->node[i];
  unsigned int m = rule->type_class_mask_00 & n->classes;
  int op = rule->node_opcode_05;
  if ( !m || n->opcode < 0 )
    return 0;   /* (an open node: not every subtree matches) */
  if ( type_selector_sets_match[rule->type_selector_04] && type_selector_sets_match[rule->type_selector_04][0] )
    m &= ~(1u << 19);   /* (a class-19 node's selector: open, so not every one) */
  if ( op == 10 )
    return n->opcode == 10 && n->value == rule->opcode_aux_06 ? m : 0;
  if ( op == 14 )
    return n->opcode == 14 ? m : 0;
  if ( op == 40 )
    return m & inv_backend_match_operand_rule_list_accepts(rule->left_rules_08, t, i);
  if ( op != n->opcode )
    return 0;
  if ( op == 19 && rule->opcode_aux_06 && inv_gen_count(t, i) < rule->opcode_aux_06 )
    return 0;
  if ( (op == 64 || op == 65) && rule->opcode_aux_06 == 1 )
    return 0;   /* (+0x24 bit 0: open) */
  if ( backend_opcode_class_flags_match[op] & 0x10 )
  {
    if ( op == 8 )   /* (a value family, '%' '~' 's', is not every value: no first fit taken) */
      return n->form == '0' ? constant_classes(m, rule->opcode_aux_06, n->value, n->flags & 8, 1) : 0;
    return op == 12 || op == 13 || op == 14 ? m : 0;
  }
  {
    unsigned int left = n->left >= 0 ? inv_backend_match_operand_rule_list_accepts(rule->left_rules_08, t, n->left) : 0;
    int binary = (backend_opcode_class_flags_match[op] & 0x40) != 0;
    int fits = n->left >= 0 && (t->node[n->left].classes & ~left) == 0;
    if ( fits && binary )
      fits = n->right >= 0 && (t->node[n->right].classes & ~inv_backend_match_operand_rule_list_accepts(rule->right_rules_0c, t, n->right)) == 0;
    return fits ? m : 0;
  }
}

unsigned int inv_backend_match_operand_rule_list_accepts(const void *records, const InvGenTree *t, int i)
{
  const InvRule *const *list = records;
  unsigned int m = 0;
  for ( ; list && *list; ++list )
    m |= rule_accepts(*list, t, i);
  return m;
}

/* the template's parses of the segments: one whole segment by link 1 (inv_backend_expand_rule_template_generate),
   regions each by inv_sds_replace on the template's region, their parts together (a part's place in its segment); a
   region the assembler evaluated ("<s>*$r": inv_lines_scaled_product) parsed from its product's text, kept in
   `product` (the caller's depth's).  O(segments x the parses) */
static int rule_parses(const InvRule *rule, const InvGenSegment *seg, int count, GenParse *out, int max, char (*product)[32])
{
  static InvExpandPreimage *whole;
  static InvTemplateParse (*pieces)[GEN_PARSES];
  int n[8], j, k, total, found = 0, at[8];
  const char *base[8];
  if ( (!whole && !(whole = malloc(sizeof(InvExpandPreimage) * INV_EXPAND_PARSES))) || (!pieces && !(pieces = malloc(sizeof(*pieces) * 8))) )
    return 0;
  if ( count == 1 && !seg[0].region && !seg[0].seen )
  {
    int m = inv_backend_expand_rule_template_generate(rule, seg[0].text, seg[0].length, 0, 0, whole, INV_EXPAND_PARSES, &total);
    for ( k = 0; k < m && found < max; ++k, ++found )
    {
      out[found].count = whole[k].parse.count;
      memcpy(out[found].part, whole[k].parse.part, sizeof(InvTemplatePart) * (unsigned int)whole[k].parse.count);
      for ( j = 0; j < whole[k].parse.count; ++j )
        out[found].base[j] = seg[0].text;
    }
    return found;
  }
  if ( count > 8 || !rule->template_10 )
    return 0;
  for ( j = 0; j < count; ++j )
  {
    double c = inv_sds_replace(rule->template_10, seg[j].region, seg[j].seen, seg[j].text, seg[j].length, pieces[j], GEN_PARSES);
    int m;
    base[j] = seg[j].text;
    if ( !(c > 0) && !inv_rules_off("gen_scaled_displacement")
         && (m = inv_lines_scaled_product(rule->template_10, seg[j].region, seg[j].text, seg[j].length, product[j], 32)) > 0 && m < 32 )
      base[j] = product[j], c = inv_sds_replace(rule->template_10, seg[j].region, seg[j].seen, product[j], m, pieces[j], GEN_PARSES);
    if ( !(c > 0) )
      return 0;
    n[j] = c < GEN_PARSES ? (int)c : GEN_PARSES, at[j] = 0;
  }
  for ( ;; )
  {
    GenParse *p = &out[found];
    p->count = 0;
    for ( j = 0; j < count; ++j )
      for ( k = 0; k < pieces[j][at[j]].count && p->count < INV_TEMPLATE_PARTS; ++k )
        p->part[p->count] = pieces[j][at[j]].part[k], p->base[p->count++] = base[j];
    if ( ++found >= max )
      break;
    for ( j = 0; j < count && ++at[j] == n[j]; ++j )
      at[j] = 0;
    if ( j == count )
      break;
  }
  return found;
}

static int gen_list(const InvRule *const *list, const InvGenSegment *seg, int count, InvGenSet *out, int depth);

/* (node i a sum of a constant and a symbol's address: the symbol itself or a register opt_freq loaded with it (the
   homes' TEMP value, inv_gen_homes).  As an indexed address's base (inst 0044db64's rule 004aa5d0 "{$l:1}($l:2,$r)",
   its left the base and displacement) no source has it: construct_72 0040d422 at 78-84 and 121-127 adds a constant to
   a symbol's address in the symbol's offset (the symbol returned), and the indexed read's temporary holds that folded
   address (the recorded example's `_HWD+616` of a member array) or the array's own with the index's constant the
   displacement (inst's "{$r}(,{$l})", "{4*$r}(,{$l})": rule 004aa5e8's form); a displacement from a temporary of a
   structure's address outside an index is opt_freq's (`PEA 0x14(A6)` of `&Gdata.m`), kept.  Cut in the rule's
   combinations, before the statement's set is (INV_GEN_TREES).  Traced: the original compiler trace
   analysis/phase12/traces/array-sum-v1.txt.  1, else 0.  O(1)) */
static int symbol_address_gen(const InvGenTree *t, int i)
{
  const InvGenNode *n = &t->node[i];
  const InvTree *v;
  if ( n->opcode == 12 || n->opcode == 13 )
    return 1;
  if ( n->opcode != 10 || !inv_gen_homes || n->value < 0 || n->value >= 16 || inv_gen_homes->reg[n->value] || !inv_gen_homes->temp[n->value] )
    return 0;
  v = &inv_gen_homes->temp_value[n->value];
  return v->root >= 0 && (v->node[v->root].opcode == 12 || v->node[v->root].opcode == 13);
}
/* (node i that sum (symbol_address_gen): 1.  O(1)) */
static int symbol_constant_sum(const InvGenTree *t, int i)
{
  const InvGenNode *n = &t->node[i];
  if ( n->opcode != 72 || n->left < 0 || n->right < 0 || inv_rules_off("gen_symbol_constant_sum") )
    return 0;
  return (symbol_address_gen(t, n->left) && t->node[n->right].opcode == 8 && t->node[n->right].form == '0' && !(t->node[n->right].flags & 8))
         || (symbol_address_gen(t, n->right) && t->node[n->left].opcode == 8 && t->node[n->left].form == '0' && !(t->node[n->left].flags & 8));
}

/* SDS debug records's declarations cut no class here.  A read of memory takes any type: the parser reads a declared object
   through a cast of its address too (make_indirection of a cast pointer: `*(T *)&x`, an array's bytes as a long), so a
   frame or global declaration (`.dcl v l -off`, `.dcl v s`) leaves the read's classes (its type stays the printer's
   preference: the core's declared_representatives).  A register leaf neither: a register holds its variable only at the
   statements of the variable's life (genblk 004479d4 sets registers_taken from get_ian_asn 00406540, the registers of
   the bindings live there, set_ian_asn 00406678 when alloc_register_binding 00402c7f gives a binding a register over
   its statement bitmap), other values (another variable, a temporary) elsewhere, and `.dcl v l r "Dn"` gives the
   register without that bitmap (traced: findata's example_symbol, D6 a char variable's home, pushed as a pointer).  The
   homes name the registers (inv_gen_homes: the kinds, the printer) and order the core's candidates (p12_core's
   gen_candidates), no cut. */
const InvHomes *inv_gen_homes;

/* an operand the list matches but the template does not print ($L, $R, a size): the subtrees its rules take.  A
   constant rule (opcode 8, no frame flag) of a class chkcon 00470647 holds for one value only (its aux: equal to 0, 1,
   2, ...; inv_chkcon) takes that constant: CLR's and TST's 0, a scaled index's shift count; another rule's classes stay
   an open node (opcode -1, the list in `rule`); the chain above it decides.  O(rules x classes) */
static int single_constant(const InvConstantSet *set, int *value)
{
  const InvConstantPiece *p = &set->piece[0];
  if ( set->count != 1 || set->complement )
    return 0;
  if ( p->interval ? p->low != p->high : p->care != 0xffffffffu )
    return 0;
  *value = p->interval ? (int)p->low : (int)p->bits;
  return 1;
}
static void open_operand(const InvRule *const *list, InvGenSet *s)
{
  InvGenTree t;
  InvGenNode n;
  const InvRule *const *head = list;
  unsigned int open = 0;
  memset(&n, 0, sizeof(n));
  n.opcode = -1, n.left = n.right = -1, n.rule = list, n.sign = -1;
  sign_classes();
  for ( ; list && *list; ++list )
  {
    const InvRule *rule = *list;
    unsigned int resolved = 0;
    int c;
    for ( c = 0; c < 32 && rule->node_opcode_05 == 8; ++c )
    {
      InvConstantSet set;
      InvGenNode k;
      int value;
      if ( !(rule->type_class_mask_00 & checked_classes & 1u << c) || inv_chkcon(rule->opcode_aux_06, class_size_bytes_matcher((unsigned int)c), 1, &set) < 0
           || !single_constant(&set, &value) )
        continue;
      memset(&k, 0, sizeof(k));
      k.opcode = 8, k.form = '0', k.value = value, k.sign = -1, k.left = k.right = -1, k.classes = 1u << c, k.rule = rule, k.list = head;
      t.count = 0, t.after = -1, t.root = inv_gen_add(&t, &k);
      inv_gen_put(s, &t);
      resolved |= 1u << c;
    }
    open |= rule->type_class_mask_00 & ~resolved;
  }
  if ( !open )
    return;
  n.classes = open;
  t.count = 0, t.after = -1, t.root = inv_gen_add(&t, &n);
  inv_gen_put(s, &t);
}

int inv_backend_match_operand_rule_list_unprinted(const void *records, InvGenTree *out, int max)
{
  InvGenSet *s = malloc(sizeof(InvGenSet));
  int n = 0, k;
  if ( !s )
    return 0;
  s->count = s->total = 0;
  open_operand(records, s);
  for ( k = 0; k < s->count && n < max; ++k )
    out[n++] = s->tree[k];
  free(s);
  return n;
}

/* the preimages of one rule (before the first fit) into s.  O(the rule's parses x its operands' lists' preimages) */
static void gen_rule(const InvRule *rule, const InvGenSegment *seg, int count, InvGenSet *s, int depth)
{
  static GenParse (*parses)[GEN_PARSES];
  static char products[12][8][32];   /* (a depth's evaluated regions' texts, rule_parses) */
  GenParse *parse;
  int op = rule->node_opcode_05, np, k, q;
  int indexed_base = rule->template_10 && strstr(rule->template_10, "($l:2,") != 0;   /* (symbol_constant_sum) */
  unsigned int mask = rule->type_class_mask_00;
  InvGenNode node;
  if ( !parses && !(parses = malloc(sizeof(*parses) * 12)) )
    return;
  parse = parses[depth];
  memset(&node, 0, sizeof(node));
  node.left = node.right = -1, node.rule = rule, node.classes = mask, node.sign = -1;
  if ( op == 14 )
  {
    /* the empty node: no expansion, the text empty */
    InvGenTree t;
    for ( q = 0; q < count; ++q )
      if ( seg[q].length )
        return;
    t.count = 0, t.after = -1, node.opcode = 14, t.root = inv_gen_add(&t, &node);
    inv_gen_put(s, &t);
    return;
  }
  if ( op == 40 )
  {
    /* the same node through the left list: the template's $l segments, its own text for "$l" */
    InvGenSet *inner = malloc(sizeof(InvGenSet));
    InvGenSegment left[8];
    char scratch[8][INV_LINE];
    int x, m;
    if ( !inner )
      return;
    np = rule->template_10 && !strcmp(rule->template_10, "$l") ? 1 : rule_parses(rule, seg, count, parse, GEN_PARSES, products[depth]);
    for ( k = 0; k < np; ++k )
    {
      if ( rule->template_10 && !strcmp(rule->template_10, "$l") )
        memcpy(left, seg, sizeof(*seg) * (unsigned int)count), m = count;
      else
        m = inv_gen_operand_segments(parse[k].part, parse[k].base, parse[k].count, 'l', left, 8, scratch);
      if ( !m )
        continue;
      inner->count = inner->total = 0;
      gen_list(rule->left_rules_08, left, m, inner, depth + 1);
      for ( x = 0; x < inner->count; ++x )
      {
        InvGenTree t = inner->tree[x];
        t.node[t.root].classes &= mask;
        if ( t.node[t.root].classes )
          inv_gen_put(s, &t);
      }
    }
    free(inner);
    return;
  }
  np = rule_parses(rule, seg, count, parse, GEN_PARSES, products[depth]);
  for ( k = 0; k < np; ++k )
  {
    const GenParse *p = &parse[k];
    node.opcode = op, node.classes = mask, node.form = 0, node.value = node.value2 = 0, node.flags = 0, node.sign = -1, node.symbol[0] = 0;
    if ( op == 10 )
    {
      InvGenTree t;
      node.value = rule->opcode_aux_06;
      t.count = 0, t.after = -1, t.root = inv_gen_add(&t, &node);
      inv_gen_put(s, &t);
      continue;
    }
    if ( backend_opcode_class_flags_match[op] & 0x10 )
    {
      /* a leaf: its constant or symbol from the $0 / $% / $~ part */
      InvGenTree t;
      int ok = op == 8 || op == 12 || op == 13;
      for ( q = 0; q < p->count && ok; ++q )
      {
        const InvTemplatePart *part = &p->part[q];
        if ( part->directive != '%' && part->directive != '0' && part->directive != '~' )
          continue;
        if ( part->form == 's' )
        {
          if ( op == 8 || part->extra >= (int)sizeof(node.symbol) )
            ok = 0;
          else
            memcpy(node.symbol, p->base[q] + part->at + 1, (unsigned int)part->extra), node.symbol[part->extra] = 0, node.value2 = part->value;
        }
        else if ( op != 8 && part->form == 'i' && part->directive == '0' && inv_gen_string_at((unsigned int)part->value)
                  && !inv_rules_off("gen_string_literal") )
          node.form = 'S', node.value = part->value;
          /* (a symbol's leaf from a number: an image's string literal, the adapter's number where the image has no
             symbol (the core's STRING rows); parse_postfix_expression 0043e553's string token makes the label the
             code names.  Traced: the original compiler trace analysis/phase12/traces/string-literal-v1.txt) */
        else if ( op != 8 )
          ok = 0;
        else if ( part->form == 'i' && part->directive == '0' && inv_gen_string_at((unsigned int)part->value) && !inv_rules_off("gen_string_literal") )
          ok = 0;   /* (the literal's label, not a constant: lossy_rules.md) */
        else if ( part->form == 'i' || part->form == 'p' )
        {
          sign_classes();
          node.form = part->extra & 4 ? 's' : part->directive, node.value = part->value, node.flags = part->form == 'p' ? 8 : 0;
          if ( inv_gen_sign_open )
            node.sign = -1;   /* (the text an adapter made from the bytes: the sign is its own, not format_number's) */
          else
            node.classes &= print_classes[part->extra & 1], node.sign = part->extra & 1;
        }
        else if ( part->form == 'f' )
        {
          /* (a floating constant's words, ccm_float_operand_text 00470f10 by region: ":0" its first (high) word, ":1" a
             double's second; a double constant's rule "{$0:0}{$0:1}" prints both, the parent's $r:1 / $r:2 one each) */
          node.form = 'f';
          if ( part->extra )
            node.value2 = part->value;
          else
            node.value = part->value;
        }
        else
          node.form = part->form, node.value = part->value, node.value2 = part->extra;
      }
      if ( !ok || !node.classes )
        continue;
      if ( op == 8 && node.form == '0' && !(node.classes = constant_classes(node.classes, rule->opcode_aux_06, node.value, node.flags & 8, 0)) )
        continue;   /* (chkcon or the frame fit, per class) */
      t.count = 0, t.after = -1, t.root = inv_gen_add(&t, &node);
      inv_gen_put(s, &t);
      continue;
    }
    {
      /* an inner node: its operands by the rule's lists */
      InvGenSet *lefts = malloc(sizeof(InvGenSet)), *rights = 0;
      InvGenSegment ls[8], rs[8];
      char lscratch[8][INV_LINE], rscratch[8][INV_LINE];
      int nl = inv_gen_operand_segments(p->part, p->base, p->count, 'l', ls, 8, lscratch), nr = inv_gen_operand_segments(p->part, p->base, p->count, 'r', rs, 8, rscratch), x, y;
      int binary = (backend_opcode_class_flags_match[op] & 0x40) != 0;
      int commutative = op == 72 || op == 74 || op == 76 || op == 77 || op == 83 || op == 85 || op == 84;
      if ( !lefts || (!binary && nr) )
      {
        free(lefts);
        continue;
      }
      lefts->count = lefts->total = 0;
      if ( nl )
        gen_list(rule->left_rules_08, ls, nl, lefts, depth + 1);
      else
        open_operand(rule->left_rules_08, lefts);   /* (matched by the list, not printed) */
      if ( binary && lefts->count && (rights = malloc(sizeof(InvGenSet))) )
      {
        rights->count = rights->total = 0;
        if ( nr )
          gen_list(rule->right_rules_0c, rs, nr, rights, depth + 1);
        else
          open_operand(rule->right_rules_0c, rights);
      }
      for ( x = 0; x < lefts->count; ++x )
        for ( y = 0; y < (binary ? (rights ? rights->count : 0) : 1); ++y )
        {
          InvGenTree t;
          int li, ri = -1, swap;
          for ( swap = 0; swap < 1 + (commutative && binary); ++swap )
          {
            t.count = 0, t.after = -1;
            li = inv_gen_graft(&t, &lefts->tree[x], lefts->tree[x].root);
            if ( binary )
              ri = inv_gen_graft(&t, &rights->tree[y], rights->tree[y].root);
            if ( li < 0 || (binary && ri < 0) )
              break;
            node.left = swap ? ri : li, node.right = swap ? li : ri;
            if ( (t.root = inv_gen_add(&t, &node)) < 0 )
              break;
            if ( swap )
            {
              /* the other order: a preimage when its unswapped match fails (the lists' tests on it) */
              unsigned int left_ok = inv_backend_match_operand_rule_list_accepts(rule->left_rules_08, &t, ri);
              unsigned int right_ok = inv_backend_match_operand_rule_list_accepts(rule->right_rules_0c, &t, li);
              if ( (t.node[ri].classes & ~left_ok) == 0 && (t.node[li].classes & ~right_ok) == 0 )
                continue;
            }
            if ( op == 19 && rule->opcode_aux_06 && inv_gen_count(&t, t.root) < rule->opcode_aux_06 )
              continue;
            if ( indexed_base && symbol_constant_sum(&t, li) )
              continue;   /* (an indexed address's base a symbol's address plus a constant: symbol_constant_sum) */
            inv_gen_put(s, &t);
          }
        }
      free(lefts);
      free(rights);
      node.left = node.right = -1;
    }
  }
}

/* a rule list's preimages of the segments: each rule's, the classes an earlier rule takes cut (the first fit).
   O(rules x their preimages x the earlier rules' tests) */
static int gen_list(const InvRule *const *list, const InvGenSegment *seg, int count, InvGenSet *out, int depth)
{
  InvGenSet *s;
  int p, k;
  if ( !list || depth >= 12 )
    return 0;
  if ( !(s = malloc(sizeof(InvGenSet))) )
    return 0;
  for ( p = 0; list[p]; ++p )
  {
    s->count = s->total = 0;
    gen_rule(list[p], seg, count, s, depth);
    out->total += s->total - s->count;
    for ( k = 0; k < s->count; ++k )
    {
      /* the first fit: the classes an earlier rule of the list takes are not this rule's */
      InvGenTree *t = &s->tree[k];
      int e;
      for ( e = 0; e < p && t->node[t->root].classes; ++e )
        t->node[t->root].classes &= ~rule_accepts(list[e], t, t->root);
      t->node[t->root].list = list;
      if ( t->node[t->root].classes )
        inv_gen_put(out, t);
    }
  }
  free(s);
  return out->count;
}

int inv_backend_match_operand_rule_list_generate(const void *records, const InvGenSegment *segments, int count, InvGenTree *out, int max, int *total)
{
  InvGenSet *s = malloc(sizeof(InvGenSet));
  int k, n;
  if ( !s )
    return 0;
  s->count = s->total = 0;
  gen_list(records, segments, count, s, 0);
  for ( k = 0, n = 0; k < s->count && n < max; ++k )
    out[n++] = s->tree[k];
  *total = s->total;
  free(s);
  return n;
}

/* an operand its parent's template does not print, unmatched with a pending node (the matcher's best candidate, its
   publish of 0: an empty rule's node, 14, pushed by load; a register rule's node, 10, loaded into its register): the
   shapes its list gives, the pending node marked (opcode -2: value 14 pushed, else the register; its rule's classes)
   and the other operands open (-1): a pass-through rule (40) the same node through its left list; an inner rule's
   node with one operand a shape of its list and a binary one's other operand open; leaves (constants, symbols)
   match and pend nothing (inv_backend_match_operand_rule_list_pending).  Depth 3; O(rules^3) per list.
   `auxiliary`: the list at the top level of a call under inst's auxiliary flag (flags 2, inst 0044db64's
   consider_auxiliary_operand: crunch 00421eaf made the node ASSIGN(L, OP) and matches OP's rules, at 412-430 and
   600-630): the matcher takes no register or empty rule there as a pending candidate (the two `consider_auxiliary_operand
   ||` breaks: such a rule matches its opcode as it is), and an inner binary rule whose left operand pends keeps its right
   operand's pending as the auxiliary candidate (backend_auxiliary_node_bits, at 286) instead of dropping the rule; the
   flag is cleared below (flags &= ~2).  That pending node is marked (flags 0x100: inst scores and loads it as the
   auxiliary operand).  A commutative rule's swapped operands change no pending: their scores are its lists' (1 a push,
   the strict comparisons at 274 and 286 keep the first) */
static void pending_shapes(const InvRule *const *list, InvGenSet *s, int depth, int auxiliary)
{
  int p, k;
  if ( !list || depth > 3 )
    return;
  for ( p = 0; list[p]; ++p )
  {
    const InvRule *rule = list[p];
    int op = rule->node_opcode_05;
    InvGenNode n;
    InvGenTree t;
    memset(&n, 0, sizeof(n));
    n.left = n.right = -1, n.rule = rule, n.sign = -1, n.classes = rule->type_class_mask_00;
    if ( (op == 14 || op == 10) && !auxiliary )
    {
      n.opcode = -2, n.value = op == 14 ? 14 : rule->opcode_aux_06;
      t.count = 0, t.after = -1, t.root = inv_gen_add(&t, &n);
      inv_gen_put(s, &t);
    }
    else if ( op == 40 )
    {
      InvGenSet *inner = malloc(sizeof(InvGenSet));
      if ( !inner )
        continue;
      inner->count = inner->total = 0;
      pending_shapes(rule->left_rules_08, inner, depth + 1, 0);
      for ( k = 0; k < inner->count; ++k )
        if ( (inner->tree[k].node[inner->tree[k].root].classes &= rule->type_class_mask_00) )
          inv_gen_put(s, &inner->tree[k]);
      free(inner);
    }
    else if ( op >= 0 && !(backend_opcode_class_flags_match[op & 0x7f] & 0x10) )
    {
      InvGenSet *inner = malloc(sizeof(InvGenSet));
      int binary = (backend_opcode_class_flags_match[op & 0x7f] & 0x40) != 0, side;
      if ( !inner )
        continue;
      for ( side = 0; side < 1 + binary; ++side )
      {
        inner->count = inner->total = 0;
        pending_shapes(side ? rule->right_rules_0c : rule->left_rules_08, inner, depth + 1, 0);
        for ( k = 0; k < inner->count; ++k )
        {
          InvGenNode open;
          int c, o = -1;
          memset(&open, 0, sizeof(open));
          open.opcode = -1, open.left = open.right = -1, open.sign = -1, open.rule = side ? rule->left_rules_08 : rule->right_rules_0c;
          open.classes = 0xffffffffu;
          t.count = 0, t.after = -1;
          c = inv_gen_graft(&t, &inner->tree[k], inner->tree[k].root);
          if ( binary )
            o = inv_gen_add(&t, &open);
          n.opcode = op, n.left = side ? o : c, n.right = binary ? (side ? c : o) : -1;
          if ( c >= 0 && (!binary || o >= 0) && (t.root = inv_gen_add(&t, &n)) >= 0 )
            inv_gen_put(s, &t);
        }
      }
      if ( binary && auxiliary )
      {
        /* both operands pending: the left one the call's candidate, the right one the auxiliary */
        InvGenSet *rights = malloc(sizeof(InvGenSet));
        int j, m;
        inner->count = inner->total = 0;
        pending_shapes(rule->left_rules_08, inner, depth + 1, 0);
        if ( rights )
        {
          rights->count = rights->total = 0;
          pending_shapes(rule->right_rules_0c, rights, depth + 1, 0);
          for ( k = 0; k < inner->count; ++k )
            for ( j = 0; j < rights->count; ++j )
            {
              int c, o, first;
              t.count = 0, t.after = -1;
              c = inv_gen_graft(&t, &inner->tree[k], inner->tree[k].root);
              first = t.count;   /* (the right subtree's nodes: first .. its root, grafted post-order) */
              o = inv_gen_graft(&t, &rights->tree[j], rights->tree[j].root);
              if ( c < 0 || o < 0 )
                continue;
              for ( m = first; m <= o; ++m )
                if ( t.node[m].opcode == -2 )
                  t.node[m].flags |= 0x100;
              n.opcode = op, n.left = c, n.right = o;
              if ( (t.root = inv_gen_add(&t, &n)) >= 0 )
                inv_gen_put(s, &t);
            }
          free(rights);
        }
      }
      free(inner);
      n.left = n.right = -1;
    }
  }
}

int inv_backend_match_operand_rule_list_pending(const void *records, InvGenTree *out, int max)
{
  InvGenSet *s = malloc(sizeof(InvGenSet));
  int k, n = 0;
  if ( !s )
    return 0;
  s->count = s->total = 0;
  pending_shapes(records, s, 0, 0);
  for ( k = 0; k < s->count && n < max; ++k )
    out[n++] = s->tree[k];
  free(s);
  return n;
}
int inv_backend_match_operand_rule_list_pending_auxiliary(const void *records, InvGenTree *out, int max)
{
  InvGenSet *s = malloc(sizeof(InvGenSet));
  int k, n = 0;
  if ( !s )
    return 0;
  s->count = s->total = 0;
  pending_shapes(records, s, 0, 1);
  for ( k = 0; k < s->count && n < max; ++k )
    out[n++] = s->tree[k];
  free(s);
  return n;
}

/* the matcher's pending choice for a node with no register (REG -1, its carrier -1) of `type_class`: the code's rule
   loop on it (the class mask; a register rule a candidate when its register is not excluded and not blocked, scored
   1 and +1 when wanted, kept when its register is free and the best's busy, or equally free and scoring more; an
   empty rule a candidate of score 1; a pass-through rule's list on the same node, its pending kept when it scores
   more): the best's register, 14 for an empty rule, -1 none.  O(rules) */
static int pending_choice(const InvRule *const *list, int type_class, unsigned int excluded, const InvGenState *st, int *score, const InvRule **chosen,
                          int depth)
{
  const InvRule *best = 0;
  int best_score = 0, p;
  for ( p = 0; list && list[p] && depth < 8; ++p )
  {
    const InvRule *rule = list[p];
    if ( !(rule->type_class_mask_00 & 1u << type_class) )
      continue;
    if ( rule->node_opcode_05 == 10 )
    {
      int r = rule->opcode_aux_06, sc = 1 + (st->wanted == r);
      unsigned int m = backend_register_masks_match[r % 24], old = best ? backend_register_masks_match[best->opcode_aux_06 % 24] : 0;
      inv_gen_ab_cuts[3] += !(m & excluded) && (m & st->blocked) != 0;
      if ( (m & excluded) || (m & st->blocked) )
        continue;
      if ( !best || !(m & st->busy) > !(old & st->busy) || (!(m & st->busy) == !(old & st->busy) && best_score < sc) )
        best = rule, best_score = sc;
    }
    else if ( rule->node_opcode_05 == 14 )
    {
      if ( !best || best_score < 1 )
        best = rule, best_score = 1;
    }
    else if ( rule->node_opcode_05 == 40 )
    {
      const InvRule *inner = 0;
      int sc = 0;
      pending_choice(rule->left_rules_08, type_class, excluded, st, &sc, &inner, depth + 1);
      if ( inner && (!best || best_score < sc) )
        best = inner, best_score = sc;
    }
  }
  *score = best_score, *chosen = best;
  return !best ? -1 : best->node_opcode_05 == 14 ? 14 : best->opcode_aux_06;
}
int inv_backend_match_operand_rule_list_pending_register(const void *records, int type_class, unsigned int excluded, const InvGenState *state)
{
  const InvRule *chosen;
  int score;
  return pending_choice(records, type_class, excluded | state->context, state, &score, &chosen, 0);
}
