/* Inverse of repl_auto (00404ec3), the replacement opt_freq's repl_actions (00404ae0)
   and repl_tree (00404db7) make of every variable in a tree once the variables have
   their homes, from its code:

     repl_tree visits every node n (its children unless class 0x10, the right one unless
     0x20, a conditional's third); n's address is n's child for an INDIRECT (19) n (the
     load parent), else n itself;
     is_variable_address (0043d689): the address is VAR v, or ADD(CONST c, VAR v) /
       ADD(VAR v, CONST c) (offset c);
     v's location: a fixed register (storage class 97), a frame offset (96), or for a
       variant (102) its location at the statement (get_local_data: the last location
       record not after the statement's index);
     a register r: the load parent INDIRECT(address) becomes REG r keeping the
       INDIRECT's type (same type class, offset 0), or a copy of
       backend_convert_expression_type(make_register_node(r, v's type), the INDIRECT's
       type) (another class: the offset must be the low part's);
     a frame offset o: the address becomes frame_off(c + o) (ADD(A7 or A6, CONST c + o),
       the constant a frame offset, flag 8, in frame pointer modes 1 and 2) unless the
       object (+0x0c) has a register (+0x2c, allow_direct): then the address becomes REG
       of it, keeping the address's type;
     not a variable: with allow_direct an object's register likewise replaces the node.

   The homes are in the code: repl_local turns each local declaration into a home note
   (action 10: "; D7 <- x" class 1, "; -0x18(A7) <- x" class 2, class 4 unused) and the
   variants' moves are home notes too (add_home_reg_at, add_home_frame_at,
   add_home_dead_at "; dead <- x"); an object's register is loaded by a temporary load
   (action 2, "; A6 <- (temp 3) = ( A7 + -0x18 ) (Loading)": ASSIGN(REG, value)).

   inv_repl_auto undoes the replacement on a tree given the homes at its statement
   (inv_homes_*: the notes and the temporary loads before it, in order): a REG homing a
   variable is INDIRECT(VAR v) of the REG's type; a REG holding a temporary is the
   loaded value (inverted) with the REG's type; a frame address inside a frame home is
   VAR v, or ADD(CONST c, VAR v) for an offset c into it.  VAR v's kind is
   make_variable_node's: a pointer to the entry's type (+0x18; inline form only).  A
   frame address outside every home is a front-end temporary (make_temporary "_t_%d":
   no declaration, so no home note, and its identity is not in the code): an anonymous
   temporary INV_TEMPORARY | id of that slot, a new one at each assignment to it; so is a
   register assigned with no home and no temporary load (a temporary allocated to it). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char frame_pointer_mode __asm__("DAT_004bd6a1");
extern int __cdecl backend_type_class(const InvType *type) __asm__("FUN_00486135");
extern int __cdecl class_size_bytes(int type_class) __asm__("FUN_004863f0");
extern int register_part_layout[] __asm__("DAT_004abc98");
extern InvType *__cdecl integer_type_like(const InvType *type, int signed_requested) __asm__("FUN_0041fe5a");
extern int __cdecl header_is_pointer(const InvType *type) __asm__("FUN_00485bb3");
extern int __cdecl ccm_header_is_integer(const InvType *type) __asm__("FUN_00485a6d");

void inv_repl_auto_homes_clear(InvHomes *h)
{
  int r;
  for ( r = 0; r < 16; ++r )
    h->reg[r] = 0, h->temp[r] = 0, h->reg_temporary[r] = 0, h->temp_stamp[r] = h->reg_temporary_stamp[r] = 0;
  h->stamp = 0;
  h->frames = 0;
  h->slots = 0;
  h->next_temporary = 1;
}

static void drop_entry(InvHomes *h, int entry)
{
  int r, k, j;
  for ( r = 0; r < 16; ++r )
    if ( h->reg[r] == entry )
      h->reg[r] = 0;
  for ( k = j = 0; k < h->frames; ++k )
    if ( h->frame_entry[k] != entry )
      h->frame_entry[j] = h->frame_entry[k], h->frame_offset[j] = h->frame_offset[k], h->frame_size[j] = h->frame_size[k], ++j;
  h->frames = j;
}

/* a home note (genblk's classes): 1 register `value`, 2 frame offset -value, 3 frame
   offset +value, 4 unused, 5 dead; `entry` the variable named */
