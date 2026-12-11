/* Inverse of assign_bit_field (0044fc0f), from its code, parsed once in the code's order over
   the nodes' words (a journal: the tree before, the constructors' and conversions' results as
   made, crunch's trees at entry and after): an assignment (51) of an integer or a pointer
   (ccm_header_is_integer, header_is_pointer) to a bit field (a memory reference, 19, with
   header_is_bit_field) or from a cast (25) of one has the field's bits (backend_type_size_bytes),
   its container's kind (bit_field_kind_code: the field's kind byte now) and the shift (the
   container's bits less the bits and the mode word's offset, ccm_header_mode_word +2); a store
   masks the value (make_typed_constant of the mask in the container's type,
   ccm1q_construct_83_85 83, backend_convert_expression_type), shifts it (a constant folded,
   ccm1q_construct_81_82 82; else make_node 0x52 of the shift count, make_int_constant in
   shift_count_type, when there is a shift), clears the field's bits unless a constant fills
   them (make_node 0x45 of the complement mask), writes both operands, crunches them (crunch,
   flags 0 and 16), merges them (make_assignment 71) into the node (copy_words48) crunched
   (16) with its type kept (copy_words8 out and back); a read shifts the field down (make_node
   0x51 when there is a shift), takes its bits (make_node 0x39 of its width in its type) into
   the cast and crunches the node (16); the value 1, else 0.  So the journal and the trace give
   the value and the node's words after a store (inv_assign_bit_field_member: 1, 0, or -1 for a
   node the journal does not give). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char backend_opcode_class_flags_bits[98] __asm__("DAT_004bd5a0");
extern short ccm_type_widths_bits[16] __asm__("DAT_004bdb80");
extern int low_bit_masks_bits[34] __asm__("DAT_004b5550");
extern InvType shift_count_type_bits __asm__("DAT_004b4b50");

typedef struct { unsigned int pointer; InvNode node; } BitNode;
typedef struct
{
  const InvNodeAt *journal;
  int journal_count, applied;
  void *root;
  BitNode *pool;
  int pool_count, pool_max;
  const InvDriverCall *calls;
  int count, k;
  unsigned int type;   /* (the container's type on the stack: its address as the records give it) */
} BitState;

static int compare_pointer(const void *a, const void *b)
{
  unsigned int x = ((const BitNode *)a)->pointer, y = ((const BitNode *)b)->pointer;
  return (x > y) - (x < y);
}

static void kept(void *node)
{
  (void)node;
}

static int node_set(BitState *s, unsigned int pointer, const InvNode *node)
{
  BitNode **found;
  if ( s->pool_count >= s->pool_max )
    return 0;
  s->pool[s->pool_count].pointer = pointer;
  if ( !(found = tsearch(&s->pool[s->pool_count], &s->root, compare_pointer)) )
    return 0;
  if ( *found == &s->pool[s->pool_count] )
    ++s->pool_count;
  (*found)->node = *node;
  return 1;
}

static InvNode *node_of(BitState *s, unsigned int pointer)
{
  BitNode key, **found;
  key.pointer = pointer;
  return (found = tfind(&key, &s->root, compare_pointer)) ? &(*found)->node : 0;
}

/* the journal's words up to the trace position (its entries in record order) */
static int applied(BitState *s)
{
  for ( ; s->applied < s->journal_count && s->journal[s->applied].record <= s->k; ++s->applied )
    if ( !node_set(s, s->journal[s->applied].pointer, &s->journal[s->applied].node) )
      return 0;
  return 1;
}

/* the next record of the kind (of the first argument unless any); the journal applied after it */
static const InvDriverCall *take(BitState *s, int kind, unsigned int a, int any, int *status)
{
  const InvDriverCall *c;
  if ( s->k >= s->count || s->calls[s->k].kind != kind || (!any && s->calls[s->k].a != a) )
    return *status = 0, (const InvDriverCall *)0;
  c = &s->calls[s->k++];
  if ( !applied(s) )
    return *status = -1, (const InvDriverCall *)0;
  return c;
}

