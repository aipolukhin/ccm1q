#include "compiler_abi.h"
#include "compiler_operators.h"
#include "register_reuse.h"

extern SdsReuseEntry *reuse_entries;
extern char crunching_stack_pop;
extern char reuse_address_nodes;
extern int compare_saw_volatile;
int claim_reused_register(int claimed_node, short register_id, int keep_registers);
extern unsigned int register_masks[24];
extern int registers_taken;
extern unsigned int ccm_busy_register_mask;
int ccm_same_expression(int left, int right);
int tree_uses_register_mask(int tree, int register_id);
extern SdsTypeHeader *codegen_expression_root;
SdsExpression *backend_copy_expression_node(const void *tree);
void claim_reused_registers_in_tree(unsigned int tree, int skip_search, int parent_opcode, int operand_in_place);

static const SdsReuseEntry *find_cached_expression(SdsExpression *tree)
{
  for ( const SdsReuseEntry *entry = reuse_entries; entry; entry = entry->next )
  {
    compare_saw_volatile = 0;
    if ( !(register_masks[entry->register_id] & ccm_busy_register_mask)
      && ccm_same_expression((int)tree, (int)entry->expression) && !compare_saw_volatile
      && !tree_uses_register_mask((int)codegen_expression_root, entry->register_id) )
      return entry;
  }
  return 0;
}

static int cached_register(SdsExpression *tree, const SdsReuseEntry *entry, enum SdsReuseLookupMode mode)
{
  if ( mode == SDS_REUSE_USE_REGISTER )
    claim_reused_register((int)tree, entry->register_id, 0);
  if ( mode == SDS_REUSE_FIND_FREE_REGISTER && (register_masks[entry->register_id] & registers_taken) )
    return -1;
  return entry->register_id;
}

int find_reused_register(SdsExpression *tree, int skip_search, enum SdsReuseLookupMode mode,
                         int context_opcode, int operand_in_place)
{
  if ( !reuse_entries || (context_opcode == EXPR_CALL_WITH_RESULT_ADDRESS && operand_in_place) )
    return -1;

  unsigned char opcode = tree->opcode;
  switch ( opcode )
  {
    case EXPR_CONSTANT:
      if ( !(tree->flags & EXPR_STACK_OFFSET) && context_opcode != EXPR_PUSH_ARGUMENT
        && (context_opcode == EXPR_INCREMENT_IN_PLACE || context_opcode == EXPR_DECREMENT_IN_PLACE
          || crunching_stack_pop || ((context_opcode == EXPR_BIT_FIELD_EXTRACT || context_opcode == EXPR_BIT_FIELD_TEST)
            && !operand_in_place)) )
        return -1;
      break;
    case EXPR_REGISTER:
      return -1;
    case EXPR_SYMBOL:
    case EXPR_PC_RELATIVE_SYMBOL:
      if ( !reuse_address_nodes )
        return -1;
      break;
    default:
      break;
  }

  if ( !skip_search )
  {
    const SdsReuseEntry *entry = find_cached_expression(tree);
    if ( entry )
      return cached_register(tree, entry, mode);
    if ( opcode == EXPR_INDIRECTION )
    {
      const SdsExpression *address = (const SdsExpression *)tree->value_or_left;
      if ( address->opcode == EXPR_REGISTER )
      {
        SdsTypeHeader base_type = address->type_header;
        int base_register = address->value_or_left;
        for ( const SdsReuseEntry *base = reuse_entries; base; base = base->next )
        {
          if ( base->register_id == base_register )
          {
            SdsExpression *base_copy = backend_copy_expression_node(base->expression);
            base_copy->type_header = base_type;
            SdsExpression *rebased = backend_copy_expression_node(tree);
            rebased->value_or_left = (unsigned int)base_copy;
            entry = find_cached_expression(rebased);
            if ( entry )
              return cached_register(tree, entry, mode);
          }
        }
      }
    }
  }
  if ( mode == SDS_REUSE_USE_REGISTER && opcode == EXPR_INDIRECTION
    && (tree->flags & (EXPR_STACK_OFFSET | 1)) == 0 )
    claim_reused_registers_in_tree(tree->value_or_left, 0, tree->opcode, 1);
  return -1;
}