void inv_repl_auto_homes_note(InvHomes *h, int note_class, int value, int entry)
{
  int size, offset, k, j;
  if ( note_class == 4 )
    return;
  drop_entry(h, entry);
  if ( note_class == 5 )
    return;
  if ( note_class == 1 )
  {
    /* a variable's home is a range of statement indexes (get_local_data); an object's
       register (+0x2c) holds its temporary load over the object's own statements, which
       the variable's range does not cover: the load stays */
    if ( value >= 0 && value < 16 )
      h->reg[value] = entry;
    return;
  }
  offset = note_class == 2 ? -value : value;
  size = inv_backend_type_size_bytes_quiet((const InvType *)(entry + 24));
  for ( k = j = 0; k < h->frames; ++k )      /* a home over the same bytes ends */
    if ( h->frame_offset[k] + h->frame_size[k] <= offset || offset + size <= h->frame_offset[k] )
      h->frame_entry[j] = h->frame_entry[k], h->frame_offset[j] = h->frame_offset[k], h->frame_size[j] = h->frame_size[k], ++j;
  h->frames = j;
  if ( h->frames < INV_HOME_FRAMES )
    h->frame_entry[h->frames] = entry, h->frame_offset[h->frames] = offset, h->frame_size[h->frames] = size, ++h->frames;
}

/* whether the entry has a home now (the variable a dead note ends) */
int inv_repl_auto_homes_has(const InvHomes *h, int entry)
{
  int r, k;
  for ( r = 0; r < 16; ++r )
    if ( h->reg[r] == entry )
      return 1;
  for ( k = 0; k < h->frames; ++k )
    if ( h->frame_entry[k] == entry )
      return 1;
  return 0;
}

/* a temporary load ASSIGN(REG r, value) (the value as it is after opt_freq) */
void inv_repl_auto_homes_temporary(InvHomes *h, int r, const InvTree *loaded)
{
  if ( r < 0 || r >= 16 )
    return;
  inv_repl_auto(loaded, h, &h->temp_value[r]);
  h->temp[r] = h->temp_value[r].root >= 0;
  h->temp_stamp[r] = ++h->stamp;
}

/* the kind of v's address read as `read_kind`: make_variable_node's (make_pointer_type
   of the entry's type +0x18) when the read is of v's type, else a cast's (make_pointer_type
   of the read's type: the family, its table word is not in the code) */
static int read_address_kind(int entry, int read_kind)
{
  const InvType *declared = (const InvType *)(entry + 24);
  InvType p;
  int k;
  int kinds[2];
  if ( !entry || (entry & 0xff000000) == INV_TEMPORARY )
    return read_kind < 0 ? -1 : INV_KIND_RETYPED | INV_KIND_POINTER_TO | read_kind;
  if ( inv_make_variable_node_pointer_to(declared, &p) && (k = inv_inst_type_kind(&p)) >= 0 )
    kinds[0] = k;
  else
    kinds[0] = INV_KIND_RETYPED | INV_KIND_POINTER_TO | inv_inst_type_kind(declared);
  if ( read_kind < 0 || inv_inst_type_kind(declared) == read_kind )
    return kinds[0];
  /* the read retyped (the INDIRECT converted in place: its address make_variable_node's)
     or the address cast to a pointer to the read's type */
  kinds[1] = INV_KIND_RETYPED | INV_KIND_POINTER_TO | read_kind;
  return inv_inst_kind_set(kinds, 2);
}

/* the kind of ADD(CONST c, VAR v) read as `read_kind`: the pointer arithmetic's (the
   variable's address, make_variable_node's) or a cast's to a pointer to the read */
static int address_sum_kind(int entry, int read_kind)
{
  int kinds[2];
  kinds[0] = read_address_kind(entry, -1);
  kinds[1] = INV_KIND_RETYPED | INV_KIND_POINTER_TO | read_kind;
  return kinds[0] < 0 ? kinds[1] : inv_inst_kind_set(kinds, 2);
}

