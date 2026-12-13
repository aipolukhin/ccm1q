#include "compiler_abi.h"
#include "options_file.h"
#include "ir_data_actions.h"
#include "compiler_operators.h"
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern SdsExpression **__cdecl node_allocate(SdsExpression **output);
extern int parse_initializer_element(void);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *__cdecl cxx_initialize_reference(SdsTypeHeader *, SdsExpression *, int);
extern unsigned int __cdecl cxx_reference_to_pointer_type(SdsTypeHeader *, SdsTypeHeader *);
extern unsigned char *__cdecl decay_operand(unsigned char *);
extern int __cdecl derivation_has_kind8(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl convert_for_assignment(SdsTypeHeader *first_type, SdsExpression *node, int);
extern int __cdecl type_base_code(unsigned char *);
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern int __cdecl cxx_record_const_value(SdsTypeHeader *, unsigned int);
extern unsigned int __cdecl add_data_float(int, SdsDerivationEntry **, unsigned int);
extern int initializer_space_kind;
extern int __cdecl derivation_has_kind16(SdsTypeHeader *type_header);
extern SdsAction *__cdecl add_data_int(unsigned int, unsigned int, unsigned int);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_invalid_type_for_initialization[];
extern void *__cdecl cxx_emit_member_pointer_initializer(SdsExpression *value, SdsTypeHeader *type_header);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char scalar_initializer_label_prefix[];
extern unsigned char *__cdecl ccm_symbol_text(int);
extern char *__cdecl lib_strcat(char *Destination, const char *Source);
extern char scalar_initializer_offset_sign[];
extern char *__cdecl lib_strchr(const char *Str, int Val);
extern char *__cdecl format_number(char *Destination, unsigned int, int);
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern int __cdecl report_message_0x12(char *Source);
extern char str_cannot_compute_initializer_at_co[];
extern char third_frame_used;
extern char second_frame_used;
extern int third_frame_register;
extern int second_frame_register;
extern char str_invalid_static_initializer[];
extern int __cdecl vfree(char *, unsigned int);
extern void *node_pool;
extern int initializer_aggregate;
extern int __cdecl check_const_assignments(int);
extern void __cdecl cxx_queue_static_initialization(SdsTypeHeader *, SdsExpression *);
extern unsigned int __cdecl add_data_pad(int, unsigned int);
void __cdecl initialize_scalar(SdsTypeHeader *declared_type);

void __cdecl initialize_scalar(SdsTypeHeader *declared_type)
{
  const char *symbol_text;
  char *text_end;
  int type_class;
  unsigned int offset_word;
  int base_case;
  unsigned int size_bytes;
  SdsDerivationEntry *frame_operand;
  SdsExpression *node_mark;
  SdsExpression *value_node;
  SdsTypeHeader type_header;
  SdsTypeHeader *value_header;
  char address_text[288];

  size_bytes = backend_type_size_bytes(declared_type);
  node_allocate(&node_mark);
  value_node = (SdsExpression *)parse_initializer_element();
  copy_words8(&type_header, declared_type);
  if ( derivation_has_kind8(declared_type) )
  {
    value_node = (SdsExpression *)cxx_initialize_reference(declared_type, value_node, -1);
    cxx_reference_to_pointer_type(&type_header, &type_header);
  }
  else
  {
    value_node = (SdsExpression *)decay_operand(value_node);
  }
  value_node = convert_for_assignment(&type_header, value_node, 0);
  if ( !value_node )
    goto release_initializer_nodes;
  value_header = &value_node->type_header;
  if ( value_node->opcode == EXPR_CONSTANT && (*(unsigned short *)&value_header[1].kind_qualifiers & 8) == 0 )
  {
    base_case = type_base_code(&type_header) - 2;
    switch ( base_case )
    {
      case 0:
      case 1:
      case 2:
      case 3:
      case 7:
        if ( !compiler_options.dialect
          || !ccm_qualifier_test(&type_header, 0x40u, 1u)
          || !cxx_record_const_value(&type_header, (unsigned int)value_header[3].derivation_table) )
        {
          goto emit_integral_initializer;
        }
        break;
      case 4:
      case 5:
      case 6:
        add_data_float(initializer_space_kind, &value_header[3].derivation_table, size_bytes);
        break;
      case 254:
emit_integral_initializer:
        if ( derivation_has_kind16(&type_header) )
          goto emit_member_pointer_initializer;
        add_data_int(initializer_space_kind, (unsigned int)value_header[3].derivation_table, size_bytes);
        break;
      default:
        ccm_raw_template_message(str_invalid_type_for_initialization);
        break;
    }
    goto release_initializer_nodes;
  }
  if ( CCM1Q_LOW_U8(value_header[1].derivation_index) == 12 )
  {
emit_zero_initializer:
    if ( derivation_has_kind16(&type_header) )
    {
emit_member_pointer_initializer:
      cxx_emit_member_pointer_initializer(value_node, &type_header);
    }
    else
    {
      lib_strcpy(address_text, scalar_initializer_label_prefix);
      symbol_text = ccm_symbol_text((int)value_header[3].derivation_table);
      lib_strcat(address_text, symbol_text);
      if ( *(int *)&value_header[4].kind_qualifiers > 0 )
        lib_strcat(address_text, scalar_initializer_offset_sign);
      if ( *(unsigned int *)&value_header[4].kind_qualifiers )
      {
        offset_word = *(unsigned int *)&value_header[4].kind_qualifiers;
        text_end = lib_strchr(address_text, 0);
        format_number(text_end, offset_word, 1);
      }
      type_class = backend_type_class(value_header);
      add_data_address(initializer_space_kind, size_bytes, type_class, address_text);
    }
    goto release_initializer_nodes;
  }
  if ( !compiler_options.dialect )
  {
    if ( CCM1Q_LOW_U8(value_header[1].derivation_index) == 13
      || (third_frame_used || second_frame_used)
      && CCM1Q_LOW_U8(value_header[1].derivation_index) == 72
      && (frame_operand = value_header[3].derivation_table, CCM1Q_BYTE_2(frame_operand[1].kind_or_flags) == 10)
      && (third_frame_used && frame_operand[3].polymorphic_payload == third_frame_register
       || second_frame_used && frame_operand[3].polymorphic_payload == second_frame_register)
      && (value_header = *(SdsTypeHeader **)&value_header[4].kind_qualifiers,
          CCM1Q_LOW_U8(value_header[1].derivation_index) == 12)
      || CCM1Q_LOW_U8(value_header[1].derivation_index) == 25
      && (value_header = (SdsTypeHeader *)value_header[3].derivation_table,
          CCM1Q_LOW_U8(value_header[1].derivation_index) == 12) )
    {
      report_message_0x12(str_cannot_compute_initializer_at_co);
      goto emit_zero_initializer;
    }
    ccm_raw_template_message(str_invalid_static_initializer);
release_initializer_nodes:
    if ( !compiler_options.dialect || !initializer_aggregate )
      vfree((char *)node_pool, (unsigned int)node_mark);
    return;
  }
  value_node = (SdsExpression *)check_const_assignments((int)value_node);
  if ( derivation_has_kind16(&type_header) && value_node->opcode == EXPR_CONVERT && *(unsigned char *)(value_node->value_or_left + 10) == 12 )
  {
    cxx_emit_member_pointer_initializer(value_node, &type_header);
    return;
  }
  cxx_queue_static_initialization(&type_header, value_node);
  if ( initializer_space_kind != 3 )
    add_data_pad(initializer_space_kind, size_bytes);
}
