/* The kinds the front end's node builders give a node, before a conversion retypes it
   (the inverse of a retyping, LABEL_139 of backend_convert_expression_type, needs them:
   the retyped node keeps only the target's kind), from the builders' code:

     make_variable_node (004555cf) and make_symbol_node (004554f0): a pointer to the
       entry's type (+0x18; make_pointer_type 00486adc);
     decay_operand (004899a0) of an array: that pointer, two base_steps, a pointer again;
     make_indirection (0048b806): base_step of the address's kind (an array read decays
       to its address node, not a read);
     ccm1q_construct_72's pointer branch: the int ADD retyped to the decayed pointer, the
       pointer the child the address conversion marked (flag 4).

   make_pointer_type writes the inline form (index -4, the source's table) unless the
   source has derivations (or is a struct/union) at a nonzero index: then it allocates a
   fresh table, whose address is not known here; those kinds are not given. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl derivation_entry_count(const InvType *type) __asm__("FUN_00487afe");
extern void __cdecl ccm_header_base_step(const InvType *source, InvType *destination) __asm__("FUN_00486a80");
extern int __cdecl type_base_code(const InvType *type) __asm__("FUN_0048593d");

/* make_pointer_type in its inline form (0: it would allocate a fresh table) */
int inv_make_variable_node_pointer_to(const InvType *source, InvType *destination)
{
  if ( (source->derivation_count || derivation_entry_count(source)) && source->derivation_index )
    return 0;
  destination->kind_qualifiers = source->kind_qualifiers;
  destination->derivation_count = source->derivation_count + 1;
  destination->derivation_index = -4;
  destination->derivation_table = source->derivation_table;
  return 1;
}

/* whether p is make_pointer_type of source: the inline form, or the fresh table its
   if-branch fills (entry 0 a pointer {4, 0}; then the source's inline derivation, if any,
   and the source's own entries) */
int inv_make_variable_node_is_pointer_to(const InvType *p, const InvType *source)
{
  InvType inline_form;
  int entries = derivation_entry_count(source), first, i;
  const int *dest, *from;
  if ( inv_make_variable_node_pointer_to(source, &inline_form) )
    return inv_inst_type_kind(&inline_form) == inv_inst_type_kind(p);
  if ( p->kind_qualifiers != source->kind_qualifiers || p->derivation_count != source->derivation_count + 1 || p->derivation_index
       || !p->derivation_table )
    return 0;
  dest = (const int *)p->derivation_table;
  if ( !inv_decay_operand_readable(dest, 8 * (entries + 2)) || dest[0] != 4 || dest[1] )
    return 0;
  first = 1;
  if ( source->derivation_count && source->derivation_index < 0 )
  {
    if ( dest[2] != -source->derivation_index || dest[3] )
      return 0;
    first = 2;
    from = (const int *)source->derivation_table;
  }
  else
    from = (const int *)source->derivation_table + 2 * source->derivation_index;
  if ( entries && (!from || !inv_decay_operand_readable(from, 8 * entries)) )
    return 0;
  for ( i = 0; i < 2 * entries; ++i )
    if ( dest[2 * first + i] != from[i] )
      return 0;
  return 1;
}

static int add_kind(int *out, int n, int max, int kind)
{
  int k;
  if ( kind < 0 )
    return n;
  for ( k = 0; k < n; ++k )
    if ( out[k] == kind )
      return n;
  if ( n < max )
    out[n++] = kind;
  return n;
}

/* decay_operand's kind for an operand of kind p whose target is an array; -1 if not */
static int decayed_kind(int p)
{
  const InvType *pointer = inv_inst_kind_type(p);
  InvType array, element, d;
  if ( type_base_code(pointer) != 256 )
    return -1;
  ccm_header_base_step(pointer, &array);
  if ( type_base_code(&array) != 768 )
    return -1;
  ccm_header_base_step(&array, &element);
  return inv_make_variable_node_pointer_to(&element, &d) ? inv_inst_type_kind(&d) : -1;
}

int inv_make_variable_node_natural_kinds(const InvTree *t, int i, int *out, int max)
{
  const InvTreeNode *n = &t->node[i];
  int count = 0;
  if ( (n->opcode == OP_VARIABLE || n->opcode == OP_SYMBOL || n->opcode == OP_SYMBOL_PCREL) && n->value )
  {
    InvType p;
    if ( inv_make_variable_node_pointer_to((const InvType *)(n->value + 24), &p) )
    {
      int kind = inv_inst_type_kind(&p);
      count = add_kind(out, count, max, kind);
      if ( kind >= 0 )
        count = add_kind(out, count, max, decayed_kind(kind));
    }
  }
  else if ( n->opcode == OP_INDIRECT && n->left >= 0 && inv_inst_kind_type(t->node[n->left].kind)->derivation_count )
  {
    InvType v;
    ccm_header_base_step(inv_inst_kind_type(t->node[n->left].kind), &v);
    count = add_kind(out, count, max, inv_inst_type_kind(&v));
  }
  else if ( n->opcode == OP_ADD && n->left >= 0 && n->right >= 0 )
  {
    /* pointer arithmetic: the marked child's kinds, decayed */
    int c = (t->node[n->left].flags & 4) ? n->left : (t->node[n->right].flags & 4) ? n->right : -1, kinds[8], m, k;
    if ( c >= 0 )
    {
      m = inv_make_variable_node_natural_kinds(t, c, kinds, 8);
      for ( k = 0; k < m; ++k )
      {
        int d = decayed_kind(kinds[k]);
        count = add_kind(out, count, max, d >= 0 ? d : kinds[k]);
      }
    }
  }
  return count;
}

/* (the layered inversion) inv_make_variable_node, from make_variable_node's code
   (004555cf): a node allocated, opcode 9, its type the pointer to the symbol entry's type
   (+0x18), the entry in +0x1c, +0x20 0.  So the entry; its type by inv_make_pointer_type. */
int inv_make_variable_node(const InvNode *node, unsigned int *entry, InvPointerTypeSource *source)
{
  if ( node->opcode_0a != 9 || node->right_20 )
    return 0;
  *entry = node->left_1c;
  return inv_make_pointer_type(&node->type, source);
}