static int frame_variable(const InvHomes *h, int offset, int *entry, int *into)
{
  int k;
  for ( k = 0; k < h->frames; ++k )
    if ( h->frame_offset[k] <= offset && offset < h->frame_offset[k] + h->frame_size[k] )
    {
      *entry = h->frame_entry[k];
      *into = offset - h->frame_offset[k];
      return 1;
    }
  return 0;
}

/* (for the generating chain: the frame home over `offset`, the entry and the offset into it) */
int inv_repl_auto_homes_frame(const InvHomes *h, int offset, int *entry, int *into)
{
  return frame_variable(h, offset, entry, into);
}

/* the anonymous temporary of the frame slot at `offset` (a new one when `assigned`) */
static int temporary(InvHomes *h, int offset, int assigned)
{
  int k;
  for ( k = 0; k < h->slots; ++k )
    if ( h->slot_offset[k] == offset )
    {
      if ( assigned )
        h->slot_temporary[k] = INV_TEMPORARY | h->next_temporary++;
      return h->slot_temporary[k];
    }
  if ( h->slots >= INV_HOME_FRAMES )
    return 0;
  h->slot_offset[h->slots] = offset;
  h->slot_temporary[h->slots] = INV_TEMPORARY | h->next_temporary++;
  return h->slot_temporary[h->slots++];
}

static int undo(InvTree *out, const InvTree *t, int i, InvHomes *h, int assigned);

/* a frame address ADD(A7 or A6, CONST o) of node i whose address node had the kind
   `given` (-1: not known) or is read as `read_kind`: VAR v; ADD(CONST c, VAR v) for an
   offset c into v (the variable retyped to the offset's integer kind for the address
   arithmetic, the sum a pointer to the read's type); or the slot's temporary */
/* frame_off's result: construct_72 of the stack pointer node and the offset flagged 8
   (frame pointer modes 1 and 2), or of the frame pointer node A6 and the offset (mode
   3), in the order construct_72 gives; the offset child's index, or -1 */
static int frame_offset_child(const InvTree *t, int i)
{
  const InvTreeNode *n = &t->node[i];
  int q;
  if ( n->opcode != OP_ADD || n->left < 0 || n->right < 0 )
    return -1;
  for ( q = 0; q < 2; ++q )
  {
    const InvTreeNode *base = &t->node[q ? n->right : n->left], *offset = &t->node[q ? n->left : n->right];
    if ( base->opcode != OP_REG || offset->opcode != OP_CONST )
      continue;
    if ( frame_pointer_mode >= 1 && frame_pointer_mode <= 2 && base->value == 15 && (offset->flags & 8) )
      return q ? n->left : n->right;
    if ( frame_pointer_mode == 3 && base->value == 14 )
      return q ? n->left : n->right;
  }
  return -1;
}

static int is_frame_address(const InvTree *t, int i)
{
  return frame_offset_child(t, i) >= 0;
}

static int frame_address_as(InvTree *out, const InvTree *t, int i, InvHomes *h, int assigned, int given, int read_kind, int alternative);
static int frame_address(InvTree *out, const InvTree *t, int i, InvHomes *h, int assigned, int given, int read_kind)
{
  return frame_address_as(out, t, i, h, assigned, given, read_kind, -1);
}

