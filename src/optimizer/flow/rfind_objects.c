#include "compiler_abi.h"
#include "compiler_operators.h"
extern int poll_break();
extern int poll_break_counter;
extern int __cdecl sizeof_units(SdsTypeHeader *type_header);
extern unsigned int __cdecl object_owner(SdsExpression *node);
extern int __cdecl type_base_code_scalar(SdsTypeHeader *);
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern int __cdecl note_alias_definition(unsigned int alias_class, SdsExpression *expression_or_null);
extern SdsExpression *__cdecl count_type_class_use(SdsExpression *type_header);
extern void __cdecl note_use_multiplicity(SdsExpression *expression_or_null, void *owner_identity, int);
extern void __cdecl note_use_related(SdsExpression *expression, SdsSourceScopeOwner *owner_or_null, unsigned int mode);
extern void __cdecl note_use_routing_both(SdsExpression *expression_or_null, void *owner_identity, int);
extern void __cdecl note_use_routing(SdsExpression *expression_or_null, void *owner_identity, int);
extern int __cdecl note_alias_read(unsigned int alias_class, SdsExpression *expression);
extern unsigned int char_type_class;
extern int __cdecl note_alias_implicit_definition(unsigned int alias_class, SdsExpression *expression);
extern int __cdecl ccm_template_error(char *Source);
extern char str_rfind_objects_bad_post_pre[];
extern void __cdecl note_use_related_both(SdsExpression *expression_or_null, SdsSourceScopeOwner *owner_identity, int);
extern void *current_use_context;
extern int __cdecl chkalias(int, int);
int __cdecl rfind_objects(SdsExpression *tree_node, int parent_opcode, int grand_opcode, SdsExpression *indirection, int access_opcode, int access_kind);

