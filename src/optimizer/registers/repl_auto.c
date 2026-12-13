/* The error path prints the first word of the statement handle as a line number. The load-node
 * variant at +0x28 retains the nominal variable when the load is materialized. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_repl_freq_bad_auto_exp[];
extern void __cdecl get_local_data(SdsSourceVariableAnalysis *source_analysis, unsigned int event_index, signed char *location_class, unsigned int *location_value);
extern SdsEventHandleRecord *__cdecl get_act_handle(unsigned int event_index);
extern int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char str_action_index_lineno_na[];
extern char __cdecl report_internal_error_with_two_texts(const char *format, const char *first, const char *second);
extern char str_repl_auto_subvariant_not_alloc[];
extern char str_action_index_name[];
extern char str_repl_auto_variant_not_allocate[];
extern char str_repl_auto_bad_class[];
extern char str_repl_freq_bad_ent[];
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern char str_repl_freq_bad_offset[];
extern int __cdecl class_size_bytes(unsigned int type_class);
extern int register_part_layout[];
extern char str_repl_auto_bad_optimization[];
extern int __cdecl make_register_node(int, unsigned int *);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern void __cdecl copy_words48(ccm1q_expression_view *destination, const ccm1q_expression_view *source);
extern SdsSourceRewriteUse *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing);
extern char str_bad_objref_list[];
extern int __cdecl ccm_source_lookup(SdsSourceVariableAnalysis *source_variable, int require_register_lookup, int force_policy);
extern char auto_load_flags;
extern int __cdecl frame_off(int, int);
extern int __cdecl is_variable_address(int, unsigned int *);
void __cdecl repl_auto(unsigned int event_index, SdsExpression *load_parent, SdsExpression *address_node, int allow_direct);

void __cdecl repl_auto(
        unsigned int event_index,
        SdsExpression *load_parent,
        SdsExpression *address_node,
        int allow_direct)
{
  int variable_type_class;
  unsigned int variable_class;
  unsigned int read_class;
  SdsEventHandleRecord *event_handle;
  void *address_owner;
  unsigned int direct_object;
  int read_class_size;
  char part_layout;
  int variable_class_size;
  SdsSourceRewriteUse *object_reference;
  char name_message[80];
  SdsEventHandleRecord *statement_handle;
  char index_message[80];
  SdsExpression *direct_node;
  unsigned int node_object;
  SdsExpression *direct_candidate;
  char location_class[4];
  int address_offset;
  SdsExpression *register_node;
  SdsSourceVariableAnalysis *variable;
  int opcode;
  unsigned int value_or_left;
  SdsExpression *node;
  SdsSourceVariableAnalysis *source_variable;
  unsigned int location_value;

  if ( is_variable_address((int)address_node, 0) )
  {
    source_variable = 0;
    opcode = (char)address_node->opcode;
    if ( opcode == EXPR_VARIABLE )
    {
      source_variable = (SdsSourceVariableAnalysis *)address_node->value_or_left;
      address_offset = 0;
    }
    else if ( opcode == EXPR_ADD )
    {
      if ( (node = (SdsExpression *)address_node->high_word_or_right, node->opcode == EXPR_VARIABLE)
        && (value_or_left = address_node->value_or_left, *(unsigned char *)(value_or_left + 10) == 8)
        || (node = (SdsExpression *)address_node->value_or_left, node->opcode == EXPR_VARIABLE)
        && (value_or_left = address_node->high_word_or_right, *(unsigned char *)(value_or_left + 10) == 8) )
      {
        source_variable = (SdsSourceVariableAnalysis *)node->value_or_left;
        address_offset = *(unsigned int *)(value_or_left + 28);
      }
    }
    if ( !source_variable )
      ccm_template_error(str_repl_freq_bad_auto_exp);
    variable = source_variable;
    if ( source_variable->storage_class == 102 )
    {
      get_local_data(source_variable, event_index, location_class, &location_value);
      if ( !location_class[0] )
      {
        statement_handle = get_act_handle(event_index);
        lib_sprintf(index_message, str_action_index_lineno_na, event_index, statement_handle->diagnostic_position);
        report_internal_error_with_two_texts(str_repl_auto_subvariant_not_alloc, index_message, (const char *)source_variable->name);
      }
    }
    else if ( variable->storage_class == 97 )
    {
      location_class[0] = 97;
      location_value = variable->storage_value;
    }
    else if ( variable->storage_class == 96 )
    {
      location_class[0] = 96;
      location_value = variable->storage_value;
      if ( !location_value )
      {
        lib_sprintf(name_message, str_action_index_name, event_index);
        report_internal_error_with_two_texts(str_repl_auto_variant_not_allocate, name_message, (const char *)source_variable->name);
      }
    }
    else
    {
      ccm_template_error(str_repl_auto_bad_class);
    }
    variable = source_variable;
    if ( location_class[0] == 97 )
    {
      if ( !load_parent )
        ccm_template_error(str_repl_freq_bad_ent);
      variable_type_class = backend_type_class(&variable->type_header);
      if ( variable_type_class == backend_type_class(&load_parent->type_header) )
      {
        if ( address_offset )
          ccm_template_error(str_repl_freq_bad_offset);
        register_node = load_parent;
        load_parent->opcode = EXPR_REGISTER;
        register_node->value_or_left = location_value;
        register_node->rewrite_owner = address_node->rewrite_owner;
      }
      else
      {
        variable_class = backend_type_class(&variable->type_header);
        variable_class_size = class_size_bytes(variable_class);
        read_class = backend_type_class(&load_parent->type_header);
        read_class_size = class_size_bytes(read_class);
        part_layout = register_part_layout[variable_class_size] & 0xF;
        if ( !part_layout && address_offset || part_layout && address_offset + read_class_size != variable_class_size )
          ccm_template_error(str_repl_auto_bad_optimization);
        node = (SdsExpression *)make_register_node(location_value, &variable->type_header.kind_qualifiers);
        node = backend_convert_expression_type(node, &load_parent->type_header);
        copy_words48((ccm1q_expression_view *)load_parent, (const ccm1q_expression_view *)node);
      }
      address_owner = (void *)address_node->rewrite_owner;
      event_handle = get_act_handle(event_index);
      object_reference = find_rewrite_use(event_handle, address_owner, 0);
      if ( !object_reference )
        ccm_template_error(str_bad_objref_list);
      object_reference->phase_data = (unsigned int)load_parent;
    }
    else
    {
      if ( load_parent && ccm_source_lookup(source_variable, 1, 1) )
      {
        load_parent->flags |= 2u;
        load_parent->loaded_variable = source_variable;
      }
      if ( !allow_direct || address_offset || (direct_object = address_node->rewrite_owner) == 0 || *(unsigned int *)(direct_object + 44) == -1 )
      {
        if ( load_parent )
          load_parent->flags |= auto_load_flags;
        node = (SdsExpression *)frame_off(address_offset + location_value, (int)&variable->type_header);
        copy_words48((ccm1q_expression_view *)address_node, (const ccm1q_expression_view *)node);
      }
      else
      {
        address_node->opcode = EXPR_REGISTER;
        address_node->value_or_left = *(unsigned int *)(direct_object + 44);
        address_node->rewrite_owner = 0;
      }
    }
  }
  else if ( allow_direct )
  {
    direct_candidate = address_node;
    if ( address_node->rewrite_owner )
    {
      node_object = direct_candidate->rewrite_owner;
      if ( *(unsigned int *)(node_object + 44) != -1 )
      {
        direct_node = address_node;
        address_node->opcode = EXPR_REGISTER;
        direct_node->value_or_left = *(unsigned int *)(node_object + 44);
        direct_node->rewrite_owner = 0;
      }
    }
  }
}
