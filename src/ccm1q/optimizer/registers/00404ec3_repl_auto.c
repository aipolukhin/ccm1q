/* 00404ec3 repl_auto (BINARY_TAG: its errors "repl_auto - bad class", "repl_auto - variant not allocated", "repl_freq - bad auto exp": a variable's address or read replaced by its register or frame address) */
/* IDA 00404ec3. The error path prints the first word of the statement handle as a line number. The load-node
 * variant at +0x28 retains the nominal variable when the load is materialized. */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_repl_freq_bad_auto_exp[] __asm__("s_repl_freq_-_bad_auto_exp_004a153c");
extern void __cdecl get_local_data(SdsSourceVariableAnalysisCandidate *source_analysis, unsigned int event_index, signed __int8 *location_class, unsigned int *location_value) __asm__("FUN_0047b8af");
extern SdsEventHandleRecordCandidate *__cdecl get_act_handle(unsigned int event_index) __asm__("FUN_00449627");
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char str_action_index_lineno_na[] __asm__("s_action_index=%ld,_lineno=%ld,_na_004a1558");
extern char __cdecl report_internal_error_with_two_texts(const char *format, const char *first, const char *second) __asm__("FUN_0048f2d0");
extern char str_repl_auto_subvariant_not_alloc[] __asm__("s_repl_auto_-_subvariant_not_alloc_004a157c");
extern char str_action_index_name[] __asm__("s_action_index=%ld,_name=_004a15a8");
extern char str_repl_auto_variant_not_allocate[] __asm__("s_repl_auto_-_variant_not_allocate_004a15c0");
extern char str_repl_auto_bad_class[] __asm__("s_repl_auto_-_bad_class_004a15e8");
extern char str_repl_freq_bad_ent[] __asm__("s_repl_freq_-_bad_ent_004a1600");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern char str_repl_freq_bad_offset[] __asm__("s_repl_freq_-_bad_offset_004a1634");
extern int __cdecl class_size_bytes(unsigned int type_class) __asm__("FUN_004863f0");
extern int register_part_layout[] __asm__("DAT_004abc98");
extern char str_repl_auto_bad_optimization[] __asm__("s_repl_auto_-_bad_optimization_004a1614");
extern int __cdecl make_register_node(int, _DWORD *) __asm__("FUN_00455541");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern void __cdecl copy_words48(ccm1q_node_candidate *destination, const ccm1q_node_candidate *source) __asm__("FUN_004291a0");
extern SdsSourceRewriteUseCandidate *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing) __asm__("FUN_00461805");
extern char str_bad_objref_list[] __asm__("s_bad_objref_list_004a164c");
extern int __cdecl ccm_source_lookup(SdsSourceVariableAnalysisCandidate *source_variable, int require_register_lookup, int force_policy) __asm__("FUN_004045d8");
extern char auto_load_flags __asm__("DAT_004b48a4");
extern int __cdecl frame_off(int, int) __asm__("FUN_00455426");
extern int __cdecl is_variable_address(int, _DWORD *) __asm__("FUN_0043d689");
void __cdecl repl_auto(unsigned int event_index, SdsNodeCandidate *load_parent, SdsNodeCandidate *address_node, int allow_direct) __asm__("FUN_00404ec3");