/* with `alternative`: the address converted to it, or not (a bare address operand) */
static int frame_address_as(InvTree *out, const InvTree *t, int i, InvHomes *h, int assigned, int given, int read_kind, int alternative)
{
  const InvTreeNode *n = &t->node[i];
  int o = frame_offset_child(t, i), entry, into, offset = t->node[o].value, integer = t->node[o].kind, k;
  if ( !frame_variable(h, offset, &entry, &into) )
    entry = temporary(h, offset, assigned), into = 0;
  if ( !entry )
    return -1;
  if ( !into )
  {
    int v;
    k = given >= 0 ? given : read_address_kind(entry, read_kind);
    if ( alternative >= 0 && k >= 0 && alternative != k )
    {
      int kinds[2];
      kinds[0] = k, kinds[1] = alternative;
      k = inv_inst_kind_set(kinds, 2);
    }
    v = inv_inst_tree_add(out, OP_VARIABLE, k >= 0 ? k : n->kind, entry, -1, -1);
    if ( v >= 0 )
      out->node[v].flags = INV_FLAG_CAST_UNKNOWN | INV_FLAG_ADDRESS_UNKNOWN;   /* the replaced node's flags are gone */
    return v;
  }
  {
    /* the variable converted for the address arithmetic (convert_for_address: retyped
       to the integer kind, marked with flag 4) */
    int a = inv_inst_tree_add(out, OP_VARIABLE, integer, entry, -1, -1), c = inv_inst_tree_add(out, OP_CONST, integer, into, -1, -1);
    if ( a >= 0 )
      out->node[a].flags = 4 | INV_FLAG_CAST_UNKNOWN, out->node[a].converted = 0x0b;   /* (char *)&v + c casts it; +0x2c the
                                                                                          address's class (a pointer) */
    k = given >= 0 ? given : read_kind >= 0 ? address_sum_kind(entry, read_kind) : n->kind;
    /* a[c] or *(a + c), c + &v or &v + c: the order is gone with the sum */
    if ( a < 0 || c < 0 || (k = inv_inst_tree_add(out, OP_ADD, k, 0, c, a)) < 0 )
      return -1;
    out->node[k].flags = INV_FLAG_CAST_UNKNOWN | INV_FLAG_EITHER_ORDER;   /* the replaced sum's cast flag is gone */
    return k;
  }
}


/* REG node i, the register homing `entry`: the read INDIRECT(address) it replaced */
static int register_read(InvTree *out, const InvTree *t, int i, int entry)
{
  const InvTreeNode *n = &t->node[i];
  const InvType *declared = (const InvType *)(entry + 24), *read = inv_inst_kind_type(n->kind);
  int v_class = backend_type_class(declared), r_class = backend_type_class(read), a, m, flags = n->flags;
  if ( v_class == r_class )
  {
    /* the INDIRECT became the REG in place (opcode and value): its type and flags; the
       address is make_variable_node's (a variable in a register never had its address
       cast: &v keeps it in memory) */
    a = inv_inst_tree_add(out, OP_VARIABLE, read_address_kind(entry, -1), entry, -1, -1);
  }
  else
  {
    /* another class: the REG is a copy of the register converted to the read's type
       (the INDIRECT's flags are gone); the read's offset c into the variable is the low
       part's, v12 - v10 of the class sizes when the layout (DAT_004abc98) has one, else
       0 (repl_auto's check) */
    int v12 = class_size_bytes(v_class), v10 = class_size_bytes(r_class), c = (register_part_layout[v12] & 0xf) ? v12 - v10 : 0;
    if ( c )
    {
      /* ADD(CONST c, VAR v): the variable converted for the address arithmetic (the
         integer like a pointer, flag 4); only a cast reads a part of a variable (0x100) */
      InvType pointer;
      int integer = inv_make_variable_node_pointer_to(declared, &pointer) ? inv_inst_type_kind(integer_type_like(&pointer, 1)) : 4, v, k;
      v = inv_inst_tree_add(out, OP_VARIABLE, integer, entry, -1, -1);
      k = inv_inst_tree_add(out, OP_CONST, integer, c, -1, -1);
      if ( v < 0 || k < 0 )
        return -1;
      out->node[v].flags = 4, out->node[v].converted = 0x0b;   /* +0x2c: the address's class */
      a = inv_inst_tree_add(out, OP_ADD, address_sum_kind(entry, n->kind), 0, k, v);
      flags = 0x100 | INV_FLAG_ADDRESS_UNKNOWN;
    }
    else
    {
      a = inv_inst_tree_add(out, OP_VARIABLE, read_address_kind(entry, -1), entry, -1, -1);
      /* a pointer read as an integer: the address conversion's (convert_for_address, flag
         4), an explicit cast's or not; another retyping by a cast or not */
      flags = (header_is_pointer(declared) && ccm_header_is_integer(read) ? 4 : 0) | INV_FLAG_CAST_UNKNOWN;
    }
  }
  if ( a < 0 || (m = inv_inst_tree_add(out, OP_INDIRECT, n->kind, 0, a, -1)) < 0 )
    return -1;
  out->node[m].flags = flags;
  if ( flags & 4 )
    out->node[m].converted = 0x0b;   /* convert_for_address's +0x2c: the pointer's class */
  return m;
}