/* a predicate's record of a header: its value */
static int tested(BitState *s, int kind, unsigned int header, unsigned int *value)
{
  const InvDriverCall *c;
  int status;
  if ( !(c = take(s, kind, header, 0, &status)) )
    return status;
  *value = c->value;
  return 1;
}

/* the container's type: its address the first record's, its kind and no derivation */
static int container_type(BitState *s, unsigned int type, unsigned int first_short, int kind)
{
  if ( !s->type )
    s->type = type;
  return type == s->type && (first_short & 0xffff) == (unsigned int)kind;
}

/* crunch's tree at entry (the journal's next entries, in its walk's order: a leaf alone, a
   unary node's operand, a binary node's two, others' three) the nodes' words as made */
static int entry_tree(BitState *s, unsigned int pointer)
{
  const InvNode *n;
  int flags, status;
  unsigned int left, right, third;
  if ( !pointer )
    return 1;
  if ( !(n = node_of(s, pointer)) )
    return -1;
  if ( s->applied >= s->journal_count || s->journal[s->applied].record != s->k || s->journal[s->applied].pointer != pointer
       || memcmp(&s->journal[s->applied].node, n, sizeof(*n)) )
    return 0;
  ++s->applied, flags = backend_opcode_class_flags_bits[(signed char)n->opcode_0a];
  if ( flags & 0x10 )
    return 1;
  left = n->left_1c, right = n->right_20, third = n->third_24;
  if ( (status = entry_tree(s, left)) != 1 || (flags & 0x20) )
    return status;
  if ( (status = entry_tree(s, right)) != 1 || (flags & 0x40) )
    return status;
  return entry_tree(s, third);
}

/* a node crunched (no rule, the flags): its words at entry, its tree at entry, its tree after */
static int crunched(BitState *s, unsigned int node, unsigned int flags)
{
  const InvDriverCall *c;
  const InvNode *n;
  int status;
  if ( !(c = take(s, INV_DRIVER_CRUNCH, node, 0, &status)) )
    return status;
  if ( c->b || c->c != flags || c->d || c->e || c->out )
    return 0;
  if ( !(n = node_of(s, node)) )
    return -1;
  if ( s->k >= s->count || s->calls[s->k].kind != INV_DRIVER_CRUNCH_STATE || s->calls[s->k].a != (unsigned int)(int)(signed char)n->opcode_0a )
    return 0;
  c = &s->calls[s->k++];
  if ( c->b != n->left_1c || c->c != n->right_20 || c->out || c->value )
    return 0;
  if ( (status = entry_tree(s, node)) != 1 )
    return status;
  return applied(s) ? 1 : -1;
}

/* a constant converted (to the container's type or to the shift count's) */
static int converted(BitState *s, unsigned int constant, int kind, int container, unsigned int *value)
{
  const InvDriverCall *c;
  int status;
  if ( !(c = take(s, INV_DRIVER_CONVERT, constant, 0, &status)) )
    return status;
  if ( container ? !container_type(s, c->b, c->d, kind) : c->b != (unsigned int)&shift_count_type_bits )
    return 0;
  *value = c->value;
  return 1;
}

/* the shift count of the field (make_int_constant in shift_count_type) */
static int shift_count(BitState *s, int shift, int kind, unsigned int *value)
{
  const InvDriverCall *c;
  int status;
  if ( !(c = take(s, INV_DRIVER_INT_CONSTANT, (unsigned int)shift, 0, &status)) )
    return status;
  return converted(s, c->value, kind, 0, value);
}

static int made(BitState *s, unsigned int opcode, unsigned int left, unsigned int right, int kind, unsigned int *value)
{
  const InvDriverCall *c;
  int status;
  if ( !(c = take(s, INV_DRIVER_MAKE_NODE, opcode, 0, &status)) )
    return status;
  if ( c->b != left || c->c != right || (s->type && c->d != s->type) )
    return 0;
  if ( !s->type )
    s->type = c->d;
  (void)kind;
  *value = c->value;
  return 1;
}