void __cdecl repl_auto(
        unsigned int event_index,
        SdsNodeCandidate *load_parent,
        SdsNodeCandidate *address_node,
        int allow_direct)
{
  int variable_type_class; // ebx
  unsigned int variable_class; // eax
  unsigned int read_class; // eax
  SdsEventHandleRecordCandidate *event_handle; // eax
  void *address_owner; // [esp-8h] [ebp-11Ch]
  unsigned int direct_object; // [esp+28h] [ebp-ECh]
  int read_class_size; // [esp+2Ch] [ebp-E8h]
  char part_layout; // [esp+30h] [ebp-E4h]
  int variable_class_size; // [esp+34h] [ebp-E0h]
  SdsSourceRewriteUseCandidate *object_reference; // [esp+3Ch] [ebp-D8h]
  char name_message[80]; // [esp+40h] [ebp-D4h] BYREF
  SdsEventHandleRecordCandidate *statement_handle; // [esp+90h] [ebp-84h]
  char index_message[80]; // [esp+94h] [ebp-80h] BYREF
  SdsNodeCandidate *direct_node; // [esp+E4h] [ebp-30h]
  unsigned int node_object; // [esp+E8h] [ebp-2Ch]
  SdsNodeCandidate *direct_candidate; // [esp+ECh] [ebp-28h]
  char location_class[4]; // [esp+F0h] [ebp-24h] BYREF
  int address_offset; // [esp+F4h] [ebp-20h]
  SdsNodeCandidate *register_node; // [esp+F8h] [ebp-1Ch]
  SdsSourceVariableAnalysisCandidate *variable; // [esp+FCh] [ebp-18h]
  int opcode; // [esp+100h] [ebp-14h]
  unsigned int value_or_left_1c; // [esp+104h] [ebp-10h]
  SdsNodeCandidate *node; // [esp+108h] [ebp-Ch]
  SdsSourceVariableAnalysisCandidate *source_variable; // [esp+10Ch] [ebp-8h]
  unsigned int location_value; // [esp+110h] [ebp-4h] BYREF

  if ( is_variable_address((int)address_node, nullptr) )
  {
    source_variable = nullptr;
    opcode = (char)address_node->opcode;
    if ( opcode == 9 )
    {
      source_variable = (SdsSourceVariableAnalysisCandidate *)address_node->value_or_left_1c;
      address_offset = 0;
    }
    else if ( opcode == 72 )
    {
      if ( (node = (SdsNodeCandidate *)address_node->value_hi_or_right_20, node->opcode == 9)
        && (value_or_left_1c = address_node->value_or_left_1c, *(_BYTE *)(value_or_left_1c + 10) == 8)
        || (node = (SdsNodeCandidate *)address_node->value_or_left_1c, node->opcode == 9)
        && (value_or_left_1c = address_node->value_hi_or_right_20, *(_BYTE *)(value_or_left_1c + 10) == 8) )
      {
        source_variable = (SdsSourceVariableAnalysisCandidate *)node->value_or_left_1c;
        address_offset = *(_DWORD *)(value_or_left_1c + 28);
      }
    }
    if ( !source_variable )
      ccm_template_error(str_repl_freq_bad_auto_exp);
    variable = source_variable;
    if ( source_variable->storage_class_14 == 102 )
    {
      get_local_data(source_variable, event_index, location_class, &location_value);
      if ( !location_class[0] )
      {
        statement_handle = get_act_handle(event_index);
        lib_sprintf(index_message, str_action_index_lineno_na, event_index, *(_DWORD *)statement_handle->unknown_00);
        report_internal_error_with_two_texts(str_repl_auto_subvariant_not_alloc, index_message, (const char *)source_variable->name_prefix_30);
      }
    }
    else if ( variable->storage_class_14 == 97 )
    {
      location_class[0] = 97;
      location_value = variable->storage_value_04;
    }
    else if ( variable->storage_class_14 == 96 )
    {
      location_class[0] = 96;
      location_value = variable->storage_value_04;
      if ( !location_value )
      {
        lib_sprintf(name_message, str_action_index_name, event_index);
        report_internal_error_with_two_texts(str_repl_auto_variant_not_allocate, name_message, (const char *)source_variable->name_prefix_30);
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
        load_parent->opcode = 10;
        register_node->value_or_left_1c = location_value;
        register_node->rewrite_owner_0c = address_node->rewrite_owner_0c;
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
        node = (SdsNodeCandidate *)make_register_node(location_value, &variable->type_header.kind_qualifiers);
        node = backend_convert_expression_type(node, &load_parent->type_header);
        copy_words48((ccm1q_node_candidate *)load_parent, (const ccm1q_node_candidate *)node);
      }
      address_owner = (void *)address_node->rewrite_owner_0c;
      event_handle = get_act_handle(event_index);
      object_reference = find_rewrite_use(event_handle, address_owner, 0);
      if ( !object_reference )
        ccm_template_error(str_bad_objref_list);
      object_reference->phase_data_08 = (unsigned int)load_parent;
    }
    else
    {
      if ( load_parent && ccm_source_lookup(source_variable, 1, 1) )
      {
        load_parent->flags_candidate |= 2u;
        load_parent->unknown_28 = (unsigned int)source_variable;
      }
      if ( !allow_direct || address_offset || (direct_object = address_node->rewrite_owner_0c) == 0 || *(_DWORD *)(direct_object + 44) == -1 )
      {
        if ( load_parent )
          load_parent->flags_candidate |= auto_load_flags;
        node = (SdsNodeCandidate *)frame_off(address_offset + location_value, (int)&variable->type_header);
        copy_words48((ccm1q_node_candidate *)address_node, (const ccm1q_node_candidate *)node);
      }
      else
      {
        address_node->opcode = 10;
        address_node->value_or_left_1c = *(_DWORD *)(direct_object + 44);
        address_node->rewrite_owner_0c = 0;
      }
    }
  }
  else if ( allow_direct )
  {
    direct_candidate = address_node;
    if ( address_node->rewrite_owner_0c )
    {
      node_object = direct_candidate->rewrite_owner_0c;
      if ( *(_DWORD *)(node_object + 44) != -1 )
      {
        direct_node = address_node;
        address_node->opcode = 10;
        direct_node->value_or_left_1c = *(_DWORD *)(node_object + 44);
        direct_node->rewrite_owner_0c = 0;
      }
    }
  }
}