int __cdecl rfind_objects(SdsExpression *tree_node, int parent_opcode, int grand_opcode, SdsExpression *indirection, int access_opcode, int access_kind)
{
  unsigned int indirection_class;
  unsigned int register_class;
  unsigned int incremented_class;
  unsigned int indirect_class;
  int condition_size;
  int then_size;
  int else_size;
  int indirect_size;
  int left_size;
  int right_size;
  int *class_use;
  unsigned int node_class;
  int operand_class;
  int bare_operands;
  SdsTypeHeader node_copy[6];
  SdsSourceScopeOwner *polymorphic_payload;
  SdsTypeHeader *incremented_operand;
  unsigned int indirect_operand;
  unsigned int operand_owner;
  unsigned int owner_again;
  unsigned int mode;
  SdsSourceScopeOwner *owner_or_null;
  int size_sum;
  int opcode;

  if ( !tree_node )
    return 0;
  if ( (unsigned int)++poll_break_counter >= 0x32 )
    poll_break();
  if ( tree_node->opcode == EXPR_COMMA_KEEP_OPERANDS )
    size_sum = 0;
  else
    size_sum = sizeof_units(&tree_node->type_header);
  opcode = (char)tree_node->opcode;
  owner_or_null = (SdsSourceScopeOwner *)object_owner(tree_node);
  if ( owner_or_null )
  {
    mode = opcode == EXPR_VARIABLE && indirection && parent_opcode != EXPR_INDIRECTION && !type_base_code_scalar(&tree_node->type_header);
    if ( indirection && parent_opcode == EXPR_INDIRECTION && (backend_opcode_class_flags[access_opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0 )
    {
      if ( owner_or_null->memory_alias_class || owner_or_null->membership_index == -1 )
      {
        if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) != 0 )
        {
          owner_again = object_owner(tree_node);
          if ( owner_again )
          {
            if ( !*(unsigned int *)(owner_again + 40) )
            {
              indirection_class = backend_type_class(&indirection->type_header);
              note_alias_definition(indirection_class, indirection);
              if ( access_opcode != EXPR_ASSIGN || access_kind != 4 )
              {
                count_type_class_use(indirection);
                note_use_multiplicity(tree_node, owner_or_null, mode);
              }
            }
          }
        }
      }
      else
      {
        note_use_related(tree_node, owner_or_null, mode);
        if ( access_opcode == EXPR_ASSIGN )
        {
          if ( access_kind != 4 )
          {
            note_use_routing_both(tree_node, owner_or_null, mode);
            note_use_multiplicity(tree_node, owner_or_null, mode);
          }
        }
        else
        {
          note_use_routing(tree_node, owner_or_null, mode);
          note_use_multiplicity(tree_node, owner_or_null, mode);
        }
      }
    }
    else if ( indirection )
    {
      if ( owner_or_null->membership_index == -1 )
        count_type_class_use(indirection);
      else
        note_use_routing(tree_node, owner_or_null, mode);
    }
    note_use_multiplicity(tree_node, owner_or_null, mode);
  }
  else if ( opcode == EXPR_REGISTER )
  {
    count_type_class_use(tree_node);
    if ( (backend_opcode_class_flags[parent_opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0 )
    {
      register_class = backend_type_class(&tree_node->type_header);
      note_alias_definition(register_class, tree_node);
    }
  }
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_CALL) != 0 )
  {
    note_alias_read(char_type_class, tree_node);
    note_alias_implicit_definition(char_type_class, tree_node);
  }
  if ( opcode == EXPR_INDIRECTION )
  {
    if ( (tree_node->flags & 0x30) != 0 )
    {
      incremented_operand = (SdsTypeHeader *)tree_node->value_or_left;
      polymorphic_payload = (SdsSourceScopeOwner *)incremented_operand[3].derivation_table[1].polymorphic_payload;
      if ( !polymorphic_payload )
        ccm_template_error(str_rfind_objects_bad_post_pre);
      if ( polymorphic_payload->membership_index == -1 )
      {
        incremented_class = backend_type_class(incremented_operand);
        note_alias_definition(incremented_class, (SdsExpression *)incremented_operand);
      }
      else
      {
        note_use_related_both((SdsExpression *)incremented_operand, polymorphic_payload, 0);
        note_use_multiplicity((SdsExpression *)incremented_operand, polymorphic_payload, 0);
      }
    }
    indirect_operand = tree_node->value_or_left;
    if ( (backend_opcode_class_flags[*(char *)(indirect_operand + 10)] & EXPR_CLASS_LEAF) == 0
      || (operand_owner = object_owner((SdsExpression *)indirect_operand)) == 0
      || *(unsigned int *)(operand_owner + 40) )
    {
      count_type_class_use(tree_node);
      if ( (backend_opcode_class_flags[parent_opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0 )
      {
        indirect_class = backend_type_class(&tree_node->type_header);
        note_alias_definition(indirect_class, tree_node);
      }
    }
  }
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) == 0 )
  {
    ccm_copy_bytes_forward(node_copy, tree_node, sizeof(node_copy));
    if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
    {
      condition_size = rfind_objects((SdsExpression *)node_copy[3].derivation_table, opcode, parent_opcode, 0, 0, 0);
      size_sum += condition_size;
      then_size = rfind_objects(*(SdsExpression **)&node_copy[4].kind_qualifiers, opcode, parent_opcode, indirection, access_opcode, access_kind);
      size_sum += then_size;
      else_size = rfind_objects((SdsExpression *)node_copy[4].derivation_table, opcode, parent_opcode, indirection, access_opcode, access_kind);
      size_sum += else_size;
    }
    else
    {
      bare_operands = (backend_opcode_class_flags[opcode] & EXPR_CLASS_DIRECT_EFFECT) != 0 || opcode == EXPR_PUSH_ARGUMENT || opcode == EXPR_COMMA || opcode == EXPR_COMMA_KEEP_OPERANDS;
      if ( opcode == EXPR_INDIRECTION )
      {
        indirect_size = rfind_objects((SdsExpression *)node_copy[3].derivation_table, 19, parent_opcode, tree_node, parent_opcode, grand_opcode);
        size_sum += indirect_size;
      }
      else
      {
        if ( bare_operands )
          left_size = rfind_objects((SdsExpression *)node_copy[3].derivation_table, opcode, parent_opcode, 0, 0, 0);
        else
          left_size = rfind_objects((SdsExpression *)node_copy[3].derivation_table, opcode, parent_opcode, indirection, access_opcode, access_kind);
        size_sum += left_size;
        if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) == 0 )
        {
          if ( bare_operands )
            right_size = rfind_objects(*(SdsExpression **)&node_copy[4].kind_qualifiers, 0, 0, 0, 0, 0);
          else
            right_size = rfind_objects(*(SdsExpression **)&node_copy[4].kind_qualifiers, opcode, parent_opcode, indirection, access_opcode, access_kind);
          size_sum += right_size;
        }
        if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0 )
        {
          node_class = backend_type_class(node_copy);
          operand_class = backend_type_class((SdsTypeHeader *)node_copy[3].derivation_table);
          if ( operand_class != node_class )
          {
            for ( class_use = *((int **)current_use_context + 7); class_use && !class_use[3]; class_use = (int *)*class_use )
              ;
            if ( class_use && *((unsigned char *)class_use + 38) )
            {
              if ( chkalias(operand_class, class_use[3]) )
                note_alias_definition(node_class, tree_node);
            }
          }
        }
      }
    }
  }
  return size_sum;
}