static int stored(BitState *s, unsigned int node, unsigned int destination, unsigned int assigned, int bits, int kind, int shift)
{
  const InvDriverCall *c;
  const InvNode *a;
  unsigned int value, constant, merged, saved[2];
  int mask, needs_clear = 1, status;
  if ( bits < 0 || bits >= 34 )
    return -1;
  mask = low_bit_masks_bits[bits];
  if ( !(a = node_of(s, assigned)) )
    return -1;
  if ( (signed char)a->opcode_0a == 8 && !(a->flags_08 & 8) )
    needs_clear = (mask & (int)a->left_1c) != mask;
  if ( !(c = take(s, INV_DRIVER_TYPED_CONSTANT, (unsigned int)mask, 0, &status)) )
    return status;
  if ( !container_type(s, c->b, c->c, kind) )
    return 0;
  constant = c->value;
  if ( !(c = take(s, INV_DRIVER_CONSTRUCT, 0x40d0f4, 0, &status)) )
    return status;
  if ( c->b != 83 || c->c != assigned || c->d != constant )
    return 0;
  if ( (status = converted(s, c->value, kind, 1, &assigned)) != 1 )
    return status;
  if ( !(a = node_of(s, assigned)) )
    return -1;
  if ( (signed char)a->opcode_0a != 8 || (a->flags_08 & 8) )
  {
    if ( shift )
    {
      if ( (status = shift_count(s, shift, kind, &value)) != 1 || (status = made(s, 0x52, assigned, value, kind, &assigned)) != 1 )
        return status;
    }
  }
  else
  {
    if ( !(c = take(s, INV_DRIVER_INT_CONSTANT, (unsigned int)shift, 0, &status)) )
      return status;
    constant = c->value;
    if ( !(c = take(s, INV_DRIVER_CONSTRUCT, 0x40d1b4, 0, &status)) )
      return status;
    if ( c->b != 82 || c->c != assigned || c->d != constant )
      return 0;
    if ( (status = converted(s, c->value, kind, 1, &assigned)) != 1 )
      return status;
  }
  if ( needs_clear )
  {
    if ( !(c = take(s, INV_DRIVER_TYPED_CONSTANT, (unsigned int)~(mask << shift), 0, &status)) )
      return status;
    if ( !container_type(s, c->b, c->c, kind) )
      return 0;
    if ( (status = converted(s, c->value, kind, 1, &value)) != 1 || (status = made(s, 0x45, destination, value, kind, &destination)) != 1 )
      return status;
  }
  {
    InvNode *n = node_of(s, node);
    n->left_1c = destination, n->right_20 = assigned;
  }
  if ( (status = crunched(s, assigned, 0)) != 1 || (status = crunched(s, destination, 16)) != 1 )
    return status;
  if ( !(c = take(s, INV_DRIVER_MAKE_ASSIGNMENT, 71, 0, &status)) )
    return status;
  if ( c->b != destination || c->c != assigned )
    return 0;
  merged = c->value;
  if ( !(c = take(s, INV_DRIVER_COPY8, s->type, 0, &status)) )
    return status;
  if ( c->b != node || c->c != ((const unsigned int *)node_of(s, node))[0] || c->d != ((const unsigned int *)node_of(s, node))[1] )
    return 0;
  saved[0] = c->c, saved[1] = c->d;
  if ( !(c = take(s, INV_DRIVER_COPY48, node, 0, &status)) )
    return status;
  if ( c->b != merged || !node_of(s, merged) )
    return c->b != merged ? 0 : -1;
  *node_of(s, node) = *node_of(s, merged);
  if ( (status = crunched(s, node, 16)) != 1 )
    return status;
  if ( !(c = take(s, INV_DRIVER_COPY8, node, 0, &status)) )
    return status;
  if ( c->b != s->type || c->c != saved[0] || c->d != saved[1] )
    return 0;
  memcpy(node_of(s, node), saved, sizeof(saved));
  return memcmp((const void *)node, node_of(s, node), sizeof(InvNode)) == 0;
}