static int undo(InvTree *out, const InvTree *t, int i, InvHomes *h, int assigned)
{
  const InvTreeNode *n = &t->node[i];
  int l, r;
  if ( n->opcode == OP_REG && n->value >= 0 && n->value < 16 && !h->reg[n->value]
       && (assigned || (h->reg_temporary[n->value] && h->reg_temporary_stamp[n->value] > h->temp_stamp[n->value])) )
  {
    /* a front-end temporary in the register (it has no declaration, so no home note):
       an assignment to the register starts an anonymous one, its reads are that one */
    int r = n->value, v, m;
    if ( assigned )
      h->reg_temporary[r] = INV_TEMPORARY | h->next_temporary++, h->reg_temporary_stamp[r] = ++h->stamp;
    v = inv_inst_tree_add(out, OP_VARIABLE, INV_KIND_RETYPED | INV_KIND_POINTER_TO | n->kind, h->reg_temporary[r], -1, -1);
    if ( v < 0 || (m = inv_inst_tree_add(out, OP_INDIRECT, n->kind, 0, v, -1)) < 0 )
      return -1;
    out->node[m].flags = n->flags;
    return m;
  }
  if ( n->opcode == OP_REG && n->value >= 0 && n->value < 16 && !h->reg[n->value] && h->temp[n->value] )
  {
    const InvTree *v = &h->temp_value[n->value];
    int root = inv_make_binary_folded_tree_copy_into(out, v, v->root);
    if ( root >= 0 )
      out->node[root].kind = n->kind, out->node[root].flags = n->flags;   /* the replaced node's type and flags (in place) */
    return root;
  }
  if ( n->opcode == OP_REG && n->value >= 0 && n->value < 16 )
  {
    if ( h->reg[n->value] )
      return register_read(out, t, i, h->reg[n->value]);
  }
  if ( is_frame_address(t, i) )
    return frame_address(out, t, i, h, assigned, -1, -1);
  if ( n->opcode == OP_INDIRECT && n->left >= 0 && is_frame_address(t, n->left) )
  {
    int a = frame_address(out, t, n->left, h, assigned, -1, n->kind);
    return a < 0 ? -1 : inv_inst_tree_add_like(out, n, a, -1);
  }
  /* (CONVERT(REG r) of r's variable: a conversion of the register read, or the register
     of another class converted for a read of a part; the same tree, the first is taken) */
  if ( n->opcode == OP_ASSIGN && n->left >= 0 && n->right >= 0 && is_frame_address(t, n->right) )
  {
    /* a bare address assigned: converted to the left's type (or not) */
    int kinds[2], given;
    {
      int entry, into;
      kinds[1] = n->kind;
      kinds[0] = frame_variable(h, t->node[frame_offset_child(t, n->right)].value, &entry, &into) && !into ? read_address_kind(entry, -1) : n->kind;
      given = kinds[0] == kinds[1] ? kinds[0] : inv_inst_kind_set(kinds, 2);
    }
    r = frame_address(out, t, n->right, h, 0, given, -1);
    l = undo(out, t, n->left, h, 1);
    return l < 0 || r < 0 ? -1 : inv_inst_tree_add_like(out, n, l, r);
  }
  if ( n->opcode == OP_ADD && n->left >= 0 && n->right >= 0 && (is_frame_address(t, n->left) || is_frame_address(t, n->right))
       && !is_frame_address(t, i) )
  {
    /* a bare address in pointer arithmetic: converted to the integer like a pointer
       (convert_for_address, flag 4) */
    int side = is_frame_address(t, n->left) ? n->left : n->right, other = side == n->left ? n->right : n->left;
    int integer = t->node[other].kind, a = frame_address(out, t, side, h, 0, integer, -1), o = undo(out, t, other, h, 0);
    if ( a < 0 || o < 0 )
      return -1;
    out->node[a].flags = 4 | INV_FLAG_CAST_UNKNOWN, out->node[a].converted = 0x0b;   /* +0x2c: the address's class */
    return side == n->left ? inv_inst_tree_add_like(out, n, a, o) : inv_inst_tree_add_like(out, n, o, a);
  }
  if ( n->opcode == OP_PUSH && n->left >= 0 && is_frame_address(t, n->left) )
  {
    int a = frame_address(out, t, n->left, h, assigned, n->kind, -1);   /* a push has its operand's type */
    return a < 0 ? -1 : inv_inst_tree_add_like(out, n, a, -1);
  }
  if ( n->opcode == OP_ASSIGN && n->left >= 0 && n->right >= 0 )
  {
    /* the right side reads the slot's temporary before the assignment starts a new one */
    r = undo(out, t, n->right, h, 0);
    l = undo(out, t, n->left, h, 1);
    return l < 0 || r < 0 ? -1 : inv_inst_tree_add_like(out, n, l, r);
  }
  /* any other parent: a bare address operand converted to the parent's kind or not */
  l = n->left < 0 ? -1 : is_frame_address(t, n->left) ? frame_address_as(out, t, n->left, h, 0, -1, -1, n->kind) : undo(out, t, n->left, h, 0);
  r = n->right < 0 ? -1 : is_frame_address(t, n->right) ? frame_address_as(out, t, n->right, h, 0, -1, -1, n->kind) : undo(out, t, n->right, h, 0);
  if ( (n->left >= 0 && l < 0) || (n->right >= 0 && r < 0) )
    return -1;
  return inv_inst_tree_add_like(out, n, l, r);
}

