/* Find a register reuse entry and compare integer constants under the slot's byte,
 * halfword or word mask. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern SdsReuseEntry *reuse_entries;
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type);
extern int __cdecl backend_type_class(SdsTypeHeader *type);
extern int __cdecl class_size_bytes(unsigned int type_class);
int __cdecl ccm_slot_type_matches(int register_id, SdsExpression *slot_expression);

int __cdecl ccm_slot_type_matches(int register_id, SdsExpression *slot_expression)
{
  SdsReuseEntry *entry = reuse_entries;
  while ( entry && entry->register_id != register_id )
    entry = entry->next;
  if ( !entry )
    return 0;

  SdsExpression *cached = entry->expression;
  if ( cached->opcode != EXPR_CONSTANT || (cached->flags & 8)
       || !ccm_header_is_integer(&cached->type_header) )
    return 0;

  int slot_width = class_size_bytes(backend_type_class(&slot_expression->type_header));
  if ( class_size_bytes(backend_type_class(&cached->type_header)) < slot_width )
    return 0;

  /* Rule expansion (backend_expand_rule_template) passes a constant with the matched node's type.
     The selector-9 rules admit only classes of width 1, 2 or 4 (class_size_bytes). */
  unsigned int mask;
  switch ( slot_width )
  {
    case 1:
      mask = 0xffu;
      break;
    case 2:
      mask = 0xffffu;
      break;
    case 4:
      mask = 0xffffffffu;
      break;
    default:
      __builtin_unreachable();
  }
  return (cached->value_or_left & mask) == (slot_expression->value_or_left & mask);
}