static int read_out(BitState *s, unsigned int node, unsigned int source, unsigned int assigned, int bits, int kind, int shift)
{
  const InvDriverCall *c;
  const InvNode *f;
  unsigned int value, width;
  int status;
  if ( shift && ((status = shift_count(s, shift, kind, &value)) != 1 || (status = made(s, 0x51, source, value, kind, &source)) != 1) )
    return status;
  if ( !(c = take(s, INV_DRIVER_COPY8, 0, 1, &status)) )
    return status;
  if ( (s->type && c->a != s->type) || c->b != source || !(f = node_of(s, source)) )
    return c->b == source && (!s->type || c->a == s->type) ? -1 : 0;
  if ( c->c != ((const unsigned int *)f)[0] || c->d != ((const unsigned int *)f)[1] )
    return 0;
  s->type = c->a;
  if ( !(c = take(s, INV_DRIVER_INT_CONSTANT, (unsigned int)bits, 0, &status)) )
    return status;
  width = c->value;
  if ( (status = made(s, 0x39, source, width, kind, &value)) != 1 )
    return status;
  node_of(s, assigned)->left_1c = value;
  return crunched(s, node, 16);
}

static int assigned_bits(BitState *s, unsigned int node, int *value)
{
  const InvNode *n, *d, *a;
  unsigned int destination, assigned, source, field, got, mode_word;
  int status, bits, kind, shift;
  *value = 0;
  if ( !(n = node_of(s, node)) )
    return -1;
  if ( (signed char)n->opcode_0a != 51 )
    return 1;
  if ( (status = tested(s, INV_DRIVER_IS_INTEGER, node, &got)) != 1 )
    return status;
  if ( !got && ((status = tested(s, INV_DRIVER_IS_POINTER, node, &got)) != 1 || !got) )
    return status;
  destination = n->left_1c, assigned = n->right_20, got = 0;
  if ( !(d = node_of(s, destination)) )
    return -1;
  if ( (signed char)d->opcode_0a == 19 && (status = tested(s, INV_DRIVER_IS_BIT_FIELD, destination, &got)) != 1 )
    return status;
  if ( got )
    source = field = destination;
  else
  {
    if ( !(a = node_of(s, assigned)) )
      return -1;
    if ( (signed char)a->opcode_0a != 25 )
      return 1;
    source = field = a->left_1c;
    if ( !(d = node_of(s, source)) )
      return -1;
    if ( (signed char)d->opcode_0a != 19 )
      return 1;
    if ( (status = tested(s, INV_DRIVER_IS_BIT_FIELD, source, &got)) != 1 || !got )
      return status;
  }
  if ( (status = tested(s, INV_DRIVER_TYPE_SIZE, field, &got)) != 1 )
    return status;
  bits = (int)got;
  if ( (status = tested(s, INV_DRIVER_BIT_FIELD_KIND, field, &got)) != 1 )
    return status;
  kind = (unsigned char)got;
  if ( (status = tested(s, INV_DRIVER_MODE_WORD, field, &mode_word)) != 1 )
    return status;
  shift = 8 * ccm_type_widths_bits[kind & 15] - (bits + (unsigned char)(mode_word >> 16));
  node_of(s, field)->type.kind_qualifiers = (unsigned char)kind;
  status = destination == source ? stored(s, node, destination, assigned, bits, kind, shift) : read_out(s, node, source, assigned, bits, kind, shift);
  if ( status == 1 )
    *value = 1;
  return status;
}

int inv_assign_bit_field_member(const void *node, int value, const InvNodeAt *journal, int journal_count, const InvDriverCall *calls, int count, void *work,
                                unsigned int work_size)
{
  BitState s;
  int status, got = 0;
  s.journal = journal, s.journal_count = journal_count, s.applied = 0, s.root = 0, s.pool = work, s.pool_count = 0;
  s.pool_max = (int)(work_size / sizeof(BitNode)), s.calls = calls, s.count = count, s.k = 0, s.type = 0;
  status = !applied(&s) ? -1 : assigned_bits(&s, (unsigned int)node, &got);
  if ( status == 1 )
    status = s.k == count && got == value;
  tdestroy(s.root, kept);
  return status;
}