int inv_repl_auto(const InvTree *after, InvHomes *h, InvTree *before)
{
  before->count = 0;
  before->root = after->root >= 0 ? undo(before, after, after->root, h, 0) : -1;
  return before->root >= 0;
}

/* The trace inverse of repl_auto, from its code: the address tested (is_variable_address: its
   record holds the address node's opcode, operands and object (+0x0c) at the entry); a
   variable (VAR 9, or ADD of a VAR and a constant: the constant the offset; else an internal
   error) located at the event (class 102: get_local_data, none a trap), a fixed register (97),
   a frame home (96, its offset 0 a trap) or another class (an internal error).  A register: the
   load parent (none an internal error) made REG of it keeping the object, of the same type
   class (backend_type_class of both; an offset an error), else a copy of the register node in
   the variable's type converted to the read's (the classes' sizes and the part layout checked:
   on a returning path they hold, so no record is needed; make_register_node,
   backend_convert_expression_type); the object's rewrite use (get_act_handle,
   find_rewrite_use, none an error) points at the load parent.  Another class: the load parent
   flagged 2 with the variable at +0x28 when its source register lookup holds
   (ccm_source_lookup 1, 1); unless directly an object's register (allow_direct, no offset, the
   object's +0x2c not -1: REG of it, the object cleared) the load parent flagged by
   auto_load_flags and the address the frame home (frame_off of the offset plus the home, the
   variable's type, copied in).  Not a variable: with allow_direct an object's register
   likewise.  So the event, the nodes, the flag and the trace give the address node before (its
   record) and the load parent's flags before ((flags & care) == bits: the bits set free)
   (inv_repl_auto_member: 1, 0, or -1 for the errors and traps). */
extern char auto_load_flags_auto __asm__("DAT_004b48a4");

static int record_is(const InvDriverCall *calls, int count, int k, int kind, unsigned int a)
{
  return k < count && calls[k].kind == kind && calls[k].a == a;
}

/* REG of an object's register: the node's opcode 10, its word the register, its object cleared */
static int direct_register(const InvNode *node, unsigned int object)
{
  return object && *(const int *)(object + 44) != -1 && node->opcode_0a == 10 && node->left_1c == *(const unsigned int *)(object + 44) && !node->unknown_0c;
}

int inv_repl_auto_member(unsigned int event_index, const void *load_parent, const void *address_node, int allow_direct, const InvDriverCall *calls, int count,
                         InvAutoEntry *entry)
{
  const InvNode *address = address_node, *parent = load_parent, *child, *constant;
  const SdsSourceVariableAnalysisCandidate *variable = 0;
  unsigned int object, home, type, set = 0;
  int k = 0, opcode, offset = 0, location_class;
  entry->parent_care = 0xffff, entry->parent_bits = parent ? parent->flags_08 : 0;
  if ( !record_is(calls, count, k, INV_DRIVER_VARIABLE_ADDRESS, (unsigned int)address) || calls[k].b != 0 )
    return 0;
  entry->opcode = (int)calls[k].c, entry->left = calls[k].d, entry->right = calls[k].e, entry->object = object = calls[k].out;
  if ( !calls[k++].value )
  {
    if ( allow_direct && object && *(const int *)(object + 44) != -1 )
      return k == count && direct_register(address, object);
    return k == count && address->opcode_0a == (unsigned char)entry->opcode && address->left_1c == entry->left && address->unknown_0c == object;
  }
  opcode = (signed char)entry->opcode;
  if ( opcode == 9 )
    variable = (const SdsSourceVariableAnalysisCandidate *)entry->left;
  else if ( opcode == 72 )
  {
    child = (const InvNode *)entry->right, constant = (const InvNode *)entry->left;
    if ( !(child->opcode_0a == 9 && constant->opcode_0a == 8) )
      child = (const InvNode *)entry->left, constant = (const InvNode *)entry->right;
    if ( child->opcode_0a == 9 && constant->opcode_0a == 8 )
      variable = (const SdsSourceVariableAnalysisCandidate *)child->left_1c, offset = (int)constant->left_1c;
  }
  if ( !variable )
    return -1;   /* (bad auto expression: ccm_template_error) */
  type = (unsigned int)&variable->type_header;
  if ( variable->storage_class_14 == 102 )
  {
    if ( !record_is(calls, count, k, INV_DRIVER_LOCAL_DATA, (unsigned int)variable) || calls[k].b != event_index )
      return 0;
    location_class = (signed char)calls[k].c, home = calls[k++].d;
    if ( !location_class )
      return -1;   /* (subvariant not allocated: a trap) */
  }
  else if ( variable->storage_class_14 == 97 || variable->storage_class_14 == 96 )
  {
    location_class = variable->storage_class_14, home = variable->storage_value_04;
    if ( location_class == 96 && !home )
      return -1;   /* (variant not allocated: a trap) */
  }
  else
    return -1;   /* (bad class) */
  if ( location_class == 97 )
  {
    if ( !parent )
      return -1;
    if ( !record_is(calls, count, k, INV_DRIVER_TYPE_CLASS, type) || !record_is(calls, count, k + 1, INV_DRIVER_TYPE_CLASS, (unsigned int)parent) )
      return 0;
    if ( calls[k].value == calls[k + 1].value )
    {
      if ( offset )
        return -1;   /* (bad offset) */
      k += 2;
      if ( parent->opcode_0a != 10 || parent->left_1c != home || parent->unknown_0c != object )
        return 0;
    }
    else
    {
      if ( !record_is(calls, count, k + 2, INV_DRIVER_TYPE_CLASS, type) || !record_is(calls, count, k + 3, INV_DRIVER_TYPE_CLASS, (unsigned int)parent)
           || !record_is(calls, count, k + 4, INV_DRIVER_MAKE_REGISTER, home) || calls[k + 4].b != type
           || !record_is(calls, count, k + 5, INV_DRIVER_CONVERT, calls[k + 4].value) || calls[k + 5].b != (unsigned int)parent )
        return 0;
      k += 6, entry->parent_care = 0, entry->parent_bits = 0;   /* (the load parent the conversion's copy: its flags before free) */
    }
    if ( !record_is(calls, count, k, INV_DRIVER_ACT_HANDLE, event_index) || !record_is(calls, count, k + 1, INV_DRIVER_REWRITE_USE, calls[k].value)
         || calls[k + 1].b != object || calls[k + 1].c != 0 || !calls[k + 1].value )
      return 0;
    return k + 2 == count && *(const unsigned int *)(calls[k + 1].value + 8) == (unsigned int)parent;
  }
  if ( parent )
  {
    if ( !record_is(calls, count, k, INV_DRIVER_SOURCE_LOOKUP, (unsigned int)variable) || calls[k].b != 1 || calls[k].c != 1 )
      return 0;
    if ( calls[k++].value )
    {
      if ( parent->unknown_28 != (unsigned int)variable )
        return 0;
      set |= 2;
    }
  }
  if ( allow_direct && !offset && object && *(const int *)(object + 44) != -1 )
  {
    if ( k != count || !direct_register(address, object) )
      return 0;
  }
  else
  {
    if ( parent )
      set |= (unsigned char)auto_load_flags_auto;
    if ( !record_is(calls, count, k, INV_DRIVER_FRAME_OFF, (unsigned int)(offset + (int)home)) || calls[k].b != type || k + 1 != count )
      return 0;
  }
  if ( parent )
  {
    if ( (parent->flags_08 & set) != set )
      return 0;
    entry->parent_care = 0xffff & ~set, entry->parent_bits = parent->flags_08 & ~set;
  }
  return 1;
}

extern unsigned char opcode_class_flags_repl[98] __asm__("DAT_004bd5a0");
/* (node i or a node below it of `opcode`: 1.  O(nodes)) */
static int names_opcode(const InvTree *t, int i, int opcode)
{
  return i >= 0 && (t->node[i].opcode == opcode || names_opcode(t, t->node[i].left, opcode) || names_opcode(t, t->node[i].right, opcode));
}
/* repl_actions 00404ae0 replaced an opt_freq-cached expression by its temporary's register (the register node keeping the
   expression's type); its inverse puts the value back before the kinds, so a cached address is typed as the address
   written out (the declarations' member or element types: inv_gen_to_tree's symbol reads and sums), as inv_repl_auto
   does on the front tree: a read of a register holding a temporary load's value (the TEMP note), no variable's home, no
   front-end temporary written after it; an assignment's register destination stays.  A register loaded with a frame
   address (`frames`, 16 trees, count 0 none) takes that address as the chain gave it.  The value's leaf marked with its
   register's file (INV_FLAG_TEMP_DATA, INV_FLAG_TEMP_ADDRESS: alloc_expression 00403754's class).  (Moved from the
   core.)  O(nodes) */
void inv_repl_auto_temporaries(InvGenTree *t, int i, int assigned, const InvHomes *h, const InvTree *frames)
{
  InvGenNode *n;
  if ( i < 0 )
    return;
  n = &t->node[i];
  if ( n->opcode == 10 && !assigned && n->value >= 0 && n->value < 16 && !h->reg[n->value] && h->temp[n->value]
       && !(h->reg_temporary[n->value] && h->reg_temporary_stamp[n->value] > h->temp_stamp[n->value])
       && (frames[n->value].count || !names_opcode(&h->temp_value[n->value], h->temp_value[n->value].root, OP_VARIABLE)) )
  {
    /* (a frame address as the code has it, A7 and the frame offset: inv_repl_auto's frame read gives the local) */
    const InvTree *value = frames[n->value].count ? &frames[n->value] : &h->temp_value[n->value];
    InvGenTree v;
    int j, reg = n->value;   /* (n is the leaf's slot, overwritten below) */
    unsigned int classes = n->classes;
    v.count = 0, v.after = -1;
    if ( (v.root = inv_gen_from_tree(value, value->root, &v)) >= 0 && (j = inv_gen_graft(t, &v, v.root)) >= 0 )
    {
      t->node[i] = t->node[j], t->node[i].classes = classes;   /* (the value in the leaf's place and type, as inv_repl_auto
                                                                  retypes it; the copy's own slot left unreferenced) */
      t->node[i].flags |= reg < 8 ? INV_FLAG_TEMP_DATA : INV_FLAG_TEMP_ADDRESS;
    }
    return;
  }
  inv_repl_auto_temporaries(t, n->left, (n->opcode == 51 || (n->opcode >= 0 && n->opcode < 98 && (opcode_class_flags_repl[n->opcode] & 0x44) == 0x44))
                                          && n->left >= 0 && t->node[n->left].opcode == 10, h, frames);
  inv_repl_auto_temporaries(t, n->right, 0, h, frames);
}
